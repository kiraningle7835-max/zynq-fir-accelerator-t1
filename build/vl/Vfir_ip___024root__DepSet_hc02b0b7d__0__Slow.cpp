// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vfir_ip.h for the primary calling header

#include "Vfir_ip__pch.h"
#include "Vfir_ip___024root.h"

VL_ATTR_COLD void Vfir_ip___024root___eval_static(Vfir_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vfir_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfir_ip___024root___eval_static\n"); );
}

VL_ATTR_COLD void Vfir_ip___024root___eval_initial__TOP(Vfir_ip___024root* vlSelf);

VL_ATTR_COLD void Vfir_ip___024root___eval_initial(Vfir_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vfir_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfir_ip___024root___eval_initial\n"); );
    // Body
    Vfir_ip___024root___eval_initial__TOP(vlSelf);
    vlSelf->__Vtrigprevexpr___TOP__s_axi_aclk__0 = vlSelf->s_axi_aclk;
}

VL_ATTR_COLD void Vfir_ip___024root___eval_initial__TOP(Vfir_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vfir_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfir_ip___024root___eval_initial__TOP\n"); );
    // Init
    IData/*31:0*/ fir_ip__DOT__m;
    fir_ip__DOT__m = 0;
    // Body
    fir_ip__DOT__m = 0U;
    while (VL_GTS_III(32, 0x100U, fir_ip__DOT__m)) {
        vlSelf->fir_ip__DOT__in_mem[(0xffU & fir_ip__DOT__m)] = 0U;
        vlSelf->fir_ip__DOT__out_mem[(0xffU & fir_ip__DOT__m)] = 0U;
        fir_ip__DOT__m = ((IData)(1U) + fir_ip__DOT__m);
    }
    vlSelf->s_axi_bresp = 0U;
    vlSelf->s_axi_rresp = 0U;
}

VL_ATTR_COLD void Vfir_ip___024root___eval_final(Vfir_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vfir_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfir_ip___024root___eval_final\n"); );
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vfir_ip___024root___dump_triggers__stl(Vfir_ip___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vfir_ip___024root___eval_phase__stl(Vfir_ip___024root* vlSelf);

VL_ATTR_COLD void Vfir_ip___024root___eval_settle(Vfir_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vfir_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfir_ip___024root___eval_settle\n"); );
    // Init
    IData/*31:0*/ __VstlIterCount;
    CData/*0:0*/ __VstlContinue;
    // Body
    __VstlIterCount = 0U;
    vlSelf->__VstlFirstIteration = 1U;
    __VstlContinue = 1U;
    while (__VstlContinue) {
        if (VL_UNLIKELY((0x64U < __VstlIterCount))) {
#ifdef VL_DEBUG
            Vfir_ip___024root___dump_triggers__stl(vlSelf);
#endif
            VL_FATAL_MT("/mnt/c/3dost/T1_week2_submission/rtl/fir_ip.v", 29, "", "Settle region did not converge.");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        __VstlContinue = 0U;
        if (Vfir_ip___024root___eval_phase__stl(vlSelf)) {
            __VstlContinue = 1U;
        }
        vlSelf->__VstlFirstIteration = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vfir_ip___024root___dump_triggers__stl(Vfir_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vfir_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfir_ip___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VstlTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        VL_DBG_MSGF("         'stl' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vfir_ip___024root___stl_sequent__TOP__0(Vfir_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vfir_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfir_ip___024root___stl_sequent__TOP__0\n"); );
    // Body
    vlSelf->s_axi_bvalid = vlSelf->fir_ip__DOT__bvalid;
    vlSelf->s_axi_rvalid = vlSelf->fir_ip__DOT__rvalid;
    vlSelf->s_axi_rdata = vlSelf->fir_ip__DOT__rdata_q;
    vlSelf->fir_ip__DOT__u_engine__DOT__shifted = (0x1fffffffffULL 
                                                   & VL_SHIFTRS_QQI(37,37,32, 
                                                                    (0x1fffffffffULL 
                                                                     & (0x4000ULL 
                                                                        + 
                                                                        (((QData)((IData)(
                                                                                (1U 
                                                                                & (IData)(
                                                                                (vlSelf->fir_ip__DOT__u_engine__DOT__s4 
                                                                                >> 0x23U))))) 
                                                                          << 0x24U) 
                                                                         | vlSelf->fir_ip__DOT__u_engine__DOT__s4))), 0xfU));
    vlSelf->fir_ip__DOT____Vcellinp__u_engine__rst_n 
        = ((~ (IData)(vlSelf->fir_ip__DOT__soft_rst)) 
           & (IData)(vlSelf->s_axi_aresetn));
    vlSelf->s_axi_awready = (1U & ((~ (IData)(vlSelf->fir_ip__DOT__aw_got)) 
                                   & (~ (IData)(vlSelf->fir_ip__DOT__bvalid))));
    vlSelf->s_axi_wready = (1U & ((~ (IData)(vlSelf->fir_ip__DOT__w_got)) 
                                  & (~ (IData)(vlSelf->fir_ip__DOT__bvalid))));
    vlSelf->fir_ip__DOT__u_engine__DOT__start_ok = 
        ((IData)(vlSelf->fir_ip__DOT__start_pulse) 
         & (0U == (IData)(vlSelf->fir_ip__DOT__u_engine__DOT__state)));
    vlSelf->s_axi_arready = (1U & (~ ((IData)(vlSelf->fir_ip__DOT__rd_busy) 
                                      | (IData)(vlSelf->fir_ip__DOT__rvalid))));
    vlSelf->fir_ip__DOT__do_write = ((IData)(vlSelf->fir_ip__DOT__aw_got) 
                                     & ((~ (IData)(vlSelf->fir_ip__DOT__bvalid)) 
                                        & (IData)(vlSelf->fir_ip__DOT__w_got)));
    vlSelf->fir_ip__DOT__u_engine__DOT__last_write 
        = ((IData)(vlSelf->fir_ip__DOT__u_engine__DOT__v8) 
           & ((IData)(vlSelf->fir_ip__DOT__u_engine__DOT__wr_idx) 
              == ((IData)(vlSelf->fir_ip__DOT__u_engine__DOT__n_reg) 
                  - (IData)(1U))));
    vlSelf->fir_ip__DOT__busy_status = ((0U != (IData)(vlSelf->fir_ip__DOT__u_engine__DOT__state)) 
                                        | (IData)(vlSelf->fir_ip__DOT__start_pulse));
    vlSelf->fir_ip__DOT__u_engine__DOT__coef[0U] = 
        vlSelf->fir_ip__DOT__coef[0U];
    vlSelf->fir_ip__DOT__u_engine__DOT__coef[1U] = 
        vlSelf->fir_ip__DOT__coef[1U];
    vlSelf->fir_ip__DOT__u_engine__DOT__coef[2U] = 
        vlSelf->fir_ip__DOT__coef[2U];
    vlSelf->fir_ip__DOT__u_engine__DOT__coef[3U] = 
        vlSelf->fir_ip__DOT__coef[3U];
    vlSelf->fir_ip__DOT__u_engine__DOT__coef[4U] = 
        vlSelf->fir_ip__DOT__coef[4U];
    vlSelf->fir_ip__DOT__u_engine__DOT__coef[5U] = 
        vlSelf->fir_ip__DOT__coef[5U];
    vlSelf->fir_ip__DOT__u_engine__DOT__coef[6U] = 
        vlSelf->fir_ip__DOT__coef[6U];
    vlSelf->fir_ip__DOT__u_engine__DOT__coef[7U] = 
        vlSelf->fir_ip__DOT__coef[7U];
    vlSelf->fir_ip__DOT__u_engine__DOT__coef[8U] = 
        vlSelf->fir_ip__DOT__coef[8U];
    vlSelf->fir_ip__DOT__u_engine__DOT__coef[9U] = 
        vlSelf->fir_ip__DOT__coef[9U];
    vlSelf->fir_ip__DOT__u_engine__DOT__coef[0xaU] 
        = vlSelf->fir_ip__DOT__coef[0xaU];
    vlSelf->fir_ip__DOT__u_engine__DOT__coef[0xbU] 
        = vlSelf->fir_ip__DOT__coef[0xbU];
    vlSelf->fir_ip__DOT__u_engine__DOT__coef[0xcU] 
        = vlSelf->fir_ip__DOT__coef[0xcU];
    vlSelf->fir_ip__DOT__u_engine__DOT__coef[0xdU] 
        = vlSelf->fir_ip__DOT__coef[0xdU];
    vlSelf->fir_ip__DOT__u_engine__DOT__coef[0xeU] 
        = vlSelf->fir_ip__DOT__coef[0xeU];
    vlSelf->fir_ip__DOT__u_engine__DOT__coef[0xfU] 
        = vlSelf->fir_ip__DOT__coef[0xfU];
    vlSelf->fir_ip__DOT__reg_rdata = 0U;
    if ((2U == (3U & ((IData)(vlSelf->fir_ip__DOT__rd_addr_q) 
                      >> 0xaU)))) {
        vlSelf->fir_ip__DOT__reg_rdata = (((- (IData)(
                                                      (1U 
                                                       & ((IData)(vlSelf->fir_ip__DOT__out_rd_q) 
                                                          >> 0xfU)))) 
                                           << 0x10U) 
                                          | (IData)(vlSelf->fir_ip__DOT__out_rd_q));
    } else if ((0U == (3U & ((IData)(vlSelf->fir_ip__DOT__rd_addr_q) 
                             >> 0xaU)))) {
        if ((1U == (0x3ffU & ((IData)(vlSelf->fir_ip__DOT__rd_addr_q) 
                              >> 2U)))) {
            vlSelf->fir_ip__DOT__reg_rdata = (((IData)(vlSelf->fir_ip__DOT__err) 
                                               << 2U) 
                                              | ((((~ (IData)(vlSelf->fir_ip__DOT__start_pulse)) 
                                                   & (IData)(vlSelf->fir_ip__DOT__eng_done)) 
                                                  << 1U) 
                                                 | (IData)(vlSelf->fir_ip__DOT__busy_status)));
        } else if ((2U == (0x3ffU & ((IData)(vlSelf->fir_ip__DOT__rd_addr_q) 
                                     >> 2U)))) {
            vlSelf->fir_ip__DOT__reg_rdata = vlSelf->fir_ip__DOT__n_samples;
        } else if ((3U == (0x3ffU & ((IData)(vlSelf->fir_ip__DOT__rd_addr_q) 
                                     >> 2U)))) {
            vlSelf->fir_ip__DOT__reg_rdata = 0xf1a00100U;
        } else if ((0x14U == (0x3ffU & ((IData)(vlSelf->fir_ip__DOT__rd_addr_q) 
                                        >> 2U)))) {
            vlSelf->fir_ip__DOT__reg_rdata = vlSelf->fir_ip__DOT__eng_cycles;
        } else if (((4U <= (0x3ffU & ((IData)(vlSelf->fir_ip__DOT__rd_addr_q) 
                                      >> 2U))) & (0x13U 
                                                  >= 
                                                  (0x3ffU 
                                                   & ((IData)(vlSelf->fir_ip__DOT__rd_addr_q) 
                                                      >> 2U))))) {
            vlSelf->fir_ip__DOT__reg_rdata = (((- (IData)(
                                                          (1U 
                                                           & (vlSelf->fir_ip__DOT__coef
                                                              [
                                                              (0xfU 
                                                               & (((IData)(vlSelf->fir_ip__DOT__rd_addr_q) 
                                                                   >> 2U) 
                                                                  - (IData)(4U)))] 
                                                              >> 0xfU)))) 
                                               << 0x10U) 
                                              | vlSelf->fir_ip__DOT__coef
                                              [(0xfU 
                                                & (((IData)(vlSelf->fir_ip__DOT__rd_addr_q) 
                                                    >> 2U) 
                                                   - (IData)(4U)))]);
        }
    }
}

VL_ATTR_COLD void Vfir_ip___024root___eval_stl(Vfir_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vfir_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfir_ip___024root___eval_stl\n"); );
    // Body
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vfir_ip___024root___stl_sequent__TOP__0(vlSelf);
    }
}

VL_ATTR_COLD void Vfir_ip___024root___eval_triggers__stl(Vfir_ip___024root* vlSelf);

VL_ATTR_COLD bool Vfir_ip___024root___eval_phase__stl(Vfir_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vfir_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfir_ip___024root___eval_phase__stl\n"); );
    // Init
    CData/*0:0*/ __VstlExecute;
    // Body
    Vfir_ip___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = vlSelf->__VstlTriggered.any();
    if (__VstlExecute) {
        Vfir_ip___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vfir_ip___024root___dump_triggers__ico(Vfir_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vfir_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfir_ip___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VicoTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VicoTriggered.word(0U))) {
        VL_DBG_MSGF("         'ico' region trigger index 0 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vfir_ip___024root___dump_triggers__act(Vfir_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vfir_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfir_ip___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VactTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @(posedge s_axi_aclk)\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vfir_ip___024root___dump_triggers__nba(Vfir_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vfir_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfir_ip___024root___dump_triggers__nba\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VnbaTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(posedge s_axi_aclk)\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vfir_ip___024root___ctor_var_reset(Vfir_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vfir_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfir_ip___024root___ctor_var_reset\n"); );
    // Body
    vlSelf->s_axi_aclk = VL_RAND_RESET_I(1);
    vlSelf->s_axi_aresetn = VL_RAND_RESET_I(1);
    vlSelf->s_axi_awaddr = VL_RAND_RESET_I(12);
    vlSelf->s_axi_awvalid = VL_RAND_RESET_I(1);
    vlSelf->s_axi_awready = VL_RAND_RESET_I(1);
    vlSelf->s_axi_wdata = VL_RAND_RESET_I(32);
    vlSelf->s_axi_wstrb = VL_RAND_RESET_I(4);
    vlSelf->s_axi_wvalid = VL_RAND_RESET_I(1);
    vlSelf->s_axi_wready = VL_RAND_RESET_I(1);
    vlSelf->s_axi_bresp = VL_RAND_RESET_I(2);
    vlSelf->s_axi_bvalid = VL_RAND_RESET_I(1);
    vlSelf->s_axi_bready = VL_RAND_RESET_I(1);
    vlSelf->s_axi_araddr = VL_RAND_RESET_I(12);
    vlSelf->s_axi_arvalid = VL_RAND_RESET_I(1);
    vlSelf->s_axi_arready = VL_RAND_RESET_I(1);
    vlSelf->s_axi_rdata = VL_RAND_RESET_I(32);
    vlSelf->s_axi_rresp = VL_RAND_RESET_I(2);
    vlSelf->s_axi_rvalid = VL_RAND_RESET_I(1);
    vlSelf->s_axi_rready = VL_RAND_RESET_I(1);
    vlSelf->fir_ip__DOT__aw_got = VL_RAND_RESET_I(1);
    vlSelf->fir_ip__DOT__w_got = VL_RAND_RESET_I(1);
    vlSelf->fir_ip__DOT__bvalid = VL_RAND_RESET_I(1);
    vlSelf->fir_ip__DOT__aw_addr_q = VL_RAND_RESET_I(12);
    vlSelf->fir_ip__DOT__w_data_q = VL_RAND_RESET_I(32);
    vlSelf->fir_ip__DOT__do_write = VL_RAND_RESET_I(1);
    vlSelf->fir_ip__DOT__start_pulse = VL_RAND_RESET_I(1);
    vlSelf->fir_ip__DOT__soft_rst = VL_RAND_RESET_I(1);
    vlSelf->fir_ip__DOT__err = VL_RAND_RESET_I(1);
    vlSelf->fir_ip__DOT__n_samples = VL_RAND_RESET_I(9);
    for (int __Vi0 = 0; __Vi0 < 16; ++__Vi0) {
        vlSelf->fir_ip__DOT__coef[__Vi0] = VL_RAND_RESET_I(16);
    }
    vlSelf->fir_ip__DOT__eng_done = VL_RAND_RESET_I(1);
    vlSelf->fir_ip__DOT__eng_cycles = VL_RAND_RESET_I(32);
    vlSelf->fir_ip__DOT__busy_status = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 256; ++__Vi0) {
        vlSelf->fir_ip__DOT__in_mem[__Vi0] = VL_RAND_RESET_I(16);
    }
    for (int __Vi0 = 0; __Vi0 < 256; ++__Vi0) {
        vlSelf->fir_ip__DOT__out_mem[__Vi0] = VL_RAND_RESET_I(16);
    }
    vlSelf->fir_ip__DOT__eng_in_data = VL_RAND_RESET_I(16);
    vlSelf->fir_ip__DOT__rd_busy = VL_RAND_RESET_I(1);
    vlSelf->fir_ip__DOT__rvalid = VL_RAND_RESET_I(1);
    vlSelf->fir_ip__DOT__rd_addr_q = VL_RAND_RESET_I(12);
    vlSelf->fir_ip__DOT__out_rd_q = VL_RAND_RESET_I(16);
    vlSelf->fir_ip__DOT__rdata_q = VL_RAND_RESET_I(32);
    vlSelf->fir_ip__DOT__reg_rdata = VL_RAND_RESET_I(32);
    vlSelf->fir_ip__DOT____Vcellinp__u_engine__rst_n = VL_RAND_RESET_I(1);
    vlSelf->fir_ip__DOT__u_engine__DOT__state = VL_RAND_RESET_I(2);
    vlSelf->fir_ip__DOT__u_engine__DOT__n_reg = VL_RAND_RESET_I(9);
    vlSelf->fir_ip__DOT__u_engine__DOT__rd_idx = VL_RAND_RESET_I(9);
    vlSelf->fir_ip__DOT__u_engine__DOT__wr_idx = VL_RAND_RESET_I(9);
    vlSelf->fir_ip__DOT__u_engine__DOT__v1 = VL_RAND_RESET_I(1);
    vlSelf->fir_ip__DOT__u_engine__DOT__v2 = VL_RAND_RESET_I(1);
    vlSelf->fir_ip__DOT__u_engine__DOT__v3 = VL_RAND_RESET_I(1);
    vlSelf->fir_ip__DOT__u_engine__DOT__v4 = VL_RAND_RESET_I(1);
    vlSelf->fir_ip__DOT__u_engine__DOT__v5 = VL_RAND_RESET_I(1);
    vlSelf->fir_ip__DOT__u_engine__DOT__v6 = VL_RAND_RESET_I(1);
    vlSelf->fir_ip__DOT__u_engine__DOT__v7 = VL_RAND_RESET_I(1);
    vlSelf->fir_ip__DOT__u_engine__DOT__v8 = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 16; ++__Vi0) {
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[__Vi0] = VL_RAND_RESET_I(16);
    }
    for (int __Vi0 = 0; __Vi0 < 16; ++__Vi0) {
        vlSelf->fir_ip__DOT__u_engine__DOT__prod[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->fir_ip__DOT__u_engine__DOT__s1[__Vi0] = VL_RAND_RESET_Q(33);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->fir_ip__DOT__u_engine__DOT__s2[__Vi0] = VL_RAND_RESET_Q(34);
    }
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->fir_ip__DOT__u_engine__DOT__s3[__Vi0] = VL_RAND_RESET_Q(35);
    }
    vlSelf->fir_ip__DOT__u_engine__DOT__s4 = VL_RAND_RESET_Q(36);
    vlSelf->fir_ip__DOT__u_engine__DOT__result = VL_RAND_RESET_I(16);
    for (int __Vi0 = 0; __Vi0 < 16; ++__Vi0) {
        vlSelf->fir_ip__DOT__u_engine__DOT__coef[__Vi0] = VL_RAND_RESET_I(16);
    }
    vlSelf->fir_ip__DOT__u_engine__DOT__start_ok = VL_RAND_RESET_I(1);
    vlSelf->fir_ip__DOT__u_engine__DOT__last_write = VL_RAND_RESET_I(1);
    vlSelf->fir_ip__DOT__u_engine__DOT__shifted = VL_RAND_RESET_Q(37);
    vlSelf->__Vtrigprevexpr___TOP__s_axi_aclk__0 = VL_RAND_RESET_I(1);
}
