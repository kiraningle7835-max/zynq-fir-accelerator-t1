/* test_fir_driver.c
 * Tests the driver (sw/driver/fir_driver.c) against the C model of the IP.
 * The driver source is compiled UNMODIFIED; only the port file changes between
 * this test, the RTL test and the board.
 *
 * Build and run (from the sw/ folder):
 *   gcc -Wall -Wextra -O2 -Idriver -I. -o test_fir_driver sim/test_fir_driver.c sim/fir_ip_model.c \
 *       driver/fir_driver.c fir_ref.c
 *   ./test_fir_driver ../vectors
 */
#include <stdio.h>
#include <string.h>
#include "fir_driver.h"
#include "fir_ip_model.h"
#include "fir_ref.h"
#include "vec_io.h"

#define BASE ((uintptr_t)MODEL_BASE)

static int failures = 0;

static void check(int condition, const char *what)
{
    if (!condition) {
        printf("  FAIL: %s\n", what);
        failures++;
    }
}

/* Run every block of one vector set through the driver and compare with expected.hex. */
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
        check(memcmp(out, &exp[b * FIR_BLOCK_LEN], sizeof out) == 0, "output matches expected.hex");
        check(fir_get_cycles(BASE) == FIR_BLOCK_LEN + 8u, "CYCLES = N + 8");
    }
    printf("%-12s %3d block(s): %s\n", name, blocks, failures == before ? "PASS" : "FAIL");
}

int main(int argc, char **argv)
{
    const char *dir = (argc > 1) ? argv[1] : "../vectors";
    int16_t zeros[FIR_BLOCK_LEN] = {0};
    int16_t out[FIR_BLOCK_LEN];

    /* ---- init ---- */
    model_power_on();
    check(fir_init(BASE) == FIR_OK, "fir_init OK with the right ID");
    check(fir_get_base() == BASE, "fir_init records the base address");
    model_set_id(0x12345678u);
    check(fir_init(BASE) == FIR_ERR_ID, "fir_init reports a wrong ID");
    model_power_on();
    check(fir_init(BASE + 0x1000u) == FIR_ERR_ID, "fir_init reports a wrong base address (reads 0)");
    model_power_on();
    printf("init: %s\n", failures == 0 ? "PASS" : "FAIL");

    /* ---- the vector sets ---- */
    const char *sets[] = { "zeros", "impulse", "saturate", "alternating", "worstcase", "random", "random1000" };
    check(fir_init(BASE) == FIR_OK, "fir_init");
    for (int s = 0; s < 7; s++) test_set(dir, sets[s]);

    /* ---- argument checks: nothing may be written for a bad n ---- */
    int before = failures;
    uint32_t w0 = model_write_count();
    check(fir_load(BASE, zeros, 0) == FIR_ERR_ARG, "fir_load n=0 rejected");
    check(fir_load(BASE, zeros, 257) == FIR_ERR_ARG, "fir_load n=257 rejected");
    check(fir_run(BASE, zeros, out, -1) == FIR_ERR_ARG, "fir_run n=-1 rejected");
    check(model_write_count() == w0, "bad arguments cause no bus writes");
    printf("argument checks: %s\n", failures == before ? "PASS" : "FAIL");

    /* ---- timeout: the IP never finishes ---- */
    before = failures;
    model_power_on();
    check(fir_init(BASE) == FIR_OK, "fir_init");
    model_set_hang(1);
    check(fir_run(BASE, zeros, out, 16) == FIR_ERR_TIMEOUT, "fir_run times out when done never comes");
    model_power_on();
    printf("timeout: %s\n", failures == before ? "PASS" : "FAIL");

    /* ---- busy: fir_run must refuse to start on top of a running block ---- */
    before = failures;
    check(fir_init(BASE) == FIR_OK, "fir_init");
    fir_start(BASE);                                              /* a block is now running */
    check(fir_is_done(BASE) == 0, "fir_is_done is 0 while running");
    check(fir_run(BASE, zeros, out, 16) == FIR_ERR_BUSY, "fir_run returns FIR_ERR_BUSY while busy");
    fir_start(BASE);                                              /* start while busy */
    check((fir_get_status(BASE) & FIR_STATUS_ERROR) != 0, "start while busy sets the error flag");
    int guard = 0;
    while (!fir_is_done(BASE) && guard++ < 100) { }
    check(fir_is_done(BASE) == 1, "fir_is_done is 1 after the block ends");
    check(fir_run(BASE, zeros, out, 16) == FIR_OK, "fir_run works again after the block ended");
    printf("busy handling: %s\n", failures == before ? "PASS" : "FAIL");

    /* ---- how many bus transactions one block costs (for the report) ---- */
    before = failures;
    model_power_on();
    check(fir_init(BASE) == FIR_OK, "fir_init");
    uint32_t r0 = model_read_count();
    w0 = model_write_count();
    check(fir_run(BASE, zeros, out, FIR_BLOCK_LEN) == FIR_OK, "fir_run");
    uint32_t writes = model_write_count() - w0;
    uint32_t reads = model_read_count() - r0;
    check(writes == 1u + FIR_BLOCK_LEN + 1u, "writes = N_SAMPLES + 256 samples + CTRL");
    printf("one fir_run of 256 samples: %u writes + %u reads (the reads include the status polls)\n",
           (unsigned)writes, (unsigned)reads);
    printf("transaction count: %s\n", failures == before ? "PASS" : "FAIL");

    if (failures == 0) printf("ALL DRIVER TESTS PASS (C model)\n");
    else               printf("%d driver test failure(s)\n", failures);
    return failures == 0 ? 0 : 1;
}
