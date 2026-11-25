#!/usr/bin/env python3
"""Round 3: the original TLS directory (this binary's .tls is not empty) + entry point check."""
import os
import struct
import sys

import capstone

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pe_image import Image, MEM_DIR  # noqa: E402
import pefile  # noqa: E402

try:
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
except Exception:
    pass

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
img = Image()
base = img.base

tls = [s for s in img.sections if s[0] == ".tls"][0]
va, vs = tls[1], tls[2]
print(".tls rva %#x vsize %#x" % (va, vs))
for off in range(0, vs, 16):
    print("  %06X  %s" % (va + off, img.data[va + off:va + off + 16].hex(" ")))

lo, hi = base + va, base + va + vs
print("\nsearch for an IMAGE_TLS_DIRECTORY64 (Start/End inside .tls):")
for name, sva, svsize, ch in img.sections:
    if name not in (".rdata", ".data"):
        continue
    for r in range(sva, sva + svsize - 40, 8):
        s, e = struct.unpack_from("<QQ", img.data, r)
        if lo <= s < e <= hi + 0x40:
            f = struct.unpack_from("<QQQQII", img.data, r)
            print("  %s %06X: Start=%s End=%s Index=%s Callbacks=%s ZeroFill=%#x Char=%#x" % (
                name, r, hex(f[0] - base), hex(f[1] - base),
                hex(f[2] - base) if f[2] else "0", hex(f[3] - base) if f[3] else "0", f[4], f[5]))
            if f[3]:
                cr = f[3] - base
                k = 0
                while True:
                    cb = img.u64(cr + 8 * k)
                    if not base <= cb < base + 0x519ac:
                        break
                    print("      callback[%d] -> sub_%05X" % (k, cb - base))
                    k += 1

print("\nentry point sub_4F774:")
for ins in list(md.disasm(img.data[0x4F774:0x4F774 + 0x40], 0x4F774))[:8]:
    print("   %06X  %-8s %s" % (ins.address, ins.mnemonic, ins.op_str))

print("\nmodule list of the live process (%d modules):" % sum(1 for _ in open(os.path.join(MEM_DIR, "modules.txt"), encoding="utf-8")))
for line in open(os.path.join(MEM_DIR, "modules.txt"), encoding="utf-8"):
    p = line.split(None, 4)
    if "D:\\" in p[3] or "service" in p[3].lower():
        print("  " + line.strip())
