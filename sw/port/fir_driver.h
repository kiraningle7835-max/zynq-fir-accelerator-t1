/* fir_driver.h
 * Driver for the T-1 FIR accelerator (AXI4-Lite IP).
 *
 * The register offsets below must match docs/regmap.md exactly.
 * scripts/check_regmap.py compares them automatically.
 */
#ifndef FIR_DRIVER_H
#define FIR_DRIVER_H

#include <stdint.h>

/* ---- register map (offsets from the IP base address) ---- */
#define FIR_REG_CTRL        0x000u   /* W   bit 0 start, bit 1 soft reset */
#define FIR_REG_STATUS      0x004u   /* R   bit 0 busy, bit 1 done, bit 2 error */
#define FIR_REG_N_SAMPLES   0x008u   /* RW  1 to 256, reset value 256 */
#define FIR_REG_ID          0x00Cu   /* R   identifies the IP and its version */
#define FIR_REG_COEF0       0x010u   /* RW  COEF[0..15] at 0x010 to 0x04C */
#define FIR_REG_CYCLES      0x050u   /* R   clocks from start to done, last block */
#define FIR_IN_BUF          0x400u   /* W   IN_BUF[0..255]  at 0x400 to 0x7FC */
#define FIR_OUT_BUF         0x800u   /* R   OUT_BUF[0..255] at 0x800 to 0xBFC */

#define FIR_CTRL_START      (1u << 0)
#define FIR_CTRL_RESET      (1u << 1)
#define FIR_STATUS_BUSY     (1u << 0)
#define FIR_STATUS_DONE     (1u << 1)
#define FIR_STATUS_ERROR    (1u << 2)

#define FIR_ID_VALUE        0xF1A00100u
#define FIR_NUM_TAPS        16
#define FIR_MAX_SAMPLES     256

/* How many times fir_run() reads STATUS before it gives up. Override with -DFIR_POLL_LIMIT=... */
#ifndef FIR_POLL_LIMIT
#define FIR_POLL_LIMIT      100000
#endif

/* ---- return codes (0 is success, errors are negative) ---- */
#define FIR_OK               0
#define FIR_ERR_ID          (-1)   /* the ID register did not match: wrong address or wrong IP */
#define FIR_ERR_TIMEOUT     (-2)   /* done never appeared */
#define FIR_ERR_ARG         (-3)   /* bad argument, for example n outside 1 to 256 */
#define FIR_ERR_BUSY        (-4)   /* start was refused because the IP was busy (error flag) */

/* Records the base address, soft-resets the IP and checks the ID register.
 * Returns FIR_OK, or FIR_ERR_ID if the ID does not match. */
int  fir_init(uintptr_t base);

/* Writes the 16 coefficients (Q1.15). */
void fir_set_coefs(uintptr_t base, const int16_t coefs[FIR_NUM_TAPS]);

/* Sets N_SAMPLES and writes n input samples into the input buffer.
 * Returns FIR_OK, or FIR_ERR_ARG if n is not in 1 to 256. */
int  fir_load(uintptr_t base, const int16_t *samples, int n);

/* Starts the computation. */
void fir_start(uintptr_t base);

/* Returns 1 when the done bit is set, otherwise 0. */
int  fir_is_done(uintptr_t base);

/* Reads n output samples from the output buffer. Call only after done. */
void fir_read(uintptr_t base, int16_t *out, int n);

/* Load, start, wait for done (with a timeout) and read, for one block of n samples.
 * Returns FIR_OK, FIR_ERR_ARG, FIR_ERR_BUSY or FIR_ERR_TIMEOUT. */
int  fir_run(uintptr_t base, const int16_t *in, int16_t *out, int n);

/* Extras used by the tests and the measurements. */
uint32_t fir_get_status(uintptr_t base);   /* raw STATUS register */
uint32_t fir_get_cycles(uintptr_t base);   /* CYCLES register: clocks from start to done */
uintptr_t fir_get_base(void);              /* the base address recorded by fir_init */

#endif
