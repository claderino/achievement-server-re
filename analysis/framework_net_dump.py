#!/usr/bin/env python3
# scratch (framework_net): small data-inspection helper over the unpacked image (read-only)
#   python framework_net_dump.py q <rva> [count]   qwords (names resolved)
#   python framework_net_dump.py d <rva> [count]   dwords
#   python framework_net_dump.py b <rva> [count]   bytes
#   python framework_net_dump.py w <rva>           wide string
#   python framework_net_dump.py a <rva>           ascii string
#   python framework_net_dump.py find <rva>        qword slots holding base+rva
#   python framework_net_dump.py cfg <rva>         config-descriptor style dump (q,d,d,q,...)
import sys, os, struct
sys.stdout.reconfigure(encoding="utf-8", errors="replace")
HERE = r"C:\serverside_re\achievement\analysis"
sys.path.insert(0, HERE)
from pe_image import Image

img = Image()
names = {}
for line in open(os.path.join(HERE, "functions.tsv"), encoding="utf-8"):
    p = line.rstrip("\n").split("\t")
    try:
        names[int(p[0], 16)] = p[2] if len(p) > 2 and p[2] != "-" else "sub_%s" % p[0]
    except Exception:
        pass
starts = sorted(names)


def nm(r):
    if r is None:
        return ""
    if r in names:
        return names[r]
    return ""


def label(v):
    if img.base <= v < img.base + img.size:
        r = v - img.base
        n = nm(r)
        if n:
            return "-> " + n
        # maybe a wide / ascii string
        try:
            s = img.data[r:r + 64]
            if 2 <= len(s) and all((c == 0) == (i % 2 == 1) for i, c in enumerate(s[:8])) and s[1] == 0 and 32 <= s[0] < 127:
                w = s.decode("utf-16le", "replace").split("\x00")[0]
                return "-> L%r" % w
            if 32 <= s[0] < 127:
                a = s.split(b"\x00")[0].decode("latin1")
                if len(a) >= 2 and all(32 <= ord(c) < 127 for c in a):
                    return "-> %r" % a
        except Exception:
            pass
        return "-> rva %05X" % r
    return ""


cmd = sys.argv[1]
rva = int(sys.argv[2], 16)
if len(sys.argv) > 3 and cmd in ("q", "d", "b"):
    cnt = int(sys.argv[3], 0)
else:
    cnt = 1
if cmd == "q":
    for i in range(cnt):
        v = img.u64(rva + 8 * i)
        print("%05X: %016X %s" % (rva + 8 * i, v, label(v)))
elif cmd == "d":
    for i in range(cnt):
        v = img.u32(rva + 4 * i)
        print("%05X: %08X %s" % (rva + 4 * i, v, label(img.base + v)))
elif cmd == "b":
    for i in range(0, cnt, 16):
        row = img.data[rva + i:rva + i + 16]
        print("%05X: %s  %s" % (rva + i, " ".join("%02x" % c for c in row),
                                "".join(chr(c) if 32 <= c < 127 else "." for c in row)))
elif cmd == "w":
    s = img.data[rva:rva + 2000]
    print(repr(s.decode("utf-16le", "replace").split("\x00")[0]))
elif cmd == "a":
    s = img.data[rva:rva + 400]
    print(repr(s.split(b"\x00")[0].decode("latin1")))
elif cmd == "find":
    needle = struct.pack("<Q", img.base + rva)
    i = img.data.find(needle)
    while i >= 0:
        print("%05X" % i)
        i = img.data.find(needle, i + 1)
elif cmd == "cfg":
    for k in range(cnt):
        a = rva + 0x20 * k
        q0 = img.u64(a)
        d1 = img.u32(a + 8)
        d2 = img.u32(a + 12)
        q1 = img.u64(a + 16)
        print("%05X: q=%016X %s | d=%08X %08X | q=%016X %s" % (a, q0, label(q0), d1, d2, q1, label(q1)))
