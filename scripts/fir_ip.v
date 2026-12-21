// fir_ip.v
// The whole FIR accelerator IP for project T-1:
//   AXI4-Lite slave  +  register block  +  input buffer  +  output buffer  +  fir_engine
//
// The register map is in docs/regmap.md. This file must match it exactly:
//
//   0x000 CTRL       W   bit 0 start (self-clearing), bit 1 soft reset. Reads return 0.
//   0x004 STATUS     R   bit 0 busy, bit 1 done, bit 2 error (start while busy)
//   0x008 N_SAMPLES  RW  1 to 256, reset value 256
//   0x00C ID         R   0xF1A00100
//   0x010..0x04C COEF[0..15]  RW  low 16 bits used, sign-extended on read
//   0x050 CYCLES     R   clocks from start to done for the last block
//   0x400..0x7FC IN_BUF[0..255]   W   low 16 bits used (reads return 0)
//   0x800..0xBFC OUT_BUF[0..255]  R   sign-extended to 32 bits (writes ignored)
//
// Bus rules used here (also in regmap.md):
//   - Full 32-bit word accesses. The byte strobes (WSTRB) are ignored.
//   - Unused offsets: reads return 0, writes are ignored. The response is always OKAY.
//   - While the engine is busy, writes to N_SAMPLES, COEF and IN_BUF are ignored.
//
// AXI4-Lite handshake rules followed here:
//   - AWREADY and WREADY are independent; the address and the data may arrive in any order.
//   - Once BVALID or RVALID is raised it is held (with stable data) until BREADY or RREADY.
//   - Only one transaction of each kind is in flight, so the slave can never hang the bus.
//
// Read timing: the output buffer is block RAM, which gives its data one clock after the
// address. The read path therefore always takes one extra clock between AR and R.

module fir_ip #(
    parameter [31:0] ID_VALUE = 32'hF1A00100
) (
    input  wire        s_axi_aclk,
    input  wire        s_axi_aresetn,

    // write address channel
    input  wire [11:0] s_axi_awaddr,
    input  wire        s_axi_awvalid,
    output wire        s_axi_awready,
    // write data channel
    input  wire [31:0] s_axi_wdata,
    input  wire [3:0]  s_axi_wstrb,
    input  wire        s_axi_wvalid,
    output wire        s_axi_wready,
    // write response channel
    output wire [1:0]  s_axi_bresp,
    output wire        s_axi_bvalid,
    input  wire        s_axi_bready,
    // read address channel
    input  wire [11:0] s_axi_araddr,
    input  wire        s_axi_arvalid,
    output wire        s_axi_arready,
    // read data channel
    output wire [31:0] s_axi_rdata,
    output wire [1:0]  s_axi_rresp,
    output wire        s_axi_rvalid,
    input  wire        s_axi_rready
);

    // Register offsets, as word numbers (offset / 4). Keep these equal to regmap.md.
    localparam [9:0] W_CTRL      = 10'h000 >> 2;   // 0x000
    localparam [9:0] W_STATUS    = 10'h004 >> 2;   // 0x004
    localparam [9:0] W_NSAMPLES  = 10'h008 >> 2;   // 0x008
    localparam [9:0] W_ID        = 10'h00C >> 2;   // 0x00C
    localparam [9:0] W_COEF0     = 10'h010 >> 2;   // 0x010
    localparam [9:0] W_COEF15    = 10'h04C >> 2;   // 0x04C
    localparam [9:0] W_CYCLES    = 10'h050 >> 2;   // 0x050

    localparam [8:0] N_DEFAULT   = 9'd256;

    wire clk = s_axi_aclk;

    // =========================================================================
    // Write channel
    // =========================================================================
    reg        aw_got, w_got, bvalid;
    reg [11:0] aw_addr_q;
    reg [31:0] w_data_q;

    // Accept the address and the data separately. Never accept a new one while a
    // response is still waiting, or while one of the two is already held.
    assign s_axi_awready = !aw_got && !bvalid;
    assign s_axi_wready  = !w_got  && !bvalid;
    assign s_axi_bresp   = 2'b00;                      // always OKAY
    assign s_axi_bvalid  = bvalid;

    wire do_write = aw_got && w_got && !bvalid;        // both halves are here: perform the write
    wire [9:0] wword = aw_addr_q[11:2];
    wire [3:0] wcoef = wword[3:0] - 4'd4;              // COEF word 4..19 -> index 0..15

    // ---- engine hookup and status ----
    reg         start_pulse;      // one clock, tells the engine to start
    reg         soft_rst;         // one clock, resets the engine and the settings
    reg         err;              // error flag: start while busy
    reg  [8:0]  n_samples;
    reg  [15:0] coef [0:15];

    wire         eng_busy, eng_done;
    wire [31:0]  eng_cycles;

    // Busy and done as software sees them. start_pulse is included so that STATUS is
    // already correct in the clock after the start write (before the engine has moved).
    wire busy_status = eng_busy | start_pulse;
    wire done_status = eng_done & ~start_pulse;

    wire [255:0] coefs_flat = {coef[15], coef[14], coef[13], coef[12],
                               coef[11], coef[10], coef[9],  coef[8],
                               coef[7],  coef[6],  coef[5],  coef[4],
                               coef[3],  coef[2],  coef[1],  coef[0]};

    // ---- buffers (inferred block RAM) ----
    reg [15:0] in_mem  [0:255];
    reg [15:0] out_mem [0:255];
    integer m;
    initial begin
        for (m = 0; m < 256; m = m + 1) begin
            in_mem[m]  = 16'd0;
            out_mem[m] = 16'd0;
        end
    end

    wire        in_wr_hit  = do_write && (aw_addr_q[11:10] == 2'b01) && !busy_status;

    // Engine side of the buffers
    wire [7:0]  eng_in_addr;
    reg  signed [15:0] eng_in_data;
    wire        eng_out_we;
    wire [7:0]  eng_out_addr;
    wire signed [15:0] eng_out_data;

    always @(posedge clk) begin
        // write port of the input buffer (from AXI), read port (to the engine): 1 clock latency
        if (in_wr_hit) in_mem[aw_addr_q[9:2]] <= w_data_q[15:0];
        eng_in_data <= in_mem[eng_in_addr];

        // write port of the output buffer (from the engine)
        if (eng_out_we) out_mem[eng_out_addr] <= eng_out_data;
    end

    // ---- write side: registers ----
    integer i;
    always @(posedge clk) begin
        if (!s_axi_aresetn) begin
            aw_got      <= 1'b0;
            w_got       <= 1'b0;
            bvalid      <= 1'b0;
            aw_addr_q   <= 12'd0;
            w_data_q    <= 32'd0;
            start_pulse <= 1'b0;
            soft_rst    <= 1'b0;
            err         <= 1'b0;
            n_samples   <= N_DEFAULT;
            for (i = 0; i < 16; i = i + 1) coef[i] <= 16'd0;
        end else begin
            start_pulse <= 1'b0;                       // pulses last exactly one clock
            soft_rst    <= 1'b0;

            // accept address and data (in either order, or together)
            if (s_axi_awvalid && s_axi_awready) begin
                aw_got    <= 1'b1;
                aw_addr_q <= s_axi_awaddr;
            end
            if (s_axi_wvalid && s_axi_wready) begin
                w_got    <= 1'b1;
                w_data_q <= s_axi_wdata;
            end

            // perform the write, then raise the response
            if (do_write) begin
                aw_got <= 1'b0;
                w_got  <= 1'b0;
                bvalid <= 1'b1;

                if (wword == W_CTRL) begin
                    if (w_data_q[1]) begin
                        // soft reset wins over start if both bits are written together
                        soft_rst  <= 1'b1;
                        err       <= 1'b0;
                        n_samples <= N_DEFAULT;
                        for (i = 0; i < 16; i = i + 1) coef[i] <= 16'd0;
                    end else if (w_data_q[0]) begin
                        if (busy_status) begin
                            err <= 1'b1;               // start while busy: ignore it, flag it
                        end else begin
                            start_pulse <= 1'b1;
                            err         <= 1'b0;
                        end
                    end
                end else if (!busy_status) begin       // settings can only change while idle
                    if (wword == W_NSAMPLES) begin
                        if (w_data_q >= 32'd1 && w_data_q <= 32'd256)
                            n_samples <= w_data_q[8:0];     // out of range: ignored
                    end else if (wword >= W_COEF0 && wword <= W_COEF15) begin
                        coef[wcoef] <= w_data_q[15:0];
                    end
                end
                // IN_BUF writes are handled by in_wr_hit above; other offsets are ignored
            end

            if (bvalid && s_axi_bready) bvalid <= 1'b0;   // response taken
        end
    end

    // =========================================================================
    // Read channel
    // =========================================================================
    reg         rd_busy, rvalid;
    reg  [11:0] rd_addr_q;
    reg  [15:0] out_rd_q;      // output buffer read data (1 clock after the address)
    reg  [31:0] rdata_q;

    assign s_axi_arready = !rd_busy && !rvalid;
    assign s_axi_rdata   = rdata_q;
    assign s_axi_rresp   = 2'b00;                       // always OKAY
    assign s_axi_rvalid  = rvalid;

    wire [9:0] rword = rd_addr_q[11:2];
    wire [3:0] rcoef = rword[3:0] - 4'd4;              // COEF word 4..19 -> index 0..15

    // What a register read returns (a function of the latched address)
    reg [31:0] reg_rdata;
    always @(*) begin
        reg_rdata = 32'd0;                              // unused offsets read as 0
        if (rd_addr_q[11:10] == 2'b10) begin
            reg_rdata = {{16{out_rd_q[15]}}, out_rd_q};  // OUT_BUF: sign-extended
        end else if (rd_addr_q[11:10] == 2'b00) begin
            if      (rword == W_STATUS)   reg_rdata = {29'd0, err, done_status, busy_status};
            else if (rword == W_NSAMPLES) reg_rdata = {23'd0, n_samples};
            else if (rword == W_ID)       reg_rdata = ID_VALUE;
            else if (rword == W_CYCLES)   reg_rdata = eng_cycles;
            else if (rword >= W_COEF0 && rword <= W_COEF15)
                reg_rdata = {{16{coef[rcoef][15]}}, coef[rcoef]};
            // CTRL reads as 0
        end
        // IN_BUF (0x400 range) reads as 0
    end

    always @(posedge clk) begin
        if (!s_axi_aresetn) begin
            rd_busy   <= 1'b0;
            rvalid    <= 1'b0;
            rd_addr_q <= 12'd0;
            out_rd_q  <= 16'd0;
            rdata_q   <= 32'd0;
        end else begin
            // address accepted: remember it, and start the buffer read (block RAM, 1 clock)
            if (s_axi_arvalid && s_axi_arready) begin
                rd_addr_q <= s_axi_araddr;
                out_rd_q  <= out_mem[s_axi_araddr[9:2]];
                rd_busy   <= 1'b1;
            end
            // one clock later the data is ready: present it and hold it until taken
            if (rd_busy) begin
                rdata_q <= reg_rdata;
                rvalid  <= 1'b1;
                rd_busy <= 1'b0;
            end
            if (rvalid && s_axi_rready) rvalid <= 1'b0;
        end
    end

    // =========================================================================
    // The engine
    // =========================================================================
    fir_engine u_engine (
        .clk       (clk),
        .rst_n     (s_axi_aresetn & ~soft_rst),     // a soft reset also aborts a running block
        .start     (start_pulse),
        .n_samples (n_samples),
        .coefs     (coefs_flat),
        .busy      (eng_busy),
        .done      (eng_done),
        .cycles    (eng_cycles),
        .in_addr   (eng_in_addr),
        .in_data   (eng_in_data),
        .out_we    (eng_out_we),
        .out_addr  (eng_out_addr),
        .out_data  (eng_out_data)
    );

endmodule
