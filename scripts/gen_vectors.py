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

import os
import random

from golden import fir, NUM_TAPS, BLOCK_LEN, MAX16, MIN16

NUM_RANDOM_BLOCKS = 100     # the document asks for 100 random blocks in simulation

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
    for x, h in blocks:
        y = fir(x, h)
        inputs += [to_hex(v) for v in x]
        coefs += [to_hex(v) for v in h]
        expected += [to_hex(v) for v in y]

    for filename, lines in (("inputs.hex", inputs),
                            ("coefs.hex", coefs),
                            ("expected.hex", expected)):
        with open(os.path.join(folder, filename), "w") as f:
            f.write("\n".join(lines) + "\n")

    # Count how many outputs hit the limits, so we can see saturation really happens.
    all_y = [fir(x, h) for x, h in blocks]
    clipped = sum(1 for y in all_y for v in y if v == MAX16 or v == MIN16)
    print(f"{name:12s} {len(blocks):3d} block(s), {clipped} output(s) at the 16-bit limit")


# ---------------- the five test sets ----------------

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
    # Constant maximum input with big coefficients, to force the output to clamp.
    # Block 1 pushes the output up to +32767, block 2 pushes it down to -32768.
    # 4000 per coefficient keeps the 32-bit sum from overflowing.
    h = [4000] * NUM_TAPS
    return [([MAX16] * BLOCK_LEN, h),
            ([MIN16] * BLOCK_LEN, h)]


def make_alternating():
    # Input flips between the biggest and smallest value every sample.
    # The coefficients flip sign too, so the products all add up in the same direction
    # and the output clamps both high and low.
    x = [MAX16 if n % 2 == 0 else MIN16 for n in range(BLOCK_LEN)]
    h = [4000 if k % 2 == 0 else -4000 for k in range(NUM_TAPS)]
    return [(x, h)]


def make_random():
    # Random blocks. Inputs use the full 16-bit range.
    # Coefficients are kept small (like a real filter) so the sum never overflows 32 bits.
    blocks = []
    for _ in range(NUM_RANDOM_BLOCKS):
        x = [random.randint(MIN16, MAX16) for _ in range(BLOCK_LEN)]
        h = [random.randint(-3000, 3000) for _ in range(NUM_TAPS)]
        blocks.append((x, h))
    return blocks


if __name__ == "__main__":
    write_set("zeros", make_zeros())
    write_set("impulse", make_impulse())
    write_set("saturate", make_saturate())
    write_set("alternating", make_alternating())
    write_set("random", make_random())
    print("done. files are in:", os.path.abspath(OUT_DIR))
