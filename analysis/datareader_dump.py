import sys, struct
from pe_image import Image
img=Image()
def s(r):
    if r < 0 or r >= len(img.data): return None
    w=img.cstr_w(r)
    if w is not None: return repr(w)
    a=img.cstr_a(r)
    if a is not None: return repr(a)
    return None
def dump(r,n=16):
    print(f'-- {r:08X} --')
    for i in range(n):
        a=r+i*8; q=img.u64(a)
        st=s(q-img.base) if img.base <= q < img.base+len(img.data) else None
        lo=q & 0xffffffff; hi=q>>32
        print(f'{a:08X}: {q:016X} lo={lo:08X} hi={hi:08X} {st or ""}')
if __name__=='__main__':
    for arg in sys.argv[1:]:
        r=int(arg,16)
        dump(r, int(sys.argv[2],16) if len(sys.argv)>2 and sys.argv[2].startswith('0x') else 16)
