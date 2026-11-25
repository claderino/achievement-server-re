# scratch helper (area "data"): decode static table schema descriptors from the unpacked image.
# usage: python data_schema_map.py [alias-slot-rva ...]
import struct, sys
from pe_image import Image

img = Image()
BASE = img.base

def wstr(p):
    if not p or not (BASE <= p < BASE + img.size):
        return None
    s = img.cstr_w(p - BASE)
    return repr(s) if s is not None else None

def d(a): return img.u32(a)

def dump_slot(slot):
    p = img.u64(slot)
    print('SLOT %06X -> %016X  %s' % (slot, p, wstr(p)))
    # descriptor starts at p? try nearby qword-aligned positions
    return p - BASE

def desc(a):
    print('DESC @%06X name=%s ids=%X/%X elems=%05X n=%d recsize=%X flags=%X'
          % (a, wstr(img.u64(a)), d(a+8), d(a+0xC), img.u64(a+0x10)-BASE, img.u8(a+0x18),
             img.u16(a+0x20), d(a+0x24)))
    ep = img.u64(a+0x10)-BASE
    for i in range(img.u8(a+0x18)):
        e = ep + 0x38*i
        print('  elem %d @%06X name=%s flags=%X childptr=%06X ncol=%d recsize=%X'
              % (i, e, wstr(img.u64(e)), img.u8(e+8), img.u64(e+0x10)-BASE,
                 img.u16(e+0x18), img.u16(e+0x1A)))
        cs = img.u64(e+0x10)-BASE
        ncol = img.u16(e+0x18)
        for k in range(ncol):
            c = cs + 0x58*k
            mn = struct.unpack_from('<q', img.data, c+0x20)[0]
            mx = struct.unpack_from('<q', img.data, c+0x28)[0]
            print('    col %2d @%06X %-38s type=%02X flags=%02X cnt=%02X minc=%02X min=%-12d max=%-12d off=%04X sz=%04X aux=%06X'
                  % (k, c, str(wstr(img.u64(c))), img.u8(c+0x10), img.u8(c+0x11),
                     img.u8(c+0x12), img.u8(c+0x13), mn, mx,
                     img.u16(c+0x48), img.u16(c+0x4A), img.u64(c+8)-BASE))

slots = [int(a,16) for a in sys.argv[1:]]
if not slots:
    # the 21 alias pointer slots referenced by DataManager.cpp
    slots = [0x6BE10,0x6B6A0,0x68350,0x67F70,0x64360,0x64120,0x63F30,0x63690,
             0x63820,0x63070,0x62F30,0x62C90,0x618D0,0x61680,0x614F0,0x61300,
             0x61180,0x60F90,0x60D50,0x60BC0]
for s in slots:
    dump_slot(s)
    desc(s)
