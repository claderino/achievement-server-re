#!/usr/bin/env python3
"""Scratch (event_parse): find dword occurrences of an RVA in the image (jump tables / vtables).
usage: python event_parse_find.py <hexrva> [<hexrva> ...]
"""
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from pe_image import Image  # noqa: E402

img = Image()
data = img.data
for a in sys.argv[1:]:
    rva = int(a, 16)
    pat = struct.pack("<I", rva)
    hits = []
    i = data.find(pat)
    while i >= 0 and len(hits) < 40:
        if i % 4 == 0:
            hits.append(i)
        i = data.find(pat, i + 1)
    print("%05X:" % rva, " ".join("%05X(%s)" % (h, img.sec_of(h)) for h in hits))
    for h in hits[:6]:
        # show the surrounding dwords
        lo = h - 5 * 4
        vals = [struct.unpack_from("<I", data, lo + 4 * k)[0] for k in range(12)]
        print("     @%05X: %s" % (h, " ".join("%05x" % (v & 0xffffffff) for v in vals)))
