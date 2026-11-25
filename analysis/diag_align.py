#!/usr/bin/env python3
"""Diagnostics for align2.py: best ranking counterparts of given functions, with shapes.

    python diag_align.py 27E50 [n_best] [module-filter]
"""
import collections
import difflib
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import importlib.util

try:
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
except Exception:
    pass

HERE = os.path.dirname(os.path.abspath(__file__))
OLD_DIR = r"C:\serverside_re\ranking\analysis"


def load_mod(path, name):
    spec = importlib.util.spec_from_file_location(name, path)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


# reuse align2's machinery without running its main part: import the pieces by exec of the header
src = open(os.path.join(HERE, "align2.py"), encoding="utf-8").read()
head = src.split("\nimport bisect")[0]
g = {"__file__": os.path.join(HERE, "align2.py"), "__name__": "align2_head"}
exec(compile(head, "align2_head", "exec"), g)
new, old, sim, jacc = g["new"], g["old"], g["sim"], g["jacc"]


def plain(shape):
    return " ".join(t if len(t) < 14 else t[:14] for t in shape)


args = [a for a in sys.argv[1:]]
rva = int(args[0], 16)
nbest = int(args[1]) if len(args) > 1 else 6
filt = args[2] if len(args) > 2 else None
f = next(x for x in new if x["begin"] == rva)
print("new sub_%05X size=%d module=%s\n   shape(%d): %s\n" % (
    f["begin"], f["end"] - f["begin"], f["module"], len(f["shape"]), plain(f["shape"])[:700]))
print("   strings: %s" % sorted(f["strings"])[:8])
res = []
for k, o in enumerate(old):
    if filt and filt.lower() not in str(o["module"]).lower() and filt.lower() not in str(o["name"]).lower():
        continue
    s = sim(f, o)
    la, lb = len(f["shape"]), len(o["shape"])
    sm = difflib.SequenceMatcher(None, f["shape"], o["shape"], autojunk=False)
    r = sm.ratio() if la and lb else 0
    res.append((s, r, k, o))
res.sort(key=lambda x: -x[1])
print("\ntop %d ranking functions by RAW shape ratio:" % nbest)
for s, r, k, o in res[:nbest]:
    print("   ratio=%.2f sim=%s  sub_%05X %-40s [%s] len=%d size=%d" % (
        r, ("%.2f" % s) if s else " 0  ", o["begin"], o["name"], o["module"], len(o["shape"]), o["end"] - o["begin"]))
if res:
    o = res[0][3]
    print("\n   best: sub_%05X %s\n   shape(%d): %s" % (o["begin"], o["name"], len(o["shape"]), plain(o["shape"])[:700]))
    print("   strings: %s" % sorted(o["strings"])[:8])
