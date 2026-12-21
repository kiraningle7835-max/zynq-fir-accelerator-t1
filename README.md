# T-1: Zynq FIR accelerator with a Vitis driver

Winter Semiconductor School 2026, project T-1 (team of 2).-Sai Ingle(25B3982) and Rajat Tiwari(25B3937)
Goal: a 16-tap fixed-point FIR filter in the programmable logic of a Zynq-7000, controlled through an AXI4-Lite
register interface, and an honest measurement of the speed-up over software.

No board is available, so the project follows the simulation fallback in the project document (AXI Verification IP,
cycle counts instead of wall-clock times).

## Week 1 contents

| Folder or file | What it is |
| `docs/day0_log.md` | Vivado and Vitis Day-0 log |
| `docs/regmap.md` | Kernel definition and AXI4-Lite register map (interface freeze) |
| `docs/fir_engine_sketch.md` | FIR engine design sketch |
| `scripts/golden.py` | Python golden model (the reference for correctness) |
| `scripts/gen_vectors.py` | Makes the test vectors in `vectors/` |
| `vectors/` | Test sets: zeros, impulse, saturate, alternating, random (inputs, coefs, expected) |
| `sw/fir_ref.c`, `sw/fir_ref.h` | C reference filter |
| `sw/test_fir_ref.c` | Checks the C filter against the vectors |
| `rtl/fir_engine.v` | FIR engine (pipelined, 16 multipliers) |
| `tb/tb_fir_engine.sv` | Self-checking testbench for the engine |
| `day0/tb_vip.sv` | Day-0 testbench (AXI VIP master reads and writes a GPIO register) |

## How to run

Golden model self-test, then make the vectors:

    cd scripts
    python golden.py
    python gen_vectors.py

C reference check (needs gcc):

    cd sw
    gcc -Wall -O2 -o test_fir_ref test_fir_ref.c fir_ref.c
    ./test_fir_ref ../vectors

FIR engine in Vivado: add `rtl/fir_engine.v` as a design source and `tb/tb_fir_engine.sv` as a simulation source,
set `tb_fir_engine` as the top, change `VEC_DIR` near the top of the testbench to the full path of `vectors/`, and run
Behavioral Simulation. It should print `ALL TESTS PASS`.

## Status

Week 1: Day-0 check, golden model, test vectors, C reference, register map (draft v1.0), FIR engine RTL (simulated).(completed)
(Week 2): AXI4-Lite slave with buffers, driver, simulation with the VIP.(completed)
