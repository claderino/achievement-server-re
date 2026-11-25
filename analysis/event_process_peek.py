"""scratch (event_process): dump data from the unpacked image.
   python event_process_peek.py w <rva> [n]      utf-16 string (max n wchars)
   python event_process_peek.py a <rva> [n]      ascii string
   python event_process_peek.py q <rva> <count>  qwords with -> rva of image pointers
   python event_process_peek.py d <rva> <count>  dwords
   python event_process_peek.py b <rva> <count>  bytes
"""
import sys
sys.path.insert(0, '.')
from pe_image import Image

img = Image()
base = img.base
a = sys.argv[1:]
kind = a[0]
rva = int(a[1], 16)


def wstr(r, n=200):
    out = []
    for k in range(n):
        c = img.data[r + 2 * k:r + 2 * k + 2]
        if len(c) < 2 or c == b'\x00\x00':
            break
        out.append(c.decode('utf-16le', 'replace'))
    return ''.join(out)


def astr(r, n=200):
    s = img.data[r:r + n].split(b'\x00')[0]
    return s.decode('latin1', 'replace')


if kind == 'w':
    n = int(a[2]) if len(a) > 2 else 200
    print('%05X L"%s"' % (rva, wstr(rva, n)))
elif kind == 'a':
    n = int(a[2]) if len(a) > 2 else 200
    print('%05X "%s"' % (rva, astr(rva, n)))
elif kind == 'q':
    for k in range(int(a[2])):
        v = img.u64(rva + 8 * k)
        note = ''
        if base <= v < base + img.size:
            r = v - base
            try:
                note = ' -> rva %05X  w:"%s"  a:"%s"' % (r, wstr(r, 48)[:48].replace('\n', '\\n').replace('\r', '\\r'), astr(r, 48)[:48].replace('\n', '\\n'))
            except Exception as e:
                note = ' -> rva %05X' % r
        print('%05X  %016X%s' % (rva + 8 * k, v, note))
elif kind == 'd':
    for k in range(int(a[2])):
        print('%05X  %08X' % (rva + 4 * k, img.u32(rva + 4 * k)))
elif kind == 'b':
    row = img.data[rva:rva + int(a[2])]
    for k in range(0, len(row), 16):
        print('%05X  %s' % (rva + k, ' '.join('%02X' % b for b in row[k:k + 16])))
