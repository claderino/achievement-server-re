#!/usr/bin/env python3
"""datareader scratch: cross-reference between address ranges.

    python datareader_xref.py edges <lo1> <hi1> <lo2> <hi2>   functions in range1 that call range2 (and which)
    python datareader_xref.py callers <lo> <hi> [min max]       callers of range functions from outside [min,max]
    python datareader_xref.py callees <lo> <hi>                 callees of range functions, grouped
    python datareader_xref.py reach <rva>                       transitive closure (callers) of a function
    python datareader_xref.py down <rva>                        transitive closure (callees)
"""
import json
import os
import sys
from collections import defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
sys.stdout.reconfigure(encoding="utf-8", errors="replace")
db = json.load(open(os.path.join(HERE, "functions.json"), encoding="utf-8"))["funcs"]
names = {}
for line in open(os.path.join(HERE, "functions.tsv"), encoding="utf-8"):
    p = line.rstrip("\n").split("\t")
    names[int(p[0], 16)] = p[2] if len(p) > 2 and p[2] != "-" else None
by = {f["begin"]: f for f in db}


def nm(r):
    return names.get(r) or "sub_%05X" % r


def mod(r):
    return by[r].get("module") if r in by else "?"


cmd = sys.argv[1]
if cmd == "edges":
    lo1, hi1, lo2, hi2 = (int(x, 16) for x in sys.argv[2:6])
    for f in sorted(db, key=lambda f: f["begin"]):
        if lo1 <= f["begin"] < hi1:
            hits = sorted(set(c for c in f.get("calls", []) if lo2 <= c < hi2))
            if hits:
                print("%s [%s] -> %s" % (nm(f["begin"]), f.get("module"), ", ".join(nm(h) for h in hits)))
elif cmd == "callers":
    lo, hi = int(sys.argv[2], 16), int(sys.argv[3], 16)
    clo, chi = (int(sys.argv[4], 16), int(sys.argv[5], 16)) if len(sys.argv) > 5 else (0, 0x60000)
    callers = defaultdict(set)
    for f in db:
        if clo <= f["begin"] < chi and not (lo <= f["begin"] < hi):
            for c in f.get("calls", []):
                if lo <= c < hi:
                    callers[c].add(f["begin"])
    for c in sorted(callers):
        print("%s [%s] <- %s" % (nm(c), mod(c), ", ".join("%s[%s]" % (nm(x), mod(x)) for x in sorted(callers[c]))))
elif cmd == "callees":
    lo, hi = int(sys.argv[2], 16), int(sys.argv[3], 16)
    for f in sorted(db, key=lambda f: f["begin"]):
        if lo <= f["begin"] < hi:
            hits = sorted(set(f.get("calls", [])))
            print("%s [%s] -> %s" % (nm(f["begin"]), f.get("module"), ", ".join(nm(h) for h in hits)))
elif cmd in ("reach", "down"):
    start = int(sys.argv[2], 16)
    key = "calls"
    inc = defaultdict(set)
    for f in db:
        for c in f.get("calls", []):
            if cmd == "reach":
                inc[c].add(f["begin"])
            else:
                inc[f["begin"]].add(c)
    seen = {start}
    stack = [start]
    while stack:
        x = stack.pop()
        for y in inc.get(x, ()):
            if y not in seen:
                seen.add(y)
                stack.append(y)
    for s in sorted(seen):
        print("%s [%s]" % (nm(s), mod(s)))
    print("%d functions" % len(seen))
