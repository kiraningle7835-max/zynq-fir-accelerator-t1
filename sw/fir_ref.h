/* fir_ref.h
 * Software (C) version of the 16-tap FIR filter for project T-1.
 * This is the "software reference": it is checked against the Python golden model,
 * and later it is the code we time against the hardware.
 */
#ifndef FIR_REF_H
#define FIR_REF_H

#include <stdint.h>

#define FIR_NUM_TAPS  16     /* number of coefficients */
#define FIR_BLOCK_LEN 256    /* samples in one block   */

/* Filter one block.
 *   x : input samples, n values (signed 16-bit)
 *   h : 16 coefficients (signed 16-bit, Q1.15)
 *   y : output samples, n values (written by this function)
 *   n : number of samples, normally FIR_BLOCK_LEN
 */
void fir_ref(const int16_t *x, const int16_t *h, int16_t *y, int n);

#endif
