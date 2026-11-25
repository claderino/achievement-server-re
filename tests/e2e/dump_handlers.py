import struct
p = r'C:\serverside_re\achievement\analysis\AchievementDaemon.oracle.dll'
data = open(p, 'rb').read()
peoff = struct.unpack_from('<I', data, 0x3C)[0]
nsec = struct.unpack_from('<H', data, peoff + 6)[0]
opt = struct.unpack_from('<H', data, peoff + 20)[0]
sec0 = peoff + 24 + opt
sections = []
for i in range(nsec):
    s = sec0 + i * 40
    name = data[s:s+8].rstrip(b'\0').decode()
    vsize, vaddr, rsize, raddr = struct.unpack_from('<IIII', data, s + 8)
    sections.append((name, vaddr, vsize, raddr, rsize))

def rva2off(rva):
    for name, vaddr, vsize, raddr, rsize in sections:
        if vaddr <= rva < vaddr + max(vsize, rsize):
            return raddr + (rva - vaddr)
    return None

for table, count in ((0xAEB60, 12), (0xAEB20, 8)):
    off = rva2off(table)
    print('table %06x fileoff %x' % (table, off))
    for i in range(count):
        ptr = struct.unpack_from('<Q', data, off + i * 8)[0]
        print('  cmd %2d -> %s' % (i, hex(ptr) if ptr else 'NULL'))
