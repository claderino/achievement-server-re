#!/usr/bin/env python3
"""Scratch (event_parse): decode the parser's dispatch tables from the unpacked image.

  - jump table (dword RVAs) at 0x142dc, byte index table at 0x14374 (ids 0x3e9..)
  - per-event-id 40 byte entries at 0xBCD60 (field descriptors)
usage: python event_parse_tables.py [jump|idx|desc|raw <rva> <n>]
"""
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from pe_image import Image  # noqa: E402

img = Image()
BASE = 0x140000000


def bytes_at(rva, n):
    off = img.rva2off(rva)
    with open(img.path, "rb") as fh:   # may not exist; fallback below
        fh.seek(off)
        return fh.read(n)


def rd(rva, n):
    off = img.rva2off(rva)
    return img.data[off:off + n] if hasattr(img, "data") else None


def raw(rva, n):
    # generic: use u8 accessor
    return bytes(img.u8(rva + i) for i in range(n))


what = sys.argv[1] if len(sys.argv) > 1 else "jump"
if what == "jump":
    n = int(sys.argv[2]) if len(sys.argv) > 2 else 38
    for i in range(n):
        v = struct.unpack_from("<I", raw(0x142DC + 4 * i, 4))[0]
        print("idx %2d -> %05X" % (i, v))
elif what == "idx":
    n = int(sys.argv[2]) if len(sys.argv) > 2 else 108
    b = raw(0x14374, n)
    for i in range(0, n, 16):
        print("%05X: %s   (ids %d..)" % (0x14374 + i, " ".join("%02x" % c for c in b[i:i + 16]), 0x3E9 + i))
elif what == "desc":
    lo = int(sys.argv[2], 0) if len(sys.argv) > 2 else 0x3E9
    hi = int(sys.argv[3], 0) if len(sys.argv) > 3 else 0x412
    for eid in range(lo, hi + 1):
        b = raw(0xBCD60 + 40 * eid, 40)
        print("%4d(0x%03x): %s | %s" % (eid, eid, " ".join("%02x" % c for c in b),
                                      " ".join("%d" % v for v in struct.unpack("<20h", b))))
elif what == "raw":
    rva = int(sys.argv[2], 16)
    n = int(sys.argv[3], 16)
    b = raw(rva, n)
    for i in range(0, n, 16):
        print("%05X: %s  %s" % (rva + i, " ".join("%02x" % c for c in b[i:i + 16]),
                                "".join(chr(c) if 32 <= c < 127 else "." for c in b[i:i + 16])))
