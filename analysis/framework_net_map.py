#!/usr/bin/env python3
# scratch (framework_net): compact map of the framework_net functions -> ranking counterpart
import sys, io
sys.stdout.reconfigure(encoding="utf-8", errors="replace")
HERE = r"C:\serverside_re\achievement\analysis"
lo = int(sys.argv[1], 16) if len(sys.argv) > 1 else 0x24000
hi = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0x31600
for line in open(HERE + r"\modules_ranking.tsv", encoding="utf-8"):
    p = line.rstrip("\n").split("\t")
    try:
        r = int(p[0], 16)
    except Exception:
        continue
    if lo <= r <= hi:
        print("%s  sim=%-6s kind=%-14s rank=%s %-10s here=%s" % (
            p[0], p[2], p[3], p[4], p[5], p[6] if len(p) > 6 else ""))
