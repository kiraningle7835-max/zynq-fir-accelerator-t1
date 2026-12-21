# check_regmap.py
# Cross-checks the register map in three places and reports any disagreement:
#   1. docs/regmap.md        (the signed document)
#   2. sw/driver/fir_driver.h (the driver)
#   3. rtl/fir_ip.v          (the hardware)
# It compares every register offset, the ID value, the buffer windows and the
# N_SAMPLES reset value. Run:  python check_regmap.py     (exit code 1 if anything differs)

import os
import re
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
read = lambda p: open(os.path.join(ROOT, p), encoding="utf-8").read()

doc = read("docs/regmap.md")
drv = read("sw/driver/fir_driver.h")
rtl = read("rtl/fir_ip.v")

# ---- 1. the document: table rows like  | 0x010 to 0x04C | COEF[0..15] | ...
doc_regs = {}
for m in re.finditer(r"^\|\s*(0x[0-9A-Fa-f]+)(?:\s+to\s+(0x[0-9A-Fa-f]+))?\s*\|\s*([A-Z_0-9]+)", doc, re.M):
    start = int(m.group(1), 16)
    end = int(m.group(2), 16) if m.group(2) else start
    doc_regs[m.group(3)] = (start, end)

# ---- 2. the driver: #define FIR_REG_xxx 0x...u
drv_defs = {m.group(1): int(m.group(2), 16)
            for m in re.finditer(r"#define\s+(FIR_\w+)\s+(0x[0-9A-Fa-f]+)u?\b", drv)}

# ---- 3. the RTL: localparam [9:0] W_xxx = 10'hXXX >> 2;   and the ID parameter
rtl_words = {m.group(1): int(m.group(2), 16)
             for m in re.finditer(r"localparam\s+\[9:0\]\s+(W_\w+)\s*=\s*10'h([0-9A-Fa-f]+)\s*>>\s*2", rtl)}
rtl_id = re.search(r"ID_VALUE\s*=\s*32'h([0-9A-Fa-f]+)", rtl)
rtl_ndef = re.search(r"N_DEFAULT\s*=\s*9'd(\d+)", rtl)

# the RTL has no named constant for the buffer windows; they are decoded from address bits [11:10]
rtl_in_ok = "aw_addr_q[11:10] == 2'b01" in rtl
rtl_out_ok = "rd_addr_q[11:10] == 2'b10" in rtl

# What each place should say: (name in doc, driver define, rtl localparam)
rows = [
    ("CTRL",       "FIR_REG_CTRL",      "W_CTRL"),
    ("STATUS",     "FIR_REG_STATUS",    "W_STATUS"),
    ("N_SAMPLES",  "FIR_REG_N_SAMPLES", "W_NSAMPLES"),
    ("ID",         "FIR_REG_ID",        "W_ID"),
    ("COEF",       "FIR_REG_COEF0",     "W_COEF0"),
    ("CYCLES",     "FIR_REG_CYCLES",    "W_CYCLES"),
    ("IN_BUF",     "FIR_IN_BUF",        None),
    ("OUT_BUF",    "FIR_OUT_BUF",       None),
]
bad = 0
print(f"{'register':10s} {'document':>9s} {'driver':>9s} {'rtl':>9s}")
for name, dname, rname in rows:
    key = next((k for k in doc_regs if k == name), None)
    d = doc_regs[key][0] if key else None
    r = drv_defs.get(dname)
    h = rtl_words[rname] if rname and rname in rtl_words else None
    if name == "IN_BUF":
        h = 0x400 if rtl_in_ok else None
    if name == "OUT_BUF":
        h = 0x800 if rtl_out_ok else None
    same = d is not None and d == r == h
    fmt = lambda v: "missing" if v is None else f"0x{v:03X}"
    print(f"{name:10s} {fmt(d):>9s} {fmt(r):>9s} {fmt(h):>9s}  {'ok' if same else 'MISMATCH'}")
    bad += 0 if same else 1

# the last coefficient and the end of each window
checks = [
    ("COEF[15] offset (document end of range)", doc_regs.get("COEF", (0, 0))[1], rtl_words.get("W_COEF15", -1)),
    ("IN_BUF last word", doc_regs.get("IN_BUF", (0, 0))[1], 0x7FC),
    ("OUT_BUF last word", doc_regs.get("OUT_BUF", (0, 0))[1], 0xBFC),
]
for what, a, b in checks:
    ok = a == b
    print(f"{what:42s} document 0x{a:03X}  expected 0x{b:03X}  {'ok' if ok else 'MISMATCH'}")
    bad += 0 if ok else 1

# ID value in all three places
doc_id = re.search(r"\|\s*0x00C\s*\|\s*ID\s*\|[^|]*\|\s*(0x[0-9A-Fa-f]+)", doc)
ids = {"document": int(doc_id.group(1), 16) if doc_id else None,
       "driver": drv_defs.get("FIR_ID_VALUE"),
       "rtl": int(rtl_id.group(1), 16) if rtl_id else None}
ok = len(set(ids.values())) == 1 and None not in ids.values()
print("ID value:", {k: (f"0x{v:08X}" if v is not None else None) for k, v in ids.items()}, "ok" if ok else "MISMATCH")
bad += 0 if ok else 1

# N_SAMPLES reset value (256) in the document and the RTL
doc_n = re.search(r"\|\s*0x008\s*\|\s*N_SAMPLES\s*\|[^|]*\|\s*(0x[0-9A-Fa-f]+)", doc)
n_doc = int(doc_n.group(1), 16) if doc_n else None
n_rtl = int(rtl_ndef.group(1)) if rtl_ndef else None
ok = n_doc == n_rtl == 256
print(f"N_SAMPLES reset value: document {n_doc}, rtl {n_rtl}", "ok" if ok else "MISMATCH")
bad += 0 if ok else 1

print("REGISTER MAP CONSISTENT" if bad == 0 else f"{bad} MISMATCH(ES)")
sys.exit(0 if bad == 0 else 1)
