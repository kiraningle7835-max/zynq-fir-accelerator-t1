// STAND-IN for the AMD AXI VIP packages (same names and task signatures as the real ones). NOT used in Vivado.
package axi_vip_pkg; typedef enum logic [1:0] {XIL_AXI_RESP_OKAY=0, XIL_AXI_RESP_EXOKAY=1, XIL_AXI_RESP_SLVERR=2, XIL_AXI_RESP_DECERR=3} xil_axi_resp_t; endpackage
package design_1_axi_vip_0_0_pkg;
  import axi_vip_pkg::*;
  class design_1_axi_vip_0_0_mst_t;
    virtual axi_if vif;
    function new(string n, virtual axi_if v); vif = v; endfunction
    function void start_master(); endfunction
    task AXI4LITE_WRITE_BURST(input logic [31:0] addr, input int prot, input logic [31:0] data, output xil_axi_resp_t resp);
      @(posedge vif.clk); vif.awaddr<=addr[11:0]; vif.awvalid<=1; vif.wdata<=data; vif.wvalid<=1;
      fork
        begin do @(posedge vif.clk); while(!vif.awready); vif.awvalid<=0; end
        begin do @(posedge vif.clk); while(!vif.wready); vif.wvalid<=0; end
      join
      vif.bready<=1; do @(posedge vif.clk); while(!vif.bvalid); vif.bready<=0; resp = xil_axi_resp_t'(vif.bresp);
    endtask
    task AXI4LITE_READ_BURST(input logic [31:0] addr, input int prot, output logic [31:0] data, output xil_axi_resp_t resp);
      @(posedge vif.clk); vif.araddr<=addr[11:0]; vif.arvalid<=1;
      do @(posedge vif.clk); while(!vif.arready); vif.arvalid<=0;
      vif.rready<=1; do @(posedge vif.clk); while(!vif.rvalid); data = vif.rdata; resp = xil_axi_resp_t'(vif.rresp); vif.rready<=0;
    endtask
  endclass
endpackage
