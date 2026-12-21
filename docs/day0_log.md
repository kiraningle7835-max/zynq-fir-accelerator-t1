# T-1 Day-0 Log (Week 1)

Project: T-1 Zynq FIR accelerator with a Vitis driver
Member: Sai Santosh Ingle (25B3982) Partner: Rajat Tiwari (25B3937)
Date of check:11 December 2026

## 1. Tools installed

| Tool | Version
| AMD Vivado | 2026.2
| AMD Vitis Unified IDE | 2026.2
| Simulator | Vivado Simulator (XSim) 2026.2

## 2. Board status (important)

No Zynq-7000 board is available to us. My mentor confirmed that I should use the fallback described in the
project document: simulation with AMD's AXI Verification IP (VIP) acting as the processor, with cycle counts
reported instead of wall-clock speed-up.
Because of this, the Day-0 steps that need a board were replaced by simulation equivalents.

## 3. Check 1: Vivado targets a Zynq-7000 part

- The project (`project_222`) was first created with the default part, a Versal device
  (`xcvc1502-nsvg1369-1LHP-i-L`). This is not a Zynq-7000.
- Fixed in Settings > General > Project device: changed to the Zynq-7000 part
- Screenshot is attached: the Project Summary showing the new part.

## 4. Check 2: A simple AXI IP in a block design, read by a master

A block design (`design_1`) was built with:

- `axi_vip_0`: AXI Verification IP, Master mode, AXI4-LITE
- `axi_gpio_0`: AXI GPIO, used as a stand-in AXI4-Lite slave
- one external clock (`aclk_0`, 100 MHz) and one external reset (`aresetn_0`) driven by the testbench

Address Editor: `axi_gpio_0/S_AXI` at 0x4000_0000, range 64K.
Validate Design: successful. Output products and the HDL wrapper (`design_1_wrapper`) were generated.

### Problem met and how it was fixed

My first design included the Zynq processing system, an AXI SmartConnect and a second GPIO.
Validate Design reported errors `[BD 41-237]`: the clock domain and frequency did not match
(the Zynq clock was 50 MHz, the VIP clock was 100 MHz). Since the VIP replaces the processor in this test,
I removed the Zynq and rebuilt a clean design with the VIP, one GPIO and a single 100 MHz clock.
It validated with no errors.

## 5. Check 3: The "processor" reads a register (simulation)

Testbench `tb_vip.sv` (the VIP master reads and writes the GPIO TRI register at 0x4000_0004).
Behavioral simulation result:

```
[365 ns] TRI reset value = 0xffffffff, resp = 0
[485 ns] Wrote 0xA5A5A5A5, resp = 0
[555 ns] Read back 0xa5a5a5a5, resp = 0
One AXI4-Lite read took about 7 clock cycles
PASS: read-back matches written value
```

- The read of the reset value returned 0xFFFFFFFF with an OKAY response.
- The write and read-back matched.
- One AXI4-Lite read takes about 7 clock cycles. This is a useful first number for the end-to-end
  analysis, since the FIR block will move 256 input words and 256 output words this way.

## 6. Check 4: Vitis

- Vitis Unified IDE 2026.2 installed and it opens successfully.

## 8. Screenshots to attach

I have attached all the screenshots required showing the simulation results,waveforms,code,etc related to week 1-day 0 log.
