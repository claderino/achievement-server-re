import sys, struct
from pe_image import Image
img=Image()
def w(r):
    if not (img.base <= r < img.base+len(img.data)): return None
    return img.cstr_w(r-img.base)
def i64(r): return struct.unpack_from('<q',img.data,r)[0]
def cols(cs, label):
    n=img.u16(cs+0x18); arr=img.u64(cs)
    print(f'  {label}: ColumnSet={cs:X} columns={arr:X} n={n} childn={img.u16(cs+0x1A)} aux1={img.u64(cs+8):X} buf={img.u64(cs+0x10):X} hdr={img.u16(cs+0x1c):X}/{img.u16(cs+0x1e):X}')
    for i in range(n):
        c=arr-img.base+i*0x58
        nm=w(img.u64(c)); aux=img.u64(c+8)-img.base if img.base <= img.u64(c+8) < img.base+len(img.data) else 0
        print(f'    {i:3} {c:06X} {str(nm):34} type={img.u8(c+0x10):02X} req={img.u8(c+0x11):02X} cnt={img.u8(c+0x12):02X} mincnt={img.u8(c+0x13):02X} min={i64(c+0x20)} max={i64(c+0x28)} off={img.u16(c+0x48):04X} sz={img.u16(c+0x4a):04X} aux={aux:X}')
def desc(r):
    print(f'== desc {r:X} alias={w(img.u64(r))} ids={img.u32(r+8):X}/{img.u32(r+0xc):X} elems={img.u64(r+0x10):X} n={img.u8(r+0x18)} recsize={img.u16(r+0x20):X} flags={img.u32(r+0x24):X} ==')
    ep=img.u64(r+0x10)-img.base
    for i in range(img.u8(r+0x18)):
        e=ep+i*0x38
        print(f' element {i} {e:X} name={w(img.u64(e))} flags={img.u8(e+8):X}')
        cs=img.u64(e+0x10)-img.base
        cols(cs,'base')
        cn=img.u16(cs+0x1a); ca=img.u64(cs+8)-img.base if img.u64(cs+8) else 0
        for j in range(cn):
            ce=ca+j*0x20
            print(f'   child {j} {ce:X} name={w(img.u64(ce))} aux={img.u64(ce+8):X} n={img.u16(ce+0x18)} size={img.u16(ce+0x1a):X} buf={img.u64(ce+0x10):X}')
for a in sys.argv[1:]: desc(int(a,16))
