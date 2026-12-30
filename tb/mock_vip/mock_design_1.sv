// STAND-IN for the Vivado block design wrapper design_1_wrapper (same hierarchy path). NOT used in Vivado.
module vip_inner(input logic clk); axi_if IF(clk); endmodule
module vip_mid(input logic clk); vip_inner inst(clk); endmodule
module design_1(input logic aclk, input logic aresetn);
  vip_mid axi_vip_0(aclk);
  wire [31:0] t;
  fir_ip_bd fir_ip_0(.s_axi_aclk(aclk), .s_axi_aresetn(aresetn),
    .s_axi_awaddr(axi_vip_0.inst.IF.awaddr), .s_axi_awvalid(axi_vip_0.inst.IF.awvalid), .s_axi_awready(axi_vip_0.inst.IF.awready),
    .s_axi_wdata(axi_vip_0.inst.IF.wdata), .s_axi_wstrb(axi_vip_0.inst.IF.wstrb), .s_axi_wvalid(axi_vip_0.inst.IF.wvalid), .s_axi_wready(axi_vip_0.inst.IF.wready),
    .s_axi_bresp(axi_vip_0.inst.IF.bresp), .s_axi_bvalid(axi_vip_0.inst.IF.bvalid), .s_axi_bready(axi_vip_0.inst.IF.bready),
    .s_axi_araddr(axi_vip_0.inst.IF.araddr), .s_axi_arvalid(axi_vip_0.inst.IF.arvalid), .s_axi_arready(axi_vip_0.inst.IF.arready),
    .s_axi_rdata(axi_vip_0.inst.IF.rdata), .s_axi_rresp(axi_vip_0.inst.IF.rresp), .s_axi_rvalid(axi_vip_0.inst.IF.rvalid), .s_axi_rready(axi_vip_0.inst.IF.rready));
endmodule
module design_1_wrapper(input logic aclk, input logic aresetn); design_1 design_1_i(aclk, aresetn); endmodule
