/* fir_port.h
 * The ONLY place where the driver touches the outside world.
 *
 * The driver (fir_driver.c) never reads or writes memory directly. It calls these two
 * functions, and each platform provides them:
 *
 *   board (Zynq)        sw/board/port_board.c       reads and writes the AXI4-Lite address
 *   simulation, C model sw/sim/fir_ip_model.c       a C model of the register map
 *   simulation, RTL     sw/sim/driver_on_rtl.cpp    drives the AXI4-Lite pins of the real RTL
 *
 * That is how the SAME, unmodified fir_driver.c runs in simulation and on the board.
 * Only the file that provides these two functions changes.
 */
#ifndef FIR_PORT_H
#define FIR_PORT_H

#include <stdint.h>

/* Read one 32-bit register. 'address' is the full bus address (base + offset). */
uint32_t fir_port_read32(uintptr_t address);

/* Write one 32-bit register. */
void fir_port_write32(uintptr_t address, uint32_t value);

#endif
