# fir_ooc.xdc
# Timing constraints for implementing the fir_ip block on its own (out-of-context) at 100 MHz.
# Used by vivado/run_ip_timing.tcl. Inside the full Zynq design the clock comes from the
# processing system (FCLK_CLK0 = 100 MHz) and its constraint is added by the PS7 IP itself.

# 100 MHz clock: period 10 ns
create_clock -name s_axi_aclk -period 10.000 [get_ports s_axi_aclk]

# The AXI4-Lite pins are driven and read by other logic in the same clock domain. Assume that
# logic uses 2 ns of the 10 ns period (setup) and holds data for at least 1.0 ns after the clock edge (see the note below).
# These delays make every input and output path constrained, so there are no unconstrained paths.
#
# Why the minimum input delay is 1.0 ns (it was 0.5 ns in the first run, which gave WHS = -0.037 ns):
# in this stand-alone run the clock reaches the flip-flops inside the IP about 0.97 ns after the clock
# pin (clock network delay), but Vivado assumes the outside logic that launches the inputs has NO clock
# delay. That is not true in a real system: the launching flip-flop sits on the same clock network and has
# its own clock-to-Q delay (about 0.3 to 0.5 ns) and wire delay. 1.0 ns is a conservative stand-in for
# that. The full Zynq run (vivado/build_zynq_bitstream.tcl) has the real launching logic and does not
# need this assumption.
set_input_delay  -clock [get_clocks s_axi_aclk] -max  2.000 [get_ports -filter {DIRECTION == IN && NAME != "s_axi_aclk"}]
set_input_delay  -clock [get_clocks s_axi_aclk] -min  1.000 [get_ports -filter {DIRECTION == IN && NAME != "s_axi_aclk"}]
set_output_delay -clock [get_clocks s_axi_aclk] -max  2.000 [get_ports -filter {DIRECTION == OUT}]
set_output_delay -clock [get_clocks s_axi_aclk] -min -0.500 [get_ports -filter {DIRECTION == OUT}]
