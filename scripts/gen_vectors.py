# gen_vectors.py
# Makes the test vector files for project T-1 using the golden model.
#
# Put this file in the scripts/ folder, next to golden.py.
# Run it with:   python gen_vectors.py
# It creates a vectors/ folder next to scripts/ with one sub-folder per test set.
#
# Each sub-folder holds three text files, one 16-bit hex number per line:
#   inputs.hex    the input samples        (256 lines per block)
#   coefs.hex     the 16 coefficients      (16 lines per block)
#   expected.hex  what the filter must output (256 lines per block)
# If a set has several blocks, the blocks are simply stored one after another.
# A Verilog testbench can read these files with $readmemh.
#
# The accumulator is an exact 36-bit sum (see golden.py), so the vectors use FULL-RANGE
# coefficients as well as small ones. Sets 'saturate', 'alternating' and 'worstcase'
# deliberately push the sum beyond 32 bits, which a 32-bit accumulator would get wrong.

import os
import random

from golden import (fir, fir_sums, NUM_TAPS, BLOCK_LEN, MAX16, MIN16)

NUM_RANDOM_BLOCKS = 100     # the document asks for 100 random blocks in simulation
NUM_LONG_BLOCKS = 1000      # Week 3: the 1,000-block random test

# A fixed seed means we get the same "random" numbers every time.
random.seed(12345)

# The vectors/ folder goes next to the scripts/ folder.
HERE = os.path.dirname(os.path.abspath(__file__))
OUT_DIR = os.path.join(HERE, "..", "vectors")


def to_hex(value):
    """Turn a signed 16-bit number into 4 hex digits (two's complement)."""
    return "%04x" % (value & 0xFFFF)


def write_set(name, blocks):
    """
    Save one test set.
    blocks is a list of (x, h) pairs. The expected output comes from the golden model.
    """
    folder = os.path.join(OUT_DIR, name)
    os.makedirs(folder, exist_ok=True)

    inputs, coefs, expected = [], [], []
    clipped = 0       # outputs sitting at the 16-bit limit
    beyond32 = 0      # exact sums that do not fit in a signed 32-bit number
    for x, h in blocks:
        y = fir(x, h)
        inputs += [to_hex(v) for v in x]
        coefs += [to_hex(v) for v in h]
        expected += [to_hex(v) for v in y]
        clipped += sum(1 for v in y if v == MAX16 or v == MIN16)
        beyond32 += sum(1 for s in fir_sums(x, h) if s > 2**31 - 1 or s < -2**31)

    for filename, lines in (("inputs.hex", inputs),
                            ("coefs.hex", coefs),
                            ("expected.hex", expected)):
        with open(os.path.join(folder, filename), "w") as f:
            f.write("\n".join(lines) + "\n")

    print(f"{name:12s} {len(blocks):3d} block(s): {clipped:5d} output(s) at the 16-bit limit, "
          f"{beyond32:5d} sum(s) beyond 32 bits")


# ---------------- the test sets ----------------

# A simple set of coefficients we reuse: 1000, 2000, ... 16000.
RAMP = list(range(1000, 17000, 1000))


def make_zeros():
    # All-zero input. The output must be all zeros.
    return [([0] * BLOCK_LEN, RAMP)]


def make_impulse():
    # One sample of (almost) 1.0, then zeros. The output should copy the coefficients.
    x = [MAX16] + [0] * (BLOCK_LEN - 1)
    return [(x, RAMP)]


def make_saturate():
    # Maximum constant input with maximum coefficients (full range, no safety margin).
    # Block 1: +max input, +max coefficients -> output clamps at +32767.
    # Block 2: -max input, +max coefficients -> output clamps at -32768.
    h = [MAX16] * NUM_TAPS
    return [([MAX16] * BLOCK_LEN, h),
            ([MIN16] * BLOCK_LEN, h)]


def make_alternating():
    # Input flips between the biggest and smallest value every sample.
    # The coefficients alternate too, so for every output all 16 products have the SAME sign
    # and add up to a huge sum. Outputs clamp high on even n and low on odd n.
    x = [MAX16 if n % 2 == 0 else MIN16 for n in range(BLOCK_LEN)]
    h = [MAX16 if k % 2 == 0 else MIN16 for k in range(NUM_TAPS)]
    return [(x, h)]


def make_worstcase():
    # The four sign combinations of full-range input and coefficient, held constant.
    # Block 1 (min * min) gives products of exactly 2^30 and a sum of exactly 2^34, the
    # largest sum the kernel can produce. A 32-bit accumulator wraps that to 0 and fails.
    cases = [(MIN16, MIN16), (MAX16, MAX16), (MAX16, MIN16), (MIN16, MAX16)]
    return [([xv] * BLOCK_LEN, [hv] * NUM_TAPS) for xv, hv in cases]


def make_random():
    # Random blocks. Inputs always use the full 16-bit range.
    # The coefficient range changes from block to block (b % 5):
    #   small ranges give plain filtering with rounding, large ranges give saturation and
    #   sums beyond 32 bits. The last range is the full 16-bit range.
    ranges = [1000, 3000, 8000, 16384, 32767]
    blocks = []
    for b in range(NUM_RANDOM_BLOCKS):
        r = ranges[b % 5]
        x = [random.randint(MIN16, MAX16) for _ in range(BLOCK_LEN)]
        h = [random.randint(-r, r) for _ in range(NUM_TAPS)]
        if r == 32767:                      # make sure -32768 appears too
            h[random.randrange(NUM_TAPS)] = MIN16
        blocks.append((x, h))
    return blocks


def make_random1000():
    # Week 3: 1,000 random blocks. Same recipe as make_random(), but with its own generator
    # (fixed seed), so the older 'random' set is not changed by adding this one.
    rng = random.Random(20261227)
    ranges = [1000, 3000, 8000, 16384, 32767]
    blocks = []
    for b in range(NUM_LONG_BLOCKS):
        r = ranges[b % 5]
        x = [rng.randint(MIN16, MAX16) for _ in range(BLOCK_LEN)]
        h = [rng.randint(-r, r) for _ in range(NUM_TAPS)]
        if r == 32767:                      # make sure -32768 appears too
            h[rng.randrange(NUM_TAPS)] = MIN16
        blocks.append((x, h))
    return blocks


if __name__ == "__main__":
    write_set("zeros", make_zeros())
    write_set("impulse", make_impulse())
    write_set("saturate", make_saturate())
    write_set("alternating", make_alternating())
    write_set("worstcase", make_worstcase())
    write_set("random", make_random())
    write_set("random1000", make_random1000())
    print("done. files are in:", os.path.abspath(OUT_DIR))
