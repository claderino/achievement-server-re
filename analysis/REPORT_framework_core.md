# REPORT framework_core

Scope: the shared "BloodLib" framework services in `AchievementDaemon.unpacked.exe`:
`Log.cpp`, `LogMedia.cpp`, `LogFile.cpp`, `LogBuffer.cpp`, `LogNetwork.cpp`, `AlertSender.cpp`,
`CrashHandler.cpp`, `Thread.cpp`, `Timer.cpp`, `DelayedRelease.cpp`, `StringBuilder.cpp` and the
COMDAT/template instances of those headers scattered elsewhere in the image. All RVAs below are of
the unpacked image (ImageBase `0x140000000`, `.text` `0x1000..0x519AC`); Ghidra's
`DAT_7ff6ce7b77d0` = RVA `0xB77D0`, `PTR_FUN_7ff6ce791c10` = RVA `0x91C10`, etc.

## 1. Summary

* All diagnostics go through `LogWrite(level, file, line, fmt, ...)` (`sub_1CEE0`). **This build's
  macro has no tag and no `__FUNCTION__` argument**: the tag is part of every format string
  (`L"[achievement-game], ..."`). This is the single most important porting difference from the
  ranking reconstruction. The `LogWrite0` (`sub_1CFB0`) / `LogWriteA` (`sub_1CD60`) family is the
  Win32-error variant.
* The log object is a **0x120-byte global, inline** structure at RVA `0xB77D0` (`Log_Create`
  `sub_1CB10`), not the 0x20-byte wrapper + `Impl*` of ranking. It **inherits from `Thread`**
  (vtable `0x8E258`; slot +0x18 = `Log_ThreadProc` `sub_1D0C0`, name `L"Log"` from `sub_1CB00`).
* Up to **9 media** (`log+0x40..0x88`, count at `+0x88`), 12 per-level media lists
  (`log+0x90+level*8`) and 12 per-level counters (`log+0xf0+level*4`). Each medium has 12 one-byte
  "supports level" flags at `media+0x70..+0x7b`.
* Records are formatted into a **thread-local `LogBuffer`** (TLS slot 3 = `gs:[0x58]` array +0x18)
  and queued per medium; the log thread drains the queues once per second and writes. File media is
  `LogFile` (hourly rotation, `achievement-daemon(<start>,<pid>)<date>-<hh>.log`); a network medium
  (`LogNetwork`, global `0xB7A08`) sends `"<LEVELCHAR>> <message>"` as packets to up to 16 attached
  sessions; a console medium is registered first.
* `AlertSender` is a raw TCP client. Exact record layout (§4.2) starts with a total-length WORD,
  then `WORD 2`, `"ACHIEVEMENTD"`, `DWORD 0`, `"0.0.210.567"`, source basename, line, message.
  Host/port come from config `alert-send-address` via `WSAStringToAddressW` (`sub_1C000`).
* The crash handler (`sub_1EDC0` init, `sub_1F110` filter) writes `.log`, `,tiny.dmp`, `.dmp` into
  `<log-path>\fatal\`, with "Registers:" and "Call Stacks:" text sections and dbghelp.dll loaded at
  run time. `Assert_FailA` (`sub_1F060`) raises `0xC000FFFF`.
* `ThreadManager` is a static array of `ThreadObject*` + `HANDLE` (capacity/count at +0/+4),
  `_beginthreadex`, join with optional `TerminateThread`. The new thread stores itself in TLS slot 5
  (`TEB->ThreadLocalStoragePointer[5]`).
* `TimerQueue` is a timing wheel (`resolution` ms, `bucketCount` buckets of 0x18 bytes) plus a
  min-heap of `Timer*`; `Daemon::run` initialises it with `resolution = vtable+0x28` ms and
  `bucketCount = (vtable+0x30) * (1000 / resolution)`.
* `DelayedRelease` queues `(deadline, ref1, ref2)` and releases them from an IOCP job
  (event class 10) after a grace period, throttled to one flush per threshold of daemon-milliseconds.
* The "StringBuilder.cpp" module is mostly `AchievementLog`, the separate event-log writer
  (`achievement-event(<start>,<pid>)<date>-<hh>.log`); three real generic string-builder helpers are
  at `0x28C90`, `0x28D10`, `0x28C50`.

## 2. Functions

### Log.cpp (global log object @ `0xB77D0`)

| RVA | inferred C++ signature | purpose |
|---|---|---|
| 1CB10 | `bool Log_Create()` | If global `0xB77D0` non-null returns true. Allocates **0x120** bytes via memory-manager `vtable+0x18` (`"source\Log.cpp"`, line 0x2e), vtable `0x8E258`, `+0x18=0x3c`, zeroes `+8,+0x28,+0x30,+0x40..+0x88,+0x90..+0x11f`. Registers the object as a thread with the daemon's thread manager (`daemon+0x18`, `sub_265F0`). |
| 1CC20 | `bool Log_AddMedia(LogMedia* m)` | Calls `m->supports()` (vtable +8); if true and `count@0x88 <= 8`: `media[count]=m` at `log+0x40+count*8`, `m->index@+8 = count`, `count++`; then for 12 levels: if `m->flags[level]@0x70+level` set, append `m` to list head `log+0x90+level*8` via `m->next[level]@0x10+level*8` and increment counter `log+0xf0+level*4`. |
| 1CCF0 | `void Log_FlushAndStop()` | If `running@0x28`: set `flushReq@0x31=1`, `SetEvent(handle@0x38)`; clear `running@0x28`. |
| 1CD30 | `void Log_SignalFlush()` | If `running@0x28`: set `flushReq@0x31=1` and `SetEvent(handle@0x38)` (does not clear `running`). |
| 1CD60 | `void LogWriteA(file, line, err, api, va_list va)` | If log non-null, `enabled@0x30` and `levelCount[0]>0`: `FormatMessageW(0x1000,0,err,0x400,buf,0x200,0)`, strips trailing CR/LF using the `0x80..` loop, `swprintf_s(tmp,0x200,L"%s, error: %d, msg: %s",api,err,sysmsg)` (`sub_2A9B0`), acquires TLS buffer, `LogBuffer_SetHeader(buf,0,file,line)`, `_vswprintf_c_l(buf+0x8e,0x7b8,tmp,0,va)`, `Log_Dispatch`, `RefCnt_Release(buf,"source\Log.cpp",0xb9)`. |
| 1CEE0 | `void LogWrite(int level, const wchar_t* file, int line, const wchar_t* fmt, ...)` | Central entry (verified). Checks `log!=0`, `enabled@0x30!=0`, `levelCount[level]@0xf0>0`; TLS buffer from `sub_287C0(TLS[3])`; `LogBuffer_SetHeader(buf,level,file,line)`; `_vswprintf_c_l(buf+0x8e,0x7b8,fmt,0,&firstVararg)`; `Log_Dispatch(buf)`; `RefCnt_Release(buf,"source\Log.cpp",0xd2)`. **No tag/function arguments.** |
| 1CFB0 | `void LogWrite0(file,line,err,api,...)` | If `levelCount[0]>0` and enabled → forwards va_list to `LogWriteA`. |
| 1CFF0 | `Log::~Log()` | Sets vtable `0x8E258`, `CloseHandle(stopEvent@0x38)`, then chains to `Thread::~Thread` (vtable `0x78EA0`); destructor thunk for vtable slot 0. |
| 1D030 | `void Log_Dispatch(LogBuffer* b)` | `level=b->level@0x78`; walk list at `log+0x90+level*8`; for each medium call `LogMedia_AddRecord(medium,b)` (`sub_22F60`); if any returns 0 (queue was non-empty) and `handle@0x38` → `SetEvent`. |
| 1D0C0 | `void Log_ThreadProc(Log* log)` | `Run` virtual. `sub_28990()` (init TLS pool), `sub_274A0()` (init global pool), `CreateEventW(0,0,0,0)` → `log+0x38`; loop while `running@0x28`: `WaitForSingleObject(event,1000)`, `log->time@0x10 = *(owner@0x20+0x18)`, 9× `LogMedia_FlushQueue` (`sub_23000`); if `flushReq@0x31`: clear it and call each medium's vtable **+0x10 (Flush)**. |
| 1D1A0 | `int Log_GetLevel(Log*)` | Returns `short` at `this+8` plus its pointer value (decompiler artefact; ranking has same function). UNVERIFIED semantics. |

### LogMedia.cpp

| RVA | inferred C++ signature | purpose |
|---|---|---|
| 22F60 | `bool LogMedia_AddRecord(LogMedia* m, LogBuffer* b)` | `RefCnt_AddRef(b,"src\LogMedia.cpp",0x28)`; CS `m+0x80`; if `index@+8>=0` clear `b->next[index]@0x20+index*8`; if `tail@0xb0==0` → `head@0xa8=b`, return 1; else `tail->next[index]=b`; `tail=b`; leave CS; return 0. |
| 23000 | `void LogMedia_FlushQueue(LogMedia* m)` | CS `m+0x10`; detach `head@0xa8`/`tail@0xb0`; call vtable **+0x28** `(m,head)` (medium's `WriteLog`); walk via `b->next[m->index]@0x20+index*8`, clear it, `RefCnt_Release(b,"src\LogMedia.cpp",0x53)`. |

### LogBuffer.cpp / LogBuffer template instances in Timer.cpp

| RVA | inferred C++ signature | purpose |
|---|---|---|
| 273A0 | `void LogBuffer_Release(pool, b)` | Ranking `sub_39060` (sim 0.95): decrements global live count `0xB7A80`, calls buffer vtable slot 0 (destructor), pushes onto TLS pool; if count > 0x40, frees half back to global dead list (CS `0xCF960`, globals `0xB7A18/0xB7A20`). |
| 286E0 | `bool LogBuffer_FormatTimestamp(buf, n)` | `swprintf_s(L"%04d/%02d/%02d-%02d:%02d:%02d.%03d%s%s", *(u64*)(buf+0x50) & 0xffff, ...)` (ranking `sub_38EA0`, sim 1.0). NOTE: in this build `LogFile_FormatLine` uses the **+0x68 SYSTEMTIME** instead; see §4. |
| 287C0 | `LogBuffer* LogBuffer_Acquire(TLSPool* p)` | If `p->head@+8==0`: if `p->count@0>0` log+assert `L"== CRASH == [LogBuffer], _list는 NULL이지만 _count..."` at `"source\LogBuffer.cpp":0xae`, then refill via `sub_28AC0` and set count=0x10. Pop head, decrement count, clear its next@+0x20, `InterlockedIncrement(ref@+0xc)`, then reset header fields (`ref@+0xc=1`, `sizeTag@+8=0x10a`, `flag@+0x8c=0`, vtables `0x91C10` at +0 and `0x91C30` at +0x18, zero +0x20..+0x60), increment global allocated count `0xB7B00`. |
| 28990 | `void LogBuffer_InitTLS()` | If TLS slot 3 (`gs:[0x58]` array +0x18) is null, allocate 0x10-byte pool header via manager, zero count/head, store; then `LogBuffer_InitPool()`. |
| 28A00 | `void LogBuffer_InitPool()` | CS `0xCF988`; if global pool `0xB7A48==0` allocate 0x48-byte header (line 0x105), init CS at +4, arenaSize from `0xB7638` doubled from 0x400 until >=0x1000, call `sub_2FAD0(pool, arena)`. |
| 28AC0 | `LogBuffer* LogBuffer_AllocFromPool()` | Pop up to 16 buffers from global dead list `0xB7A50`; for missing ones `VirtualAlloc(0, arena, 0x3000, PAGE_READWRITE)` and bump by `blockSize@+0`; initialise each as above; bump global `0xB7AC0`. |
| 285E0 | `LogBuffer::LogBuffer()` | Sets vtable `0x91C10`, embedded ref vtable `0x91C30` at +0x18, calls `sub_13D0`. |
| 28610 | `void LogBuffer_SetHeader(b, level, file, line)` | Verified: `GetLocalTime((SYSTEMTIME*)(b+0x68))`, `level@0x78`, `line@0x88`, `file@0x80`, `message[0]@0x8e=0`. |
| 28670 | TLS thunk | `gs:[0x58]` → TLS array +0x18 (slot 3) → `sub_288A0(pool,this,0x18)` (thread-local release). |
| 28690 | `int LogBuffer_AddRef(this)` | `RefCnt_AddRef(this-0x18, L"src\LogBuffer.cpp", 100)`. |
| 286C0 | `void LogBuffer_Release(this)` | `RefCnt_Release(this-0x18, L"src\LogBuffer.cpp", 106)` (inside/adjacent to 28690; not a separate functions.tsv entry). |

### LogFile.cpp (file medium, vtable `0x90DE8`)

| RVA | inferred C++ signature | purpose |
|---|---|---|
| 230B0 / 231C0 | `LogFile::LogFile(path, codepage)` / `~LogFile()` | Ctor (attributed to UpdatePerfCounter.cpp): base media vtable `0x90BF0`, index@+8=-1, CS +0x10, flags +0x70..+0x7f=1, vtable `0x90DE8`, count@+0xb8/used@+0xc0/buffer@+0xc8/base@+0xd0 = 0, **codepage@+0xd8 = r8d**, nextRot@+0xe8, interval@+0xf0, last name +0xf8/+0x300 = 0. Dtor frees buffer@+0xc8 and base filename@+0xd0. |
| 23260 | `void LogFile_Init(LogFile* f, const wchar_t* logPath)` | rotation mode@+0xdc=2; buffer size@+0xb8 = max(8000, given); append `\` to path if missing; `CreateDirs`; base string `swprintf_s(L"%s(%04d%02d%02d-%02d%02d%02d,%05d)", daemonTag (daemon vtable+0x10), daemon start tm (daemon+0x48), GetCurrentProcessId())`; prefix with logPath via `L"%s%s"` → `f->base@0xd0`; compute first `nextRot@0xe8` with `_mktime64` of now with min snapped to 0/15/30 depending on mode and sec=0; interval@0xf0 = 900/0x708/0xe10/0x3c for mode 0/1/2/3; capacity@0xbc doubled from 8000 until >= size; allocate byte buffer@0xc8. |
| 23570 | `void LogFile_MakeName(f, tm*, wchar_t* out)` | copy base; if `tm==0` → append `.log`; else mode 0/1 → `%04d%02d%02d-%02d_%02d`, mode 2 → `%04d%02d%02d-%02d`, mode 4 → `%04d%02d%02d-%02d%02d%02d`; if differs from `last@0xf8`, copy and reset instance@0xe0=0; append `.log` or `_%03d.log`. |
| 23830 | `void LogFile_CreateDirs(f, path)` | Recursive `_wsplitpath_s` + `CreateDirectoryW`, ignoring ERROR_ALREADY_EXISTS(0xb7), else assert at `"src\LogFile.cpp":0xe5`. |
| 23A30 | `void LogFile_WriteLog(f, LogBuffer* head)` | vtable +0x28. Rotation check: if `nextRot@0xe8 + interval@0xf0 < time(NULL)`: flush, `nextRot += interval`. Walk queue via `b->next[f->index]@0x20+index*8`; skip records with `flag@0x8c != 0`; call `LogFile_FormatLine(f, level@0x78, &b->SYSTEMTIME@0x68, file@0x80, line@0x88, msg@0x8e)`. Finally flush. |
| 23AF0 | `void LogFile_Flush(f)` | vtable +0x10. If `used@0xc0>0`: MakeName from `localtime(nextRot@0xe8)`, `CreateFileW(name,0x40000000,3,0,4,0x80,0)`, retry 100× `Sleep(100)`; on failure `instance@0xe0++` and `Assert_FailW("source\LogFile.cpp",0x12d,L"[log], file create error, fname:%s, error:%d, trycount:%d",...)`; on success copy name to `+0x300`, `SetFilePointer(FILE_END)`, `WriteFile(buffer@0xc8, used)`, `CloseHandle`, `used=0`. |
| 23CB0 | `void LogFile_FormatLine(f, level, SYSTEMTIME* t, file, line, msg)` | Verified (see §4.1). |
| 23F20 | `void LogFile_AppendRecordBytes(f, parts...)` | `WideCharToMultiByte(codepage@0xd8,0,...)` for each of the 5 parts into byte buffer@0xc8 (doubling capacity via manager vtable+0x28 at line 0x181), then appends bytes `0x0d`, `0x0a`, `0x00` (no NUL conversion of the message itself). |
| 242F0 | `LogMedia_ReleaseThunk` | calls `sub_13D0` (base destructor) — destructor thunk. |

### LogNetwork media

| RVA | inferred C++ signature | purpose |
|---|---|---|
| 253E0 | `LogNetwork::LogNetwork()` | vtable `0x90BF0` → `0x911A8`; index@+8=-1; CS +0x10; CS +0xc0; flags +0x70..+0x7f = 1 (all 12 levels); head/tail/count 0; 16 connection slots at +0xe8..+0x168 zeroed; stored in global `0xB7A08`. |
| 25490 / 254F0 | `~LogNetwork()` / `LogNetwork::ReleaseConnections()` | Under CS +0xc0, walk 16 slots at +0xe8..+0x160, `RefCnt_Release` each via inline refcount code at `"source\LogNetwork.cpp":0x37`. |
| 1B30 | `AchievementDaemon::initLog()` | vtable slot +0x40 (RTTI). Loads config at daemon+0x728; `SetCurrentDirectoryW(config->logPath@+0x10)`; maps config `dump-type@+0x40` to crash flags (`uVar9=3/uVar8=0x105` default; 1 → 0x105/7; 2 → 0x147/7) into crash object `0xB7808+0x218/+0x21c`; `CrashHandler_SetLogPath(config->logPath)` (`sub_1EEA0`); creates 0x508-byte `LogFile` (`sub_230B0`, codepage from config+0x30); sets file media flags at +0x70,+0x71,+0x73,+0x75 = 1 and clears console flag +0x72; creates 0x168-byte `LogNetwork` (`sub_253E0`), clears its flag +0x72 (trace off); `Log_AddMedia(console)`, `Log_AddMedia(file)`, `Log_AddMedia(network)`. |
| 25690 | `LogNetwork::WriteLog(media, LogBuffer* head)` | vtable +0x28 (see §4.3). |

### AlertSender.cpp

| RVA | inferred C++ signature | purpose |
|---|---|---|
| 1BEF0 | `AlertSender_Startup()` | Allocates singleton (vtable `0x8E110`), CS +0x170, max queue 1000 (`0xCF760`), globals 0, socket@+0x30=-1, enabled@+0x28=0, creates event (`0xCF750`), starts thread via `sub_265F0`, name at `0xCF758`. Called from CRT init (`sub_51710`). |
| 1C000 | `bool AlertSender_Initialize(const wchar_t* addr)` | `WSAStringToAddressW(addr, AF_INET, 0, &sockaddr@+0x56, &len=16)`, stores strings `"ACHIEVEMENTD"` (24 bytes, `0xCF778`) and `"0.0.210.567"` (22 bytes, `0xCF7FA`), `max=1000`, creates event, `sub_1C2A0` socket, `connect`, starts thread, sets enabled@0xCF764=1. Called from `AchievementDaemon::initNetwork` (`sub_02430`) with `config+0x28`. |
| 1C2A0 | `bool AlertSender_OpenSocket(obj)` | `socket(2,1,6)`, `WSACreateEvent`, `WSAEventSelect(sock,event,0x33)` (FD_READ/WRITE/CLOSE/CONNECT). |
| 1C180 | `void AlertSender_Shutdown(obj)` | Stops thread via `ThreadManager_Stop(obj,2000,1,1)`, closes socket/event/handle, clears sockaddr, drains queue at +0x198/+0x1a0/+0x1a8. |
| 1C330 | `void Assert_FailW(file,line,msg,...)` | Forwards to `sub_1C350` with va_list from stack. |
| 1C350 | `void Assert_Enqueue(file,line,msg,va_list)` | If globals enabled `0xCF764` and initialised `0xCF738`: builds the length-prefixed record (§4.2), allocates node via memory manager vtable+0x20 (line 0x18f), enqueues under CS `0xCF880` if `count@0xCF8B8 < 1000`, `SetEvent(0xCF750)`, else frees node. |
| 1C6C0 | `void AlertSender_ThreadProc(obj)` | `WaitForMultipleObjects({socketEvent@+0x38, queueEvent@+0x40}, 1000)`, `WSAEnumNetworkEvents`, `sub_1C960` send; on FD_CLOSE/error `Sleep(3000)`, drops over-limit records, `sub_1C2A0` + `connect(sockaddr@+0x56,16)`; tolerates WSAEWOULDBLOCK(0x2733). |
| 1C960 | `bool AlertSender_SendQueued(obj, list*)` | Detaches global queue under CS; `WSASend` each record (`buf = bytes+sent`, `len = length-sent`); on WSAEWOULDBLOCK requeues; frees fully sent nodes. |
| 1CAD0 | `int fmt_40(dst, fmt, ...)` | `vswprintf_s(dst,0x40,fmt,va)`. |
| 1CB00 | `const wchar_t* Log_GetName()` | returns `L"Log"` (Log vtable slot +0x10). |
| 1BFB0 | `AlertSender::~AlertSender()` | calls shutdown + base destructor. |

### CrashHandler.cpp

| RVA | inferred C++ signature | purpose |
|---|---|---|
| 1E200 | `void CrashHandler_CreateDirs(path)` | recursive `_wsplitpath_s` + `CreateDirectoryW`, ignores errors. |
| 1E380 | `const char* CrashHandler_ExceptionName(code)` | Table: 0x80000001 GUARD_PAGE, 0x80000002 DATATYPE_MISALIGNMENT, 0x80000003 BREAKPOINT, 0x80000004 SINGLE_STEP, 0xC0000005 ACCESS_VIOLATION, 0xC0000006 IN_PAGE_ERROR, 0xC0000008 INVALID_HANDLE, 0xC000001D ILLEGAL_INSTRUCTION, 0xC0000025 NONCONTINUABLE_EXCEPTION, 0xC0000026 INVALID_DISPOSITION, 0xC000008C..0xC0000096 FP/int exceptions, 0xC00000FD STACK_OVERFLOW, 0xC000FFFF USER_ASSERT_FAILED, default `"?"`. |
| 1E5F0 | `void CrashHandler_WriteRegisters(HANDLE)` | See §4.4 for exact text. |
| 1E7A0 | `bool CrashHandler_LoadDbgHelp(apiTable*, cwd)` | `LoadLibraryW(L"dbghelp.dll")`, 10 `GetProcAddress` calls in order SymInitialize, SymCleanup, StackWalk64, SymFunctionTableAccess64, SymGetModuleBase64, SymGetSymFromAddr64, SymGetLineFromAddr64, SymGetOptions, SymSetOptions, MiniDumpWriteDump; `SymSetOptions(SymGetOptions()|0x14)`, `SetCurrentDirectoryW(cwd)`, `SymInitialize(GetCurrentProcess(),0,1)`. |
| 1E940 | `void CrashHandler_WriteCallStacks(h, apiTable, EXCEPTION_POINTERS*)` | See §4.4. |
| 1ECE0 / 1ED60 | `CrashHandler::CrashHandler()` / `~CrashHandler()` | Singleton assert at `0xB7808`, vtable `0x8F218`; dtor restores saved filter +0x8. |
| 1EDC0 | `bool CrashHandler_Init()` | HeapAlloc 0x228, ctor, `reportFlags@+0x218=3`, `dumpFlags@+0x21c=5`, `enabled@+0x220=1`, `SetUnhandledExceptionFilter(sub_1F110)`, cwd@+0x10 = GetCurrentDirectoryW, `CrashHandler_SetLogPath(L".\log\")`. |
| 1EEA0 | `void CrashHandler_SetLogPath(path)` | builds `<logPath>\fatal\` (global `0xB7210`) and basename `<tag>(<daemon start>, <pid>),` (global `0xB7430`) using `wcsftime(L"%Y%m%d-%H%M%S")` + `L",%d),"`; recursively creates dirs. |
| 1F060 | `void Assert_FailA(file,line,msg,...)` | HeapAlloc 0x2010; `+0=file`, `+8=line`, `+0xc=message vswprintf`; `RaiseException(0xC000FFFF,1,1,{file,line,msg})`; `SetEvent(daemon+0x28)`; `Sleep(1000)`. |
| 1F110 | `LONG CrashHandler_Filter(EXCEPTION_POINTERS*)` | See §5. |

### Thread.cpp (ThreadManager, no Impl object in this build)

| RVA | inferred C++ signature | purpose |
|---|---|---|
| 26500 | `void ThreadManager_Finalize(m)` | `ThreadManager_StopAll(m,2000)`, free objects@+8 and handles@+0x10 via manager. |
| 26580 | `bool ThreadManager_Init(m, u32 count)` | if capacity@0==0: allocate `count*8` arrays at +8/+0x10 via manager `vtable+0x20` (zeroing); zero contents. |
| 265F0 | `bool ThreadManager_Start(m, ThreadObject* o, u32* tid)` | find free slot; `objects[slot]=o`, `o->manager@+0x20=m`; `_beginthreadex(0,0,sub_26900,o,0,tid)`; `handles[slot]=h`; on failure clear; `InterlockedIncrement(used@+4)`. |
| 26700 | `bool ThreadManager_Stop(m, ThreadObject*o, waitMs, terminate, remove)` | find slot where `o->threadId@+8` matches, call `StopOne`. |
| 267A0 | `void ThreadManager_StopAll(m, waitMs)` | Two passes over all objects: vtable+0x20 (Stop) on all, then Stop + `WaitForSingleObject(h,waitMs)` + `TerminateThread` on timeout, clear slots, decrement used. Does **not** CloseHandle. |
| 26870 | `bool ThreadManager_StopOne(m, idx, waitMs, terminate, remove)` | vtable+0x20 Stop, wait, optional TerminateThread, optional clear + decrement. |
| 26900 | `unsigned __stdcall Thread_ThreadProc(ThreadObject* o)` | `TLS[5] = o` (`gs:[0x58]` array +0x28); `o->threadId@+8=GetCurrentThreadId()`, `running@+0x28=1`, `o->time@+0x10=*(manager@+0x20+0x18)`, call vtable **+0x18** (`Run`), `running=0`. |
| 26960 | `Thread::~Thread()` | sets vtable `0x91A90`, clears pointer@+0x1f8, calls `sub_13D0`. |

### Timer.cpp

| RVA | inferred C++ signature | purpose |
|---|---|---|
| 5FD0/6090/6120/61B0/62D0/63B0/28490 | `std::vector reserve/grow helpers` | COMDAT instances for element sizes 0x18, 0x20, 0x8, 0x8 (timer heap vector); `std::_Xlength_error("vector<T> too long")`, allocation via `StlMemory.h:0x3c/0x40`. |
| 9A20/9A50 | `Vector_Copy`, `Vector_CopyQword` | copy helpers. |
| 9A90 | `const wchar_t* AchievementLog_GetTag()` | `L"achievement-log"` (vtable slot +0x10 of `AchievementLog`). |
| 27BD0/27C20/27C40 | `TimerQueue::TimerQueue()` / thunk / `~TimerQueue()` | ctor: vtable `0x91B50`, CS +0x10, zero wheel/heap/cursor. dtor: clear heap (`sub_28400`), drain all buckets calling each timer's vtable +0x40 and `RefCnt_Release("source\Timer.cpp",0x138)`, free wheel (`"source\Timer.cpp":0x23`) and heap vector, DeleteCriticalSection. |
| 27D70 | `bool TimerQueue_Init(q, u32 resolutionMs, u32 bucketCount)` | assert wheel@+0x40==0 (line 0x29); `resolution@+8`, `bucketCount@+0x38`; allocate `bucketCount*0x18` bytes (`"source\Timer.cpp":0x2e`), set `bucket[i].index@0=i`, cursor@+0x48=0. Checked by `sub_21400`: `resolution=daemon->getTimerInterval()`, `bucketCount=daemon->getTimerMaxTime() * (1000/resolution)`. |
| 27E50 | `void TimerQueue_Update(q, Timer* outHead)` | CS; cursor=(cursor+1)%bucketCount; detach bucket[cursor] into `outHead`, set each timer's index@+0x30=-1. Then while heap not empty and `daemon->tick@+0x40 + bucketCount > heap[0]->due@+0x30`, pop heap (`sub_28520`) and append to bucket[(cursor+bucketCount-1)%bucketCount] with `index/bucket` set; AddRef. Leave CS. |
| 27FF0 | `bool TimerQueue_Add(q, u32 delayMs, Timer* t)` | assert `t && t->index@+0x30<0` (line 0x9b); `ticks=delayMs/resolution@+8`; if `ticks < bucketCount`: append to bucket[(cursor+ticks)%bucketCount], `t->start@0x18 = daemon tick`, `t->index@0x30 = bucketIdx`; else `HeapPush(sub_282E0)` with `t->due@0x30 = daemonTick+ticks`, `t->heapFlag@+0x34=1`; AddRef. |
| 28110 | `bool TimerQueue_Remove(q, Timer* t)` | assert t; index@0x30<0 → `LogWrite(1,"source\Timer.cpp",0xc4,L"TimerQueue::Remove() Error, timer index = %d",idx)` and return false; if index < bucketCount unlink (`sub_28200`), else clear heapFlag@+0x34; release. |
| 28200 / 28270 | `TimerBucket_Remove` / `TimerBucket_FireAll` | unlink prev@+0x20/next@+0x28, set index=-1, release; FireAll calls each timer's vtable **+0x40**, then release. |
| 282E0 / 28400 / 28520 | `HeapPush` / `HeapClear` / `HeapSiftDown` | min-heap over `Timer*`, key = `due@+0x30` (int compare); vector at +0x50/+0x58/+0x60; AddRef on push, Release on clear. |
| 28610 | `LogBuffer_SetHeader` | verified, see above. |
| 28690 | `LogBuffer_AddRef` | verified, see above. |
| 286E0 | `LogBuffer_FormatTimestamp` | see above. |

### DelayedRelease.cpp (module also contains network helpers and text console media)

| RVA | inferred C++ signature | purpose |
|---|---|---|
| 27750 | `int Network_GetHostName(wchar_t* out)` | `WSAStartup(2.2)`, `gethostname`, `MultiByteToWideChar`, truncates at first `.`. |
| 278B0 | `int Network_GetLocalAddresses(host, int* count, u32* out)` | `getaddrinfo` + `gethostbyname` + `GetAdaptersAddresses` (3 retries on ERROR_INSUFFICIENT_BUFFER 0x6f), fills IPv4 array up to *count. |
| 27BD0 | `TimerQueue::TimerQueue()` | Same as 27C40 region; vtable `0x91B50`. |
| 2AA80 | `bool DelayedRelease_Enqueue(impl, u64 deadline, RefCntObject* r1, RefCntObject* r2)` | allocate 0x30 node via manager; `+0=next`, `+8=deadline`, `+0x10=callback sub_25CC0`, `+0x18=r1`, `+0x20=r2`, `+0x28=0`; AddRef r1/r2; under CS +0 insert at tail (+0x28/+0x30), count@+0x38++. |
| 2ABB0 | `void DelayedRelease_Flush(impl, u64 nowMs)` | Called from daemon loops with `GetTickCount64() - daemon->uptime@+0x38` (ms). If `lastFlush@+0x40!=0 && (now-lastFlush) < throttle@+0x48`, return. Else detach nodes with `(now - deadline@+8) > grace@+0x4c`; set `lastFlush=now`; allocate 0x20-byte IOCP job (vtable `0x92F40`, refcount 1, tag 10, context=node list), `PostQueuedCompletionStatus(iocp = *(HANDLE*)(global_0xB79D0+0xd8), 0, job, 0)`; on failure drain inline. |
| 2AD10 | `void DelayedRelease_FlushAll(impl)` | detach all nodes, drain inline. |
| 2AD50 | `void DelayedRelease_DrainNodes(node*)` | for each: `callback(+0x10)(r1@+0x18,r2@+0x20)` (or the fixed drain), `RefCnt_Release` r1/r2, free node. |
| 2AF10 / 2AF40 | `DelegateJob::~DelegateJob` / `bool DelegateJob::HandleEvent(...)` | vtable `0x92F40`; handler drains nodes, releases job. |
| 2AF70/2AFF0/2B0B0/2B160/2B250/2B340 | `TextConsoleMedia` ctor/ctor2/dtor/restore/write helpers | Console writer using `SetConsoleTextAttribute`, `WriteConsoleW`, level→colour table at `0xA4250` (`[0x0c,0,0x08,0x02,0x09,0,...]`). |

### StringBuilder.cpp (mostly `AchievementLog`)

| RVA | inferred C++ signature | purpose |
|---|---|---|
| 9AA0 | `AchievementLog::AchievementLog()` | vtable `0x7CAA0`-family (`AchievementLog::vftable`), CS +0x30, buffer 8000 wchar at +0xc0 (size@+0xc8=4000), second buffer 0x3E8000 bytes at +0xc0? (`+0x18` slot), SYSTEMTIME@+0x10, event@+0x78, flag@+0x28. |
| 9BF0/9C10 | `~AchievementLog()` thunk / body | frees both buffers, closes event, deletes CS, chains to `Thread::~Thread`. |
| 9CD0 | `void AchievementLog::Init(maxCount, path)` | `PathCombineW(path, L"event")`, `PathAddBackslashW`, `count@+0xa0`, creates dirs, `MakeFileName`, `ThreadManager_Start`. |
| 9D70 | `void AchievementLog::OnFlushTimer()` | stops thread via `ThreadManager_Stop(...,5000,1,1)`, packs local SYSTEMTIME into two qwords, calls `FlushFile` and `QueueRecord`. |
| 9E10 | `void AchievementLog::QueueRecord(record)` | under CS +0x30 append record to list at +0x58, `SetEvent(+0x78)`. |
| 9E70 | `void AchievementLog_CreateDirs(path)` | recursive CreateDirectoryW. |
| A000 | `void AchievementLog::MakeFileName(SYSTEMTIME*)` | `L"%sachievement-event(%04d%02d%02d-%02d%02d%02d,%05d)%04d%02d%02d-%02d.log"` with path@+0xd8, daemon start time (daemon+0x48), PID → `+0x2e0`. |
| A100 | `void AchievementLog::Run()` | wait on event 1000 ms, detach queue, on rotation call `FlushFile`, then `WriteFile`. |
| A2A0 | `void AchievementLog::FlushFile(SYSTEMTIME*)` | if used@+0xc8>0 and hour differs from saved@+0x80/+0x88: `MakeFileName`; `CreateFileW(name,0x40000000,1,0,4,0x80,0)` (retry after CreateDirs); append buffer@+0xc0; close; reset used; store time. |
| 28C50 | `void StringBuilder_Release(sb)` | frees buffer@0 if owned (flag@+0x10). |
| 28C90 | `bool StringBuilder_AppendFormat(sb, fmt, ...)` | `_vsnwprintf_s(buffer + used*2, capacity-used-1, fmt, va)`, advances `used@+8`, NUL-terminates. `sb`: +0 buffer, +8 used wchars, +0xc capacity. |
| 28D10 | `bool StringBuilder_AppendMultiByte(sb, codepage, text, len)` | `WideCharToMultiByte` into buffer at `used`, advances, NUL-terminates. |

## 3. Data structures

### 3.1 `Log` (RVA `0xB77D0`, size 0x120, vtable `0x8E258`)

| off | type | meaning |
|---|---|---|
| +0x00 | vptr | `0x8E258`: +0 dtor `sub_1CFF0`, +8 `sub_06A10+0x10`, +0x10 `Log_GetName` (`L"Log"`), +0x18 `Log_ThreadProc`, +0x20 `sub_06A30` (Stop) |
| +0x08 | qword | 0 |
| +0x10 | qword | cached time, copied from `owner@+0x20 + 0x18` each loop |
| +0x18 | uint | `0x3c` (60) — UNVERIFIED meaning (ranking calls it `maxMedia`, but media cap is 9 at +0x88) |
| +0x20 | ptr | owner (daemon) |
| +0x28 | byte | running |
| +0x30 | byte | enabled |
| +0x31 | byte | flush requested |
| +0x38 | HANDLE | log-thread event |
| +0x40..0x87 | 9 × ptr | registered media |
| +0x88 | uint | media count (max 9; check `8 < count` fails registration) |
| +0x90..0xef | 12 × ptr | per-level media list heads (`+0x90 + level*8`) |
| +0xf0..0x11f | 12 × int | per-level media counters (`>0` → level logged) |

### 3.2 `LogMedia` (base vtable `0x90BF0`; `LogFile` `0x90DE8`; `LogNetwork` `0x911A8`)

| off | meaning |
|---|---|
| +0x00 | vptr |
| +0x08 | `int index` (-1 until registered; set by `Log_AddMedia`) |
| +0x10 | CRITICAL_SECTION (0x28 bytes) for queue detach |
| +0x20..0x6f | 12 × 4 bytes: UNVERIFIED per-media work area (cleared in ctor) |
| +0x70..0x7b | 12 one-byte "supports this level" flags |
| +0x80 | CRITICAL_SECTION for queue append |
| +0xa8/+0xb0 | queue head/tail (`LogBuffer*`) |
| +0xb8 | queued count (LogNetwork) |
| +0xc0 | CRITICAL_SECTION for LogNetwork connection list |
| +0xe8..0x167 | 16 session pointers (LogNetwork) |

Vtable slots (all media):
`+0x00` destructor, `+0x08` `supports()` (base returns true, `sub_4D190`), `+0x10` `Flush()`
(base purecall; LogFile `sub_23A20`→`sub_23AF0`, LogNetwork `sub_18610` = no-op),
`+0x18` `GetLastFileName()` (LogFile `sub_230A0` → `this+0x300`),
`+0x20` (LogFile returns 2), `+0x28` `WriteLog(media, bufferHead)` — `sub_23A30` (file),
`sub_25690` (network).

### 3.3 `LogBuffer` (vtables `0x91C10` object, `0x91C30` embedded console ref)

| off | meaning |
|---|---|
| +0x00 | vptr `0x91C10` (slot 0 = `sub_285E0`, slot 4 = `sub_28690` AddRef, slot 7 = `sub_286E0`) |
| +0x08 | size tag `0x10a` |
| +0x0c | refcount |
| +0x10..0x17 | reserved |
| +0x18 | embedded ref vptr `0x91C30` (slot 0 AddRef `sub_28690`, slot 1 Release `sub_286C0`, slot 3 `sub_286E0`) |
| +0x20..0x60 | **9 per-media `next` pointers**, indexed by the medium's `index@+8` |
| +0x50 | packed time used by `sub_286E0` (overlaps the 9-pointer array — UNVERIFIED: probably only valid for the console path) |
| +0x68 | `SYSTEMTIME` written by `GetLocalTime` in `LogBuffer_SetHeader` |
| +0x78 | level (int) |
| +0x80 | source file (`wchar_t*`) |
| +0x88 | line (int) |
| +0x8c | flag byte (0 = visible; queued records with non-zero are skipped) |
| +0x8e | message `wchar_t[0x7b8]` |

TLS (TEB `gs:[0x58]` → array of pointers):
slot 3 (`+0x18`) = LogBuffer pool header `{count@0, head@8}`; slot 4 (`+0x20`) = PacketBuffer
pool; slot 5 (`+0x28`) = current `ThreadObject`.

### 3.4 `LogFile` (size 0x508, vtable `0x90DE8`)

`+8` index(-1); `+0x10` CS; `+0x70..0x7b` flags; `+0xb8` requested buffer size (default 8000);
`+0xbc` capacity (doubling); `+0xc0` used bytes; `+0xc8` byte buffer; `+0xd0` base filename
(`<tag>(<start>,<pid>)` + path prefix); `+0xd8` code page; `+0xdc` rotation mode (2 default);
`+0xe0` file-instance counter; `+0xe8` next rotation time (`time_t`); `+0xf0` interval seconds;
`+0xf8` last generated filename; `+0x300` last written filename.

### 3.5 `AlertSender`

Singleton globals: vtable `0x8E110`; `0xCF738` initialised, `0xCF764` enabled, `0xCF750` queue
event, `0xCF758` thread name, `0xCF760` max queue (1000), `0xCF778` `"ACHIEVEMENTD"` (u16 len at
`0xCF776` = 24), `0xCF7FA` `"0.0.210.567"` (u16 len at `0xCF7F8` = 22), `0xCF87C` DWORD 0,
`0xCF880` queue CS, `0xCF8A8` tail, `0xCF8B0` head, `0xCF8B8` count.
Object: `+0x28` running, `+0x30` SOCKET, `+0x38` WSA event, `+0x40` thread handle,
`+0x48` thread name, `+0x56` sockaddr_in, `+0x16c` flag, `+0x170` CS,
`+0x198/+0x1a0/+0x1a8` queue head/tail/count.

Record node: `+0` next, `+8` `int start`, `+0xc` `int end`, `+0x10` bytes.

### 3.6 `CrashHandler` (singleton `0xB7808`, size 0x228, vtable `0x8F218`)

`+8` old filter; `+0x10` cwd (`wchar_t[0x104]`); `+0x218` report flags (init 3: registers+callstack;
bit 4 enables dumps); `+0x21c` MINIDUMP_TYPE (init 5); `+0x220` enabled.
Fatal dir WCHAR string `0xB7210` = `D:\log\AchievementDaemon\fatal\`; basename `0xB7430` =
`<tag>(<daemon start>,<pid>),`. CS `0xCF8C0`.

dbghelp API table (each entry 2 bytes / one qword slot, uint* indices):
`+0` options, `+2` HMODULE, `+4` SymInitialize, `+6` SymCleanup, `+8` StackWalk64,
`+0xa` SymFunctionTableAccess64, `+0xc` SymGetModuleBase64, `+0xe` SymGetSymFromAddr64,
`+0x10` SymGetLineFromAddr64, `+0x12` SymGetOptions, `+0x14` SymSetOptions,
`+0x16` MiniDumpWriteDump.

### 3.7 `ThreadManager` / `ThreadObject`

Manager (no Impl allocation here): `+0` capacity, `+4` used, `+8` `ThreadObject**`,
`+0x10` `HANDLE*`. `ThreadObject`: `+0` vptr (slot +0x10 = Name, +0x18 = Run, +0x20 = Stop),
`+8` thread id, `+0x10` cached time, `+0x18` int, `+0x20` manager pointer, `+0x28` running flag.

### 3.8 `TimerQueue` / `Timer`

Queue: `+0` vptr `0x91B50`, `+8` resolution ms, `+0x10` CS, `+0x38` bucketCount,
`+0x40` wheel array (stride 0x18: `{u32 index; Timer* head; Timer* tail}`),
`+0x48` cursor, `+0x50/+0x58/+0x60` heap `std::vector<Timer*>` begin/end/capacity.

Timer: `+8/+0xc` RefCntObject (refcount/tag), `+0x10` history, `+0x18` start tick,
`+0x20` prev, `+0x28` next, `+0x30` due tick / bucket index, `+0x34` in-heap flag.
Vtable slots: `+0x28` `EventClass()` (e.g. `0x81` CheckPingTimer `sub_01760`, `0x83`
AchievementdFlushTimer `sub_0AC40`, `1` Pc `sub_4D190`), `+0x30` `HandleEvent(ov,bytes)`,
`+0x38` `OnFailedEvent`, `+0x40` `OnTimer()` — **all Timer-derived vtables in this image point
slot +0x40 at `sub_18610`, an empty `ret`**; the real work is in `HandleEvent` (+0x30) invoked by
the IO worker after the timer is posted as a completion key (`sub_225D0`, 0x22770..0x227c8).

### 3.9 `DelayedRelease`

Impl: `+0` CRITICAL_SECTION, `+0x28` head, `+0x30` tail, `+0x38` count,
`+0x40` lastFlush tick, `+0x48` throttle threshold, `+0x4c` grace threshold.
Node (0x30): `+0` next, `+8` deadline, `+0x10` callback (fixed `sub_25CC0`), `+0x18` ref1,
`+0x20` ref2, `+0x28` ref3 (always 0 in this build).

## 4. Externally visible behaviour

### 4.1 Log lines, file names, rotation — exact

Per record (verified `sub_23CB0` + `sub_23F20`, corroborated by live logs):

```
"{YYYY}/{MM}/{DD}-{hh}:{mm}:{ss}.{mmm}" + "," +
<basename><extension> + "," + <line> + "," + "(" + <level> + ")," + <message> + "\r\n\0"
```

Verbatim format strings:
* `L"%04d/%02d/%02d-%02d:%02d:%02d.%03d%s%s"` — timestamp (source: the `SYSTEMTIME` at
  LogBuffer+0x68 packed into two qwords; args `L","`, `L""`) — `sub_23CB0` 0x23xx.
* `L"%s%s,"` — filename + extension from `_wsplitpath_s(file,NULL,0,NULL,0,fname,0x104,ext,0x104)`.
* `L"%d,"` — line number (`__LINE__`).
* `L"(%s),"` — level; table at RVA `0xA4480`: 0=`error`, 1=`debug`, 2=`trace`, 3=`notice`,
  4=`resource`, 5=`archive`, 6..11=`undef1`..`undef6`; level 12 → empty string (no level field).
* message = `LogBuffer+0x8e` (already formatted by `_vswprintf_c_l`, capacity 0x7b8 wchar).
* `WideCharToMultiByte(codepage@0xd8=config log-codepage, ...)` for every part, then bytes
  `0x0d`, `0x0a`, `0x00` appended (`sub_23F20`, 0x23F20..0x23F86). Live example:
  `2026/08/21-14:00:07.736,AchievementSessionHandler.cpp,627,(debug),[achievement-game], ping received, cluster-id:7801, count:127`.

File name (`sub_23260` 0x23260..0x2336b, `sub_23570`):
`L"%s(%04d%02d%02d-%02d%02d%02d,%05d)"` → `achievement-daemon(20260821-133633,18060)` from
daemon vtable+0x10 (tag), daemon start time and PID; then rotation suffix and `L".log"`:
* mode 0 (15-min): `%04d%02d%02d-%02d_%02d`, interval 900 s
* mode 1 (30-min): same format, interval `0x708` = 1800 s
* mode 2 (default): `%04d%02d%02d-%02d`, interval `0xe10` = 3600 s → hourly file
* mode 3: interval `0x3c` = 60 s (suffix falls to mode-2 default branch in `sub_23570`)
* mode 4: `%04d%02d%02d-%02d%02d%02d`
On collision/instance>0: `L"_%03d.log"` instead of `.log`. Live files confirm:
`achievement-daemon(20260821-133633,18060)20260821-14.log`.
Flush: `CreateFileW(GENERIC_WRITE, FILE_SHARE_READ|WRITE, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL|
FILE_FLAG_SEQUENTIAL_SCAN)`, `SetFilePointer(FILE_END)`, `WriteFile`, `CloseHandle`; path created
recursively; `Sleep(100)` × 100 retries on failure; then `_%03d` suffix + assert.

Media registration in `AchievementDaemon::initLog` (`sub_1B30`, line numbers in that function
`"AchievementDaemon.cpp":0x97`): console media (daemon+8) first, then `LogFile` (daemon+0x730),
then `LogNetwork` (global `0xB7A08`). Per-level flags: file media enables levels 0,1,3,5;
console clears level 2; network clears level 2 (enables 0,1,3,4,5,...). All 12 levels are supported
by the base media; effective levels are the intersection with the counters at `log+0xf0`.

### 4.2 Alert bytes sent to `alert-send-address` (127.0.0.1:21102)

`sub_1C000` parses the configured string with `WSAStringToAddressW` (AF_INET, `sockaddr@+0x56`,
len 16) and `connect`s. `sub_1C350` builds each record (all fields little-endian, UTF-16LE, no
terminating NULs in the length-counted strings):

```
u16 totalBodyLength      // = 0x14 + len1 + len2 + fileNameBytes + line? + messageBytes (see below)
u16 2                    // constant
u16 24 ; "ACHIEVEMENTD"  // 12 UTF-16 chars
u32 0                    // constant at 0xCF87C
u16 22 ; "0.0.210.567"   // 11 UTF-16 chars (exe version)
u16 fileNameBytes ; <basename+extension of __FILE__>   // e.g. "AchievementDaemon.cpp"
u32 line                 // __LINE__
u16 messageBytes ; <vswprintf_s(msg,2000,fmt,va)>       // the assert text
```

UNVERIFIED nuance: the formula at `sub_1C350` 0x1C350+0x9e computes the total as
`len1 + len2 + messageBytes + fileNameBytes + 0x14`; the `0x14` accounts for the 8 length/constant
fields before the message (the `u32 line` is NOT included in that formula — possible original bug;
port the formula verbatim). Everything is sent verbatim with `WSASend` (`sub_1C960`); no SMTP,
no mail headers. Reconnect: on failure `Sleep(3000)`, drop records over the 1000 limit, recreate
the socket (`sub_1C2A0`) and `connect` to the same sockaddr. WSAEWOULDBLOCK (`0x2733`) is tolerated.
The asserting path is `Assert_FailW` (`sub_1C330`) → `sub_1C350`; `Assert_FailA` (`sub_1F060`)
does **not** enqueue an alert — it raises an exception handled by the crash filter.

### 4.3 LogNetwork — what is sent, to whom

`LogNetwork::WriteLog` (`sub_25690`): for every queued LogBuffer with flag@+0x8c==0 it acquires a
`PacketBuffer` from TLS slot 4 (`sub_272D0`), writes at `buf+0x20` a `DWORD 2` (u16 length=2,
u16 command=**0**), then `swprintf_s(buf+0x24, ..., L"%c> ", levelChar)` where `levelChar` is
`"EDTNRA12345"[level]` (RVA `0x91180`; levels 0..10 → E,D,T,N,R,A,1,2,3,4,5; level 11 reads
past the string — UNVERIFIED), then appends the message from `LogBuffer+0x8e` with `wcsncpy`.
It asserts the text fits 4000 bytes (`0xfa0`) at `"src\Packet.cpp":0xf6`. Under CS `media+0xc0`
it walks 16 session pointers at `media+0xe8`: `sub_271A0(packet, session->+0x108, session->+0x120)`
encryption/serialisation, then locks `session->+0x18` and calls `sub_2A8B0(session,&packet)`
(`Session_SendPacket`). Finally `Packet_Release` (`sub_1D1D0`). Result on the wire: a standard
length-prefixed packet whose payload is the UTF-16 text `E> / D> / T> / N> / R> / A> / 1> ...`
followed by the message (the whole packet may be encrypted by the session's codec).
UNVERIFIED: which command opens a log-viewer session and where the 16 pointers are inserted — no
function other than `sub_1B30`, `sub_253E0`, `sub_25490` references the global `0xB7A08`, and no
other function references `daemon+0x730` directly.

### 4.4 Crash report text and dumps

`Assert_FailA` raises `0xC000FFFF` (USER_ASSERT_FAILED) with exception info `{file, line, msg}`;
`SetEvent(daemon+0x28)`, `Sleep(1000)`. `sub_1F110` (unhandled filter):
* restores the previous filter; `Log_SignalFlush` (`sub_1CD30`); stack-overflow banner via
  `OutputDebugStringW` if code == `0xC00000FD`;
* name = `<fatalPathAndTag>(<daemonStart>,<pid>),` (global `0xB7430`, e.g.
  `D:\log\AchievementDaemon\fatal\achievement-daemon(20261124-070053,23812),`) + `<threadName>(<tid>)`
  from TLS slot 5 (vtable +0x10) or `Main`, plus `wcsftime(L",%Y%m%d-%H%M%S")` — verified at
  `sub_1F110` 0x1F21C/0x1F250 (`L"%s%s(%d)"` / `L"%sMain(%d)"`), e.g.
  `D:\log\AchievementDaemon\fatal\achievement-daemon(20261124-070053,23812),Main(23812),20261124-...`;
* files: `<base>.log` (`CreateFileW(GENERIC_WRITE, 0, OPEN_ALWAYS, FILE_FLAG_WRITE_THROUGH)`),
  `<base>,tiny.dmp` (only if `dumpFlags & 2`, `MiniDumpWriteDump(...,1)`),
  `<base>.dmp` (`MiniDumpWriteDump(...,dumpFlags)`), both with
  `CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL|FILE_FLAG_SEQUENTIAL_SCAN`;
* report lines (ASCII, CRLF): `Time: %s\r\n` (`strftime("%Y/%m/%d %H:%M:%S")`),
  `Code: %s [%08X]\r\n`, `Address: %016p %s [%04X:%016I64X]\r\n` (module/ordinal via PE export
  table), for asserts `Assert Failed: %s, %d\r\n` and `Assert Description: %S\r\n`, otherwise
  `Crashed at ` + `%s` / `%s() + %I64d byte(s)` / ` {%s, line %d}` / ` + %d byte(s)`, then
  for access violations `Access Violataion: %s 0x%Ix\r\n` (typo preserved);
* register block (`sub_1E5F0`) verbatim prefix `"\r\n\r\nRegisters:\r\n"` then
  `RAX=%016I64X  RBX=%016I64X  RCX=%016I64X  RDX=%016I64X\r\n`,
  `RSI=... RDI=... RBP=... RSP=...\r\n`,
  `RIP=%016I64X  FLG=%016X   R8=... R9=...\r\n`,
  `R10=... R11=... R12=... R13=...\r\n`, `R14=... R15=...\r\n`;
* call stacks (`sub_1E940`) verbatim prefix `"\r\n\r\nCall Stacks:\r\n"`, then per
  `StackWalk64(0x8664,...)` frame: `0x%016I64X`, `  %s` or `  %s() + %I64d byte(s)`,
  `\r\n\t[0x%016I64X 0x%016I64X 0x%016I64X 0x%016I64X]`,
  `\r\n\t{%s, line %d}` / ` + %d byte(s)`, `\r\n\r\n`.
* `dump-type` mapping (`sub_1B30`): `<0` → flags 3 / `dumpFlags 5` (no dumps written because bit 4
  of reportFlags is clear); `0` or `1` → flags 7 / `0x105` (full dump only);
  `2` → flags 7 / `0x147` (full + `,tiny.dmp`). Live config `dump-type=2`.

### 4.5 Threading, timers, delayed release — units

* `ThreadManager_Stop(m,o,2000,1,1)` is used by the alert sender (5000 for AchievementLog, 2000
  for the log stop path); `TerminateThread` on timeout.
* Timer resolution = daemon vtable +0x28 (ms); bucket count = vtable+0x30 × (1000/resolution).
  `TimerQueue_Add` delay is in **ms**, converted to ticks by `/resolution`. `Timer::due` is a
  daemon tick (count of loop iterations), `Timer::start@0x18` is the tick at insertion. Heap key is
  a 32-bit signed tick value. Fired timers are posted to the IOCP as completion keys and their
  `HandleEvent` (vtable +0x30) re-arms them (e.g. `CheckPingTimer` re-arms with 3000 ms at
  `sub_01770`, 0x17ad).
* `DelayedRelease` deadlines and `now` are **milliseconds since daemon start**
  (`GetTickCount64() - daemon@+0x38`, `sub_22480`/`sub_225D0` 0x22547..0x22562).
  Flush is throttled by `+0x48` and releases after `+0x4c` ms past the deadline (both values are
  set by the daemon's config path; UNVERIFIED which config keys). The IOCP job has event class 10.

## 5. Algorithms

`LogWrite` (1CEE0) / `Log_Dispatch` (1D030) / `LogMedia_AddRecord` (22F60) /
`LogMedia_FlushQueue` (23000) / `Log_ThreadProc` (1D0C0): see §2 and §4.1; the ordering is
`enabled check → TLS buffer → header (GetLocalTime) → vswprintf → per-level list → AddRef+queue →
Release`, with the log thread draining and calling media vtable +0x28 once a second and vtable
+0x10 on explicit flush.

`LogFile_WriteLog` (23A30):
```
now = _time64(0)
if (nextRot@e8 + interval@f0 < now) { Flush(); nextRot += interval; }
for (b = head; b; b = b->next[mediaIndex]@0x20+index*8) {
    if (b->flag@8c == 0)
        FormatLine(f, b->level@78, &b->time@68, b->file@80, b->line@88, b->msg@8e);
}
Flush();
```

`TimerQueue_Update` (27E50):
```
lock; cursor = (cursor+1) % bucketCount
detach bucket[cursor] into outHead; for each t: t->index@30 = -1
while (heap not empty && heap[0]->due@30 < daemonTick + bucketCount):
    t = heapPop(); idx = (cursor + bucketCount - 1) % bucketCount
    append t to bucket[idx]; t->index@30 = t->bucket = idx; t->heapFlag@34 = 0; AddRef(t)
unlock
```
`TimerQueue_Add` (27FF0): `ticks = delayMs / resolution`; `ticks < bucketCount` → bucket
`(cursor+ticks)%bucketCount`; else heap; AddRef once in either case. `TimerQueue_Remove` (28110)/
`TimerBucket_FireAll` (28270) release the queue's reference; `vtable+0x40` is invoked on firing but
is an empty `ret` in every Timer-derived vtable here.

`DelayedRelease_Flush` (2ABB0):
```
lock
if (lastFlush@40 != 0 && now - lastFlush@40 < throttle@48) { unlock; return; }
detach all nodes with (now - node->deadline@8) > grace@4c (list is deadline-ordered)
lastFlush@40 = now
unlock
if (detached):
    job = new DelegateJob(class 10, sub_25CC0, list)  // 0x20 bytes, ref=1, tag=10
    if (!PostQueuedCompletionStatus(iocp, 0, job, 0)) DrainNodes(list) // inline fallback
```

`CrashHandler_Filter` (1F110) is described step-by-step in §4.4; it always returns
`EXCEPTION_CONTINUE_SEARCH` (0) per the tail at 0x1F801.

## 6. Constants, enums, result codes, strings

* Log levels (table `0xA4480`): 0 error, 1 debug, 2 trace, 3 notice, 4 resource, 5 archive,
  6..11 undef1..6, 12 = no level text.
* `"EDTNRA12345"` (`0x91180`) — LogNetwork level→character map.
* Alert constants: `L"ACHIEVEMENTD"` (`0xCF778`, 24 bytes), `L"0.0.210.567"` (`0xCF7FA`, 22 bytes),
  DWORD 0 (`0xCF87C`), max queue 1000 (`0xCF760`), WSAEWOULDBLOCK `0x2733`.
* Format strings: `L"%04d/%02d/%02d-%02d:%02d:%02d.%03d%s%s"`, `L"%s%s,"`, `L"%d,"`,
  `L"(%s),"`, `L"%s, error: %d, msg: %s"`, `L"%s(%04d%02d%02d-%02d%02d%02d,%05d)"`,
  `L"%04d%02d%02d-%02d_%02d"`, `L"%04d%02d%02d-%02d"`, `L"%04d%02d%02d-%02d%02d%02d"`,
  `L"_%03d.log"`, `L"[log], file create error, fname:%s, error:%d, trycount:%d"`,
  `L"TimerQueue::Remove() Error, timer index = %d"`,
  `L"[delayed release], allocation failed, callback:%p, ref1:%p, ref2:%p, ref3:%p"`,
  `L"%sachievement-event(%04d%02d%02d-%02d%02d%02d,%05d)%04d%02d%02d-%02d.log"`.
* Crash codes: `0xC000FFFF` user assert, `0xC00000FD` stack overflow, exception-name table in §3.6;
  `dbghelp` options `SymGetOptions()|0x14`; `MiniDumpNormal`=1.
* Fatal dir: `D:\log\AchievementDaemon\fatal\` (`0xB7210`) from `CrashHandler_SetLogPath`;
  default before init `.\\log\\` (`sub_1EDC0`).
* Console colours table `0xA4250`: `[0x000c,0x0000,0x0008,0x0002,0x0009,0,...]` for levels 0..7.

## 7. Interfaces used from / provided to other subsystems

* **Provided**: `LogWrite/LogWrite0/LogWriteA`, `Log_Create/AddMedia/FlushAndStop/SignalFlush`,
  `Assert_FailW/Assert_FailA`, `ThreadManager_*`, `TimerQueue_*`, `DelayedRelease_Enqueue/Flush`,
  `StringBuilder_Append*`, `CrashHandler_Init/SetLogPath`, `AlertSender_Initialize`.
* **Used**: daemon vtable `+0x10` log tag, `+0x18` time, `+0x28` stop event, `+0x30` CS, `+0x48`
  start time, `+0x718` timer queue, `+0x720` delayed-release manager, `+0x728` config,
  `+0x8` console media; memory manager `data_0xB7428` (`vtable+0x18` alloc, `+0x20` zeroing alloc,
  `+0x28` realloc, `+0x38` free); `RefCnt_AddRef` `sub_66C0` / `RefCnt_Release` `sub_14C0`;
  `sub_2A9B0` = `swprintf_s`; Wave `WSAStartup/connect/WSASend/WSAEventSelect`; `dbghelp.dll`.
* **Config keys** consumed here: `log-path` (`sub_1B30` config+0x10), `log-codepage` (+0x30),
  `dump-type` (+0x40), `alert-send-address` (+0x28, passed to `sub_1C000`),
  `timer-interval`/`timer-max-time` (daemon vtable +0x28/+0x30).

## 8. Differences from the ranking reconstruction

1. **Logging macro**: ranking passes `(tag, __FUNCTION__)`; here `LogWrite(level,file,line,fmt,...)`
   has no tag/function arguments and the tag is baked into the format string (verified at every
   call site, e.g. `L"[achievement-game], ping received..."`).
2. **`__FILE__` strings** are relative here (`"source\Log.cpp"`, `"AchievementDaemon.cpp"`,
   `"data\DataManager.cpp"`, `"..\Packet\FragmentPacket.cpp"`), not the absolute
   `<server>\bloodlib\source\*` paths of ranking; line numbers differ (e.g. `Log.cpp:0xd2` here).
3. **Log object layout**: ranking's `Log` is 0x20 bytes with `Impl*`; here it is a 0x120-byte
   global at `0xB77D0` with inline media arrays, and it **is a `Thread`** (vtable `0x8E258`).
4. **LogBuffer layout** differs: here level +0x78, file +0x80, line +0x88, SYSTEMTIME +0x68,
   message +0x8e, and 9 per-media next pointers at +0x20..+0x60; ranking's embedded console ref
   and tag/function fields at +0x80/+0x88 do not exist here.
5. **LogFile line composition**: here each part is `WideCharToMultiByte`d separately into a byte
   buffer using config `log-codepage` (default 0 = CP_ACP); ranking built one wide line then
   converted to **UTF-8**. The timestamp here is read from the `SYSTEMTIME` at buffer+0x68;
   ranking used a separate packed time at +0x50. Level table identical (0..5 named, 6..11 undef1..6,
   12 blank), but the strings live at `0xA4480` here.
6. **Alert record format**: ranking has `WORD len1 + prefix "ALERT" + WORD len2 + "RankingDaemon" +
   WORD basename len + DWORD line + WORD msg len`; here there is an extra leading total-length WORD
   and a WORD 2, the prefixes are `"ACHIEVEMENTD"` and `"0.0.210.567"`, and a DWORD 0 sits between
   them. Queue/event constants also differ in address (here globals `0xCF880/0xCF8B0/0xCF8B8`).
7. **Alert host/port** here are configured via `WSAStringToAddressW` in `sub_1C000` from
   `alert-send-address` (127.0.0.1:21102); ranking's host/port origin was UNVERIFIED.
8. **Crash handler**: fatal dir is absolute `D:\log\AchievementDaemon\fatal\` here (from log-path),
   ranking used `.\log\fatal\`; basename here includes the TLS thread name
   (`achievement-daemonMain(23812),<ts>`), ranking used `rankingd(<tid>,<ts>)`; the register text
   here has double spaces and RIP/FLG in the third row; exception-name table is larger;
   `MakeDirs` here ignores `CreateDirectoryW` errors (ranking asserts).
9. **Thread manager**: here plain static arrays `{capacity,used,objects,handles}` at the object
   address, no `Impl` allocation; `ThreadProc` stores the object in TLS slot 5; ranking's manager
   has an `Impl*` and slightly different slot semantics.
10. **Timer**: same wheel+heap algorithm but different field offsets (+0x18 start, +0x20/+0x28
    links, +0x30 due/index, +0x34 heap flag) and — importantly — this build's `vtable+0x40`
    `OnTimer` is an empty stub in *all* Timer-derived classes; real timer work is done by
    `HandleEvent` (vtable +0x30) after IOCP posting. Ranking's `HandleEvent()` at +0x40 does the work.
11. **DelayedRelease**: here `Enqueue` takes no callback (fixed `sub_25CC0`) and only two refs;
    `Flush` has throttle/grace fields (+0x48/+0x4c) and posts IOCP event class 10; ranking passes a
    caller callback and three refs and flushes purely by `deadline > now`.
12. **New modules/functions with no ranking counterpart**: `LogNetwork.cpp` (`sub_1B30`,
    `sub_254F0`, `sub_253E0`, `sub_25690`) and all of `StringBuilder.cpp` except one look-alike;
    the `AchievementLog` event-log writer and `TextConsoleMedia` helpers live in the modules
    attributed to `DelayedRelease.cpp`/`StringBuilder.cpp` here.

## 9. Open questions / UNVERIFIED

* `Log+0x18 = 0x3c` meaning (ranking calls a similar field `maxMedia`, but the real cap is 9 at
  +0x88).
* `Log_GetLevel` (`sub_1D1A0`) semantics; `LogMedia` vtable +0x20 return value 2.
* `LogBuffer+0x50` packed time vs the +0x68 SYSTEMTIME: `sub_286E0` uses +0x50 but overlaps the
  per-media next-pointer array; only the console path references it and there are no direct callers
  in the image — the exact layout expected by `bsConsole_sv64.dll` is UNVERIFIED.
* What opens/closes a LogNetwork viewer session (the 16 pointers at `media+0xe8`) — no code
  referencing them other than ctor/dtor/send was found.
* `LogNetwork` level 11 indexes one past `"EDTNRA12345"`.
* `DelayedRelease` threshold values (`+0x48`, `+0x4c`) and their config keys.
* Which `SYSTEMTIME` field order `AchievementLog::MakeFileName` varargs use (`sub_0A000` passes
  locals in an unusual order; the format string is verbatim but argument order is inferred).
* `CrashHandler_Filter` return value: decompiled `return 0` (`EXCEPTION_CONTINUE_SEARCH`), which
  would let the process die; UNVERIFIED whether a wrapper changes it.

## 10. Reconstruction checklist

- [ ] `LogWrite(level,file,line,fmt,...)` with **no tag/func**; keep `__LINE__` from each call site.
- [ ] Global 0x120-byte `Log : Thread`, media arrays at +0x40/+0x88/+0x90/+0xf0; log thread with
      1000 ms WaitForSingleObject, per-second media flush, flush event at +0x38.
- [ ] TLS LogBuffer pool (slot 3), 0x7b8-wchar message at +0x8e, header/SYSTEMTIME at +0x68,
      per-media next pointers at +0x20.
- [ ] `LogMedia` vtable slots +0x08 supports, +0x10 Flush, +0x28 WriteLog; queue at +0xa8/+0xb0.
- [ ] `LogFile` line bytes/formats, `achievement-daemon(...)` base name, hourly rotation,
      code-page conversion, CRLF+NUL terminator, retry logic.
- [ ] `LogNetwork` `"<L>> msg"` packets, level char table, 16 session fan-out.
- [ ] `AlertSender` 10-field binary record, 1000-entry queue, reconnect/Sleep(3000).
- [ ] Crash handler filters, exact report strings, dump-type mapping, dbghelp API table.
- [ ] `ThreadManager` arrays, TLS slot 5, `_beginthreadex`, join/terminate semantics.
- [ ] `TimerQueue` wheel+heap, ms↔ticks, IOCP posting, `HandleEvent` (+0x30) virtual.
- [ ] `DelayedRelease` deadline/grace/throttle, fixed callback, IOCP class 10.
- [ ] `StringBuilder_AppendFormat/AppendMultiByte` and the separate `AchievementLog` writer.
