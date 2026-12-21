/* fir_driver.c
 * Driver for the T-1 FIR accelerator. See fir_driver.h for the API.
 *
 * All hardware access goes through fir_port_read32() and fir_port_write32(), so this file
 * is identical in simulation and on the board.
 */
#include "fir_driver.h"
#include "fir_port.h"

static uintptr_t g_base = 0;     /* recorded by fir_init */

static uint32_t reg_read(uintptr_t base, uint32_t offset)
{
    return fir_port_read32(base + offset);
}

static void reg_write(uintptr_t base, uint32_t offset, uint32_t value)
{
    fir_port_write32(base + offset, value);
}

int fir_init(uintptr_t base)
{
    g_base = base;
    reg_write(base, FIR_REG_CTRL, FIR_CTRL_RESET);          /* soft reset */
    if (reg_read(base, FIR_REG_ID) != FIR_ID_VALUE) {
        return FIR_ERR_ID;
    }
    return FIR_OK;
}

void fir_set_coefs(uintptr_t base, const int16_t coefs[FIR_NUM_TAPS])
{
    for (int k = 0; k < FIR_NUM_TAPS; k++) {
        /* A 16-bit signed value goes into a 32-bit word. The cast through int32_t
         * sign-extends it, which is what the register map describes. */
        reg_write(base, FIR_REG_COEF0 + 4u * (uint32_t)k, (uint32_t)(int32_t)coefs[k]);
    }
}

int fir_load(uintptr_t base, const int16_t *samples, int n)
{
    if (n < 1 || n > FIR_MAX_SAMPLES) {
        return FIR_ERR_ARG;
    }
    reg_write(base, FIR_REG_N_SAMPLES, (uint32_t)n);
    for (int i = 0; i < n; i++) {
        reg_write(base, FIR_IN_BUF + 4u * (uint32_t)i, (uint32_t)(int32_t)samples[i]);
    }
    return FIR_OK;
}

void fir_start(uintptr_t base)
{
    reg_write(base, FIR_REG_CTRL, FIR_CTRL_START);
}

int fir_is_done(uintptr_t base)
{
    return (reg_read(base, FIR_REG_STATUS) & FIR_STATUS_DONE) != 0u;
}

void fir_read(uintptr_t base, int16_t *out, int n)
{
    for (int i = 0; i < n; i++) {
        uint32_t word = reg_read(base, FIR_OUT_BUF + 4u * (uint32_t)i);
        out[i] = (int16_t)(uint16_t)(word & 0xFFFFu);       /* low 16 bits are the sample */
    }
}

int fir_run(uintptr_t base, const int16_t *in, int16_t *out, int n)
{
    int rc = fir_load(base, in, n);
    if (rc != FIR_OK) {
        return rc;
    }

    if (reg_read(base, FIR_REG_STATUS) & FIR_STATUS_BUSY) {
        return FIR_ERR_BUSY;                                 /* do not start on top of a running block */
    }
    fir_start(base);

    uint32_t status = 0;
    int polls = 0;
    while (polls < FIR_POLL_LIMIT) {
        status = reg_read(base, FIR_REG_STATUS);
        if (status & FIR_STATUS_DONE) {
            break;
        }
        polls++;
    }
    if (!(status & FIR_STATUS_DONE)) {
        return FIR_ERR_TIMEOUT;
    }
    if (status & FIR_STATUS_ERROR) {
        return FIR_ERR_BUSY;                                 /* the IP flagged a start while busy */
    }

    fir_read(base, out, n);
    return FIR_OK;
}

uint32_t fir_get_status(uintptr_t base) { return reg_read(base, FIR_REG_STATUS); }
uint32_t fir_get_cycles(uintptr_t base) { return reg_read(base, FIR_REG_CYCLES); }
uintptr_t fir_get_base(void)            { return g_base; }
