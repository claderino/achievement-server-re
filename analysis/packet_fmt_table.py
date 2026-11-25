import struct
p = r'C:\serverside_re\achievement\analysis\AchievementDaemon.unpacked.exe'
data = open(p,'rb').read()
e_lfanew = struct.unpack_from('<I', data, 0x3c)[0]
nsec = struct.unpack_from('<H', data, e_lfanew+6)[0]
opt = e_lfanew+24
secs=[]
for i in range(nsec):
    o = opt + struct.unpack_from('<H', data, e_lfanew+20)[0] + i*40
    name = data[o:o+8].rstrip(b'\0').decode('ascii','replace')
    vsz, va, rsz, ptr = struct.unpack_from('<IIII', data, o+8)
    secs.append((name, va, vsz, ptr, rsz))
def rva2off(r):
    for name, va, vsz, ptr, rsz in secs:
        if va <= r < va+max(vsz,rsz):
            return ptr + (r-va)
    raise Exception(hex(r))
jt = [struct.unpack_from('<I', data, rva2off(0x26CB8)+4*i)[0] for i in range(11)]
bt_off = rva2off(0x26CE4)
print('handlers:', [hex(x) for x in jt])
for c in range(0x3b,0x76):
    idx = data[bt_off + (c-0x3b)]
    if idx < 11:
        print(chr(c), hex(c), 'idx', idx, jt[idx])
