// driver_on_rtl.cpp
// Runs the UNMODIFIED C driver (sw/driver/fir_driver.c) against the real RTL (rtl/fir_ip.v),
// which Verilator turns into a C++ model. This file plays the part of the ARM processor's
// AXI4-Lite master: it provides fir_port_read32 / fir_port_write32 by driving the AXI pins.
//
// Besides checking the outputs, it counts clock cycles on the bus, which gives the
// "cycle counts" for the no-board fallback:
//   - hardware compute  = the CYCLES register (start to done)
//   - end-to-end        = all bus clocks for one fir_run (write input, start, wait, read output)
// These bus cycles assume an ideal master that issues the next access at once. A real ARM core
// reaching the IP through the Zynq GP port needs more clocks per access, so the end-to-end
// number here is a LOWER bound.
//
// Build and run: see scripts/run_tests.sh (needs Verilator and a C++ compiler).

#include <cstdio>
#include <cstdint>
#include <cstring>
#include <string>
#include "Vfir_ip.h"
#include "verilated.h"

extern "C" {
#include "fir_driver.h"
#include "fir_port.h"
#include "fir_ref.h"
#include "vec_io.h"
}

static const uintptr_t BASE = 0x43C00000u;   // a typical Zynq AXI GP0 address; the driver just adds offsets

static Vfir_ip *top;
static uint64_t bus_clocks = 0;
static uint32_t n_reads = 0, n_writes = 0;
static int failures = 0;
static uint64_t outputs_compared = 0;   // total outputs checked bit for bit against expected.hex

static void check(bool ok, const char *what)
{
    if (!ok) { printf("  FAIL: %s\n", what); failures++; }
}

// One clock. Inputs are set while the clock is low and the outputs are settled with eval();
// the handshake is decided from the settled values just before the rising edge.
static void low_phase()  { top->s_axi_aclk = 0; top->eval(); }
static void rising_edge() { top->s_axi_aclk = 1; top->eval(); bus_clocks++; }

extern "C" void fir_port_write32(uintptr_t address, uint32_t value)
{
    n_writes++;
    top->s_axi_awaddr = (uint16_t)((address - BASE) & 0xFFF);
    top->s_axi_wdata = value;
    top->s_axi_wstrb = 0xF;
    top->s_axi_awvalid = 1;
    top->s_axi_wvalid = 1;
    top->s_axi_bready = 1;
    bool aw_pending = true, w_pending = true;
    for (int guard = 0; guard < 1000; guard++) {
        low_phase();
        bool aw_hs = aw_pending && top->s_axi_awready;
        bool w_hs  = w_pending && top->s_axi_wready;
        bool b_hs  = !aw_pending && !w_pending && top->s_axi_bvalid;
        rising_edge();
        if (aw_hs) { aw_pending = false; top->s_axi_awvalid = 0; }
        if (w_hs)  { w_pending = false;  top->s_axi_wvalid = 0; }
        if (b_hs)  { top->s_axi_bready = 0; return; }
    }
    printf("  FAIL: write response never came\n");
    failures++;
}

extern "C" uint32_t fir_port_read32(uintptr_t address)
{
    n_reads++;
    top->s_axi_araddr = (uint16_t)((address - BASE) & 0xFFF);
    top->s_axi_arvalid = 1;
    top->s_axi_rready = 1;
    bool ar_pending = true;
    for (int guard = 0; guard < 1000; guard++) {
        low_phase();
        bool ar_hs = ar_pending && top->s_axi_arready;
        bool r_hs  = !ar_pending && top->s_axi_rvalid;
        uint32_t data = top->s_axi_rdata;           // value that is on the bus at this edge
        rising_edge();
        if (ar_hs) { ar_pending = false; top->s_axi_arvalid = 0; }
        if (r_hs)  { top->s_axi_rready = 0; return data; }
    }
    printf("  FAIL: read data never came\n");
    failures++;
    return 0xDEADDEADu;
}

static void test_set(const char *dir, const char *name)
{
    static int16_t in[VEC_MAX_BLOCKS * FIR_BLOCK_LEN];
    static int16_t coef[VEC_MAX_BLOCKS * FIR_NUM_TAPS];
    static int16_t exp[VEC_MAX_BLOCKS * FIR_BLOCK_LEN];
    int16_t out[FIR_BLOCK_LEN];
    char path[512];
    int before = failures;

    snprintf(path, sizeof path, "%s/%s/inputs.hex", dir, name);
    int n_in = vec_read_hex(path, in, VEC_MAX_BLOCKS * FIR_BLOCK_LEN);
    snprintf(path, sizeof path, "%s/%s/coefs.hex", dir, name);
    int n_coef = vec_read_hex(path, coef, VEC_MAX_BLOCKS * FIR_NUM_TAPS);
    snprintf(path, sizeof path, "%s/%s/expected.hex", dir, name);
    int n_exp = vec_read_hex(path, exp, VEC_MAX_BLOCKS * FIR_BLOCK_LEN);
    check(n_in > 0 && n_in == n_exp && n_coef == n_in / FIR_BLOCK_LEN * FIR_NUM_TAPS, "vector files readable");
    if (failures != before) return;

    int blocks = n_in / FIR_BLOCK_LEN;
    for (int b = 0; b < blocks; b++) {
        fir_set_coefs(BASE, &coef[b * FIR_NUM_TAPS]);
        int rc = fir_run(BASE, &in[b * FIR_BLOCK_LEN], out, FIR_BLOCK_LEN);
        check(rc == FIR_OK, "fir_run returns FIR_OK");
        check(memcmp(out, &exp[b * FIR_BLOCK_LEN], sizeof out) == 0, "RTL output matches expected.hex");
        outputs_compared += FIR_BLOCK_LEN;
        check(fir_get_cycles(BASE) == FIR_BLOCK_LEN + 8u, "CYCLES = N + 8");
    }
    printf("%-12s %3d block(s): %s\n", name, blocks, failures == before ? "PASS" : "FAIL");
}

int main(int argc, char **argv)
{
    Verilated::commandArgs(argc, argv);
    const char *dir = (argc > 1) ? argv[1] : "../vectors";
    top = new Vfir_ip;

    // reset
    top->s_axi_awvalid = top->s_axi_wvalid = top->s_axi_arvalid = 0;
    top->s_axi_bready = top->s_axi_rready = 0;
    top->s_axi_aresetn = 0;
    for (int i = 0; i < 5; i++) { low_phase(); rising_edge(); }
    top->s_axi_aresetn = 1;
    for (int i = 0; i < 3; i++) { low_phase(); rising_edge(); }

    check(fir_init(BASE) == FIR_OK, "fir_init OK (ID matches)");
    check(fir_get_base() == BASE, "fir_init records the base address");

    const char *sets[] = { "zeros", "impulse", "saturate", "alternating", "worstcase", "random", "random1000" };
    for (int s = 0; s < 7; s++) test_set(dir, sets[s]);

    // short blocks: the first n outputs of random block 0
    {
        static int16_t in[VEC_MAX_BLOCKS * FIR_BLOCK_LEN], coef[VEC_MAX_BLOCKS * FIR_NUM_TAPS], exp[VEC_MAX_BLOCKS * FIR_BLOCK_LEN];
        char path[512];
        snprintf(path, sizeof path, "%s/random/inputs.hex", dir);   vec_read_hex(path, in, VEC_MAX_BLOCKS * FIR_BLOCK_LEN);
        snprintf(path, sizeof path, "%s/random/coefs.hex", dir);    vec_read_hex(path, coef, VEC_MAX_BLOCKS * FIR_NUM_TAPS);
        snprintf(path, sizeof path, "%s/random/expected.hex", dir); vec_read_hex(path, exp, VEC_MAX_BLOCKS * FIR_BLOCK_LEN);
        int before = failures;
        int sizes[] = { 1, 5, 100 };
        for (int s = 0; s < 3; s++) {
            int16_t out[FIR_BLOCK_LEN];
            fir_set_coefs(BASE, coef);
            check(fir_run(BASE, in, out, sizes[s]) == FIR_OK, "short fir_run");
            check(memcmp(out, exp, (size_t)sizes[s] * sizeof(int16_t)) == 0, "short block matches");
            check(fir_get_cycles(BASE) == (uint32_t)sizes[s] + 8u, "short block CYCLES = N + 8");
        }
        printf("short blocks (N = 1, 5, 100): %s\n", failures == before ? "PASS" : "FAIL");
    }

    // errors: bad argument, and start while busy using the driver's low-level calls
    {
        int before = failures;
        int16_t zeros[FIR_BLOCK_LEN] = {0}, out[FIR_BLOCK_LEN];
        check(fir_load(BASE, zeros, 0) == FIR_ERR_ARG, "n = 0 rejected");
        check(fir_load(BASE, zeros, 257) == FIR_ERR_ARG, "n = 257 rejected");
        check(fir_init(BASE) == FIR_OK, "fir_init (soft reset)");
        check(fir_load(BASE, zeros, FIR_BLOCK_LEN) == FIR_OK, "fir_load");
        fir_start(BASE);
        check((fir_get_status(BASE) & FIR_STATUS_BUSY) != 0, "busy right after start");
        check(fir_run(BASE, zeros, out, 16) == FIR_ERR_BUSY, "fir_run refuses while busy");
        fir_start(BASE);
        check((fir_get_status(BASE) & FIR_STATUS_ERROR) != 0, "start while busy sets the error flag");
        int guard = 0;
        while (!fir_is_done(BASE) && guard++ < 2000) { }
        check(fir_is_done(BASE) == 1, "block finishes");
        check(fir_run(BASE, zeros, out, 16) == FIR_OK, "fir_run works again");
        printf("error handling: %s\n", failures == before ? "PASS" : "FAIL");
    }

    // cost of one 256-sample block, for the report (cycle counts, ideal bus master)
    {
        int16_t in[FIR_BLOCK_LEN] = {0}, out[FIR_BLOCK_LEN];
        check(fir_init(BASE) == FIR_OK, "fir_init");
        uint64_t c0 = bus_clocks; uint32_t r0 = n_reads, w0 = n_writes;
        check(fir_run(BASE, in, out, FIR_BLOCK_LEN) == FIR_OK, "fir_run");
        uint64_t total = bus_clocks - c0;
        uint32_t compute = fir_get_cycles(BASE);
        printf("\nCost of one fir_run, N = 256 (RTL, ideal AXI4-Lite master, cycle counts):\n");
        printf("  hardware compute (CYCLES register): %u clocks\n", compute);
        printf("  bus transactions: %u writes + %u reads (reads include the status polls)\n",
               n_writes - w0, n_reads - r0);
        printf("  end-to-end bus clocks, whole fir_run: %llu clocks\n", (unsigned long long)total);
        printf("  data-movement share of the end-to-end time: %.0f %%\n",
               100.0 * (double)(total - compute) / (double)total);
    }

    printf("\nCorrectness summary: %llu output samples compared bit for bit with the golden model "
           "(expected.hex), %d failure(s)\n", (unsigned long long)outputs_compared, failures);
    if (failures == 0) printf("\nALL DRIVER-ON-RTL TESTS PASS\n");
    else               printf("\n%d failure(s)\n", failures);
    delete top;
    return failures == 0 ? 0 : 1;
}
