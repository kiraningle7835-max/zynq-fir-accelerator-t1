// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VFIR_IP__SYMS_H_
#define VERILATED_VFIR_IP__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vfir_ip.h"

// INCLUDE MODULE CLASSES
#include "Vfir_ip___024root.h"

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES)Vfir_ip__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vfir_ip* const __Vm_modelp;
    VlDeleter __Vm_deleter;
    bool __Vm_didInit = false;

    // MODULE INSTANCE STATE
    Vfir_ip___024root              TOP;

    // CONSTRUCTORS
    Vfir_ip__Syms(VerilatedContext* contextp, const char* namep, Vfir_ip* modelp);
    ~Vfir_ip__Syms();

    // METHODS
    const char* name() { return TOP.name(); }
};

#endif  // guard
