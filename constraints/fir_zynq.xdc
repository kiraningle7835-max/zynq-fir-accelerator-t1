# fir_zynq.xdc
# Constraints for the full Zynq design (vivado/build_zynq_bitstream.tcl).
#
# The only clock is FCLK_CLK0 from the processing system. The PS7 IP already creates its
# constraint (100 MHz), so nothing has to be written here for it. The DDR and the fixed I/O
# (MIO) are constrained by the PS7 IP as well.
#
# This design has no other pins in the programmable logic. If you add some later (LEDs,
# buttons), add their PACKAGE_PIN and IOSTANDARD lines here, taken from the board's
# documentation.
#
# Only needed if the tool reports the clock as unconstrained (it should not):
# create_clock -name FCLK0 -period 10.000 [get_pins design_1_i/ps7/inst/PS7_i/FCLKCLK[0]]
