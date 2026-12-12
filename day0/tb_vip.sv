`timescale 1ns / 1ps

// Day-0 AXI VIP test: the VIP master plays the ARM processor.
// It writes a value to the AXI GPIO TRI register, reads it back, and checks it.

import axi_vip_pkg::*;
import design_1_axi_vip_0_1_pkg::*;   // CHECK: must match your VIP IP name (design_1_axi_vip_0_1)

module tb_vip;

  localparam [31:0] GPIO_BASE = 32'h4000_0000;
  localparam [31:0] GPIO_TRI  = GPIO_BASE + 32'h4;   // TRI register: read/write, default 0xFFFFFFFF

  reg aclk    = 1'b0;
  reg aresetn = 1'b0;

  // 100 MHz clock
  always #5 aclk = ~aclk;

  // DUT: the block design wrapper
  design_1_wrapper DUT (
    .aclk_0    (aclk),
    .aresetn_0 (aresetn)
  );

  design_1_axi_vip_0_1_mst_t mst_agent;

  xil_axi_resp_t  resp;
  reg [31:0]      rdata;
  integer         t_start, t_end;
  reg [31:0]      cycles;

  initial begin
    // reset
    aresetn = 1'b0;
    repeat (20) @(posedge aclk);
    aresetn = 1'b1;
    repeat (10) @(posedge aclk);

    // start the master agent (hierarchy path: wrapper instance -> design_1_i -> axi_vip_0)
    mst_agent = new("master vip agent", DUT.design_1_i.axi_vip_0.inst.IF);
    mst_agent.start_master();

    // read the reset value of TRI (expect 0xFFFFFFFF)
    mst_agent.AXI4LITE_READ_BURST(GPIO_TRI, 0, rdata, resp);
    $display("[%0t] TRI reset value = 0x%08h, resp = %0d", $time, rdata, resp);

    // write a pattern
    cycles = 0;
    mst_agent.AXI4LITE_WRITE_BURST(GPIO_TRI, 0, 32'hA5A5_A5A5, resp);
    $display("[%0t] Wrote 0xA5A5A5A5, resp = %0d", $time, resp);

    // read it back and count the clock cycles one read takes
    t_start = $time;
    mst_agent.AXI4LITE_READ_BURST(GPIO_TRI, 0, rdata, resp);
    t_end = $time;
    $display("[%0t] Read back 0x%08h, resp = %0d", $time, rdata, resp);
    $display("One AXI4-Lite read took about %0d clock cycles", (t_end - t_start) / 10);

    if (rdata === 32'hA5A5_A5A5)
      $display("PASS: read-back matches written value");
    else
      $display("FAIL: expected 0xA5A5A5A5, got 0x%08h", rdata);

    $finish;
  end

endmodule
