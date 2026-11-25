#!/usr/bin/env python3
"""RTTI inventory of the unpacked image -> rtti_classes.txt

For every polymorphic class: name, base classes, vtable RVA, every slot (function RVA, recovered
name, source module) and the functions that store the vtable address (constructors / creators).
"""
import bisect
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from pe_image import Image  # noqa: E402

TEXT_HI = 0x519AC
img = Image()
db = json.load(open(os.path.join(HERE, "functions.json"), encoding="utf-8"))["funcs"]
names = {}
for line in open(os.path.join(HERE, "functions.tsv"), encoding="utf-8"):
    p = line.rstrip("\n").split("\t")
    names[int(p[0], 16)] = p[2] if len(p) > 2 and p[2] != "-" else "sub_%s" % p[0]
mod = {}
for line in open(os.path.join(HERE, "functions.tsv"), encoding="utf-8"):
    p = line.rstrip("\n").split("\t")
    mod[int(p[0], 16)] = p[1]
starts = sorted(f["begin"] for f in db)


def name_of(rva):
    if rva in names:
        return names[rva], mod[rva]
    i = bisect.bisect_right(starts, rva) - 1
    if i >= 0:
        return "sub_%05X+0x%x" % (starts[i], rva - starts[i]), mod[starts[i]]
    return "sub_%05X" % rva, "?"


# type descriptors: ".?AV<name>@@" strings in .data
tds = {}
for m in re.finditer(rb"\.\?AV([\w@$?]+)@@", img.data):
    tds[m.start() - 16] = m.group(1).decode("ascii", "replace")

# complete object locators: [sig=1][offset][cdOffset][pTypeDescriptor][pClassDescriptor][pSelf]
cols = {}
for name, sva, svsize, ch in img.sections:
    if name != ".rdata":
        continue
    for r in range(sva, sva + svsize - 24, 4):
        if img.u32(r) == 1 and img.u32(r + 12) in tds and img.u32(r + 20) == r and img.u32(r + 16) < img.size:
            cols[r] = img.u32(r + 12)


def bases_of(col):
    try:
        chd = img.u32(col + 16)
        arr = img.u32(chd + 12)
        return [tds[img.u32(img.u32(arr + 4 * k))] for k in range(min(img.u32(chd + 8), 12))]
    except Exception:
        return []


def func_label(rva):
    n, m = name_of(rva)
    return "%s [%s]" % (n, m)


# vtables: qwords holding a locator address; the vtable starts at the next qword
vt = []
for name, sva, svsize, ch in img.sections:
    if name not in (".rdata", ".data"):
        continue
    for q in range((sva + 7) & ~7, sva + svsize - 15, 8):
        if img.u64(q) - img.base in cols:
            v = q + 8
            slots = []
            for k in range(96):
                t = img.u64(v + 8 * k) - img.base
                if not (0x1000 <= t < TEXT_HI):
                    break
                slots.append(t)
            vt.append((v, cols[img.u64(q) - img.base], slots))
vt.sort(key=lambda x: tds[x[1]])
bases = {v: bases_of(img.u64(v - 8) - img.base) for v, td, slots in vt}

# which functions store each vtable address (lea reg,[rip+vtable])
users = {}
for f in db:
    for t in f.get("data", []) + f.get("codeptr", []):
        users.setdefault(t, []).append(f["begin"])

out = []
out.append("RTTI inventory of AchievementDaemon.exe 0.0.210.567 - %d classes with vtables, %d type descriptors" % (
    len(vt), len(tds)))
out.append("(slot = vtable index; the function that stores a vtable address is its constructor/creator)")
for v, td, slots in vt:
    out.append("")
    out.append("class %s : %s" % (tds[td], ", ".join(bases[v][1:]) or "-"))
    out.append("   vtable %05X   type descriptor %05X   slots=%d" % (v, td, len(slots)))
    for k, t in enumerate(slots):
        out.append("      slot %2d (+0x%03X) %s" % (k, 8 * k, func_label(t)))
    for u in sorted(set(users.get(v, []))):
        out.append("      set by     %s  (size %d)" % (func_label(u), next(f["end"] - f["begin"] for f in db if f["begin"] == u)))
named = sorted(t for t in tds if t not in cols.values())
if named:
    out.append("")
    out.append("type descriptors WITHOUT a vtable in this image (%d): %s" % (
        len(named), ", ".join(sorted(tds[t] for t in named))))
open(os.path.join(HERE, "rtti_classes.txt"), "w", encoding="utf-8").write("\n".join(out) + "\n")
print("%d classes, %d type descriptors -> rtti_classes.txt" % (len(vt), len(tds)))
