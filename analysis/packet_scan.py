"""packet_* scratch: find every ASCII field-format string referenced by code and who references it.
Read-only over the analysis directory.  python packet_scan.py
"""
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.stdout.reconfigure(encoding="utf-8", errors="replace")
sys.path.insert(0, HERE)
from pe_image import Image  # noqa: E402

FMT_CHARS = set("cQhEUCuidfqosbKP;")
db = json.load(open(os.path.join(HERE, "functions.json"), encoding="utf-8"))["funcs"]
names = {}
for line in open(os.path.join(HERE, "functions.tsv"), encoding="utf-8"):
    p = line.rstrip("\n").split("\t")
    names[int(p[0], 16)] = p[2] if len(p) > 2 and p[2] != "-" else "sub_%s" % p[0]

# 1. every string literal referenced by code whose text is made of format characters only
refs = {}
for f in db:
    for rva, (t, txt) in f.get("strings", []):
        if txt and t == "A" and all(c in FMT_CHARS for c in txt):
            refs.setdefault(rva, txt)
            refs.setdefault(("f", rva), []).append(f)

img = Image()
print("== referenced ASCII strings made of format characters only ==")
for rva in sorted(k for k in refs if isinstance(k, int)):
    txt = refs[rva]
    fs = refs[("f", rva)]
    prev = img.data[rva - 1:rva]
    tail = bool(prev and 0x20 <= prev[0] < 0x7F)
    print("%06X %-26r len=%d sec=%s tail=%s" % (rva, txt, len(txt), img.sec_of(rva), tail))
    for f in fs:
        print("      %s  %-44s [%s] size=%d" % ("sub_%05X" % f["begin"], names.get(f["begin"], "-"), f.get("module"), f["size"]))

# 2. strings in .rdata/.data that look like formats but are NOT referenced exactly (informational)
print("== unreferenced format-like ASCII literals in .rdata/.data ==")
minlen = int(os.environ.get("PACKET_MINLEN", "3"))
for name, va, vs, ch in img.sections:
    if name not in (".rdata", ".data"):
        continue
    i = va
    end = min(va + vs, len(img.data))
    while i < end - 1:
        j = i
        while j < end and img.data[j] in b"cbBkKsSqQhHeEfFiIdDuUoOpPC;" and 0 < img.data[j] < 0x80:
            j += 1
        if j > i and img.data[j] == 0 and (i == 0 or img.data[i - 1] == 0):
            s = img.data[i:j].decode("ascii")
            if i not in refs and len(s) >= minlen:
                print("%06X %r" % (i, s))
        i = j + 1 if j > i else i + 1
