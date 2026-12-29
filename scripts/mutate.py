import subprocess, os, concurrent.futures as cf
V=os.getcwd()+"/vectors"
src=open('rtl/fir_ip.v').read()
M = {
 "bram_latency: OUT_BUF data taken a clock early": ("out_rd_q  <= out_mem[s_axi_araddr[9:2]];", "out_rd_q  <= out_mem[s_axi_araddr[9:2] + 8'd1];"),
 "no sign extension on OUT_BUF": ("reg_rdata = {{16{out_rd_q[15]}}, out_rd_q};", "reg_rdata = {16'd0, out_rd_q};"),
 "no sign extension on COEF": ("reg_rdata = {{16{coef[rcoef][15]}}, coef[rcoef]};", "reg_rdata = {16'd0, coef[rcoef]};"),
 "N_SAMPLES range check removed": ("if (w_data_q >= 32'd1 && w_data_q <= 32'd256)", "if (1'b1)"),
 "start while busy not flagged": ("err <= 1'b1;               // start while busy: ignore it, flag it", "err <= 1'b0;"),
 "writes while busy accepted (settings)": ("end else if (!busy_status) begin       // settings can only change while idle", "end else begin"),
 "IN_BUF writes while busy accepted": ("&& !busy_status;\n", ";\n"),
 "soft reset does not clear coefficients": ("                        for (i = 0; i < 16; i = i + 1) coef[i] <= 16'd0;\n                    end else if (w_data_q[0])", "                    end else if (w_data_q[0])"),
 "start wins over soft reset": ("if (w_data_q[1]) begin", "if (w_data_q[1] && !w_data_q[0]) begin"),
 "BVALID dropped without BREADY": ("if (bvalid && s_axi_bready) bvalid <= 1'b0;", "if (bvalid) bvalid <= 1'b0;"),
 "RVALID dropped without RREADY": ("if (rvalid && s_axi_rready) rvalid <= 1'b0;", "if (rvalid) rvalid <= 1'b0;"),
 "done not masked right after start": ("wire done_status = eng_done & ~start_pulse;", "wire done_status = eng_done;"),
 "STATUS bits swapped (done and busy)": ("{29'd0, err, done_status, busy_status}", "{29'd0, err, busy_status, done_status}"),
 "CYCLES wrong offset (0x54)": ("localparam [9:0] W_CYCLES    = 10'h050 >> 2;", "localparam [9:0] W_CYCLES    = 10'h054 >> 2;"),
 "ID value wrong": ("parameter [31:0] ID_VALUE = 32'hF1A00100", "parameter [31:0] ID_VALUE = 32'hF1A00101"),
}
def run(item):
    name,(a,b)=item
    assert src.count(a)==1, f"mutation text not found exactly once: {name} ({src.count(a)})"
    fn="build/muts/m_%d.v"%(abs(hash(name))%100000); open(fn,'w').write(src.replace(a,b))
    exe=fn+".vvp"
    c=subprocess.run(["iverilog","-g2012","-o",exe,"-Ptb_fir_ip.VEC_DIR=\"%s\""%V,"tb/tb_fir_ip.sv",fn,"rtl/fir_engine.v"],capture_output=True,text=True)
    if c.returncode: return name,"COMPILE ERROR "+c.stderr[:200]
    r=subprocess.run(["vvp",exe],capture_output=True,text=True,timeout=300).stdout
    last=[l for l in r.splitlines() if "ALL TESTS PASS" in l or "FAILED" in l or "WATCHDOG" in l]
    return name,(last[-1] if last else "NO RESULT")
with cf.ThreadPoolExecutor(8) as ex:
    res=list(ex.map(run,M.items()))
caught=0
for n,r in res:
    ok = "ALL TESTS PASS" not in r
    caught+=ok
    print(("CAUGHT  " if ok else "MISSED  ")+n+"  ->  "+r)
print(f"\n{caught}/{len(res)} mutations caught")
