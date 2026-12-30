`timescale 1ns / 1ps
// tb_fir_ip.sv
// Self-checking testbench for the whole FIR accelerator IP (fir_ip.v).
//
// It plays the part of the processor: every access goes through the AXI4-Lite bus, in the
// same order the C driver uses (fir_set_coefs, fir_load, fir_start, poll STATUS, fir_read).
//
// The bus master below is a small bus-functional model written for this project. It adds
// random waiting before every valid and ready signal, so the slave is tested with the
// address and data arriving in different orders and with stalled responses. Monitors check
// the AXI4-Lite rules (valid held until ready, stable data, OKAY responses, no X values).
//
// It is plain SystemVerilog, so it runs in Vivado's simulator (xsim) as well as Icarus.
//
// Checks:
//   1  reset values of every register
//   2  COEF sign extension and upper bits ignored
//   3  N_SAMPLES range (out-of-range writes ignored)
//   4  unused offsets, CTRL read, IN_BUF read, byte strobes ignored
//   5  all six vector sets through the bus, bit for bit, and CYCLES = N + 8
//   6  short blocks (N = 1, 5, 100) and untouched output words beyond N
//   7  start while busy: error flag, run not disturbed, error cleared by the next start
//   8  writes while busy are ignored
//   9  soft reset (after a run, in the middle of a run, and together with start)
//  10  a STATUS read racing a start write never shows busy and done together
//
// IMPORTANT: set VEC_DIR to the full path of your vectors folder (forward slashes).

module tb_fir_ip;

    parameter VEC_DIR = "../vectors";
    parameter RANDOM_STALLS = 1;          // 1 = random waiting on every handshake, 0 = back to back
    parameter LONG_TEST = 0;              // 1 = also run the 1,000-block set (slow; Week 3)

    localparam BLOCK_LEN = 256;
    localparam NUM_TAPS  = 16;
    localparam PIPE_DEPTH = 8;            // cycles = N + 8 (see fir_engine.v)

    // register offsets (docs/regmap.md)
    localparam [11:0] A_CTRL   = 12'h000;
    localparam [11:0] A_STATUS = 12'h004;
    localparam [11:0] A_NS     = 12'h008;
    localparam [11:0] A_ID     = 12'h00C;
    localparam [11:0] A_COEF   = 12'h010;
    localparam [11:0] A_CYCLES = 12'h050;
    localparam [11:0] A_IN     = 12'h400;
    localparam [11:0] A_OUT    = 12'h800;
    localparam [31:0] ID_EXPECT = 32'hF1A00100;

    // ---------------- clock, reset, bus signals ----------------
    reg clk = 1'b0;
    reg resetn = 1'b0;
    always #5 clk = ~clk;                 // 100 MHz

    reg  [11:0] awaddr = 12'd0;  reg awvalid = 1'b0;  wire awready;
    reg  [31:0] wdata  = 32'd0;  reg [3:0] wstrb = 4'hF; reg wvalid = 1'b0; wire wready;
    wire [1:0]  bresp;           wire bvalid;         reg bready = 1'b0;
    reg  [11:0] araddr = 12'd0;  reg arvalid = 1'b0;  wire arready;
    wire [31:0] rdata;           wire [1:0] rresp;    wire rvalid;  reg rready = 1'b0;

    fir_ip dut (
        .s_axi_aclk(clk), .s_axi_aresetn(resetn),
        .s_axi_awaddr(awaddr), .s_axi_awvalid(awvalid), .s_axi_awready(awready),
        .s_axi_wdata(wdata), .s_axi_wstrb(wstrb), .s_axi_wvalid(wvalid), .s_axi_wready(wready),
        .s_axi_bresp(bresp), .s_axi_bvalid(bvalid), .s_axi_bready(bready),
        .s_axi_araddr(araddr), .s_axi_arvalid(arvalid), .s_axi_arready(arready),
        .s_axi_rdata(rdata), .s_axi_rresp(rresp), .s_axi_rvalid(rvalid), .s_axi_rready(rready)
    );

    integer errors = 0;

    // random waiting time, 0 to maxv clocks (0 when RANDOM_STALLS is 0)
    function integer rnd(input integer maxv);
        begin
            if (RANDOM_STALLS) rnd = $urandom % (maxv + 1);
            else               rnd = 0;
        end
    endfunction

    // ---------------- protocol monitors ----------------
    reg        p_bvalid = 1'b0, p_bready = 1'b0, p_rvalid = 1'b0, p_rready = 1'b0;
    reg [1:0]  p_bresp = 2'b00, p_rresp = 2'b00;
    reg [31:0] p_rdata = 32'd0;

    always @(posedge clk) begin
        if (resetn) begin
            // valid must be held, with stable data, until the master takes it
            if (p_bvalid && !p_bready) begin
                if (bvalid !== 1'b1)   begin $display("PROTOCOL: BVALID dropped before BREADY"); errors = errors + 1; end
                if (bresp !== p_bresp) begin $display("PROTOCOL: BRESP changed while waiting"); errors = errors + 1; end
            end
            if (p_rvalid && !p_rready) begin
                if (rvalid !== 1'b1)   begin $display("PROTOCOL: RVALID dropped before RREADY"); errors = errors + 1; end
                if (rdata !== p_rdata || rresp !== p_rresp) begin
                    $display("PROTOCOL: RDATA or RRESP changed while waiting"); errors = errors + 1;
                end
            end
            // responses are always OKAY, and nothing is unknown
            if (bvalid === 1'b1 && bresp !== 2'b00) begin $display("PROTOCOL: BRESP is not OKAY"); errors = errors + 1; end
            if (rvalid === 1'b1 && rresp !== 2'b00) begin $display("PROTOCOL: RRESP is not OKAY"); errors = errors + 1; end
            if (rvalid === 1'b1 && (^rdata === 1'bx)) begin $display("PROTOCOL: X in RDATA"); errors = errors + 1; end
            if ((^{awready, wready, arready, bvalid, rvalid}) === 1'bx) begin
                $display("PROTOCOL: X on a handshake output"); errors = errors + 1;
            end
        end
        p_bvalid <= bvalid; p_bready <= bready; p_bresp <= bresp;
        p_rvalid <= rvalid; p_rready <= rready; p_rresp <= rresp; p_rdata <= rdata;
    end

    // ---------------- bus master tasks ----------------
    // Signals are driven at the falling clock edge and the handshake is checked at the
    // rising edge, so the slave and the testbench never race each other.

    task axi_write(input [11:0] addr, input [31:0] data, input [3:0] strb);
        integer d_aw, d_w, d_b, g_b;
        begin
            d_aw = rnd(3); d_w = rnd(3); d_b = rnd(4);
            fork
                begin : aw_thread
                    integer g;
                    @(negedge clk); repeat (d_aw) @(negedge clk);
                    awaddr = addr; awvalid = 1'b1;
                    g = 0; @(posedge clk);
                    while (!awready && g < 500) begin @(posedge clk); g = g + 1; end
                    if (g >= 500) begin $display("ERROR: AWREADY never came"); errors = errors + 1; end
                    @(negedge clk); awvalid = 1'b0;
                end
                begin : w_thread
                    integer g;
                    @(negedge clk); repeat (d_w) @(negedge clk);
                    wdata = data; wstrb = strb; wvalid = 1'b1;
                    g = 0; @(posedge clk);
                    while (!wready && g < 500) begin @(posedge clk); g = g + 1; end
                    if (g >= 500) begin $display("ERROR: WREADY never came"); errors = errors + 1; end
                    @(negedge clk); wvalid = 1'b0;
                end
            join
            @(negedge clk); repeat (d_b) @(negedge clk);
            bready = 1'b1;
            g_b = 0; @(posedge clk);
            while (!bvalid && g_b < 500) begin @(posedge clk); g_b = g_b + 1; end
            if (g_b >= 500) begin $display("ERROR: BVALID never came"); errors = errors + 1; end
            @(negedge clk); bready = 1'b0;
        end
    endtask

    task axi_read(input [11:0] addr, output [31:0] data);
        integer d_ar, d_r, g;
        begin
            d_ar = rnd(3); d_r = rnd(4);
            @(negedge clk); repeat (d_ar) @(negedge clk);
            araddr = addr; arvalid = 1'b1;
            g = 0; @(posedge clk);
            while (!arready && g < 500) begin @(posedge clk); g = g + 1; end
            if (g >= 500) begin $display("ERROR: ARREADY never came"); errors = errors + 1; end
            @(negedge clk); arvalid = 1'b0;
            repeat (d_r) @(negedge clk);
            rready = 1'b1;
            g = 0; @(posedge clk);
            while (!rvalid && g < 500) begin @(posedge clk); g = g + 1; end
            if (g >= 500) begin $display("ERROR: RVALID never came"); errors = errors + 1; end
            data = rdata;
            @(negedge clk); rready = 1'b0;
        end
    endtask

    // short names: full-word write, read
    task wr(input [11:0] addr, input [31:0] data);
        begin axi_write(addr, data, 4'hF); end
    endtask
    task rd(input [11:0] addr, output [31:0] data);
        begin axi_read(addr, data); end
    endtask

    // compare a read of 'addr' with an expected value
    task expect32(input [255:0] what, input [11:0] addr, input [31:0] exp);
        reg [31:0] v;
        begin
            rd(addr, v);
            if (v !== exp) begin
                $display("  FAIL %0s: offset 0x%03h read 0x%08h, expected 0x%08h", what, addr, v, exp);
                errors = errors + 1;
            end
        end
    endtask

    // ---------------- vector storage and block helpers ----------------
    reg [15:0] all_in   [0:1000*BLOCK_LEN-1];
    reg [15:0] all_coef [0:1000*NUM_TAPS-1];
    reg [15:0] all_exp  [0:1000*BLOCK_LEN-1];
    reg [31:0] got      [0:BLOCK_LEN-1];     // output words read back from OUT_BUF
    reg [31:0] prev_got [0:BLOCK_LEN-1];

    task load_vectors(input [255:0] name);
        reg [1023:0] path;
        begin
            $sformat(path, "%0s/%0s/inputs.hex", VEC_DIR, name);   $readmemh(path, all_in);
            $sformat(path, "%0s/%0s/coefs.hex", VEC_DIR, name);    $readmemh(path, all_coef);
            $sformat(path, "%0s/%0s/expected.hex", VEC_DIR, name); $readmemh(path, all_exp);
        end
    endtask

    // like fir_set_coefs and fir_load: coefficients, N_SAMPLES, then the samples (sign-extended words)
    task load_block(input integer blk, input integer n);
        integer k;
        begin
            for (k = 0; k < NUM_TAPS; k = k + 1)
                wr(A_COEF + 4*k, {{16{all_coef[blk*NUM_TAPS + k][15]}}, all_coef[blk*NUM_TAPS + k]});
            wr(A_NS, n);
            for (k = 0; k < n; k = k + 1)
                wr(A_IN + 4*k, {{16{all_in[blk*BLOCK_LEN + k][15]}}, all_in[blk*BLOCK_LEN + k]});
        end
    endtask

    // like fir_start and the wait in fir_run: start, then poll STATUS until done. v = last STATUS.
    task start_and_wait(output [31:0] v);
        integer polls;
        begin
            wr(A_CTRL, 32'd1);
            v = 32'd0; polls = 0;
            while (!v[1] && polls < 3000) begin rd(A_STATUS, v); polls = polls + 1; end
            if (!v[1]) begin $display("  FAIL: done never came"); errors = errors + 1; end
        end
    endtask

    // poll STATUS until done, but give up after 3000 reads so a broken IP cannot hang the test
    task wait_done(output [31:0] v);
        integer polls;
        begin
            v = 32'd0; polls = 0;
            while (!v[1] && polls < 3000) begin rd(A_STATUS, v); polls = polls + 1; end
            if (!v[1]) begin $display("  FAIL: done never came"); errors = errors + 1; end
        end
    endtask

    // like fir_read
    task read_out(input integer n);
        integer k;
        begin
            for (k = 0; k < n; k = k + 1) rd(A_OUT + 4*k, got[k]);
        end
    endtask

    // compare the first n output words with expected.hex (sign-extended to 32 bits)
    task check_out(input integer blk, input integer n, input [255:0] what);
        integer k, bad;
        begin
            bad = 0;
            for (k = 0; k < n; k = k + 1) begin
                if (got[k] !== {{16{all_exp[blk*BLOCK_LEN + k][15]}}, all_exp[blk*BLOCK_LEN + k]}) begin
                    if (bad < 3)
                        $display("  MISMATCH %0s block %0d sample %0d: got %08h expected %04h",
                                 what, blk, k, got[k], all_exp[blk*BLOCK_LEN + k]);
                    bad = bad + 1;
                end
            end
            errors = errors + bad;
        end
    endtask

    // one whole block, as fir_run does it; checks outputs, STATUS and CYCLES
    task run_block(input integer blk, input integer n, input [255:0] what);
        reg [31:0] v;
        begin
            load_block(blk, n);
            start_and_wait(v);
            if (v[2:0] !== 3'b010) begin
                $display("  FAIL %0s: STATUS after done is %03b, expected 010", what, v[2:0]); errors = errors + 1;
            end
            expect32("CYCLES", A_CYCLES, n + PIPE_DEPTH);
            read_out(n);
            check_out(blk, n, what);
        end
    endtask

    task test_set(input [255:0] name, input integer blocks);
        integer b, e0;
        begin
            e0 = errors;
            load_vectors(name);
            for (b = 0; b < blocks; b = b + 1) run_block(b, BLOCK_LEN, name);
            $display("%-12s %3d block(s): %s", name, blocks, (errors == e0) ? "PASS" : "FAIL");
        end
    endtask

    // ---------------- the tests ----------------
    integer k, e_before, kk, trial, race_delay;
    reg [31:0] v, v2;

    initial begin
        // reset
        resetn = 1'b0;
        repeat (5) @(negedge clk);
        resetn = 1'b1;
        repeat (3) @(negedge clk);

        // 1. reset values
        e_before = errors;
        expect32("CTRL",    A_CTRL,   32'h0);
        expect32("STATUS",  A_STATUS, 32'h0);
        expect32("N_SAMPLES", A_NS,   32'd256);
        expect32("ID",      A_ID,     ID_EXPECT);
        for (k = 0; k < NUM_TAPS; k = k + 1) expect32("COEF reset", A_COEF + 4*k, 32'h0);
        expect32("CYCLES",  A_CYCLES, 32'h0);
        $display("1 reset values: %s", (errors == e_before) ? "PASS" : "FAIL");

        // 2. COEF sign extension and ignored upper bits
        e_before = errors;
        wr(A_COEF, 32'h0000FFFF);  expect32("COEF -1",       A_COEF, 32'hFFFFFFFF);
        wr(A_COEF, 32'hFFFF8000);  expect32("COEF -32768",   A_COEF, 32'hFFFF8000);
        wr(A_COEF, 32'h12340001);  expect32("COEF upper bits ignored", A_COEF, 32'h00000001);
        wr(A_COEF, 32'h00007FFF);  expect32("COEF +32767",   A_COEF, 32'h00007FFF);
        wr(A_COEF + 4*15, 32'h00008001); expect32("COEF[15]", A_COEF + 4*15, 32'hFFFF8001);
        wr(A_COEF, 32'h0);         wr(A_COEF + 4*15, 32'h0);
        $display("2 COEF sign extension: %s", (errors == e_before) ? "PASS" : "FAIL");

        // 3. N_SAMPLES range
        e_before = errors;
        wr(A_NS, 32'd100);         expect32("N=100",          A_NS, 32'd100);
        wr(A_NS, 32'd0);           expect32("N=0 ignored",    A_NS, 32'd100);
        wr(A_NS, 32'd257);         expect32("N=257 ignored",  A_NS, 32'd100);
        wr(A_NS, 32'h00010000);    expect32("N=65536 ignored", A_NS, 32'd100);
        wr(A_NS, 32'd256);         expect32("N=256",          A_NS, 32'd256);
        wr(A_NS, 32'd1);           expect32("N=1",            A_NS, 32'd1);
        wr(A_NS, 32'hFFFFFFFF);    expect32("N=-1 ignored",   A_NS, 32'd1);
        wr(A_NS, 32'd256);
        $display("3 N_SAMPLES range: %s", (errors == e_before) ? "PASS" : "FAIL");

        // 4. unused offsets, CTRL read, IN_BUF read, byte strobes
        e_before = errors;
        wr(12'h054, 32'hDEADBEEF); wr(12'h100, 32'hDEADBEEF); wr(12'hC00, 32'hDEADBEEF); wr(12'hFFC, 32'hDEADBEEF);
        expect32("unused 0x054", 12'h054, 32'h0);
        expect32("unused 0x0FC", 12'h0FC, 32'h0);
        expect32("unused 0x3FC", 12'h3FC, 32'h0);
        expect32("unused 0xC00", 12'hC00, 32'h0);
        expect32("unused 0xFFC", 12'hFFC, 32'h0);
        wr(A_IN + 4*3, 32'h00000055);
        expect32("IN_BUF reads 0", A_IN + 4*3, 32'h0);
        expect32("CTRL reads 0",   A_CTRL, 32'h0);
        axi_write(A_COEF + 8, 32'h000000AB, 4'b0001); expect32("strobe 0001 ignored", A_COEF + 8, 32'h000000AB);
        axi_write(A_COEF + 8, 32'h00007FFE, 4'b0000); expect32("strobe 0000 ignored", A_COEF + 8, 32'h00007FFE);
        wr(A_COEF + 8, 32'h0);
        expect32("STATUS still idle", A_STATUS, 32'h0);
        $display("4 unused offsets and strobes: %s", (errors == e_before) ? "PASS" : "FAIL");

        // 5. the six vector sets
        test_set("zeros",       1);
        test_set("impulse",     1);
        test_set("saturate",    2);
        test_set("alternating", 1);
        test_set("worstcase",   4);
        test_set("random",      100);
        if (LONG_TEST) test_set("random1000", 1000);
        // done stays set until the next start
        for (k = 0; k < 3; k = k + 1) expect32("done holds", A_STATUS, 32'h2);

        // 6. short blocks, and output words beyond N are not touched.
        //    The random set is loaded. The OUT_BUF now holds the results of its last block.
        e_before = errors;
        read_out(BLOCK_LEN);
        for (k = 0; k < BLOCK_LEN; k = k + 1) prev_got[k] = got[k];
        run_block(0, 1,   "N=1");
        read_out(BLOCK_LEN);
        for (k = 1; k < BLOCK_LEN; k = k + 1)
            if (got[k] !== prev_got[k]) begin errors = errors + 1; if (k < 4) $display("  FAIL N=1: word %0d beyond N changed", k); end
        for (k = 0; k < BLOCK_LEN; k = k + 1) prev_got[k] = got[k];
        run_block(1, 5,   "N=5");
        read_out(BLOCK_LEN);
        for (k = 5; k < BLOCK_LEN; k = k + 1)
            if (got[k] !== prev_got[k]) begin errors = errors + 1; if (k < 8) $display("  FAIL N=5: word %0d beyond N changed", k); end
        run_block(2, 100, "N=100");
        run_block(3, 256, "N=256");
        $display("6 short blocks: %s", (errors == e_before) ? "PASS" : "FAIL");

        // 7. start while busy
        e_before = errors;
        load_block(4, BLOCK_LEN);
        wr(A_CTRL, 32'd1);                       // valid start
        rd(A_STATUS, v);
        if (v[2:0] !== 3'b001) begin $display("  FAIL: STATUS just after start is %03b, expected 001 (busy)", v[2:0]); errors = errors + 1; end
        wr(A_CTRL, 32'd1);                       // start again while busy: must be ignored and flagged
        rd(A_STATUS, v);
        if (v[2] !== 1'b1 || v[0] !== 1'b1) begin $display("  FAIL: error flag not set (STATUS %03b)", v[2:0]); errors = errors + 1; end
        wait_done(v);
        if (v[2:0] !== 3'b110) begin $display("  FAIL: STATUS after done is %03b, expected 110", v[2:0]); errors = errors + 1; end
        expect32("CYCLES (run not disturbed)", A_CYCLES, BLOCK_LEN + PIPE_DEPTH);
        read_out(BLOCK_LEN);
        check_out(4, BLOCK_LEN, "start-while-busy");
        start_and_wait(v);                       // next valid start clears the error
        if (v[2:0] !== 3'b010) begin $display("  FAIL: error not cleared by next start (STATUS %03b)", v[2:0]); errors = errors + 1; end
        $display("7 start while busy: %s", (errors == e_before) ? "PASS" : "FAIL");

        // 8. writes while busy are ignored
        e_before = errors;
        load_block(5, BLOCK_LEN);
        wr(A_CTRL, 32'd1);
        wr(A_COEF,   32'h00007FFF);              // all of these must be ignored
        wr(A_IN + 4*255, {16'h0000, ~all_in[5*BLOCK_LEN + 255]});   // samples the engine has not read yet,
        wr(A_IN + 4*128, {16'h0000, ~all_in[5*BLOCK_LEN + 128]});   // with a value that is certainly different
        wr(A_NS,     32'd5);
        wait_done(v);
        read_out(BLOCK_LEN);
        check_out(5, BLOCK_LEN, "writes-while-busy");
        expect32("COEF[0] unchanged", A_COEF, {{16{all_coef[5*NUM_TAPS][15]}}, all_coef[5*NUM_TAPS]});
        expect32("N_SAMPLES unchanged", A_NS, 32'd256);
        $display("8 writes while busy: %s", (errors == e_before) ? "PASS" : "FAIL");

        // 9. soft reset
        e_before = errors;
        wr(A_CTRL, 32'd2);                       // after a finished run
        expect32("STATUS after soft reset", A_STATUS, 32'h0);
        expect32("N_SAMPLES after soft reset", A_NS, 32'd256);
        for (k = 0; k < NUM_TAPS; k = k + 1) expect32("COEF after soft reset", A_COEF + 4*k, 32'h0);
        expect32("CYCLES after soft reset", A_CYCLES, 32'h0);
        // in the middle of a run: it is aborted and done never appears
        load_block(6, BLOCK_LEN);
        wr(A_CTRL, 32'd1);
        for (kk = 0; kk < 3; kk = kk + 1) rd(A_STATUS, v);
        wr(A_CTRL, 32'd2);
        expect32("STATUS after abort", A_STATUS, 32'h0);
        repeat (400) @(negedge clk);
        expect32("STATUS still idle", A_STATUS, 32'h0);
        run_block(7, BLOCK_LEN, "run after abort");         // engine is fully usable again
        // start and soft reset in the same write: reset wins
        wr(A_CTRL, 32'd3);
        repeat (50) @(negedge clk);
        expect32("STATUS after CTRL=3", A_STATUS, 32'h0);
        $display("9 soft reset: %s", (errors == e_before) ? "PASS" : "FAIL");

        // 10. A STATUS read that races a start write may see the old state (done) or the new
        //     state (busy), but never both at once. The read is issued in parallel with the write,
        //     at a random delay, so that one of the trials lands in the clock right after the write.
        e_before = errors;
        load_block(0, 1);                        // N = 1: each run takes only 9 clocks
        start_and_wait(v);
        for (trial = 0; trial < 300; trial = trial + 1) begin
            race_delay = $urandom % 8;
            fork
                wr(A_CTRL, 32'd1);
                begin
                    repeat (race_delay) @(negedge clk);
                    rd(A_STATUS, v2);
                end
            join
            if (v2[2:0] !== 3'b010 && v2[2:0] !== 3'b001) begin
                $display("  FAIL race trial %0d (delay %0d): STATUS %03b is neither idle-done nor busy",
                         trial, race_delay, v2[2:0]);
                errors = errors + 1;
            end
            wait_done(v);
        end
        $display("10 status read racing a start: %s", (errors == e_before) ? "PASS" : "FAIL");

        if (errors == 0) $display("ALL TESTS PASS (RANDOM_STALLS=%0d)", RANDOM_STALLS);
        else             $display("FAILED: %0d problem(s) (RANDOM_STALLS=%0d)", errors, RANDOM_STALLS);
        $finish;
    end

    // global watchdog
    initial begin
        #900_000_000;
        $display("WATCHDOG: simulation took too long");
        $finish;
    end

endmodule
