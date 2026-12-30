/* port_board.c
 * The platform file for the Zynq board (bare-metal Vitis application).
 * Memory-mapped access: the IP registers sit at the address given in the Vivado Address Editor.
 * 'volatile' stops the compiler from removing or reordering the accesses.
 *
 * (Xil_In32 and Xil_Out32 from xil_io.h do the same thing, and can replace the two lines below.)
 *
 * Not run yet: it needs the board, which this project does not have until Week 3 (or never,
 * if the simulation fallback is used). It is compiled on the PC as a syntax check.
 */
#include "fir_port.h"

uint32_t fir_port_read32(uintptr_t address)
{
    return *(volatile uint32_t *)address;
}

void fir_port_write32(uintptr_t address, uint32_t value)
{
    *(volatile uint32_t *)address = value;
}
