"""scratch (event_process): scan the event descriptor tables built by sub_14400.
   python event_process_desc.py <lo> <hi>
"""
import sys
sys.path.insert(0, '.')
from pe_image import Image

img = Image()
base = img.base
lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)


def wstr(r, n=80):
    out = []
    for k in range(n):
        c = img.data[r + 2 * k:r + 2 * k + 2]
        if len(c) < 2 or c == b'\x00\x00':
            break
        out.append(c.decode('utf-16-le', 'replace'))
    return ''.join(out)


def ptr_ok(v):
    return base <= v < base + img.size


def props(first, cnt):
    """list nodes: {next, prev, value ptr}; value = {name ptr, int, ...}"""
    out = []
    node = first
    seen = 0
    while ptr_ok(node) and seen < cnt + 2 and seen < 12:
        v = img.u64(node + 0x10)
        if ptr_ok(v):
            nm = img.u64(v)
            if ptr_ok(nm):
                out.append('%s/%d' % (wstr(nm - base, 40), img.u64(v + 8)))
            else:
                out.append('?')
        else:
            break
        node = img.u64(node)
        seen += 1
    return out


a = lo
while a + 0x28 <= hi:
    namep = img.u64(a + 0x18)
    if ptr_ok(namep):
        nm = wstr(namep - base, 60)
        if nm.startswith('EVENT_'):
            idv = img.u32(a + 0x20)
            f22 = img.data[a + 0x22]
            f23 = img.data[a + 0x23]
            v24 = img.u32(a + 0x24)
            p0 = img.u64(a)
            cnt = img.u64(a + 8)
            print('%05X id=0x%04x(%d) f22=%d f23=%d v24=%d a=%d b=%d n=%d %s  props=%s' % (
                a, idv & 0xffff, idv & 0xffff, f22, f23, v24, img.u32(a + 0x10), img.u32(a + 0x14), cnt, nm,
                props(p0 - base if ptr_ok(p0) else None, cnt) if ptr_ok(p0) else []))
    a += 8
