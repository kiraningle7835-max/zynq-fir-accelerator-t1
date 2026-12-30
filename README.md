# T-1: Zynq FIR accelerator with a Vitis driver

Winter Semiconductor School 2026, project T-1 (team of 2).
Goal: a 16-tap fixed-point FIR filter in the programmable logic of a Zynq-7000, controlled through an AXI4-Lite
register interface, and an honest measurement of the speed-up over software.

No board is available, so the project follows the simulation fallback in the project document: simulation instead of
hardware, and **cycle counts instead of wall-clock times**.

## Kernel in one line

    y[n] = saturate16( ( S[n] + 0x4000 ) >> 15 ),   S[n] = sum over k = 0..15 of h[k] * x[n-k],   x[m < 0] = 0

`S[n]` is an **exact 36-bit sum** (no clipping inside). Only the final output is saturated. Details: `docs/regmap.md` v1.1.

## What is in the repo

| Path                                   | What it is                                                                                                                 |
| -------------------------------------- | -------------------------------------------------------------------------------------------------------------------------- |
| `docs/regmap.md`                       | Kernel definition and AXI4-Lite register map, v1.1 (with change log)                                                       |
| `docs/fir_engine_sketch.md`            | FIR engine design sketch (pipelined, 16 multipliers)                                                                       |
| `docs/day0_log.md`                     | Vivado and Vitis Day-0 log                                                                                                 |
| `AI_USE.md`                            | How AI was used, and how its output was checked                                                                            |
| `rtl/fir_engine.v`                     | FIR engine (delay line, 16 multipliers, adder tree, round, saturate)                                                       |
| `rtl/fir_ip.v`                         | AXI4-Lite slave: registers, 256-word input and output buffers, engine                                                      |
| `tb/tb_fir_engine.sv`                  | Self-checking testbench for the engine                                                                                     |
| `tb/tb_fir_ip.sv`                      | Self-checking testbench for the whole IP (AXI4-Lite master with random stalls and protocol monitors)                       |
| `scripts/golden.py`                    | Python golden model (the reference for correctness)                                                                        |
| `scripts/gen_vectors.py`               | Makes the seven test sets in `vectors/`                                                                                    |
| `scripts/check_vectors.py`             | Independent NumPy check of every `expected.hex`                                                                            |
| `scripts/check_regmap.py`              | Checks that the register map, the driver header and the RTL agree                                                          |
| `scripts/run_tests.sh`                 | Runs everything below in one command                                                                                       |
| `vectors/`                             | zeros, impulse, saturate, alternating, **worstcase**, random, **random1000** (Week 3)                                      |
| `sw/fir_ref.c`, `.h`, `test_fir_ref.c` | C reference filter and its test                                                                                            |
| `sw/driver/`                           | Driver (`fir_driver.c/.h`) and the one-file platform hook (`fir_port.h`)                                                   |
| `sw/board/port_board.c`                | Port for a real Zynq (volatile pointers). Compiled only, never run on a board                                              |
| `sw/sim/`                              | C model of the register interface, driver tests, and the Verilator harness that runs the unmodified driver on the real RTL |
| `day0/tb_vip.sv`                       | Day-0 testbench (AXI VIP master reads and writes a GPIO register)                                                          |
| `rtl/fir_ip_bd.v`                      | Wrapper that only adds AXI interface attributes, for use as a module reference in a Vivado block design                    |
| `tb/tb_vip_fir.sv`                     | Week 3: AXI VIP master runs the 1,000-block test through an interconnect (Vivado xsim)                                     |
| `tb/mock_vip/`                         | Stand-in for the VIP so `tb_vip_fir.sv` can be checked without Vivado (not used in Vivado)                                 |
| `constraints/`                         | `fir_ooc.xdc` (100 MHz clock, I/O delays), `fir_zynq.xdc` (PS design)                                                      |
| `vivado/`                              | Tcl scripts: timing at 100 MHz, VIP simulation, Zynq bitstream. See `vivado/README.md`                                     |
| `scripts/mutate.py`                    | Mutation test: 15 deliberate bugs in `fir_ip.v`, the testbench must catch all                                              |
| `results/`                             | Logs. See `results/README.md` for which files exist and which still have to come from Vivado                               |

## Test vectors

Seven sets. `saturate` and `worstcase` use full-range inputs and coefficients, so the 36-bit sum and the output
saturation are really exercised. The `random` set has 100 blocks and cycles through coefficient ranges
(1000, 3000, 8000, 16384, 32767), with some blocks forcing -32768 into a tap. Every `expected.hex` is checked by the
golden model and again by an independent NumPy convolution.

## How to run

One command (needs Python 3 with NumPy, gcc, Icarus Verilog, Verilator; steps whose tool is missing are skipped and
reported):

    bash scripts/run_tests.sh

Last result: see `results/week3_test_log.txt` (made from a fresh copy of the repository).

In Vivado: add `rtl/fir_engine.v` and `rtl/fir_ip.v` as design sources, `tb/tb_fir_engine.sv` or `tb/tb_fir_ip.sv` as
the simulation source, set the testbench as top, change `VEC_DIR` near the top of the testbench to the full path of
`vectors/`, and run Behavioral Simulation. Each should print `ALL TESTS PASS`.

## Week 2 status

Done and passing in Icarus Verilog / Verilator / gcc:

- FIR engine and AXI4-Lite slave, simulated on all vector sets, 264 clocks for a 256-sample block.
- Driver compiled with `-Wall -Wextra -Wpedantic -Wconversion` and tested against a C model and against the real RTL.
- Mutation testing: 15 deliberate bugs in `fir_ip.v`, all caught by the testbench.

Measured in simulation (ideal AXI master, so a lower bound for a real ARM): one 256-sample `fir_run` is 264 compute
clocks, 258 writes + 347 reads, about 1812 bus clocks end to end; about 85 % of that is moving data.

## Week 3 status

No board is available, so the project follows the note in the Week 3 requirements: verify with AMD's AXI
verification IP in simulation. Cycle counts replace wall-clock times.
All Vivado results below are from Vivado 2026.2, part xc7z020clg400-1, 29 December 2026.

| Week 3 item                                                       | Result                                                                                                                                                                                                                                                                                                                                                                                                     |
| ----------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| 1,000-block random test, bit-exact against the golden model       | **Done in simulation.** (a) Unmodified C driver on the real RTL (Verilator): 283,904 output samples compared, 0 failures, `results/week3_1000block_console.txt`. (b) AMD AXI VIP master -> AXI interconnect -> `fir_ip` in Vivado xsim (`vivado/build_vip_sim.tcl`, `tb/tb_vip_fir.sv`): 1,000 blocks, 256,000 outputs compared, 0 errors, 264 cycles per block, `results/week3_vip_1000block_console.txt` |
| Block design, XDC, bitstream                                      | **Built, not run on hardware.** `vivado/build_zynq_bitstream.tcl` builds Zynq PS + `fir_ip` at 100 MHz and writes the bitstream and `fir_zynq.xsa` to `results/vivado_zynq/`. The bitstream was never loaded onto a board                                                                                                                                                                                  |
| Close timing at 100 MHz, WNS and WHS >= 0, no unconstrained paths | **Met.** IP alone (out of context, `results/vivado_timing/`): WNS +2.721 ns, WHS +0.118 ns. Full Zynq design (`results/vivado_zynq/`): WNS +2.622 ns, WHS +0.033 ns. `check_timing.rpt` is in both folders                                                                                                                                                                                                 |
| Same unmodified C driver on the board, serial console log         | **Not possible, no board.** Replaced by the simulations above. The driver source is byte-identical to Week 2                                                                                                                                                                                                                                                                                               |

Notes on the timing numbers:

- The IP-alone run needs assumed input and output delays (`constraints/fir_ooc.xdc`). The first run used a minimum
  input delay of 0.5 ns and gave WHS = -0.037 ns on input pins; the cause was that the stand-alone run models a clock
  delay inside the IP (about 0.97 ns) but none for the outside logic. The minimum was raised to 1.0 ns, which is a
  realistic clock-to-output delay for the sending flip-flop. The full Zynq run does not use any assumed delays
  and also passes.
- Hold margin in the full system is small (+0.033 ns) but positive after routing.

Honest limits: nothing was run on a board, so "first correct block on the board" is replaced by simulation.
`sw/board/port_board.c` is compile-checked only. The simulations prove that the driver and the RTL agree with the
golden model. They do not prove anything about the AXI timing of a real ARM.

## Known limits

- `tb_fir_engine`, `tb_fir_ip` and `tb_vip_fir` have all passed in the Vivado simulator (xsim). Logs: `results/xsim_ip.txt`
  (IP testbench), `results/week3_vip_1000block_console.txt` (VIP). The IP testbench log was made in Week 2 with the
  same RTL; Week 3 only added an optional 1,000-block mode to that testbench.
- Utilisation: see `results/vivado_timing/utilization.rpt` (the earlier Yosys estimate was only indicative).
- `sw/board/port_board.c` is compile-checked only; nothing has run on a board.
-  The AMD VIP simulation prints protocol-checker warnings at reset: the IP's AWREADY, WREADY and ARREADY outputs are high
  during reset, while AMD recommends low. All 1,000 blocks still pass and the registers behave correctly. Cosmetic;
  could be fixed by gating the ready outputs with the reset signal.

Team members-
Sai S. Ingle (25B3982) 
Rajat Tiwari(25B3937) :Github account-rtdestroyer 
