# AGENT BRIEF - reverse engineering of Blade & Soul `AchievementDaemon.exe`

You are helping to reconstruct, in clean C++, a server program of which only the binary exists.
Your job in this session is ANALYSIS ONLY: read the decompiled / disassembled code you are
pointed to and write a precise technical report. A later step writes the C++ FROM YOUR REPORT, so
anything you omit or get wrong becomes a bug that is hard to find later. Precision beats prose.

## 0. Ground rules (hard)

* `D:\service\` is a LIVE production installation. The original process (AchievementDaemon.exe,
  PID 23812) must not be disturbed. NEVER run, stop, restart, install or reconfigure anything
  there, never write to `D:\`, never open a network connection to ports 22200 / 32200, never
  connect to the database. You only READ files under `D:\service\` (configs, data xml, logs).
* Write only (a) the ONE report file you were assigned and (b) the names file you were assigned,
  both under `C:\serverside_re\achievement\analysis\`. Scratch files are allowed only with
  your area name as prefix, in the same directory. Do not edit tools or other reports.
  Do not create, build or run any program. Do not write anywhere else (in particular not to
  `C:\WINDOWS`).
* Use absolute paths. All tools are run from `C:\serverside_re\achievement\analysis`
  (do `Set-Location C:\serverside_re\achievement\analysis` first) with python 3.11.
  Set `$env:PYTHONIOENCODING='utf-8'` in every PowerShell command that runs python.
* PowerShell here has no heredocs, no `&&`, no `sed`/`grep`/`head`/`tail` (use `Select-Object`,
  `Select-String`, or the tools below). Prefer the tools / the `read` tool over shell one-liners.
  Keep command output small: never print a whole file or a whole directory tree.
* Never invent. If you cannot determine something, write `UNVERIFIED: <what and why>`.

## 1. The program

`D:\service\AchievementDaemon\bin\AchievementDaemon.exe` - NCSoft "Blade & Soul Achievement
Daemon", FileVersion 0.0.210.567, x64, VS2010 toolset (imports MSVCR100.dll / MSVCP100.dll),
IOCP TCP server + ODBC / SQL Server storage, runs as a console program or a Windows service.
It is built on NCSoft's in-house server framework ("BloodLib", part of "PlatformBinary
0.0.210") and links the "datareader" library of PlatformBinary statically. This is the Garena
branch build: the assert strings carry the build paths
`e:\dailybuild01\achievementdaemon-garena-0.0.210\depot\branch\210grn\program\server\`
(the daemon's own code; `__FILE__` there is relative: `AchievementDaemon.cpp`,
`data\DataManager.cpp`, `source\Network.cpp`, `..\Packet\FragmentPacket.cpp`) and
`...\program\server\bloodlib\include\*.h` (framework headers) and
`e:\dailybuild01\platformbinary-garena-0.0.210\depot\branch\210grn\program\library\datareader\src\`
(datareader library: `src\ElReaderImpl.cpp`, ...).

What it does (working model - confirm or correct it in your report): game servers ("clusters")
connect and send achievement events (kill npc, complete quest, equip item, level up, ...); the
daemon keeps per-character state in memory (`Pc` objects: counter "registers" + completed
achievements), evaluates the conditions defined in XML data tables, hands out step rewards, and
persists to `AchievementDB` through stored procedures. A management channel accepts
debug / administrative requests.

The binary is packed (`.bns0/.bns1`). Everything refers to the UNPACKED image:
`analysis\AchievementDaemon.unpacked.exe`, ImageBase `0x140000000`, `.text` = RVA
`0x1000..0x519AC`. **All addresses in the material are RVAs of this image** (written `sub_05F10`).

## 2. Where the material is (everything under `C:\serverside_re\achievement\analysis\`)

* `decomp\<module>.c` - Ghidra pseudo-C of every function, grouped by ORIGINAL SOURCE FILE
  (`AchievementSessionHandler.cpp.c`, `Port.cpp.c`, `Log.cpp.c`, ...). This is your main input.
  `decomp\unknown.c` holds `Unwind_*` entries = compiler-generated exception cleanup funclets
  (which destructors run while unwinding), not source functions.
* `disasm_annotated.txt` - full annotated assembly of every function.
* `functions.tsv` - `rva <TAB> module <TAB> name-or-dash` for all 1,188 functions.
  `functions.json` - per function: strings, imports, callees, data refs, module + how the module
  was attributed (`module_src`: explicit / literals / aligned / pending / region).
* `rtti_classes.txt` - every polymorphic class: base classes, vtable RVA, every slot (function,
  module) and the functions that store the vtable (constructors / creators). START HERE for
  object layouts.
* `strings_with_rva.txt` - all string literals with RVA. `strings_survey.txt` - classified: every
  log message grouped by tag, SQL text, data file patterns, source file names, format-like strings.
* `ALIGNMENT_REPORT.txt`, `modules_ranking.tsv` - the counterpart of each function in a second
  binary (see section 6). `xrefs.txt` - per function: strings / imports / callees.
* `db\` - the database: `procs\*.sql` (all 15 stored procedures, full text), `columns.txt`,
  `keys.txt`, `rowcounts.txt`, `server.txt`.
* Original runtime configuration (read-only): `D:\service\AchievementDaemon\bin\achievementd.config.xml`,
  `D:\service\AchievementDaemon\config\achievementd-iplist.xml`, data xml under
  `D:\service\AchievementDaemon\data\` (2,300 files - read individual ones only).

## 3. Tools

    python showfn.py 05F10            annotated assembly of one function, by RVA
    python showfn.py Ping             ... by (partial) recovered name
    python showfn.py 05F10 200        ... plus up to N extra bytes (vtable / jump table follows)
    python callsites.py 1CEE0 3 14    the first 3 call sites of a function with 14 leading
                                      instructions each (shows the arguments)
    python who.py class Pc            RTTI: bases, vtable slots (name + module), constructors
    python who.py vtbl 8CA38          one vtable
    python who.py str  pcdbid         functions referencing a string containing "pcdbid"
    python who.py rstr "usp_|REGISTER" same with a regex
    python who.py call 0AE30          callers of a function
    python who.py data 7A1F0          functions referencing a data address (vtable, global, string)
    python who.py imp  EnterCriticalSection   functions importing an API
    python who.py mod  Session.cpp    the functions of a source module (rva, size, strings)
    python who.py rng  0AC50 0B100    functions in an RVA range
    python who.py rank 26990          counterpart in the ranking build + its reconstructed source
    options:  -n <max hits>   -s (also print the strings/imports of every hit)
    python vt.py 8CA38               vtable dump (older tool, same as who.py vtbl)

`showfn.py` comments resolve every RIP-relative operand: `; L"text"` wide string, `; "text"`
ascii, `; __imp_KERNEL32.dll!X` import, `; sub_12345` / a recovered name, `; -> name` = what a
pointer slot points at, `<bloodlib>\Memory.h` = the original build path of a header.

## 4. How to read the pseudo-C

* Function header `// ===== sub_05F10  FUN_7ff6ce705f10  size=1487 =====`: `sub_05F10` is the RVA;
  addresses inside the pseudo-C are VAs with the dump's load address 0x7ff6ce700000 as base:
  `FUN_7ff6ce705f10` = sub_05F10, `DAT_7ff6ce7b7428` = global at RVA 0xB7428, `PTR_7ff6ce774ea8`
  = vtable at RVA 0x74EA8 (VA - 0x7ff6ce700000 = RVA).
* Globals are shown as `data_000B7428` / `rdata_00074EA8` (RVA of the slot) - in `showfn.py` a
  value load also shows the live value at dump time (`= 257`, `-> sub_016B0` = an image pointer).
  Code takes the ADDRESS of a string with `lea`, and loads the VALUE of a global with `mov`:
  so `mov rcx,[rip+X] ; data_000B7428` reads a global pointer. Candidates (UNVERIFIED names):
  `data_000B7428` = memory manager singleton (allocations: `call [rax+0x18]`),
  `data_000B7990` = daemon object, `data_000B77C8` = data manager singleton.
  Use `who.py data <rva>` to find every function that references a global.
* `PTR_...` / `&PTR_FUN_...` / `&PTR_LAB_...` are vtables in .rdata: `(**(code **)(*obj + 0x18))(obj, ...)`
  calls vtable slot 3. `python who.py vtbl <rva of the PTR_>` shows which function each slot holds,
  `who.py class <Name>` does the same by class name.
* `in_stack_...`, `extraout_var`, `extraout_RAX`, `CONCAT44(..)`, `&param_5`, `local_res20`,
  `uStack0000000000000028`, `cStack...` are decompiler noise for values passed in registers /
  on the stack that it could not type. When the arguments matter, look at the assembly.
* Types in the pseudo-C are guesses. `movzx` of a word = unsigned 16-bit, `movsx` = signed.
* `FUN_7ff6ce72a9b0(buf, 0x104, L"fmt", a, b)` is `swprintf_s(buf, 0x104, fmt, a, b)`; the other
  arguments are on the stack (`sub_2A9B0` = swprintf_s wrapper). `sub_2A5D0(session, "hqh", a, b)`
  = the packet analogue: compose a reply packet from an ASCII field format + values and send it
  (UNVERIFIED name: `Session_SendFmt` in the ranking reconstruction).

### Diagnostics (the most informative code in every function)

    LogWrite(level, file, line, fmt, ...)        sub_1CEE0  [Log.cpp]
    LogWrite0(file, line, errorCode, apiName)    sub_1CFB0  logs "<api>, error: <n>, msg: <text>" at level 0
    LogWriteA(file, line, errorCode, api, va)    sub_1CD60
    Assert_FailW(file, line, message)            sub_1C330     Assert_FailA(file, line, msg)  sub_1F060

This build's macro carries NO tag / `__FUNCTION__` argument: the tag is baked into every format
string (`L"[achievement-game], ping received, cluster-id:%d, count:%I64d"`). The variadic values
are the stack arguments after the 4 fixed ones: in the assembly the first is
`mov [rsp+0x20], rX`, the second `[rsp+0x28]`, etc. (8 bytes each; ints in the low half,
`%I64d` takes a qword, `%s` a pointer). Trace them back to their source (`lea rX,[rip+..]`
literal, `mov rX,[reg+0xNN]` member) to learn WHICH value is logged - that tells you the meaning
of members. The line number (`__LINE__`, in `r8d` / `mov r8d, 0xbf`) is part of the log line:
record it for every call site (the reconstruction must reproduce the original line numbers).

Log levels (verified: table at RVA 0xA4480): 0 = error, 1 = debug, 2 = trace, 3 = notice,
4 = resource, 5 = archive, 6..11 = undef1..6, 12 = (no level text). Log lines on disk look like
`2026/11/24-21:45:36.563,AchievementSessionHandler.cpp,627,(debug),[achievement-game], ping received, cluster-id:17801, count:5276`
(file = name+extension only).

Asserts: `Assert_FailW(WFILE, line, L"== CRASH == <message>")` (then `Assert_FailA(FILE, line, "")`),
preceded by `LogWrite(0, WFILE, line, L"== CRASH == ...")`. They sit in branches that are
unreachable while invariants hold; they mark the invariants - mention them, do not dwell.

### Memory / ref counting

Objects are allocated with the framework's operator new that takes the source position:
`mov r9d, line; lea r8, file; mov edx, size; call [memoryManager->vtable + 0x18]` (edx = size in
bytes - a cheap way to learn sizeof(T) at a call site). `delete` is forbidden
(`sub_01000` logs "DO NOT USE THIS DEL OPERATOR"); objects are reference counted:
`RefCnt_AddRef` = sub_066C0, `RefCnt_Release` = sub_014C0 (called as `RefCnt_Release(obj, file, line)`).
Plain buffers use MSVCR100 `malloc` / `free`; `memset` = sub_4F8E4, `__chkstk` = sub_4F900.

## 5. Facts already established (do not re-derive, but use and correct if wrong)

### 5.1 Live installation
* Config `achievementd.config.xml` (module `achievement-daemon`): `internal-port` 22200,
  `manage-port` 32200, `alert-send-address` 127.0.0.1:21102, `ping-enable` yes,
  `check-ping-time` 30000, `disconnect-when-ping-timeout` yes, `log-codepage` 0, `dump-type` 2,
  `worker-thread` 0, `event-thread` 0, `max-pc-count` 500000, `update-cycle` 3000,
  `log-register-change` no, `cert` = `D:\service\DBConfig\Achievementd.cfg` (a plain-text ODBC
  connection string; its credentials are secret - never quote them), `root-path`, `log-path`,
  `config-path`, `data-path`. Which port carries which channel: UNVERIFIED (expected: 22200 =
  the game channel the game servers connect to, 32200 = the management channel).
* `achievementd-iplist.xml`: `<cluster-list><cluster ip='127.0.0.1' cluster-id='7801'/> ... 17801,
  17802`. The binary also contains a built-in default list (ascii strings at RVA 0x79C10).
* Logs: `D:\log\AchievementDaemon\achievement-daemon(<yyyymmdd>-<hhmmss>,<pid>)<yyyymmdd>-<hh>.log`
  (read-only; quoting real lines is welcome evidence).
* Service name `ACHIEVEMENTD`; pipe console `\\.\pipe\bns_daemon_%08x`.
  CLI: `--help`, `--version`, `--window` (default when a console exists), `--window-exitcmd`,
  `--text`, `--install [<postfix>] [<confdir>]`, `--uninstall [<postfix>]`.
  Version strings: `lib xmlreader %s.0`, `lib datareader %s.0`, `data %s %d.%d`,
  `packet achievement-game %d.0`, `packet achievement-manage %d.0`, `event achievement %d.0`.
* Companion DLLs in the bin folder: only `XmlReader_sv64.dll` and `bsConsole_sv64.dll` are
  loaded by the exe (dynamically). Both are byte-identical to the ones already reconstructed in
  `C:\serverside_re\ranking\XmlReader_sv64\` and `...\bsConsole_sv64\` (and copied into
  `C:\serverside_re\achievement\`). `GeoData_sv64.dll`, `StsMsgSrv64.dll`,
  `ggauth64_53.dll`, `ncguardserver64.dll`, `dbghelp.dll` are out of scope.

### 5.2 Database (see `db\`)
SQL Server 2022 Express `AchievementDB` (compatibility level 100). Tables:
`Completed(PcId bigint, AchievementId smallint, AchievementStep smallint, Completed smalldatetime,
TakeStepReward smallint)` PK (PcId, AchievementId); `Register(PcId bigint, RegisterId smallint,
RegisterVersion smallint, RegisterValue bigint)` PK (PcId, RegisterId); `ErrorLog(...)`.
Stored procedures: `usp_InsertRegister(?,?,?,?)`, `usp_UpdateRegister(?,?,?,?)`,
`usp_InsertCompleted(?,?,?,?)`, `usp_UpdateCompleted(?,?,?,?)`, `usp_UpdateTakeStepReward(?,?,?)`,
`usp_DeleteCompleted(?,?)`, `usp_DeleteCompletedAll(?)`, `usp_DeleteRegisterAll(?)`,
`usp_LoadCompleted(?)`, `usp_LoadRegisters(?)` (all called as `{? = CALL dbo.<name>(...)}`, i.e.
with a return-value parameter), plus in the database but not referenced as literals:
`umsp_LoadCompleted`, `umsp_LoadRegisters`, `umsp_RetrieveCompletedByAchievementId`,
`usp_LogError`, `usp_PrintError`. Sql strings are at RVA 0x75020..0x75350.

### 5.3 Data files
Loaded by wildcard pattern (RVA 0x7DFD0..0x7E418): `AchievementData*.xml`,
`AchievementRegisterData*.xml`, `BossNpcData*.xml`, `EffectData*.xml`, `FactionData*.xml`,
`FielditemData*.xml`, `FilterData*.xml`, `WeaponData*.xml;CostumeData*.xml;GroceryData*.xml;GemData*.xml;AccessoryData*.xml;EnchantData*.xml;QuestItemData*.xml`
(one semicolon-separated group), `ItemBrandData*.xml`, `ItemTransformRecipeData*.xml`,
`NpcData*.xml`, `Skill3Data*.xml`, `SkillInheritanceData*.xml`, `SkillVariation3Data*.xml`,
`SkillTrainingRoomGroupData*.xml`, `SkillTrainingRoomSubjectData*.xml`, `TeleportData*.xml`,
`TendencyFieldData*.xml`, `ZoneEnv2Data*.xml`, `QuestData*.xml`. The exe imports no
directory-enumeration API, so something else enumerates (UNVERIFIED: probably inside the
datareader library / XmlReader_sv64.dll - find out). The daemon does NOT call the datareader
library's address range directly: it uses template instantiations compiled into its own
translation units (functions attributed to `AutoKeyTable.cpp` / `AssociativeTable.cpp` at RVA
0x064A0..0x12760), which call the library core (0x3A330..0x4F0A0).

### 5.4 Classes (from RTTI - full list with vtables in `rtti_classes.txt`)
Application: `AchievementDaemon : Daemon`, `AchievementCounterSet : CounterSet`,
`AchievementGameSessionHandler : SessionHandler`, `AchievementManageSessionHandler : SessionHandler`,
`AchievementGameChannel : Channel`, `AchievementManageChannel : Channel`,
`AchievementEventManager`, `AchievementEventThread : Thread`, `AchievementEventList`,
`AchievementLog`, `AchievementdFlushTimer`, `Pc : Timer, DynamicEventObject, EventObject, RefCntObject`,
`PcUpdateQueue`, and ~55 event classes `Achievement*Event : AchievementEvent : DynamicRefCntObj,
RefCntObject` (AchievementKillNpcEvent, AchievementKillPcEvent, AchievementKillBossNpcEvent,
AchievementQuestAcquireEvent / ProgressEvent / CompleteEvent / DisposeEvent,
AchievementEquipItemEvent, AchievementUseGroceryEvent, AchievementPcLoginEvent,
AchievementPcLogoutEvent, AchievementPcLevelUpEvent, AchievementPcDeadEvent,
AchievementClusterConnectedEvent / DisconnectedEvent, AchievementDaemonStartEvent / StopEvent,
AchievementCompleteRequestFromClientEvent, AchievementIncrementRegisterFromClientEvent,
AchievementDebugCommand*Event (AddRegister / SetRegister / DeleteAchievementEvent /
DeleteAllEvent), AchievementRepairItemEvent, AchievementTransformItemEvent, ...). Every event
vtable has 5 slots; slot 4 (+0x20) is the event's own handler (e.g.
`AchievementKillNpcEvent` -> sub_18900). `AchievementEvent` itself has `_purecall` there.
Framework: `Daemon`, `Channel`, `SessionHandler`, `PacketBufferHandler`,
`TrustedPacketBufferHandler`, `Timer`, `TimerQueue`, `EventObject`, `DynamicEventObject`,
`DynamicRefCntObj`, `RefCntObject`, `Thread`, `PacketComposer`, `RepeatPacketComposer`,
`PacketDecomposer`, `RepeatPacketDecomposer`, `PacketFormatIterator`, `PacketSplitter`,
`FragmentPacketSplitter`, `UpdatePerfCounter`, `CheckPingTimer`, `NIC`; datareader:
`DrTable`, `DrDataTable`, `DrNullDataTable`, `DrLog`, `DataLogger@Data`; crypto library:
`Crypto`, `CryptoHash`, `CryptoMode`, `CryptoEncoder`, `Rsa`, `RsaPublic`, `Aes128`, `Ctr`,
`Blowfish`, `Ripemd128`, `Ripemd160`, `OaepEncoder` (UNVERIFIED whether the daemon calls any of
the crypto code - it looks like dead code pulled in by the library link).

### 5.5 Source modules of this binary (RVA of first..last function; see `modules.txt`)
Application (0x011D0..0x1BDF0): FragmentPacket.cpp 0x011D0, AchievementDaemon.cpp 0x01810,
AchievementDB.cpp 0x02D70, AchievementEvent.cpp 0x065F0 (and up to 0x15850),
AchievementEventList.cpp 0x067A0, AchievementEventManager.cpp 0x07040, AchievementLog.cpp 0x0A440,
AchievementSessionHandler.cpp 0x0AC50, DataManager.cpp 0x0E770, ParseAchievementEvent.cpp 0x127F0,
Pc.cpp 0x159B0, ProcessAchievementEvent.cpp 0x183E0, ProcessAchievementItemEvent.cpp 0x1AE50.
Framework (0x1BEF0..0x31520, plus 0x01B30 LogNetwork.cpp): RefCntObject.cpp, AlertSender.cpp
0x1C180, Log.cpp 0x1CB10, Packet.cpp 0x1D1D0, PacketUtil.cpp 0x1D850, CrashHandler.cpp 0x1E200,
Db.cpp 0x1FAC0, Daemon.cpp 0x20860, UpdatePerfCounter.cpp 0x20750, Memory.cpp 0x209B0,
LogMedia.cpp 0x22F60, LogFile.cpp 0x231C0, Network.cpp 0x24310, PacketBufferHandler.cpp 0x25200,
Channel.cpp 0x25A20, DaemonConfig.cpp 0x26240, Thread.cpp 0x26500, PacketBuffer.cpp 0x26990,
Timer.cpp 0x27D70, LogBuffer.cpp 0x273A0, DelayedRelease.cpp 0x27750, Session.cpp 0x28F00,
PipeConsole.cpp 0x2B660, WindowConsole.cpp 0x2CE70, WinServiceConsole.cpp 0x2D750,
SessionBuffer.cpp 0x2E300, Port.cpp 0x2E420, IoWorkerThread.cpp 0x2F4A0, MemoryManager.cpp
0x2FAD0, Listener.cpp 0x30C90. Library tail: Crypto.cpp 0x31540.., datareader 0x3A330..0x4F0A0,
CRT (VS2010 start-up + compiler helpers, interleaved from 0x3CF50; tail 0x4F320..0x519A0).
Compiler-support stubs and COMDAT template instances of framework headers are scattered through
the application range (modules `DataReaderLib_StlMemory.h`, `PacketUtil.h`, `Timer.cpp`,
`StringBuilder.cpp`, `AutoKeyTable.cpp`, `AssociativeTable.cpp` with RVAs < 0x1D000).
Log tags used: achievement-db, achievement-event, achievement-daemon, achievement-game,
achievement-manage, achievement-parse, achievement-log, pc, pc-load, datamanager, event-manager,
event-thread, daemon-list, perf-counter, packet, session, port, listener, connection, worker,
config, pipe-console, log, memory, refcnt-history, datareader, delayed release, thread.

### 5.6 The packet field engine (recovered from the second binary, same library - VERIFY here)
`Packet_ComposeFields` = sub_26990, `Packet_DecomposeFields` = sub_26D20 (PacketBuffer.cpp).
Packets are described by ASCII format strings; per character, little-endian:
`c`,`Q` = u8; `h`,`E`,`U`,`C`,`u` = u16; `i`,`d` = u32; `f` = float; `q` = u64; `o` = 16 raw
bytes; `s` = u16 char count + UTF-16LE; `b`,`K` = u16 byte count + bytes; `P` = property
(u8 type, u16 id, u16 len, bytes); `C` ... `;` = repeat block (u16 count, then the block that
many times; nesting max 2). Wire header `[u16 length incl. itself][u16 command]`, max 4000
bytes, larger packets are fragmented by `FragmentPacketSplitter` / rejoined by
`FragmentPacketConcatenater`. `PacketUtil` (ctor sub_01040: `data +0x08, strlen +0x10,
position +0x14, repeat stack of 32-byte entries at +0x58, repeat depth at +0xa0 (-1 = none)`)
drives compose / decompose over a format string: `PacketUtil_BeginRepeat` sub_1D950,
`PacketUtil_EndRepeat` sub_1DC20, `PacketUtil_SkipRepeatBlock` sub_1D850,
`PacketUtil_CurrentFormat` sub_1DDF0, `PacketUtil_SkipRepeatBlockAt` sub_1DF20,
`Packet_Decompose` sub_1D660, `Packet_Release` sub_1D1D0, `Session_SendPacket` sub_2A600.

## 6. The ranking reconstruction = reference for the shared framework

A second daemon built on the SAME framework library (RankingDaemon.exe 0.0.210.92) has already
been analysed and reconstructed: readable reports in `C:\serverside_re\ranking\analysis\REPORT_*.md`
(REPORT_network, REPORT_packet, REPORT_daemon, REPORT_channels, REPORT_jobs_db, REPORT_datareader,
REPORT_crypto, REPORT_XmlReader, REPORT_bsConsole, WIRE_PROTOCOL.md) and the reconstructed C++ in
`C:\serverside_re\ranking\RankingDaemon\src\BloodLib\` (+ `src\DataReader\`).
`ALIGNMENT_REPORT.txt` / `modules_ranking.tsv` map the functions of THIS binary onto that one
(`python who.py rank <rva>` prints the counterpart, the similarity and the reconstructed source
file). For framework modules use the ranking report + source as the starting hypothesis, then
VERIFY every function against this binary's decompilation. Known differences between the builds:
the logging macro (ranking's passes a tag and `__FUNCTION__`; this one does not), relative
`__FILE__` strings, line numbers, a handful of functions that exist in only one build.
Similarity >= 0.90 means "same code, cosmetic differences"; 0.75..0.90 "same function, small
changes - diff them"; below 0.75 "check carefully, may be a look-alike". Always report the
differences you find in a section "Differences from the ranking reconstruction" (they are what the
port has to change).

## 7. Your report

Write it to the path you were assigned, in exactly these sections:

    # REPORT <area>
    ## 1. Summary
    ## 2. Functions            (table: RVA | inferred C++ signature | purpose)
    ## 3. Data structures      (every class/struct you can see: field offsets, types, meaning;
                               vtables: slot -> function)
    ## 4. Externally visible behaviour
    ## 5. Algorithms            (pseudocode of every non-trivial function)
    ## 6. Constants, enums, result codes, strings
    ## 7. Interfaces used from / provided to other subsystems
    ## 8. Differences from the ranking reconstruction   (framework modules; otherwise "n/a")
    ## 9. Open questions / UNVERIFIED
    ## 10. Reconstruction checklist

Section 4 must contain the exact bytes / strings / formats of everything that crosses a boundary:
wire packets (format string, field order, command ids), file formats and file names, log lines
(format strings verbatim + level + line number), SQL text and parameter order, config keys /
defaults / types, registry / service names, pipe protocols, time intervals, units.
Section 5: real pseudocode (C-like), preserving the order of checks, side effects, comparisons
(signed / unsigned, `<` vs `<=`), constants and units. Do not paste large blocks of pseudo-C;
describe and cite RVAs. Write the report INCREMENTALLY to disk (section by section) so that work
survives if your session ends.

ALSO write `names_<area>.json` in the same directory: `{"05F10": "AchievementEventManager_Initialize", ...}`
- a meaningful identifier for every function you understood (form `Class_Method` or
`Module_Function`, letters, digits and `_` only). These names are applied to the decompiler
project for the implementation phase, so name EVERY function of your modules, including small
helpers (`TimerQueue_Pop`, `Port_CloseSession`, ...).

## 8. Working method that fits this material

1. `python who.py mod <Module>.cpp` - list the functions of a module (rva, size, strings).
2. Read the module's `decomp\<Module>.cpp.c` in chunks. For every function settle: arguments,
   what it reads / writes (offsets), what it calls, what it logs.
3. When the pseudo-C is unclear about arguments, constants or pointer targets, use `showfn.py`.
   When you need to know who calls a function: `who.py call`. For object layouts:
   `rtti_classes.txt` + `who.py class`, then the constructor (allocation size = sizeof).
4. Record each function in the report's table as soon as you understand it.
5. Prefer breadth first (every function gets at least a row), then depth on the important ones.

Finish with a short message listing: the report path, the names path, the 10 most important
findings, and anything you could not resolve.
