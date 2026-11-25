# scratch helper (area "data"): dump an array of qwords / dwords at an RVA of the unpacked image
# usage: python data_dump.py <rva> <count> [q|d|w|b] [--deep]
import sys
from pe_image import Image

img = Image()
args = [a for a in sys.argv[1:] if not a.startswith('--')]
deep = '--deep' in sys.argv
rva = int(args[0], 16)
n = int(args[1], 0) if len(args) > 1 else 16
unit = args[2] if len(args) > 2 else 'q'
names = {}
for line in open('functions.tsv', encoding='utf-8'):
    p = line.rstrip('\n').split('\t')
    if len(p) > 2 and p[2] != '-':
        names[int(p[0], 16)] = p[2]


def desc(v):
    if not (img.base <= v < img.base + img.size):
        return ''
    r = v - img.base
    d = img.describe(r, True)
    if r in names:
        d += ' [%s]' % names[r]
    if deep and not d.startswith(('L"', '"')):
        q = img.u64(r)
        if img.base <= q < img.base + img.size:
            r2 = q - img.base
            d2 = img.describe(r2, True)
            if d2.startswith(('L"', '"')):
                d += ' -> ' + d2
            elif r2 in names:
                d += ' -> [%s]' % names[r2]
    return ' -> ' + d


size = {'q': 8, 'd': 4, 'w': 2, 'b': 1}[unit]
for i in range(n):
    a = rva + i * size
    if unit == 'q':
        v = img.u64(a)
        print('%06X: %016X%s' % (a, v, desc(v)))
    elif unit == 'd':
        v = img.u32(a)
        print('%06X: %08X%s' % (a, v, desc(v)))
    elif unit == 'w':
        print('%06X: %04X' % (a, img.u16(a)))
    else:
        print('%06X: %02X' % (a, img.u8(a)))
