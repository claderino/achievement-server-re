#!/usr/bin/env python3
"""Transfer function names and module attribution from the ranking reconstruction.

RankingDaemon.exe (0.0.210.92) and AchievementDaemon.exe (0.0.210.567) are built on the same
in-house framework, and the linker lays the object files out in the same order.  This build's
logging macro carries no __FUNCTION__ argument, so names cannot be harvested here - instead every
function is matched to a ranking function by what it references:

  tier 1  identical set of imports AND identical set of string literals   (both non-empty)
  tier 2  identical set of string literals                                (non-empty)
  tier 3  identical import set, size within 20 %, and BOTH neighbours already matched
          (sequence alignment, for the silent leaf/helper functions)

A match is accepted only when it is unambiguous (every candidate agrees on the name/module).

Outputs:
  names_ranking.json     accepted name matches      (rva -> name)   -> feed into names.json
  modules_ranking.tsv    accepted module matches    (rva, module, tier, ranking rva)
  ALIGNMENT_REPORT.txt   what matched, what did not, per module
"""
import collections
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
NEW = os.path.join(HERE, "functions.json")
OLD = r"C:\serverside_re\ranking\analysis\functions.json"

try:
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
except Exception:
    pass


def load(path):
    d = json.load(open(path, encoding="utf-8"))
    out = []
    for f in d["funcs"]:
        strings = set()
        for t, s in f.get("strings", []):
            if s and s[1]:
                strings.add(s[1])
        imps = set(i for i in f.get("imps", []) if i)
        out.append({
            "begin": f["begin"], "end": f["end"], "size": f.get("size", f["end"] - f["begin"]),
            "leaf": f.get("leaf", False), "module": f.get("module"),
            "name": f.get("name"), "strings": strings, "imps": imps,
        })
    out.sort(key=lambda f: f["begin"])
    return out


new, old = load(NEW), load(OLD)
print("new: %d functions   ranking: %d functions" % (len(new), len(old)))

# ranking's own attribution has a catch-all tail too; only trust explicit names there
by_sig1 = collections.defaultdict(list)
by_sig2 = collections.defaultdict(list)
by_imp = collections.defaultdict(list)
for f in old:
    if f["name"]:
        if f["strings"]:
            by_sig1[(tuple(sorted(f["imps"])), tuple(sorted(f["strings"])))].append(f)
            by_sig2[tuple(sorted(f["strings"]))].append(f)
        by_imp[tuple(sorted(f["imps"]))].append(f)

match = {}          # new begin -> (tier, old function)
report = collections.OrderedDict()


def note(begin, tier, text):
    report.setdefault(begin, []).append("%s: %s" % (tier, text))


# ---- tier 1 / 2 --------------------------------------------------------------------------------------
for f in new:
    if not f["strings"]:
        continue
    k1 = (tuple(sorted(f["imps"])), tuple(sorted(f["strings"])))
    c = by_sig1.get(k1)
    tier = 1
    if not c:
        c = by_sig2.get(tuple(sorted(f["strings"])))
        tier = 2
    if not c:
        note(f["begin"], "T%d" % tier, "no ranking function references the same strings")
        continue
    names = set(x["name"] for x in c)
    base = set(n.split("#")[0] for n in names)
    mods = set(x["module"] for x in c)
    if len(base) == 1:
        match[f["begin"]] = (tier, c[0], len(c))
        note(f["begin"], "T%d" % tier, "%s  [%s]  (ranking sub_%05X%s)" % (
            c[0]["name"], c[0]["module"], c[0]["begin"], ", %d candidates" % len(c) if len(c) > 1 else ""))
    else:
        note(f["begin"], "T%d" % tier, "AMBIGUOUS %s  %s" % (sorted(base), sorted(mods)[:3]))

# ---- tier 3: neighbours on both sides already matched ------------------------------------------------
for rounds in range(6):
    added = 0
    idx = {f["begin"]: i for i, f in enumerate(new)}
    for i, f in enumerate(new):
        b = f["begin"]
        if b in match or f["strings"]:
            continue
        # previous and next new function that are already matched (skip unmatched in between)
        prev = next((new[j] for j in range(i - 1, -1, -1) if new[j]["begin"] in match), None)
        nxt = next((new[j] for j in range(i + 1, len(new)) if new[j]["begin"] in match), None)
        if not prev or not nxt:
            continue
        po, no = match[prev["begin"]][1], match[nxt["begin"]][1]
        # the candidate must sit between the two ranking anchors
        c = [x for x in by_imp.get(tuple(sorted(f["imps"])), [])
             if po["begin"] < x["begin"] < no["begin"] and abs(x["size"] - f["size"]) <= max(8, 0.2 * f["size"])]
        if len(c) == 1:
            match[b] = (3, c[0], 1)
            added += 1
            note(b, "T3", "%s  [%s]  (ranking sub_%05X, between %s and %s)" % (
                c[0]["name"], c[0]["module"], c[0]["begin"], po["name"], no["name"]))
    if not added:
        break

print("matched: tier1=%d tier2=%d tier3=%d  of %d" % (
    sum(1 for v in match.values() if v[0] == 1), sum(1 for v in match.values() if v[0] == 2),
    sum(1 for v in match.values() if v[0] == 3), len(new)))

# ---- the mapping old rva -> new rva is a good check: it must be (almost) monotonic -------------------
pairs = sorted((v[1]["begin"], k) for k, v in match.items())
inversions = [(a, b) for a, b in zip(pairs, pairs[1:]) if a[1] > b[1]]
print("old->new rva mapping: %d pairs, %d out of order" % (len(pairs), len(inversions)))
for a, b in inversions[:30]:
    fa, fb = match[a[1]], match[b[1]]
    print("   ranking %05X(%s) -> new %05X   but   ranking %05X(%s) -> new %05X" % (
        a[0], fa[1]["name"], a[1], b[0], fb[1]["name"], b[1]))

names = collections.OrderedDict()
mods = []
for f in new:
    b = f["begin"]
    if b in match:
        tier, o, n = match[b]
        names["%05X" % b] = o["name"]
        mods.append((b, o["module"], tier, o["begin"], o["name"], n))
json.dump(names, open(os.path.join(HERE, "names_ranking.json"), "w", encoding="utf-8"), ensure_ascii=False, indent=1)
with open(os.path.join(HERE, "modules_ranking.tsv"), "w", encoding="utf-8") as fh:
    fh.write("rva\tmodule_ranking\ttier\tranking_rva\tname\tcandidates\tmodule_here\n")
    for b, m, tier, orva, nm, n in mods:
        here = next((x["module"] for x in new if x["begin"] == b), "?")
        fh.write("%05X\t%s\t%d\t%05X\t%s\t%d\t%s\n" % (b, m, tier, orva, nm, n, here))

with open(os.path.join(HERE, "ALIGNMENT_REPORT.txt"), "w", encoding="utf-8") as fh:
    last = None
    for f in new:
        m = f["module"]
        if m != last:
            fh.write("\n########## here attributed to: %s  (from sub_%05X) ##########\n" % (m, f["begin"]))
            last = m
        nm = names.get("%05X" % f["begin"])
        fh.write("sub_%05X size=%-5d %s\n" % (f["begin"], f["size"], ("  -> " + nm) if nm else ""))
        for line in report.get(f["begin"], []):
            fh.write("        %s\n" % line)
print("wrote names_ranking.json, modules_ranking.tsv, ALIGNMENT_REPORT.txt")

# ---- summary per module: how much of each module is matched --------------------------------------------
summ = collections.OrderedDict()
for f in new:
    s = summ.setdefault(f["module"], [0, 0])
    s[1] += 1
    if f["begin"] in match:
        s[0] += 1
print("\nmatched / functions per module (this build's own attribution):")
for m, (a, n) in summ.items():
    print("   %-34s %4d / %4d" % (m, a, n))
