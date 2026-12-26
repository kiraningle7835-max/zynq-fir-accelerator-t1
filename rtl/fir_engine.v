// fir_engine.v
// 16-tap pipelined FIR filter engine for project T-1.
//
// What it does:
//   S[n] = sum of h[k] * x[n-k]            (exact, 36 bits)
//   y[n] = saturate16( ( S[n] + 0x4000 ) >> 15 )
//
// The sum is EXACT. One product is at most 2^30 and there are 16 of them, so S can reach 2^34,
// which needs 36 bits. Nothing is clipped or wrapped inside the datapath: saturation happens
// only once, at the output. (A 32-bit sum would be wrong for large inputs and coefficients.)
//
// How it works (one output per clock once the pipeline is full):
//
//   input buffer --> delay line (last 16 samples)
//                --> 16 multipliers (sample * coefficient)
//                --> adder tree (4 levels: 16 -> 8 -> 4 -> 2 -> 1)
//                --> add 0x4000, shift right by 15, saturate
//                --> output buffer
//
// Pipeline stages from "address sent to the input buffer" to "result written":
//   1 memory read, 1 delay line, 1 multiply, 4 adder levels, 1 round/saturate = 8
// So a block of N samples takes N + 8 clock cycles.
//
// This file only holds the filter. The AXI4-Lite slave and the two buffers
// (input and output memory) are separate and connect to the ports below.
//
// The input buffer must give its data ONE clock after the address
// (normal block RAM behaviour). The output buffer is written when out_we is 1.

module fir_engine (
    input  wire         clk,
    input  wire         rst_n,        // active-low reset

    // ---- control ----
    input  wire         start,        // one-clock pulse, only used when idle
    input  wire [8:0]   n_samples,    // how many samples (1 to 256), read when start comes
    input  wire [255:0] coefs,        // 16 coefficients, 16 bits each: coefficient k is coefs[16*k +: 16]
    output wire         busy,
    output reg          done,         // stays 1 until the next start
    output reg  [31:0]  cycles,       // clock cycles used by the last block

    // ---- input buffer (block RAM, data arrives 1 clock after the address) ----
    output wire [7:0]   in_addr,
    input  wire signed [15:0] in_data,

    // ---- output buffer ----
    output wire         out_we,
    output wire [7:0]   out_addr,
    output wire signed [15:0] out_data
);

    // ------------------------------------------------------------------
    // Control: a small state machine
    //   IDLE  : waiting for start
    //   RUN   : sending addresses 0 .. N-1 to the input buffer
    //   DRAIN : all addresses sent, waiting for the last results to come out
    // ------------------------------------------------------------------
    localparam IDLE  = 2'd0;
    localparam RUN   = 2'd1;
    localparam DRAIN = 2'd2;

    reg [1:0] state;
    reg [8:0] n_reg;        // N, saved when start comes
    reg [8:0] rd_idx;       // next input address
    reg [8:0] wr_idx;       // next output address

    assign busy    = (state != IDLE);
    assign in_addr = rd_idx[7:0];

    // ------------------------------------------------------------------
    // "Valid" bits. Each data stage has a valid bit that travels with it,
    // so we always know which pipeline stage holds a real sample.
    // v1 : in_data is a real sample
    // v2 : delay line holds the window for one output
    // v3 : products are ready
    // v4..v7 : adder tree levels 1..4
    // v8 : final 16-bit result is ready
    // ------------------------------------------------------------------
    reg v1, v2, v3, v4, v5, v6, v7, v8;

    // ------------------------------------------------------------------
    // Pipeline data
    // ------------------------------------------------------------------
    reg signed [15:0] tap  [0:15];   // delay line: tap[0] = newest sample x[n], tap[k] = x[n-k]
    reg signed [31:0] prod [0:15];   // products h[k] * x[n-k]; largest is 2^30, so 32 bits is enough
    // Every adder level needs one more bit than the level before, so nothing can overflow:
    reg signed [32:0] s1   [0:7];    // adder level 1: sum of 2 products   (33 bits)
    reg signed [33:0] s2   [0:3];    // adder level 2: sum of 4 products   (34 bits)
    reg signed [34:0] s3   [0:1];    // adder level 3: sum of 8 products   (35 bits)
    reg signed [35:0] s4;            // adder level 4: sum of 16 products  (36 bits, the exact sum)
    reg signed [15:0] result;        // rounded and saturated output

    // The 16 coefficients, pulled out of the flat bus.
    wire signed [15:0] coef [0:15];
    genvar g;
    generate
        for (g = 0; g < 16; g = g + 1) begin : coef_split
            assign coef[g] = coefs[16*g +: 16];
        end
    endgenerate

    integer i;

    // ------------------------------------------------------------------
    // Control and valid bits
    // ------------------------------------------------------------------
    wire start_ok = start && (state == IDLE);       // a start while busy is ignored
    wire last_write = v8 && (wr_idx == n_reg - 1);  // the very last result is being written

    always @(posedge clk) begin
        if (!rst_n) begin
            state  <= IDLE;
            n_reg  <= 9'd0;
            rd_idx <= 9'd0;
            wr_idx <= 9'd0;
            done   <= 1'b0;
            cycles <= 32'd0;
            v1 <= 1'b0; v2 <= 1'b0; v3 <= 1'b0; v4 <= 1'b0;
            v5 <= 1'b0; v6 <= 1'b0; v7 <= 1'b0; v8 <= 1'b0;
        end else begin
            // valid bits just move one stage forward each clock
            v1 <= (state == RUN);     // address sent this clock -> data arrives next clock
            v2 <= v1;
            v3 <= v2;
            v4 <= v3;
            v5 <= v4;
            v6 <= v5;
            v7 <= v6;
            v8 <= v7;

            case (state)
                IDLE: begin
                    if (start_ok) begin
                        n_reg  <= n_samples;
                        rd_idx <= 9'd0;
                        wr_idx <= 9'd0;
                        done   <= 1'b0;
                        cycles <= 32'd0;
                        state  <= RUN;
                    end
                end

                RUN: begin
                    cycles <= cycles + 1;
                    if (rd_idx == n_reg - 1) begin
                        state <= DRAIN;          // last address has just been sent
                    end else begin
                        rd_idx <= rd_idx + 1;
                    end
                    if (v8) wr_idx <= wr_idx + 1;
                end

                DRAIN: begin
                    cycles <= cycles + 1;
                    if (v8) wr_idx <= wr_idx + 1;
                    if (last_write) begin
                        state <= IDLE;
                        done  <= 1'b1;           // all results are in the output buffer
                    end
                end

                default: state <= IDLE;
            endcase
        end
    end

    // ------------------------------------------------------------------
    // Delay line: keeps the last 16 samples.
    // It is cleared at the start of every block, so samples before the
    // block count as 0 (the filter state is cleared for each block).
    // ------------------------------------------------------------------
    always @(posedge clk) begin
        if (start_ok) begin
            for (i = 0; i < 16; i = i + 1) tap[i] <= 16'sd0;
        end else if (v1) begin
            tap[0] <= in_data;                       // newest sample goes in at the front
            for (i = 1; i < 16; i = i + 1) tap[i] <= tap[i-1];   // the others move along
        end
    end

    // ------------------------------------------------------------------
    // Multipliers: every tap times its coefficient (16 bits x 16 bits = 32 bits).
    // 'signed' matters here, so negative numbers multiply correctly.
    // ------------------------------------------------------------------
    always @(posedge clk) begin
        for (i = 0; i < 16; i = i + 1) prod[i] <= tap[i] * coef[i];
    end

    // ------------------------------------------------------------------
    // Adder tree: add the 16 products in 4 levels, with a register after each level.
    // ------------------------------------------------------------------
    always @(posedge clk) begin
        for (i = 0; i < 8; i = i + 1) s1[i] <= prod[2*i] + prod[2*i + 1];
        for (i = 0; i < 4; i = i + 1) s2[i] <= s1[2*i] + s1[2*i + 1];
        for (i = 0; i < 2; i = i + 1) s3[i] <= s2[2*i] + s2[2*i + 1];
        s4 <= s3[0] + s3[1];
    end

    // ------------------------------------------------------------------
    // Last stage: add 0x4000 (rounding), shift right by 15, saturate to 16 bits.
    // The add is done in 37 bits, one more than the sum, so it cannot overflow either.
    // This is the only place where anything is clipped.
    // ------------------------------------------------------------------
    wire signed [36:0] sum37   = {s4[35], s4};         // sign-extend to 37 bits
    wire signed [36:0] rounded = sum37 + 37'sd16384;   // + 0x4000
    wire signed [36:0] shifted = rounded >>> 15;       // arithmetic shift keeps the sign

    always @(posedge clk) begin
        if (shifted > 37'sd32767)        result <= 16'sd32767;
        else if (shifted < -37'sd32768)  result <= -16'sd32768;
        else                             result <= shifted[15:0];
    end

    // ------------------------------------------------------------------
    // Output buffer connections
    // ------------------------------------------------------------------
    assign out_we   = v8;
    assign out_addr = wr_idx[7:0];
    assign out_data = result;

endmodule
