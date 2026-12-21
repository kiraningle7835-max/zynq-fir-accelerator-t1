/* fir_ip_model.h
 * A C model of the FIR IP's register interface, used to test the driver on a PC.
 * It follows docs/regmap.md. It is NOT the RTL: it was written separately from the RTL,
 * and the RTL is tested on its own (tb/tb_fir_ip.sv) and together with the driver
 * (sw/sim/driver_on_rtl.cpp).
 *
 * The model provides fir_port_read32 and fir_port_write32 (see fir_port.h).
 * It also lets a test make the IP misbehave: report a wrong ID, or never finish.
 */
#ifndef FIR_IP_MODEL_H
#define FIR_IP_MODEL_H

#include <stdint.h>

#define MODEL_BASE 0x43C00000u    /* the base address the tests use; anything else reads as 0 */

void     model_power_on(void);           /* back to the state after power-up */
void     model_set_busy_polls(int n);    /* how many STATUS reads show 'busy' after a start */
void     model_set_hang(int on);         /* 1: a started block never finishes */
void     model_set_id(uint32_t id);      /* change the ID the model reports */
uint32_t model_read_count(void);         /* number of register reads since power-on */
uint32_t model_write_count(void);        /* number of register writes since power-on */

#endif
