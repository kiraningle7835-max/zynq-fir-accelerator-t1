// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vfir_ip.h for the primary calling header

#include "Vfir_ip__pch.h"
#include "Vfir_ip__Syms.h"
#include "Vfir_ip___024root.h"

void Vfir_ip___024root___ctor_var_reset(Vfir_ip___024root* vlSelf);

Vfir_ip___024root::Vfir_ip___024root(Vfir_ip__Syms* symsp, const char* v__name)
    : VerilatedModule{v__name}
    , vlSymsp{symsp}
 {
    // Reset structure values
    Vfir_ip___024root___ctor_var_reset(this);
}

void Vfir_ip___024root::__Vconfigure(bool first) {
    if (false && first) {}  // Prevent unused
}

Vfir_ip___024root::~Vfir_ip___024root() {
}
