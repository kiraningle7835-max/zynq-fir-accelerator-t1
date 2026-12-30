/* fir_ref.c
 * Plain C version of the FIR filter. Same maths as golden.py:
 *
 *   S[n] = sum of h[k] * x[n-k]                (exact)
 *   y[n] = saturate16( ( S[n] + 0x4000 ) >> 15 )
 *
 * x before the start of the block counts as 0.
 *
 * The sum is exact. One product is at most 2^30 and there are 16 of them, so the sum
 * can reach 2^34. That does NOT fit in 32 bits, so we use int64_t here. The hardware
 * uses a 36-bit sum; the results are identical because neither can overflow.
 */
#include "fir_ref.h"

/* Clamp a number into the signed 16-bit range. */
static int16_t saturate16(int64_t value)
{
    if (value > 32767)  return 32767;
    if (value < -32768) return -32768;
    return (int16_t)value;
}

void fir_ref(const int16_t *x, const int16_t *h, int16_t *y, int n)
{
    for (int i = 0; i < n; i++) {
        int64_t sum = 0;                          /* exact sum, cannot overflow */

        for (int k = 0; k < FIR_NUM_TAPS; k++) {
            int index = i - k;
            if (index >= 0) {                     /* before the block start the sample is 0 */
                sum += (int64_t)h[k] * (int64_t)x[index];
            }
        }

        sum += 0x4000;                            /* rounding: half of 2^15 */
        sum >>= 15;                               /* back to normal sample size.
                                                     On gcc, >> on a negative number keeps the sign,
                                                     which is what we want. */
        y[i] = saturate16(sum);                   /* clip ONLY here, at the output */
    }
}
