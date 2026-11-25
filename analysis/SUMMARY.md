# AchievementDaemon reconstruction — analysis SUMMARY

## What the original is

`D:\service\AchievementDaemon\bin\AchievementDaemon.exe` — NCSoft Blade & Soul **Achievement
Daemon**, FileVersion 0.0.210.567, x64, VS2010 toolset (MSVCR100/MSVCP100), IOCP TCP server +
ODBC/SQL Server, console program or Windows service. Garena branch build
(`e:\dailybuild01\achievementdaemon-garena-0.0.210\...`, framework from
`platformbinary-garena-0.0.210`). Companion DLLs `XmlReader_sv64.dll` and `bsConsole_sv64.dll`
are **byte-identical** to the ones already reconstructed under `C:\serverside_re\ranking\`.

It keeps per-character achievement state (`Pc` objects: counter registers + completed
achievements) in memory, receives events from game-server clusters on port **22200**, serves the
management channel on port **32200**, evaluates conditions from XML data tables under `data\`,
and persists to SQL Server `AchievementDB` (tables `Register`, `Completed`, `ErrorLog`; 15 stored
procedures).

## How it was reverse engineered (everything in `analysis\`)

1. The packed `.bns0/.bns1` image was recovered by a **read-only memory snapshot** of the live
   process (PID 23812, untouched): `dump_process.py` (OpenProcess VM_READ only) →
   `mem\AchievementDaemon.mem.exe` + `image.raw`.
2. `rebuild_pe.py` rebuilt a clean loadable PE + an oracle DLL (`AchievementDaemon.unpacked.exe`,
   `AchievementDaemon.oracle.dll`): imports rebuilt on the original IAT slots 0x52000..0x52770,
   `.pdata` from the stub's exception directory, `.reloc` regenerated, entry point `mainCRTStartup`
   = 0x4F774.
3. `analyze.py` built the function DB (1,188 functions): names from `__FILE__` literals in log /
   assert / `operator new(size, file, line)` sites, module attribution, and an alignment against
   the already-reconstructed `RankingDaemon.exe` (`align2.py`, 721 shape-matched pairs).
   Ghidra headless (12.2, JDK 25) decompiled all 1,229 functions, 0 failures, into
   `decomp\<module>.c` (62 source modules).
4. RTTI dump (`rtti_dump.py`): 89 classes with vtables (`rtti_classes.txt`).
5. Strings survey (`survey_strings.py`), DB schema + all stored procedures captured read-only
   (`db\`), live log lines quoted from `D:\log\AchievementDaemon\`.
6. Ten parallel analysis agents (opencode-go hy4-flash-free / hungerg-free) wrote the reports
   below; their function names were merged into `names_manual.json` (854 names) and re-exported.

## Reports

| report | contents |
|---|---|
| `REPORT_daemon.md` | main / CLI / service, `AchievementDaemon_Initialize` order, config table (23 defs, 0x60-byte object), Daemon layout + vtables, perf counters, memory managers, ref counting |
| `REPORT_channels.md` + `WIRE_PROTOCOL.md` | ports 22200/32200, hello/ping, command tables both directions, cluster auth via ip-list, debug events 0x76D..0x770, fragmentation |
| `REPORT_event_parse.md` | command-6 event wire format, 50-entry descriptor table, event class table with layouts, `AchievementEvent`/`Pc` layouts, string escaping |
| `REPORT_event_process.md` | event manager / worker threads, PC routing, all 50 handlers, completion + step rewards, DB flush, AchievementLog CSV |
| `REPORT_db.md` | cert file format, ODBC setup, `Db`/`DbTransaction` layouts, every stored-procedure call with parameter maps vs the captured `.sql` |
| `REPORT_data.md` | DataManager (0x1F68 bytes, 22 table handles), 20 XML schemas with record layouts, wildcards, matching rules |
| `REPORT_datareader.md` | datareader library spec: schema-driven XML → packed records, aliases, tables, BinaryDataFile (unused), crypto dead |
| `REPORT_framework_core.md` | Log (0x120-byte `Log : Thread`, 12 levels, 9 media, TLS buffers, hourly files), LogNetwork packet format, AlertSender blob, crash handler, Timer/TimerQueue, DelayedRelease, StringBuilder |
| `REPORT_framework_net.md` | IOCP network: Network/Port/Listener/Connection/Session layouts, worker loop, ref-count races (same UAF class as ranking), consoles, pipe protocol, service console |
| `REPORT_packet.md` | field engine spec (chars, signedness, repeat blocks, nesting), PacketUtil/Packet/SessionBuffer layouts, splitter, the 12 real format strings |

## Key differences from the `ranking` build (must be preserved)

- Logging macro has **no tag / `__FUNCTION__` argument**; tag is baked into each format string.
  `LogWrite(level, file, line, fmt, ...)` = sub_1CEE0. Levels: 0 error … 5 archive, 6–11 undef, 12 blank.
- `__FILE__` strings are relative here (`src\Network.cpp`, `AchievementDaemon.cpp`, `..\Packet\...`).
- No fragment **reassembly** code (only the 3-slot splitter); no packet-pump thread — receive
  processing is synchronous in the IOCP worker.
- Multi-worker session teardown has the same use-after-free class as ranking's known issue.
- `Network_StopPort` ignores its argument; window console has no DLL version check.

## Safety

`D:\service\` was treated as read-only throughout (production PID 23812 never disturbed; ports
22200/32200 never bound). The production DB was never connected to; schema and procedures were
read via metadata-only queries. The reconstruction lives in `C:\serverside_re\achievement\`;
`C:\serverside_re\accountinventory` is a junction to it.

## Next phase

Implementation: port `BloodLib` from `C:\serverside_re\ranking\RankingDaemon\src\BloodLib\`
(adjust per REPORT_framework_*), reuse the two DLL reconstructions as-is, and write the
application (`src\Achievement\`) from REPORT_channels / WIRE_PROTOCOL / event_parse /
event_process / db / data. Build with MSVC 14.44 (`build.bat` pattern from ranking), then verify:
differential packet tests against `AchievementDaemon.oracle.dll`, and an e2e run on test ports
with a fake game cluster + a test DB copy.
