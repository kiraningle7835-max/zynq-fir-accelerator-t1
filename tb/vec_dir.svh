// vec_dir.svh : default location of the vectors folder, used by tb_vip_fir.sv.
// vivado/build_vip_sim.tcl writes build/vip_inc/vec_dir.svh with the real full path, and that
// file is found first. Edit the line below only if you add tb_vip_fir.sv to a project yourself.
// Use forward slashes, even on Windows.
`ifndef VEC_DIR_PATH
`define VEC_DIR_PATH "../vectors"
`endif
