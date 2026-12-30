# T-1 FIR Engine: Initial Design Sketch

## 1. What the engine does

It reads up to 256 input samples from the input buffer, applies the fixed 16-tap filter, and writes the results to the
output buffer:

    y[n] = saturate16( ( sum over k = 0..15 of h[k] * x[n-k] + 0x4000 ) >> 15 )

The delay line is cleared at the start of every block, so x[m] = 0 for m < 0.

## 2. Design choice: pipelined, 16 multipliers

| Style | Cycles for one 256-sample block | DSP slices |
|---|---|---|
| Pipelined (chosen) | about 256 + pipeline depth = 264 | 16 |
| Sequential (1 multiplier reused 16 times per sample) | about 256 x 16 = 4096 | 1 |

The project requires the hardware compute to be at least 3 times faster than software. The pipelined design gives one
output per clock once full, which is the fastest option. A Zynq-7020 has enough DSP slices for 16 multipliers
(to be confirmed from the data sheet of the exact part).

## 3. Block diagram

    Input buffer (256 x 16-bit, block RAM)
          |  one sample per clock (data arrives 1 clock after the address)
          v
    +------------------------------------------+
    | Delay line: 16 registers                 |
    | x[n]  x[n-1]  x[n-2]  ...  x[n-15]       |
    +------------------------------------------+
          |      |      |           |
         x h[0] x h[1] x h[2] ...  x h[15]        16 multipliers (16 x 16 -> 32 bit, signed)
          |      |      |           |
          +--+---+  +---+---+   ... adder tree
             |          |
            level 1: 16 -> 8
            level 2:  8 -> 4
            level 3:  4 -> 2
            level 4:  2 -> 1   (exact 36-bit sum)
                      |
            add 0x4000 (rounding, in 37 bits), shift right by 15, saturate to 16 bits
                      |
                      v
    Output buffer (256 x 16-bit, block RAM)

The coefficients h[0..15] come from the coefficient registers of the AXI4-Lite slave.

## 4. Pipeline stages (from input address to result written)

| Stage | What happens | Clocks |
|---|---|---|
| 1 | Address sent, block RAM returns the sample | 1 |
| 2 | Sample enters the delay line | 1 |
| 3 | 16 multiplications | 1 |
| 4 to 7 | Adder tree, 4 levels, a register after each | 4 |
| 8 | Add 0x4000, shift by 15, saturate | 1 |

Pipeline depth = 8 clocks. A block of N samples takes **N + 8 clocks** (264 for N = 256).
A "valid" bit travels with the data through every stage, so the engine always knows which stage holds real data.

## 5. Control (state machine)

    IDLE --start--> RUN --(last address sent)--> DRAIN --(last result written)--> IDLE, done = 1

- IDLE: waits for start. A start while busy is ignored.
- RUN: a counter sends addresses 0 to N-1 to the input buffer.
- DRAIN: waits for the last results to come out of the pipeline.
- A cycle counter counts the clocks from start until done, and is read by software through the CYCLES register.

## 6. Interface (ports of `fir_engine`)

| Port | Direction | Meaning |
|---|---|---|
| clk, rst_n | in | 100 MHz clock, active-low reset |
| start | in | one-clock pulse |
| n_samples | in | number of samples, 1 to 256 |
| coefs | in | 16 coefficients, 16 bits each, flat 256-bit bus |
| busy, done | out | status bits for the STATUS register |
| cycles | out | clocks used by the last block, for the CYCLES register |
| in_addr, in_data | out, in | input buffer read port |
| out_we, out_addr, out_data | out | output buffer write port |

## 7. Details that matter for correctness

- All arithmetic is signed. Each product is 32 bits and is at most 2^30 in size.
- **The sum is exact (rule from the Week 1 review, regmap v1.1).** 16 products can reach 2^34, which needs 36 bits.
  The adder tree grows one bit per level: 33, 34, 35, 36 bits. Nothing is clipped inside the engine.
- The rounding add is done in 37 bits, so a sum at the 36-bit limit cannot wrap.
- Saturation happens only at the output and clamps to -32768 and 32767. Shifting right by 15 is an arithmetic shift,
  so negative values keep their sign.
- Worst case: x = h = -32768 on all 16 taps gives a sum of 2^34, so the output must be 32767. A 32-bit accumulator
  would wrap this to 0. The `worstcase` vector set tests exactly this.

## 8. Status (Week 2)

- RTL: `rtl/fir_engine.v` (engine) and `rtl/fir_ip.v` (AXI4-Lite slave, registers, two 256-word buffers, engine).
- Testbenches: `tb/tb_fir_engine.sv` and `tb/tb_fir_ip.sv`. Both match `expected.hex` on all six vector sets
  (zeros, impulse, saturate, alternating, worstcase, random), and one block of 256 takes 264 clocks.
- Run with Icarus Verilog and Verilator in the test runner (`scripts/run_tests.sh`).
- Not yet done: running the testbenches in the Vivado simulator, synthesis and timing at 100 MHz in Vivado, the
  Vivado block design with the packaged IP (Week 3).
