#!/usr/bin/env python3
"""Scratch (event_parse): summarise the per-case blocks of the event parser assembly.

usage: python event_parse_scan.py event_parse_127F0.asm
Prints, for every allocation block in the assembly:
  block RVA | source line (r9d) | alloc size (edx) | vtable RVA stored last | non-common stores
"""
import re
import sys

path = sys.argv[1]
lines = open(path, encoding="utf-8-sig").read().splitlines()

rva_re = re.compile(r"^\s*([0-9A-Fa-f]{5})\s+(\S+)\s*(.*?)\s*(?:;.*)?$")
rd_re = re.compile(r"rdata_([0-9A-Fa-f]+)")

out = []
cur = None
last_lea = None          # last "lea rax,[rip+..] ; rdata_XXXX -> target"
last_lea_target = None
common = {"0xc": "1", "8": "0xa", "0x10": "rdi", "0x18": "rdi", "0x28": "rdi", "0x30": "rdi", "0x38": "edi",
          "0x40": "rdi"}
for ln in lines:
    m = rva_re.match(ln)
    if not m:
        continue
    rva, mn, ops = m.group(1), m.group(2), m.group(3)
    if mn == "lea" and ops.startswith("rax, [rip"):
        mm = rd_re.search(ln)
        last_lea = mm.group(1) if mm else None
        mm2 = re.search(r"-> (\S+)", ln)
        last_lea_target = mm2.group(1) if mm2 else None
        continue
    if "data_000B7428" in ln and mn == "mov" and ops.startswith("rcx,"):
        cur = {"rva": rva, "line": None, "size": None, "vt": [], "extra": []}
        out.append(cur)
        continue
    if cur is None:
        continue
    if mn in ("mov", "lea") and ops.startswith("r9d,") and cur["line"] is None:
        cur["line"] = ops.split(",")[1].strip()
    elif mn == "mov" and ops.startswith("edx,") and cur["size"] is None:
        cur["size"] = ops.split(",")[1].strip()
    elif mn == "lea" and ops.startswith("edx,") and cur["size"] is None:
        mm = re.match(r"\[r9 \+ (0x[0-9a-f]+)\]", ops.split(",", 1)[1].strip())
        ln_ = cur["line"]
        base = int(ln_, 16) if ln_ and ln_.startswith("0x") else None
        cur["size"] = "0x%x" % (base + int(mm.group(1), 16)) if (mm and base is not None) else "r9+" + ops
    elif mn == "mov" and ops.startswith("qword ptr [rbx], rax"):
        cur["vt"].append("%s(%s)" % (last_lea, last_lea_target))
    elif mn in ("mov", "lea", "movzx", "movsx", "movsxd") and re.match(r"(?:\w+ ptr )?\[(?:rbx|rax) \+ 0x[0-9a-f]+\], ", ops):
        dst, val = ops.split("], ", 1)
        mo = re.search(r"\+ (0x[0-9a-f]+)\]$", dst)
        if not mo:
            continue
        off = mo.group(1)
        key = off
        if common.get(key) == val.strip():
            continue
        cur["extra"].append("+%s=%s" % (key, val.strip()))

for b in out:
    print("%s line=%s size=%s vt=%s extra=%s" % (b["rva"], b["line"], b["size"], "/".join(b["vt"]), " ".join(b["extra"])))
