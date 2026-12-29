`timescale 1ns / 1ps
// tb_fir_engine.sv
// Self-checking testbench for fir_engine.v
//
// It plays the part of the buffers and of the processor:
//   - an input memory (block RAM style: data arrives 1 clock after the address)
//   - an output memory
//   - it loads coefficients, pulses start, waits for done, then compares every
//     output with expected.hex from the Python golden model.
//
// IMPORTANT: change VEC_DIR to the full path of your vectors folder.
// In Vivado the simulator does not run from your project folder, so a full path is safest.
// Example:  parameter VEC_DIR = "C:/Users/Sai Ingle/Downloads/vectors";

module tb_fir_engine;

    parameter VEC_DIR = "../vectors";

    localparam BLOCK_LEN = 256;
    localparam NUM_TAPS  = 16;
    localparam PIPE_DEPTH = 8;      // expected extra clock cycles (see fir_engine.v)

    // ---------- clock and reset ----------
    reg clk = 1'b0;
    reg rst_n = 1'b0;
    always #5 clk = ~clk;           // 100 MHz

    // ---------- connections to the engine ----------
    reg          start = 1'b0;
    reg  [8:0]   n_samples = 9'd256;
    reg  [255:0] coefs = 256'd0;
    wire         busy, done;
    wire [31:0]  cycles;
    wire [7:0]   in_addr;
    reg  signed [15:0] in_data;
    wire         out_we;
    wire [7:0]   out_addr;
    wire signed [15:0] out_data;

    fir_engine dut (
        .clk(clk), .rst_n(rst_n),
        .start(start), .n_samples(n_samples), .coefs(coefs),
        .busy(busy), .done(done), .cycles(cycles),
        .in_addr(in_addr), .in_data(in_data),
        .out_we(out_we), .out_addr(out_addr), .out_data(out_data)
    );

    // ---------- the two memories ----------
    reg [15:0] in_mem  [0:BLOCK_LEN-1];
    reg [15:0] out_mem [0:BLOCK_LEN-1];

    always @(posedge clk) begin
        in_data <= in_mem[in_addr];                 // data comes 1 clock after the address
        if (out_we) out_mem[out_addr] <= out_data;
    end

    // ---------- storage for the vector files ----------
    reg [15:0] all_in   [0:1000*BLOCK_LEN-1];
    reg [15:0] all_coef [0:1000*NUM_TAPS-1];
    reg [15:0] all_exp  [0:1000*BLOCK_LEN-1];

    integer total_errors = 0;

    // Copy one block of vectors into the memories and the coefficient bus.
    task load_block(input integer b);
        integer k;
        begin
            for (k = 0; k < BLOCK_LEN; k = k + 1) in_mem[k] = all_in[b*BLOCK_LEN + k];
            for (k = 0; k < NUM_TAPS; k = k + 1) coefs[16*k +: 16] = all_coef[b*NUM_TAPS + k];
        end
    endtask

    // Start the engine and wait until done. Returns how many clocks it took (from the cycles output).
    task run_block(input integer n, output integer used_cycles);
        integer guard;
        begin
            n_samples = n;
            @(negedge clk); start = 1'b1;
            @(negedge clk); start = 1'b0;
            guard = 0;
            while (!done && guard < 2000) begin
                @(negedge clk);
                guard = guard + 1;
            end
            if (guard >= 2000) begin
                $display("ERROR: engine never finished");
                total_errors = total_errors + 1;
            end
            @(negedge clk);
            used_cycles = cycles;
        end
    endtask

    // Compare the first n outputs with expected.hex for block b. Returns the error count.
    task check_block(input integer b, input integer n, output integer errs);
        integer k;
        begin
            errs = 0;
            for (k = 0; k < n; k = k + 1) begin
                // Unknown (x) values count as errors too. This catches a wrong VEC_DIR
                // (files not found) and outputs that were never written.
                if ((^out_mem[k] === 1'bx) || (^all_exp[b*BLOCK_LEN + k] === 1'bx) ||
                    (out_mem[k] !== all_exp[b*BLOCK_LEN + k])) begin
                    if (errs < 5)
                        $display("  MISMATCH block %0d sample %0d: got %h, expected %h",
                                 b, k, out_mem[k], all_exp[b*BLOCK_LEN + k]);
                    errs = errs + 1;
                end
            end
        end
    endtask

    // Run a whole test set (all its blocks).
    task test_set(input string name, input integer blocks);
        integer b, errs, set_errs, used;
        string  path;
        begin
            path = $sformatf("%s/%s/inputs.hex", VEC_DIR, name);   $readmemh(path, all_in);
            path = $sformatf("%s/%s/coefs.hex", VEC_DIR, name);    $readmemh(path, all_coef);
            path = $sformatf("%s/%s/expected.hex", VEC_DIR, name); $readmemh(path, all_exp);

            set_errs = 0;
            for (b = 0; b < blocks; b = b + 1) begin
                load_block(b);
                run_block(BLOCK_LEN, used);
                check_block(b, BLOCK_LEN, errs);
                set_errs = set_errs + errs;
                if (used != BLOCK_LEN + PIPE_DEPTH) begin
                    $display("  WRONG cycle count in block %0d: %0d (expected %0d)",
                             b, used, BLOCK_LEN + PIPE_DEPTH);
                    set_errs = set_errs + 1;
                end
            end
            $display("%-12s %3d block(s): %s", name, blocks, (set_errs == 0) ? "PASS" : "FAIL");
            total_errors = total_errors + set_errs;
        end
    endtask

    // ---------- the test ----------
    integer used, errs, n_try;
    integer n_list [0:3];
    integer j;

    initial begin
        in_data = 16'd0;
        repeat (5) @(negedge clk);
        rst_n = 1'b1;
        repeat (3) @(negedge clk);

        // the five test sets from gen_vectors.py
        test_set("zeros",       1);
        test_set("impulse",     1);
        test_set("saturate",    2);
        test_set("alternating", 1);
        test_set("worstcase",   4);      // full-range sums, up to exactly 2^34
        test_set("random",      100);
        test_set("random1000",  1000);   // Week 3: 1,000 random blocks, bit-exact

        // Shorter blocks: use random block 0 with N = 1, 5, 100.
        // The first N outputs must match the first N expected values.
        $readmemh($sformatf("%s/random/inputs.hex", VEC_DIR),   all_in);
        $readmemh($sformatf("%s/random/coefs.hex", VEC_DIR),    all_coef);
        $readmemh($sformatf("%s/random/expected.hex", VEC_DIR), all_exp);
        n_list[0] = 1; n_list[1] = 5; n_list[2] = 100; n_list[3] = 256;
        for (j = 0; j < 4; j = j + 1) begin
            n_try = n_list[j];
            load_block(0);
            run_block(n_try, used);
            check_block(0, n_try, errs);
            if (errs != 0 || used != n_try + PIPE_DEPTH) begin
                $display("short block N=%0d: FAIL (errors %0d, cycles %0d)", n_try, errs, used);
                total_errors = total_errors + 1;
            end else
                $display("short block N=%-3d: PASS (cycles = %0d)", n_try, used);
        end

        // A start pulse while busy must be ignored and must not disturb the run.
        load_block(1);
        n_samples = BLOCK_LEN;
        @(negedge clk); start = 1'b1;
        @(negedge clk); start = 1'b0;
        repeat (40) @(negedge clk);
        start = 1'b1;                       // extra start in the middle of the run
        @(negedge clk); start = 1'b0;
        while (!done) @(negedge clk);
        @(negedge clk);
        check_block(1, BLOCK_LEN, errs);
        if (errs == 0 && cycles == BLOCK_LEN + PIPE_DEPTH)
            $display("start while busy: PASS (ignored)");
        else begin
            $display("start while busy: FAIL");
            total_errors = total_errors + 1;
        end

        if (total_errors == 0) $display("ALL TESTS PASS");
        else                   $display("FAILED: %0d problem(s)", total_errors);
        $finish;
    end

endmodule
