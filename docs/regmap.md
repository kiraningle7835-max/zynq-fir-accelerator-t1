# T-1 FIR Accelerator: Kernel Definition and AXI4-Lite Register Map (version 1.1)

This document is the agreement between the hardware (RTL) and the software (driver).
The RTL, the driver and this document must match exactly on every offset and reset value.

## 1. The kernel (fixed)

- 16-tap FIR filter, 256 samples per block.
- Samples x[n]: signed 16-bit. Coefficients h[k]: signed 16-bit, Q1.15.
- y[n] = saturate16( ( sum over k = 0..15 of h[k] * x[n-k] + 0x4000 ) >> 15 )
- x[m] = 0 for m < 0. Saturation range is -32768 to 32767.
- **The sum is exact, held in 36 bits, and nothing is clipped before the output** (mentor clarification, version 1.1).
  One product is at most (-32768) x (-32768) = 2^30, and 16 of them add up to at most 2^34, which needs 36 bits.
  So S[n] = sum of h[k] x[n-k] can never overflow, and y[n] = saturate16( ( S[n] + 0x4000 ) >> 15 ) is the only place
  where a value is clipped. A 32-bit sum would be wrong for large inputs and coefficients.
- The filter state is cleared at the start of every block.
- Tap order: COEF[k] holds h[k]. h[0] multiplies the newest sample x[n].

## 2. Bus

- AXI4-Lite slave, 32-bit data, 100 MHz clock.
- Address width: 12 bits (offsets 0x000 to 0xBFC). Give the IP a 4 KB range in the Address Editor.
- All accesses are full 32-bit words at 4-byte aligned offsets.
  The driver always writes whole words, so the RTL ignores the byte strobes (WSTRB).
- Unused offsets inside the range: reads return 0, writes are ignored. The response is always OKAY.

## 3. Registers

| Offset | Name | Access | Reset value | Meaning |
|---|---|---|---|---|
| 0x000 | CTRL | Write | 0x00000000 | Bit 0: start (self-clearing). Bit 1: soft reset. Reads return 0. |
| 0x004 | STATUS | Read | 0x00000000 | Bit 0: busy. Bit 1: done (cleared by the next start). Bit 2: error (start while busy). |
| 0x008 | N_SAMPLES | Read/write | 0x00000100 (256) | Number of samples in the block, 1 to 256. |
| 0x00C | ID | Read | 0xF1A00100 | Constant that identifies this IP (0xF1A0 = FIR accelerator) and its version (0x0100 = 1.0). |
| 0x010 to 0x04C | COEF[0..15] | Read/write | 0x00000000 | One coefficient per word. Low 16 bits used. Sign-extended to 32 bits on read. |
| 0x050 | CYCLES | Read | 0x00000000 | Clock cycles from start to done for the last block. Added to the original map. |
| 0x400 to 0x7FC | IN_BUF[0..255] | Write | n/a | One input sample per word. Low 16 bits used. Reads return 0. |
| 0x800 to 0xBFC | OUT_BUF[0..255] | Read | n/a | One output sample per word, sign-extended to 32 bits. Writes are ignored. |

Offset of word i: COEF[k] = 0x010 + 4*k, IN_BUF[i] = 0x400 + 4*i, OUT_BUF[i] = 0x800 + 4*i.

## 4. Behaviour rules

1. **Start.** Writing 1 to CTRL bit 0 starts a block if the IP is idle. The bit clears itself.
   Starting clears the done bit, clears the filter state, and restarts the CYCLES counter.
2. **Start while busy.** The start is ignored and STATUS bit 2 (error) is set.
   The running block is not disturbed.
3. **Busy and done.** Busy is 1 while the block is being computed. When the last output is written,
   busy goes to 0 and done goes to 1 in the same clock cycle. Done stays 1 until the next valid start.
4. **Error bit.** Cleared by a soft reset or by the next valid start.
5. **Soft reset.** Writing 1 to CTRL bit 1 returns busy, done, error, N_SAMPLES, the coefficients and
   CYCLES to their reset values. The contents of IN_BUF and OUT_BUF are not cleared.
6. **N_SAMPLES.** A write outside 1 to 256 is ignored, and the old value is kept.
7. **Writes while busy.** Writes to COEF, IN_BUF and N_SAMPLES are ignored while busy.
   Software must wait for done first.
8. **Reading OUT_BUF.** Outputs are valid only after done is 1. Reads before then are not guaranteed.
9. **CYCLES.** Counts clock cycles from the cycle after start is accepted until done is set.
   It keeps its value until the next start.

## 5. Driver view (for the driver, `fir_driver.h`)

| Driver function | Registers it uses |
|---|---|
| fir_init(base) | CTRL (soft reset), then reads ID and checks it equals 0xF1A00100 |
| fir_set_coefs(base, coefs) | COEF[0..15] |
| fir_load(base, samples, n) | N_SAMPLES, IN_BUF[0..n-1] |
| fir_start(base) | CTRL bit 0 |
| fir_is_done(base) | STATUS bit 1 |
| fir_read(base, out, n) | OUT_BUF[0..n-1] |
| fir_run(base, in, out, n) | all of the above, with a timeout |
| fir_get_status / fir_get_cycles | STATUS / CYCLES (extras, used by tests and measurements) |

Driver return codes: FIR_OK 0, FIR_ERR_ID -1, FIR_ERR_TIMEOUT -2, FIR_ERR_ARG -3, FIR_ERR_BUSY -4.
`scripts/check_regmap.py` compares the offsets and the ID in this document with `rtl/fir_ip.v` and `sw/driver/fir_driver.h`.

## 6. Change log

| Version | Change |
|---|---|
| 1.0 | First draft: offsets from the project document plus CYCLES at 0x050, behaviour rules 1 to 9. |
| 1.1 | Kernel: the sum is an exact 36-bit value, saturation only at the output (replaces the 32-bit wording). No register offset or reset value changed. Section 5 now lists the driver return codes. |

## 7. Open points to confirm

- The ID value 0xF1A00100 is my choice. Change it if you prefer another.
- CYCLES at 0x050 is an addition to the document's map (the document asks for a cycle counter
  that software can read but gives it no offset). Confirm with the mentor.
- Rules 4 to 9 fill in details the document leaves open.

## 8. Sign-off

Both members must agree to this version in writing before integration.

Version 1.1 changes the kernel text, so both members must agree to it again in writing.

| Member | Role | Name | Date | Agreed to version 1.1 (yes/no) |
|---|---|---|---|---|
| A | Hardware | | | |
| B | Software | | | |
