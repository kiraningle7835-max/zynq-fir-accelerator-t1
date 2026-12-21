# Third-party material

Nothing from the list below is copied into this repository. Each item is either a tool that was run, or a
specification that was followed.

## Tools used to build and check the project (not redistributed)

| Item                              | Used for                                                                        | Licence / terms                                      |
| --------------------------------- | ------------------------------------------------------------------------------- | ---------------------------------------------------- |
| AMD Vivado and Vitis 2026.2       | Day-0 project, AXI VIP simulation, (Week 3) block design                        | AMD licence terms, installed by the user             |
| AMD AXI Verification IP, AXI GPIO | Day-0 testbench `day0/tb_vip.sv` instantiates them from the Vivado IP catalogue | AMD licence terms; the IP itself is not in this repo |
| Icarus Verilog                    | RTL testbenches in `scripts/run_tests.sh`                                       | GPL-2.0                                              |
| Verilator                         | Lint and the driver-on-RTL simulation                                           | LGPL-3.0 / Artistic-2.0                              |
| Yosys                             | One-off indicative DSP and RAM count (not in the repo)                          | ISC                                                  |
| Python 3, NumPy                   | Golden model and independent vector check                                       | PSF licence, BSD-3-Clause                            |
| GCC (MSYS2 on Windows)            | C reference, driver and C tests                                                 | GPL-3.0 with runtime library exception               |

## Specifications followed

- Project T-1 document and Week 1 feedback, Winter Semiconductor School 2026, SSA IIT Bombay.
- AMBA AXI4-Lite protocol (Arm). Only the protocol rules were followed; no Arm code is used.

## Code and ideas written elsewhere

All source files in this repository were written for this project. Where an AI assistant helped, see `docs/AI_USE.md`.
If any code is later taken from another project, it must be listed here with its source URL and licence.
