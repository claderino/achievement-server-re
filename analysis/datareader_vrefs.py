#!/usr/bin/env python3
"""datareader scratch: for functions in an RVA range print data refs that look like vtables / pointers to code.

    python datareader_vrefs.py <lo> <hi>
"""
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.stdout.reconfigure(encoding="utf-8", errors="replace")
from pe_image import Image  # noqa: E402

img = Image()
TEXT_HI = 0x519AC
db = json.load(open(os.path.join(HERE, "functions.json"), encoding="utf-8"))["funcs"]
names = {}
for line in open(os.path.join(HERE, "functions.tsv"), encoding="utf-8"):
    p = line.rstrip("\n").split("\t")
    names[int(p[0], 16)] = p[2] if len(p) > 2 and p[2] != "-" else None


def nm(r):
    return names.get(r) or "sub_%05X" % r


lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)
for f in sorted(db, key=lambda f: f["begin"]):
    if lo <= f["begin"] < hi:
        out = []
        for d in sorted(set(f.get("codeptr", [])) | set(f.get("data", []))):
            if 0x519AC < d < 0xC0000:
                q = img.u64(d)
                if img.base <= q < img.base + TEXT_HI:
                    # vtable: dump slots
                    slots = []
                    k = 0
                    while k < 40 and img.base <= img.u64(d + 8 * k) < img.base + TEXT_HI:
                        slots.append("+0x%02x %s" % (8 * k, nm(img.u64(d + 8 * k) - img.base)))
                        k += 1
                    out.append("VT %05X [%s]" % (d, ", ".join(slots)))
        if out:
            print("%s [%s] size=%d" % (nm(f["begin"]), f.get("module"), f["end"] - f["begin"]))
            for o in out:
                print("     " + o)
