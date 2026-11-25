#!/usr/bin/env python3
"""Scratch (event_parse): decode the per-event-id descriptor table (0xBCD60) of the event parser.

Descriptor (40 bytes, indexed by event id):
  +0x00 pointer to field array (N entries of 32 bytes), +0x08 pointer (to a table of pointers),
  +0x10 int N, +0x14 int 0, +0x18 pointer to wide name "EVENT_xxx", +0x20 u16 id, +0x22 u8,
  +0x23 u8, +0x24 u32
Field entry (32 bytes): +0x00 wchar_t* name, +0x08 int type, +0x0c int A, +0x10 int objOff,
  +0x14 int objOff2, +0x18 int wireSize, +0x1c int B
usage: python event_parse_desc.py <lo> <hi>
"""
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from pe_image import Image  # noqa: E402

img = Image()
DUMP_BASE = 0x7FF6CE700000
TYPES = {0: "u8", 1: "u16", 2: "u32", 3: "u64", 4: "o16", 5: "str"}


def raw(rva, n):
    return bytes(img.u8(rva + i) for i in range(n))


def wstr(rva, maxlen=400):
    out = []
    for i in range(maxlen):
        c = struct.unpack_from("<H", raw(rva + 2 * i, 2))[0]
        if c == 0:
            break
        out.append(chr(c))
    return "".join(out)


def astr(rva, maxlen=400):
    out = []
    for i in range(maxlen):
        c = img.u8(rva + i)
        if c == 0:
            break
        out.append(chr(c))
    return "".join(out)


def ptr2rva(q):
    for base in (DUMP_BASE, 0x140000000):
        if base <= q < base + 0x200000:
            return q - base
    return None


lo = int(sys.argv[1], 0) if len(sys.argv) > 1 else 1001
hi = int(sys.argv[2], 0) if len(sys.argv) > 2 else 1904
for eid in range(lo, hi + 1):
    d = raw(0xBCD60 + 40 * eid, 40)
    p0, p1, n, z, p3, eid2, b1, b2, z2 = struct.unpack("<QQiiQHBBI", d)
    if n == 0:
        continue
    r0, r1, r3 = ptr2rva(p0), ptr2rva(p1), ptr2rva(p3)
    s3 = wstr(r3) if r3 else "?"
    # what does p1 point at? first pointer there
    q1 = struct.unpack_from("<Q", raw(r1, 8))[0] if r1 else 0
    r1a = ptr2rva(q1)
    print("== id %d: n=%d desc=%05X fields@%05X p1@%05X(->[0]=%05X '%s') name@%05X='%s' b1=%d b2=%d z=%d z2=%d" % (
        eid, n, 0xBCD60 + 40 * eid, r0, r1, r1a if r1a is not None else -1,
        (astr(r1a)[:40] if r1a else "?"), r3, s3, b1, b2, z, z2))
    wire = 0
    for i in range(n):
        e = raw(r0 + 32 * i, 32)
        pn, t, a, objoff, objoff2, size, b = struct.unpack("<Qiiiiii", e)
        rn = ptr2rva(pn)
        nm = wstr(rn) if rn else "?"
        print("   [%2d] %-24s t=%d(%-3s) A=0x%02x obj=+0x%03x obj2=+0x%03x wsize=%d B=%d wire~+0x%02x" % (
            i, nm, t, TYPES.get(t, "?"), a, objoff, objoff2, size, b, wire))
        wire += size
