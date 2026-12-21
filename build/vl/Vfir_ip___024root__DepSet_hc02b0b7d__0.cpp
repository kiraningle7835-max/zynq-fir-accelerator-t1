// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vfir_ip.h for the primary calling header

#include "Vfir_ip__pch.h"
#include "Vfir_ip___024root.h"

VL_INLINE_OPT void Vfir_ip___024root___ico_sequent__TOP__0(Vfir_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vfir_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfir_ip___024root___ico_sequent__TOP__0\n"); );
    // Body
    vlSelf->fir_ip__DOT____Vcellinp__u_engine__rst_n 
        = ((~ (IData)(vlSelf->fir_ip__DOT__soft_rst)) 
           & (IData)(vlSelf->s_axi_aresetn));
}

void Vfir_ip___024root___eval_ico(Vfir_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vfir_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfir_ip___024root___eval_ico\n"); );
    // Body
    if ((1ULL & vlSelf->__VicoTriggered.word(0U))) {
        Vfir_ip___024root___ico_sequent__TOP__0(vlSelf);
    }
}

void Vfir_ip___024root___eval_triggers__ico(Vfir_ip___024root* vlSelf);

bool Vfir_ip___024root___eval_phase__ico(Vfir_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vfir_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfir_ip___024root___eval_phase__ico\n"); );
    // Init
    CData/*0:0*/ __VicoExecute;
    // Body
    Vfir_ip___024root___eval_triggers__ico(vlSelf);
    __VicoExecute = vlSelf->__VicoTriggered.any();
    if (__VicoExecute) {
        Vfir_ip___024root___eval_ico(vlSelf);
    }
    return (__VicoExecute);
}

void Vfir_ip___024root___eval_act(Vfir_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vfir_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfir_ip___024root___eval_act\n"); );
}

VL_INLINE_OPT void Vfir_ip___024root___nba_sequent__TOP__0(Vfir_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vfir_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfir_ip___024root___nba_sequent__TOP__0\n"); );
    // Init
    CData/*7:0*/ __Vdlyvdim0__fir_ip__DOT__out_mem__v0;
    __Vdlyvdim0__fir_ip__DOT__out_mem__v0 = 0;
    SData/*15:0*/ __Vdlyvval__fir_ip__DOT__out_mem__v0;
    __Vdlyvval__fir_ip__DOT__out_mem__v0 = 0;
    CData/*0:0*/ __Vdlyvset__fir_ip__DOT__out_mem__v0;
    __Vdlyvset__fir_ip__DOT__out_mem__v0 = 0;
    CData/*7:0*/ __Vdlyvdim0__fir_ip__DOT__in_mem__v0;
    __Vdlyvdim0__fir_ip__DOT__in_mem__v0 = 0;
    SData/*15:0*/ __Vdlyvval__fir_ip__DOT__in_mem__v0;
    __Vdlyvval__fir_ip__DOT__in_mem__v0 = 0;
    CData/*0:0*/ __Vdlyvset__fir_ip__DOT__in_mem__v0;
    __Vdlyvset__fir_ip__DOT__in_mem__v0 = 0;
    CData/*0:0*/ __Vdly__fir_ip__DOT__bvalid;
    __Vdly__fir_ip__DOT__bvalid = 0;
    CData/*0:0*/ __Vdlyvset__fir_ip__DOT__coef__v0;
    __Vdlyvset__fir_ip__DOT__coef__v0 = 0;
    CData/*3:0*/ __Vdlyvdim0__fir_ip__DOT__coef__v16;
    __Vdlyvdim0__fir_ip__DOT__coef__v16 = 0;
    SData/*15:0*/ __Vdlyvval__fir_ip__DOT__coef__v16;
    __Vdlyvval__fir_ip__DOT__coef__v16 = 0;
    CData/*0:0*/ __Vdlyvset__fir_ip__DOT__coef__v16;
    __Vdlyvset__fir_ip__DOT__coef__v16 = 0;
    CData/*0:0*/ __Vdlyvset__fir_ip__DOT__coef__v17;
    __Vdlyvset__fir_ip__DOT__coef__v17 = 0;
    CData/*0:0*/ __Vdly__fir_ip__DOT__rd_busy;
    __Vdly__fir_ip__DOT__rd_busy = 0;
    CData/*0:0*/ __Vdly__fir_ip__DOT__rvalid;
    __Vdly__fir_ip__DOT__rvalid = 0;
    CData/*0:0*/ __Vdly__fir_ip__DOT__u_engine__DOT__v1;
    __Vdly__fir_ip__DOT__u_engine__DOT__v1 = 0;
    SData/*8:0*/ __Vdly__fir_ip__DOT__u_engine__DOT__n_reg;
    __Vdly__fir_ip__DOT__u_engine__DOT__n_reg = 0;
    SData/*8:0*/ __Vdly__fir_ip__DOT__u_engine__DOT__rd_idx;
    __Vdly__fir_ip__DOT__u_engine__DOT__rd_idx = 0;
    SData/*8:0*/ __Vdly__fir_ip__DOT__u_engine__DOT__wr_idx;
    __Vdly__fir_ip__DOT__u_engine__DOT__wr_idx = 0;
    IData/*31:0*/ __Vdly__fir_ip__DOT__eng_cycles;
    __Vdly__fir_ip__DOT__eng_cycles = 0;
    CData/*1:0*/ __Vdly__fir_ip__DOT__u_engine__DOT__state;
    __Vdly__fir_ip__DOT__u_engine__DOT__state = 0;
    CData/*0:0*/ __Vdlyvset__fir_ip__DOT__u_engine__DOT__tap__v0;
    __Vdlyvset__fir_ip__DOT__u_engine__DOT__tap__v0 = 0;
    SData/*15:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v16;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v16 = 0;
    CData/*0:0*/ __Vdlyvset__fir_ip__DOT__u_engine__DOT__tap__v16;
    __Vdlyvset__fir_ip__DOT__u_engine__DOT__tap__v16 = 0;
    SData/*15:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v17;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v17 = 0;
    SData/*15:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v18;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v18 = 0;
    SData/*15:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v19;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v19 = 0;
    SData/*15:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v20;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v20 = 0;
    SData/*15:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v21;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v21 = 0;
    SData/*15:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v22;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v22 = 0;
    SData/*15:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v23;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v23 = 0;
    SData/*15:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v24;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v24 = 0;
    SData/*15:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v25;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v25 = 0;
    SData/*15:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v26;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v26 = 0;
    SData/*15:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v27;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v27 = 0;
    SData/*15:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v28;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v28 = 0;
    SData/*15:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v29;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v29 = 0;
    SData/*15:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v30;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v30 = 0;
    SData/*15:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v31;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v31 = 0;
    IData/*31:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v0;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v0 = 0;
    IData/*31:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v1;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v1 = 0;
    IData/*31:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v2;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v2 = 0;
    IData/*31:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v3;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v3 = 0;
    IData/*31:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v4;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v4 = 0;
    IData/*31:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v5;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v5 = 0;
    IData/*31:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v6;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v6 = 0;
    IData/*31:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v7;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v7 = 0;
    IData/*31:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v8;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v8 = 0;
    IData/*31:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v9;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v9 = 0;
    IData/*31:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v10;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v10 = 0;
    IData/*31:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v11;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v11 = 0;
    IData/*31:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v12;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v12 = 0;
    IData/*31:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v13;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v13 = 0;
    IData/*31:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v14;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v14 = 0;
    IData/*31:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v15;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v15 = 0;
    QData/*32:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v0;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v0 = 0;
    QData/*32:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v1;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v1 = 0;
    QData/*32:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v2;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v2 = 0;
    QData/*32:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v3;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v3 = 0;
    QData/*32:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v4;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v4 = 0;
    QData/*32:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v5;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v5 = 0;
    QData/*32:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v6;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v6 = 0;
    QData/*32:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v7;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v7 = 0;
    QData/*33:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__s2__v0;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s2__v0 = 0;
    QData/*33:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__s2__v1;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s2__v1 = 0;
    QData/*33:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__s2__v2;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s2__v2 = 0;
    QData/*33:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__s2__v3;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s2__v3 = 0;
    QData/*34:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__s3__v0;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s3__v0 = 0;
    QData/*34:0*/ __Vdlyvval__fir_ip__DOT__u_engine__DOT__s3__v1;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s3__v1 = 0;
    // Body
    __Vdly__fir_ip__DOT__bvalid = vlSelf->fir_ip__DOT__bvalid;
    __Vdly__fir_ip__DOT__rd_busy = vlSelf->fir_ip__DOT__rd_busy;
    __Vdly__fir_ip__DOT__rvalid = vlSelf->fir_ip__DOT__rvalid;
    __Vdlyvset__fir_ip__DOT__in_mem__v0 = 0U;
    __Vdlyvset__fir_ip__DOT__out_mem__v0 = 0U;
    __Vdlyvset__fir_ip__DOT__u_engine__DOT__tap__v0 = 0U;
    __Vdlyvset__fir_ip__DOT__u_engine__DOT__tap__v16 = 0U;
    __Vdlyvset__fir_ip__DOT__coef__v0 = 0U;
    __Vdlyvset__fir_ip__DOT__coef__v16 = 0U;
    __Vdlyvset__fir_ip__DOT__coef__v17 = 0U;
    __Vdly__fir_ip__DOT__u_engine__DOT__rd_idx = vlSelf->fir_ip__DOT__u_engine__DOT__rd_idx;
    __Vdly__fir_ip__DOT__u_engine__DOT__v1 = vlSelf->fir_ip__DOT__u_engine__DOT__v1;
    __Vdly__fir_ip__DOT__u_engine__DOT__wr_idx = vlSelf->fir_ip__DOT__u_engine__DOT__wr_idx;
    __Vdly__fir_ip__DOT__u_engine__DOT__n_reg = vlSelf->fir_ip__DOT__u_engine__DOT__n_reg;
    __Vdly__fir_ip__DOT__eng_cycles = vlSelf->fir_ip__DOT__eng_cycles;
    __Vdly__fir_ip__DOT__u_engine__DOT__state = vlSelf->fir_ip__DOT__u_engine__DOT__state;
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s3__v0 
        = (0x7ffffffffULL & (VL_EXTENDS_QQ(35,34, vlSelf->fir_ip__DOT__u_engine__DOT__s2
                                           [0U]) + 
                             VL_EXTENDS_QQ(35,34, vlSelf->fir_ip__DOT__u_engine__DOT__s2
                                           [1U])));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s3__v1 
        = (0x7ffffffffULL & (VL_EXTENDS_QQ(35,34, vlSelf->fir_ip__DOT__u_engine__DOT__s2
                                           [2U]) + 
                             VL_EXTENDS_QQ(35,34, vlSelf->fir_ip__DOT__u_engine__DOT__s2
                                           [3U])));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s2__v0 
        = (0x3ffffffffULL & (VL_EXTENDS_QQ(34,33, vlSelf->fir_ip__DOT__u_engine__DOT__s1
                                           [0U]) + 
                             VL_EXTENDS_QQ(34,33, vlSelf->fir_ip__DOT__u_engine__DOT__s1
                                           [1U])));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s2__v1 
        = (0x3ffffffffULL & (VL_EXTENDS_QQ(34,33, vlSelf->fir_ip__DOT__u_engine__DOT__s1
                                           [2U]) + 
                             VL_EXTENDS_QQ(34,33, vlSelf->fir_ip__DOT__u_engine__DOT__s1
                                           [3U])));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s2__v2 
        = (0x3ffffffffULL & (VL_EXTENDS_QQ(34,33, vlSelf->fir_ip__DOT__u_engine__DOT__s1
                                           [4U]) + 
                             VL_EXTENDS_QQ(34,33, vlSelf->fir_ip__DOT__u_engine__DOT__s1
                                           [5U])));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s2__v3 
        = (0x3ffffffffULL & (VL_EXTENDS_QQ(34,33, vlSelf->fir_ip__DOT__u_engine__DOT__s1
                                           [6U]) + 
                             VL_EXTENDS_QQ(34,33, vlSelf->fir_ip__DOT__u_engine__DOT__s1
                                           [7U])));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v0 
        = (0x1ffffffffULL & (VL_EXTENDS_QI(33,32, vlSelf->fir_ip__DOT__u_engine__DOT__prod
                                           [0U]) + 
                             VL_EXTENDS_QI(33,32, vlSelf->fir_ip__DOT__u_engine__DOT__prod
                                           [1U])));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v1 
        = (0x1ffffffffULL & (VL_EXTENDS_QI(33,32, vlSelf->fir_ip__DOT__u_engine__DOT__prod
                                           [2U]) + 
                             VL_EXTENDS_QI(33,32, vlSelf->fir_ip__DOT__u_engine__DOT__prod
                                           [3U])));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v2 
        = (0x1ffffffffULL & (VL_EXTENDS_QI(33,32, vlSelf->fir_ip__DOT__u_engine__DOT__prod
                                           [4U]) + 
                             VL_EXTENDS_QI(33,32, vlSelf->fir_ip__DOT__u_engine__DOT__prod
                                           [5U])));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v3 
        = (0x1ffffffffULL & (VL_EXTENDS_QI(33,32, vlSelf->fir_ip__DOT__u_engine__DOT__prod
                                           [6U]) + 
                             VL_EXTENDS_QI(33,32, vlSelf->fir_ip__DOT__u_engine__DOT__prod
                                           [7U])));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v4 
        = (0x1ffffffffULL & (VL_EXTENDS_QI(33,32, vlSelf->fir_ip__DOT__u_engine__DOT__prod
                                           [8U]) + 
                             VL_EXTENDS_QI(33,32, vlSelf->fir_ip__DOT__u_engine__DOT__prod
                                           [9U])));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v5 
        = (0x1ffffffffULL & (VL_EXTENDS_QI(33,32, vlSelf->fir_ip__DOT__u_engine__DOT__prod
                                           [0xaU]) 
                             + VL_EXTENDS_QI(33,32, 
                                             vlSelf->fir_ip__DOT__u_engine__DOT__prod
                                             [0xbU])));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v6 
        = (0x1ffffffffULL & (VL_EXTENDS_QI(33,32, vlSelf->fir_ip__DOT__u_engine__DOT__prod
                                           [0xcU]) 
                             + VL_EXTENDS_QI(33,32, 
                                             vlSelf->fir_ip__DOT__u_engine__DOT__prod
                                             [0xdU])));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v7 
        = (0x1ffffffffULL & (VL_EXTENDS_QI(33,32, vlSelf->fir_ip__DOT__u_engine__DOT__prod
                                           [0xeU]) 
                             + VL_EXTENDS_QI(33,32, 
                                             vlSelf->fir_ip__DOT__u_engine__DOT__prod
                                             [0xfU])));
    if (((IData)(vlSelf->fir_ip__DOT__do_write) & (
                                                   (~ (IData)(vlSelf->fir_ip__DOT__busy_status)) 
                                                   & (0x400U 
                                                      == 
                                                      (0xc00U 
                                                       & (IData)(vlSelf->fir_ip__DOT__aw_addr_q)))))) {
        __Vdlyvval__fir_ip__DOT__in_mem__v0 = (0xffffU 
                                               & vlSelf->fir_ip__DOT__w_data_q);
        __Vdlyvset__fir_ip__DOT__in_mem__v0 = 1U;
        __Vdlyvdim0__fir_ip__DOT__in_mem__v0 = (0xffU 
                                                & ((IData)(vlSelf->fir_ip__DOT__aw_addr_q) 
                                                   >> 2U));
    }
    if (vlSelf->fir_ip__DOT__u_engine__DOT__v8) {
        __Vdlyvval__fir_ip__DOT__out_mem__v0 = vlSelf->fir_ip__DOT__u_engine__DOT__result;
        __Vdlyvset__fir_ip__DOT__out_mem__v0 = 1U;
        __Vdlyvdim0__fir_ip__DOT__out_mem__v0 = (0xffU 
                                                 & (IData)(vlSelf->fir_ip__DOT__u_engine__DOT__wr_idx));
    }
    if (vlSelf->fir_ip__DOT__u_engine__DOT__start_ok) {
        __Vdlyvset__fir_ip__DOT__u_engine__DOT__tap__v0 = 1U;
    } else if (vlSelf->fir_ip__DOT__u_engine__DOT__v1) {
        __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v16 
            = vlSelf->fir_ip__DOT__eng_in_data;
        __Vdlyvset__fir_ip__DOT__u_engine__DOT__tap__v16 = 1U;
        __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v17 
            = vlSelf->fir_ip__DOT__u_engine__DOT__tap
            [0U];
        __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v18 
            = vlSelf->fir_ip__DOT__u_engine__DOT__tap
            [1U];
        __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v19 
            = vlSelf->fir_ip__DOT__u_engine__DOT__tap
            [2U];
        __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v20 
            = vlSelf->fir_ip__DOT__u_engine__DOT__tap
            [3U];
        __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v21 
            = vlSelf->fir_ip__DOT__u_engine__DOT__tap
            [4U];
        __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v22 
            = vlSelf->fir_ip__DOT__u_engine__DOT__tap
            [5U];
        __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v23 
            = vlSelf->fir_ip__DOT__u_engine__DOT__tap
            [6U];
        __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v24 
            = vlSelf->fir_ip__DOT__u_engine__DOT__tap
            [7U];
        __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v25 
            = vlSelf->fir_ip__DOT__u_engine__DOT__tap
            [8U];
        __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v26 
            = vlSelf->fir_ip__DOT__u_engine__DOT__tap
            [9U];
        __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v27 
            = vlSelf->fir_ip__DOT__u_engine__DOT__tap
            [0xaU];
        __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v28 
            = vlSelf->fir_ip__DOT__u_engine__DOT__tap
            [0xbU];
        __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v29 
            = vlSelf->fir_ip__DOT__u_engine__DOT__tap
            [0xcU];
        __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v30 
            = vlSelf->fir_ip__DOT__u_engine__DOT__tap
            [0xdU];
        __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v31 
            = vlSelf->fir_ip__DOT__u_engine__DOT__tap
            [0xeU];
    }
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v0 
        = VL_MULS_III(32, VL_EXTENDS_II(32,16, vlSelf->fir_ip__DOT__u_engine__DOT__tap
                                        [0U]), VL_EXTENDS_II(32,16, 
                                                             vlSelf->fir_ip__DOT__u_engine__DOT__coef
                                                             [0U]));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v1 
        = VL_MULS_III(32, VL_EXTENDS_II(32,16, vlSelf->fir_ip__DOT__u_engine__DOT__tap
                                        [1U]), VL_EXTENDS_II(32,16, 
                                                             vlSelf->fir_ip__DOT__u_engine__DOT__coef
                                                             [1U]));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v2 
        = VL_MULS_III(32, VL_EXTENDS_II(32,16, vlSelf->fir_ip__DOT__u_engine__DOT__tap
                                        [2U]), VL_EXTENDS_II(32,16, 
                                                             vlSelf->fir_ip__DOT__u_engine__DOT__coef
                                                             [2U]));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v3 
        = VL_MULS_III(32, VL_EXTENDS_II(32,16, vlSelf->fir_ip__DOT__u_engine__DOT__tap
                                        [3U]), VL_EXTENDS_II(32,16, 
                                                             vlSelf->fir_ip__DOT__u_engine__DOT__coef
                                                             [3U]));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v4 
        = VL_MULS_III(32, VL_EXTENDS_II(32,16, vlSelf->fir_ip__DOT__u_engine__DOT__tap
                                        [4U]), VL_EXTENDS_II(32,16, 
                                                             vlSelf->fir_ip__DOT__u_engine__DOT__coef
                                                             [4U]));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v5 
        = VL_MULS_III(32, VL_EXTENDS_II(32,16, vlSelf->fir_ip__DOT__u_engine__DOT__tap
                                        [5U]), VL_EXTENDS_II(32,16, 
                                                             vlSelf->fir_ip__DOT__u_engine__DOT__coef
                                                             [5U]));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v6 
        = VL_MULS_III(32, VL_EXTENDS_II(32,16, vlSelf->fir_ip__DOT__u_engine__DOT__tap
                                        [6U]), VL_EXTENDS_II(32,16, 
                                                             vlSelf->fir_ip__DOT__u_engine__DOT__coef
                                                             [6U]));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v7 
        = VL_MULS_III(32, VL_EXTENDS_II(32,16, vlSelf->fir_ip__DOT__u_engine__DOT__tap
                                        [7U]), VL_EXTENDS_II(32,16, 
                                                             vlSelf->fir_ip__DOT__u_engine__DOT__coef
                                                             [7U]));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v8 
        = VL_MULS_III(32, VL_EXTENDS_II(32,16, vlSelf->fir_ip__DOT__u_engine__DOT__tap
                                        [8U]), VL_EXTENDS_II(32,16, 
                                                             vlSelf->fir_ip__DOT__u_engine__DOT__coef
                                                             [8U]));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v9 
        = VL_MULS_III(32, VL_EXTENDS_II(32,16, vlSelf->fir_ip__DOT__u_engine__DOT__tap
                                        [9U]), VL_EXTENDS_II(32,16, 
                                                             vlSelf->fir_ip__DOT__u_engine__DOT__coef
                                                             [9U]));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v10 
        = VL_MULS_III(32, VL_EXTENDS_II(32,16, vlSelf->fir_ip__DOT__u_engine__DOT__tap
                                        [0xaU]), VL_EXTENDS_II(32,16, 
                                                               vlSelf->fir_ip__DOT__u_engine__DOT__coef
                                                               [0xaU]));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v11 
        = VL_MULS_III(32, VL_EXTENDS_II(32,16, vlSelf->fir_ip__DOT__u_engine__DOT__tap
                                        [0xbU]), VL_EXTENDS_II(32,16, 
                                                               vlSelf->fir_ip__DOT__u_engine__DOT__coef
                                                               [0xbU]));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v12 
        = VL_MULS_III(32, VL_EXTENDS_II(32,16, vlSelf->fir_ip__DOT__u_engine__DOT__tap
                                        [0xcU]), VL_EXTENDS_II(32,16, 
                                                               vlSelf->fir_ip__DOT__u_engine__DOT__coef
                                                               [0xcU]));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v13 
        = VL_MULS_III(32, VL_EXTENDS_II(32,16, vlSelf->fir_ip__DOT__u_engine__DOT__tap
                                        [0xdU]), VL_EXTENDS_II(32,16, 
                                                               vlSelf->fir_ip__DOT__u_engine__DOT__coef
                                                               [0xdU]));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v14 
        = VL_MULS_III(32, VL_EXTENDS_II(32,16, vlSelf->fir_ip__DOT__u_engine__DOT__tap
                                        [0xeU]), VL_EXTENDS_II(32,16, 
                                                               vlSelf->fir_ip__DOT__u_engine__DOT__coef
                                                               [0xeU]));
    __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v15 
        = VL_MULS_III(32, VL_EXTENDS_II(32,16, vlSelf->fir_ip__DOT__u_engine__DOT__tap
                                        [0xfU]), VL_EXTENDS_II(32,16, 
                                                               vlSelf->fir_ip__DOT__u_engine__DOT__coef
                                                               [0xfU]));
    vlSelf->fir_ip__DOT__u_engine__DOT__s4 = (0xfffffffffULL 
                                              & (VL_EXTENDS_QQ(36,35, 
                                                               vlSelf->fir_ip__DOT__u_engine__DOT__s3
                                                               [0U]) 
                                                 + 
                                                 VL_EXTENDS_QQ(36,35, 
                                                               vlSelf->fir_ip__DOT__u_engine__DOT__s3
                                                               [1U])));
    if (vlSelf->fir_ip__DOT____Vcellinp__u_engine__rst_n) {
        __Vdly__fir_ip__DOT__u_engine__DOT__v1 = (1U 
                                                  == (IData)(vlSelf->fir_ip__DOT__u_engine__DOT__state));
        if ((0U == (IData)(vlSelf->fir_ip__DOT__u_engine__DOT__state))) {
            if (vlSelf->fir_ip__DOT__u_engine__DOT__start_ok) {
                __Vdly__fir_ip__DOT__u_engine__DOT__n_reg 
                    = vlSelf->fir_ip__DOT__n_samples;
                __Vdly__fir_ip__DOT__u_engine__DOT__rd_idx = 0U;
                __Vdly__fir_ip__DOT__u_engine__DOT__wr_idx = 0U;
                vlSelf->fir_ip__DOT__eng_done = 0U;
                __Vdly__fir_ip__DOT__eng_cycles = 0U;
                __Vdly__fir_ip__DOT__u_engine__DOT__state = 1U;
            }
        } else if ((1U == (IData)(vlSelf->fir_ip__DOT__u_engine__DOT__state))) {
            __Vdly__fir_ip__DOT__eng_cycles = ((IData)(1U) 
                                               + vlSelf->fir_ip__DOT__eng_cycles);
            if (vlSelf->fir_ip__DOT__u_engine__DOT__v8) {
                __Vdly__fir_ip__DOT__u_engine__DOT__wr_idx 
                    = (0x1ffU & ((IData)(1U) + (IData)(vlSelf->fir_ip__DOT__u_engine__DOT__wr_idx)));
            }
            if (((IData)(vlSelf->fir_ip__DOT__u_engine__DOT__rd_idx) 
                 == ((IData)(vlSelf->fir_ip__DOT__u_engine__DOT__n_reg) 
                     - (IData)(1U)))) {
                __Vdly__fir_ip__DOT__u_engine__DOT__state = 2U;
            } else {
                __Vdly__fir_ip__DOT__u_engine__DOT__rd_idx 
                    = (0x1ffU & ((IData)(1U) + (IData)(vlSelf->fir_ip__DOT__u_engine__DOT__rd_idx)));
            }
        } else if ((2U == (IData)(vlSelf->fir_ip__DOT__u_engine__DOT__state))) {
            __Vdly__fir_ip__DOT__eng_cycles = ((IData)(1U) 
                                               + vlSelf->fir_ip__DOT__eng_cycles);
            if (vlSelf->fir_ip__DOT__u_engine__DOT__v8) {
                __Vdly__fir_ip__DOT__u_engine__DOT__wr_idx 
                    = (0x1ffU & ((IData)(1U) + (IData)(vlSelf->fir_ip__DOT__u_engine__DOT__wr_idx)));
            }
            if (vlSelf->fir_ip__DOT__u_engine__DOT__last_write) {
                __Vdly__fir_ip__DOT__u_engine__DOT__state = 0U;
                vlSelf->fir_ip__DOT__eng_done = 1U;
            }
        } else {
            __Vdly__fir_ip__DOT__u_engine__DOT__state = 0U;
        }
    } else {
        __Vdly__fir_ip__DOT__u_engine__DOT__state = 0U;
        __Vdly__fir_ip__DOT__u_engine__DOT__n_reg = 0U;
        __Vdly__fir_ip__DOT__u_engine__DOT__rd_idx = 0U;
        __Vdly__fir_ip__DOT__u_engine__DOT__wr_idx = 0U;
        vlSelf->fir_ip__DOT__eng_done = 0U;
        __Vdly__fir_ip__DOT__eng_cycles = 0U;
        __Vdly__fir_ip__DOT__u_engine__DOT__v1 = 0U;
    }
    if (vlSelf->s_axi_aresetn) {
        if (vlSelf->fir_ip__DOT__do_write) {
            __Vdly__fir_ip__DOT__bvalid = 1U;
        }
        if (((IData)(vlSelf->fir_ip__DOT__bvalid) & (IData)(vlSelf->s_axi_bready))) {
            __Vdly__fir_ip__DOT__bvalid = 0U;
        }
        if (((IData)(vlSelf->s_axi_arvalid) & (IData)(vlSelf->s_axi_arready))) {
            vlSelf->fir_ip__DOT__rd_addr_q = vlSelf->s_axi_araddr;
            vlSelf->fir_ip__DOT__out_rd_q = vlSelf->fir_ip__DOT__out_mem
                [(0xffU & ((IData)(vlSelf->s_axi_araddr) 
                           >> 2U))];
            __Vdly__fir_ip__DOT__rd_busy = 1U;
        }
        if (vlSelf->fir_ip__DOT__rd_busy) {
            vlSelf->fir_ip__DOT__rdata_q = vlSelf->fir_ip__DOT__reg_rdata;
            __Vdly__fir_ip__DOT__rvalid = 1U;
            __Vdly__fir_ip__DOT__rd_busy = 0U;
        }
        if (((IData)(vlSelf->fir_ip__DOT__rvalid) & (IData)(vlSelf->s_axi_rready))) {
            __Vdly__fir_ip__DOT__rvalid = 0U;
        }
        vlSelf->fir_ip__DOT__start_pulse = 0U;
        vlSelf->fir_ip__DOT__soft_rst = 0U;
        if (((IData)(vlSelf->s_axi_wvalid) & (IData)(vlSelf->s_axi_wready))) {
            vlSelf->fir_ip__DOT__w_got = 1U;
        }
        if (vlSelf->fir_ip__DOT__do_write) {
            vlSelf->fir_ip__DOT__w_got = 0U;
        }
        if (((IData)(vlSelf->s_axi_awvalid) & (IData)(vlSelf->s_axi_awready))) {
            vlSelf->fir_ip__DOT__aw_got = 1U;
        }
        if (vlSelf->fir_ip__DOT__do_write) {
            vlSelf->fir_ip__DOT__aw_got = 0U;
            if ((0U == (0x3ffU & ((IData)(vlSelf->fir_ip__DOT__aw_addr_q) 
                                  >> 2U)))) {
                if ((2U & vlSelf->fir_ip__DOT__w_data_q)) {
                    vlSelf->fir_ip__DOT__soft_rst = 1U;
                    vlSelf->fir_ip__DOT__err = 0U;
                    vlSelf->fir_ip__DOT__n_samples = 0x100U;
                    __Vdlyvset__fir_ip__DOT__coef__v0 = 1U;
                } else if ((1U & vlSelf->fir_ip__DOT__w_data_q)) {
                    if (vlSelf->fir_ip__DOT__busy_status) {
                        vlSelf->fir_ip__DOT__err = 1U;
                    } else {
                        vlSelf->fir_ip__DOT__start_pulse = 1U;
                        vlSelf->fir_ip__DOT__err = 0U;
                    }
                }
            } else if ((1U & (~ (IData)(vlSelf->fir_ip__DOT__busy_status)))) {
                if ((2U == (0x3ffU & ((IData)(vlSelf->fir_ip__DOT__aw_addr_q) 
                                      >> 2U)))) {
                    if (((1U <= vlSelf->fir_ip__DOT__w_data_q) 
                         & (0x100U >= vlSelf->fir_ip__DOT__w_data_q))) {
                        vlSelf->fir_ip__DOT__n_samples 
                            = (0x1ffU & vlSelf->fir_ip__DOT__w_data_q);
                    }
                } else if (((4U <= (0x3ffU & ((IData)(vlSelf->fir_ip__DOT__aw_addr_q) 
                                              >> 2U))) 
                            & (0x13U >= (0x3ffU & ((IData)(vlSelf->fir_ip__DOT__aw_addr_q) 
                                                   >> 2U))))) {
                    __Vdlyvval__fir_ip__DOT__coef__v16 
                        = (0xffffU & vlSelf->fir_ip__DOT__w_data_q);
                    __Vdlyvset__fir_ip__DOT__coef__v16 = 1U;
                    __Vdlyvdim0__fir_ip__DOT__coef__v16 
                        = (0xfU & (((IData)(vlSelf->fir_ip__DOT__aw_addr_q) 
                                    >> 2U) - (IData)(4U)));
                }
            }
        }
        if (((IData)(vlSelf->s_axi_wvalid) & (IData)(vlSelf->s_axi_wready))) {
            vlSelf->fir_ip__DOT__w_data_q = vlSelf->s_axi_wdata;
        }
        if (((IData)(vlSelf->s_axi_awvalid) & (IData)(vlSelf->s_axi_awready))) {
            vlSelf->fir_ip__DOT__aw_addr_q = vlSelf->s_axi_awaddr;
        }
    } else {
        __Vdly__fir_ip__DOT__bvalid = 0U;
        vlSelf->fir_ip__DOT__rd_addr_q = 0U;
        vlSelf->fir_ip__DOT__w_got = 0U;
        vlSelf->fir_ip__DOT__aw_got = 0U;
        vlSelf->fir_ip__DOT__out_rd_q = 0U;
        __Vdly__fir_ip__DOT__rd_busy = 0U;
        __Vdly__fir_ip__DOT__rvalid = 0U;
        vlSelf->fir_ip__DOT__rdata_q = 0U;
        vlSelf->fir_ip__DOT__start_pulse = 0U;
        vlSelf->fir_ip__DOT__soft_rst = 0U;
        vlSelf->fir_ip__DOT__err = 0U;
        vlSelf->fir_ip__DOT__n_samples = 0x100U;
        __Vdlyvset__fir_ip__DOT__coef__v17 = 1U;
        vlSelf->fir_ip__DOT__aw_addr_q = 0U;
        vlSelf->fir_ip__DOT__w_data_q = 0U;
    }
    vlSelf->fir_ip__DOT__u_engine__DOT__s2[0U] = __Vdlyvval__fir_ip__DOT__u_engine__DOT__s2__v0;
    vlSelf->fir_ip__DOT__u_engine__DOT__s2[1U] = __Vdlyvval__fir_ip__DOT__u_engine__DOT__s2__v1;
    vlSelf->fir_ip__DOT__u_engine__DOT__s2[2U] = __Vdlyvval__fir_ip__DOT__u_engine__DOT__s2__v2;
    vlSelf->fir_ip__DOT__u_engine__DOT__s2[3U] = __Vdlyvval__fir_ip__DOT__u_engine__DOT__s2__v3;
    vlSelf->fir_ip__DOT__bvalid = __Vdly__fir_ip__DOT__bvalid;
    vlSelf->fir_ip__DOT__u_engine__DOT__s1[0U] = __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v0;
    vlSelf->fir_ip__DOT__u_engine__DOT__s1[1U] = __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v1;
    vlSelf->fir_ip__DOT__u_engine__DOT__s1[2U] = __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v2;
    vlSelf->fir_ip__DOT__u_engine__DOT__s1[3U] = __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v3;
    vlSelf->fir_ip__DOT__u_engine__DOT__s1[4U] = __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v4;
    vlSelf->fir_ip__DOT__u_engine__DOT__s1[5U] = __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v5;
    vlSelf->fir_ip__DOT__u_engine__DOT__s1[6U] = __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v6;
    vlSelf->fir_ip__DOT__u_engine__DOT__s1[7U] = __Vdlyvval__fir_ip__DOT__u_engine__DOT__s1__v7;
    vlSelf->fir_ip__DOT__u_engine__DOT__prod[0U] = __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v0;
    vlSelf->fir_ip__DOT__u_engine__DOT__prod[1U] = __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v1;
    vlSelf->fir_ip__DOT__u_engine__DOT__prod[2U] = __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v2;
    vlSelf->fir_ip__DOT__u_engine__DOT__prod[3U] = __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v3;
    vlSelf->fir_ip__DOT__u_engine__DOT__prod[4U] = __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v4;
    vlSelf->fir_ip__DOT__u_engine__DOT__prod[5U] = __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v5;
    vlSelf->fir_ip__DOT__u_engine__DOT__prod[6U] = __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v6;
    vlSelf->fir_ip__DOT__u_engine__DOT__prod[7U] = __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v7;
    vlSelf->fir_ip__DOT__u_engine__DOT__prod[8U] = __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v8;
    vlSelf->fir_ip__DOT__u_engine__DOT__prod[9U] = __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v9;
    vlSelf->fir_ip__DOT__u_engine__DOT__prod[0xaU] 
        = __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v10;
    vlSelf->fir_ip__DOT__u_engine__DOT__prod[0xbU] 
        = __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v11;
    vlSelf->fir_ip__DOT__u_engine__DOT__prod[0xcU] 
        = __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v12;
    vlSelf->fir_ip__DOT__u_engine__DOT__prod[0xdU] 
        = __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v13;
    vlSelf->fir_ip__DOT__u_engine__DOT__prod[0xeU] 
        = __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v14;
    vlSelf->fir_ip__DOT__u_engine__DOT__prod[0xfU] 
        = __Vdlyvval__fir_ip__DOT__u_engine__DOT__prod__v15;
    if (__Vdlyvset__fir_ip__DOT__u_engine__DOT__tap__v0) {
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[0U] = 0U;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[1U] = 0U;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[2U] = 0U;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[3U] = 0U;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[4U] = 0U;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[5U] = 0U;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[6U] = 0U;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[7U] = 0U;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[8U] = 0U;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[9U] = 0U;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[0xaU] = 0U;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[0xbU] = 0U;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[0xcU] = 0U;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[0xdU] = 0U;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[0xeU] = 0U;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[0xfU] = 0U;
    }
    if (__Vdlyvset__fir_ip__DOT__u_engine__DOT__tap__v16) {
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[0U] 
            = __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v16;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[1U] 
            = __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v17;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[2U] 
            = __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v18;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[3U] 
            = __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v19;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[4U] 
            = __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v20;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[5U] 
            = __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v21;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[6U] 
            = __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v22;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[7U] 
            = __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v23;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[8U] 
            = __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v24;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[9U] 
            = __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v25;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[0xaU] 
            = __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v26;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[0xbU] 
            = __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v27;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[0xcU] 
            = __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v28;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[0xdU] 
            = __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v29;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[0xeU] 
            = __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v30;
        vlSelf->fir_ip__DOT__u_engine__DOT__tap[0xfU] 
            = __Vdlyvval__fir_ip__DOT__u_engine__DOT__tap__v31;
    }
    vlSelf->fir_ip__DOT__u_engine__DOT__s3[0U] = __Vdlyvval__fir_ip__DOT__u_engine__DOT__s3__v0;
    vlSelf->fir_ip__DOT__u_engine__DOT__s3[1U] = __Vdlyvval__fir_ip__DOT__u_engine__DOT__s3__v1;
    if (__Vdlyvset__fir_ip__DOT__out_mem__v0) {
        vlSelf->fir_ip__DOT__out_mem[__Vdlyvdim0__fir_ip__DOT__out_mem__v0] 
            = __Vdlyvval__fir_ip__DOT__out_mem__v0;
    }
    vlSelf->fir_ip__DOT__rd_busy = __Vdly__fir_ip__DOT__rd_busy;
    vlSelf->fir_ip__DOT__rvalid = __Vdly__fir_ip__DOT__rvalid;
    vlSelf->fir_ip__DOT__u_engine__DOT__n_reg = __Vdly__fir_ip__DOT__u_engine__DOT__n_reg;
    vlSelf->fir_ip__DOT__u_engine__DOT__wr_idx = __Vdly__fir_ip__DOT__u_engine__DOT__wr_idx;
    vlSelf->fir_ip__DOT__eng_cycles = __Vdly__fir_ip__DOT__eng_cycles;
    vlSelf->fir_ip__DOT__u_engine__DOT__state = __Vdly__fir_ip__DOT__u_engine__DOT__state;
    vlSelf->s_axi_bvalid = vlSelf->fir_ip__DOT__bvalid;
    vlSelf->fir_ip__DOT__u_engine__DOT__result = (VL_LTS_IQQ(37, 0x7fffULL, vlSelf->fir_ip__DOT__u_engine__DOT__shifted)
                                                   ? 0x7fffU
                                                   : 
                                                  (VL_GTS_IQQ(37, 0x1fffff8000ULL, vlSelf->fir_ip__DOT__u_engine__DOT__shifted)
                                                    ? 0x8000U
                                                    : 
                                                   (0xffffU 
                                                    & (IData)(vlSelf->fir_ip__DOT__u_engine__DOT__shifted))));
    vlSelf->fir_ip__DOT__eng_in_data = vlSelf->fir_ip__DOT__in_mem
        [(0xffU & (IData)(vlSelf->fir_ip__DOT__u_engine__DOT__rd_idx))];
    vlSelf->s_axi_rdata = vlSelf->fir_ip__DOT__rdata_q;
    vlSelf->s_axi_rvalid = vlSelf->fir_ip__DOT__rvalid;
    vlSelf->s_axi_arready = (1U & (~ ((IData)(vlSelf->fir_ip__DOT__rd_busy) 
                                      | (IData)(vlSelf->fir_ip__DOT__rvalid))));
    vlSelf->fir_ip__DOT__u_engine__DOT__v8 = ((IData)(vlSelf->fir_ip__DOT____Vcellinp__u_engine__rst_n) 
                                              && (IData)(vlSelf->fir_ip__DOT__u_engine__DOT__v7));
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
    vlSelf->fir_ip__DOT__u_engine__DOT__rd_idx = __Vdly__fir_ip__DOT__u_engine__DOT__rd_idx;
    if (__Vdlyvset__fir_ip__DOT__in_mem__v0) {
        vlSelf->fir_ip__DOT__in_mem[__Vdlyvdim0__fir_ip__DOT__in_mem__v0] 
            = __Vdlyvval__fir_ip__DOT__in_mem__v0;
    }
    vlSelf->fir_ip__DOT__do_write = ((IData)(vlSelf->fir_ip__DOT__aw_got) 
                                     & ((~ (IData)(vlSelf->fir_ip__DOT__bvalid)) 
                                        & (IData)(vlSelf->fir_ip__DOT__w_got)));
    if (__Vdlyvset__fir_ip__DOT__coef__v0) {
        vlSelf->fir_ip__DOT__coef[0U] = 0U;
        vlSelf->fir_ip__DOT__coef[1U] = 0U;
        vlSelf->fir_ip__DOT__coef[2U] = 0U;
        vlSelf->fir_ip__DOT__coef[3U] = 0U;
        vlSelf->fir_ip__DOT__coef[4U] = 0U;
        vlSelf->fir_ip__DOT__coef[5U] = 0U;
        vlSelf->fir_ip__DOT__coef[6U] = 0U;
        vlSelf->fir_ip__DOT__coef[7U] = 0U;
        vlSelf->fir_ip__DOT__coef[8U] = 0U;
        vlSelf->fir_ip__DOT__coef[9U] = 0U;
        vlSelf->fir_ip__DOT__coef[0xaU] = 0U;
        vlSelf->fir_ip__DOT__coef[0xbU] = 0U;
        vlSelf->fir_ip__DOT__coef[0xcU] = 0U;
        vlSelf->fir_ip__DOT__coef[0xdU] = 0U;
        vlSelf->fir_ip__DOT__coef[0xeU] = 0U;
        vlSelf->fir_ip__DOT__coef[0xfU] = 0U;
    }
    if (__Vdlyvset__fir_ip__DOT__coef__v16) {
        vlSelf->fir_ip__DOT__coef[__Vdlyvdim0__fir_ip__DOT__coef__v16] 
            = __Vdlyvval__fir_ip__DOT__coef__v16;
    }
    if (__Vdlyvset__fir_ip__DOT__coef__v17) {
        vlSelf->fir_ip__DOT__coef[0U] = 0U;
        vlSelf->fir_ip__DOT__coef[1U] = 0U;
        vlSelf->fir_ip__DOT__coef[2U] = 0U;
        vlSelf->fir_ip__DOT__coef[3U] = 0U;
        vlSelf->fir_ip__DOT__coef[4U] = 0U;
        vlSelf->fir_ip__DOT__coef[5U] = 0U;
        vlSelf->fir_ip__DOT__coef[6U] = 0U;
        vlSelf->fir_ip__DOT__coef[7U] = 0U;
        vlSelf->fir_ip__DOT__coef[8U] = 0U;
        vlSelf->fir_ip__DOT__coef[9U] = 0U;
        vlSelf->fir_ip__DOT__coef[0xaU] = 0U;
        vlSelf->fir_ip__DOT__coef[0xbU] = 0U;
        vlSelf->fir_ip__DOT__coef[0xcU] = 0U;
        vlSelf->fir_ip__DOT__coef[0xdU] = 0U;
        vlSelf->fir_ip__DOT__coef[0xeU] = 0U;
        vlSelf->fir_ip__DOT__coef[0xfU] = 0U;
    }
    vlSelf->fir_ip__DOT__u_engine__DOT__last_write 
        = ((IData)(vlSelf->fir_ip__DOT__u_engine__DOT__v8) 
           & ((IData)(vlSelf->fir_ip__DOT__u_engine__DOT__wr_idx) 
              == ((IData)(vlSelf->fir_ip__DOT__u_engine__DOT__n_reg) 
                  - (IData)(1U))));
    vlSelf->fir_ip__DOT__u_engine__DOT__v7 = ((IData)(vlSelf->fir_ip__DOT____Vcellinp__u_engine__rst_n) 
                                              && (IData)(vlSelf->fir_ip__DOT__u_engine__DOT__v6));
    vlSelf->fir_ip__DOT__u_engine__DOT__start_ok = 
        ((IData)(vlSelf->fir_ip__DOT__start_pulse) 
         & (0U == (IData)(vlSelf->fir_ip__DOT__u_engine__DOT__state)));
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
    vlSelf->s_axi_awready = (1U & ((~ (IData)(vlSelf->fir_ip__DOT__aw_got)) 
                                   & (~ (IData)(vlSelf->fir_ip__DOT__bvalid))));
    vlSelf->s_axi_wready = (1U & ((~ (IData)(vlSelf->fir_ip__DOT__w_got)) 
                                  & (~ (IData)(vlSelf->fir_ip__DOT__bvalid))));
    vlSelf->fir_ip__DOT__u_engine__DOT__v6 = ((IData)(vlSelf->fir_ip__DOT____Vcellinp__u_engine__rst_n) 
                                              && (IData)(vlSelf->fir_ip__DOT__u_engine__DOT__v5));
    vlSelf->fir_ip__DOT__u_engine__DOT__v5 = ((IData)(vlSelf->fir_ip__DOT____Vcellinp__u_engine__rst_n) 
                                              && (IData)(vlSelf->fir_ip__DOT__u_engine__DOT__v4));
    vlSelf->fir_ip__DOT__u_engine__DOT__v4 = ((IData)(vlSelf->fir_ip__DOT____Vcellinp__u_engine__rst_n) 
                                              && (IData)(vlSelf->fir_ip__DOT__u_engine__DOT__v3));
    vlSelf->fir_ip__DOT__u_engine__DOT__v3 = ((IData)(vlSelf->fir_ip__DOT____Vcellinp__u_engine__rst_n) 
                                              && (IData)(vlSelf->fir_ip__DOT__u_engine__DOT__v2));
    vlSelf->fir_ip__DOT__u_engine__DOT__v2 = ((IData)(vlSelf->fir_ip__DOT____Vcellinp__u_engine__rst_n) 
                                              && (IData)(vlSelf->fir_ip__DOT__u_engine__DOT__v1));
    vlSelf->fir_ip__DOT__u_engine__DOT__v1 = __Vdly__fir_ip__DOT__u_engine__DOT__v1;
    vlSelf->fir_ip__DOT____Vcellinp__u_engine__rst_n 
        = ((~ (IData)(vlSelf->fir_ip__DOT__soft_rst)) 
           & (IData)(vlSelf->s_axi_aresetn));
}

void Vfir_ip___024root___eval_nba(Vfir_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vfir_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfir_ip___024root___eval_nba\n"); );
    // Body
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vfir_ip___024root___nba_sequent__TOP__0(vlSelf);
    }
}

void Vfir_ip___024root___eval_triggers__act(Vfir_ip___024root* vlSelf);

bool Vfir_ip___024root___eval_phase__act(Vfir_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vfir_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfir_ip___024root___eval_phase__act\n"); );
    // Init
    VlTriggerVec<1> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vfir_ip___024root___eval_triggers__act(vlSelf);
    __VactExecute = vlSelf->__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelf->__VactTriggered, vlSelf->__VnbaTriggered);
        vlSelf->__VnbaTriggered.thisOr(vlSelf->__VactTriggered);
        Vfir_ip___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Vfir_ip___024root___eval_phase__nba(Vfir_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vfir_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfir_ip___024root___eval_phase__nba\n"); );
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelf->__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vfir_ip___024root___eval_nba(vlSelf);
        vlSelf->__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vfir_ip___024root___dump_triggers__ico(Vfir_ip___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vfir_ip___024root___dump_triggers__nba(Vfir_ip___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vfir_ip___024root___dump_triggers__act(Vfir_ip___024root* vlSelf);
#endif  // VL_DEBUG

void Vfir_ip___024root___eval(Vfir_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vfir_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfir_ip___024root___eval\n"); );
    // Init
    IData/*31:0*/ __VicoIterCount;
    CData/*0:0*/ __VicoContinue;
    IData/*31:0*/ __VnbaIterCount;
    CData/*0:0*/ __VnbaContinue;
    // Body
    __VicoIterCount = 0U;
    vlSelf->__VicoFirstIteration = 1U;
    __VicoContinue = 1U;
    while (__VicoContinue) {
        if (VL_UNLIKELY((0x64U < __VicoIterCount))) {
#ifdef VL_DEBUG
            Vfir_ip___024root___dump_triggers__ico(vlSelf);
#endif
            VL_FATAL_MT("/mnt/c/3dost/T1_week2_submission/rtl/fir_ip.v", 29, "", "Input combinational region did not converge.");
        }
        __VicoIterCount = ((IData)(1U) + __VicoIterCount);
        __VicoContinue = 0U;
        if (Vfir_ip___024root___eval_phase__ico(vlSelf)) {
            __VicoContinue = 1U;
        }
        vlSelf->__VicoFirstIteration = 0U;
    }
    __VnbaIterCount = 0U;
    __VnbaContinue = 1U;
    while (__VnbaContinue) {
        if (VL_UNLIKELY((0x64U < __VnbaIterCount))) {
#ifdef VL_DEBUG
            Vfir_ip___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("/mnt/c/3dost/T1_week2_submission/rtl/fir_ip.v", 29, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelf->__VactIterCount = 0U;
        vlSelf->__VactContinue = 1U;
        while (vlSelf->__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelf->__VactIterCount))) {
#ifdef VL_DEBUG
                Vfir_ip___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("/mnt/c/3dost/T1_week2_submission/rtl/fir_ip.v", 29, "", "Active region did not converge.");
            }
            vlSelf->__VactIterCount = ((IData)(1U) 
                                       + vlSelf->__VactIterCount);
            vlSelf->__VactContinue = 0U;
            if (Vfir_ip___024root___eval_phase__act(vlSelf)) {
                vlSelf->__VactContinue = 1U;
            }
        }
        if (Vfir_ip___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vfir_ip___024root___eval_debug_assertions(Vfir_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vfir_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfir_ip___024root___eval_debug_assertions\n"); );
    // Body
    if (VL_UNLIKELY((vlSelf->s_axi_aclk & 0xfeU))) {
        Verilated::overWidthError("s_axi_aclk");}
    if (VL_UNLIKELY((vlSelf->s_axi_aresetn & 0xfeU))) {
        Verilated::overWidthError("s_axi_aresetn");}
    if (VL_UNLIKELY((vlSelf->s_axi_awaddr & 0xf000U))) {
        Verilated::overWidthError("s_axi_awaddr");}
    if (VL_UNLIKELY((vlSelf->s_axi_awvalid & 0xfeU))) {
        Verilated::overWidthError("s_axi_awvalid");}
    if (VL_UNLIKELY((vlSelf->s_axi_wstrb & 0xf0U))) {
        Verilated::overWidthError("s_axi_wstrb");}
    if (VL_UNLIKELY((vlSelf->s_axi_wvalid & 0xfeU))) {
        Verilated::overWidthError("s_axi_wvalid");}
    if (VL_UNLIKELY((vlSelf->s_axi_bready & 0xfeU))) {
        Verilated::overWidthError("s_axi_bready");}
    if (VL_UNLIKELY((vlSelf->s_axi_araddr & 0xf000U))) {
        Verilated::overWidthError("s_axi_araddr");}
    if (VL_UNLIKELY((vlSelf->s_axi_arvalid & 0xfeU))) {
        Verilated::overWidthError("s_axi_arvalid");}
    if (VL_UNLIKELY((vlSelf->s_axi_rready & 0xfeU))) {
        Verilated::overWidthError("s_axi_rready");}
}
#endif  // VL_DEBUG
