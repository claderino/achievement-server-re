# scratch helper (area "data"): parse the static table schema descriptors of the unpacked image
# usage: python data_tables.py <descriptor-rva> [...]   (no args = all 22 entries of the array at 0xAA4F0)
import struct
import sys
from pe_image import Image

img = Image()
BASE = img.base


def wstr(p):
    if BASE <= p < BASE + img.size:
        s = img.cstr_w(p - BASE)
        return repr(s) if s is not None else ('<w@%05X>' % (p - BASE))
    return None


def q(a):
    return img.u64(a)


def d(a):
    return img.u32(a)


def u(a, n):
    return int.from_bytes(img.data[a:a + n], 'little')


def element(a, label):
    print('    %s @%05X: name=%s' % (label, a, wstr(q(a))))
    for off in range(8, 0x38, 8):
        v = q(a + off)
        s = wstr(v)
        print('      +%02x: %016X %s' % (off, v, (' ' + s) if s else ''))


def column(a, idx):
    name = wstr(q(a))
    typ = u(a + 0x10, 1)
    fl = u(a + 0x11, 1)
    cnt = u(a + 0x12, 1)
    minc = u(a + 0x13, 1)
    mn = struct.unpack('<q', img.data[a + 0x20:a + 0x28])[0]
    mx = struct.unpack('<q', img.data[a + 0x28:a + 0x30])[0]
    v18 = q(a + 0x18)
    defv = wstr(q(a + 0x38))
    v40 = q(a + 0x40)
    off = u(a + 0x48, 2)
    size = u(a + 0x4A, 2)
    v4c = d(a + 0x4C)
    v50 = q(a + 0x50)
    aux = q(a + 0x08)
    print('    col[%2d] @%06X %-34s type=0x%02X flags=%d count=%d mincount=%d v18=%#x min=%d max=%d def=%s v40=%#x off=0x%X size=%d v4c=%#x v50=%#x aux=%#x'
          % (idx, a, name, typ, fl, cnt, minc, v18, mn, mx, defv, v40, off, size, v4c, v50, aux - BASE if BASE <= aux < BASE + img.size else aux))


def table(a):
    print('TABLE @%06X name=%s' % (a, wstr(q(a))))
    print('  +08: %d (int), +0C: %d (int)' % (d(a + 8), d(a + 0xC)))
    print('  +10: %05X (elements ptr)' % (q(a + 0x10) - BASE))
    print('  +18: %d, +1C: %d, +20: %d, +24: %#x, +28: %#x, +2C: %d' % (d(a + 0x18), d(a + 0x1C), d(a + 0x20), d(a + 0x24), d(a + 0x28), d(a + 0x2C)))
    print('  +30: %016X  +38: %016X  +40: %016X  +48: %016X' % (q(a + 0x30), q(a + 0x38), q(a + 0x40), q(a + 0x48)))
    el = q(a + 0x10) - BASE
    n = d(a + 0x1C)
    for k in range(n):
        element(el + 0x38 * k, 'element[%d]' % k)
    # the record element: +0x10 = column array ptr, +0x18 = column count
    rec = el + 0x38 * (n - 1)
    cols = q(rec + 0x10) - BASE
    ncol = u(rec + 0x18, 2)
    print('  record element @%06X: columns @%06X count=%d  (+0x1A=%d)' % (rec, cols, ncol, u(rec + 0x1A, 2)))
    if cols and ncol:
        for k in range(ncol):
            column(cols + 0x58 * k, k)


if len(sys.argv) > 1:
    for arg in sys.argv[1:]:
        table(int(arg, 16))
else:
    for i in range(0x16):
        p = q(0xAA4F0 + 8 * i) - BASE
        print('=== [%d] %05X' % (i, p))
        if p:
            table(p)
