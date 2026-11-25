#!/usr/bin/env python3
"""Scratch (event_parse): dump qword pointer tables from the dumped image (live VAs).
usage: python event_parse_qtbl.py <hexrva> <count>
"""
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from pe_image import Image  # noqa: E402

img = Image()
data = img.data
DUMP_BASE = 0x7FF6CE700000
rva = int(sys.argv[1], 16)
n = int(sys.argv[2], 0)
for k in range(n):
    q = struct.unpack_from("<Q", data, rva + 8 * k)[0]
    t = q - DUMP_BASE
    s = img.str_at(t) if 0 <= t < len(data) else None
    print("[%2d] %05X: %016x -> rva %05X %s" % (k, rva + 8 * k, q, t, s if s else ""))
