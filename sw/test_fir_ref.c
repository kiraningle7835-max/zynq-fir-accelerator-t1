/* test_fir_ref.c
 * Runs fir_ref() on every test set made by gen_vectors.py and compares the
 * result with expected.hex, number by number.
 *
 * Build:  gcc -Wall -Wextra -O2 -o test_fir_ref test_fir_ref.c fir_ref.c
 * Run:    ./test_fir_ref ../vectors
 */
#include <stdio.h>
#include <stdlib.h>
#include "fir_ref.h"
#include "vec_io.h"

/* Test one set. Returns the number of wrong outputs (0 means pass). */
static int test_set(const char *vector_dir, const char *name)
{
    static int16_t inputs[VEC_MAX_BLOCKS * FIR_BLOCK_LEN];
    static int16_t coefs[VEC_MAX_BLOCKS * FIR_NUM_TAPS];
    static int16_t expected[VEC_MAX_BLOCKS * FIR_BLOCK_LEN];
    int16_t result[FIR_BLOCK_LEN];
    char path[512];

    snprintf(path, sizeof(path), "%s/%s/inputs.hex", vector_dir, name);
    int n_in = vec_read_hex(path, inputs, VEC_MAX_BLOCKS * FIR_BLOCK_LEN);
    snprintf(path, sizeof(path), "%s/%s/coefs.hex", vector_dir, name);
    int n_coef = vec_read_hex(path, coefs, VEC_MAX_BLOCKS * FIR_NUM_TAPS);
    snprintf(path, sizeof(path), "%s/%s/expected.hex", vector_dir, name);
    int n_exp = vec_read_hex(path, expected, VEC_MAX_BLOCKS * FIR_BLOCK_LEN);

    if (n_in <= 0 || n_coef <= 0 || n_exp <= 0) return 1;

    int blocks = n_in / FIR_BLOCK_LEN;
    if (n_in % FIR_BLOCK_LEN != 0 || n_exp != n_in || n_coef != blocks * FIR_NUM_TAPS) {
        printf("%s: file sizes do not match\n", name);
        return 1;
    }

    int errors = 0;
    for (int b = 0; b < blocks; b++) {
        fir_ref(&inputs[b * FIR_BLOCK_LEN], &coefs[b * FIR_NUM_TAPS], result, FIR_BLOCK_LEN);
        for (int i = 0; i < FIR_BLOCK_LEN; i++) {
            if (result[i] != expected[b * FIR_BLOCK_LEN + i]) {
                if (errors < 5) {   /* only print the first few mistakes */
                    printf("  %s block %d sample %d: got %d, expected %d\n", name, b, i,
                           result[i], expected[b * FIR_BLOCK_LEN + i]);
                }
                errors++;
            }
        }
    }
    printf("%-12s %3d block(s): %s\n", name, blocks, errors == 0 ? "PASS" : "FAIL");
    return errors;
}

int main(int argc, char **argv)
{
    const char *vector_dir = (argc > 1) ? argv[1] : "../vectors";
    const char *sets[] = { "zeros", "impulse", "saturate", "alternating", "worstcase", "random", "random1000" };
    int total_errors = 0;

    for (int s = 0; s < 7; s++) {
        total_errors += test_set(vector_dir, sets[s]);
    }

    if (total_errors == 0) printf("ALL SETS PASS\n");
    else                   printf("%d wrong output(s)\n", total_errors);
    return total_errors == 0 ? 0 : 1;
}
