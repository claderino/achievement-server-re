# scratch helper (area "data"): dump the subtype ("type=...") child column sets of a table schema.
import struct, sys
from pe_image import Image
img = Image(); BASE = img.base

def w(p):
    if not p or not (BASE <= p < BASE+img.size): return None
    s = img.cstr_w(p-BASE)
    return s
def i64(a): return struct.unpack_from('<q', img.data, a)[0]

def cols(cs, indent='      '):
    arr = img.u64(cs); n = img.u16(cs+0x18); childn = img.u16(cs+0x1a)
    print(indent+'ColumnSet=%06X columns=%s n=%d childn=%d' % (cs, hex(arr-BASE) if arr else '0', n, childn))
    for i in range(n):
        c = arr-BASE+i*0x58
        print(indent+'  col %2d %-36s type=%02X req=%02X cnt=%02X minc=%02X min=%-12d max=%-12d off=%04X sz=%04X'
              % (i, str(w(img.u64(c))), img.u8(c+0x10), img.u8(c+0x11), img.u8(c+0x12),
                 img.u8(c+0x13), i64(c+0x20), i64(c+0x28), img.u16(c+0x48), img.u16(c+0x4a)))

def desc(a):
    ep = img.u64(a+0x10)-BASE
    n = img.u8(a+0x18)
    print('== desc %06X alias=%s elements=%d' % (a, w(img.u64(a)), n))
    for i in range(n):
        e = ep+0x38*i
        name = w(img.u64(e))
        cs = img.u64(e+0x10)-BASE
        print(' elem %d %s cs=%06X ncols=%d nchild=%d' % (i, name, cs, img.u16(cs+0x18), img.u16(cs+0x1a)))
        ca = img.u64(cs+8)-BASE
        for j in range(img.u16(cs+0x1a)):
            ce = ca+j*0x20
            cname = w(img.u64(ce))
            aux = img.u64(ce+8)
            print('  child %2d %-42s ncols=%d size=%04X' % (j, cname, img.u16(ce+0x18), img.u16(ce+0x1a)))
            if aux and (BASE <= aux < BASE+img.size):
                arr = aux-BASE
                cn = img.u16(ce+0x18)
                print('      columns @%06X count=%d' % (arr, cn))
                for k in range(cn):
                    c = arr+k*0x58
                    print('        col %2d %-36s type=%02X req=%02X cnt=%02X minc=%02X min=%-12d max=%-12d off=%04X sz=%04X'
                          % (k, str(w(img.u64(c))), img.u8(c+0x10), img.u8(c+0x11), img.u8(c+0x12),
                             img.u8(c+0x13), i64(c+0x20), i64(c+0x28), img.u16(c+0x48), img.u16(c+0x4a)))

for a in sys.argv[1:]: desc(int(a,16))
