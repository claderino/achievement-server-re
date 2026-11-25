#!/usr/bin/env python3
"""Who references what?  (inverse index over functions.json / the unpacked image)

    python who.py class <ClassName>        RTTI: type descriptor -> vtable(s) -> slots, constructors,
                                           hierarchy (e.g. who.py class AchievementGameSessionHandler)
    python who.py vtbl <rva>               one vtable: slots (name, module) + functions that store it
    python who.py str  <substring>         functions referencing a string literal containing it
    python who.py rstr <regex>             same, with a regular expression on the literal text
    python who.py call <rva|name>          callers of a function
    python who.py data <rva>               functions referencing a data address (exact)
    python who.py imp  <substring>         functions importing an API whose name contains it
    python who.py mod  <module-substring>  the functions of a source module
    python who.py rng  <rva1> <rva2>       functions in an address range
    python who.py rank <rva|name>          counterpart in the ranking build (same framework library)
                                           and the ranking source / report file that implements it

Options:  -n <max hits>    -s  also print the strings and imports of every hit
Function names come from functions.tsv (recovered + manual names), otherwise sub_<rva>.
"""
import bisect
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TEXT_HI = 0x519AC

try:
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
except Exception:
    pass

# ---- arguments --------------------------------------------------------------------------------------
argv = sys.argv[1:]
limit = 60
if "-n" in argv:
    k = argv.index("-n")
    limit = int(argv[k + 1])
    del argv[k:k + 2]
show_strings = "-s" in argv
argv = [a for a in argv if a != "-s"]
if len(argv) < 2:
    print(__doc__)
    sys.exit(0)
cmd, what = argv[0], argv[1]

# ---- database ---------------------------------------------------------------------------------------
db = json.load(open(os.path.join(HERE, "functions.json"), encoding="utf-8"))["funcs"]
names = {}
for line in open(os.path.join(HERE, "functions.tsv"), encoding="utf-8"):
    p = line.rstrip("\n").split("\t")
    names[int(p[0], 16)] = p[2] if len(p) > 2 and p[2] != "-" else "sub_%s" % p[0]
by_begin = {}
for f in db:
    f["name"] = names.get(f["begin"], "sub_%05X" % f["begin"])
    f["size"] = f["end"] - f["begin"]
    by_begin[f["begin"]] = f
starts = sorted(by_begin)


def func_of(rva):
    """the function containing rva, or the nearest following one"""
    i = bisect.bisect_right(starts, rva) - 1
    return by_begin[starts[i]] if i >= 0 else None


def label(f):
    return "sub_%05X %-46s [%s]%s size=%d" % (
        f["begin"], f["name"], f.get("module"), " leaf" if f.get("leaf") else "", f["size"])


def show(f, why=""):
    print("  " + label(f) + (("    <- " + why) if why else ""))
    if show_strings:
        for _t, s in f.get("strings", []):
            if s:
                print("        str %s" % s[1][:170].replace("\n", "\\n"))
        for i in f.get("imps", []):
            print("        imp %s" % i)


def one_line(f):
    strs = [s[1][:46].replace("\n", "\\n") for _t, s in f.get("strings", []) if s][:2]
    return "  %s    %s" % (label(f), " | ".join(strs))


def image():
    sys.path.insert(0, HERE)
    from pe_image import Image
    return Image()


def rtti_class_list(img, col):
    """mangled names of the classes in the hierarchy of a complete-object locator (rva)"""
    try:
        # complete object locator: signature, offset, cdOffset, pTypeDescriptor, pClassDescriptor, pSelf
        chd = img.u32(col + 16)                     # pClassHierarchyDescriptor (RVA)
        out = []
        arr = img.u32(chd + 12)                     # pBaseClassArray (RVA)
        for k in range(min(img.u32(chd + 8), 10)):  # numBaseClasses entries
            td = img.u32(img.u32(arr + 4 * k))      # base class descriptor -> type descriptor (RVA)
            out.append(img.data[td + 16:td + 120].split(b"\x00")[0].decode("latin1", "replace")[4:-2])
        return out
    except Exception:
        return []


def dump_vtable(img, v, note=""):
    col = img.u64(v - 8)
    rtti = "RTTI " + ", ".join(rtti_class_list(img, col - img.base)) \
        if img.base <= col < img.base + img.size else "(no RTTI)"
    print("vtable %05X: %s%s" % (v, rtti, ("   " + note) if note else ""))
    for k in range(64):
        q = img.u64(v + 8 * k)
        if not (img.base <= q < img.base + TEXT_HI):
            break
        r = q - img.base
        f = func_of(r)
        nm = names[r] if r in names else ("sub_%05X+0x%x" % (f["begin"], r - f["begin"]) if f else "sub_%05X" % r)
        print("  slot %2d (+0x%03X) %-46s [%s]" % (k, 8 * k, nm, f.get("module") if f else ""))
    users = [f for f in db if v in f.get("codeptr", []) or v in f.get("data", [])]
    for f in users[:24]:
        print("  referenced by  " + label(f))
    if len(users) > 24:
        print("  ... %d more" % (len(users) - 24))
    return len(users)


def sections_rw(img):
    for name, sva, svsize, ch in img.sections:
        if name in (".rdata", ".data"):
            yield sva, svsize


# ---- commands ---------------------------------------------------------------------------------------
def cmd_class(what):
    img = image()
    needle = (".?AV" + what + "@@").encode("ascii")
    found = 0
    a = img.data.find(needle)
    while a >= 0:
        td = a - 16                                   # the locator points at the descriptor, not its name
        print("class %s: type descriptor rva %05X (%s)" % (what, td, img.sec_of(td)))
        for sva, svsize in sections_rw(img):
            for r in range(sva, sva + svsize - 24, 4):          # complete object locator
                if img.u32(r + 12) == td and img.u32(r + 20) == r:
                    for sva2, svsize2 in sections_rw(img):
                        for q in range((sva2 + 7) & ~7, sva2 + svsize2 - 7, 8):
                            if img.u64(q) == img.base + r:     # the slot before the vtable
                                found += 1
                                dump_vtable(img, q + 8, "locator %05X" % r)
        a = img.data.find(needle, a + 1)
    print("%d vtable(s)" % found)


def cmd_vtbl(what):
    dump_vtable(image(), int(what, 16))


def cmd_call(what):
    if re.fullmatch(r"[0-9A-Fa-f]+", what):
        tgt = int(what, 16)
    else:
        tgt = next((b for b, n in names.items() if n and what.lower() in n.lower()), None)
    if tgt is None:
        sys.exit("no such function")
    return [(f, "") for f in db if tgt in f.get("calls", [])], "%d callers of %s" % (
        sum(1 for f in db if tgt in f.get("calls", [])), names.get(tgt, "sub_%05X" % tgt))


def cmd_str(what):
    w = what.lower()
    return [(f, " | ".join(s[1][:110].replace("\n", "\\n")
                          for _t, s in f.get("strings", [])[:3] if s and w in s[1].lower()))
            for f in db if any(s and w in s[1].lower() for _t, s in f.get("strings", []))], None


def cmd_rstr(what):
    rx = re.compile(what, re.I)
    return [(f, " | ".join(s[1][:110].replace("\n", "\\n")
                          for _t, s in f.get("strings", [])[:3] if s and rx.search(s[1])))
            for f in db if any(s and rx.search(s[1]) for _t, s in f.get("strings", []))], None


def cmd_data(what):
    rva = int(what, 16)
    return [(f, "string" if rva in f.get("strings", []) else "data")
            for f in db if rva in f.get("data", []) or rva in f.get("strings", [])], None


def cmd_imp(what):
    w = what.lower()
    return [(f, ", ".join(m[:4])) for f in db
            for m in [[i for i in f.get("imps", []) if i and w in i.lower()]] if m], None


def cmd_mod(what):
    w = what.lower()
    for f in sorted(db, key=lambda f: f["begin"]):
        if w in str(f.get("module")).lower():
            print(one_line(f))
    sys.exit(0)


def cmd_rng(what):
    lo, hi = int(what, 16), int(argv[2], 16)
    return [(f, "") for f in db if lo <= f["begin"] < hi], None


RANKING_TSV = os.path.join(HERE, "modules_ranking.tsv")


def cmd_rank(what):
    """counterpart in the ranking build (same framework library) - both directions"""
    rows = []
    if os.path.exists(RANKING_TSV):
        for line in open(RANKING_TSV, encoding="utf-8").read().splitlines()[1:]:
            c = line.split("\t")
            if len(c) >= 8:
                rows.append(c)
    w = what.lower().replace("sub_", "")
    hit = [c for c in rows if w in (c[0].lower(), c[4].lower(), c[5].lower())]
    if not hit:
        print("no ranking counterpart recorded for %s" % what)
    for c in hit:
        print("this build sub_%s [%s]  <->  ranking sub_%s [%s] %s   similarity %s (%s), shape length %s" % (
            c[0], c[6], c[4], c[1], c[5], c[2], c[3], c[7]))
    if not hit:
        return
    mods = sorted(set(c[1] for c in hit))
    print("ranking reconstruction source / analysis for %s:" % ", ".join(mods))
    base = r"C:\serverside_re\ranking"
    for m in mods:
        stem = m.rsplit(".", 1)[0]
        for p in (r"RankingDaemon\src\BloodLib", r"RankingDaemon\src\DataReader", r"analysis"):
            d = os.path.join(base, p)
            if os.path.isdir(d):
                found = [x for x in os.listdir(d) if x.rsplit(".", 1)[0].lower() == stem.lower()
                         and x.lower().endswith((".cpp", ".h"))]
                for x in found:
                    print("   %s" % os.path.join(d, x))


COMMANDS = {"class": cmd_class, "vtbl": cmd_vtbl, "call": cmd_call, "str": cmd_str, "rstr": cmd_rstr,
            "data": cmd_data, "imp": cmd_imp, "mod": cmd_mod, "rng": cmd_rng, "rank": cmd_rank}

if cmd not in COMMANDS:
    print(__doc__)
    sys.exit(2)
if cmd in ("class", "vtbl", "mod", "rank"):
    COMMANDS[cmd](what)
    sys.exit(0)
hits, summary = COMMANDS[cmd](what)
if summary:
    print(summary)
for f, why in hits[:limit]:
    show(f, why)
if len(hits) > limit:
    print("  ... %d more" % (len(hits) - limit))
print("%d hits" % len(hits))
