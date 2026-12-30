# run_ip_timing.tcl
# Synthesise and implement fir_ip on its own at 100 MHz and report timing. No board is needed,
# and no block design: this is the quickest way to get real timing numbers for the IP.
#
# Run from anywhere:
#     vivado -mode batch -source vivado/run_ip_timing.tcl
# Results go to results/vivado_timing/ :
#     timing_summary_post_route.rpt   setup and hold slack, all path groups
#     check_timing.rpt                should show 0 for every check (no unconstrained paths)
#     utilization.rpt, power.rpt, drc.rpt
#     timing_result.txt               one line: WNS, WHS and PASS or FAIL
#
# NOT YET RUN: written without access to Vivado. If a command fails, read the message,
# fix that line and run again.

set script_dir [file dirname [file normalize [info script]]]
set root       [file normalize [file join $script_dir ..]]
set part       xc7z020clg400-1
set outdir     [file join $root results vivado_timing]
file mkdir $outdir

set_part $part
read_verilog [file join $root rtl fir_engine.v]
read_verilog [file join $root rtl fir_ip.v]
read_xdc     [file join $root constraints fir_ooc.xdc]

synth_design -top fir_ip -part $part -mode out_of_context
report_utilization -file [file join $outdir utilization_post_synth.rpt]

opt_design
place_design
phys_opt_design
route_design

report_timing_summary -delay_type min_max -report_unconstrained -max_paths 10 \
    -file [file join $outdir timing_summary_post_route.rpt]
check_timing -verbose -file [file join $outdir check_timing.rpt]
report_utilization -file [file join $outdir utilization.rpt]
report_power       -file [file join $outdir power.rpt]
report_drc         -file [file join $outdir drc.rpt]
write_checkpoint -force [file join $outdir fir_ip_routed.dcp]

# Worst setup slack (WNS) and worst hold slack (WHS) after routing
set wns [get_property SLACK [lindex [get_timing_paths -delay_type max -max_paths 1] 0]]
set whs [get_property SLACK [lindex [get_timing_paths -delay_type min -max_paths 1] 0]]
if {$wns >= 0 && $whs >= 0} { set verdict PASS } else { set verdict FAIL }
set line "fir_ip at 100 MHz, post-route: WNS = $wns ns, WHS = $whs ns -> $verdict"
puts $line
set f [open [file join $outdir timing_result.txt] w]
puts $f $line
puts $f "Open check_timing.rpt and confirm that every check reports 0 (no unconstrained paths)."
close $f
