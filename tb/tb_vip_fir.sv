`timescale 1ns / 1ps
// tb_vip_fir.sv : Week 3, no-board verification with AMD's AXI Verification IP (VIP).
//
// The VIP master plays the ARM processor. It does exactly what the C driver does, through the same
// register map: load 16 coefficients, set N_SAMPLES, write 256 samples, start, poll STATUS until
// done, read 256 outputs. All 1,000 blocks of the set "random1000" are run and every output word is
// compared with the golden model (expected.hex). A progress line is printed every 100 blocks and
// the last line says PASS or FAIL.
//
// The C driver itself is run on the same RTL by the Verilator test (sw/sim/driver_on_rtl.cpp); this
// testbench shows the same IP behind a real AXI4-Lite interconnect and a real AMD master.
//
// Build: vivado -mode batch -source vivado/build_vip_sim.tcl   (it makes design_1 and runs this file)
//
// If your VIP instance has another name than design_1_axi_vip_0_0, compile with
//   -d VIP_PKG=<name>_pkg -d VIP_MST_T=<name>_mst_t   or edit the three lines below.

`include "vec_dir.svh"

import axi_vip_pkg::*;
`ifndef VIP_PKG
 `define VIP_PKG design_1_axi_vip_0_0_pkg
`endif
`ifndef VIP_MST_T
 `define VIP_MST_T design_1_axi_vip_0_0_mst_t
`endif
import `VIP_PKG::*;

module tb_vip_fir;

    localparam [31:0] BASE       = 32'h44A0_0000;
    localparam        NUM_BLOCKS = 1000;
    localparam        BLOCK_LEN  = 256;
    localparam        NUM_TAPS   = 16;

    localparam [31:0] A_CTRL = 32'h000, A_STATUS = 32'h004, A_NS = 32'h008, A_ID = 32'h00C,
                      A_COEF = 32'h010, A_CYCLES = 32'h050, A_IN = 32'h400, A_OUT = 32'h800;

    reg aclk = 1'b0;
    reg aresetn = 1'b0;
    always #5 aclk = ~aclk;                      // 100 MHz

    design_1_wrapper DUT (.aclk(aclk), .aresetn(aresetn));

    `VIP_MST_T mst;
    xil_axi_resp_t resp;

    reg [15:0] all_in   [0:NUM_BLOCKS*BLOCK_LEN-1];
    reg [15:0] all_coef [0:NUM_BLOCKS*NUM_TAPS-1];
    reg [15:0] all_exp  [0:NUM_BLOCKS*BLOCK_LEN-1];

    integer errors = 0;
    integer bad_blocks = 0;
    integer outputs_compared = 0;
    integer cycles_min = 1000000, cycles_max = 0;
    longint cycles_sum = 0;

    task wr(input [31:0] off, input [31:0] data);
        begin
            mst.AXI4LITE_WRITE_BURST(BASE + off, 0, data, resp);
            if (resp !== XIL_AXI_RESP_OKAY) begin errors = errors + 1; $display("  FAIL: write response %0d at 0x%03h", resp, off); end
        end
    endtask

    task rd(input [31:0] off, output [31:0] data);
        begin
            mst.AXI4LITE_READ_BURST(BASE + off, 0, data, resp);
            if (resp !== XIL_AXI_RESP_OKAY) begin errors = errors + 1; $display("  FAIL: read response %0d at 0x%03h", resp, off); end
        end
    endtask

    reg [31:0] v;
    reg [31:0] cyc;
    reg [15:0] got;
    integer b, k, i, polls, blk_err;
    string path;

    initial begin
        $sformat(path, "%0s/random1000/inputs.hex",   `VEC_DIR_PATH); $readmemh(path, all_in);
        $sformat(path, "%0s/random1000/coefs.hex",    `VEC_DIR_PATH); $readmemh(path, all_coef);
        $sformat(path, "%0s/random1000/expected.hex", `VEC_DIR_PATH); $readmemh(path, all_exp);
        if (^all_exp[NUM_BLOCKS*BLOCK_LEN-1] === 1'bx) begin
            $display("FAIL: the vector files were not loaded. Check VEC_DIR_PATH = %0s", `VEC_DIR_PATH);
            $finish;
        end

        aresetn = 1'b0;
        repeat (20) @(posedge aclk);
        aresetn = 1'b1;
        repeat (10) @(posedge aclk);

        mst = new("master vip agent", DUT.design_1_i.axi_vip_0.inst.IF);
        mst.start_master();

        rd(A_ID, v);
        if (v !== 32'hF1A00100) begin errors = errors + 1; $display("FAIL: ID = 0x%08h, expected 0xF1A00100", v); end
        else $display("[%0t] ID register = 0x%08h (FIR accelerator v1.0)", $time, v);

        for (b = 0; b < NUM_BLOCKS; b = b + 1) begin
            blk_err = 0;
            for (k = 0; k < NUM_TAPS; k = k + 1) wr(A_COEF + 4*k, {16'h0, all_coef[b*NUM_TAPS + k]});
            wr(A_NS, BLOCK_LEN);
            for (i = 0; i < BLOCK_LEN; i = i + 1) wr(A_IN + 4*i, {16'h0, all_in[b*BLOCK_LEN + i]});
            wr(A_CTRL, 32'h1);
            polls = 0; v = 0;
            while (!v[1] && polls < 3000) begin rd(A_STATUS, v); polls = polls + 1; end
            if (!v[1]) begin errors = errors + 1; blk_err = blk_err + 1; $display("FAIL: block %0d never finished", b); end
            else if (v[2:0] !== 3'b010) begin errors = errors + 1; blk_err = blk_err + 1; $display("FAIL: block %0d STATUS = %03b, expected 010", b, v[2:0]); end
            rd(A_CYCLES, cyc);
            if (cyc !== BLOCK_LEN + 8) begin errors = errors + 1; blk_err = blk_err + 1; $display("FAIL: block %0d CYCLES = %0d, expected %0d", b, cyc, BLOCK_LEN + 8); end
            cycles_sum = cycles_sum + cyc;
            if (cyc < cycles_min) cycles_min = cyc;
            if (cyc > cycles_max) cycles_max = cyc;
            for (i = 0; i < BLOCK_LEN; i = i + 1) begin
                rd(A_OUT + 4*i, v);
                got = v[15:0];
                outputs_compared = outputs_compared + 1;
                if (v !== {{16{all_exp[b*BLOCK_LEN + i][15]}}, all_exp[b*BLOCK_LEN + i]}) begin
                    blk_err = blk_err + 1; errors = errors + 1;
                    if (errors < 20) $display("FAIL: block %0d output %0d: got 0x%08h, expected 0x%04h", b, i, v, all_exp[b*BLOCK_LEN + i]);
                end
            end
            if (blk_err != 0) bad_blocks = bad_blocks + 1;
            if ((b + 1) % 100 == 0)
                $display("[%0t] %0d of %0d blocks done, %0d output words compared, %0d error(s)", $time, b + 1, NUM_BLOCKS, outputs_compared, errors);
        end

        $display("");
        $display("Correctness summary: %0d output words read over AXI4-Lite and compared bit for bit with the golden model, %0d error(s), %0d bad block(s)",
                 outputs_compared, errors, bad_blocks);
        $display("Block compute time (CYCLES register): min %0d, max %0d, average %0d clock cycles per 256-sample block",
                 cycles_min, cycles_max, cycles_sum / NUM_BLOCKS);
        $display("Simulated time %0t", $time);
        if (errors == 0) $display("ALL %0d BLOCKS BIT-EXACT PASS", NUM_BLOCKS);
        else             $display("FAIL: %0d error(s)", errors);
        $finish;
    end

    // safety net: stop if something hangs
    initial begin
        #2_000_000_000;
        $display("FAIL: timeout");
        $finish;
    end
endmodule
