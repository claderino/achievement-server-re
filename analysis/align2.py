#!/usr/bin/env python3
"""Transfer function names and module attribution from the ranking reconstruction (v2).

RankingDaemon.exe (0.0.210.92) and AchievementDaemon.exe (0.0.210.567) are two builds of the same
in-house framework; the linker lays the object files out in the same order.  This build's logging
macro carries no __FUNCTION__ argument, so names cannot be harvested here.

Method
  1. anchors: functions whose NORMALIZED string references (message text without the leading
     "[tag], " / "[%s], ") are identical and unique in ranking
  2. between consecutive anchors: Needleman-Wunsch sequence alignment of the function lists using
     a "shape" similarity - the order in which a function calls imports, references string
     literals, makes direct / indirect calls - which survives register allocation changes and the
     different logging macro.

A pair is accepted only when its similarity is >= ACCEPT.  Outputs:
  names_ranking.json      accepted names (rva -> name)                 -> merged into names.json
  modules_ranking.tsv     accepted module attribution (rva, module, similarity, ranking rva/name)
  ALIGNMENT_REPORT.txt    per-function report
  shape_new.tsv           the shape string of every function of this build (for later diffing)
"""
import collections
import difflib
import importlib.util
import json
import os
import re
import struct
import sys

import capstone
from capstone import x86

HERE = os.path.dirname(os.path.abspath(__file__))
OLD_DIR = r"C:\serverside_re\ranking\analysis"
ACCEPT = 0.60          # minimum similarity of an accepted pair (module attribution by position)
NAME_MIN_SIM = 0.80    # a NAME is transferred only on a strong match: below this, generic code
                       # shapes (event handlers, list walkers) match the wrong ranking function
GAP = 0.05             # cost of leaving a function unaligned on one side
ANCHOR_MIN = 0.55      # minimum similarity for an anchor pair to take part in the alignment

try:
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
except Exception:
    pass


def load_mod(path, name):
    spec = importlib.util.spec_from_file_location(name, path)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


pi_new = load_mod(os.path.join(HERE, "pe_image.py"), "pe_image_new")
pi_old = load_mod(os.path.join(OLD_DIR, "pe_image.py"), "pe_image_old")
img_new, img_old = pi_new.Image(), pi_old.Image()

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
md.detail = True


def imp_name(img, t):
    return img.iat.get(t) or img.ptr_imports.get(t)


def decode(img, start, end):
    """linear sweep [start,end), skipping int3 padding and detecting jump tables (as analyze.py)"""
    a = start
    while a < end:
        if img.data[a] == 0xCC:
            while a < end and img.data[a] == 0xCC:
                a += 1
            if a >= end:
                break
        cnt = 0
        while a + (cnt + 1) * 4 <= end and cnt < 4096:
            d = struct.unpack_from("<i", img.data, a + cnt * 4)[0]
            if d != 0 and start <= a + d < end:
                cnt += 1
            else:
                break
        if cnt >= 2:
            yield ("table", a, cnt * 4)
            a += cnt * 4
            continue
        ins = next(md.disasm(img.data[a:end], a, count=1), None)
        if ins is None:
            yield ("byte", a, 1)
            a += 1
            continue
        yield ("insn", ins, None)
        a += ins.size


TAG_RE = re.compile(r"^\[[^\]]*\],\s*")


def norm(s):
    return TAG_RE.sub("", s).strip()


def shape(img, b, e):
    toks = []
    for kind, a, sx in decode(img, b, e):
        if kind != "insn":
            toks.append("T" if kind == "table" else "?")
            continue
        ins, ops, m = a, a.operands, a.mnemonic
        if m in ("call", "jmp") and ops and ops[0].type == x86.X86_OP_IMM:
            toks.append("c" if m == "call" else "j")
            continue
        rip = [(ins.address + ins.size + op.mem.disp) for op in ops
               if op.type == x86.X86_OP_MEM and op.mem.base == x86.X86_REG_RIP]
        if rip:
            nm = imp_name(img, rip[0])
            if nm:
                toks.append(("i:" if m in ("call", "jmp") else "p:") + nm.split("!")[-1].lower()[:9])
            elif img.sec_of(rip[0]) in (".rdata", ".data") and img.str_at(rip[0]):
                toks.append("s:" + norm(img.str_at(rip[0])[1])[:10].lower())
            else:
                toks.append("d")
            continue
        if m.startswith("call"):
            toks.append("v")
        elif m.startswith("lock"):
            toks.append("l")
        elif m.startswith("j"):
            toks.append("q")
        else:
            toks.append(".")
    out = []
    for t in toks:
        if t == "." and out and out[-1] == ".":
            continue
        out.append(t)
    return out


def load_funcs(path, img):
    d = json.load(open(path, encoding="utf-8"))
    out = []
    for f in d["funcs"]:
        strings = set(norm(s[1]) for t, s in f.get("strings", []) if s and s[1])
        strings.discard("")
        imps = set((i or "").split("!")[-1] for i in f.get("imps", []) if i)
        out.append({"begin": f["begin"], "end": f["end"], "module": f.get("module"), "name": f.get("name"),
                    "strings": strings, "imps": imps, "leaf": f.get("leaf", False)})
    out.sort(key=lambda f: f["begin"])
    for f in out:
        f["shape"] = shape(img, f["begin"], f["end"])
    return out


new = load_funcs(os.path.join(HERE, "functions.json"), img_new)
old = load_funcs(os.path.join(OLD_DIR, "functions.json"), img_old)
print("new: %d functions   ranking: %d functions" % (len(new), len(old)))


def jacc(a, b):
    if not a and not b:
        return 1.0
    return len(a & b) / float(len(a | b))


for f in new + old:
    f["cnt"] = collections.Counter(f["shape"])


def cnt_jacc(a, b):
    inter = sum((a & b).values())
    uni = sum((a | b).values())
    return inter / float(uni) if uni else 0.0


def sim(f, g):
    """shape similarity in [0,1]"""
    a, b = f["shape"], g["shape"]
    la, lb = len(a), len(b)
    if la == 0 or lb == 0:
        return 0.0
    if la < 6 or lb < 6:                      # tiny stubs (AddRef/Release/...): shape equality
        if a == b:
            return 0.6 + 0.2 * jacc(f["imps"], g["imps"]) + 0.2 * jacc(f["strings"], g["strings"])
        return 0.0
    if min(la, lb) < 0.55 * max(la, lb):
        return 0.0                            # very different instruction counts
    if cnt_jacc(f["cnt"], g["cnt"]) < 0.45:
        return 0.0                            # cheap multiset pre-filter before difflib
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    if sm.real_quick_ratio() < 0.7 or sm.quick_ratio() < 0.7:
        return 0.0
    r = sm.ratio()
    if r < 0.5:
        return 0.0
    return 0.6 * r + 0.2 * jacc(f["imps"], g["imps"]) + 0.2 * jacc(f["strings"], g["strings"])


import bisect

old_by_len = sorted((len(o["shape"]), k) for k, o in enumerate(old))
_len_keys = [x[0] for x in old_by_len]


def cands(f, allowed=None):
    """ranking functions whose shape length is compatible with f's (optionally restricted to a set)"""
    L = len(f["shape"])
    lo = bisect.bisect_left(_len_keys, int(0.5499 * L))
    hi = bisect.bisect_right(_len_keys, int(L / 0.5499) + 1)
    out = [k for _, k in old_by_len[lo:hi]]
    return out if allowed is None else [k for k in out if k in allowed]


def mutual_best(I, J, threshold):
    """mutual best matches between new functions in I and old functions in J.
    returns {i: (j, sim, second_best_sim)}"""
    best_new = {}
    best_old = {}
    Jset = set(J)
    for i in I:
        f = new[i]
        if len(f["shape"]) < 6:
            continue                       # tiny stubs all look alike: leave them to the ordered alignment
        top = []
        for j in cands(f, Jset):
            if len(old[j]["shape"]) < 6:
                continue
            s = sim(f, old[j])
            if s:
                top.append((s, j))
                if s > best_old.get(j, (0.0, None))[0]:
                    best_old[j] = (s, i)
        if top:
            top.sort(reverse=True)
            best_new[i] = (top[0][1], top[0][0], top[1][0] if len(top) > 1 else 0.0)
    out = {}
    for i, (j, s, second) in best_new.items():
        if s >= threshold and best_old[j][1] == i:
            out[i] = (j, s, second)
    return out


def lis_pairs(items):
    """longest increasing (by second component) subsequence of a list of (a, b) sorted by a"""
    n = len(items)
    best, prev = [1] * n, [-1] * n
    for k in range(n):
        for m in range(k):
            if items[m][1] < items[k][1] and best[m] + 1 > best[k]:
                best[k], prev[k] = best[m] + 1, m
    if not n:
        return []
    k = max(range(n), key=lambda x: best[x])
    out = []
    while k != -1:
        out.append(items[k])
        k = prev[k]
    return out[::-1]


ALL_I, ALL_J = list(range(len(new))), list(range(len(old)))
mb = mutual_best(ALL_I, ALL_J, 0.75)
print("mutual best matches (sim >= 0.75): %d" % len(mb))
backbone = [(i, v[0]) for i, v in lis_pairs(sorted(mb.items()))]   # the order-preserving part
backbone_set = dict(backbone)
reordered = {i: v for i, v in mb.items() if i not in backbone_set}
print("   monotonic backbone: %d   reordered (COMDAT/inline order differs): %d" % (len(backbone), len(reordered)))


# ---- 2. Needleman-Wunsch between consecutive backbone anchors ------------------------------------------
def align(ia, ib):
    """align the still-unmatched new functions in (ia0, ia1) with the unmatched old ones in (ib0, ib1)"""
    I = [i for i in range(ia[0] + 1, ia[1]) if i not in used_i]
    J = [j for j in range(ib[0] + 1, ib[1]) if j not in used_j]
    if not I or not J:
        return []
    S = {}
    Jset = set(J)
    for i in I:
        f = new[i]
        for j in cands(f, Jset):
            s = sim(f, old[j])
            if s >= ACCEPT - 0.1:
                S[(i, j)] = s
    n, m = len(I), len(J)
    M = [[0.0] * (m + 1) for _ in range(n + 1)]
    P = [[0] * (m + 1) for _ in range(n + 1)]      # 0 = diag, 1 = up, 2 = left
    for x in range(1, n + 1):
        M[x][0], P[x][0] = x * -GAP, 1
    for y in range(1, m + 1):
        M[0][y], P[0][y] = y * -GAP, 2
    for x in range(1, n + 1):
        i = I[x - 1]
        row, prow = M[x], P[x]
        for y in range(1, m + 1):
            j = J[y - 1]
            s = S.get((i, j), 0.0) - 0.5           # only decent matches are positive
            best = M[x - 1][y - 1] + s
            p = 0
            up = M[x - 1][y] - GAP
            if up > best:
                best, p = up, 1
            left = row[y - 1] - GAP
            if left > best:
                best, p = left, 2
            row[y], prow[y] = best, p
    out = []
    x, y = n, m
    while x or y:
        p = P[x][y]
        if x and y and p == 0:
            s = S.get((I[x - 1], J[y - 1]), 0.0)
            if s >= ACCEPT:
                out.append((I[x - 1], J[y - 1], s))
            x, y = x - 1, y - 1
        elif x and (not y or p == 1):
            x -= 1
        else:
            y -= 1
    return out[::-1]


pairs = []                               # (i, j, sim, kind)
used_i, used_j = set(mb), set(v[0] for v in mb.values())
for i, v in mb.items():
    pairs.append((i, v[0], v[1], "mutual-best"))
bonds = [(-1, -1)] + backbone + [(len(new), len(old))]
for (i0, j0), (i1, j1) in zip(bonds, bonds[1:]):
    for i, j, s in align((i0, i1), (j0, j1)):
        pairs.append((i, j, s, "aligned"))
        used_i.add(i)
        used_j.add(j)
mb2 = mutual_best([i for i in ALL_I if i not in used_i], [j for j in ALL_J if j not in used_j], ACCEPT)
for i, v in mb2.items():
    pairs.append((i, v[0], v[1], "mutual-best-2"))
pairs.sort()

# ---- 3. outputs ----------------------------------------------------------------------------------------
names = collections.OrderedDict()
rows = []
for i, j, s, kind in pairs:
    f, g = new[i], old[j]
    if g["name"] and s >= NAME_MIN_SIM:
        names["%05X" % f["begin"]] = g["name"]
    rows.append((f["begin"], g["module"], s, kind, g["begin"], g["name"] or "-", f["module"], len(f["shape"])))
json.dump(names, open(os.path.join(HERE, "names_ranking.json"), "w", encoding="utf-8"), ensure_ascii=False, indent=1)
with open(os.path.join(HERE, "modules_ranking.tsv"), "w", encoding="utf-8") as fh:
    fh.write("rva\tmodule_ranking\tsimilarity\tkind\tranking_rva\tname\tmodule_here\tshape_len\n")
    for r in rows:
        fh.write("%05X\t%s\t%.3f\t%s\t%05X\t%s\t%s\t%d\n" % r)
with open(os.path.join(HERE, "shape_new.tsv"), "w", encoding="utf-8") as fh:
    for f in new:
        fh.write("%05X\t%d\t%s\n" % (f["begin"], f["end"] - f["begin"], " ".join(f["shape"])))

kinds = collections.Counter(p[3] for p in pairs)
print("pairs: %d  %s   (accepted similarity >= %.2f)" % (
    len(pairs), ", ".join("%s %d" % (k, v) for k, v in sorted(kinds.items())), ACCEPT))
hi = [p for p in pairs if p[2] >= 0.8]
mid = [p for p in pairs if 0.7 <= p[2] < 0.8]
lo = [p for p in pairs if p[2] < 0.7]
print("   sim >= 0.80: %d    0.70..0.80: %d    0.60..0.70: %d" % (len(hi), len(mid), len(lo)))
named = [p for p in pairs if old[p[1]]["name"]]
print("   of which the ranking counterpart has a recovered name: %d" % len(named))

# module transfer statistics, per module as attributed HERE
summ = collections.OrderedDict()
for f in new:
    s = summ.setdefault(f["module"], [0, 0])
    s[1] += 1
pm = {p[0]: p for p in pairs}
for i, f in enumerate(new):
    if i in pm:
        summ[f["module"]][0] += 1
print("\nmatched / functions per module (this build's own attribution):")
for m, (a, n) in summ.items():
    print("   %-34s %4d / %4d" % (m, a, n))

with open(os.path.join(HERE, "ALIGNMENT_REPORT.txt"), "w", encoding="utf-8") as fh:
    fh.write("AchievementDaemon.exe 0.0.210.567  <->  RankingDaemon.exe 0.0.210.92\n")
    fh.write("pairs: %d  %s, accepted similarity >= %.2f\n\n" % (
        len(pairs), ", ".join("%s %d" % (k, v) for k, v in sorted(kinds.items())), ACCEPT))
    last = None
    for i, f in enumerate(new):
        if f["module"] != last:
            fh.write("\n#### here: %s ####\n" % f["module"])
            last = f["module"]
        if i in pm:
            _, j, s, kind = pm[i]
            g = old[j]
            flag = "" if s >= 0.7 else "   (weak)"
            agree = "" if g["module"] == f["module"] else "   [here says %s]" % f["module"]
            fh.write("sub_%05X %-5d -> %-44s %-28s sim=%.2f %s%s%s\n" % (
                f["begin"], f["end"] - f["begin"], g["name"] or "-", "[" + str(g["module"]) + "]", s, kind, flag, agree))
        else:
            fh.write("sub_%05X %-5d    (no counterpart)\n" % (f["begin"], f["end"] - f["begin"]))
print("wrote names_ranking.json, modules_ranking.tsv, ALIGNMENT_REPORT.txt, shape_new.tsv")
