# AchievementDaemon reverse-engineering reconstruction

Clean C++17 reconstruction of NCSoft Blade & Soul `AchievementDaemon.exe` 0.0.210.567
(Garena branch, x64, originally packed `.bns0/.bns1`), reverse engineered from the live
production install at `D:\service\AchievementDaemon\bin\AchievementDaemon.exe` (read-only;
never modified). The production daemon (PID 23812, ports 22200/32200) is untouched.

## Layout

```
achievement/
├── AchievementDaemon/          the reconstructed codebase
│   ├── build.bat               MSVC build -> build\AchievementDaemon.exe
│   ├── src/
│   │   ├── BloodLib/           framework port: Network/Port/Session/Listener, packet
│   │   │                       engine (Packet_ComposeFields/DecomposeFields), Log,
│   │   │                       Config, TimerQueue, CrashHandler, XmlReader ABI
│   │   ├── Achievement/        daemon app: config, event manager, Pc, event
│   │   │                       parse/process, session handlers, DB layer, glue
│   │   └── DataReader/         schema-driven XML record reader (ElReader)
│   └── build/                  output (AchievementDaemon.exe + companion DLLs)
├── analysis/                   RE artifacts: unpacked image, oracle DLL, Ghidra decomp
│   │                           (decomp/*.c), functions.tsv, REPORT_*.md, SUMMARY.md,
│   │                           WIRE_PROTOCOL.md, names_manual.json, tools (showfn.py ...)
├── run/                        test instance dir: config (ports 22300/32300),
│                               cert.cfg -> AchievementDB_RE on localhost\SQLEXPRESS,
│                               start_test.ps1 / status.ps1
└── tests/e2e/                  e2e_client.py (game+manage protocol + DB check),
                                console_launch.exe (AllocConsole wrapper; the daemon
                                requires a console window), oracle_pkt.cpp (calls the
                                original's DecomposeFields via the oracle DLL)
```

## Build & run (test instance)

```powershell
# kill any test daemon first (never kill the production PID 23812) - the exe is locked while running
Get-Process AchievementDaemon, console_launch | ? { $_.Id -ne 23812 } | Stop-Process -Force
cd C:\serverside_re\achievement\AchievementDaemon
.\build.bat                                  # -> build\AchievementDaemon.exe
powershell -File ..\run\start_test.ps1       # starts test daemon on 22300/32300
python ..\tests\e2e\e2e_client.py            # full protocol + DB e2e (E2E RESULT: PASS)
```

The test DB is `AchievementDB_RE` (copy of production `AchievementDB`) on `localhost\SQLEXPRESS`;
pointed to by `run\cert.cfg`.

## E2E coverage (all passing)

- game port: hello cmd1 `hiih` (ver 9/event 24/cluster 7801, IP-auth via achievementd-iplist.xml)
  -> cmd2; ping cmd3 -> cmd5 echo; EVENT_PCLOGIN (0x709) -> cmd7 full state;
  debug event 0x76D add-register -> cmd7 incremental + row persisted to `dbo.Register`
  after the update-cycle flush / unload.
- manage port: hello cmd1 `hi` (ver 4) -> cmd2; pc-login check cmd5 -> cmd7 result=1.

## Fidelity notes / known original quirks preserved

- Wire protocol per `analysis/WIRE_PROTOCOL.md` (frame `[u16 len incl hdr][u16 cmd]`, max 4000,
  format-string field engine with `h i q s b C...;` codes).
- `Packet_Decompose` returns the engine's byte count (the handler treats 0 as failure).
- Register `persistant` validation (sub_0FA40 line 0x249): persistant is cleared for subtypes
  0x13 and 0x2F..0x33; `increment-from-client` forced on for subtype 0x34 (client-only).
- `Network_StopPort` arg handling, multi-worker session teardown (fixed here via per-IO refs),
  no inbound cmd-7 reassembly, log format `YYYY/MM/DD-HH:MM:SS.mmm,file,line,(level),[tag], msg`.
- Companion DLLs `XmlReader_sv64.dll` / `bsConsole_sv64.dll` are byte-identical to production.

## Release build

`C:\serverside_re\achievement\release\` is a drop-in, production-equivalent install
built from this source: our `AchievementDaemon.exe` plus the original companion DLLs,
`achievementd.config.xml` (ports 22200/32200, production `cert` path), the iplist,
all 2212 data XML files, and `bin\start.bat`. Its `--version` matches the original,
and the full e2e suite passes twice consecutively against the release exe (see
`release\README.md`). The live production daemon remains untouched on 22200/32200.

## Differential testing

`analysis\AchievementDaemon.oracle.dll` exposes the original's code by RVA
(DecomposeFields 0x26D20, ComposeFields 0x26990); `tests/e2e\oracle_pkt.cpp` calls it directly
to compare packet-engine behavior against our implementation.
