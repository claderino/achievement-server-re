#!/usr/bin/env python3
"""Round 2: the IAT runs in detail, the state of the packer sections in the dump, and the
original entry point (mainCRTStartup), located through the CRT imports it must call."""
import collections
import os
import struct
import sys

import capstone
from capstone import x86

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pe_image import Image, MEM_DIR  # noqa: E402

try:
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
except Exception:
    pass

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
md.detail = True
img = Image()
t = [s for s in img.sections if s[0] == ".text"][0]
TEXT_LO, TEXT_HI = t[1], t[1] + t[2]

print("== memory regions of the packer sections ==")
for line in open(os.path.join(MEM_DIR, "regions.txt")):
    b = int(line.split()[0], 16) - img.base
    if 0xd5000 <= b < img.size or 0x50000 <= b < 0x57000:
        print("  rva %06X  %s" % (b, line.strip()))

print("\n== IAT runs 0x52000..0x52770 (dll boundaries) ==")
prev = None
for r in range(0x52000, 0x52778, 8):
    nm = img.addr2imp.get(img.u64(r))
    if nm != prev:
        print("  %06X  %s" % (r, nm))
        prev = nm
    if nm is None:
        print("  %06X  <not a stub import> value=%#x" % (r, img.u64(r)))

# ---- function bodies from the stub's exception directory -----------------------------------------
d3 = img.pe.OPTIONAL_HEADER.DATA_DIRECTORY[3]
ents = collections.OrderedDict()
for i in range(d3.Size // 12):
    b, e, u = struct.unpack_from("<III", img.data, d3.VirtualAddress + i * 12)
    if TEXT_LO <= b < e <= TEXT_HI:
        ents.setdefault(b, max(e, ents.get(b, 0)))
funcs = sorted(ents.items())
print("\nexception-table functions in .text: %d" % len(funcs))


def func_of(rva):
    import bisect
    st = [b for b, _ in funcs]
    i = bisect.bisect_right(st, rva) - 1
    if i >= 0 and funcs[i][0] <= rva < funcs[i][1]:
        return funcs[i]
    return None


def imp_name(tg):
    """name of an import referenced through slot tg (stub IAT or the program's own IAT)"""
    return img.iat.get(tg) or img.ptr_imports.get(tg)


print("\nbytes at the on-disk entry point 0x241b38:", img.data[0x241b38:0x241b38 + 32].hex())
for ins in list(md.disasm(img.data[0x241b38:0x241b38 + 0x80], 0x241b38))[:12]:
    print("   %06X  %-8s %s" % (ins.address, ins.mnemonic, ins.op_str))

# ---- every call/jmp through an IAT slot, grouped per function -------------------------------------
uses = collections.defaultdict(list)        # iat slot rva -> [(func begin, insn addr)]
for b, e in funcs:
    for ins in md.disasm(img.data[b:e], b):
        for op in ins.operands:
            if op.type == x86.X86_OP_MEM and op.mem.base == x86.X86_REG_RIP:
                tg = ins.address + ins.size + op.mem.disp
                if imp_name(tg):
                    uses[tg].append((b, ins.address))

slot_of = {}
for r in range(0x52000, 0x52770, 8):
    nm = img.addr2imp.get(img.u64(r))
    if nm:
        slot_of[nm] = r

print("\n%d IAT slots are referenced from .text" % len(uses))

print("\n== who calls the CRT startup imports ==")
for want in ("MSVCR100.dll!__set_app_type", "MSVCR100.dll!_initterm", "MSVCR100.dll!exit",
             "KERNEL32.DLL!ExitProcess", "MSVCR100.dll!_cexit", "MSVCR100.dll!__initenv",
             "MSVCR100.dll!_amsg_exit", "MSVCR100.dll!_XcptFilter", "MSVCR100.dll!__security_init_cookie"):
    r = slot_of.get(want)
    if r is None:
        # case-insensitive lookup
        for nm, rr in slot_of.items():
            if nm.lower() == want.lower():
                r = rr
        if r is None:
            print("  %-34s not imported" % want)
            continue
    fs = sorted(set(fb for fb, _ in uses.get(r, [])))
    print("  %-34s slot %06X  used by: %s" % (want, r, " ".join("sub_%05X" % f for f in fs)))

# candidates: functions that use __set_app_type
cands = set()
for want in ("MSVCR100.dll!__set_app_type",):
    r = slot_of.get(want)
    if r:
        cands.update(fb for fb, _ in uses.get(r, []))
for c in sorted(cands):
    b, e = func_of(c)
    print("\n== candidate mainCRTStartup sub_%05X .. sub_%05X (%d bytes) ==" % (b, e, e - b))
    calls = []
    for ins in md.disasm(img.data[b:e], b):
        notes = []
        for op in ins.operands:
            if op.type == x86.X86_OP_MEM and op.mem.base == x86.X86_REG_RIP:
                tg = ins.address + ins.size + op.mem.disp
                nm = imp_name(tg)
                if nm:
                    notes.append("__imp_" + nm)
                else:
                    d = img.describe(tg)
                    if d and not d.startswith("rdata_") and not d.startswith("data_"):
                        notes.append(d)
                    q = img.u64(tg)
                    if img.base <= q < img.base + TEXT_HI:
                        notes.append("-> sub_%05X" % (q - img.base))
        if ins.mnemonic in ("call", "jmp") and ins.operands and ins.operands[0].type == x86.X86_OP_IMM:
            notes.append("sub_%05X" % ins.operands[0].imm)
        if notes:
            print("   %06X  %-7s %-40s ; %s" % (ins.address, ins.mnemonic, ins.op_str, " | ".join(notes)))

# who references the candidates (entry point is normally referenced by nobody in .text)
print("\n== is any candidate referenced from .text/.rdata/.data? ==")
for c in sorted(cands):
    refs = []
    for b, e in funcs:
        for ins in md.disasm(img.data[b:e], b):
            for op in ins.operands:
                if op.type == x86.X86_OP_IMM and op.imm == c and ins.mnemonic in ("call", "jmp"):
                    refs.append(ins.address)
                if op.type == x86.X86_OP_MEM and op.mem.base == x86.X86_REG_RIP and ins.mnemonic == "lea":
                    tg = ins.address + ins.size + op.mem.disp
                    if tg == c:
                        refs.append(ins.address)
    print("  sub_%05X referenced at: %s" % (c, " ".join("%06X" % r for r in refs) or "(none)"))
