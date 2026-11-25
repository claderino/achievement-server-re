"""packet_* scratch: ranking counterparts (from modules_ranking.tsv) for a list of RVAs.
python packet_rank.py 1D4C0 1D5C0 ...
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.stdout.reconfigure(encoding="utf-8", errors="replace")
rows = [line.split("\t") for line in open(os.path.join(HERE, "modules_ranking.tsv"), encoding="utf-8")
        .read().splitlines()[1:]]
names = {}
for line in open(os.path.join(HERE, "functions.tsv"), encoding="utf-8"):
    p = line.rstrip("\n").split("\t")
    names[int(p[0], 16)] = p[2] if len(p) > 2 and p[2] != "-" else "-"
for a in sys.argv[1:]:
    w = a.lower().replace("sub_", "")
    hit = [c for c in rows if len(c) >= 8 and w in (c[0].lower(), c[4].lower(), c[5].lower())]
    if not hit:
        print("%s (%s): none" % (a, names.get(int(a, 16), "-")))
    for c in hit:
        print("%s (%s) [%s] -> ranking sub_%s %s [%s] sim=%s (%s) len=%s" % (
            a, names.get(int(a, 16), "-"), c[6], c[4], c[5], c[1], c[2], c[3], c[7]))
