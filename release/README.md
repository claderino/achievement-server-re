# AchievementDaemon release (reconstructed build)

Drop-in replacement for the production install `D:\service\AchievementDaemon`
(NCSoft Blade & Soul AchievementDaemon 0.0.210.567, x64).

## Layout (mirrors the production install)

```
release/
├── bin/
│   ├── AchievementDaemon.exe     <- OUR reconstructed build (C++17, see ../AchievementDaemon)
│   ├── XmlReader_sv64.dll        <- original companion DLL (SHA-256 identical to production)
│   ├── bsConsole_sv64.dll        <- reconstructed console DLL (ranking's proven build) so the
│   │                                window renders log records in the main pane without the
│   │                                original DLL's ABI crash; production original kept as
│   │                                bsConsole_sv64.original.dll
│   ├── GeoData_sv64.dll, dbghelp.dll, AchievementDaemon.man   <- copied from production bin
│   ├── achievementd.config.xml   <- BYTE-IDENTICAL to the production config (SHA-256
│   │                                8D90103A...); ports 22200/32200 and all root,
│   │                                log, config, data and cert paths are the original ones
│   ├── cert.example.cfg          <- template ODBC string (test DB); the config points at
│   │                                D:\service\DBConfig\Achievementd.cfg like production
│   ├── console_launch.exe        <- AllocConsole wrapper (daemon needs a console window)
│   └── start.bat                 <- launcher: start.bat [--conf=<config-dir>]
├── config/
│   └── achievementd-iplist.xml   <- copied from production config (IP/cluster auth list)
├── data/                         <- all 2212 XML data files, copied from production
└── log/                          <- daemon writes logs here
```

## Run

```bat
cd C:\serverside_re\achievement\release\bin
start.bat                       :: runs with bin\achievementd.config.xml (ports 22200/32200)
start.bat --conf=<dir>          :: runs with a custom config dir (e.g. a test config)
```

The daemon reads `<conf>\achievementd.config.xml` (via `--conf=`), loads
`<config-path>` (iplist) and `<data-path>` XML data, and connects to the DB named by
the `cert` file. When launched with a console (e.g. from Explorer), it defaults to
window mode and opens the `bsConsole_sv64.dll` window titled
`Blade&Soul OuterWorld AchievementDaemon 0.0.210.567`, exactly like the original;
`--text` selects text-console mode (used by the e2e runner).

## Verified

- `AchievementDaemon.exe --version` prints the original component table
  (`AchievementDaemon service 0.0.210.567 / PlatformBinary server 0.0.210.359`, ...).
- Full e2e against THIS exe (copied from the final build) on offset ports 22300/32300
  with test DB `AchievementDB_RE`: game hello → cmd2, ping → cmd5 echo,
  EVENT_PCLOGIN → cmd7, debug add-register → cmd7 + row persisted to `dbo.Register`,
  manage hello → cmd2, pc-login check → cmd7 result=1. **Two consecutive runs on the
  same daemon instance both return `E2E RESULT: PASS`** (the second proves the
  post-disconnect flush timer restarts the game port, and no crash dump is produced).
  Runner: `..\tests\e2e\e2e_client.py`; config: `..\run\config`.
- Companion DLLs are SHA-256-identical to the production install.
- Wire protocol and behavior documented in `../analysis/WIRE_PROTOCOL.md`;
  full high-level C++17 source in `../AchievementDaemon/src`
  (BloodLib + Achievement + DataReader), build log `../analysis/build45.log`.
