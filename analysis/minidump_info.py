#!/usr/bin/env python3
"""Minimal minidump parser: module list (base, size, name) + exception stream (code, address, RIP).

    python minidump_info.py <file.dmp>
"""
import struct
import sys

path = sys.argv[1]
data = open(path, "rb").read()
sig, ver, nstreams, dir_rva, _ = struct.unpack_from("<4sIIII", data, 0)
assert sig == b"MDMP", sig
streams = []
for i in range(nstreams):
    typ, size, rva = struct.unpack_from("<III", data, dir_rva + i * 12)
    streams.append((typ, size, rva))

modules = []
for typ, size, rva in streams:
    if typ == 4:  # ModuleListStream
        count = struct.unpack_from("<I", data, rva)[0]
        for i in range(count):
            base, size, cksum, ts, name_rva = struct.unpack_from("<QIIQI", data, rva + 4 + i * 108)
            n = struct.unpack_from("<I", data, name_rva)[0]
            name = data[name_rva + 4:name_rva + 4 + n].decode("utf-16-le", "replace").rstrip("\x00")
            modules.append((base, size, name))

exc = None
for typ, size, rva in streams:
    if typ == 6:  # ExceptionStream
        code, flags, record, addr, nparams = struct.unpack_from("<IIQQQ", data, rva)
        ctx_rva = struct.unpack_from("<I", data, rva + 24)[0]
        rip = struct.unpack_from("<Q", data, rva + 24 + 8 + 0xA0)[0]  # CONTEXT.Rip offset 0xF8? adjust below
        # CONTEXT x64: Rip at offset 0xF8
        rip = struct.unpack_from("<Q", data, ctx_rva + 0xF8)[0]
        exc = (hex(code), hex(addr), hex(rip))

print("modules:")
for base, size, name in modules:
    print("  %#018x %8x %s" % (base, size, name))
if exc:
    print("exception code=%s fault_addr=%s rip=%s" % exc)
    for base, size, name in modules:
        if name.lower().endswith("achievementdaemon.exe"):
            print("exe base %#x -> RIP RVA %#x, fault RVA %#x" % (base, int(exc[2], 16) - base, int(exc[1], 16) - base if int(exc[1], 16) >= base else 0))
