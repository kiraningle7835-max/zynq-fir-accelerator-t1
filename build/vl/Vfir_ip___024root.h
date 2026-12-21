// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vfir_ip.h for the primary calling header

#ifndef VERILATED_VFIR_IP___024ROOT_H_
#define VERILATED_VFIR_IP___024ROOT_H_  // guard

#include "verilated.h"


class Vfir_ip__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vfir_ip___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        VL_IN8(s_axi_aclk,0,0);
        VL_IN8(s_axi_aresetn,0,0);
        VL_IN8(s_axi_awvalid,0,0);
        VL_OUT8(s_axi_awready,0,0);
        VL_IN8(s_axi_wstrb,3,0);
        VL_IN8(s_axi_wvalid,0,0);
        VL_OUT8(s_axi_wready,0,0);
        VL_OUT8(s_axi_bresp,1,0);
        VL_OUT8(s_axi_bvalid,0,0);
        VL_IN8(s_axi_bready,0,0);
        VL_IN8(s_axi_arvalid,0,0);
        VL_OUT8(s_axi_arready,0,0);
        VL_OUT8(s_axi_rresp,1,0);
        VL_OUT8(s_axi_rvalid,0,0);
        VL_IN8(s_axi_rready,0,0);
        CData/*0:0*/ fir_ip__DOT__aw_got;
        CData/*0:0*/ fir_ip__DOT__w_got;
        CData/*0:0*/ fir_ip__DOT__bvalid;
        CData/*0:0*/ fir_ip__DOT__do_write;
        CData/*0:0*/ fir_ip__DOT__start_pulse;
        CData/*0:0*/ fir_ip__DOT__soft_rst;
        CData/*0:0*/ fir_ip__DOT__err;
        CData/*0:0*/ fir_ip__DOT__eng_done;
        CData/*0:0*/ fir_ip__DOT__busy_status;
        CData/*0:0*/ fir_ip__DOT__rd_busy;
        CData/*0:0*/ fir_ip__DOT__rvalid;
        CData/*0:0*/ fir_ip__DOT____Vcellinp__u_engine__rst_n;
        CData/*1:0*/ fir_ip__DOT__u_engine__DOT__state;
        CData/*0:0*/ fir_ip__DOT__u_engine__DOT__v1;
        CData/*0:0*/ fir_ip__DOT__u_engine__DOT__v2;
        CData/*0:0*/ fir_ip__DOT__u_engine__DOT__v3;
        CData/*0:0*/ fir_ip__DOT__u_engine__DOT__v4;
        CData/*0:0*/ fir_ip__DOT__u_engine__DOT__v5;
        CData/*0:0*/ fir_ip__DOT__u_engine__DOT__v6;
        CData/*0:0*/ fir_ip__DOT__u_engine__DOT__v7;
        CData/*0:0*/ fir_ip__DOT__u_engine__DOT__v8;
        CData/*0:0*/ fir_ip__DOT__u_engine__DOT__start_ok;
        CData/*0:0*/ fir_ip__DOT__u_engine__DOT__last_write;
        CData/*0:0*/ __VstlFirstIteration;
        CData/*0:0*/ __VicoFirstIteration;
        CData/*0:0*/ __Vtrigprevexpr___TOP__s_axi_aclk__0;
        CData/*0:0*/ __VactContinue;
        VL_IN16(s_axi_awaddr,11,0);
        VL_IN16(s_axi_araddr,11,0);
        SData/*11:0*/ fir_ip__DOT__aw_addr_q;
        SData/*8:0*/ fir_ip__DOT__n_samples;
        SData/*15:0*/ fir_ip__DOT__eng_in_data;
        SData/*11:0*/ fir_ip__DOT__rd_addr_q;
        SData/*15:0*/ fir_ip__DOT__out_rd_q;
        SData/*8:0*/ fir_ip__DOT__u_engine__DOT__n_reg;
        SData/*8:0*/ fir_ip__DOT__u_engine__DOT__rd_idx;
        SData/*8:0*/ fir_ip__DOT__u_engine__DOT__wr_idx;
        SData/*15:0*/ fir_ip__DOT__u_engine__DOT__result;
        VL_IN(s_axi_wdata,31,0);
        VL_OUT(s_axi_rdata,31,0);
        IData/*31:0*/ fir_ip__DOT__w_data_q;
        IData/*31:0*/ fir_ip__DOT__eng_cycles;
        IData/*31:0*/ fir_ip__DOT__rdata_q;
        IData/*31:0*/ fir_ip__DOT__reg_rdata;
        IData/*31:0*/ __VactIterCount;
        QData/*35:0*/ fir_ip__DOT__u_engine__DOT__s4;
        QData/*36:0*/ fir_ip__DOT__u_engine__DOT__shifted;
        VlUnpacked<SData/*15:0*/, 16> fir_ip__DOT__coef;
        VlUnpacked<SData/*15:0*/, 256> fir_ip__DOT__in_mem;
    };
    struct {
        VlUnpacked<SData/*15:0*/, 256> fir_ip__DOT__out_mem;
        VlUnpacked<SData/*15:0*/, 16> fir_ip__DOT__u_engine__DOT__tap;
        VlUnpacked<IData/*31:0*/, 16> fir_ip__DOT__u_engine__DOT__prod;
        VlUnpacked<QData/*32:0*/, 8> fir_ip__DOT__u_engine__DOT__s1;
        VlUnpacked<QData/*33:0*/, 4> fir_ip__DOT__u_engine__DOT__s2;
        VlUnpacked<QData/*34:0*/, 2> fir_ip__DOT__u_engine__DOT__s3;
        VlUnpacked<SData/*15:0*/, 16> fir_ip__DOT__u_engine__DOT__coef;
    };
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<1> __VicoTriggered;
    VlTriggerVec<1> __VactTriggered;
    VlTriggerVec<1> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vfir_ip__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vfir_ip___024root(Vfir_ip__Syms* symsp, const char* v__name);
    ~Vfir_ip___024root();
    VL_UNCOPYABLE(Vfir_ip___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
