# build_zynq_bitstream.tcl
# Zynq-7000 block design: processing system + fir_ip, implemented at 100 MHz, bitstream written.
# This builds without a board (it only needs the xc7z020 part). Use it to get post-implementation
# timing for the whole system, and the .xsa file that Vitis needs if a board becomes available.
#
#     vivado -mode batch -source vivado/build_zynq_bitstream.tcl
#
# Results: results/vivado_zynq/  (timing summary, check_timing, utilization, power, bit file, .xsa)
#
# NOT YET RUN: written without access to Vivado. The block design commands (the module
# reference, the connection automation and the address assignment) are the most likely to need
# a small fix; read the message and fix that line.

set script_dir [file dirname [file normalize [info script]]]
set root       [file normalize [file join $script_dir ..]]
set part       xc7z020clg400-1
set proj_dir   [file join $root build vivado_zynq]
set outdir     [file join $root results vivado_zynq]
file mkdir $outdir

create_project fir_zynq $proj_dir -part $part -force
add_files -norecurse [list [file join $root rtl fir_engine.v] \
                           [file join $root rtl fir_ip.v] \
                           [file join $root rtl fir_ip_bd.v]]
add_files -fileset constrs_1 -norecurse [file join $root constraints fir_zynq.xdc]
update_compile_order -fileset sources_1

create_bd_design design_1

# processing system, 100 MHz fabric clock, one general-purpose master port
create_bd_cell -type ip -vlnv xilinx.com:ip:processing_system7:5.5 ps7
apply_bd_automation -rule xilinx.com:bd_rule:processing_system7 \
    -config {make_external "FIXED_IO, DDR" apply_board_preset "0" Master "Disable" Slave "Disable"} \
    [get_bd_cells ps7]
set_property -dict [list CONFIG.PCW_USE_M_AXI_GP0 {1} \
                         CONFIG.PCW_EN_CLK0_PORT {1} \
                         CONFIG.PCW_FPGA0_PERIPHERAL_FREQMHZ {100}] [get_bd_cells ps7]

# our IP, from the RTL wrapper (module reference)
create_bd_cell -type module -reference fir_ip_bd fir_ip_0

# interconnect, reset and clock wiring; the automation does it all
apply_bd_automation -rule xilinx.com:bd_rule:axi4 \
    -config {Clk_master {Auto} Clk_slave {Auto} Clk_xbar {Auto} Master {/ps7/M_AXI_GP0} \
             Slave {/fir_ip_0/S_AXI} intc_ip {New AXI Interconnect} master_apm {0}} \
    [get_bd_intf_pins fir_ip_0/S_AXI]
assign_bd_address

puts "---- address map (the driver base address is the Offset below) ----"
foreach seg [get_bd_addr_segs] { puts "[get_property NAME $seg]  offset=[get_property OFFSET $seg]  range=[get_property RANGE $seg]" }

validate_bd_design
save_bd_design

make_wrapper -files [get_files [file join $proj_dir fir_zynq.srcs sources_1 bd design_1 design_1.bd]] -top
add_files -norecurse [file join $proj_dir fir_zynq.gen sources_1 bd design_1 hdl design_1_wrapper.v]
set_property top design_1_wrapper [current_fileset]
update_compile_order -fileset sources_1

launch_runs impl_1 -to_step write_bitstream -jobs 4
wait_on_run impl_1

open_run impl_1
report_timing_summary -delay_type min_max -report_unconstrained -max_paths 10 \
    -file [file join $outdir timing_summary_post_route.rpt]
check_timing -verbose -file [file join $outdir check_timing.rpt]
report_utilization -file [file join $outdir utilization.rpt]
report_power       -file [file join $outdir power.rpt]

set wns [get_property SLACK [lindex [get_timing_paths -delay_type max -max_paths 1] 0]]
set whs [get_property SLACK [lindex [get_timing_paths -delay_type min -max_paths 1] 0]]
if {$wns >= 0 && $whs >= 0} { set verdict PASS } else { set verdict FAIL }
set line "Zynq design at 100 MHz, post-route: WNS = $wns ns, WHS = $whs ns -> $verdict"
puts $line
set f [open [file join $outdir timing_result.txt] w]
puts $f $line
close $f

file copy -force [file join $proj_dir fir_zynq.runs impl_1 design_1_wrapper.bit] $outdir
write_hw_platform -fixed -include_bit -force [file join $outdir fir_zynq.xsa]
