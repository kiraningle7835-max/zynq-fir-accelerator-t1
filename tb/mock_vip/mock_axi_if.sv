// STAND-IN for the AMD AXI VIP, for checking tb_vip_fir.sv without Vivado (Verilator 5 only). NOT used in Vivado.
interface axi_if(input logic clk);
  logic [11:0] awaddr=0; logic awvalid=0, awready; logic [31:0] wdata=0; logic [3:0] wstrb=4'hF; logic wvalid=0, wready;
  logic [1:0] bresp; logic bvalid, bready=0; logic [11:0] araddr=0; logic arvalid=0, arready;
  logic [31:0] rdata; logic [1:0] rresp; logic rvalid, rready=0;
endinterface
