import struct, sys, re, bisect

dmp = sys.argv[1]
mapfile = sys.argv[2]
addrs = [int(a, 16) for a in sys.argv[3:]]

data = open(dmp, 'rb').read()
sig, ver, nstreams, dir_rva, _ = struct.unpack_from('<4sIIII', data, 0)
assert sig == b'MDMP', sig
mods = []
for i in range(nstreams):
    typ, size, rva = struct.unpack_from('<III', data, dir_rva + i * 12)
    if typ == 4:
        count = struct.unpack_from('<I', data, rva)[0]
        for j in range(count):
            b, sz, cks, ts, namerva = struct.unpack_from('<QIIQI', data, rva + 4 + j * 40)
            mods.append((b, sz))

def base_for(addr):
    for b, sz in mods:
        if b <= addr < b + sz:
            return b
    return mods[0][0] if mods else None

# group addresses by module
syms = []
for line in open(mapfile, encoding='utf-8', errors='replace'):
    m = re.match(r'\s*0001:([0-9A-Fa-f]{8})\s+(\S+)\s+([0-9A-Fa-f]{16})', line)
    if m:
        syms.append((int(m.group(3), 16) - 0x140000000, m.group(2)))
syms.sort()
starts = [s[0] for s in syms]
for a in addrs:
    base = base_for(a)
    rva = a - base
    i = bisect.bisect_right(starts, rva) - 1
    print('addr %x base %x RVA %06X -> %s +0x%x' % (a, base, rva, syms[i][1][:80], rva - syms[i][0]))
