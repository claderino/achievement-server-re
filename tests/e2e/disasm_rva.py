import struct, sys
import capstone

pe = sys.argv[1]
rva = int(sys.argv[2], 16)
count = int(sys.argv[3]) if len(sys.argv) > 3 else 24

data = open(pe, 'rb').read()
peoff = struct.unpack_from('<I', data, 0x3C)[0]
nsec = struct.unpack_from('<H', data, peoff + 6)[0]
opt = struct.unpack_from('<H', data, peoff + 20)[0]
sec0 = peoff + 24 + opt
off = None
for i in range(nsec):
    s = sec0 + i * 40
    name = data[s:s+8].rstrip(b'\0').decode()
    vsize, vaddr, rsize, raddr = struct.unpack_from('<IIII', data, s + 8)
    if vaddr <= rva < vaddr + max(vsize, rsize):
        off = raddr + (rva - vaddr)
        print('section', name, 'rva %x -> file off %x' % (rva, off))
        break
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
for ins in md.disasm(data[off:off + count * 8], rva):
    print('%06X  %-8s %s' % (ins.address, ins.mnemonic, ins.op_str))
    count -= 1
    if count <= 0:
        break
