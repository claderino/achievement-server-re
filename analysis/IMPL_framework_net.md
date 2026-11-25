# IMPL framework_net — AchievementDaemon BloodLib network/framework implementation notes

Target directory: `C:\serverside_re\achievement\AchievementDaemon\src\BloodLib\`.
Reference reconstruction: `C:\serverside_re\ranking\RankingDaemon\src\BloodLib\` + the ranking reports.
Authority for this build: `analysis\REPORT_framework_net.md`, `REPORT_packet.md`,
`REPORT_channels.md`, `WIRE_PROTOCOL.md` and the named decompilation.

## What changed vs the ranking reconstruction, and why

All changes below are driven by REPORT_framework_net.md §8 (and REPORT_packet.md §8 for the
packet-facing calls). Items where the ranking code was *deliberately not copied* because the
original binary has a defect are marked **SAFETY**.

1. **Logging ABI.** This build's `LogWrite` has four fixed arguments
   `(level, file, line, fmt, ...)` — no tag/`__FUNCTION__`. All log calls in my files use
   `LOG(level, line, L"[tag], ...")` with `kSourceFile = L"src\\File.cpp"` and the original
   decimal/hex line numbers from the reports. `LogWrite0(file, line, errorCode, apiName)` has no
   level argument. `CRASH()` uses the same 4-argument entry point. Ranking's extra tag/function
   arguments are absent.
2. **Network is a plain singleton, not a RefCntObject.** No vtable, no `new Impl`, no ranking-style
   double-init early return. Fields: workerCount +0x00, worker array +0x08, `Port*[24]` at
   +0x10..+0x88, auxiliary manager +0xD0 (unused), IOCP +0xD8. `Network::Create(ThreadManager*)`
   takes the daemon-owned thread manager; WSAStartup(2.2); the global termination key is allocated
   but never posted by Finalize. `Finalize` stops workers with wait 0 then waits 2000 ms and
   terminates/removes each, then clears all 24 ports (twice, as in the binary), closes the IOCP,
   decrements the init counter; no WSACleanup.
3. **OpenPort signature/defaults.** `OpenPort(id, port, SessionHandler*, PacketBufferHandler*)`,
   no type argument, capacity hard-coded 10000, 100% preallocated. id 1/2 are the application's
   internal/manage ports. `StopPort(id)` is implemented correctly (uses its argument); the binary's
   "always stop port 1" defect is documented, not reproduced.
4. **Port / SessionPool.** Port is a plain object with an implicit refcount (not a RefCntObject);
   SessionHandler at +0x70 is embedded (not AddRef'd); cloned packet prototype at +0x78;
   `noDelayDisabled` is always set so TCP_NODELAY is never enabled. SessionPool uses 0x2000-byte
   elements in VirtualAlloc chunks sized to the system allocation granularity, a free-list at
   Session+0x60, 100% preallocation, and **explicitly frees its arena chunks** (the original leaks
   them — SAFETY). Protected-deque mode stays off.
5. **Listener lifetime.** `Listener` AddRefs *itself* for the live listen socket (not its Port),
   keeps a non-owning Port pointer, 128 AcceptEx slots of 0xC8 bytes with 0x20+0x20 address
   buffers, and re-posts after every completion. Each posted AcceptEx holds one Listener reference
   (SAFETY: the original had no operation reference).
6. **Session layout.** Six-slot EventObject vtable (EventClass 3, HandleEvent at +0x28); embedded
   Connection at +0x188, RecvContext at +0x1000, send context at +0x1A0; two 42-entry descriptors
   with backing arrays inside the Session at +0x800/+0xBF0. No heap `Impl`, no concatenated
   FragmentPacketConcatenater, no `ChannelManager` (renamed `SessionHandler`). Minimum packet size
   comes from the prototype's virtual `MinPacketSize()` (2); it is a minimum, not a maximum.
7. **Synchronous receive.** `Session::ProcessRecv` validates and calls
   `SessionHandler::PacketHandler` synchronously on a non-owning stack `Packet` view; no
   ThreadFreePacketPump, no event-class 0x80 jobs.
8. **Send queue.** Gathered WSASend with two descriptors (42 WSABUFs initially, doubled on growth,
   `count+1 >= capacity`), one PacketBuffer reference per entry, next group issued from the
   completion, transferred-byte count ignored. Slots live at Session+0x1E8/+0x210, backing arrays
   at +0x800/+0xBF0.
9. **No reconnect machinery.** Reconnect option 2 is rejected explicitly instead of copying the
   original's null `ConnectionCtx`/`Timer` dereference (SAFETY); the application uses option 1.
   The dormant `ConnectionCtx` layout is kept in NetworkInternal.h for documentation.
10. **Worker.** Hard-coded dispatch: failed Listener completions call
    `Listener::OnFailedEvent`, failed Session completions call `Session::OnFailedEvent`, then the
    daemon's `FailedEventObjectHandler` (extern, comment block below). Timer jobs and delayed
    release jobs are dispatched by `EventClass`. IOCP wait 1000 ms. **Operation references are
    consumed here** (see next section).
11. **Channel.** Base API is Bind/Detach/GetSession + abstract `GetChannelValue` (slot 7);
    ranking's `SendFmt`/`SendPacketPtr`/`CloseSession` are not in this build and are not provided.
    Unbind is symmetric and identity-checked (SAFETY — see below).
12. **Consoles.** PipeConsole is a Thread-derived object with four message-mode UTF-16LE pipes,
    case-sensitive `state-req`, `state-req2`, `cooldown-req`, `reload-req`, immediate enqueue
    acknowledgements, 1000 ms poll, 5000 ms watchdog, 60 s frozen threshold, state table with
    `COOLDOWNED` (not `COOLDOWNEND`). WindowConsole loads bsConsole_sv64.dll, does not check the
    version, passes `GetName()` twice as title/class, no fallback console, `SetState` only calls
    DLL slot 11, `Printf` uses slot 13 with 10000 ms, `EnqueueLogRecord` is slot 14 on the raw
    LogBuffer. WinServiceConsole uses `ACHIEVEMENTD`, accepts STOP only, maps state 4/2 only, and
    explicitly reports SERVICE_STOPPED on clean exit (SAFETY: original never does). Install uses
    `"<exe>" "--conf=<dir>"`; uninstall polls without an iteration cap in the original — we cap
    at 60 iterations (SAFETY).

## Exact reference-counting design (teardown race fixed)

Reference owners of a `Session`:

| # | Owner | Acquired | Released |
|---|---|---|---|
| 1 | port slot / pool | `SessionPool_Alloc` (ctor = 1) | `Port_RemoveBySession` / `Port_Clear` |
| 2 | **one per posted async operation** (recv, send, connect) | immediately before `WSARecv` / `WSASend` / `ConnectEx` | by the worker that dequeues that completion, *after* `HandleEvent`/`OnFailedEvent` |
| 3 | bound `Channel` | `Channel::Bind` | `Channel::Detach` / `UnbindIfEqual` / `~Channel` |
| 4 | session's back-reference to its Channel | `Channel::Bind` (`channel->AddRef`) | cleared before releasing in unbind / `~Session` |
| 5 | transient callers | `Port_CreateSession` temp, `Session_GetChannel`, `Channel_GetSession` | their respective Release |

The original has owner #2 missing: the worker AddRefs the completion key only for the duration of
the dispatch, and the poster does not AddRef. That leaves a window where worker A posts the next
recv, worker B removes the slot and drops the last "real" reference, and A's dispatch Release then
destroys/recycles a Session with a live overlapped operation. The fix:

* `Session::PostRecv`, `QueueAndSend` and the (rejected) connect path call `AddRef()` on the
  session **before** the Winsock call and store the fact in `pendingIo_`. On synchronous failure
  (anything other than `WSA_IO_PENDING`) they Release it immediately.
* `IoWorkerThread::Run` does **not** AddRef a completion key that is a Session/Listener with an
  outstanding operation reference; the operation reference *is* its dispatch reference and is
  Released after the callback. Non-I/O completion keys (timer jobs, delayed-release jobs) still
  get a dispatch AddRef. A single helper `DispatchCompletion` implements this.
* `pendingIo_` is decremented in the same place the operation reference is released. When it
  reaches zero and teardown is pending, an event is signalled.
* `Session::BeginTeardown()` sets `closing_`, calls `CancelIoEx(socket, nullptr)`, closes the
  socket and waits (bounded, 2 s) for `pendingIo_ == 0`. `Port::Clear`/`Network::Finalize` call it
  for every session before dropping slot references. Because the destructor/recycle path runs only
  at refcount zero, and operation references are held until their completions are dispatched, no
  completion can observe a recycled key.
* Listener gets the same treatment: one reference per posted AcceptEx, consumed by the worker.

Channel symmetry and re-entrancy:

* `Bind`, immediate `Detach`, delayed `UnbindIfEqual`, `~Channel` and `~Session` all take the
  channel lock. `UnbindIfEqual(ch, saved)` compares `ch->session == saved` before clearing; if the
  channel was rebound, a stale delayed node does nothing.
* Every unbind clears **both** back-pointers (`ch->session = nullptr` and `s->channel = nullptr`)
  under the lock before releasing either object. The destructor only clears `s->channel` when it
  equals `this`.
* Delayed nodes still AddRef Channel and Session, so draining them cannot free either object
  mid-callback; `Network::Finalize` calls `TheDelayedRelease().FlushAll()` and
  `TimerQueue` teardown before clearing ports.

Externs needed from other modules (declared in the comment block at the top of `Network.cpp`):
`blood::DaemonMillis()`, `blood::LogWrite/LogWrite0`, `blood::Assert_FailW/Assert_FailA`,
`blood::TheLog()`, `blood::TheDelayedRelease()`, `blood::DaemonTimers()`,
`blood::Daemon::Instance()`, `blood::Packet_ComposeFields`, `blood::PacketBuffer::Acquire`,
`blood::Packet_Release`, `blood::ComposeFormatV` (or the local shim),
`blood::Crypto_EncryptChain` if present, `AchievementDaemon::FailedEventObjectHandler`
(the application's `sub_02BB0`), `g_daemon`/session-handler vtables from the application.

## Integration notes after the other agents merged the shared headers

`BloodLib.h`, `PacketBufferHandler.h`, `DelayedRelease.h`, `Thread.h`, `Packet*.h`, `Log.h`,
`Daemon.h` and `MemoryManager.h` were concurrently rewritten by the other agents while I was
writing my files. I adapted my code to those merged interfaces instead of fighting them:

* `RefCntObject` in the merged header exposes `RefCnt_AddRef/Release(obj,file,line)` and a virtual
  `Release(file,line)`; it has no parameterless `AddRef()`. `Channel.h` therefore defines the small
  `NetRefObject`/`NetEventObject` mixins (guarded by `BLOOD_NET_REF_MIXIN_DEFINED`) that provide the
  spelling my files use and intercept the last release via `OnLastRelease()`. `Session` overrides
  `OnLastRelease()` to recycle through `SessionPool`; `Channel` overrides it only through the base.
* `PacketBuffer` is not a `RefCntObject` in the merged header; release it with its own virtual
  `Release(file,line)` rather than `RefCnt_Release`.
* The merged `TrustedPacketBufferHandler` has a 4-argument `Validate(Session*, const u16*, int,
  u16**)`; my extra unused 5th argument was dropped. Its `Create`/`Destroy` slots and 8-byte
  allocation remain documented in the report but are the packet agent's responsibility.
* The merged `DelayedRelease::Enqueue(deadline, ref1, ref2)` has no callback argument and calls the
  external `Channel_UnbindIfEqual(RefCntObject*, RefCntObject*)`. `Channel.cpp` defines exactly that
  function and performs the identity-checked unbind there. Enqueue takes the two references.
* The merged `ThreadObject` is NOT a `RefCntObject`; `ThreadManager::Start` takes an optional thread
  id. `IoWorkerThread` and the console threads are declared in my headers and registered/started
  through the daemon's or a local `ThreadManager`.
* The merged `Console` base has Open/Close/SetState/SetTitle/Print; my console classes implement
  those plus the binary's Printf/WriteLog/ProcessLogRecords methods as ordinary members.
* `_vswprintf_c_l` needs a locale_t in the WinSDK 10.0.26100 headers, so the console formatters use
  `vswprintf_s` (same output, no locale argument).
* The merged `PacketFormat.h` declares `ComposeFormatV`, used by `Session::SendPacket`.
* The merged `PacketBufferHandler.cpp` (owned by another agent) calls an external
  `Session_GetId(const Session*)`; `Session.cpp` now defines it. The application's channel send
  helpers call the free `Session_SendPacket(Session*, const char*, va_list*)` declared in the
  merged `BloodLib.h`; `Session.cpp` defines that too, forwarding to the static member.

Compile-check: all thirteen assigned .cpp files compile cleanly with
`cl /std:c++17 /O2 /MT-equivalent flags /EHsc /W3 /I <shared BloodLib dir>` (MSVC 14.44,
WinSDK 10.0.26100). No binary was run and no port/DB was opened. Object files were removed.

## Remaining integration risks (not compile errors)

* `Port::Clear` deletes the SessionPool. If any Session still holds non-slot references (a Channel
  or application temporary) when the port is torn down, `Session::OnLastRelease()` later calls
  `port->RecycleSession()` on a deleted pool. The intended application ordering is to close all
  channels/delayed nodes before `Network::Finalize`; this is assumed, not enforced.
* `Network::Finalize` now cancels/awaits I/O **before** stopping workers (the original stops them
  first). This is a deliberate SAFETY deviation so completions can release their operation
  references. With the original ordering the new op-reference design would deadlock the 2-second
  wait.
* `IoWorkerThread::Run` uses `RefCnt_Release` for the dispatch reference and calls
  `CompleteOperationRelease` for the poster's reference; for Session keys the latter decrements
  `pendingIo_` and Releases. A completion posted without a preceding op AddRef (only possible for
  timer/job keys, which take a different path) would underflow; all I/O paths in my files AddRef
  before posting.

## UNVERIFIED / open questions

* Exact original C++ class names for the RTTI-stripped framework classes; the names used here come
  from the source modules and the ranking reconstruction.
* Whether the daemon's console base class in the integrator's `Daemon.h` has the same virtual set
  as the binary's Console vtable (Open/Close/SetState/Printf/WriteLog/control). My console classes
  implement the binary's methods and the ranking `Console` pure virtuals; the integrator may need
  to align `Daemon.h`.
* `LogWrite0`'s exact parameter list in this build: the brief describes
  `LogWrite0(file, line, errorCode, apiName)` at level 0; ranking declares
  `LogWrite0(level, file, line, fmt, ...)`. I use the former and declare it locally; the
  integrator must make `Log.h` match.
* The original's `Port+0x12` (NODELAY disabled) is set unconditionally; whether this was intended
  is unknown. I reproduce it.
* `Network+0xD0` and the unused termination key at global `B79E0` have no consumers.
* `31510`/`31520` are unreferenced leaves region-attributed to Listener; I omit them.
* The diagnostic bitmap at Session+0x88 is logged but its perf-counter meaning is outside this
  area; the code stores/updates the bit masks but does not interpret them.
* Pipe console states 4/5 (`PipeConsole+0x58`) are formatted but the modules that set them are
  outside this area.
