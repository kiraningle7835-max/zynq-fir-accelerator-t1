// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vfir_ip.h for the primary calling header

#include "Vfir_ip__pch.h"
#include "Vfir_ip__Syms.h"
#include "Vfir_ip___024root.h"

#ifdef VL_DEBUG
VL_ATTR_COLD void Vfir_ip___024root___dump_triggers__ico(Vfir_ip___024root* vlSelf);
#endif  // VL_DEBUG

void Vfir_ip___024root___eval_triggers__ico(Vfir_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vfir_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfir_ip___024root___eval_triggers__ico\n"); );
    // Body
    vlSelf->__VicoTriggered.set(0U, (IData)(vlSelf->__VicoFirstIteration));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vfir_ip___024root___dump_triggers__ico(vlSelf);
    }
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vfir_ip___024root___dump_triggers__act(Vfir_ip___024root* vlSelf);
#endif  // VL_DEBUG

void Vfir_ip___024root___eval_triggers__act(Vfir_ip___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vfir_ip__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfir_ip___024root___eval_triggers__act\n"); );
    // Body
    vlSelf->__VactTriggered.set(0U, ((IData)(vlSelf->s_axi_aclk) 
                                     & (~ (IData)(vlSelf->__Vtrigprevexpr___TOP__s_axi_aclk__0))));
    vlSelf->__Vtrigprevexpr___TOP__s_axi_aclk__0 = vlSelf->s_axi_aclk;
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vfir_ip___024root___dump_triggers__act(vlSelf);
    }
#endif
}
