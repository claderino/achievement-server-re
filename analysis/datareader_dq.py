#!/usr/bin/env python3
"""datareader scratch: dump qwords / dwords / bytes of the unpacked image with symbol resolution.

    python datareader_dq.py q <rva> <count>      qwords (as vtable / pointer array)
    python datareader_dq.py d <rva> <count>      dwords
    python datareader_dq.py b <rva> <count>      bytes (hex + ascii)
    python datareader_dq.py s <rva>              string at rva (ascii or wide)
"""
import bisect
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
try:
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
except Exception:
    pass
from pe_image import Image  # noqa: E402

img = Image()
TEXT_LO, TEXT_HI = 0x1000, 0x519AC
names = {}
for line in open(os.path.join(HERE, "functions.tsv"), encoding="utf-8"):
    p = line.rstrip("\n").split("\t")
    names[int(p[0], 16)] = (p[1], p[2] if len(p) > 2 and p[2] != "-" else None)
starts = sorted(names)


def fname(rva):
    i = bisect.bisect_right(starts, rva) - 1
    if i < 0:
        return None
    b = starts[i]
    mod, nm = names[b]
    return (nm or "sub_%05X" % b) + ("" if b == rva else "+0x%x" % (rva - b)), mod


def desc_q(q):
    if q == 0:
        return "0"
    if img.base <= q < img.base + TEXT_HI:
        f = fname(q - img.base)
        return "%s [%s]" % f if f else "sub_%05X" % (q - img.base)
    if q >> 32 == img.base >> 32:
        r = q - img.base
        s = img.str_at(r)
        if s is not None:
            return ("&L\"%s\"" if s[0] == "W" else "&\"%s\"") % s[1].replace("\n", "\\n")[:90]
        a = img.cstr_a(r)
        if a is not None:
            return "&\"%s\"" % a[:80]
        return "&%s_%05X" % ((img.sec_of(r) or "?").strip("."), r)
    if 0 < q < 0x100000000:
        return "%d (0x%X)" % (q, q)
    return "%016X" % q


def main():
    cmd, rva, n = sys.argv[1], int(sys.argv[2], 16), int(sys.argv[3], 0) if len(sys.argv) > 3 else 1
    if cmd == "q":
        for k in range(n):
            r = rva + 8 * k
            print("%05X: %016X  %s" % (r, img.u64(r), desc_q(img.u64(r))))
    elif cmd == "d":
        for k in range(n):
            r = rva + 4 * k
            print("%05X: %08X  %d" % (r, img.u32(r), img.u32(r)))
    elif cmd == "b":
        for k in range(0, n, 16):
            r = rva + k
            chunk = img.data[r:r + 16]
            print("%05X: %-48s %s" % (r, " ".join("%02X" % c for c in chunk),
                                      "".join(chr(c) if 32 <= c < 127 else "." for c in chunk)))
    elif cmd == "s":
        s = img.str_at(rva)
        print(s)
        print(img.cstr_a(rva), img.cstr_w(rva))
    elif cmd == "w":
        # dump n bytes as utf-16 if plausible
        for k in range(0, n, 16):
            r = rva + k
            chunk = img.data[r:r + 16]
            print("%05X: %-48s |%s|" % (r, " ".join("%02X" % c for c in chunk),
                                        "".join(chr(c) if 32 <= c < 127 else "." for c in chunk.decode("utf-16-le", "replace")))[:8])


main()
