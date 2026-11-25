import pe_image, struct
img=pe_image.Image(); BASE=0x7ff6ce700000
def q(r): return img.u64(r)
def d(r): return struct.unpack_from('<I',img.data,r)[0]
def s(r,w=True,n=120):
    b=img.data[r:r+n*(2 if w else 1)]
    return (b.decode('utf-16-le','ignore') if w else b.decode('ascii','ignore')).split('\x00')[0]
def pp(v,w=True):
    if v==0: return 'NULL'
    r=v-BASE if v>=BASE else v
    if 0<=r<len(img.data): return 'RVA 0x%X %r'%(r,s(r,w))
    return hex(v)
print('== 0x74C40..0x74E50 as qwords/pointers ==')
for r in range(0x74C40,0x74E50,8):
    v=q(r); print('%06X %016X %s'%(r,v,pp(v)))
print()
print('== 0xAA4D0..0xAA5C0 as qwords ==')
for r in range(0xAA4D0,0xAA5C0,8):
    v=q(r); print('%06X %016X d=%d %s'%(r,v,struct.unpack('<i',img.data[r:r+4])[0],pp(v)))
print()
print('== perf counter metadata 0xA44D0..0xA4540 ==')
for r in range(0xA44D0,0xA4540,8):
    v=q(r); print('%06X %016X d=%d %s'%(r,v,d(r),pp(v)))
print()
print('== built-in ip list area 0x79BF0..0x79CA0 ==')
for r in range(0x79BF0,0x79CA0,16):
    print('%06X %r | %r'%(r,s(r,False,16),s(r,True,16)))
