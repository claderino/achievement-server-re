#!/usr/bin/env python3
"""Discover the constants rebuild_pe.py / analyze.py need for this binary.

  * is .text really unpacked code in the dump?
  * the program's ORIGINAL import address table: runs of qwords in .rdata/.data that hold
    addresses inside loaded modules (the packer stub resolved them at load time)
  * the packer stub's transfer to the original entry point (OEP)
"""
import collections
import os
import struct
import sys

import capstone

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pe_image import Image, MEM_DIR, PACKED_EXE  # noqa: E402
import pefile  # noqa: E402

try:
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
except Exception:
    pass

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
md.detail = True
from capstone import x86  # noqa: E402

img = Image()
print("image base %#x size %#x sections=%s" % (img.base, img.size, [s[0] for s in img.sections]))

mods = []
for line in open(os.path.join(MEM_DIR, "modules.txt"), encoding="utf-8"):
    parts = line.split(None, 4)
    mods.append((int(parts[0], 16), int(parts[1].split("=")[1], 16), parts[3].strip()))


def mod_of(q):
    for b, s, p in mods:
        if b <= q < b + s:
            return os.path.basename(p), q - b
    return None, None


# ---- 1. is .text code? --------------------------------------------------------------------------
t = [s for s in img.sections if s[0] == ".text"][0]
TEXT_LO, TEXT_HI = t[1], t[1] + t[2]
insns = list(md.disasm(img.data[TEXT_LO:TEXT_LO + 0x400], TEXT_LO))
n_ok = sum(i.size for i in insns)
print(".text %s..%s: first 0x400 bytes decode as %d instructions covering %#x bytes" % (
    hex(TEXT_LO), hex(TEXT_HI), len(insns), n_ok))
nonzero = sum(1 for b in img.data[TEXT_LO:TEXT_HI] if b)
print(".text non-zero bytes: %d of %d" % (nonzero, TEXT_HI - TEXT_LO))

# ---- 2. exception directory (the table analyze.py uses) -------------------------------------------
d3 = img.pe.OPTIONAL_HEADER.DATA_DIRECTORY[3]
n_ent = d3.Size // 12
in_text = 0
begins = []
for i in range(n_ent):
    b, e, u = struct.unpack_from("<III", img.data, d3.VirtualAddress + i * 12)
    if TEXT_LO <= b < e <= TEXT_HI:
        in_text += 1
        begins.append(b)
print("exception dir rva=%#x size=%#x entries=%d, in .text=%d, first=%s last=%s" % (
    d3.VirtualAddress, d3.Size, n_ent, in_text, hex(min(begins)) if begins else "-",
    hex(max(begins)) if begins else "-"))

# ---- 3. pointer runs into loaded modules -----------------------------------------------------------
runs = []
for name, va, vs, ch in img.sections:
    if name not in (".rdata", ".data", ".tls"):
        continue
    cur = None
    for r in range((va + 7) & ~7, va + vs - 7, 8):
        q = img.u64(r)
        dll, rva = mod_of(q)
        if dll is not None:
            if cur is None:
                cur = [r, r + 8, collections.Counter()]
            cur[1] = r + 8
            cur[2][dll] += 1
        else:
            if cur is not None and cur[1] - cur[0] >= 8 * 4:
                runs.append(cur)
            cur = None
    if cur is not None and cur[1] - cur[0] >= 8 * 4:
        runs.append(cur)
print("\npointer runs into loaded modules (>= 4 slots):")
for st, en, c in runs:
    named = sum(1 for r in range(st, en, 8) if img.u64(r) in img.addr2imp)
    dlls = ",".join("%s(%d)" % (d, n) for d, n in c.most_common())
    print("  %s %06X..%06X  slots=%3d  named-by-stub-iat=%3d  %s" % (
        img.sec_of(st), st, en, (en - st) // 8, named, dlls))

# ---- 4. the packer stub and its transfer to OEP ----------------------------------------------------
disk = pefile.PE(PACKED_EXE, fast_load=True)
oep_disk = disk.OPTIONAL_HEADER.AddressOfEntryPoint
print("\non-disk AddressOfEntryPoint = %#x (%s)" % (oep_disk, img.sec_of(oep_disk)))


def disasm(a, n, limit=400):
    out = []
    for i in md.disasm(img.data[a:a + n], a):
        out.append(i)
        if len(out) >= limit:
            break
    return out


stub = disasm(oep_disk, 0x600, limit=100000)
print("stub decodes %d instructions from %#x (contiguous linear sweep)" % (len(stub), oep_disk))
# direct control transfers out of the stub sections into .text
xfer = []
for i in stub:
    if i.mnemonic in ("jmp", "call") and i.operands and i.operands[0].type == x86.X86_OP_IMM:
        if TEXT_LO <= i.operands[0].imm < TEXT_HI:
            xfer.append((i.address, i.mnemonic, i.operands[0].imm))
    for op in i.operands:
        if op.type == x86.X86_OP_MEM and op.mem.base == x86.X86_REG_RIP:
            tg = i.address + i.size + op.mem.disp
            q = img.u64(tg) if 0 <= tg < len(img.data) - 8 else 0
            if TEXT_LO <= q < TEXT_HI and tg >= 0xd6000:
                xfer.append((i.address, "rip->ptr " + i.mnemonic, q - 0))
        if op.type == x86.X86_OP_IMM and op.size == 8 and img.base <= op.imm < img.base + TEXT_HI:
            xfer.append((i.address, "abs " + i.mnemonic, op.imm - img.base))
print("stub -> .text transfers (addr, kind, target):")
for x in xfer[:60]:
    print("   %06X  %-16s -> sub_%05X" % x)

# the last direct transfer is normally the jump to OEP
if xfer:
    print("\ncandidates for OEP (last transfers):")
    for x in xfer[-5:]:
        print("   from stub %06X: %s sub_%05X" % (x[0], x[1], x[2]))
        for i in disasm(x[2], 0x80, limit=24):
            print("        %06X  %-8s %s" % (i.address, i.mnemonic, i.op_str))
