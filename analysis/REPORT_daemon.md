# REPORT daemon

## 1. Summary

The process entry chain is
`mainCRTStartup (sub_4F774)` → CRT `_tmainCRTStartup`-like `sub_4F5F4` → **`sub_01810` = the real
`main(argc, argv, envp)`** (in module `AchievementDaemon.cpp`, *not* in `CRT.cpp`) → `sub_209B0`
(module attributed to `Memory.cpp`, but it is the framework's `DaemonMain`) → `Daemon_CreateConsole`
(`sub_20860`) → `Daemon_Start` (`sub_21010`) → `Daemon_Run` (`sub_21400`) or
`Daemon_RunAsService` (`sub_21CF0`).  `sub_4F5F4` calls `sub_01810` with
`ecx=argc`, `rdx=argv`, `r8=envp` (assembly `4F6FC..4F709`).

Three process-wide singletons (all confirmed by `who.py data`):

| global RVA | type | set by | meaning |
|---|---|---|---|
| `0x0B7420` | `MemoryManager*` | `sub_25360(0)` in `DaemonMain` (`209B0`), and `sub_25360(0)` again in `Daemon_Run` (`0x21546`) for slot 0 | "static page" memory manager (allocates via `HeapCreate`) |
| `0x0B7428` | `MemoryManager*` | `sub_25360(2)` in `DaemonMain` | **general memory manager** used by every framework `new(file,line)`; vtable call `[mm+0x18]` = allocate, `[mm+0x20]` = allocate-aligned?, `[mm+0x38]` = free |
| `0x0B7418` | `MemoryManager*` | `sub_25360(0)` in `Daemon_Run` | another slot-0 manager, destroyed at the end of `Daemon_Run` |
| `0x0B7990` | `AchievementDaemon*` (stack object created in `sub_01810`) | `Daemon_Ctor` `sub_20DB0` stores `this` | **the daemon object** (confirmed, not a heap allocation) |
| `0x0B77C8` | data manager pointer | `AchievementDaemon_Initialize` stores `sub_0E770(...)` | **data manager** (confirmed) |
| `0x0B77A8` | `AchievementDaemon*` | set in `sub_01810` (`DAT_7b77a8 = local_7a8`) | second daemon pointer used by handlers |
| `0x0B7794` | `bool` perf-enabled flag | `AchievementDaemon_Initialize` | true after `PerfStartProviderEx`+`PerfSetCounterSetInfo` succeed |
| `0x0B77C0`, `0x0B7800` | 64-bit event counters | incremented under `LOCK()` on event construction | ref/timer bookkeeping |
| `0x0B7A08` | `LogNetwork*` media | `sub_01B30`/`sub_253E0` | network log media singleton |
| `0x0CF8F0`, `0x0CF8F8` | perf provider handle, HMODULE advapi32 | `sub_22860`/`sub_22A50` | dynamically loaded perf API |
| `0x0CF900`..`0x0CF958` | function pointers | `sub_22860` | `Perf*` API table |

Initialisation order (all RVA-verified in `AchievementDaemon_Initialize`, `sub_01D00`):
read ODBC connection string from the file named by `config+0x20` (`cert`, max 1000 bytes,
`fopen_s(...,"rb")`) → wide-convert → `sub_1FAC0` (DB init) → `sub_0E770(GetTimerInterval()=1000,
config+0x18 data-path)` stores data manager at `0x0B77C8` → `sub_0F2F0` (load matching rules) →
`sub_14400` (ParseAchievementEvent table init) → perf provider/counterset → perf instance
`achievement_<pid>` at `daemon+0x748` → `AchievementLog` (0x4e8 bytes) at `daemon+0x738` →
`AchievementEventManager` (0x60) at `daemon+0x740` → game channel manager (0x68) at
`daemon+0x758` → manage channel `CRITICAL_SECTION` (0x30) at `daemon+0x768` → load
`achievementd-iplist.xml` into the game channel manager → enqueue `AchievementDaemonStartEvent`
(0x70 bytes, id `0x70d`) into the achievement log.

The daemon main loop is in `Daemon_Run`: after state 3→4 it either runs the simple 600-second
tick loop (`sub_22480`) or the timer-loop (`sub_225D0`) depending on `GetTimerInterval()` (1000,
nonzero ⇒ `sub_225D0`).  `sub_225D0` waits on the stop event with a computed deadline, advances
the TimerQueue, and posts timer callbacks to the IOCP.  Application timers scheduled in
`AchievementDaemon_OnStart`: `CheckPingTimer` every 3000 ms **iff** `config+0x48` (`ping-enable`),
and `UpdatePerfCounter` every 1000 ms unconditionally.  Flush is driven by `AchievementdFlushTimer`
(0x78 bytes, 5000 ms) created in `sub_0AEE0` when the last game session closes.

Service name = `L"BnS AchievementDaemon"` (`vtable+0x08`), display name =
`L"Blade&Soul OuterWorld AchievementDaemon"` (`vtable+0x20`), log tag = `L"achievement-daemon"`
(`vtable+0x10`), name = `L"AchievementDaemon"` (`vtable+0x18`).
Pipe console name = `\\.\pipe\bns_daemon_%08x` (pid).  The literal `L"ACHIEVEMENTD"` exists at
RVA `0x74918` but has **zero code xrefs** (`who.py data 74918`): it is not the service name in
this build (UNVERIFIED: legacy/resource string; see §9).

## 2. Functions

### AchievementDaemon.cpp (12 functions)

| RVA | inferred C++ signature | purpose |
|---|---|---|
| 01810 | `int main(int argc, wchar_t** argv, wchar_t** envp)` | stack-allocates the daemon (≈0x7b0 bytes), ctor `sub_20DB0`, sets derived vtable and the two session-handler vtables, calls `sub_209B0(argc,argv,envp,0)`, then Release/dtor/free |
| 01980 | `AchievementDaemon::~AchievementDaemon()` | calls dtor body `sub_019C0`, returns this |
| 019A0 | `void AchievementGameSessionHandler_SetBaseVtable(void*)` | writes `SessionHandler::vftable` |
| 019B0 | `void* AchievementGameSessionHandler_Create(void*)` | writes base vtable and returns this |
| 019C0 | `void AchievementDaemon::~AchievementDaemon_impl()` | Release at +0xe6 (file `AchievementDaemon.cpp`, line 0x6c), resets vtables, clears singleton `0x0B7990`, closes HANDLE at +0x28 |
| 01A70 | `void PerfCounters_SetValues(AchievementDaemon*)` | calls `PerfSetULongLongCounterValue` (pointer `0x0CF930`) 4 times with values from globals `0x0B77C0`, `0x0B7800`, `0x0B7980`, `0x0B79C0` and counter ids 1..4 |
| 01D00 | `bool AchievementDaemon::initialize()` | the 14-step init described in §1 (line numbers 0xbf..0x127) |
| 02430 | `bool AchievementDaemon::initNetwork()` | `sub_24400(config+0x3c worker-thread)`, `sub_1C000(config+0x28 alert address)`, opens 2 ports with `TrustedPacketBufferHandler` vtable |
| 02560 | `bool AchievementDaemon::onStart()` | logs start; `sub_24A80(1)`, `sub_24A80(2)`; optionally schedules `CheckPingTimer` 3000 ms; schedules `UpdatePerfCounter` 1000 ms; starts pipe console |
| 026B0 | `void AchievementDaemon::shutdown()` | posts `AchievementDaemonStopEvent` (id 0x70e), stops network/log, releases all members at daemon+0x738/0x740/0x758/0x768/0x748, unloads advapi32 |
| 02990 | `void DebugDeleteCriticalSection(CRITICAL_SECTION*)` | logs ref/free and calls `DeleteCriticalSection` |
| 02BB0 | `void AchievementDaemon_CheckEventObjectId(EventObject*)` | logs level 1 line 0x1b4 if `vt+0x20()` returns not 3 and not 5 |
| 02C00 | `void AchievementDaemon::printVersion()` | the `--version` component table (§4) |
| 02D40 | `void FormatWide(wchar_t* dst, const wchar_t* fmt, ...)` | `vswprintf_s(dst,0x100,fmt,...)` |

### Daemon.cpp (16 functions)

| RVA | inferred C++ signature | purpose |
|---|---|---|
| 20860 | `Console* Daemon_CreateConsole()` | run mode 0→service console alloc 0xe8 (`sub_2AF70`), 1→text console alloc 0x8c8 (`sub_2AFF0`), 2→window console alloc 0x118 (`sub_2D040`); else assert `invalid run mode` at line 0x7d |
| 20DB0 | `Daemon::Daemon()` | sets singleton `0x0B7990=this`; initialises offsets +0..+0xe4 (§3); reads version; `sub_21DA0` |
| 20F90 | `Daemon::~Daemon()` (deleting) | clears singleton, resets vtable, closes stop event |
| 20FD0 | `Daemon::~Daemon()` (non-deleting) | same without returning this |
| 21010 | `bool Daemon::start(Console*, bool asService)` | creates config holder (0x20 bytes) + `sub_26580(...,0x80)`, `EventThread` (0x10aa8 bytes via `sub_2B860`), attaches console, calls `sub_21CF0` (service) or `sub_21400` (interactive) |
| 211F0 | `bool Daemon::Reload(const wchar_t*, int)` | RUNNING→RELOADING(9)→`vtable+0x70`→back to 4; logs line 0x16a on failure |
| 21310 | `bool Daemon::Cooldown()` | RUNNING→COOLDOWNING(7)→`vtable+0x78`→COOLDOWNEND(8); logs line 399 on failure |
| 21400 | `bool Daemon::run()` | full life-cycle: state 3, timers, config, network, init/onStart, main loop, shutdown, cleanup |
| 21CF0 | `bool Daemon::runAsService()` | `StartServiceCtrlDispatcherW` with service name from `vtable+0x08` and service main `sub_2D8C0`; error log line 0x1ab |
| 21DA0 | `void Daemon::readVersion()` | `GetFileVersionInfoW`/`VerQueryValueW(L"\\")` → `swprintf_s(L"%d.%d.%d.%d")` into daemon+0x58 |
| 21F20 | `void Daemon::setCwdToExeDir()` | `_wsplitpath_s` + `swprintf_s(L"%s%s")` + `SetCurrentDirectoryW` (mode 0 only) |
| 22000 | `void Daemon::selectNetworkAddresses()` | enumerates local adapters, picks internal/public IPv4 by priority (10/8=3, 172.16/12=2, 192.168/16=1), rejects 169.254/16, 127/8, 224/4+, writes strings at +0x29c/+0x2c8 and numbers at +0x2c4/+0x53 |
| 22480 | `void Daemon::timerLoopSimple()` | waits to next wall-clock 10-minute boundary (`_mktime64` with tm_min=tm_sec=0, +600 s steps), `WaitForSingleObject(stopEvent, ms)` |
| 225D0 | `void Daemon::timerLoop(TimerQueue*)` | computes deadline from `GetTimerInterval()`, waits on stop event, drains timer queue, posts each timer to IOCP, 2 missed 10-min ticks → shutdown |
| 22830 | `void Daemon_FormatPath(wchar_t*, const wchar_t*, ...)` | `vswprintf_s(dst,0x208,fmt,...)` (used for config path) |
| 22C00 | `uint RefCntHistory_Add(history*, opcode, tag, file, line)` | appends a 0x20-byte record; checks `count <= max` |

### DaemonConfig.cpp / config loader

| RVA | inferred C++ signature | purpose |
|---|---|---|
| 02A10 | `bool AchievementDaemon::reload(const wchar_t*, int)` | load new config via `sub_25E50`, copy fields +0x54/+0x44, free old config, reload IP list, create a default `achievementd-iplist.xml` if missing |
| 25E50 | `void* DaemonConfig_Load(const wchar_t* tag, const wchar_t* path, ...)` | loads `XmlReader_sv64.dll`, `XmlConfigDef` table at 0x0B4FC0, 23 defs, packed size **0x60**, section `"achievementd"`-like tag passed by caller |
| 26240 | `void DaemonConfig_PrintAll(const void* config)` | iterates the 23 defs, logs each option with type-specific format (§4) |
| 264D0 | `void DaemonConfig_FormatPath(wchar_t*, const wchar_t*, ...)` | `vswprintf_s(dst,0x30c,fmt,...)` |

### UpdatePerfCounter.cpp (6 functions)

| RVA | inferred C++ signature | purpose |
|---|---|---|
| 20750 | `void PrintUsage(const wchar_t* exe)` | prints the CLI usage block and `exit(1)` |
| 22860 | `bool PerfCounters_LoadApi()` | `LoadLibraryW(L"advapi32.dll")`, 12 `GetProcAddress` calls into `0x0CF900..0x0CF958` |
| 22A50 | `bool PerfCounters_Initialize(GUID* provider)` | `PerfStartProviderEx`, `PerfSetCounterSetInfo` with the single 0xA8-byte counterset at 0x0B6510 |
| 22B80 | `void PerfCounters_Unlock(Lock*)` | assert + `LeaveCriticalSection` |
| 230B0 | `LogNetworkMedia* LogNetworkMedia_Ctor(obj, path, codepage)` | 0x168-byte media object, critical sections, spins |
| 231A0 | `LogNetworkMedia* LogNetworkMedia_Dtor(obj)` | calls `sub_231C0`, returns this |

### LogNetwork.cpp (2 functions)

| RVA | inferred C++ signature | purpose |
|---|---|---|
| 01B30 | `bool AchievementDaemon::initLog(const wchar_t*, DWORD, ...)` | loads config into `daemon+0x728`, sets cwd, sets log-level bounds on media `0x0B7808`, creates `AchievementLog` (0x508) at `+0x730`, creates network media (0x168) at `0x0B7A08`, `Log_AddMedia` ×3 |
| 254F0 | `void LogNetwork_ReleaseMedia()` | walks 0xe8..0x160 of the network media, `RefCnt_Release` each, leaves CS |

### Memory.cpp / MemoryManager.cpp / RefCntObject.cpp / DataReaderLib_StlMemory.h

| RVA | inferred C++ signature | purpose |
|---|---|---|
| 209B0 | `int DaemonMain(int argc, wchar_t** argv, wchar_t** envp, void*)` | memory managers, `--version`, exe dir, run mode, CLI parse, `Daemon_CreateConsole`, `Daemon_Start` |
| 25360 | `MemoryManager* MemoryManager_Create(int section)` | vtable `0x792DD0`, `HeapCreate(0,0,0)`, calls `[vt+8](section,0)` |
| 253E0 | `LogNetworkMedia* LogNetwork_Ctor(obj)` | vtable `0x7911A8`, CS init, sets singleton `0x0B7A08` |
| 25490 | `LogNetworkMedia* LogNetwork_Dtor(obj)` | calls `sub_254F0`, deletes CSs |
| 2FAD0 | `bool PagePoolManager_Init(size, max)` | size must be a power of two, 0x400 ≤ size ≤ max |
| 2FBC0 | `void* PagePoolManager_Alloc(manager)` | `VirtualAlloc(0, page, 0x3000, PAGE_READWRITE)`, bump pointer |
| 2FC50 | `void StaticPageVtbl_Set(obj)` | vtable `0x7949E0` |
| 2FC60 | `bool StaticPageMemory_Init(obj, base, owner)` | base+0x800 end, base+0x250 free pointer |
| 2FD00 | `void* StaticPageMemory_Alloc(obj, size, file)` | 16-byte aligned bump; on exhaustion falls back to `owner->[vt+0x18]` |
| 2FDB0 | `void StaticPageMemory_FreeCheck(obj, ptr)` | if out of range calls `owner->[vt+0x38]` |
| 2FDE0 | `PagePoolManager* PagePoolManager_Ctor(obj)` | vtable `0x794CF8`, init |
| 22CA0 | `void RefCntHistory_Dump(history*, RefCntObject*)` | `[refcnt-history]` dump of up to `history.max` 0x20-byte records |
| 22F40 | `void RefCntHistoryMedia_Dtor(obj)` | vtable `0x790BF0`, deletes CS |
| 013D0 | `RefCntObject::RefCntObject()` | vtable `0x74D60`, OR tag with 0xf0, asserts refcount==0 |
| 01460 | `RefCntObject::operator delete(void*)` | asserts `DO NOT USE DELETE on RefCntObject` |
| 014C0 | `int RefCnt_Release(RefCntObject*, file, line)` | decrements +0xc, records history (op=2), calls `vt+8` when 0 |
| 066C0 | `int RefCnt_AddRef(RefCntObject*, file, line)` | increments +0xc, records history (op=1) |
| 015B0/015C0/015E0 | vtable thunks | release-with-history / delayed-release / delete-and-free |
| 01630/01660 | `Timer::Timer()` | vtable `0x74D88`, timer slot -1, calls RefCntObject ctor |
| 01650 | `int Timer::GetTypeId()` | returns 5 |
| 016B0 | `AchievementCounterSet::~AchievementCounterSet()` | vtable `0x74EA8`, calls `PerfDeleteInstance` (`0x0CF920`) |
| 01700/01710/01720/01730 | `Daemon::GetLogTag/GetName/GetServiceName/GetDescription()` | `L"achievement-daemon"`, `L"AchievementDaemon"`, `L"BnS AchievementDaemon"`, `L"Blade&Soul OuterWorld AchievementDaemon"` |
| 01740/01750/01760 | `Daemon::GetTimerInterval()/GetTimerMaxTime()/GetMaxThreadCount()` | 1000 ms, 20 s, 0x81 (129) |
| 01770 | `FlushTimer_Callback(Timer*)` | `sub_0BDB0(channel manager, check-ping-time)` then reschedule 3000 ms |
| 017C0 | `UpdatePerfCounter::GetCounterId()` | returns 130 (0x82) |
| 017D0 | `UpdatePerfCounter::OnTimer(Timer*)` | `sub_01A70(daemon)` then reschedule 1000 ms |

### StringBuilder.cpp (13 functions, the AchievementLog implementation)

| RVA | inferred C++ signature | purpose |
|---|---|---|
| 09AA0 | `AchievementLog::AchievementLog()` | vtable `0x7B060`-ish; CS; buffers 8000 wchar (`sub_[mm+0x20]`) and 0x3e8000 bytes (`[mm+0x20]`); CreateEvent |
| 09BF0/09C10 | dtor / destructor body | frees both buffers, closes event, deletes CS |
| 09CD0 | `AchievementLog::Initialize(DWORD codepage, const wchar_t* logPath)` | PathCombine(logPath,"event"), save codepage, open file, `sub_265F0` start thread |
| 09D70 | `AchievementLog::Flush()` | `sub_26700(log, handle, 5000, 1, 1)`, timestamp updates |
| 09E10 | `AchievementLog::PushEvent(EventObject*)` | CS + push to +0x58 list + SetEvent(+0x78) |
| 09E70 | `AchievementLog::CreateDirectoryTree(path)` | recursive `_wsplitpath_s`/`CreateDirectoryW` |
| 0A000 | `AchievementLog::MakeFileName(SYSTEMTIME*)` | `%sachievement-event(%04d%02d%02d-%02d%02d%02d,%05d)%04d%02d%02d-%02d.log` |
| 0A100 | `AchievementLog::Run()` | thread loop: wait event 1000 ms, drain queue, write/rotate |
| 0A2A0, 28C50, 28C90, 28D10 | helpers | buffer/list/file helpers of the same class (UNVERIFIED exact names) |

### CRT / service console (glue)

| RVA | inferred C++ signature | purpose |
|---|---|---|
| 4F774 | `mainCRTStartup()` | VS2010 startup |
| 4F5F4 | `_tmainCRTStartup()` | calls `sub_01810(argc,argv,envp)` at 4F709 |
| 4F320 | `__security_check_cookie` | stack cookie check |
| 4F8E4 / 4F900 | `memset` / `__chkstk` | compiler helpers |
| 2D750 | `ServiceConsole::SetInstance(obj)` | store console singleton `0x0B7648` |
| 2D7D0/2D830 | `ServiceConsole::ReportStatus(code)` | `SetServiceStatus` helpers |
| 2D8C0 | `void ServiceMain()` | scans `--conf`, `RegisterServiceCtrlHandlerW(name,handler)`, reports START_PENDING, calls `Daemon_Run` |
| 2DA50..2DB00 | service report/handler helpers | `vswprintf_s` + report |
| 2DB80 | `wchar_t* LastErrorString()` | `%s (0x%x)` |
| 2DC30 | `void ServiceConsole_Print(bool isError, wchar_t*)` | log/`wprintf` |
| 2DD60 | `bool InstallService(postfix, confdir)` | `OpenSCManagerW`, `CreateServiceW` with `--conf=%s`, error strings |
| 2DFE0 | `bool UninstallService(postfix)` | `OpenServiceW`, `ControlService(SERVICE_CONTROL_STOP)`, `DeleteService` |
| 2E270/2E280/2E2D0 | vtable thunks | service console destructor helpers |

## 3. Data structures

### 3.1 Daemon vtable — base `0x090600`, derived `AchievementDaemon` `0x074EB8`

Base vtable (dumped from the image): slot 0 = `sub_20F90` (destructor); slots 1..14 = `sub_4F340`,
a jump to MSVCR100 `_purecall` (i.e. pure virtual); slot 15 = `sub_4D190`, a function that simply
returns `true` (default non-pure implementation).  This is a **16-slot** vtable, unlike the
ranking build's 16 slots with a different meaning for slot +0x38.

| slot | offset | base default | `AchievementDaemon` override | meaning |
|---|---|---|---|---|
| 0 | +0x00 | `sub_20F90` dtor | `sub_01980` dtor | destructor |
| 1 | +0x08 | pure | `sub_01720` | `GetServiceName()` → `L"BnS AchievementDaemon"` |
| 2 | +0x10 | pure | `sub_01700` | `GetLogTag()` → `L"achievement-daemon"` |
| 3 | +0x18 | pure | `sub_01710` | `GetName()` → `L"AchievementDaemon"` |
| 4 | +0x20 | pure | `sub_01730` | `GetDescription()` → `L"Blade&Soul OuterWorld AchievementDaemon"` |
| 5 | +0x28 | pure | `sub_01740` | `GetTimerInterval()` → 1000 (ms) |
| 6 | +0x30 | pure | `sub_01750` | `GetTimerMaxTime()` → 20 (s) |
| 7 | +0x38 | pure | `sub_02C00` | `PrintVersion()` (in ranking this slot is `getWorkerThreadCount`) |
| 8 | +0x40 | pure | `sub_01B30` | `initLog()` |
| 9 | +0x48 | pure | `sub_4D190` (returns true) | `setStatus(int)` — derived uses the no-op default |
| 10 | +0x50 | pure | `sub_01D00` | `initialize()` |
| 11 | +0x58 | pure | `sub_02430` | `initNetwork()` |
| 12 | +0x60 | pure | `sub_02560` | `onStart()` |
| 13 | +0x68 | pure | `sub_026B0` | `shutdown()` |
| 14 | +0x70 | pure | `sub_02A10` | `reload(file, kind)` |
| 15 | +0x78 | `sub_4D190` (returns true) | `sub_4D190` | `cooldown()` — default no-op |

Other vtables used by this area: `AchievementCounterSet` `0x074EA8` (slot 0 `sub_016B0`
destructor); `AchievementdFlushTimer` `0x07B328` (Timer + DynamicEventObject, slots 4–7 =
`sub_0AC40`, `sub_0AC50`, `sub_0AC30`, `sub_0AC30`, slot 8 `sub_18610`); `UpdatePerfCounter`
`0x074FD8` (slots 4 `sub_017C0`, 5 `sub_017D0`, 6/7 `sub_4D010`, 8 `sub_18610`).

### 3.2 Daemon object layout (byte offsets, from `sub_20DB0`, `sub_21400`, `sub_01D00`)

| offset | type | meaning |
|---|---|---|
| +0x00 | vptr | `AchievementDaemon::vftable` (stack object) |
| +0x08 | `Console*` | console media (text/window/service), created by `sub_20860` |
| +0x10 | `Log*` | log object, created in `Daemon_Run` by `Log_Create` `sub_1CB10` |
| +0x18 | void* | extra handle passed to `sub_24C60` (perf/IOCP related) |
| +0x20 | `int32` | daemon state: 1 stopped/initial, 2 stopping, 3 starting, 4 running, 6 cooldown, 7 cooldowning, 8 cooldown-end, 9 reloading |
| +0x28 | `HANDLE` | stop event, created in `Daemon_Run` (`CreateEventW(0,0,0,0)`) |
| +0x30 | `DWORD` | `GetTickCount()` at start of `Daemon_Run` |
| +0x38 | `ULONGLONG` | `GetTickCount64()` base (uptime) |
| +0x40 | `int32` | loop counter reset to 0 in `Daemon_Run` |
| +0x48 | `__time64_t` | daemon start time (log file naming) |
| +0x53 | `in_addr` | internal IPv4 address |
| +0x58 | `wchar_t[20]` | version string from the PE version resource |
| +0x5e..0x297 | `wchar_t[0x104]`-ish | misc (hostname starts at +0x98, see below) |
| +0x98 | `wchar_t[256]` | hostname (`sub_22000`) |
| +0x29c | `wchar_t[20]` | public address string |
| +0x2c4 | `in_addr` | public IPv4 |
| +0x2c8 | `wchar_t[20]` | internal address string |
| +0x2f0 | `wchar_t[0x104]` | config file/directory (CLI `--conf`, default exe dir + `achievementd.config.xml`) |
| +0x3f8 | `wchar_t[0x104]` | exe directory (set from `GetModuleFileNameW`) |
| +0x700 | `uint32` | configured internal-IP mask |
| +0x708 | `uint32` | configured public-IP mask |
| +0x710 | `uint16` byte flags | `+0x711` = "use configured IP" (checked in `sub_22000`) |
| +0x718 | `TimerQueue*` | timer queue, created in `Daemon_Run` (alloc 0x78 via `sub_27BD0`) |
| +0x720 | `CRITICAL_SECTION*` | timer/IOCP lock, alloc 0x50, `SpinCount=1000`, fields `+0x48=1000`, `+0x4c=10000` |
| +0x728 | packed config* (0x60 bytes) | loaded by `initLog`, printed by `DaemonConfig_PrintAll` |
| +0x730 | `LogNetworkMedia*` | file log media, 0x508 bytes (`AchievementLog`) |
| +0x738 | `AchievementLog*` | achievement event log, 0x4e8 bytes |
| +0x740 | `AchievementEventManager*` | 0x60 bytes |
| +0x748 | `AchievementCounterSet*` | perf counter instance, 0x10 bytes |
| +0x750 / +0x758 | embedded channel objects | game channel at +0x750, game channel manager at +0x758 (0x68 bytes) |
| +0x760 / +0x768 | manage channel / `CRITICAL_SECTION*` | +0x768 = 0x30-byte CS |
| +0x778 / +0x780 | `Port*` | game port (internal-port), manage port (manage-port) |

Object size ≥ 0x790; `sub_01810` reserves ≈0x7b8 bytes on the stack.

### 3.3 Packed configuration object (size 0x60)

Offsets verified from the `XmlConfigDef` table at `0x0B4FC0` (23 entries × 0x28 bytes;
`XmlConfigDef = {int64 offset; wchar_t* name; uint32 type; uint32 flags; void* default;
wchar_t* description;}`) and from the field accesses in the code.

| off | key | type | flags | default | description (verbatim) |
|---|---|---|---|---|---|
| 0x00 | root-path | 7 (wide string) | 1 required | NULL | `full root path` |
| 0x08 | config-path | 7 | 1 | NULL | `full config path` |
| 0x10 | log-path | 7 | 1 | NULL | `full log path` |
| 0x18 | data-path | 7 | 1 | NULL | `full data path` |
| 0x20 | cert | 8 (ANSI string) | 1 | NULL | `certification file path` |
| 0x28 | alert-send-address | 6 (IP:port) | 0 | 0 | `alert log send address (ip:port)` |
| 0x30 | log-codepage | 1 (int32) | 1 | 0 | `log file codepage, write numeric value only. etc) CP_ACP(0, default), CP_949(949), CP_UTF8(65001)` |
| 0x34 | internal-port | 1 | 0 | **22200** | `daemon internal access port` |
| 0x38 | manage-port | 1 | 0 | **32200** | `ManagementDaemon access port` |
| 0x3c | worker-thread | 1 | 0 | 0 | `0 is system recommend` |
| 0x40 | dump-type | 1 | 0 | **2** | `0: no dump, 1: minimal dump, 2: full dump(default)` |
| 0x44 | check-ping-time | 1 | 0 | **30000** | (Korean) `default:30000 (30sec)` |
| 0x48 | ping-enable | 4 (bool byte) | 0 | **1 (yes)** | (Korean) `default:yes` |
| 0x49 | disconnect-when-ping-timeout | 4 (bool) | 0 | **1 (yes)** | (Korean) `default:yes` |
| 0x4c | event-thread | 1 | 0 | 0 | `0 is system recommend` |
| 0x50 | max-pc-count | 1 | 0 | **400000** | `max pc count (total universe), default:400,000` |
| 0x54 | update-cycle | 1 | 0 | **3000** | `update cycle (db/client), default:3000ms` |
| 0x58 | log-register-change | 4 (bool) | 0 | **0 (no)** | `if set y, log when register updated` |

Group headers (offset = -1) at indices 0, 5, 7, 14, 21: `path`, `certification`,
`network configuration`, `system configuration`, `debug configuration`.
The loader receives def count **0x17** (23) and struct size **0x60** (`showfn 260D8/260CF`).

### 3.4 Memory sizes and ref-count rules

* Framework `new` = `mm->[vt+0x18](mm, size, file, line)`.  Sizes actually observed in this area:
  `0x10` perf counter set, `0x30` CRITICAL_SECTION, `0x38` CheckPingTimer/UpdatePerfCounter,
  `0x60` event manager, `0x68` channel manager, `0x70` start/stop event, `0x78` flush timer,
  `0x78` timer queue, `0x50` timer lock, `0x4e8` AchievementLog (both in Initialize and initLog),
  `0x508` log file media, `0x168` network log media, `0x20` config holder, `0xe8/0x8c8/0x118`
  consoles (alloc via `mm->[vt+0x18]` with `src\Daemon.cpp` file, lines 0x74/0x78/0x7a).
  `sub_09AA0` additionally allocates `8000` wchars and `0x3e8000` bytes via `mm->[vt+0x20]`.
* `RefCntObject` layout: +0x00 vptr, +0x08 tag (u32, OR'ed with 0xf0 at construction), +0x0c
  refcount (i32), +0x10 history pointer.  `RefCnt_AddRef(obj,file,line)` /
  `RefCnt_Release(obj,file,line)` are the only legal ways to change the count; `delete` asserts.
  History records are 0x20 bytes: `time64, file*, line, newref, opcode(u8 at +0x1a), threadId(+0x14)`.
  opcodes: 1 = addref, 2 = delref.

## 4. Externally visible behaviour

### CLI (`DaemonMain`, `sub_209B0`, assembly verified)

`--version` is checked **first**, across all arguments, with `_wcsicmp`; if found:

```
<GetDescription()>\n
<GetName()> service <version(+0x58)> / PlatformBinary server 0.0.210.359\n
<PrintVersion component table>
```

then `exit(0)`.  The format string is `L"%s %s %s / PlatformBinary server %s\n"`; the 4th
argument is the literal `L"0.0.210.359"`, the 3rd is the PE-file version string at daemon+0x58.

If `GetConsoleWindow()==NULL` → run mode **0** (service) and the rest of the CLI is **not
parsed**.  Otherwise run mode defaults to **2** (window console) and each argument is compared
case-insensitively:

* `--help` → `PrintUsage` (`sub_20750`) which prints and `exit(1)`;
* `--text` → mode 1; `--window` → mode 2;
* `--install [<postfix>] [<confdir>]` → `InstallService(argv[i+1], argv[i+2])`, `exit(0)`;
* `--uninstall [<postfix>]` → `UninstallService(argv[i+1])`, `exit(0)`;
* `--conf...` → `_wcsnicmp(arg,L"--conf",6)==0`, stores `arg + 2 + 6*2` = `arg+14` wchars
  (i.e. accepts `--conf=<path>`) into the config path at daemon+0x2f0 (`sub_22830` uses count 0x208);
* `--window-exitcmd` is **listed in usage but has no parser case** — rejected as unknown.
* anything else → `PrintUsage`, `exit(1)`.

`PrintUsage` prints verbatim:

```
Usage: %s [<option>]\n
      --help\n        : this screen.\n
      --version\n        : version.\n
      --window\n        : window console mode. DEFAULT\n
      --window-exitcmd\n        : window console mode and exit cmd\n
      --text\n        : text console mode.\n
      --install [<postfix>] [<confdir>]\n
        : install service [with service name <postfix>] [with config dir <confdir>].\n
      --uninstall [<postfix>]\n        : uninstall service [with service name <postfix>].\n
```

### `--version` component table (`sub_02C00`, exact values from assembly)

```
packet achievement-game 9.0
packet achievement-manage 4.0
lib xmlreader 13.0
lib datareader 32.0
property creature 243.0
data <name lowercased> <w16 at +0xa>.<w16 at +0xc>     (21 data tables)
security cert 6.0
event achievement 24.0
```

The 21 data names and versions (RVA 0x00AA4F8..0x00AA598, object+0x00 name pointer,
object+0x0a/+0x0c version words): achievement 0.14, achievement-register 0.31,
bossnpc 0.16, difficulty-type 0.2, effect 0.237, faction 0.19, fielditem 0.56, filter 0.58,
item-brand 0.3, item 1.310, itemtransformrecipe 0.26, npc 0.232, quest 1.256, skill3 3.225,
skill-inheritance 0.3, skill-training-room-group 0.6, skill-training-room-subject 0.5,
skillvariation3 1.4, teleport 0.20, tendency-field 0.7, zoneenv2 0.34.
Format string: `L"data %s %d.%d\n"`.

### Service install / uninstall / service main

* `InstallService(postfix, confdir)` (`sub_2DD60`): service key = `GetServiceName()+postfix`,
  display name = `GetDescription()+postfix`.  Builds the command line as
  `<module path> --conf=<confdir>` via `swprintf_s(L" --conf=%s")` appended to the exe name,
  then `OpenSCManagerW(0,0,0xF003F)`, `CreateServiceW(..., 0xF01FF, SERVICE_AUTO_START(2),
  SERVICE_ERROR_NORMAL(3), ..., binaryPath, ...)`; prints `[%s] was registered.\n` or
  `CreateService failed - %s\n` / `OpenSCManager failed - %s\n`.
* `UninstallService(postfix)` (`sub_2DFE0`): `OpenSCManagerW`, `OpenServiceW`,
  `ControlService(SERVICE_CONTROL_STOP=1)`, waits with `QueryServiceStatus` + `Sleep(1000)` while
  state==3, prints `Stopping [%s]...`, `.`, then `DeleteService`, prints
  `[%s] was unregistered.\n` or errors.
* `ServiceMain` (`sub_2D8C0`, registered with `StartServiceCtrlDispatcherW` in `sub_21CF0`):
  re-parses the service command line for `--conf`, `RegisterServiceCtrlHandlerW(serviceName,
  handler)`, reports SERVICE_START_PENDING (`dwServiceType=0x10`), then calls `Daemon_Run`.

### Pipe console / daemon-level command dispatch

`sub_2B660` (PipeConsole.cpp) walks queued console commands, compares the wide string exactly
(13 and 11 wchars): `"cooldown-req"` → `Daemon_Cooldown` (`sub_21310`),
`"reload-req"` → `Daemon_Reload` (`sub_211F0`, with the command string as `what`).  Window console
calls the same two functions from `sub_2CFF0`/`sub_2D020`.  Named pipe created by `sub_2C760`:
`\\.\pipe\bns_daemon_%08x` with `GetCurrentProcessId()`, 4 instances, `CreateNamedPipeW` flags
`0x40000003`, 0x2000-byte in/out buffers, timeout 5000 ms.

### Log / alert wiring

`AchievementDaemon::initLog` (`sub_01B30`) loads the config into `daemon+0x728`, calls
`SetCurrentDirectoryW(root-path)`, writes log level bounds at `0x0B7808+0x218/+0x21c`
(default 3/0x105, or 7/0x147 when `config+0x40 dump-type >= 0`), configures the file logger with
`config+0x10` (log-path) and `config+0x30` (log-codepage), and adds three log media: console,
`AchievementLog` at `daemon+0x730`, network log media at `0x0B7A08`.  `Daemon_Run` calls
`sub_1C180(0x0CF710)` (alert sender shutdown) and `sub_1CCF0()` during cleanup.  IP-address
selection logs (level 0, `src\Daemon.cpp`): line 0x349
`"[%s], internal address is not found; set public address"` and line 0x34d
`"[%s], public address is not found"`.

### Performance counters

Provider GUID (16 raw bytes at `0x0A44E0`): `{EA3D7D6E-BD70-4047-AB90-4226FC249037}`.
Counterset GUID (at `0x0A44F0`): `{A1504AEA-3870-4529-B5F9-5B20B5348180}`.  Counterset info
at `0x0B6510` (size 0xA8) declares 4 counters (dword at +0x10 = 4), descriptor size 8/0x64 etc.
Instance name = `achievement_<GetCurrentProcessId()>` (`L"achievement_%d"`, `vswprintf_s` into a
256-wchar buffer).  The 4 counter values written every 1000 ms come from globals
`0x0B77C0`, `0x0B7800`, `0x0B7980`, `0x0B79C0` via `PerfSetULongLongCounterValue`
(`sub_01A70`, ids 1..4).  Provider name string `BnS.AchievementDaemon` was not located as a
literal in this binary (UNVERIFIED: comes from the counter GUID registration/registry).

### Startup / shutdown log lines (verbatim; tag is baked in as `achievement-daemon` / `config`)

| source line | level | format |
|---|---|---|
| `AchievementDaemon.cpp:0xbf` | 0 | `[achievement-daemon], cannot execute, error:%d` |
| `AchievementDaemon.cpp:0xd0` | 0 | `[achievement-daemon], failed to initialize db, dbId:%d` |
| `AchievementDaemon.cpp:0xd7` | 0 | `[achievement-daemon], failed to initialize data manager.` |
| `AchievementDaemon.cpp:0xdd` | 0 | `[achievement-daemon], failed to load matching-ruledata.` |
| `AchievementDaemon.cpp:0xeb` | 0 | `[perf-counter], cannot initialize performance counter` |
| `AchievementDaemon.cpp:0xf4` | 0 | `[perf-counter], cannot create performance counter instance, name:%s` |
| `AchievementDaemon.cpp:0xf8` | 0 | `[perf-counter], cannot initialize performance counter instance, name:%s` |
| `AchievementDaemon.cpp:0xfe` | 0 | `[achievement-daemon], failed to initialize achievement log` |
| `AchievementDaemon.cpp:0x105` | 0 | `[achievement-daemon], failed to initialize achievement event manager` |
| `AchievementDaemon.cpp:0x10c` | 0 | `[achievement-daemon], cannot create achievement-game channel manager` |
| `AchievementDaemon.cpp:0x113` | 0 | `[achievement-daemon], cannot create achievement-manage channel manager` |
| `AchievementDaemon.cpp:0x11b` | 0 | `[achievement-daemon], cannot load ip list, filename:%s` |
| `AchievementDaemon.cpp:0x130` | 0 | `[achievement-daemon], failed to initialize network.` |
| `AchievementDaemon.cpp:0x13c` | 0 | `[achievement-daemon], cannot open achievement-daemon port, port:%d` |
| `AchievementDaemon.cpp:0x144` | 0 | `[achievement-daemon], cannot open achievement-manage port, port:%d` |
| `AchievementDaemon.cpp:0x148` | 1 | `[achievement-daemon], network initialize ok.` |
| `AchievementDaemon.cpp:0x14e` | 1 | `[achievement-daemon], start` |
| `AchievementDaemon.cpp:0x197` | 1 | `[achievement-daemon], shutdown` |
| `AchievementDaemon.cpp:0x1a2` (in reload) | 0 | `[achievement-daemon], cannot load ip list, filename:%s` |
| `AchievementDaemon.cpp:0x1b4` | 1 | `[achievement-daemon], unknown event object id, id: %d, object: %p` |
| `Daemon.cpp:0x1e3` | 1 | `[%s], Starting, daemon: %s, version: %s, desc: %s` |
| `Daemon.cpp:0x1e4` | 1 | `[%s], Network Configuration, daemon: %s, hostname: %s, public: %s, internal: %s` |
| `Daemon.cpp:0x1ee` | 0 | `[%s], initialize error, daemon: %s` |
| `Daemon.cpp:0x1f9/0x1fe` | allocations | timer queue / lock |
| `Daemon.cpp:0x203` | 0 | `[%s], network initialize error, daemon: %s` |
| `Daemon.cpp:0x20a` | 0 | `[%s], onStart fail, daemon: %s` |
| `Daemon.cpp:0x212` | 1 | `[%s], start, daemon: %s, version: %s, loading time: %I64d` |
| `Daemon.cpp:0x21a` | 1 | `[%s], stop, daemon: %s, version: %s` |
| `Daemon.cpp:0x3e0` (=0x3e0) | 1 | `[%s], no wait; wait interval is less than threshold, wait: %d, threshold: %d` |
| `Daemon.cpp:0x16a` / 399 | 0 | `[%s], reload failed; not running` / `[%s], cooldown failed; not running` |
| `Daemon.cpp:0x1ab` | 0 | `[%s], service control dispatcher faild, daemon: %s, code: %s` |
| `DaemonConfig.cpp:0x84` | 1 | `[%s], ==== %s ====` |
| `DaemonConfig.cpp:0x8d/0x8e/0x8f/0x90/0x94/0x9c/0xa4` | 1 | `[%s], %s : %d` / `: %I64d` / `: %f` / `: yes|no` / `: IP` / `: %s` (wide) / `: %s` (converted ANSI, cert) |

## 5. Algorithms

`AchievementDaemon_Initialize` (pseudocode, order preserved):

```
cert = config->cert;  time(NULL)
if (!cert) { err = 2; goto fail_clear; }
if (fopen_s(&f, cert,"rb") || !f || fread(buf,1,1000,f) < 1) { err = 3; goto fail_clear; }
fclose(f); wide = MultiByteToWideChar(CP_ACP,0,buf,...)
if (!AchievementDB_Init(wide)) { log(0,0xd0,...); return false; }   // sub_1FAC0
if (flag & 1 && daemon->field_0x298 == 0) { daemon->field_0x298 = daemon->publicIp;
                                          wcsncpy(daemon->internalStr, daemon->publicStr, 20); }
DaemonConfig_PrintAll(config)                                         // sub_26240
dataMgr = DataManager_Create(daemon->GetTimerInterval() /*1000*/, config->dataPath);
g_dataManager = dataMgr; if (!dataMgr) fail(0xd7);
if (!DataManager_LoadMatchingRules(g_dataManager)) fail(0xdd);
ParseAchievementEvent_Init();                       // sub_14400
if (!g_perfEnabled) { if (PerfCounters_LoadApi() && PerfCounters_Initialize(&providerGuid))
                        g_perfEnabled = true; else log(0,0xeb); }   // NOTE: failure is non-fatal
FormatWide(instance, L"achievement_%d", GetCurrentProcessId());
counterSet = new(AchievementDaemon.cpp,0xf1,0x10) AchievementCounterSet;
daemon->counterSet = counterSet;
if (!counterSet || PerfCreateInstance(provider,guid,instance,0)==0) log(0,0xf4/0xf8);
achLog = new(...,0xfb,0x4e8) AchievementLog;
if (!AchievementLog_Initialize(achLog, config->logCodepage, config->logPath)) fail(0xfe);
evtMgr = new(...,0x102,0x60) AchievementEventManager;
if (!AchievementEventManager_Init(evtMgr, config->eventThread, config->maxPcCount)) fail(0x105);
gameMgr = new(...,0x109,0x68) ChannelManager;
manageLock = new(...,0x110,0x30) CRITICAL_SECTION; InitializeCriticalSection(manageLock);
PathCombineW(file, config->configPath, L"achievementd-iplist.xml");
if (!ChannelManager_LoadIps(gameMgr,file)) { log(0,0x11b,file);
    if (_wstat64i32(file,&st) != 0) ChannelManager_CreateDefaultIps(file); return false; }
ChannelManager_Init(gameMgr);
ev = new(...,0x123,0x70) AchievementDaemonStartEvent; ev->ref=1; ev->tag=...; ev->time=time(NULL);
ev->eventId = 0x70d; ev->name = ...; InterlockedIncrement(&g_count1); InterlockedIncrement(&g_count2);
AchievementLog_PushEvent(achLog, ev); RefCnt_Release(ev, file, 0x127); return true;
```

`Daemon_Run` (`sub_21400`): `srand(time)`; `sub_28990`, `sub_274A0`; create stop event;
`sub_27750`; `sub_2A9E0`; state=3; `Log_Create`; if mode==0 `setCwdToExeDir`; `initLog()`;
`selectNetworkAddresses()`; log "Starting" (0x1e3) and "Network Configuration" (0x1e4);
`initialize()`; reset tick counters; create timer queue (0x78) and TimerQueue_Init(interval=1000,
max=20*(1000/1000)+1=21); create lock (0x50); `sub_24C60(config)`; `initNetwork()`;
`setStatus(4)`; log "start" (0x212); if interval==0 → `timerLoopSimple()` else
`timerLoop(timers)`; log "stop" (0x21a), `setStatus(2)`, `shutdown()`, `setStatus(1)`,
log "stopped"; free timer lock, timer queue, config, log, console; return true.

`DaemonMain` (`sub_209B0`): `GetSystemInfo` → page size/CPU count/granularity globals;
`sub_1EDC0`; create two memory managers (section 0 and 2); assert daemon singleton exists;
scan for `--version`; `GetModuleFileNameW`/PathRemoveFileSpecW/PathAddBackslashW → daemon+0x2f0;
`GetConsoleWindow()` → run mode 0 or 2; parse CLI; `CreateConsole(runMode)`;
`Daemon_Start(console, runMode != 0)`.

## 6. Constants, enums, result codes, strings

* Daemon states: 1 STOPPED, 2 STOPPING, 3 STARTING, 4 RUNNING, 6 COOLDOWN, 7 COOLDOWNING,
  8 COOLDOWNEND, 9 RELOADING.
* Run modes: 0 service (no console), 1 text console (0x8c8-byte object), 2 window console
  (0x118-byte object), 0xe8-byte service console.
* Timers: GetTimerInterval=1000 ms, GetTimerMaxTime=20 s ⇒ 21 queue slots; CheckPingTimer
  3000 ms; UpdatePerfCounter 1000 ms; AchievementdFlushTimer 5000 ms; 10-minute (600 s)
  coarse tick; pipe-console connection timeout 5000 ms; IO worker thread join 3000 ms.
* Service name `BnS AchievementDaemon`, display `Blade&Soul OuterWorld AchievementDaemon`,
  version `0.0.210.359` (PlatformBinary), log tag `achievement-daemon`.
* Config file `achievementd.config.xml`, IP list `achievementd-iplist.xml`; built-in default IP
  list at RVA `0x79C10` (`<?xml version='1.0' encoding='UTF-8'?>\n<cluster-list>\n ... ip='70.1.2.117'
  cluster-id='1'/ ... cluster-id='10001' ...`).
* Perf instance format `achievement_%d`; provider/counterset GUIDs in §4.
* Key ASCII strings: `advapi32.dll`, `PerfStartProviderEx`, `PerfStopProvider`,
  `PerfSetCounterSetInfo`, `PerfCreateInstance`, `PerfDeleteInstance`,
  `PerfSetULongCounterValue`, `PerfSetULongLongCounterValue`, `PerfSetCounterRefValue`,
  `PerfIncrementULongCounterValue`, `PerfIncrementULongLongCounterValue`,
  `PerfDecrementULongCounterValue`, `PerfDecrementULongLongCounterValue`.

## 7. Interfaces used from / provided to other subsystems

* Provides: `Daemon::Instance()`-style global at `0x0B7990`, `Reload`/`Cooldown` to the pipe and
  window consoles, config getters through `daemon+0x728`, timers via `TimerQueue` at +0x718,
  log media via `Log_AddMedia`, event enqueue via `AchievementLog_PushEvent` (`sub_09E10`).
* Uses: XmlReader_sv64.dll (`GetInterfaceVersion`, `CreateXmlReader`, `CreateXmlConfigReader`,
  `EncodeToConfigPacket`, `DecodeFromConfigPacket`, required version `L"13"`) via
  `DaemonConfig_Load`; ADVAPI32 service APIs and dynamically loaded perf APIs; SHLWAPI path
  helpers; IOCP/network (`sub_24400`, `sub_24830`); DB (`sub_1FAC0`); data manager
  (`sub_0E770`, `sub_0F2F0`).
* Pipe command strings crossing the boundary: `cooldown-req`, `reload-req`.

## 8. Differences from the ranking reconstruction

1. **Process entry / module attribution**: the real `main` is `sub_01810` in
   `AchievementDaemon.cpp`, and `DaemonMain` is `sub_209B0` attributed to `Memory.cpp`; ranking
   calls its main `sub_28C80`.
2. **Vtable slot +0x38** is `PrintVersion` here, not `getWorkerThreadCount`.  Worker thread count
   comes from config `+0x3c` (passed to `sub_24400`).  Slots +0x48/+0x78 map to
   `sub_4D190` (returns true), not ranking's `setStatus`/`cooldown` (ranking `setStatus` is a real
   function).  Base vtable here is `0x090600` with `_purecall` in slots 1..14.
3. Timer maximum is **20 s** (`sub_01750` returns 0x14), ranking returns 30; timer queue slots
   computed as `maxTime * (1000/interval) + 1` = 21.
4. Log macro has no tag/`__FUNCTION__` argument; tags are baked into the literals
   (`[achievement-daemon]`, `[perf-counter]`, `[config]`) and file names are relative
   (`AchievementDaemon.cpp`, `src\Daemon.cpp`, `src\DaemonConfig.cpp`).
5. `--version` here additionally calls the derived `PrintVersion` (`sub_02C00`) with 8 lines and
   21 data-table versions; ranking prints only 3 lines.  First line is `GetDescription()`, not
   `GetName()`.
6. Config has 23 defs / packed size 0x60 (ranking: 30 defs / 0x78), different keys
   (`max-pc-count`, `update-cycle`, `cert`, `alert-send-address`, `ping-enable`, ...).
7. Service name/display name/log tag differ; service install uses `--conf=<dir>` appended to the
   binary path (ranking uses a similar mechanism with different literals).
8. `ACHIEVEMENTD` literal exists but is unused here; ranking's service identity is entirely
   different.
9. Log media (`0x508/0x4e8/0x168`), perf provider GUID and instance naming are application
   specific.

## 9. Open questions / UNVERIFIED

* UNVERIFIED: whether the literal `L"ACHIEVEMENTD"` (RVA `0x74918`, zero xrefs) is a legacy
  service/event-source name.  The live service name in code is `BnS AchievementDaemon`.
* UNVERIFIED: the human-readable provider name `BnS.AchievementDaemon` (given in the brief) was
  not found as a string in this image; only the provider GUID and counterset blob exist.
* UNVERIFIED: exact individual counter names/units of the 4 counters — the counterset blob at
  `0x0B6510` is a `PERF_COUNTERSET_INFO` with numeric descriptors; the name strings were not
  unambiguously decoded.
* UNVERIFIED: precise semantics of `sub_14400` (ParseAchievementEvent.cpp, 4311 bytes) called
  unconditionally from `initialize` after data loading; likely static parse-table construction.
* UNVERIFIED: helper names for `sub_0A2A0`, `sub_28C50`, `sub_28C90`, `sub_28D10`
  (StringBuilder/AchievementLog internals).
* UNVERIFIED: exact meaning of `sub_01760` returning 0x81 (129) — not in `AchievementDaemon`'s
  vtable; belongs to a sibling framework class.
* UNVERIFIED: `dbId:%d` value logged at `AchievementDaemon.cpp:0xd0` in the pseudo-C
  (`extraout_RAX`) — assembly shows the call `sub_1FAC0(wide)` returns a bool; the printed value
  is likely the stale register, so the reconstruction should keep the literal `%d` with 1
  argument.
* UNVERIFIED: `0x74918` aside, no other differences could be found in `main`'s run-mode
  selection; `--window-exitcmd` definitely has no parser case.

## 10. Reconstruction checklist

1. Define `Daemon` with the 16 virtuals above (base vtable: pure-call stubs, dtor, default
   `true` for `cooldown`), `static Daemon* instance` at the global slot, and the field offsets
   of §3.2.
2. Implement `main` (`sub_01810`) with a stack daemon object, two session-handler vtables,
   and `DaemonMain` (`sub_209B0`) with the CLI and run-mode logic.
3. Implement `Daemon_Ctor`, `Daemon_Start`, `Daemon_Run`, `Reload`, `Cooldown`,
   `RunAsService`, `TimerLoop(Simple)`, address selection, version reading with the exact log
   strings/line numbers of §4.
4. Implement `AchievementDaemon` overrides: `initLog`, `initialize`, `initNetwork`, `onStart`,
   `shutdown`, `reload`, `printVersion` with the exact allocation sizes/file/line pairs.
5. Define the 23 `XmlConfigDef` entries and the 0x60-byte packed config; match key strings,
   types, defaults and `PrintAll` formats.
6. Implement perf API loading/GUIDs/instance naming, the 1000 ms `UpdatePerfCounter` timer and
   the dynamic function-pointer table.
7. Implement the memory-manager wrappers (`new(size,file,line)`, two `HeapCreate` managers),
   `RefCntObject` with history records and the AddRef/Release rules.
8. Implement service install/uninstall and ServiceMain with the exact ADVAPI32 calls and
   console strings, and the pipe-console name/command strings.
9. Reproduce the `achievementd-iplist.xml` default file content from RVA `0x79C10` when absent.
10. Verify against the live log file formats (do not modify `D:\service\`).
