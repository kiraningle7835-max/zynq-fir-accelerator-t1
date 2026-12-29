# AI use statement

## Who and what

Both Sai and Rajat used **Claude** as an assistant throughout the project, in Claude's chat and coding tools.

## What the AI wrote

The AI drafted these files in this repository, from the project document and from Sai's and Rajat's descriptions:

- Python: `golden.py`, `gen_vectors.py`, `check_vectors.py`, `check_regmap.py`
- C: the driver, the board port, the C model of the IP, the C tests, the Verilator harness
- Documents: this file, `THIRD_PARTY.md`, the test runner
- Week 3: the constraint files, the three Vivado Tcl scripts in `vivado/`, the 1,000-block vector set and the console summary line (all written without access to Vivado, so not yet run)
- Documents: `regmap.md`, `fir_engine_sketch.md`, this file, `README.md`, `THIRD_PARTY.md`, the test runner

## What the humans did
- Drafted important files in the project including 'fir_engine.v','fir_ip.v',both the testbenches,etc. with the help of AI agent.
- Installed Vivado and Vitis, chose a Zynq-7000 part, and built the Day-0 block design with the AXI VIP and AXI GPIO
  by hand in Vivado. Ran the Day-0 simulation and got the PASS log.[Done by Sai]
- Compiled and ran the C reference test and other files on Windows with Visual Studio Code. Ran the engine testbench (tb_fir_engine.sv) and tb_fir_ip.sv in the Vivado simulator (xsim)on all six vector sets, the short blocks and the start-while-busy test.[Done by Rajat]
- Asked for explanations of Zynq, AXI4-Lite, the FIR filter, and the C header/source split, and read the code and
  comments.Ran scripts/run_tests.sh and the individual Python, C and simulation steps on his own PC. Set up the GitHub repository and pushed the project files [Both Sai and Rajat]
  -Both of them have read,debugged and understood all the code files,run them and they must be ready to explain it all.Read the generated code with the assistant's explanations and studied it file by file with a document containing notes written for this purpose.

## How the AI-made test vectors and results were checked

1. A few small cases were worked out by hand (impulse gives the coefficients back; all zeros; one saturating tap).
2. The golden model has its own self-test, including the worst case (see below).
3. `check_vectors.py` recomputes every `expected.hex` with a separately written NumPy int64 convolution. It passed on
   all six sets.
4. The C reference was compared with the vectors. As a check that the test can fail, it was changed to a 32-bit sum:
   2522 outputs went wrong.
5. The RTL was compared with the vectors in simulation (engine and whole IP, with random bus stalls).
6. Mutation test: 15 deliberate bugs were put into `fir_ip.v` one at a time. All 15 were caught. Two were missed at
   first, and tests were added for them.
7. The unmodified driver was run on the real RTL in Verilator.
8. A Yosys run gave a rough DSP/RAM count. This is not a Vivado result.

Week 3 additions: the `random1000` set (1,000 blocks) was checked by the golden model and by the independent NumPy
check, and run through the C reference, the driver on the C model, the driver on the real RTL (Verilator), and the
engine and IP testbenches. `tb_vip_fir.sv` was checked against the real RTL with a stand-in VIP.

Not run by the AI. Following scripts are run by the humans : the Vivado Tcl scripts, timing at
100 MHz, the real AMD VIP simulation, the bitstream. Nothing was run on a board. Results are updated in respective files.
## Why the coefficients were 4000 in Week 1

The Week 1 vectors used coefficients up to 4000.The project handbook wording said a 32-bit accumulator, and 16 x 32767 x 4000 = 2,097,088,000 is just under
2^31 = 2,147,483,648 (the exact limit is 4096 per tap). So 4000 was a round number that kept the sum from overflowing
a 32-bit register. It was a way of avoiding the overflow case, so full-range inputs were never tested.
The mentors have said the 32-bit wording was a mistake. The rule is now an exact 36-bit sum (16 products of up to
2^30 add up to 2^34), with saturation only at the output. The coefficient limit is gone. The vectors now include
`saturate`, `worstcase` (all sign combinations of +/-32768 and 32767 constants) and random blocks with coefficients up
to 32767. The worst case (x = h = -32768) gives a sum of 2^34 and must output 32767; a 32-bit accumulator would give 0.
