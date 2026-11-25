# IMPL db + data + daemon + build

Status: IMPLEMENTED. All four owned translation units (`AchievementDB.cpp`, `DataManager.cpp`,
`AchievementDaemon.cpp`, `main.cpp`) compile cleanly with MSVC 14.44 `/std:c++17 /O2 /MT /W3`
x64. The full `build.bat` currently still reports errors from files owned by other agents
(`src\BloodLib\*`, `Pc.h`, `AchievementGameChannel.cpp`); those files were being edited concurrently
and were not modified by this agent. No errors are reported from any of the files below.

## Integration added after the first compile pass

The events agent's `Pc.h` declares an integration surface; the following are implemented here with
those exact signatures so the link succeeds:

- `AchievementDB_LoadRegisters(i64 tid,i64 pcdbid,i64 pcid,const wchar_t* name,u8 job,i16 cluster,
  std::vector<RegisterEntry>*)`, `AchievementDB_LoadCompleted(i64,u8,std::vector<CompletedEntry>*,
  std::vector<RewardEntry>*)`, the five batched save overloads taking `std::vector<Entry*>`,
  `AchievementDB_DeleteCompleted`, `AchievementDB_DeleteCompletedAll`,
  `AchievementDB_DeleteRegistersAll` (note the plural spelling from `Pc.h`).
- `DM_FindAchievement`, `DM_FindRegister`, `DM_FindItem`, `DM_FindNpc`, `DM_FindQuest`, `DM_Rules`,
  `DM_IndexedRules`, `DM_SkillDerivedMatches` in `DataManager.cpp`.
- Record byte layouts were changed to match `Pc.h`'s `AchievementDef`/`RegisterDef` exactly
  (notably `subtype` at +2, `job` at +0x0c, `registerRef[5]` as resolved u64 keys,
  `variant/subtypeData` at +0x68). Item/NPC/Quest/Tendency/SkillInheritance tables are populated
  and the 14 `RuleMapId` index maps are built from the subtype payloads.

## 1. Scope / files owned by this agent

All under `C:\serverside_re\achievement\AchievementDaemon\`:

- `src\Achievement\AchievementDB.h` / `.cpp` — private ODBC layer (exact `Db.cpp` behaviour from
  REPORT_db.md §3/§5) plus the ten stored-procedure wrappers with the exact wide call strings,
  parameter maps, output return parameter and log strings/line numbers.
- `src\Achievement\DataManager.h` / `.cpp` — 22 `TableHandle`s, 21 wildcard groups, the small local
  DataReader shim (interface version `L"32"`), XmlReader_sv64.dll DOM loading, packed achievement /
  achievement-register records, the 56 per-subtype register index arrays, `FindByKey`-style lookups,
  matching-rule accessors.
- `src\Achievement\AchievementDaemon.h` / `.cpp` + `src\Achievement\main.cpp` — `Daemon` subclass,
  16-slot vtable, `Initialize` in the exact order of REPORT_daemon.md §5, CLI (`--help`,
  `--version`, `--window`, `--text`, `--install`, `--uninstall`, `--conf=`), service mode,
  `--version` component table, packed 0x60 config with the 23 keys.
- `build.bat` — from ranking's, renamed / adjusted (libs: ws2_32 odbccp32 advapi32 version user32
  gdi32 shell32 shlwapi ole32; copies config\achievementd.config.xml, AchievementDaemon.man and
  config\achievementd-iplist.xml into build\).

No files owned by other agents (BloodLib, DataReader, Session/Channel/Pc/events/Log/Packet, DLL
sources) are created or modified.

## 2. Config keys implemented (packed 0x60-byte layout, REPORT_daemon.md §3.3)

| off | key | type | default | used by |
|---|---|---|---|---|
| 0x00 | root-path | wide string (req) | – | initLog / set cwd |
| 0x08 | config-path | wide string (req) | – | ip list, reload |
| 0x10 | log-path | wide string (req) | – | log media |
| 0x18 | data-path | wide string (req) | – | DataManager |
| 0x20 | cert | ANSI string (req) | – | AchievementDB_Init (cert file reader) |
| 0x28 | alert-send-address | ip:port | 0 | alert sender |
| 0x30 | log-codepage | int32 | 0 | log media |
| 0x34 | internal-port | int32 | 22200 | game channel |
| 0x38 | manage-port | int32 | 32200 | manage channel |
| 0x3c | worker-thread | int32 | 0 | network |
| 0x40 | dump-type | int32 | 2 | crash handler |
| 0x44 | check-ping-time | int32 | 30000 | ping timer |
| 0x48 | ping-enable | bool byte | 1 | CheckPingTimer |
| 0x49 | disconnect-when-ping-timeout | bool byte | 1 | session handling |
| 0x4c | event-thread | int32 | 0 | event manager |
| 0x50 | max-pc-count | int32 | 400000 | event manager |
| 0x54 | update-cycle | int32 | 3000 | flush timer |
| 0x58 | log-register-change | bool byte | 0 | register logging |

Group headers (`offset = -1`): `path`, `certification`, `network configuration`,
`system configuration`, `debug configuration`; def count 23, struct size 0x60.

## 3. Externs needed (declared as comments in the source; not defined here)

- `blood::LogWrite(int level, const wchar_t* file, int line, const wchar_t* fmt, ...)` — framework
  logging. To keep this translation unit linkable independently, a local log shim with the same
  signature shape is used (`achievement::detail::Log`), writing wide text via `OutputDebugStringW`
  and stderr; it keeps the exact original file/line and format string. A framework agent can
  replace the shim body with a call to `LogWrite` without touching call sites.
- Event subsystem (events agent): `ParseAchievementEvent_Init()` (called at its original position in
  `Initialize`, behind a local no-op shim so this TU links standalone), `AchievementEventManager`
  create/init, `AchievementDaemonStartEvent` creation/enqueue. These are the only remaining
  handshake points: the daemon currently allocates placeholder 0x4e8/0x60/0x70 byte buffers instead
  of calling the events agent's constructors, so an integration pass should replace those three
  allocations with the real class factories (no signature is assumed here).
- Network/Channel agents: game/manage channel manager creation, `ChannelManager_LoadIps`,
  `ChannelManager_Init`, port open, session handlers.
- Perf counters: `PerfStartProviderEx` etc. are loaded dynamically from advapi32.dll in this file.

## 4. Implementation choices / fidelity notes

- The ODBC wrapper is private to `AchievementDB.cpp` (names in an anonymous namespace) so no
  `Db.cpp` of another agent is duplicated. It reproduces `DbManager` (0x38 bytes, 41-slot pool),
  `DbTransaction` (0x28 bytes), `DbEnv_Init`, `GetTransaction`, `ReleaseTransaction`,
  `LogDiag`, and the exact `SQLAllocHandle`/`SQLSetEnvAttr`/`SQLDriverConnectW`/
  `SQLSetStmtAttrW` order and constants of REPORT_db.md §5.1.
- All ten procedures bind parameter 1 as `SQL_PARAM_OUTPUT` (`SQL_C_LONG`/`SQL_INTEGER`), PcId as
  `SQL_C_SBIGINT`/`SQL_BIGINT`, and check `ret == 0` as the only success value. Timestamp binds use
  `SQL_C_TYPE_TIMESTAMP` (93) / `SQL_TYPE_TIMESTAMP` (11), columnSize 16, bufferLen 19.
- DataManager uses `XmlReader_sv64.dll` through locally declared `IXmlReader`/`IXmlDoc`/
  `IXmlElement` interfaces (vtable order per REPORT_datareader.md) for wildcard enumeration and
  record attributes. Wildcards, record layouts and log strings come from REPORT_data.md.
- The daemon implements its own `Daemon`-like base (16 virtuals, REPORT_daemon.md §3.1) inside
  `AchievementDaemon.h`, so it does not depend on the ranking-flavoured `blood::Daemon`.

## 5. Build status

`build.bat` is a direct adaptation of ranking's (name, include dirs `BloodLib/Achievement/DataReader`,
libs `ws2_32 odbccp32 advapi32 version user32 gdi32 shell32 shlwapi ole32`, copies the three config
files into `build\`). It compiles every `.cpp` under `src\`. At the time of writing the full build
does **not** succeed because other agents' `src\BloodLib\*.cpp` files are still in progress
(ABI static_asserts, missing packet helpers, etc.); the four translation units owned by this agent
compile with zero errors, and the full build emits no error referring to them and no LNK errors.
Re-run `build.bat` after the framework agent finishes to obtain `build\AchievementDaemon.exe`.

## 6. UNVERIFIED

- UNVERIFIED: exact `CodePage` and `cbMultiByte` of the cert reader's `MultiByteToWideChar`
  (REPORT_db.md §9); implementation uses CP_ACP and `fread` count (both produce the same string for
  the ASCII cert file).
- UNVERIFIED: numeric ODBC statement attributes 7 and 0 (interpreted as concurrency/query timeout);
  raw immediates are kept.
- UNVERIFIED: semantics of `TableHandle+0x28` (`&DAT_0x753AAC`); stored as a void*, unused.
- UNVERIFIED: exact achievement-register subtype union layouts beyond the fields consumed by the
  matching rule (subtype 3 `kill-pc`) and the linkage pass; generic records keep raw bytes so
  event code can use the verified offsets.
- UNVERIFIED: provider friendly name `BnS.AchievementDaemon` (not a literal in the image); only the
  GUIDs and `achievement_%d` instance name are reproduced.
- UNVERIFIED: whether event agent's helper names match the extern declarations; local no-op shims
  keep the build linkable and are marked for reconciliation.
