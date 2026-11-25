#!/usr/bin/env python3
"""Build the function database of the unpacked image (analysis/functions.json).

  * Function table = the exception directory registered by the packer stub (the original
    .pdata bytes remain encrypted in memory). Chained RUNTIME_FUNCTION entries (code after
    noreturn calls, funclets) are merged into their root function.
  * Leaf functions (no unwind info) are discovered from direct call targets and code
    pointers stored in .rdata/.data (vtables, handler tables).
  * Per function: referenced string literals (exact literal starts), imports, callees,
    data references, pointers-to-function slots.
  * Names: this build's LogWrite(level, file, line, fmt, ...) carries NO __FUNCTION__ argument
    (the tag is baked into the format string), so few names can be harvested automatically.
    names.json (manual) and names_ranking.json (see align2.py) supply the rest.
  * Module attribution: see FuncDB.derive_names (explicit log file > alignment with the
    ranking reconstruction > position).

usage: python analyze.py [--disasm out.txt]
"""
import bisect
import collections
import json
import os
import re
import struct
import sys

import capstone
from capstone import x86

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pe_image import Image, HERE  # noqa: E402

TEXT_SEC = ".text"
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
md.detail = True

# ---- binary-specific regions (AchievementDaemon.exe 0.0.210.567) -------------------------------
# Derived from align2.py (ALIGNMENT_REPORT.txt / modules_ranking.tsv) and verified against the
# functions themselves.  RVAs are those of the unpacked image.
#
# CRT_LO: the CRT tail.  (Compiler-support COMDATs also appear interleaved with the datareader
#         library from 0x3CF50 on; those are attributed through the alignment, not this bound.)
CRT_LO = 0x4F320
# LITERAL_REGIONS: code that names its own source file in a plain string literal instead of the
# framework's LogWrite(level, file, line, fmt) convention.  Here: the datareader library.
LITERAL_REGIONS = [(0x3A330, 0x4F320)]
# FORCE_MODULE: functions that never log their own file name (verified by hand)
FORCE_MODULE = [(0x01B30, 0x01D00, "LogNetwork.cpp"),      # references source\LogNetwork.cpp only
                (0x254F0, 0x25690, "LogNetwork.cpp")]


def decode(img, start, end):
    """Linear sweep [start,end) that is aware of int3 padding and switch jump tables.
    Yields ("insn", insn, None) | ("table", addr, nbytes) | ("byte", addr, 1)."""
    a = start
    while a < end:
        if img.data[a] == 0xCC:
            while a < end and img.data[a] == 0xCC:
                a += 1
            if a >= end:
                break
        cnt_rel = 0
        while a + (cnt_rel + 1) * 4 <= end:
            d = struct.unpack_from("<i", img.data, a + cnt_rel * 4)[0]
            if d != 0 and start <= a + d < end:
                cnt_rel += 1
            else:
                break
        cnt_abs = 0
        while a + (cnt_abs + 1) * 4 <= end:
            d = struct.unpack_from("<I", img.data, a + cnt_abs * 4)[0]
            if start <= d < end:
                cnt_abs += 1
            else:
                break
        if max(cnt_rel, cnt_abs) >= 2:
            cnt = max(cnt_rel, cnt_abs)
            yield ("table", a, cnt * 4)
            a += cnt * 4
            continue
        insn = next(md.disasm(img.data[a:end], a, count=1), None)
        if insn is None:
            yield ("byte", a, 1)
            a += 1
            continue
        yield ("insn", insn, None)
        a += insn.size


class FuncDB:
    def __init__(self, img, prefix="", out_dir=None):
        self.img = img
        self.prefix = prefix
        self.out_dir = out_dir or (HERE if not prefix else os.path.join(HERE, "dll"))
        os.makedirs(self.out_dir, exist_ok=True)
        t = [s for s in img.sections if s[0] == TEXT_SEC][0]
        self.text_lo, self.text_hi = t[1], t[1] + t[2]
        self.funcs = []
        self.names = {}
        self._build_table()
        self._sweep()
        self._add_extra_leafs()
        self.derive_names()
        self._load_names()
        if not img.is_dump:      # ordinary PE: the export table gives trustworthy names
            for s in getattr(img.pe, "DIRECTORY_ENTRY_EXPORT", []).symbols:
                self.names[s.address] = s.name.decode("latin1") if s.name else "ordinal_%d" % s.ordinal

    NAME_RE = re.compile(r"^[A-Za-z_~?][\w~?:.<>*/=&+\-!]{2,119}$")
    FILE_RE = re.compile(r"([A-Za-z0-9_\-\.]+\.(?:cpp|h|hpp|inl))$", re.I)

    def _log_site(self, f, regs, target):
        """At a call: recognise the diagnostics calling conventions and note the __FILE__ literal.
             LogWrite(level, file, line, fmt, ...)  -> file in rdx, a literal format in r9
             assert / crash reporters(file, line, ...) -> file in rcx, a small int in rdx"""
        def litfile(r):
            v = regs.get(r)
            if v and v[0] == "lit":
                m = self.FILE_RE.search(v[1].replace("/", "\\").split("\\")[-1])
                if m and m.group(1).lower().endswith(".cpp"):
                    return m.group(1)
            return None

        rdx = litfile("rdx")
        r9 = regs.get("r9")
        if rdx is not None and r9 and r9[0] == "lit":
            f["logfiles"].append(rdx)
            return
        rcx = litfile("rcx")
        rdxv = regs.get("rdx")
        if rcx is not None and rdxv and rdxv[0] == "int" and rdxv[1] < 100000:
            f["logfiles"].append(rcx)
            return
        # allocation with the source position:  operator new(size, __FILE__, __LINE__)
        #   -> edx = size, r8 = file, r9 = line, call through the memory manager's vtable
        r8 = litfile("r8")
        r9v = regs.get("r9")
        if r8 is not None and r9v and r9v[0] == "int" and 0 < r9v[1] < 100000:
            f["logfiles"].append(r8)

    def derive_names(self):
        """Function names from the logging macro (the __FUNCTION__ literal is its 6th argument)
        and module (= source file) attribution from the __FILE__ literals."""
        named = 0
        for f in self.funcs:
            nm = None
            for c in f.get("name_cand", []):
                if " " not in c and "%" not in c and self.NAME_RE.match(c):
                    nm = c
                    break
            f["name"] = nm
            files = []
            for t in f["strings"]:
                s = self.img.str_at(t)
                if not s:
                    continue
                m = re.search(r"([A-Za-z0-9_\-\.]+\.(?:cpp|h|hpp|inl))$", s[1])
                if m:
                    files.append(m.group(1))
            f["files"] = files
            named += nm is not None
        # ---- module (= source file) attribution --------------------------------------------------
        # Precedence:  explicit > literals > aligned > region > pending (position)
        #   explicit : the function logs/asserts with its own __FILE__ literal (LogWrite convention)
        #   literals : inside LITERAL_REGIONS and references a .cpp literal (datareader convention)
        #   aligned  : its counterpart in RankingDaemon.exe - the same framework library - names
        #              the module (modules_ranking.tsv, written by align2.py)
        #   region   : CRT tail / FORCE_MODULE
        #   pending  : nearest PREVIOUS anchor (the linker lays object files out contiguously)
        aligned = self._load_aligned()
        for f in self.funcs:
            cpps = f.get("logfiles") or []
            src = "explicit" if cpps else None
            if not cpps:
                refd = [x for x in f["files"] if x.endswith(".cpp")]
                if refd and any(lo <= f["begin"] < hi for lo, hi in LITERAL_REGIONS):
                    cpps, src = refd, "literals"
            f["module"] = max(set(cpps), key=cpps.count) if cpps else None
            f["_module_src"] = src
        for f in self.funcs:
            if f["module"] is not None:
                continue
            b = f["begin"]
            mod, src = None, None
            if b >= CRT_LO:
                mod, src = "CRT.cpp", "region"
            else:
                for lo, hi, m in FORCE_MODULE:      # hand-verified: beats the automatic alignment
                    if lo <= b < hi:
                        mod, src = m, "forced"
                        break
                if mod is None and b in aligned:
                    mod, src = aligned[b], "aligned"
            if mod is None:
                f["_module_src"] = "pending"
            else:
                f["module"], f["_module_src"] = mod, src
        cur = None
        for f in self.funcs:
            if f.get("_module_src") == "pending":
                f["module"] = cur or "?"
            if f["_module_src"] in ("explicit", "literals", "aligned", "forced", "region", "pending"):
                cur = f["module"]
        # smoothing: a function with no evidence of its own that sits between two functions of
        # the same other module belongs to that neighbour's object file
        for _ in range(3):
            fs = self.funcs
            for i in range(1, len(fs) - 1):
                a, b, c = fs[i - 1], fs[i], fs[i + 1]
                if a["module"] == c["module"] and b["module"] != a["module"] and \
                        b.get("_module_src") in ("pending", "region") and not b.get("name"):
                    b["module"], b["_module_src"] = a["module"], "smoothed"
        for f in self.funcs:
            if f["module"] is None:
                f["module"] = "?"
            f["module_src"] = f.get("_module_src")
            f.pop("_module_src", None)
        # unique names: same literal used by several functions -> suffix #2, #3...
        seen = collections.Counter(f["name"] for f in self.funcs if f["name"])
        cnt = collections.Counter()
        for f in self.funcs:
            if f["name"]:
                cnt[f["name"]] += 1
                if seen[f["name"]] > 1:
                    f["name"] = "%s#%d" % (f["name"], cnt[f["name"]])
        self.named_count = named

    # ---- alignment with the ranking reconstruction ---------------------------------------------------
    # Modules that are APPLICATION code of the ranking daemon. A shape match to one of them says
    # nothing about which source file a function of THIS daemon belongs to, so they are ignored.
    # Everything else in ranking's module list is framework / library code shared by both builds.
    RANKING_SHARED_MODULES = frozenset("""
        FragmentPacket.cpp DataReaderLib_StlMemory.h PacketUtil.h PacketUtil.cpp Timer.cpp
        AutoKeyTable.cpp AssociativeTable.cpp Crypto.cpp RefCntObject.cpp AlertSender.cpp Log.cpp
        Packet.cpp CrashHandler.cpp Db.cpp UpdatePerfCounter.cpp Daemon.cpp Memory.cpp LogMedia.cpp
        LogFile.cpp Network.cpp PacketBufferHandler.cpp Channel.cpp Channel.h DaemonConfig.cpp
        Thread.cpp PacketBuffer.cpp LogBuffer.cpp DelayedRelease.cpp Session.cpp Connection.cpp
        PipeConsole.cpp WindowConsole.cpp WinServiceConsole.cpp SessionBuffer.cpp Port.cpp
        IoWorkerThread.cpp MemoryManager.h MemoryManager.cpp Listener.cpp ElReaderImpl.cpp
        DataReader.cpp DataReaderImpl.cpp AliasImpl.cpp QuestTableImpl.cpp BinaryDataFile.cpp CRT.cpp
    """.split())
    ALIGNED_MIN_SIM = 0.60        # below this the counterpart is too different to trust
    ALIGNED_MIN_SIM_APP = 0.75    # inside the application span a weak match is more likely a
                                  # look-alike app function than shared framework code
    APP_SPAN = (0x011D0, 0x1D1D0) # where the daemon's own code is linked (framework code is
                                  # interleaved: FragmentPacket, AlertSender, Log, LogNetwork, COMDATs)
    ALIGNED_MIN_SHAPE = 6         # tiny stubs (AddRef/Release...) all share one shape: no evidence

    def _load_aligned(self):
        p = os.path.join(HERE, "modules_ranking.tsv")
        out = {}
        if not os.path.exists(p):
            return out
        for line in open(p, encoding="utf-8").read().splitlines()[1:]:
            c = line.split("\t")
            if len(c) < 8:
                continue
            rva, mod, s = int(c[0], 16), c[1], float(c[2])
            need = self.ALIGNED_MIN_SIM_APP if self.APP_SPAN[0] <= rva < self.APP_SPAN[1] else self.ALIGNED_MIN_SIM
            if mod in self.RANKING_SHARED_MODULES and s >= need and int(c[7]) >= self.ALIGNED_MIN_SHAPE:
                out[rva] = mod
        return out

    # ---- table -----------------------------------------------------------------------------------
    def _unwind_root(self, b, e, u, depth=0):
        """Follow UNW_FLAG_CHAININFO to the root function; returns (rb, re)."""
        while depth < 16:
            if u + 4 >= len(self.img.data):
                break
            try:
                flags = self.img.data[u] >> 3          # UNW_FLAG_EHANDLER=1 UHANDLER=2 CHAININFO=4
                n_codes = self.img.data[u + 2]
            except IndexError:
                break
            if flags & 0x4 == 0:
                break                                 # not chained: this is the root
            off = u + 4 + ((n_codes + 1) & ~1) * 2
            if off + 12 > len(self.img.data):
                break
            pb, pe, pu = struct.unpack_from("<III", self.img.data, off)
            if pb == 0 or (pb, pe) == (b, e):
                break
            b, e, u = pb, pe, pu
            depth += 1
        return b, e

    def _build_table(self):
        img = self.img
        d3 = img.pe.OPTIONAL_HEADER.DATA_DIRECTORY[3]
        ents = []
        for i in range(d3.Size // 12):
            b, e, u = struct.unpack_from("<III", img.data, d3.VirtualAddress + i * 12)
            if self.text_lo <= b < e <= self.text_hi:
                ents.append((b, e, u))
        groups = collections.OrderedDict()
        for b, e, u in ents:
            rb, _re = self._unwind_root(b, e, u)
            groups.setdefault(rb, []).append((b, e, u))
        for rb, members in groups.items():
            end = max(e for b, e, u in members)
            f = {"begin": rb, "end": end, "leaf": False, "fragments": len(members),
                 "strings": [], "imps": [], "calls": [], "data": [], "codeptr": [],
                 "other": [], "bad": 0, "tables": 0}
            self.funcs.append(f)
        self.funcs.sort(key=lambda f: f["begin"])
        # sanity: overlapping functions
        for a, b in zip(self.funcs, self.funcs[1:]):
            if a["end"] > b["begin"]:
                a["end"] = b["begin"]

    def _sweep_one(self, f):
        img = self.img
        b, e = f["begin"], f["end"]
        regs = {}       # 64-bit register -> ("lit", text) | ("int", value) currently held
        f["name_cand"] = []
        f["tag_cand"] = []
        f["lines"] = []
        f["logfiles"] = []

        def r64(insn, op):
            n = insn.reg_name(op.reg)
            fam = {"al": "rax", "ax": "rax", "eax": "rax", "cl": "rcx", "cx": "rcx", "ecx": "rcx",
                   "dl": "rdx", "dx": "rdx", "edx": "rdx", "bl": "rbx", "bx": "rbx", "ebx": "rbx",
                   "sil": "rsi", "si": "rsi", "esi": "rsi", "dil": "rdi", "di": "rdi", "edi": "rdi",
                   "bpl": "rbp", "bp": "rbp", "ebp": "rbp", "spl": "rsp", "sp": "rsp", "esp": "rsp"}
            for i in range(8, 16):
                for suf in ("b", "w", "d"):
                    fam["r%d%s" % (i, suf)] = "r%d" % i
            return fam.get(n, n)

        for kind, a, extra in decode(img, b, e):
            if kind != "insn":
                if kind == "byte":
                    f["bad"] += 1
                else:
                    f["tables"] += 1
                continue
            insn = a
            ops = insn.operands
            m = insn.mnemonic
            if (m == "call" or m.startswith("j")) and ops and ops[0].type == x86.X86_OP_IMM:
                if m == "call":
                    f["calls"].append(ops[0].imm)
                    self._log_site(f, regs, ops[0].imm)
                    for r in ("rax", "rcx", "rdx", "r8", "r9", "r10", "r11"):
                        regs.pop(r, None)
                continue
            if m == "call":
                self._log_site(f, regs, None)
                for r in ("rax", "rcx", "rdx", "r8", "r9", "r10", "r11"):
                    regs.pop(r, None)
            # literal tracking
            if m == "lea" and len(ops) == 2 and ops[0].type == x86.X86_OP_REG and \
                    ops[1].type == x86.X86_OP_MEM and ops[1].mem.base == x86.X86_REG_RIP:
                t = insn.address + insn.size + ops[1].mem.disp
                s = img.str_at(t) if img.sec_of(t) in (".rdata", ".data") else None
                if s is not None:
                    regs[r64(insn, ops[0])] = ("lit", s[1])
                else:
                    regs.pop(r64(insn, ops[0]), None)
            elif m == "xor" and len(ops) == 2 and ops[0].type == x86.X86_OP_REG and ops[1].type == x86.X86_OP_REG and \
                    r64(insn, ops[0]) == r64(insn, ops[1]):
                regs[r64(insn, ops[0])] = ("int", 0)
            elif m == "mov" and len(ops) == 2 and ops[0].type == x86.X86_OP_REG and ops[1].type == x86.X86_OP_IMM:
                regs[r64(insn, ops[0])] = ("int", ops[1].imm)
            elif m == "lea" and len(ops) == 2 and ops[0].type == x86.X86_OP_REG and ops[1].type == x86.X86_OP_MEM and \
                    ops[1].mem.index == 0:
                bv = regs.get(insn.reg_name(ops[1].mem.base))
                if bv and bv[0] == "int":
                    regs[r64(insn, ops[0])] = ("int", bv[1] + ops[1].mem.disp)
                else:
                    regs.pop(r64(insn, ops[0]), None)
            elif m == "mov" and len(ops) == 2 and ops[0].type == x86.X86_OP_REG and ops[1].type == x86.X86_OP_REG:
                src = r64(insn, ops[1])
                dst = r64(insn, ops[0])
                if src in regs:
                    regs[dst] = regs[src]
                else:
                    regs.pop(dst, None)
            elif m == "mov" and len(ops) == 2 and ops[0].type == x86.X86_OP_MEM and ops[1].type == x86.X86_OP_REG and \
                    ops[0].mem.base == x86.X86_REG_RSP and ops[0].mem.index == 0:
                v = regs.get(r64(insn, ops[1]))
                if v is not None and v[0] == "lit":
                    lit = v[1]
                    if ops[0].mem.disp == 0x28 and lit not in f["name_cand"]:
                        f["name_cand"].append(lit)
                    elif ops[0].mem.disp == 0x20 and lit not in f["tag_cand"]:
                        f["tag_cand"].append(lit)
            elif ops and ops[0].type == x86.X86_OP_REG and m not in ("cmp", "test", "push"):
                regs.pop(r64(insn, ops[0]), None)
            for op in ops:
                if op.type == x86.X86_OP_MEM and op.mem.base == x86.X86_REG_RIP:
                    t = insn.address + insn.size + op.mem.disp
                    self._classify(f, t, m == "lea")
                elif op.type == x86.X86_OP_IMM and op.size == 64:
                    t = op.imm
                    if self.text_lo <= t < self.text_hi:
                        f["codeptr"].append(t)

    def _classify(self, f, t, address_taken=True):
        img = self.img
        if t in img.iat or t in img.ptr_imports:
            f["imps"].append(t)
        elif self.text_lo <= t < self.text_hi:
            f["codeptr"].append(t)
        elif img.sec_of(t) in (".rdata", ".data", ".tls"):
            # only `lea reg,[rip+X]` takes the address of a string literal; `mov reg,[rip+X]`
            # loads the VALUE of a global (pointer, flag, counter) - that is data, not text
            if address_taken and img.str_at(t) is not None:
                f["strings"].append(t)
            else:
                f["data"].append(t)
        else:
            f["other"].append(t)

    def _sweep(self):
        call_targets = set()
        codeptr = set()
        for f in self.funcs:
            self._sweep_one(f)
            call_targets.update(t for t in f["calls"])
            codeptr.update(f["codeptr"])
        # code pointers stored in data (.rdata/.data): vtables, handler tables
        self.dataptr_slots = collections.defaultdict(list)
        for secname, sva, svsize, ch in self.img.sections:
            if secname not in (".rdata", ".data"):
                continue
            for r in range((sva + 7) & ~7, sva + svsize - 7, 8):
                q = self.img.u64(r)
                if self.text_lo <= q < self.text_hi:
                    self.dataptr_slots[q].append(r)
        starts = [f["begin"] for f in self.funcs]
        leaf = []
        for t in sorted(call_targets | codeptr | set(self.dataptr_slots)):
            if self.text_lo <= t < self.text_hi:
                i = bisect.bisect_right(starts, t) - 1
                if i < 0 or not (self.funcs[i]["begin"] <= t < self.funcs[i]["end"]):
                    leaf.append(t)
        allb = sorted(set(starts) | set(leaf))
        by = {f["begin"]: f for f in self.funcs}
        for t in leaf:
            i = bisect.bisect_right(allb, t)
            e = allb[i] if i < len(allb) else self.text_hi
            f = {"begin": t, "end": e, "leaf": True, "fragments": 1, "strings": [], "imps": [],
                 "calls": [], "data": [], "codeptr": [], "other": [], "bad": 0, "tables": 0}
            self._sweep_one(f)
            # trim: leaf ends at the first ret / indirect jmp followed by int3 padding
            for kind, a, extra in decode(self.img, t, e):
                if kind != "insn":
                    continue
                indirect = a.mnemonic == "jmp" and not (a.operands and a.operands[0].type == x86.X86_OP_IMM)
                if a.mnemonic == "ret" or indirect:
                    nxt = a.address + a.size
                    if nxt < e and self.img.data[nxt] == 0xCC:
                        f["end"] = nxt
                        break
            by[t] = f
            self.funcs.append(f)
        self.funcs.sort(key=lambda f: f["begin"])
        self.by_begin = {f["begin"]: f for f in self.funcs}
        for f in self.funcs:
            for k in ("strings", "imps", "calls", "data", "codeptr", "other"):
                f[k] = list(collections.OrderedDict.fromkeys(f[k]))
        self._starts = [f["begin"] for f in self.funcs]

    def _add_extra_leafs(self):
        """Functions that only Ghidra found (out-of-line copies of inline accessors, COMDAT stubs,
        CRT thunks: never called directly and not stored in any pointer table).  Their RVAs come
        from the 'unknown' module of the previous decompiler export (extra_leafs.txt), so that the
        next export can give them a module and a name.  Each ends at the next function start."""
        p = os.path.join(HERE, ((self.prefix + "_") if self.prefix else "") + "extra_leafs.txt")
        if not os.path.exists(p):
            return
        self._starts = [f["begin"] for f in self.funcs]
        cands = []
        for line in open(p, encoding="utf-8"):
            line = line.split("#")[0].strip()
            if not line:
                continue
            t = int(line, 16)
            if not (self.text_lo <= t < self.text_hi):
                continue
            f0 = self.func_at(t)
            if f0 is not None and not f0.get("extra"):
                continue               # starts inside a real function: not a function start
            cands.append(t)
        cands = sorted(set(cands))
        orig_starts = [f["begin"] for f in self.funcs]
        for idx, t in enumerate(cands):
            # ends at the next function start - original or extra (a stub range may nest stubs)
            i = bisect.bisect_right(orig_starts, t)
            e = min(cands[idx + 1] if idx + 1 < len(cands) else self.text_hi,
                    orig_starts[i] if i < len(orig_starts) else self.text_hi)
            if e <= t:
                continue
            f = {"begin": t, "end": e, "leaf": True, "fragments": 1, "strings": [], "imps": [],
                 "calls": [], "data": [], "codeptr": [], "other": [], "bad": 0, "tables": 0, "extra": True}
            self._sweep_one(f)
            for kind, a, extra in decode(self.img, t, e):      # trim at ret / indirect jmp + int3
                if kind != "insn":
                    continue
                indirect = a.mnemonic == "jmp" and not (a.operands and a.operands[0].type == x86.X86_OP_IMM)
                if a.mnemonic == "ret" or indirect:
                    nxt = a.address + a.size
                    if nxt < e and self.img.data[nxt] == 0xCC:
                        f["end"] = nxt
                        break
            self.funcs.append(f)
        self.funcs.sort(key=lambda f: f["begin"])
        self.by_begin = {f["begin"]: f for f in self.funcs}
        for f in self.funcs:
            for k in ("strings", "imps", "calls", "data", "codeptr", "other"):
                f[k] = list(collections.OrderedDict.fromkeys(f[k]))
        self._starts = [f["begin"] for f in self.funcs]

    def func_at(self, rva):
        i = bisect.bisect_right(self._starts, rva) - 1
        if i >= 0:
            f = self.funcs[i]
            if f["begin"] <= rva < f["end"]:
                return f
        return None

    def _load_names(self):
        """names_ranking.json (transferred by align2.py) then names_manual.json (hand-verified):
        manual names win over both the transferred and the automatically harvested ones."""
        pre = (self.prefix + "_") if self.prefix else ""
        merged = {}
        for fn in ("names_ranking.json", "names_manual.json"):
            p = os.path.join(HERE, pre + fn)
            if os.path.exists(p):
                merged.update({int(k, 16): v for k, v in json.load(open(p, encoding="utf-8")).items()})
        self.names = {}
        for f in self.funcs:
            if f["begin"] in merged:
                self.names[f["begin"]] = merged[f["begin"]]
            elif f.get("name"):
                self.names[f["begin"]] = f["name"]

    def _out(self, name):
        return os.path.join(self.out_dir, ((self.prefix + "_") if self.prefix else "") + name)

    def name(self, rva):
        if rva in self.names:
            return self.names[rva]
        return "sub_%05X" % rva

    def describe(self, rva):
        if self.text_lo <= rva < self.text_hi:
            return self.name(rva)
        return self.img.describe(rva)

    def save(self):
        out = []
        for f in self.funcs:
            rec = dict(f)
            rec["size"] = f["end"] - f["begin"]
            rec["strings"] = [[t, self.img.str_at(t)] for t in f["strings"]]
            rec["imps"] = [self.img.iat.get(t) or self.img.ptr_imports.get(t) for t in f["imps"]]
            rec["other"] = [[t, self.img.sec_of(t) or "?"] for t in f["other"]]
            rec["dataptr_slots"] = self.dataptr_slots.get(f["begin"], [])
            rec["name"] = self.names.get(f["begin"])
            out.append(rec)
        json.dump({"base": self.img.base, "text": [self.text_lo, self.text_hi], "funcs": out},
                  open(self._out("functions.json"), "w", encoding="utf-8"), ensure_ascii=False)
        # module index
        mods = collections.OrderedDict()
        for f in self.funcs:
            mods.setdefault(f.get("module", "?"), []).append("%05X" % f["begin"])
        with open(self._out("modules.txt"), "w", encoding="utf-8") as fh:
            for m, lst in mods.items():
                n = sum(1 for b in lst if self.names.get(int(b, 16)))
                fh.write("%-34s funcs=%4d named=%3d  %s .. %s\n" % (m, len(lst), n, lst[0], lst[-1]))
        # function table for Ghidra: hex rva <TAB> module <TAB> name
        with open(self._out("functions.tsv"), "w", encoding="utf-8") as fh:
            for f in self.funcs:
                fh.write("%05X\t%s\t%s\n" % (f["begin"], f.get("module", "?"), self.names.get(f["begin"], "-")))
        return out


def write_xrefs(db, path):
    img = db.img
    with open(path, "w", encoding="utf-8") as f:
        for r in db.funcs:
            f.write("=== %s  (sub_%05X size %d%s)\n" % (db.name(r["begin"]), r["begin"], r["end"] - r["begin"],
                                                   ", leaf" if r["leaf"] else ""))
            for t in r["strings"]:
                s = (img.str_at(t) or ("", ""))[1].replace("\n", "\\n")
                f.write("    str   %s\n" % (s if len(s) < 600 else s[:600] + "..."))
            for s in r["data"]:
                f.write("    data  %s\n" % img.describe(s))
            for s in r["other"]:
                f.write("    EXT   rva_%08X (%s)\n" % (s, img.sec_of(s)))
            for t in r["imps"]:
                f.write("    imp   %s\n" % (img.iat.get(t) or img.ptr_imports.get(t)))
            f.write("    calls " + " ".join(db.name(t) for t in r["calls"]) + "\n")
            if r.get("dataptr_slots"):
                f.write("    ptr-slots " + " ".join("rdata_%05X" % s for s in r["dataptr_slots"][:8]) + "\n")


def write_disasm(db, path):
    img = db.img
    with open(path, "w", encoding="utf-8") as f:
        for r in db.funcs:
            b, e = r["begin"], r["end"]
            f.write("\n; ======== %s  (sub_%05X) size=%d%s ========================================\n" % (
                db.name(b), b, e - b, " leaf" if r["leaf"] else ""))
            if r.get("dataptr_slots"):
                f.write("; ptr slots: " + " ".join("%s(%s)" % (img.describe(s), img.describe(s - 8)) for s in r["dataptr_slots"][:12]) + "\n")
            for kind, a, extra in decode(img, b, e):
                if kind == "table":
                    f.write("  %05X   dd " % a + ", ".join("%08X" % img.u32(a + k * 4) for k in range(extra // 4)) + "\n")
                    continue
                if kind == "byte":
                    f.write("  %05X   db %02X\n" % (a, img.data[a]))
                    continue
                insn = a
                notes = []
                ops = insn.operands
                if (insn.mnemonic in ("call", "jmp")) and ops and ops[0].type == x86.X86_OP_IMM:
                    t = ops[0].imm
                    if not (b <= t < e):
                        notes.append(db.name(t))
                for op in ops:
                    if op.type == x86.X86_OP_MEM and op.mem.base == x86.X86_REG_RIP:
                        t = insn.address + insn.size + op.mem.disp
                        if t not in img.iat and t not in img.ptr_imports and img.sec_of(t) in (".rdata", ".data"):
                            # also show what the slot points at (vtable entry / pointer table)
                            q = img.u64(t)
                            extra_note = ""
                            if db.text_lo <= q < db.text_hi:
                                extra_note = " -> " + db.name(q)
                            notes.append(img.describe(t) + extra_note)
                        else:
                            notes.append(db.describe(t))
                f.write("  %05X   %-8s %-46s%s\n" % (insn.address, insn.mnemonic, insn.op_str,
                                                      ("   ; " + " | ".join(notes)) if notes else ""))


if __name__ == "__main__":
    # default: the dumped RankingDaemon image.   --file <pe> --prefix <name>: any PE (the DLLs)
    file = sys.argv[sys.argv.index("--file") + 1] if "--file" in sys.argv else None
    prefix = sys.argv[sys.argv.index("--prefix") + 1] if "--prefix" in sys.argv else ""
    img = Image(file=file)
    db = FuncDB(img, prefix=prefix)
    out = db.save()
    write_xrefs(db, db._out("xrefs.txt"))
    frag = sum(1 for r in out if r.get("fragments", 1) > 1)
    print("functions: %d  (leaf %d, multi-fragment %d, named %d)  code bytes: %d" % (
        len(out), sum(1 for r in out if r["leaf"]), frag, db.named_count, sum(r["size"] for r in out)))
    bad = [(r["begin"], r["bad"]) for r in out if r["bad"]]
    print("functions with undecodable bytes:", [("sub_%05X" % b, n) for b, n in bad])
    oth = collections.Counter(t for r in out for t, s in r["other"])
    print("refs outside text/rdata/data:", ["%08X(%s)" % (t, img.sec_of(t)) for t in sorted(oth)][:20])
    if "--disasm" in sys.argv:
        write_disasm(db, sys.argv[sys.argv.index("--disasm") + 1])
        print("wrote disassembly")
    print("wrote functions.json, xrefs.txt")
