# golden.py
# Reference ("golden") model of the 16-tap FIR filter for project T-1.
# The C code and the hardware are both checked against this file,
# so keep it simple and keep it correct.
#
# The maths (mentor clarification: exact 36-bit sum, saturate only at the output):
#
#   S[n] = sum over k = 0..15 of  h[k] * x[n-k]          (exact, never wraps or clips)
#   y[n] = saturate16( ( S[n] + 0x4000 ) >> 15 )
#
#   - x[m] counts as 0 when m is negative (the filter starts empty)
#   - samples x and coefficients h are signed 16-bit numbers
#   - the coefficients are Q1.15, so a coefficient's real value = number / 32768
#
# Why 36 bits? One product is at most (-32768) * (-32768) = 2^30.
# Sixteen of them add up to at most 2^34, which needs 36 bits (35 bits plus the sign).
# So a 36-bit sum can never overflow, and the only place we ever clip is the final output.
# A 32-bit sum WOULD overflow for large inputs and coefficients, so it must not be used.

NUM_TAPS = 16      # number of coefficients
BLOCK_LEN = 256    # samples in one block

MAX16 = 32767
MIN16 = -32768

ACC_BITS = 36
MAX_ACC = 2**(ACC_BITS - 1) - 1
MIN_ACC = -(2**(ACC_BITS - 1))

ROUND_BIAS = 0x4000   # half of 2^15, added so the shift rounds instead of cutting
SHIFT = 15            # Q1.15 -> divide by 2^15


def saturate16(value):
    """Clamp a number so it fits in a signed 16-bit range."""
    if value > MAX16:
        return MAX16
    if value < MIN16:
        return MIN16
    return value


def check_16bit(values, name):
    """Make sure every number in a list fits in signed 16 bits."""
    for v in values:
        if v < MIN16 or v > MAX16:
            raise ValueError(f"{name} has a value that does not fit in 16 bits: {v}")


def fir_sums(x, h):
    """
    The exact sums S[n] before rounding. Returns a list, same length as x.
    Python integers never overflow, so these are exact. We still check that they fit
    in 36 bits, which is a fact about the kernel (it can never fail for 16-bit inputs).
    """
    if len(h) != NUM_TAPS:
        raise ValueError(f"need exactly {NUM_TAPS} coefficients, got {len(h)}")
    check_16bit(x, "x")
    check_16bit(h, "h")

    sums = []
    for n in range(len(x)):
        total = 0
        for k in range(NUM_TAPS):
            index = n - k
            if index >= 0:              # before the start of the block the sample is 0
                total += h[k] * x[index]
        assert MIN_ACC <= total <= MAX_ACC, "sum does not fit in 36 bits (cannot happen)"
        sums.append(total)
    return sums


def fir(x, h):
    """
    Run the FIR filter on one block.
    x : list of input samples (signed 16-bit)
    h : list of 16 coefficients (signed 16-bit, Q1.15)
    Returns a list of output samples, same length as x.
    """
    return [saturate16((s + ROUND_BIAS) >> SHIFT) for s in fir_sums(x, h)]


def wrap32(value):
    """What a 32-bit accumulator would hold. Used only to show why 32 bits is not enough."""
    value &= 0xFFFFFFFF
    return value - 2**32 if value >= 2**31 else value


# ---------------------------------------------------------------
# Small self-test. Run it with:   python golden.py
# ---------------------------------------------------------------
def run_self_test():
    # 1. Hand-checked rounding examples.
    #    h[0] = 16384 means 0.5, so the output is half the input, rounded.
    half = [16384] + [0] * 15
    assert fir([1000], half) == [500]     # 1000 * 0.5 = 500
    assert fir([3], half) == [2]          # 1.5 rounds up to 2
    assert fir([-3], half) == [-1]        # -1.5 becomes -1 with this formula
    print("rounding examples ok")

    # 2. All zeros in -> all zeros out.
    h = list(range(1000, 17000, 1000))    # 1000, 2000, ... 16000
    assert fir([0] * BLOCK_LEN, h) == [0] * BLOCK_LEN
    print("all-zeros ok")

    # 3. Impulse: a single "1.0" sample should give back the coefficients.
    #    32767 is the biggest 16-bit number, as close to 1.0 as we can get,
    #    so the outputs can be off by 1 from the coefficients.
    impulse = [MAX16] + [0] * (BLOCK_LEN - 1)
    y = fir(impulse, h)
    for k in range(NUM_TAPS):
        assert abs(y[k] - h[k]) <= 1
    assert y[NUM_TAPS:] == [0] * (BLOCK_LEN - NUM_TAPS)
    print("impulse ok")

    # 4. Saturation in both directions with full-range numbers.
    top = [MAX16] * NUM_TAPS
    assert fir([MAX16] * BLOCK_LEN, top)[-1] == MAX16
    assert fir([MIN16] * BLOCK_LEN, top)[-1] == MIN16
    print("saturation ok")

    # 5. The worst case for the sum: every product is (-32768) * (-32768) = 2^30.
    #    The exact sum is 16 * 2^30 = 2^34. It needs 36 bits.
    worst_x = [MIN16] * BLOCK_LEN
    worst_h = [MIN16] * NUM_TAPS
    s = fir_sums(worst_x, worst_h)[-1]
    assert s == 16 * 2**30 == 2**34
    assert fir(worst_x, worst_h)[-1] == MAX16           # clamps at the output only
    # A 32-bit accumulator would wrap this sum to exactly 0 and give the WRONG output (0).
    assert wrap32(s) == 0 and saturate16((wrap32(s) + ROUND_BIAS) >> SHIFT) == 0
    print("worst-case 36-bit sum ok (a 32-bit sum would give the wrong answer, 0)")

    # 6. The sum for maximum positive inputs also goes past 32 bits.
    assert fir_sums([MAX16] * BLOCK_LEN, top)[-1] == 16 * MAX16 * MAX16 > 2**31
    print("max-positive sum beyond 32 bits ok")

    print("all golden model tests passed")


if __name__ == "__main__":
    run_self_test()
