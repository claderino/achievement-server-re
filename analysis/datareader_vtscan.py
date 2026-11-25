#!/usr/bin/env python3
"""datareader scratch: scan an rdata range for vtable-like runs of code pointers.

    python datareader_vtscan.py <lo> <hi> [minslots]
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.stdout.reconfigure(encoding="utf-8", errors="replace")
from pe_image import Image  # noqa: E402

img = Image()
TEXT_LO, TEXT_HI = 0x1000, 0x519AC
names = {}
for line in open(os.path.join(HERE, "functions.tsv"), encoding="utf-8"):
    p = line.rstrip("\n").split("\t")
    names[int(p[0], 16)] = p[2] if len(p) > 2 and p[2] != "-" else None


def nm(r):
    return names.get(r) or "sub_%05X" % r


def is_code(q):
    return img.base + TEXT_LO <= q < img.base + TEXT_HI


lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)
minslots = int(sys.argv[3]) if len(sys.argv) > 3 else 2
r = lo
while r < hi:
    if is_code(img.u64(r)) and not is_code(img.u64(r - 8)):
        k = 0
        while is_code(img.u64(r + 8 * k)):
            k += 1
        if k >= minslots:
            slots = ", ".join("+%02X %s" % (8 * i, nm(img.u64(r + 8 * i) - img.base)) for i in range(k))
            pre = img.u64(r - 8)
            print("VT %05X (%d slots) prev=%016X: %s" % (r, k, pre, slots))
        r += 8 * k
    else:
        r += 8
