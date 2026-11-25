import struct, sys

dmp, addr_s, size_s = sys.argv[1], sys.argv[2], int(sys.argv[3])
addr = int(addr_s, 16)
data = open(dmp, 'rb').read()
sig, ver, nstreams, dir_rva, _ = struct.unpack_from('<4sIIII', data, 0)
assert sig == b'MDMP'
found = False
for i in range(nstreams):
    typ, size, rva = struct.unpack_from('<III', data, dir_rva + i * 12)
    if typ == 9:  # Memory64ListStream
        count, base_rva = struct.unpack_from('<QQ', data, rva)
        cur = base_rva
        data_start = base_rva + count * 16
        for j in range(count):
            start, sz = struct.unpack_from('<QQ', data, cur)
            cur += 16
            if start <= addr < start + sz:
                off = data_start + (addr - start)
                b = data[off:off + size_s]
                print('addr %x in range %x..%x fileoff %x' % (addr, start, start + sz, off))
                print('bytes:', b.hex(' '))
                vptr, tag, refcnt, hist = struct.unpack_from('<QIII', b, 0)
                print('vptr=%x tag=%x refcnt=%d history=%x' % (vptr, tag, refcnt, hist))
                found = True
                break
            data_start += sz
        if found:
            break
if not found:
    print('address not present in dump')
