# check_vectors.py
# An INDEPENDENT check of the vector files. It does not import golden.py.
#
# golden.py computes the filter with two plain loops. This script recomputes every
# expected.hex with a different method (numpy convolution in 64-bit integers), and also
# checks properties of the vector sets that can be seen without any filter code.
# If the two methods ever disagree, one of them has a bug.
#
# Run:  python check_vectors.py            (from the scripts/ folder, after gen_vectors.py)

import os
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
VEC_DIR = os.path.join(HERE, "..", "vectors")
BLOCK = 256
TAPS = 16
SETS = ["zeros", "impulse", "saturate", "alternating", "worstcase", "random", "random1000"]


def read_hex(path):
    """Read one 16-bit hex number per line and return signed int64 values."""
    with open(path) as f:
        raw = [int(line, 16) for line in f.read().split()]
    arr = np.array(raw, dtype=np.int64)
    return np.where(arr >= 0x8000, arr - 0x10000, arr)


def filter_block(x, h):
    """Exact sum with numpy convolution, then round, shift, clamp. x and h are int64."""
    s = np.convolve(x, h)[:len(x)]          # s[n] = sum h[k] * x[n-k], with x[m < 0] = 0
    return np.clip((s + 0x4000) >> 15, -32768, 32767), s


errors = 0
for name in SETS:
    x = read_hex(os.path.join(VEC_DIR, name, "inputs.hex"))
    h = read_hex(os.path.join(VEC_DIR, name, "coefs.hex"))
    e = read_hex(os.path.join(VEC_DIR, name, "expected.hex"))
    blocks = len(x) // BLOCK
    assert len(x) == blocks * BLOCK and len(e) == len(x) and len(h) == blocks * TAPS, name

    bad = 0
    beyond32 = 0
    for b in range(blocks):
        xb = x[b * BLOCK:(b + 1) * BLOCK]
        hb = h[b * TAPS:(b + 1) * TAPS]
        y, s = filter_block(xb, hb)
        bad += int(np.sum(y != e[b * BLOCK:(b + 1) * BLOCK]))
        beyond32 += int(np.sum((s > 2**31 - 1) | (s < -2**31)))
    status = "OK" if bad == 0 else f"{bad} MISMATCHES"
    print(f"{name:12s} {blocks:3d} block(s): {status}, {beyond32} sum(s) beyond 32 bits")
    errors += bad

    # Properties that do not depend on any filter code.
    if name == "zeros":
        assert not e.any(), "zeros: output must be all zero"
    if name == "impulse":
        assert np.all(np.abs(e[:TAPS] - h[:TAPS]) <= 1), "impulse: output must copy the coefficients"
        assert not e[TAPS:].any(), "impulse: output must be zero after the 16 taps"
    if name == "worstcase":
        assert beyond32 > 0, "worstcase: must contain sums beyond 32 bits"
        assert (x[:BLOCK] == -32768).all() and (h[:TAPS] == -32768).all(), \
            "worstcase block 0 must be all -32768 (sum of exactly 2^34)"
        s0 = np.convolve(x[:BLOCK], h[:TAPS])[:BLOCK]
        assert s0[-1] == 2**34, "worstcase block 0: final sum must be exactly 2^34"
    if name in ("saturate", "alternating"):
        assert beyond32 > 0, f"{name}: must contain sums beyond 32 bits"
        assert (np.abs(e) == 32768).any() or (e == 32767).any(), f"{name}: must saturate"

if errors:
    print(f"FAILED: {errors} mismatches")
    sys.exit(1)
print("ALL VECTOR CHECKS PASS")
