#!/usr/bin/env python3
"""Classify the string literals of the unpacked image -> strings_survey.txt

Categories: SQL text, stored-procedure names, data/config file names, DLL names, log tags
("[tag], ..." - the tag is baked into every format string in this build), packet field format
strings, pipes / services / registry, URLs, class names (RTTI), source file names.
"""
import collections
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
src = os.path.join(HERE, "strings_with_rva.txt")
out = os.path.join(HERE, "strings_survey.txt")

rows = []
for line in open(src, encoding="utf-8", errors="replace"):
    if line.startswith(";"):
        continue
    m = re.match(r"0x([0-9A-Fa-f]+)\s+(\S+)\s+([AW])\s+(.*)", line.rstrip("\n"))
    if m:
        rows.append((int(m.group(1), 16), m.group(2), m.group(3), m.group(4)))

def is_format(s):
    """a packet field format string of the framework's field engine ( PacketBuffer.cpp )"""
    if not (2 <= len(s) <= 90) or s != s.strip() or " " in s.strip():
        return False
    if not re.fullmatch(r"[A-Za-z0-9;:\[\]]+", s):
        return False
    if ";" in s and re.fullmatch(r"[A-Za-z0-9]+;", s):
        return True                      # repeat blocks: "hiCihihqqqCihqqhQ;;"
    return re.fullmatch(r"[chqibsoKUEdCf]{2,40}", s) is not None and any(c in s for c in "hiqdbs")


CATS = collections.OrderedDict([
    ("SQL", lambda s: re.search(r"\b(select|insert|update|delete|exec|execute|create|call|from\s+\w+\s+where|order by|set\s+\w+\s*=)\b", s, re.I)),
    ("PROC", lambda s: re.fullmatch(r"\{?\s*(call\s+)?(u?msp?_|usp_|umsp_)\w+", s, re.I) or re.fullmatch(r"(u?msp|usp|umsp|sp)_\w+", s, re.I)),
    ("DATAFILE", lambda s: re.fullmatch(r"[\w\-.\\ ()]+\.(xml|dat|bin|txt|csv|key|tbl|lua)", s, re.I)),
    ("DLL", lambda s: re.fullmatch(r"[\w\-.\\]+\.(dll|exe|manifest|man)", s, re.I)),
    ("LOGTAG", lambda s: s.startswith("[") and "], " in s[:60]),
    ("FORMAT", is_format),
    ("PIPE_SVC_REG", lambda s: re.search(r"\\\\\.\\pipe\\|CurrentControlSet|HKEY_|SYSTEM\\|SERVICE_", s)),
    ("URL", lambda s: re.search(r"\w+://|www\.", s)),
    ("SOURCE", lambda s: re.search(r"\.(cpp|h|inl)$", s)),
    ("RTTI", lambda s: re.fullmatch(r"\.\?[A-Za-z0-9_?$@<>]+@\w+@{2}\w+|\.\?AV[\w@?$]+@@|\.\?AU[\w@?$]+@@", s)),
])
tag_re = re.compile(r"^\[([^\]]+)\],\s*(.*)$")

survey = collections.OrderedDict((k, []) for k in CATS)
tags = collections.Counter()
tag_examples = collections.OrderedDict()
for rva, sec, kind, s in rows:
    for cat, pred in CATS.items():
        try:
            ok = pred(s)
        except re.error:
            ok = False
        if ok:
            survey[cat].append((rva, sec, kind, s))
            break
    m = tag_re.match(s)
    if m:
        tags[m.group(1)] += 1
        tag_examples.setdefault(m.group(1), []).append((rva, m.group(2)))

with open(out, "w", encoding="utf-8") as fh:
    fh.write("AchievementDaemon.exe 0.0.210.567 - string survey (%d strings in the image)\n" % len(rows))
    fh.write("\n#### LOG TAGS (tag baked into the format string; count, then every message) ####\n")
    for tag, n in tags.most_common():
        fh.write("\n[%s]  x%d\n" % (tag, n))
        for rva, msg in tag_examples[tag]:
            fh.write("    %06X  %s\n" % (rva, msg.replace("\n", "\\n")))
    for cat, lst in survey.items():
        fh.write("\n#### %s (%d) ####\n" % (cat, len(lst)))
        for rva, sec, kind, s in lst:
            fh.write("    %06X %-7s %s %s\n" % (rva, sec, kind, s.replace("\n", "\\n")[:400]))

print("strings: %d -> %s" % (len(rows), out))
print("log tags: %d" % len(tags))
for tag, n in tags.most_common():
    print("   %-28s x%d" % (tag, n))
for cat, lst in survey.items():
    print("   %-14s %d" % (cat, len(lst)))
