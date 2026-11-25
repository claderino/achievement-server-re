"""scratch helper (area 'channels'): decode the achievement-event type table.

Table A (RVA 0xBCD60): 40-byte records indexed by event id:
    [0] ptr to field-descriptor block   [1] ptr (type locator)
    [2] u64 field count                  [3] ptr to ascii name "EVENT_XXX"
    [4] 0x0201_CCCC (CCCC = event code)
Descriptor block: {ptr, then descriptors of 0x20 bytes from +0x08}
    +0x00 int type (0 u8, 1 i16, 2 i32, 3 i64, 4 16 bytes, 5 string)
    +0x04 int (unused by the parser loop)
    +0x08 int dest offset in the event object   +0x0c int dest of the string length
    +0x10 int unit size                          +0x14 int (unused by the parser loop)
"""
import sys
from pe_image import Image

img = Image()
BASE = img.base
TABLE = 0xBCD60
TYPES = {0: "u8", 1: "i16", 2: "i32", 3: "i64", 4: "raw16", 5: "str"}
lo = int(sys.argv[1], 16) if len(sys.argv) > 1 else 0
hi = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0x780


def ptr(v):
    return v - BASE if BASE <= v < BASE + img.size else None


size = {0: 1, 1: 2, 2: 4, 3: 8, 4: 16, 5: None}
for eid in range(lo, hi):
    r = TABLE + 40 * eid
    desc = ptr(img.u64(r))
    if desc is None:
        continue
    loc = ptr(img.u64(r + 8))
    count = img.u64(r + 0x10)
    name = img.cstr_w(ptr(img.u64(r + 0x18)))
    code = img.u64(r + 0x20)
    off = 0
    parts = []
    fmt = []
    for k in range(count):
        d = desc + 8 + 0x20 * k
        t = img.u32(d)
        dst = img.u32(d + 8)
        sdst = img.u32(d + 0xc)
        unit = img.u32(d + 0x10)
        fp = ptr(img.u64(loc + 8 * k)) if loc is not None else None
        np = ptr(img.u64(fp)) if fp is not None else None
        nm = img.cstr_w(np) if np is not None else None
        label = (nm or "?") + ":"
        fmt.append({0:"c",1:"h",2:"i",3:"q",4:"o",5:"s"}.get(t,"?"))
        if t == 5:
            parts.append("+%d:%sstr@%#x(len@%#x)" % (off, label, dst, sdst))
        else:
            parts.append("+%d:%s%s@%#x" % (off, label, TYPES.get(t, "?%d" % t), dst))
        if size[t] is None:
            off = None
        elif off is not None:
            off += size[t]
    print("%04X %-42s n=%-2d fixed-bytes=%s fmt=%s | %s" % (eid, name, count, off, "".join(fmt), " ".join(parts)))

