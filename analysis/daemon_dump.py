import struct, sys
import pe_image
img = pe_image.image() if hasattr(pe_image, 'image') else pe_image.Image()
BASE = 0x7ff6ce700000

def q(rva): return img.u64(rva)
def d(rva): return img.u32(rva)

def s(rva, wide=True, maxlen=200):
    try:
        if wide:
            b = img.data[rva:rva+maxlen*2]
            t = b.decode('utf-16-le', 'ignore').split('\x00')[0]
        else:
            b = img.data[rva:rva+maxlen]
            t = b.decode('ascii', 'ignore').split('\x00')[0]
        return t
    except Exception as e:
        return 'ERR '+repr(e)

def pstr(v, wide=True):
    if v == 0: return 'NULL'
    r = v - BASE if v >= BASE else v
    if 0 <= r < len(img.data):
        return 'rva=0x%X %r' % (r, s(r, wide))
    return 'ptr=0x%X' % v

print('== config table 0xB4FC0 .. 0xB5360 ==')
for i, base in enumerate(range(0xB4FC0, 0xB5360, 0x28)):
    off, key, typ, name, default = [q(base+j*8) for j in range(5)]
    print('%2d @0x%X off=0x%X key=%-40s type=%d name=%-45s default=%s' %
          (i, base, off, pstr(key), typ, pstr(name), pstr(default, False) if typ==8 else hex(default)))

print()
print('== version strings 0x74C58..0x74E40 ==')
r = 0x74C58
while r < 0x74E40:
    t = s(r, True, 80)
    if t and all(ord(c)>=32 for c in t): print('0x%X W %r' % (r, t))
    t2 = s(r, False, 80)
    if t2 and all(32<=ord(c)<127 for c in t2): print('0x%X A %r' % (r, t2))
    r += 8

print()
print('== CLI strings 0x8F9C8..0x8FD68 ==')
r = 0x8F9C8
while r < 0x8FD68:
    t = s(r, True, 120)
    if t and sum(32<=ord(c)<127 for c in t) == len(t): print('0x%X W %r' % (r, t))
    t2 = s(r, False, 120)
    if t2 and sum(32<=ord(c)<127 for c in t2) == len(t2): print('0x%X A %r' % (r, t2))
    r += 8

print()
print('== perf counter area 0xA44D0..0xA4530 ==')
for r in range(0xA44D0, 0xA4530, 8):
    v = q(r)
    print('0x%X q=0x%X %s' % (r, v, pstr(v) if v else ''))

for base in (0x74EB8, 0x90600, 0x74FD8, 0x7B328):
    print()
    print('== vtable 0x%X ==' % base)
    try:
        for i in range(16):
            print(' slot %2d (+0x%02X): 0x%X' % (i, i*8, q(base+i*8)))
    except Exception as e:
        print('ERR', e)
