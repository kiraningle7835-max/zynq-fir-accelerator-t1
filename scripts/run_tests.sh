#!/usr/bin/env bash
# run_tests.sh : the one command that runs every automatic check in this repository.
#
#   bash scripts/run_tests.sh            (run it from the repository root)
#
# It needs python3 with numpy and gcc. If iverilog and verilator are installed it also runs
# the RTL simulations; otherwise those steps are skipped and the summary says so.
# (On Windows use the MSYS2 shell. In Vivado, run tb/tb_fir_ip.sv and tb/tb_fir_engine.sv in xsim instead.)

set -u
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"
B="$ROOT/build"; mkdir -p "$B" results
VEC="$ROOT/vectors"
PASS=(); FAIL=(); SKIP=()

step() {            # step "name" command...   (a step passes when its command exits with 0)
    local name="$1"; shift
    echo; echo "=== $name ==="
    if "$@"; then PASS+=("$name"); else FAIL+=("$name"); fi
}
skip() { echo; echo "=== $1: SKIPPED ($2) ==="; SKIP+=("$1"); }
need() { command -v "$1" >/dev/null 2>&1; }
has_pass() { grep -q "$1" "$2"; }

step "golden model self-test"            python3 scripts/golden.py
step "generate vectors"                  python3 scripts/gen_vectors.py
step "independent vector check (numpy)"  python3 scripts/check_vectors.py
step "register map cross-check"          python3 scripts/check_regmap.py

step "C reference vs vectors" bash -c "gcc -Wall -Wextra -O2 -o '$B/test_fir_ref' sw/test_fir_ref.c sw/fir_ref.c && '$B/test_fir_ref' '$VEC'"
step "driver vs C model of the IP" bash -c "gcc -Wall -Wextra -O2 -Isw/driver -Isw -Isw/sim -o '$B/test_fir_driver' sw/sim/test_fir_driver.c sw/sim/fir_ip_model.c sw/driver/fir_driver.c sw/fir_ref.c && '$B/test_fir_driver' '$VEC'"
step "driver and board port compile (strict warnings)" bash -c "gcc -Wall -Wextra -Wpedantic -Wconversion -O2 -c -Isw/driver sw/driver/fir_driver.c -o '$B/fir_driver.o' && gcc -Wall -Wextra -Wpedantic -O2 -c -Isw/driver sw/board/port_board.c -o '$B/port_board.o'"

if need verilator; then
    step "RTL lint (Verilator -Wall)" verilator --lint-only -Wall -Wno-DECLFILENAME -Wno-UNUSEDSIGNAL -Wno-UNUSEDPARAM --top-module fir_ip rtl/fir_ip.v rtl/fir_engine.v
else skip "RTL lint" "verilator not installed"; fi

if need iverilog; then
    step "engine testbench (iverilog)" bash -c "iverilog -g2012 -o '$B/tb_engine' -Ptb_fir_engine.VEC_DIR=\\\"$VEC\\\" tb/tb_fir_engine.sv rtl/fir_engine.v 2>&1 | grep -v timescale; vvp '$B/tb_engine' | grep -v WARNING | tee '$B/engine.log' | tail -14; grep -q 'ALL TESTS PASS' '$B/engine.log'"
    step "IP testbench, random stalls (iverilog)" bash -c "iverilog -g2012 -o '$B/tb_ip' -Ptb_fir_ip.VEC_DIR=\\\"$VEC\\\" tb/tb_fir_ip.sv rtl/fir_ip.v rtl/fir_engine.v 2>&1 | grep -v timescale; vvp '$B/tb_ip' | grep -v WARNING | tee '$B/ip_stalls.log' | tail -16; grep -q 'ALL TESTS PASS' '$B/ip_stalls.log'"
    step "IP testbench, back to back (iverilog)" bash -c "iverilog -g2012 -o '$B/tb_ip0' -Ptb_fir_ip.VEC_DIR=\\\"$VEC\\\" -Ptb_fir_ip.RANDOM_STALLS=0 tb/tb_fir_ip.sv rtl/fir_ip.v rtl/fir_engine.v 2>&1 | grep -v timescale; vvp '$B/tb_ip0' | grep -v WARNING | tee '$B/ip_b2b.log' | tail -3; grep -q 'ALL TESTS PASS' '$B/ip_b2b.log'"
else skip "iverilog testbenches" "iverilog not installed"; fi

if need verilator && need g++ && need make; then
    step "unmodified driver on the real RTL (Verilator)" bash -c "
        rm -rf '$B/vl' && mkdir -p '$B/vl' &&
        gcc -O2 -Isw/driver -c sw/driver/fir_driver.c -o '$B/vl/fir_driver.o' &&
        gcc -O2 -Isw -c sw/fir_ref.c -o '$B/vl/fir_ref.o' &&
        verilator --cc --exe --build -O2 -Wno-fatal -Wno-WIDTH --top-module fir_ip --Mdir '$B/vl' \
          -CFLAGS '-I$ROOT/sw -I$ROOT/sw/driver' -LDFLAGS '$B/vl/fir_driver.o $B/vl/fir_ref.o' \
          '$ROOT/rtl/fir_ip.v' '$ROOT/rtl/fir_engine.v' '$ROOT/sw/sim/driver_on_rtl.cpp' -o driver_on_rtl >'$B/vl_build.log' 2>&1 &&
        '$B/vl/driver_on_rtl' '$VEC' | tee '$B/driver_on_rtl.log' && grep -q 'ALL DRIVER-ON-RTL TESTS PASS' '$B/driver_on_rtl.log' &&
        cp '$B/driver_on_rtl.log' '$ROOT/results/week3_1000block_console.txt'"
else skip "driver on the RTL" "verilator, g++ or make not installed"; fi

if need verilator && verilator --version | grep -q "Verilator 5"; then
    step "VIP testbench logic vs RTL, stand-in VIP (Verilator 5)" bash -c "
        rm -rf '$B/vip_mock' &&
        verilator --binary --timing -Wno-fatal -Wno-lint -Wno-style --top-module tb_vip_fir -Mdir '$B/vip_mock' \
          -I'$ROOT/tb' '-DVEC_DIR_PATH=\"$VEC\"' \
          '$ROOT/tb/mock_vip/mock_axi_if.sv' '$ROOT/tb/mock_vip/mock_vip_pkg.sv' '$ROOT/tb/mock_vip/mock_design_1.sv' \
          '$ROOT/rtl/fir_engine.v' '$ROOT/rtl/fir_ip.v' '$ROOT/rtl/fir_ip_bd.v' '$ROOT/tb/tb_vip_fir.sv' >'$B/vip_mock_build.log' 2>&1 &&
        '$B/vip_mock/Vtb_vip_fir' | tee '$B/vip_mock.log' && grep -q 'ALL 1000 BLOCKS BIT-EXACT PASS' '$B/vip_mock.log'"
else skip "VIP testbench logic (stand-in VIP)" "needs Verilator 5 or newer"; fi

echo; echo "=================== SUMMARY ==================="
for n in "${PASS[@]:-}"; do [ -n "$n" ] && echo "PASS   $n"; done
for n in "${SKIP[@]:-}"; do [ -n "$n" ] && echo "SKIP   $n"; done
for n in "${FAIL[@]:-}"; do [ -n "$n" ] && echo "FAIL   $n"; done
if [ "${#FAIL[@]}" -eq 0 ]; then echo "ALL CHECKS PASSED"; exit 0; else echo "${#FAIL[@]} CHECK(S) FAILED"; exit 1; fi
