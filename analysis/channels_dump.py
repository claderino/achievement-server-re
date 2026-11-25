"""scratch helper (area 'channels'): read-only dumps of the unpacked image.

  python channels_dump.py a <rva>            ascii string at rva
  python channels_dump.py w <rva>            wide string at rva
  python channels_dump.py q <rva> <n>        n qwords (pointers resolved)
  python channels_dump.py d <rva> <n>        n dwords
  python channels_dump.py h <rva> <n>        n words
  python channels_dump.py b <rva> <n>        n bytes (hex + ascii)
"""
import sys
from pe_image import Image

img = Image()
BASE = img.base


def ptr(v):
    if v == 0:
        return "0"
    if BASE <= v < BASE + img.size:
        r = v - BASE
        s = img.str_at(r)
        extra = ""
        if s:
            extra = " " + repr(s[1][:100])
        elif img.sec_of(r) == ".text":
            extra = " (code)"
        return "%05X%s" % (r, extra)
    return "0x%X" % v


cmd = sys.argv[1]
r = int(sys.argv[2], 16)
if cmd == "a":
    print(repr(img.cstr_a(r)))
elif cmd == "w":
    print(repr(img.cstr_w(r)))
elif cmd == "q":
    n = int(sys.argv[3])
    for i in range(n):
        print("  %05X: %s" % (r + 8 * i, ptr(img.u64(r + 8 * i))))
elif cmd == "d":
    n = int(sys.argv[3])
    for i in range(0, n, 4):
        print("  %05X: " % (r + 4 * i) + " ".join("%10d" % img.u32(r + 4 * (i + k)) for k in range(min(4, n - i))))
elif cmd == "h":
    n = int(sys.argv[3])
    for i in range(0, n, 8):
        print("  %05X: " % (r + 2 * i) + " ".join("%6d" % img.u16(r + 2 * (i + k)) for k in range(min(8, n - i))))
elif cmd == "b":
    n = int(sys.argv[3])
    for i in range(0, n, 16):
        chunk = img.data[r + i:r + i + min(16, n - i)]
        print("  %05X: %s  %s" % (r + i, chunk.hex(" "), "".join(chr(c) if 32 <= c < 127 else "." for c in chunk)))
