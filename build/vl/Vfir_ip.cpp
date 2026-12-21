// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vfir_ip__pch.h"

//============================================================
// Constructors

Vfir_ip::Vfir_ip(VerilatedContext* _vcontextp__, const char* _vcname__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vfir_ip__Syms(contextp(), _vcname__, this)}
    , s_axi_aclk{vlSymsp->TOP.s_axi_aclk}
    , s_axi_aresetn{vlSymsp->TOP.s_axi_aresetn}
    , s_axi_awvalid{vlSymsp->TOP.s_axi_awvalid}
    , s_axi_awready{vlSymsp->TOP.s_axi_awready}
    , s_axi_wstrb{vlSymsp->TOP.s_axi_wstrb}
    , s_axi_wvalid{vlSymsp->TOP.s_axi_wvalid}
    , s_axi_wready{vlSymsp->TOP.s_axi_wready}
    , s_axi_bresp{vlSymsp->TOP.s_axi_bresp}
    , s_axi_bvalid{vlSymsp->TOP.s_axi_bvalid}
    , s_axi_bready{vlSymsp->TOP.s_axi_bready}
    , s_axi_arvalid{vlSymsp->TOP.s_axi_arvalid}
    , s_axi_arready{vlSymsp->TOP.s_axi_arready}
    , s_axi_rresp{vlSymsp->TOP.s_axi_rresp}
    , s_axi_rvalid{vlSymsp->TOP.s_axi_rvalid}
    , s_axi_rready{vlSymsp->TOP.s_axi_rready}
    , s_axi_awaddr{vlSymsp->TOP.s_axi_awaddr}
    , s_axi_araddr{vlSymsp->TOP.s_axi_araddr}
    , s_axi_wdata{vlSymsp->TOP.s_axi_wdata}
    , s_axi_rdata{vlSymsp->TOP.s_axi_rdata}
    , rootp{&(vlSymsp->TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vfir_ip::Vfir_ip(const char* _vcname__)
    : Vfir_ip(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vfir_ip::~Vfir_ip() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vfir_ip___024root___eval_debug_assertions(Vfir_ip___024root* vlSelf);
#endif  // VL_DEBUG
void Vfir_ip___024root___eval_static(Vfir_ip___024root* vlSelf);
void Vfir_ip___024root___eval_initial(Vfir_ip___024root* vlSelf);
void Vfir_ip___024root___eval_settle(Vfir_ip___024root* vlSelf);
void Vfir_ip___024root___eval(Vfir_ip___024root* vlSelf);

void Vfir_ip::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vfir_ip::eval_step\n"); );
#ifdef VL_DEBUG
    // Debug assertions
    Vfir_ip___024root___eval_debug_assertions(&(vlSymsp->TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
    if (VL_UNLIKELY(!vlSymsp->__Vm_didInit)) {
        vlSymsp->__Vm_didInit = true;
        VL_DEBUG_IF(VL_DBG_MSGF("+ Initial\n"););
        Vfir_ip___024root___eval_static(&(vlSymsp->TOP));
        Vfir_ip___024root___eval_initial(&(vlSymsp->TOP));
        Vfir_ip___024root___eval_settle(&(vlSymsp->TOP));
    }
    VL_DEBUG_IF(VL_DBG_MSGF("+ Eval\n"););
    Vfir_ip___024root___eval(&(vlSymsp->TOP));
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

//============================================================
// Events and timing
bool Vfir_ip::eventsPending() { return false; }

uint64_t Vfir_ip::nextTimeSlot() {
    VL_FATAL_MT(__FILE__, __LINE__, "", "%Error: No delays in the design");
    return 0;
}

//============================================================
// Utilities

const char* Vfir_ip::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

void Vfir_ip___024root___eval_final(Vfir_ip___024root* vlSelf);

VL_ATTR_COLD void Vfir_ip::final() {
    Vfir_ip___024root___eval_final(&(vlSymsp->TOP));
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vfir_ip::hierName() const { return vlSymsp->name(); }
const char* Vfir_ip::modelName() const { return "Vfir_ip"; }
unsigned Vfir_ip::threads() const { return 1; }
void Vfir_ip::prepareClone() const { contextp()->prepareClone(); }
void Vfir_ip::atClone() const {
    contextp()->threadPoolpOnClone();
}

//============================================================
// Trace configuration

VL_ATTR_COLD void Vfir_ip::trace(VerilatedVcdC* tfp, int levels, int options) {
    vl_fatal(__FILE__, __LINE__, __FILE__,"'Vfir_ip::trace()' called on model that was Verilated without --trace option");
}
