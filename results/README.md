# results/

| File                              | What it is                                                                                                                            | How it was made                                                          |
| --------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------ |
| `week3_test_log.txt`              | Output of `bash scripts/run_tests.sh` from a fresh copy of the repository                                                             | automatic checks, run in a Linux sandbox (Icarus, Verilator, gcc, NumPy) |
| `week3_1000block_console.txt`     | Console log of the **unmodified C driver** running 1,000 random blocks on the real RTL (Verilator), with the correctness summary line | `run_tests.sh`, step "unmodified driver on the real RTL"                 |
| `week3_vip_1000block_console.txt` | Console log of the 1,000-block test through AMD AXI VIP in Vivado xsim                                                                |
| `vivado_timing/`                  | Post-route timing, utilisation and `check_timing` reports at 100 MHz                                                                  |

Nothing in this folder was run on a board.
