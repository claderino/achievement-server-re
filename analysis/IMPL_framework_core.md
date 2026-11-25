# IMPL framework_core

Status: COMPLETE for the assigned BloodLib files. All 23 owned `.cpp` files compile with
MSVC 14.44 `cl /std:c++17 /O2 /MT` against the Windows 10 SDK. Compile checks used `/FoNUL`
(no object files or binaries were written or run). No files outside
`C:\serverside_re\achievement\AchievementDaemon\src\BloodLib\` and this note were modified by me.

## Owned files

Headers: `BloodLib.h`, `MemoryManager.h`, `Memory.h`, `Log.h`, `Thread.h`, `Timer.h`,
`DelayedRelease.h`, `AlertSender.h`, `CrashHandler.h`, `PacketFormat.h`, `PacketUtil.h`,
`PacketBuffer.h`, `PacketBufferHandler.h`, `FragmentPacket.h`, `Packet.h`, `LogNetwork.h`,
`Daemon.h`, `XmlReader.h`.

Sources: `Memory.cpp`, `MemoryManager.cpp`, `RefCntObject.cpp`, `Thread.cpp`, `Log.cpp`,
`LogBuffer.cpp`, `LogMedia.cpp`, `LogFile.cpp`, `LogNetwork.cpp`, `PacketFormat.cpp`,
`PacketUtil.cpp`, `PacketBuffer.cpp`, `Packet.cpp`, `PacketBufferHandler.cpp`,
`FragmentPacket.cpp`, `Timer.cpp`, `DelayedRelease.cpp`, `AlertSender.cpp`, `CrashHandler.cpp`,
`XmlReaderLib.cpp`, `ConfigOptions.cpp`, `DaemonConfig.cpp`, `Daemon.cpp`.

Network/Session/Channel/console sources were NOT created here. They were supplied concurrently by
other agents and are left untouched.

## Changes vs ranking and why

1. **LogWrite signature**: `LogWrite(level, file, line, fmt, ...)` only. Ranking passes a tag and
   `__FUNCTION__`; this build bakes tags such as `[achievement-game]` into each literal. `SOURCE_FILE`
   adds the `src\\` prefix; fragment logs use the explicit `..\\Packet\\FragmentPacket.cpp` literal.
2. **Log object**: inline 0x120-byte `Log : ThreadObject` singleton, nine media, twelve level list
   heads and counters. Ranking used a 0x20-byte wrapper plus `Impl*`. `Log_Create()` placement-constructs
   one global object and starts it through `Daemon::Threads()`.
3. **LogBuffer**: raw 0x1000-byte layout with object vtable at +0x00, second console-ref vtable at
   +0x18, nine queue links at +0x20..+0x67, `SYSTEMTIME` bytes at +0x68..+0x77, level +0x78,
   file +0x80, line +0x88, enabled +0x8C, message +0x8E. TLS slot 3 is represented by a
   `thread_local` free-block list. Ranking's tag/function fields do not exist here.
4. **LogMedia**: showfn `1CC20` and `23000` prove `+0x10..+0x6F` is a 12-entry `LogMedia*` next
   array used for level registration, not a critical section/work area; the only queue lock is at
   +0x80. Base size is therefore 0xB8, so `LogFile` fields begin at +0xB8 and `LogNetwork`'s
   queued count occupies +0xB8. This differs from REPORT_framework_core §3.2, which appears to have
   conflated the two areas.
5. **LogFile**: per-part `WideCharToMultiByte` using config code page; timestamp format
   `L"%04d/%02d/%02d-%02d:%02d:%02d.%03d%s%s"` from the record's +0x68 `SYSTEMTIME`; raw bytes
   `0D 0A 00` appended; hourly mode 2 is default; `achievement-daemon(<start>,<pid>)<date>-<hh>.log`.
6. **AlertSender record**: from showfn `1C350`, the record contains an extra `u16 lineTextBytes`
   and text `L"%d,"` between the source basename and the `u32 line`. The original total-length
   formula (`prefix1 + prefix2 + file + message + 0x14`) omits those lineText bytes; the bug is
   preserved. Message capacity is 2000 wchar, queue limit 1000, reconnect sleeps 3000 ms.
7. **CrashHandler**: exact report strings, register block, call-stack block, exception-name table,
   `0xC000FFFF`, dump flags 3/5 default, 7/0x105 for dump-type 0/1, 7/0x147 for type 2.
   Filter returns `EXCEPTION_CONTINUE_SEARCH` as in the decompilation. Dbghelp is loaded dynamically.
8. **Thread**: `ThreadObject` is not refcounted in this build. Vtable order is dtor, Release (+8),
   Name (+0x10), Run (+0x18), Stop (+0x20). `ThreadManager` uses inline arrays `{capacity,used,
   objects,handles,ownerTime}` and a `thread_local` current-thread pointer for original TLS slot 5.
9. **EventObject**: slots are EventClass (+0x20), HandleEvent (+0x28), GetType (+0x30), OnFailed
   (+0x38); Timer adds OnTimer (+0x40), which is the empty stub seen in every Achievement timer
   vtable. `TimerQueue::Update()` returns the detached fired list so the daemon posts each timer to
   IOCP and the worker calls HandleEvent. Heap removals are lazy; wheel removals release through
   `TimerBucket_Remove`, matching showfn `28200`/`28110`.
10. **DelayedRelease**: original two-ref/no-callback queue; fixed callback is the provided
    `Channel_UnbindIfEqual(RefCntObject*,RefCntObject*)`. Throttle/grace are +0x48/+0x4C; default
    1000/10000 ms. IOCP event class is 10.
11. **Packet field engine**: complete alphabet `c Q h E U C u i d f q o s b K P`, `;` separator.
    `fieldCount == 0` or `u64(-1)` means "to NUL". Counts for `b`/`K`/`P` are signed `i16`.
    `P` decompose requires four spare bytes. Exact log file/line strings kept; no tag/function args.
12. **PacketUtil**: two standalone classes preserve the exact original offsets. `RepeatPacketComposer`
    uses count-word pointers +0x18, start indices +0x30, depth +0x3C, sub-formats +0x40, subTop +0xA0.
    `RepeatPacketDecomposer` uses byte offset +0x18, inline u16 counts +0x20, starts +0x28, depth
    +0x34; reserved bytes +0x1C/+0x1E align the verified layout. `PacketFormatIterator` is retained
    only as an interface description and is not a base (MSVC tail padding would shift the derived
    fields). Max nesting is three levels.
13. **PacketBuffer**: no stored plaintext pointer field. The crypto destination is the address
    `buf+0x1E`, overlapping the +0x18 scratch; a computed `Plaintext()` accessor is provided.
    Size word starts at 0 in `Acquire()` and is set to 2 by the caller. Cipher fields are +0xFC0,
    +0xFC4 pad, +0xFC8 pointer, +0xFD0 next. TLS trim threshold is 0x200.
14. **FragmentPacketSplitter**: only AddBuffer/Finalize/Clear (3 slots). `Packet_Release` calls
    slot 2 (`Clear`) and leaves the splitter pointer intact. There is no concatenater/reassembly.
15. **Session_SendFmt**: implemented as a C++17 variadic template in `BloodLib.h`; it forwards all
    register and stack varargs through one `va_list*` to the provided
    `Session_SendPacket(Session*,const char*,va_list*)`, replacing sub_2A5D0's two-register trick.
16. **Daemon ABI**: `DaemonAbi` is a packed byte-exact struct after the implicit vptr; static asserts
    pin offsets +0x08..+0x728 and `sizeof(Daemon)==0x7B0`. Config and exe directory byte capacities
    are 0x104 each (130 wchar). The 16 virtuals follow the Achievement vtable order; +0x38 is
    `PrintVersion`, not a worker-count getter.
17. **Configuration**: exact 23 definitions in the image order, raw numeric/bool defaults from the
    binary table. Since the copied `XmlReader_sv64.dll` reconstruction expects textual defaults,
    `DaemonConfig::Load` builds a temporary converted definition table; the exported raw table stays
    faithful to the original. Module name passed to `LoadConfig` is the daemon log tag.
18. **Integrations**: instead of invented `Framework_*` hooks, `Daemon.cpp` now uses the other
    agents' `Network::Create/Initialize/Finalize` and posts timers through `Network::iocp()` with an
    AddRef for the worker's `CompleteOperationRelease`. `CreateConsole` and no-op perf wrappers are
    implemented locally to avoid unresolved symbols.

## Implemented Log layout

`sizeof(Log)==0x120`, `Log : ThreadObject`:

| Offset | Field |
|---|---|
| +0x00 | vptr (`Log` overrides Name/Run/Stop at slots +0x10/+0x18/+0x20) |
| +0x08 | thread id |
| +0x10 | cached daemon time |
| +0x18 | 0x3C (original field; meaning still UNVERIFIED) |
| +0x20 | owning ThreadManager (points into daemon at +0x18) |
| +0x28 | running |
| +0x30 | enabled |
| +0x31 | flush requested |
| +0x38 | log-thread event |
| +0x40..+0x87 | nine `LogMedia*` |
| +0x88 | media count (max 9) |
| +0x90..+0xEF | twelve per-level `LogMedia*` list heads |
| +0xF0..+0x11F | twelve per-level counters |

`LogBuffer` is exactly 0x1000 bytes; `LogMedia` 0xB8; `LogFile` 0x508; `LogNetwork` 0x168;
`PacketBuffer` 0xFD8; `Timer` 0x38; `TimerQueue` 0x78; `Daemon` 0x7B0. All are compile-time asserted.

## Packet field-engine test plan

No binary was run; this is the test matrix for a future harness:

1. **Fixed widths**: compose `"cQhEUCui d f qo"` with distinctive values and assert exact LE bytes;
   decompose back into correctly typed outputs. `f` composes from `double` to 4-byte float but
   decomposes as four raw bytes.
2. **String `s`**: compose a 3-wchar string -> `[03 00][UTF-16LE]`. Decompose with cap 4 succeeds,
   cap 3 logs `string buffer is too small`; negative wire count logs `length underflow`; short
   source logs `length overflow`. Output is NUL terminated and zeroed before validation.
3. **Blobs `b`/`K`**: negative signed count logs `src size underflow`; cap < count logs
   `not enough buffer`; short source logs `buffer overflow`; success copies `*cap = count`.
4. **Property `P`**: type 0 logs `invalid property type id`; negative id logs `src count underflow`;
   negative count logs `src size underflow`; cap too small logs `not enough buffer`; a packet with
   only `5+count` bytes (no four spare) must log `buffer overflow` and return 0.
5. **Counts**: `fieldCount` 0 and `u64(-1)` both stop at NUL; a positive count stops at that index;
   return value is bytes moved masked to 16 bits.
6. **Unknown/overflow**: unknown character logs `Unknown type %C` at 0xB1/0x193; compose overflow
   logs `Compose overflow.` at 0xBC; fixed-width decompose overrun logs `Decompose overflow.` at 0x19D.
   All logs must show `src\PacketBuffer.cpp` and no tag/function arguments.
7. **Repeats**: `C...;` compose writes a zero u16 count slot, advances two bytes, increments the
   count per `NextElement`, skips to just past the matching `;` (nesting-aware), rejects depth > 2
   with a non-fatal log. Decompose reads the wire count into `counts[depth]`, records the start index,
   advances `index` and byte `offset` by 2, then `Packet_DecomposeAt` advances by the field-engine
   byte count and by the original fieldCount on the format index.
8. **Fragmentation**: first fragment total accumulates previous payloads, middle fragments carry
   `0xFFFFFFFF`, final fragment is `0` unless it is also first; `Packet_Release` invokes `Clear`
   and never a `Destroy` slot.
9. **Header/send**: composed packets are `[u16 length incl. itself][u16 command][fields]`;
   capacity 3998, max 4000. `Session_SendFmt` forwards every argument correctly.

## Externs needed from other subsystems

All are declared in comments/headers and were satisfied by the concurrently supplied files:

- `Session_GetId(const Session*)` — `Session.cpp`.
- `Session_SendPacket(Session*, const char*, va_list*)` — `Session.cpp`; used by `Session_SendFmt`.
- `Channel_UnbindIfEqual(RefCntObject*, RefCntObject*)` — `Channel.cpp`; fixed delayed-release callback.
- `NetIocp()` — `Network.cpp`; used by DelayedRelease.
- `Network::Create/Instance/Initialize/Finalize/iocp()` — `Network.h/.cpp`.
- `CreateWindowConsole()`, `CreateServiceConsole()`, `runAsServiceConsole(Daemon*)`,
  `InstallService(...)`, `UninstallService(...)`, `StartPipeConsole(Daemon*)`, `StopPipeConsole()`.
- `XmlReader_sv64.dll` exports: `GetInterfaceVersion`, `CreateXmlReader`, `DestroyXmlReader`,
  `CreateXmlConfigReader`, `DestroyXmlConfigReader`, `EncodeToConfigPacket`,
  `DecodeFromConfigPacket`.
- Application agent supplies `AchievementDaemon` overrides for the 16 Daemon virtuals and the
  data/DB/event/log subsystems reached through `initLog`, `initialize`, `initNetwork`, `onStart`,
  `shutdown`, `reload`, `PrintVersion`.

Implemented locally to avoid unresolved symbols: `CreateConsole`, `StartPerfCounters`,
`StopPerfCounters`, `SetPerfCounterValue`, `Session_SendLogPacket`, `IpToWideString` is from
`Network.cpp`, and `Daemon_Start`/`Daemon_CreateConsole`/`Daemon_FormatPath` wrappers.

## UNVERIFIED items

- `Log+0x18 == 0x3C` meaning; kept verbatim.
- `LogBuffer+0x50` packed timestamp expected by `bsConsole_sv64.dll`; our `ILogBufferRef::FormatTimestamp`
  reads the +0x68 `SYSTEMTIME`, which is the authoritative value in this build.
- No code in the image attaches LogNetwork viewer sessions; `Attach`/`Detach` are provided but their
  original callers are unknown. Level 11 reads one past `"EDTNRA12345"`; our implementation uses `?`.
- AlertSender's total-length field omission of lineText bytes is preserved from the assembly; whether
  it is an original bug or a different field interpretation is UNVERIFIED.
- CrashHandler's `Assert_FailA` exception information is one pointer to `{file,line,message}`; the
  exact original struct shape is inferred. PE export ordinal lookup uses a 0x1000-byte function
  window because `IMAGE_EXPORT_DIRECTORY` has no `SizeOfCode` field in the modern SDK.
- DelayedRelease thresholds 1000/10000 ms come from REPORT_framework_core §3.9; the config keys that
  originally set +0x48/+0x4C were not identified.
- Config module name: `achievement-daemon` (the log tag) is passed to `XmlReader`; the live file uses
  that module name, but an alternative `achievementd` is possible for generated files.
- Config descriptions with Korean text were copied from the image table; the temporary textual
  defaults are a compatibility bridge for the reconstructed DLL, not part of the original binary table.
- ThreadManager::Stop matching: the decompiled comparison at `26739` is ambiguous; our API matches by
  `ThreadObject*`, which is what callers use.
- TimerQueue heap removals are lazy and do not Release in `Remove` (matching showfn `28110`); callers
  must still drop their own reference after removal.
- `f` decompose writes four raw bytes; no application format uses `f`, so caller interpretation is unknown.
- Fragment total field runtime values were never observed on live traffic.
- `P` decompose's four-spare-byte requirement and rotation modes 3/4 are ported verbatim but untested
  against live traffic/logs.
