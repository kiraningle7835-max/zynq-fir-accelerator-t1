# build_vip_sim.tcl
# No-board verification for Week 3: AMD AXI Verification IP (master) -> AXI interconnect -> fir_ip.
# Builds the block design, then runs tb/tb_vip_fir.sv in xsim: 1,000 random blocks, bit-exact.
#
#     vivado -mode batch -source vivado/build_vip_sim.tcl        (batch: no window)
#   or, in the Vivado GUI: Tools > Run Tcl Script...
#
# Keep the repository in a SHORT path without spaces (for example C:/t1) to avoid the Windows
# "Spawn failed" problem seen earlier. The console output ends with
#     ALL 1000 BLOCKS BIT-EXACT PASS
# and is also written to results/week3_vip_1000block_console.txt by the xsim log (see end of file).
#
# NOT YET RUN: written without access to Vivado. If a command fails, read the message, fix that
# line and run again. The places most likely to need a change are marked CHECK.

set script_dir [file dirname [file normalize [info script]]]
set root       [file normalize [file join $script_dir ..]]
set part       xc7z020clg400-1
set proj_dir   [file join $root build vivado_vip]
set inc_dir    [file join $root build vip_inc]
file mkdir $inc_dir
file mkdir [file join $root results]

# tell the testbench where the vectors are (full path, forward slashes)
set f [open [file join $inc_dir vec_dir.svh] w]
puts $f "`define VEC_DIR_PATH \"[file join $root vectors]\""
close $f

create_project fir_vip $proj_dir -part $part -force
add_files -norecurse [list [file join $root rtl fir_engine.v] \
                           [file join $root rtl fir_ip.v] \
                           [file join $root rtl fir_ip_bd.v]]
update_compile_order -fileset sources_1

create_bd_design design_1

# clock and reset come from the testbench
set aclk    [create_bd_port -dir I -type clk -freq_hz 100000000 aclk]
set aresetn [create_bd_port -dir I -type rst aresetn]
set_property CONFIG.POLARITY ACTIVE_LOW $aresetn

# the processor stand-in: AXI VIP, master, AXI4-Lite
create_bd_cell -type ip -vlnv xilinx.com:ip:axi_vip:1.1 axi_vip_0
set_property -dict [list CONFIG.INTERFACE_MODE {MASTER} CONFIG.PROTOCOL {AXI4LITE} \
                         CONFIG.ADDR_WIDTH {32} CONFIG.DATA_WIDTH {32}] [get_bd_cells axi_vip_0]

# interconnect and our IP (module reference to the wrapper with the AXI interface attributes)
create_bd_cell -type ip -vlnv xilinx.com:ip:axi_interconnect:2.1 axi_ic_0
set_property -dict [list CONFIG.NUM_MI {1} CONFIG.NUM_SI {1}] [get_bd_cells axi_ic_0]
create_bd_cell -type module -reference fir_ip_bd fir_ip_0

connect_bd_net [get_bd_ports aclk] [get_bd_pins axi_vip_0/aclk] [get_bd_pins axi_ic_0/ACLK] \
    [get_bd_pins axi_ic_0/S00_ACLK] [get_bd_pins axi_ic_0/M00_ACLK] [get_bd_pins fir_ip_0/s_axi_aclk]
connect_bd_net [get_bd_ports aresetn] [get_bd_pins axi_vip_0/aresetn] [get_bd_pins axi_ic_0/ARESETN] \
    [get_bd_pins axi_ic_0/S00_ARESETN] [get_bd_pins axi_ic_0/M00_ARESETN] [get_bd_pins fir_ip_0/s_axi_aresetn]
connect_bd_intf_net [get_bd_intf_pins axi_vip_0/M_AXI] [get_bd_intf_pins axi_ic_0/S00_AXI]
connect_bd_intf_net [get_bd_intf_pins axi_ic_0/M00_AXI] [get_bd_intf_pins fir_ip_0/S_AXI]

# address map: 4 KB at 0x44A00000 (same as tb_vip_fir.sv BASE)
assign_bd_address
set seg [get_bd_addr_segs -of_objects [get_bd_addr_spaces axi_vip_0/Master_AXI]]
puts "---- address map ----"
foreach s $seg { puts "[get_property NAME $s] offset=[get_property OFFSET $s] range=[get_property RANGE $s]" }
# CHECK: if the tool picked another offset or range, uncomment and edit:
# set_property offset 0x44A00000 [get_bd_addr_segs {axi_vip_0/Master_AXI/SEG_fir_ip_0_reg0}]
# set_property range  4K         [get_bd_addr_segs {axi_vip_0/Master_AXI/SEG_fir_ip_0_reg0}]

validate_bd_design
save_bd_design

make_wrapper -files [get_files [file join $proj_dir fir_vip.srcs sources_1 bd design_1 design_1.bd]] -top
add_files -norecurse [file join $proj_dir fir_vip.gen sources_1 bd design_1 hdl design_1_wrapper.v]
update_compile_order -fileset sources_1

# generate the IP output products (this creates the VIP package that the testbench imports)
set bdfile [get_files [file join $proj_dir fir_vip.srcs sources_1 bd design_1 design_1.bd]]
generate_target all $bdfile
export_ip_user_files -of_objects $bdfile -no_script -sync -force -quiet

# find the real name of the VIP instance (it is normally design_1_axi_vip_0_0) and tell the testbench
set vipname design_1_axi_vip_0_0
foreach ip [get_ips -all -quiet *axi_vip*] { set vipname $ip }
puts "VIP instance name: $vipname"
puts "VIP package files: [get_files -all -quiet *${vipname}_pkg*]"
set f [open [file join $inc_dir vec_dir.svh] a]
puts $f "`define VIP_PKG ${vipname}_pkg"
puts $f "`define VIP_MST_T ${vipname}_mst_t"
close $f

# simulation sources: the testbench is a simulation source, not a design source
add_files -fileset sim_1 -norecurse [list [file join $root tb tb_vip_fir.sv] [file join $root tb vec_dir.svh]]
set_property top tb_vip_fir [get_filesets sim_1]
set_property top_lib xil_defaultlib [get_filesets sim_1]
# build/vip_inc first, so its vec_dir.svh (with your real path) wins over tb/vec_dir.svh
set_property include_dirs [list $inc_dir [file join $root tb]] [get_filesets sim_1]
set_property -name {xsim.simulate.runtime} -value {-all} -objects [get_filesets sim_1]
update_compile_order -fileset sim_1

# CHECK: the VIP package name below must match the instance name in the tb (design_1_axi_vip_0_0)
launch_simulation
run all

# xsim also writes everything to build/vivado_vip/fir_vip.sim/sim_1/behav/xsim/simulate.log
puts "Console log: [file join $proj_dir fir_vip.sim sim_1 behav xsim simulate.log]"
puts "Copy it to results/week3_vip_1000block_console.txt and commit it."
close_sim
