#!/usr/bin/env python3
"""Show the call sites of a function with the instructions leading up to each call.

    python callsites.py 1CEE0 [n_sites=3] [n_lines=14] [skip=0]

The leading instructions are what tells the arguments: register loads, literal addresses,
stack argument stores.  Lines are abbreviated like showfn.py does (RIP-relative operands resolved,
build paths shortened).  Uses functions.json ("calls") to find the callers.
"""
import bisect
import json
import os
import re
import sys

import capstone
from capstone import x86

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import analyze  # noqa: E402
from pe_image import Image  # noqa: E402
from showfn import PATH_PREFIXES  # noqa: E402

try:
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
except Exception:
    pass

HERE = os.path.dirname(os.path.abspath(__file__))
args = sys.argv[1:]
target = int(args[0], 16)
n_sites = int(args[1]) if len(args) > 1 else 3
n_lines = int(args[2]) if len(args) > 2 else 14
skip = int(args[3]) if len(args) > 3 else 0

img = Image()
db = json.load(open(os.path.join(HERE, "functions.json"), encoding="utf-8"))["funcs"]
names = {}
for line in open(os.path.join(HERE, "functions.tsv"), encoding="utf-8"):
    p = line.rstrip("\n").split("\t")
    names[int(p[0], 16)] = (p[2] if len(p) > 2 and p[2] != "-" else "sub_%s" % p[0], p[1])

sites = [f for f in db if target in f.get("calls", [])]
print("%d callers of %s" % (len(sites), names.get(target, ("sub_%05X" % target, ""))[0]))
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
md.detail = True


def name_of(rva):
    return names.get(rva, ("sub_%05X" % rva, ""))[0]


for f in sites[skip:skip + n_sites]:
    b, e = f["begin"], f["end"]
    print("\n===== %s [%s]  sub_%05X  calls sub_%05X =====" % (names.get(b, ("sub_%05X" % b, ""))[0],
                                                           names.get(b, ("", f.get("module")))[1], b, target))
    hist = []
    for kind, a, sx in analyze.decode(img, b, e):
        if kind != "insn":
            hist = []
            continue
        ins = a
        if ins.mnemonic == "call" and ins.operands and ins.operands[0].type == x86.X86_OP_IMM \
                and ins.operands[0].imm == target:
            for h in hist[-n_lines:]:
                print("   " + h)
            print("   %05X   %-8s %s    <== CALL" % (ins.address, ins.mnemonic, ins.op_str))
            print("   ---")
            hist = []
            continue
        notes = []
        ops = ins.operands
        for op in ops:
            if op.type == x86.X86_OP_MEM and op.mem.base == x86.X86_REG_RIP:
                t = ins.address + ins.size + op.mem.disp
                d = img.describe(t, ins.mnemonic == "lea")   # only `lea` takes a string's address
                if not d.startswith(("L\"", '"')):
                    q = img.u64(t)
                    if img.base <= q < img.base + 0x519AC:
                        d += " -> " + name_of(q - img.base)
                notes.append(d)
            elif op.type == x86.X86_OP_IMM and op.size == 64 and img.base <= op.imm < img.base + 0x519AC:
                notes.append("=&" + name_of(op.imm - img.base))
        if ins.mnemonic in ("call", "jmp") and ops and ops[0].type == x86.X86_OP_IMM and b <= ops[0].imm < e:
            continue                      # intra-function jump
        if ins.mnemonic in ("call", "jmp") and ops and ops[0].type == x86.X86_OP_IMM:
            notes.append(name_of(ops[0].imm))
        line = "   %05X   %-8s %-44s%s" % (ins.address, ins.mnemonic, ins.op_str,
                                         ("  ; " + " | ".join(notes)) if notes else "")
        for pat, rep in PATH_PREFIXES:
            line = re.sub(pat, rep, line, flags=re.I)
        hist.append(line[:190])
