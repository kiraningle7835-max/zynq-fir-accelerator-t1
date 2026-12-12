# golden.py
# Reference ("golden") model of the 16-tap FIR filter for project T-1.
# The C code and the hardware are both checked against this file,
# so keep it simple and keep it correct.
#
# The maths, straight from the project document:
#
#   y[n] = saturate16( ( sum over k = 0..15 of  h[k] * x[n-k]  +  0x4000 ) >> 15 )
#
#   - x[m] counts as 0 when m is negative (the filter starts empty)
#   - samples x and coefficients h are signed 16-bit numbers
#   - the coefficients are Q1.15, so a coefficient's real value = number / 32768
#   - the sum has to fit in a signed 32-bit number

NUM_TAPS = 16      # number of coefficients
BLOCK_LEN = 256    # samples in one block

MAX16 = 32767
MIN16 = -32768
MAX32 = 2**31 - 1
MIN32 = -(2**31)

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


def fir(x, h):
    """
    Run the FIR filter on one block.
    x : list of input samples (signed 16-bit)
    h : list of 16 coefficients (signed 16-bit, Q1.15)
    Returns a list of output samples, same length as x.
    """
    if len(h) != NUM_TAPS:
        raise ValueError(f"need exactly {NUM_TAPS} coefficients, got {len(h)}")
    check_16bit(x, "x")
    check_16bit(h, "h")

    y = []
    for n in range(len(x)):
        total = 0
        for k in range(NUM_TAPS):
            index = n - k
            if index >= 0:              # before the start of the block the sample is 0
                total += h[k] * x[index]

        # The document says the sum is held in 32 bits.
        # Python numbers never overflow, so we check it ourselves.
        # If this ever fires, we must decide (with the mentor) what the hardware should do.
        if total < MIN32 or total > MAX32:
            raise OverflowError(f"sum does not fit in 32 bits at n={n}: {total}")

        out = (total + ROUND_BIAS) >> SHIFT   # round, then scale back down
        y.append(saturate16(out))
    return y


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

    # 4. Saturation: big input and coefficients must clamp, not wrap around.
    big_h = [4000] * NUM_TAPS
    assert fir([MAX16] * BLOCK_LEN, big_h)[-1] == MAX16
    assert fir([MIN16] * BLOCK_LEN, big_h)[-1] == MIN16
    print("saturation ok")

    print("all golden model tests passed")


if __name__ == "__main__":
    run_self_test()
