# REPORT framework_net

All RVAs refer to `AchievementDaemon.unpacked.exe` (image base `0x140000000`). Decimal source line numbers are given where log records matter. “Ranking RVA” means the counterpart in the second binary, not an address in this image. `UNVERIFIED` is used where the binary does not settle a point.

## 1. Summary

* This is a single-IOCP, multi-worker framework. `Network::Create` (`24C60`) allocates a **plain, non-polymorphic 0xE0-byte Network object** and calls `WSAStartup(2.2)`. `Network::Initialize` (`24400`) resolves AcceptEx/GetAcceptExSockaddrs/ConnectEx/DisconnectEx (`24F20`), creates the IOCP, and starts `2 * processorCount` workers when the configured count is zero (`24DE0`). The application calls it once from `AchievementDaemon::InitializeNetwork` (`02430`).
* The application opens exactly two ports: id 1 = config `internal-port` (live 22200), id 2 = config `manage-port` (live 32200), both through `Network::OpenPort` (`24830`). **This build always requests 10,000 sessions and preallocates 100% of them** (`24830` -> `2E990` -> `2E510`), unlike the ranking reconstruction's type-dependent defaults.
* A `Session` is a six-vtable-slot `EventObject` (`92DA0`), not the larger inheritance layout suggested by the ranking headers. A `Listener` also has six slots (`951F0`). Failed-completion dispatch is **hard-coded in the worker** (`2F560`) to `Listener` event class 2 and `Session` event class 3; there is no virtual `OnFailedEvent` and no `OnSessionX` family in these vtables.
* Receive framing is `[u16 total length including length word][u16 command][fields]`, length 2..4000 (`25280`). Bytes accumulate in a 4008-byte session buffer; `Session::ProcessRecv` (`2A370`, physically in `Packet.cpp`) calls the port's `SessionHandler::PacketHandler` synchronously. **This binary has no ThreadFreePacketPump.**
* Sends use two gather-buffer descriptors, initially 42 `WSABUF`s each, with one packet reference per entry (`2FE10`, `30170`, `302D0`). A completion releases the entire completed group and immediately issues the next group (`2A7E0`, `2FFB0`). Partial sends are not accounted for.
* The exact asynchronous lifetime is important: the IOCP does **not** own a reference. The worker `AddRef`s a completion key only while dispatching (`2F560`). Posting a new recv/send does **not** add an operation reference. The slot's session reference, channel references, and delayed-release node references are the remaining owners. This leaves a real multi-worker teardown race, detailed in §5.6.
* `Channel` (`912B0`) has Bind/Detach/GetSession plus an abstract eighth slot. It has **no base SendFmt/SendPacketPtr/CloseSession methods**. The delayed callback (`25CC0`) is named `UnbindIfEqual` in the ranking reconstruction but in this binary **does not compare its session argument at all**.
* The pipe console is four message-mode instances of `\\.\pipe\bns_daemon_%08x`, UTF-16LE request/reply strings, 0x2000-byte buffers (`2C760`, `2BAE0`). `cooldown-req` and `reload-req` replies report **enqueue success immediately**, not command completion.
* The window console loads `bsConsole_sv64.dll`, but does not check `GetInterfaceVersion`, has no fallback console, passes the daemon name as both title and class name, and its `SetState` only calls the DLL's state-text slot (`2D170`, `2D4F0`).
* The service console uses service name `ACHIEVEMENTD` (`74918`). Clean shutdown does **not** report `SERVICE_STOPPED`: `Daemon::Run` sets console state 1, but `WinServiceConsole::SetState` (`2D830`) only handles states 4 and 2.

## 2. Functions

### 2.1 Network, Port, Listener, Connection

| RVA | Inferred signature | Purpose |
|---|---|---|
| 24310 | `Network* Network_ctor(Network*)` | assert singleton empty; allocate unused 0x18-byte termination key at global `B79E0`; zero worker/port/IOCP fields |
| 24400 | `bool Network_Initialize(u32 workerCount)` | resolve Winsock extensions; set running; create IOCP; start workers; first-call crypto guard |
| 24540 | `void Network_Finalize()` | stop/free workers; clear/free 24 ports; decrement init count; close IOCP |
| 24830 | `bool Network_OpenPort(u32 id,u16 port,SessionHandler* mgr,PacketBufferHandler* prototype)` | allocate 0x80-byte Port; capacity fixed 10000; start listener; store at `Network+0x10+(id-1)*8` |
| 24A80 | `bool Network_StartPort(u32 id)` | validate id 1..24; require listener for nonzero port; set opened/initialized |
| 24B50 | `bool Network_StopPort(u32 id)` | **always stops port id 1**, ignoring its argument |
| 24BD0 | `const wchar_t* IpToWideString(in_addr)` | TLS ANSI/wide conversion; wide buffer at TLS+0x50, capacity 31 |
| 24C60 | `Network* Network_Create(ThreadManager* daemonThreads)` | allocate Network, ctor, save global thread manager at `B79D8`, `WSAStartup(2.2)` |
| 24DE0 | `bool Network_InitWorkers(u32 count)` | allocate worker array and 0x48-byte workers; register with daemon ThreadManager; sleep 1 s |
| 24F20 | `bool Network_ResolveWinsockExtensions()` | temporary overlapped TCP socket; four `WSAIoctl`s; globals `B79E8..B7A00` |
| 2E420 | `SessionPool::~SessionPool()` | assert cleared; destroy recycled deque; delete two critical sections |
| 2E510 | `bool SessionPool_Initialize(pool,u32 max,u32 percent)` | preallocate `max*percent/100` sessions from 64-KiB VirtualAlloc chunks |
| 2E640 | `Session* SessionPool_Alloc(pool,PacketBufferHandler* prototype)` | free list/recycled deque/new arena slot; ctor Session; AddRef owning Port |
| 2E850 | `void Port_RemoveSession(Port*,Session*)` | decrement global live count; run Session destructor body; return Session to pool; Release Port |
| 2E8F0 | `void SessionPool_Free(pool,Session*)` | push on free list, or PAGE_NOACCESS + protected deque if enabled |
| 2E990 | `bool Port_Initialize(Port*,u32 id,u16 port,u32 capacity,HANDLE iocp,SessionHandler* mgr,PacketBufferHandler* prototype)` | create pool, slot array, optional Listener; clone packet prototype |
| 2EB90 | `void Port_Clear(Port*)` | close/release Listener; remove all Sessions; destroy prototype; release pool; zero fields |
| 2ECE0 | `Session* Port_CreateSession(Port*,u64* id,SOCKET accepted,in_addr ip,u16 port,u32 option)` | allocate slot; AddRef temporary; OnAccept; undo on failure |
| 2EDB0 | `bool Port_RemoveBySession(Port*,Session*)` | clear matching slot under CS; decrement count; Release slot reference |
| 2EF20 | `longlong* Port_AllocSlot(Port*,u64* id)` | capacity check; pool alloc; round-robin free-slot search; build `portId<<32|slot` |
| 2F090 | `void Port_ReleaseSessionPool(Port*)` | mark pool uninitialized; Release and null it |
| 2F100 | `SessionPool_deque_dtor(deque*)` | clear/free deque map |
| 2F150 | `SessionPool_deque_push_back(deque*,Session**)` | grow and append |
| 2F210 | `SessionPool_deque_iterator(deque*,iter* out)` | copy begin/end/cursor |
| 2F230 | `SessionPool_deque_grow(deque*)` | MSVC deque map growth/copy |
| 2F370 | `SessionPool_deque_clear(deque*)` | destroy nodes/map and reset |
| 2F420 | `SessionPool_deque_block_dtor(block*)` | free one deque block |
| 2F460 | `SessionPool_fill_zero(void** p,u64 n)` | zero pointer array |
| 305B0 | `Connection::~Connection()` | close socket if valid |
| 30C90 | `Listener::~Listener()` | atomically take/close listen socket; Release Listener's socket-lifetime self-reference |
| 30D00 | `bool Listener_Initialize(Listener*,Port*,HANDLE iocp,u16 port)` | socket/bind/optional NODELAY/IOCP/listen(128); post 128 AcceptEx operations |
| 30FA0 | `void Listener_CloseListenSocket(Listener*)` | atomic close + self-Release helper |
| 30FE0 | `bool Listener_OnAccept(Listener*,OVERLAPPED_EX*)` | CompleteAccept; close failed accepted socket; re-post slot |
| 31090 | `bool Listener_OnFailedEvent(Listener*,OVERLAPPED_EX*)` | log; close accepted socket; re-post |
| 31120 | `bool Listener_PostAccept(Listener*,int slot)` | lazily create accept socket; AcceptEx(0 data, 0x20+0x20 addresses) |
| 31240 | `bool Listener_CompleteAccept(Listener*,OVERLAPPED_EX*)` | accept context; peer extraction; create Session; post first recv |
| 31510 | `UNVERIFIED_31510()` | unreferenced leaf returning 20; region-attributed to Listener, no callers/vtable refs |
| 31520 | `UNVERIFIED_RoundedSize(a,b,c)` | unreferenced `ceil((a-1+b)/a)*c`; no callers/vtable refs |
| 2A7E0 | `bool Session_OnSendComplete(Session*)` | remove sent group; send next group; clear sendPending only when state != Closing |
| 305F0 | `bool Connection_Accept(Connection*,ULONG_PTR key,HANDLE accepted,u32 ip,u16 port)` | validate; associate socket with global IOCP; store peer |
| 30750 | `bool Connection_ConnectAndAssociate(Connection*,ConnectionCtx*,bool noDelayDisabled)` | create/associate socket; ConnectEx; getsockname/debug log |
| 30940 | `bool Connection_CompleteAsyncConnect(Connection*,ConnectionCtx*)` | SO_UPDATE_CONNECT_CONTEXT; move socket/peer into Connection |
| 30A00 | `bool Connection_AsyncRecv(Connection*,OVERLAPPED*)` | one-buffer WSARecv |
| 30A80 | `bool Connection_AsyncSend(Connection*,OVERLAPPED*)` | gathered WSASend using `ov+0x30` descriptor |
| 30B00 | `SOCKET Connection_CreateConnectSocket(bool noDelayDisabled)` | overlapped TCP socket; zero SO_LINGER/SO_DONTROUTE; optional NODELAY; bind wildcard |

### 2.2 Session, SessionBuffer, PacketBufferHandler, worker

| RVA | Inferred signature | Purpose |
|---|---|---|
| 28F00 | `Session* Session_ctor(Session*,u32 portId,PacketBufferHandler* prototype)` | refcount 1; vtable; CS; embedded static-page allocator; clone prototype; minimum packet size |
| 28EE0 | `Session* Session_dtor_thunk(Session*,...)` | vtable slot 0; calls ReleaseResources |
| 290A0 | `void Session_ReleaseResources(Session*,...)` | manager slot 2; close socket; release channel/buffers/concatenater/timer; delete CS |
| 292E0 | `bool Session_Initialize(Session*,Port*,u64 id,u32 option)` | construct embedded Connection/RecvContext/SendBuffer; store id/port/option |
| 29490 | `bool Session_OnAccept(Session*,Port*,u64* acceptedSocket,u64 id,in_addr ip,u16 port,u32 option)` | initialize; manager OnAccept; associate socket; state Connected; diagnostic bitmap/log |
| 296E0 | `bool Session_TryReconnect(Session*)` | log; running/option/timer/state/deadline checks; state ReconnectWait; first connect or 5-s timer |
| 298E0 | `bool Session_Connect(Session*)` | retry counter; state Connecting; ConnectEx; on failure schedule 5-s retry |
| 29AD0 | `bool Session_Close(Session*,bool force)` | close state machine; drain sends; reset to Idle; optional reconnect/remove decision |
| 29CB0 | `bool Session_StartRecvLocked(Session*)` | lock and call StartRecv |
| 29CF0 | `bool Session_StartRecv(Session*)` | require Connected; size WSABUF to `4008-used`; post WSARecv |
| 29DE0 | `bool Session_HandleEvent(Session*,OVERLAPPED*,u32 bytes)` | connect/recv/send completion switch |
| 2A1F0 | `void Session_OnFailedEvent(Session*,OVERLAPPED*)` | clear pending flag; manager OnClose; Close(false); remove from port |
| 2A370 | `bool Session_ProcessRecv(Session*)` | validate/frame loop; synchronous PacketHandler; memmove remainder |
| 2A580 | `Channel* Session_GetChannel(Session*)` | return authenticated channel with AddRef |
| 2A5D0 | `void Session_SendFmt(Session*,const char* fmt,...)` | two-register varargs shim to SendPacket |
| 2A600 | `void Session_SendPacket(Session*,const char* fmt,va_list)` | TLS packet; compose fields; queue under lock; release temp |
| 2A7A0 | `void Session_Destroy(Session*)` | **vtable slot 2 destructor body**: find Port by id and return Session to pool |
| 2A8B0 | `bool Session_QueueAndSend(Session*,Packet**)` | require Connected; add send buffers; issue WSASend |
| 2A9B0 | `Session_FormatWide(wchar_t*,size_t,fmt,...)` | `_vswprintf_c_l` shim |
| 2A9E0 | `Session_SendDaemonVersion(Console*)` | format `"%s %s"` and call console printf |
| 2E300 | `SessionPool* SessionPool_ctor(pool,u32 portId)` | refcount 1; two CSs; element size 0x2000; chunk size allocation granularity; deque |
| 2E400 | `SessionPool* SessionPool_dtor_thunk(pool*)` | destructor thunk |
| 2FE10 | `SendContext* SessionSendBuffer_Add(session,Packet** list)` | split packet chain; AddRef packets; append WSABUFs; grow at capacity |
| 2FFB0 | `SendContext* SessionSendBuffer_RemoveSent(session)` | Release completed packets; select next nonempty descriptor |
| 30170 | `bool SessionSendBuffer_Initialize(sendBuffer,u8* arena)` | two 42-entry descriptors; backing arrays at arena and arena+0x3F0 |
| 30210 | `void SessionSendBuffer_Clear(sendBuffer)` | release both descriptors; free grown arrays |
| 302D0 | `void SendBufferDesc_Grow(desc*)` | double WSABUF and packet arrays |
| 30440 | `void SendBufferDesc_ReleasePackets(desc*)` | Release and zero all packet references |
| 25200 | `TrustedPacketBufferHandler* TrustedPacketBufferHandler_ctor(this,placement*)` | placement/allocation ctor, 8 bytes |
| 25250 | `void TrustedPacketBufferHandler_dtor(this)` | free through memory manager |
| 25280 | `int TrustedPacketBufferHandler_Validate(this,Session*,u16* hdr,int available,void* unused,u16** out)` | length 2..4000; return length, 0 if incomplete, -1 invalid |
| 25340 | `int PacketBufferHandler_ValidateNoCopy(...)` | return first u16 and optionally output header pointer |
| 2F4A0 | `bool IoWorkerThread_Init(worker,u32 id,Network*)` | id >= 1; store Network/id; hard-code failure callback `02BB0` |
| 2F490 | `const wchar_t* IoWorkerThread_GetName()` | returns `L"IoWorker"` |
| 2F540 | `void IoWorkerThread_PostEmpty(worker*)` | vtable helper: post zero completion with null key |
| 2F860 | `void IoWorkerThread_PostTermination(worker*)` | vtable helper: post global termination key; not used by Finalize |
| 2F560 | `void IoWorkerThread_Run(worker*)` | TLS id; srand; 1-s GQCS loop; AddRef key; dispatch success/failure; Release key |

### 2.3 Channel and consoles

| RVA | Inferred signature | Purpose |
|---|---|---|
| 25A20 | `Channel::~Channel()` | clear/release bound session and session's channel reference; base destructor |
| 25AB0 | `void Channel_Bind(Channel*,Session*)` | AddRef session; if session has no channel, store channel and AddRef channel |
| 25B70 | `void Channel_Detach(Channel*,Session*,bool immediate)` | mismatched-session log; delayed enqueue or immediate unbind |
| 25CC0 | `void Channel_UnbindIfEqual(Channel*,Session*)` | delayed callback; **ignores Session argument**; unbinds current session |
| 25D20 | `Session* Channel_GetSession(Channel*)` | AddRef bound session unless invalid flag set |
| 25E50 | `void* LoadConfigViaXmlReader(name,module,line,configDir)` | load `achievementd.config.xml` through XmlReader interface 13 |
| 26220 | `DaemonConfig_FreeString(void*)` | config-string allocator callback |
| 2B660 | `void PipeCommandProcessor_ProcessCommands(list*)` | case-sensitive cooldown/reload dispatch; return values ignored |
| 2B3B0 | `void PipeCommandProcessor_dtor(this)` | vtable slot 2 destructor body |
| 2B470 | `PipeCommandProcessor* PipeCommandProcessor_dtor_thunk(this)` | vtable slot 0 thunk |
| 2B4E0 | `void PipeCommandProcessor_dtor_body(this)` | alternate destructor body |
| 2B550 | `void PipeCommandProcessor_Run(this*)` | 1-s event poll; detach/process/free command list |
| 2B700 | `bool PipeCommandProcessor_QueueCommand(processor,wchar_t** argv,int argc)` | allocate 0x20 node; link; signal event |
| 2B7C0 | `void PipeCommandList_Clear(list*)` | LocalFree argv and free nodes |
| 2B860 | `PipeConsole* PipeConsole_ctor(this)` | Thread fields; CS spin 4000; embedded command processor; state/frozen lists; four zeroed pipe slots |
| 2B970 | `PipeConsole* PipeConsole_dtor_thunk(this)` | thunk |
| 2B990 | `void PipeConsole_dtor(this)` | shutdown; destroy processor/lists; close event; delete CS |
| 2BA40 | `bool PipeConsole_Start(this)` | create pipes; start command thread; only then start pipe thread |
| 2BAE0 | `void PipeConsole_ProcessRequest(console,PipeCtx*)` | NUL-terminate; parse command line; format response |
| 2BC80 | `void PipeConsole_CheckFrozenThreads(this)` | every 5 s; >60 s since thread tick; maintain frozen list; log/assert |
| 2C040 | `void PipeConsole_ResetThreadTicks(this)` | set manager epoch and each running thread's last tick |
| 2C140 | `void PipeConsole_FormatReply(PipeCtx*,fmt,...)` | `_vswprintf_c_l` into 0x1000-wchar reply; store byte count |
| 2C1B0 | `int PipeConsole_GetStateText(this,wchar_t* out,int* cap)` | state 4: thread state messages; state 5: frozen names; other: empty |
| 2C2F0 | `void PipeConsole_ReplyState(console,PipeCtx*)` | `state-ok <state> <thread-text>` |
| 2C380 | `void PipeConsole_ReplyState2(console,PipeCtx*)` | `state-ok2 <state> <daemon-version> <thread-text>` |
| 2C420 | `void PipeConsole_PipeThread(this)` | WaitForMultipleObjects(4,...,1000); connect/read/process/write/disconnect state machine |
| 2C760 | `bool PipeConsole_CreatePipes(this)` | PID name; four events and four message-mode named pipes; initial ConnectNamedPipe |
| 2C8E0 | `bool PipeConsole_ConnectPipe(handle,ov*)` | ConnectNamedPipe; handle ERROR_PIPE_CONNECTED and IO_PENDING |
| 2C980 | `void PipeConsole_DisconnectPipe(ov*)` | DisconnectNamedPipe; repost connect |
| 2C9F0 | `void PipeConsole_UpdateThreadState(this,wchar_t* detail)` | update existing `"flushed"` record or append one |
| 2CB10 | `bool PipeConsole_AddThreadState(list*,name,detail)` | allocate 0x218 node; copy two 129-wchar strings |
| 2CBC0 | `void PipeThreadStateList_Clear(list*)` | free all 0x218 nodes |
| 2CC60 | `void PipeConsole_Shutdown(this)` | stop both threads (2 s, then TerminateThread); close pipes/events; clear lists |
| 2CE50 | `WindowConsoleThread* WindowConsoleThread_dtor_thunk(this)` | thunk (region mislabeled PipeConsole) |
| 2CE70 | `WindowConsoleThread* WindowConsoleThread_dtor(this)` | close started-event holder; base Thread destructor |
| 2CF00 | `void WindowConsoleThread_WaitStarted(this)` | wait INFINITE on started event; close/free holder |
| 2CF80 | `void WindowConsoleThread_Run(this)` | signal started; TLS/random init; call DLL `ShowRun` |
| 2CFC0 | `bool WindowConsole_ExitCallback()` | signal daemon stop event |
| 2CFF0 | `void WindowConsole_ReloadCallback()` | queue `L"reload-req"` |
| 2D020 | `void WindowConsole_ShutdownCallback()` | call daemon Cooldown |
| 2D040 | `WindowConsole* WindowConsole_ctor(this)` | Console base ctor; zero DLL/window/callback fields |
| 2D0C0 | `WindowConsole* WindowConsole_dtor_thunk(this)` | thunk |
| 2D0E0 | `WindowConsole::~WindowConsole()` | Close; destroy DLL object; delete Console CS |
| 2D170 | `bool WindowConsole_Open(this)` | load DLL; resolve exports; CreateConsoleWindow; slot 0; start/wait window thread; FreeConsole |
| 2D440 | `void WindowConsole_Close(this)` | stop window thread; DLL Destroy; DestroyConsoleWindow; FreeLibrary |
| 2D510 | `void WindowConsole_ProcessLogRecords(this,LogBuffer* list)` | for enabled records, call DLL slot 14 (`EnqueueLogRecord`) |
| 2D590 | `bool WindowConsole_WriteLog(this,int level,u64 timestamp,file,int line,fmt,va_list)` | build TLS LogBuffer; dispatch to ProcessLogRecords |
| 2D650 | `void WindowConsole_Printf(this,fmt,...)` | format 0x7B8 wchars; DLL slot 13 (`ShowMessage`, 10000 ms) |
| 2D6F0 | `ConsoleBase::~ConsoleBase()` | delete CS at +0x80 |
| 2D720 | `void WinServiceConsole_ControlCallback(DWORD control)` | forward control to daemon Console vtable slot 12 |
| 2D750 | `bool WinServiceConsole_Open(this)` | assert/set global service-console singleton |
| 2D7D0 | `void WinServiceConsole_ReportStopped(this)` | state STOPPED, exit code 1, checkpoint/wait 0 |
| 2D830 | `void WinServiceConsole_SetState(this,int state)` | only 4 -> RUNNING and 2 -> STOP_PENDING |
| 2D8C0 | `void WINAPI WinServiceConsole_ServiceMain(DWORD,LPWSTR*)` | parse `--conf`; register handler; START_PENDING; call Daemon_Run; report failure |
| 2DA50 | `void WinServiceConsole_Printf(this,int level,fmt,...)` | format 255 wchars; WriteEventLog(level==0) |
| 2DAC0 | `void WinServiceConsole_ControlHandler(this,DWORD control)` | STOP signals daemon event; other controls re-report current status |
| 2DB00 | `bool WinServiceConsole_ReportStatus(this,DWORD state)` | fill checkpoint/wait hint; SetServiceStatus |
| 2DB80 | `wchar_t* WinServiceConsole_FormatError(out)` | FormatMessage + `"%s (0x%x)"` |
| 2DC30 | `void WinServiceConsole_WriteEventLog(bool error,msg)` | store last error; ReportEvent two strings, event id 0 |
| 2DD60 | `bool WinServiceConsole_Install(postfix)` | CreateService ACHIEVEMENTD[+postfix], own process, demand start |
| 2DFE0 | `bool WinServiceConsole_Uninstall(postfix)` | ControlService STOP; poll until not STOP_PENDING; DeleteService |
| 2E270 | `RefCntObject_dtor_thunk(this)` | shared COMDAT thunk |
| 2E280 | `void RefCntObject_Destroy(this,ptr,file,line)` | call slot 0 destructor then memory-manager free |
| 2E2D0 | `RefCntObject* RefCntObject_dtor(this)` | shared COMDAT destructor |

Supporting address-selection functions, although outside the assigned source modules, are covered because the task explicitly asks for them: `GetHostNameEx` (`27750`), `GetAllIpAddresses` (`278B0`), and `Daemon_SelectNetworkAddresses` (`22000`). `GetAdaptersInfo` appears only in crypto `NIC::Initialize` (`32020`), not in address selection.

## 3. Data structures

### 3.1 Reference-counted object ABI

`RefCntObject` layout is `+0x00 vptr`, `+0x08 u32 allocation size/tag low half`, `+0x0C s32 refcount`, `+0x10 ref-history pointer`. `RefCnt_Release` (`014C0`) decrements atomically; on zero it calls **vtable slot 1** (`015B0`), which tail-calls **slot 2**. Thus the meaningful virtual layout is:

| Slot | Meaning |
|---|---|
| 0 | scalar deleting destructor thunk (calls body, then may free) |
| 1 | destructor dispatch thunk (`015B0`) |
| 2 | actual destructor/resource-release body |
| 3 | Release/no-op helper (`015C0`) |
| 4+ | class-specific virtuals |

This corrects the ranking headers, which labeled slots 1/2 as AddRef/log-forward.

### 3.2 Network (0xE0 bytes, no vtable/RTTI)

| Offset | Type | Meaning |
|---|---|---|
| +0x00 | u32 | worker count |
| +0x08 | IoWorkerThread** | worker array |
| +0x10..+0x88 | Port*[24] | indexed by `id-1` |
| +0xD0 | void* | optional auxiliary thread-manager object; never assigned in this build |
| +0xD8 | HANDLE | IOCP |

Globals: `B79D0` Network singleton; `B79D8` daemon-owned ThreadManager; `B79E0` unused 0x18-byte termination key; `B7795` network-running byte; `B7AD0` crypto-init counter; `B7B08` network-init count; `B79E8/B79F0/B79F8/B7A00` AcceptEx/GetAcceptExSockaddrs/ConnectEx/DisconnectEx pointers (`24310`, `24C60`, `24DE0`, `24F20`).

### 3.3 Port (0x80 bytes, no vtable/RTTI)

| Offset | Type | Meaning |
|---|---|---|
| +0x00 | u32 | port id |
| +0x04 | u16 | listen port |
| +0x08 | HANDLE | IOCP |
| +0x0C | s32 | implicit Port refcount used by Sessions |
| +0x10 | u8 | opened/accepting |
| +0x11 | u8 | initialized |
| +0x12 | u8 | **NODELAY-disabled; set to 1 unconditionally** |
| +0x14 | u32 | active/initialized flag set by Port_Initialize |
| +0x18 | u32 | capacity (10000 from Network_OpenPort) |
| +0x1C | u8 | session-pool initialized |
| +0x28 | CRITICAL_SECTION | slot-array lock |
| +0x50 | Session** | capacity-sized slot array |
| +0x58 | SessionPool* | embedded-allocator owner |
| +0x60 | Listener* | listener, if any |
| +0x70 | SessionHandler* | embedded application manager; not AddRef'd |
| +0x78 | PacketBufferHandler* | cloned per-port prototype |

`SessionPool` (0xD0 bytes, vtable `94268`, slots 0 `2E400`, 1 `015B0`, 2 `2E280`, 3 `015C0`): `+0x0C` refcount; `+0x18` port id; `+0x1C` initialized; `+0x1D` protected-deque flag (always 0); `+0x20/+0x28` free-list head/tail; `+0x30` list CS; `+0x58` element size 0x2000; `+0x60` VirtualAlloc chunk size (`GetSystemInfo.dwAllocationGranularity`, 64 KiB on the dump); `+0x68/+0x70` arena cursor/end; `+0x78` arena CS; `+0xA0..+0xD0` recycled-session deque (`2E300`). Returned sessions use `Session+0x60` as free-list next pointer (`2E8F0`).

### 3.4 Listener (0x6428 bytes)

Vtable `951F0`, six slots: 0 `30C90`, 1 `015B0`, 2 `015E0`, 3 `015C0`, 4 `4D010` (returns event class 2), 5 `30FE0` (OnAccept).

| Offset | Type | Meaning |
|---|---|---|
| +0x18 | Port* | owner pointer, **not reference-counted** |
| +0x20 | SOCKET | listen socket |
| +0x28 + i*0xC8 | AcceptSlot[128] | 200 bytes each |

AcceptSlot: `+0x00 OVERLAPPED`; `+0x20 u32 context=2`; `+0x28 u32 index`; `+0x30 SOCKET`; `+0x38 u8 address[0x80]`; `+0xB8/+0xBC u32 lengths=0x20` (`30D00`, `31120`). Listener ctor refcount 1 is the Port's reference; successful Initialize AddRefs **the Listener itself** for the live listen socket (`30D00`, line 0x47). There is no Port AddRef.

### 3.5 Connection, contexts, Session

`Connection` is embedded at `Session+0x188`; vtable `94F48`, one slot `305B0`. Fields: `+0x08 SOCKET`, `+0x10 in_addr`, `+0x14 u16 port`.

`Session` allocation is 0x2000 bytes; object resources extend through `+0x1FF4`. Vtable `92DA0`, exactly six slots: 0 `28EE0`, 1 `015B0`, 2 `2A7A0` (destructor/recycle body), 3 `015C0`, 4 `0AC30` (returns 3), 5 `29DE0` (HandleEvent).

| Offset | Type | Meaning |
|---|---|---|
| +0x08/+0x0C/+0x10 | tag/refcount/history | ctor tag becomes 0x70A |
| +0x18 | CRITICAL_SECTION | send/recv-start lock |
| +0x40 | Connection* | points to +0x188 |
| +0x48 | SessionSendBuffer* | points to +0x1A0 |
| +0x50 | u32 | state 0 Idle, 1 Closing, 2 Closed, 3 Connecting, 4 ReconnectWait, 5 Connected |
| +0x54 | u32 | option; application passes Port+0x14 = 1, so reconnect option 2 is not enabled |
| +0x58/+0x59/+0x5A | u8 | recvPending/sendPending/connectInProgress |
| +0x60 | void* | free-list next when recycled |
| +0x68 | u64 | session id |
| +0x70 | u32 | port id |
| +0x74 | u32 | successful-connect count |
| +0x78 | u32 | minimum framed packet size (2) |
| +0x80 | u64 | last activity, GetTickCount64 minus daemon base |
| +0x88 | u64 | packed diagnostic bitmap index/bit masks |
| +0x90 | StaticPageAllocator | page = Session+0x250..+0x800; owns cloned objects |
| +0xB8 | Port* | owner, one Port reference held |
| +0xC0 | Channel* | bound channel, one channel reference held |
| +0xD0 | u8 | unbound/closing flag |
| +0xD8 | ConnectionCtx* | reconnect context; **never allocated in this build** |
| +0xE0 | RecvContext* | points to +0x1000 |
| +0xE8 | PacketBufferHandler* | per-session clone |
| +0xF0 | FragmentPacketConcatenater* | optional clone |
| +0xF8 | Timer* | reconnect timer; never installed in this build |
| +0x100 | u32 | option copy |
| +0x108/+0x110/+0x118/+0x120 | void* | packet-split/concat context |
| +0x188 | Connection | embedded |
| +0x1A0 | SessionSendBuffer/SendContext | persistent send context and queue |
| +0x800 | u8[0x7E0] | two 0x3F0-byte descriptor backing arrays |
| +0x1000 | RecvContext | embedded |

`RecvContext`: `+0x00` allocator vtable `94D00`; `+0x08 OVERLAPPED`; `+0x28 context=0x10`; `+0x38 WSABUF`; `+0x48 u32 bytesReceived`; `+0x4C u8 data[0xFA8]` (`292E0`, `29CF0`).

`ConnectionCtx` layout used by dormant reconnect code: `+0x00 OVERLAPPED`; `+0x20 context=3`; `+0x28 completion key`; `+0x30 SOCKET`; `+0x38 sockaddr_in`; `+0x48 connected byte`; `+0x50 deadline tick`; `+0x58 retry count` (`296E0`, `298E0`, `30750`, `30940`).

`SessionSendBuffer` at Session+0x1A0: `+0x00` vtable `94CF8`; `+0x08 OVERLAPPED`; `+0x28 context=0x12`; `+0x30 Session*`; `+0x38 current sending descriptor`; `+0x40 packet prototype`; `+0x48/+0x70` two 0x28-byte descriptors; `+0x98 current queued descriptor`; `+0xA0 queued-byte high-water mark. Descriptor: `+0 u8 allocated`, `+4 u32 capacity`, `+8 u32 count`, `+0x10 WSABUF*`, `+0x18 Packet**`, `+0x20 next` (`292E0`, `30170`, `2FE10`, `2FFB0`).

### 3.6 Channel and packet handler

Channel base vtable `912B0`: 0 `0AC10` destructor thunk, 1 `015B0`, 2 `015E0`, 3 `015C0`, 4 `25AB0` Bind, 5 `25B70` Detach, 6 `25D20` GetSession, 7 `4F320+0x20` abstract/no-op base slot. Fields: `+0x18 Session*`, `+0x21 u8 sessionInvalid`, `+0x28 u8 useDelayedRelease`; derived data follows (`25A20..25D20`). The two application channel vtables are `7B288` (game) and `7B2D8` (manage), both inheriting slots 4..6 unchanged.

`SessionHandler` vtable `74DD8`, seven slots: 0 destructor, 1 destructor dispatch, 2 `019B0` no-op resource callback, 3 OnAccept, 4 OnConnect, 5 OnClose, 6 PacketHandler. The application overrides slots 3..6 (`74E18`, `74E58`).

`TrustedPacketBufferHandler` vtable `74F48`: 0 `3A760` destructor thunk, 1 `25200` ctor, 2 `25250` dtor, 3 `18610` no-op, 4 `4D010`, 5 `25280` Validate, 6 `25340` ValidateNoCopy. Object size is 8 bytes (`25200`).

### 3.7 PipeConsole

`PipeConsole` is a Thread-derived object of approximately 0x10AA8 bytes. Thread vtable `93850` begins 0 `2B970`, 1 `06A10+0x10`, 2 `2B3B0`, 3 `2C420` Run, 4 `06A30` stop. Confirmed fields: `+0x08 thread id`, `+0x10 last tick`, `+0x18 max frozen seconds = 60`, `+0x20 ThreadManager*`, `+0x28 running`, `+0x30 queue event`, `+0x38 CS`, `+0x58 daemon/thread state`, `+0x60 frozen-list sentinel (+0x278)`, `+0x490 thread-state-message sentinel (+0x6A8)`, `+0x8C0 watchdog initialized`, `+0x8C4 max-frozen assert threshold (always 0)`, `+0x8C8 embedded command processor`, `+0x9A8 + i*0x4038` four pipe contexts, `+0x10A88` four event handles (`2B860`, `2C760`).

Pipe context: `+0x00 OVERLAPPED`; `+0x18 event handle`; `+0x20 pipe HANDLE` (overlays OVERLAPPED.Internal); `+0x28 state`; `+0x2C io-pending`; `+0x30 transferred/byte count`; `+0x38 wchar_t read[0x1000]`; `+0x2038 wchar_t reply[0x1000]` (`2C420`, `2C760`). The read NUL is written at `read[(bytes>>1)]`; a full 0x2000-byte read therefore writes the NUL into the first reply wchar (`2BAE0`).

Command node is 0x20 bytes: `+0 next`, `+8 prev`, `+0x10 wchar_t** argv`, `+0x18 int argc` (`2B700`). Command processor is a five-slot Thread (`93878`) with Run `2B550`; it polls its event for 1000 ms, processes the pending list, and frees nodes/argv (`2B550`, `2B660`, `2B7C0`). Frozen/state nodes are 0x218 bytes with 129-wchar name at +0x10 and 129-wchar detail at +0x110 (`2BC80`, `2CB10`).

### 3.8 WindowConsole and WinServiceConsole

Console base vtable `90BF0`, six slots (destructor/thunks/no-ops). `WindowConsole` vtable `939D0`, 14 slots: 0 `2D0C0`, 1 `4D190`, 2 `18610`, 3 `0E610`, 4 `2AFE0` (window-console query = true), 5 `2D510` ProcessLogRecords, 6 `2D170` Open, 7 `2D440` Close, 8 `2D4F0` SetState, 9 `2D650` Printf, 10 `2D6D0` no-op, 11 `2D590` WriteLog, 12 `4D190` no-op, 13 `2D6E0` SetTitle.

Fields: `+0x08 log-media index`, `+0x30..+0xB7` Console base state/title`, `+0xB8 WindowConsoleThread*`, `+0xC0 HMODULE`, `+0xC8 IConsoleWindow*`, `+0xD0 GetInterfaceVersion`, `+0xD8 CreateConsoleWindow`, `+0xE0 DestroyConsoleWindow`, `+0xE8 bool reloadEnabled=1`, `+0xF8 bool shutdownEnabled=1`, `+0x100/+0x108/+0x110` callbacks/hook (`2D040`, `2D170`). The 0x38-byte window thread has vtable `939A8` = Thread's five slots followed by WindowConsole's 14 slots; `+0x30` points to an 8-byte started-event holder (`2CE70`).

`WinServiceConsole` is 0xE8 bytes, vtable `93E20`, 14 slots: 0 `2D6F0`, 1 `47770`, 2 `18610`, 3 `0E610`, 4 `2AFE0`, 5 `18610`, 6 `2D750` Open, 7 `2D7D0` ReportStopped, 8 `2D830` SetState, 9 `2DA50` Printf, 10 `2D6D0`, 11 `18610`, 12 `2DAC0` ControlHandler, 13 `18610`. `+0xB8 last Win32 error`, `+0xBC checkpoint counter`, `+0xC0 SERVICE_STATUS` (type/current/controls/exit/checkpoint/wait/specific), `+0xE0 SERVICE_STATUS_HANDLE` (`2D750`, `2D8C0`, `2DB00`, `2DC30`).

## 4. Externally visible behaviour

### 4.1 TCP framing and socket options

* All network sockets are IPv4 TCP. Listener and connect sockets use `WSASocketW(2,1,6,NULL,0,WSA_FLAG_OVERLAPPED)` (`30D00`, `31120`, `30B00`).
* Listener binds wildcard, backlog 128. Because Port+0x12 is set to 1, **TCP_NODELAY is not enabled** (`2E990`, `30D00`). Connect sockets likewise skip NODELAY when the passed disable flag is nonzero (`30B00`).
* Accepted socket: `SO_UPDATE_ACCEPT_CONTEXT=0x700B` (`31240`). The following two setsockopts use **Listener+0x58**, which is accept slot 0's socket, not necessarily the accepted socket: option 0x1002 (SO_DONTROUTE) and 0x1001 (SO_BROADCAST), value 0; return values ignored (`31240`).
* Connect socket: options 0x1002 and 0x1001 set to a **DWORD zero**, then optional NODELAY, bind wildcard (`30B00`). On completion `SO_UPDATE_CONNECT_CONTEXT=0x7010` (`30940`).
* IOCP worker timeout 1000 ms (`2F560`); worker shutdown wait 2000 ms before TerminateThread (`24540`); Network worker startup sleeps 1000 ms (`24DE0`).
* Session id is `((u64)portId<<32)|slot`; slot 0 is valid (`2EF20`). Capacity check is `liveCount >= capacity` (`2EF20`).
* Packet length is a **signed u16 comparison** against 2 and 4000; incomplete packet returns 0 (`25280`). Receive capacity is 4008 (`29CF0`).

### 4.2 Pipe protocol

Pipe name format, RVA `935E0`, instantiated at `2C760`:

```text
\\.\pipe\bns_daemon_%08x
```

`%08x` is `GetCurrentProcessId()`. Four instances; `CreateNamedPipeW` open mode `0x40000003` (PIPE_ACCESS_DUPLEX|FILE_FLAG_OVERLAPPED), pipe mode `6` (PIPE_TYPE_MESSAGE|PIPE_READMODE_MESSAGE|PIPE_WAIT), max instances 4, in/out buffer 0x2000, default timeout 5000 ms (`2C760`).

Requests are one UTF-16LE message, NUL-terminated by the server and parsed with `CommandLineToArgvW`. Command matching is **case-sensitive**. Responses are one UTF-16LE message in the 0x2000-byte reply buffer, including the terminating NUL; byte count is `_vswprintf_c_l` result * 2 (`2BAE0`, `2C140`).

| Request | Response |
|---|---|
| `state-req` | `state-ok <STATE> <THREAD-TEXT>` (`2C2F0`) |
| `state-req2` | `state-ok2 <STATE> <DAEMON-VERSION> <THREAD-TEXT>` (`2C380`) |
| `cooldown-req` | `cooldown-ok` if queue allocation succeeds, otherwise `cooldown-fail` (`2BAE0`) |
| `reload-req` | `reload-ok` if queue allocation succeeds, otherwise `reload-fail` (`2BAE0`) |
| anything else / parse failure | `error "invalid cmd"` (`2BAE0`) |

State table at `A4420`, indices 0..9: `UNKNOWN`, `STOPPED`, `STOPPING`, `STARTING`, `RUNNING`, `INVALID`, `FLUSHING`, `COOLDOWNING`, `COOLDOWNED`, `RELOADING`. Out-of-range state maps to `UNKNOWN` (`2C2F0`, `2C380`).

`<THREAD-TEXT>` is empty unless PipeConsole+0x58 is 4 or 5. State 4 formats each thread-state record as `"<name>:<detail>" ` with a trailing space; state 5 formats each frozen record as `"<name>" ` (`2C1B0`). The special state record `"flushed"` is inserted/updated by `2C9F0`.

The command processor later calls `Daemon_Cooldown` (`21310`) or `Daemon_Reload(L"reload-req",1)` (`211F0`), case-sensitively, and discards the Boolean result (`2B660`). Therefore `*-ok` does not mean the operation succeeded. No command-completion wait exists in this build.

### 4.3 Window console ABI

Host loads `L"bsConsole_sv64.dll"` and resolves `GetInterfaceVersion`, `CreateConsoleWindow`, `DestroyConsoleWindow` (`2D170`). It stores but **never calls** GetInterfaceVersion. `CreateConsoleWindow(HMODULE)` returns the byte-identical DLL's 17-slot interface wrapper. The host calls:

```text
slot 0  Create(0, daemon->GetName(), daemon->GetName(), 0, ExitCallback,
              &reloadEnabled, &shutdownEnabled, 0, HookStub)
slot 1  Destroy()
slot 2  ShowRun()                 // on WindowConsoleThread
slot 4  SetTitle(title)
slot 11 SetStateText(stateName)
slot 13 ShowMessage(text,10000)
slot 14 EnqueueLogRecord(LogBuffer* at record+0x18)
```

Both title and class name are `L"AchievementDaemon"` (`01710`, called twice at `2D170`), not the ranking title. HookStub is `18610` (`ret 0`). ExitCallback (`2CFC0`) only signals daemon stop event `Daemon+0x28`. The host waits for the window thread's started event, then `FreeConsole()` (`2CF00`, `2D170`). If DLL load/create/Create fails, Open returns false; there is no text fallback.

The DLL interface (DLL RVAs, from the byte-identical reconstructed `bsConsole_sv64.dll`) is: 0 `10F0` Create, 1 `11B0` Destroy, 2 `1240` ShowRun, 3 `1290` GetHwnd, 4 `12A0` SetTitle, 5 `12B0` SetConnected, 6 `1310` EnableConnect, 7 `1320` EnableReload, 8 `1330` EnableShutdown, 9 `1340` Connect, 10 `1380` Disconnect, 11 `13C0` SetStateText, 12 `13F0` SetBusyText, 13 `1450` ShowMessage, 14 `14B0` EnqueueLogRecord, 15 `14C0` SetCounters, 16 `10C0` ResetAndDestroy.

### 4.4 Service console

* Service name `L"ACHIEVEMENTD"` at RVA `74918`; daemon name `L"AchievementDaemon"` at `741A8`; description `L"Blade&Soul OuterWorld AchievementDaemon"` at `74200`.
* `StartServiceCtrlDispatcherW` table uses the daemon's service-name virtual and ServiceMain `2D8C0` (`21CF0`).
* ServiceMain parses arguments beginning `--conf` and copies `argv[i]+7` to Daemon+0x5E (`2D8C0`). It registers control handler `2D720`, initializes `SERVICE_WIN32_OWN_PROCESS=0x10`, `SERVICE_START_PENDING=2`, controls accepted `SERVICE_ACCEPT_STOP=1`, checkpoint previous+1, wait hint 5000, then calls `Daemon_Run` (`21400`).
* State mapping in `2D830`: 4 -> `SERVICE_RUNNING`; 2 -> `SERVICE_STOP_PENDING`; all other states ignored. `2DB00` supports arbitrary states and uses checkpoint 0/wait 0 for STOPPED(1) or STOP_PENDING(2).
* Control 1 signals Daemon+0x28 and does not immediately report STOP_PENDING; Daemon_Run's state-2 transition does. Other controls re-report current status (`2DAC0`).
* On clean `Daemon_Run` return, ServiceMain simply returns. Since state 1 is ignored, **SCM is never explicitly told SERVICE_STOPPED**. On start failure it writes `L"Daemon Start failed"` and calls ReportStopped, which uses exit code 1 (`2D7D0`, `2D8C0`).
* Event-log text is `"%s %s: %d"` = daemon name, message, GetLastError; two ReportEvent strings; type 1 error or 4 information; event id 0 (`2DC30`).
* Install command line is `"<module>" "--conf=<confdir>"`; service type own process, start demand, error normal (`2DD60`). Uninstall polls `QueryServiceStatus` once per second with **no iteration limit** while STOP_PENDING (`2DFE0`).

### 4.5 Address selection

`GetHostNameEx` (`27750`): null output -> 3; WSAStartup failure -> 4; gethostname failure -> 5 and output `"0.0.0.0"`; success strips at first dot.

`GetAllIpAddresses` (`278B0`): output/capacity invalid -> 3; WSAStartup failure -> 4. For a non-null host it deduplicates IPv4 addresses from `getaddrinfo(AF_INET,SOCK_STREAM,IPPROTO_TCP)`, `gethostbyname`, and `GetAdaptersAddresses(AF_INET,GAA_FLAG_INCLUDE_PREFIX=0x10,...)`. The adapter buffer starts at 0x3C00 bytes; on ERROR_BUFFER_OVERFLOW it frees and retries the **same size**, up to three times, rather than resizing to the returned requirement (`278B0`). Null-host handling is inverted: successful gethostname returns 5 with count 0; failure falls through with an uninitialized hostname buffer (`278B0`).

`Daemon_SelectNetworkAddresses` (`22000`) requests up to 16 addresses. Optional configured public/internal addresses are mask-matched first. Internal preference ranks 10/8 = 3, 172.16/12 = 2, 192.168/16 = 1, other = 0, replacing only with a strictly better rank. Public candidates exclude 169.254/16, 127/8, 224/4 and 240/4. If no internal address is found it logs `[%s], internal address is not found; set public address` (line 0x349) and falls back to public; if neither exists it logs line 0x34d. `GetAdaptersInfo` is used only by crypto NIC initialization (`32020`), not here.

### 4.6 Principal log/assert strings

All use this build's four-fixed-argument macro: level, relative file, decimal line, format. File strings are `source\Network.cpp`, `source\Port.cpp`, etc.; some template diagnostics retain the absolute Garena BloodLib path.

| RVA / line / level | Format |
|---|---|
| 24400 / 84 / 0 | `== CRASH == ASSERT CRASH` |
| 24400 / 89 / 0 API | `CreateIoCompletionPort` |
| 24400 / 96 / 0 | `Worker Thread Initialize Error` |
| 24400 / 103 / 0 | `Crypt Module initialized failed(%d)` (value 4) |
| 24C60 / 346 / 0 API | `WSAStartup` |
| 24F20 / 413/425/434/443 / 0 API | `WSASocket()` / `WSAIoctl()` |
| 2E510 / 54 / 0 | `== CRASH == [port], session pool is already initialized, id: %d` |
| 2E510 / 89 / 0 | `[port], cannot make session, id: %d` |
| 2E850 / 149 / 0 | `== CRASH == [port], invalid session in removing, id: %d` |
| 2EF20 / 605 / 0 | `Session List if full, %d` |
| 2EF20 / 648 / 1 | `[session], created, port-id:%u, session-id:%I64x, session:%p` |
| 2EDB0 / 476 / 1 | `[session], removed, port-id:%u, session-id:%I64x, session:%p` |
| 30D00 / 82 / 0 API | `bind()` |
| 30D00 / 82 / 0 API | `listen()` failure also logs `bind()` |
| 31090 / 144 / 0 API | `[listener], handle failed event received, port:%d, id:%u, socket:%I64x, internal:%I64x` |
| 31240 / 190 / 0 | `[listener], port is not opened, id:%d, port:%d` |
| 31240 / 224 / 0 | `[listener], cannot make new session, port:%d, remote-address:(%s:%d)` |
| 29490 / 448 / 0 | `[session], Connection::Accept failed, id:%I64x, this:%p, error:%d` |
| 29490 / 460 / 0 | `[session], OnAccept failed, id:%I64x, this:%p` |
| 29490 / 471 / 1 | `[session], accepted from, port id: %u, session id:%I64x, this:%p, ip:%s, port:%d, socket:%p` |
| 29CF0 / 712 / 0 | `[session], recv error; Connection::AsyncRecv failed, id:%I64x, this:%p, error:%d` |
| 29DE0 / 760 / 0 | `[session], recv zero; socket has closed, id:%I64x, this:%p` |
| 29DE0 / 765 / 0 | `[session], invalid received size, id:%I64x, this:%p, bytes:%d` |
| 2A370 / 772 / 0 | `[session], packet handler failed, id:%I64x, this:%p, port-running:%s` |
| 2A370 / 978 / 0 | `[session], clear recv buffer error, id:%I64x, this:%p` |
| 29AD0 / 641 / 1 | `[session], something remain to send, id:%I64x, this:%p` |
| 2A8B0 / 1254 / 0 | `[session], cannot send packet; async send failed, id:%I64x, this:%p, state:%d, socket:%I32x, error:%d` |
| 25280 / 63 / 0 | `== CRASH == [session], TrustedPacketBufferHandler; invalid packet size, id:%I64X, header->size:%d` |
| 2F560 / 89/121/130/135 / 1 | `[worker], run flag has off; stop, id: %d`; `[worker], stopped, id: %d`; `[worker], IOCP error, error: %d`; `[worker], event object handle failed, id: %d` |
| 2BAE0 / 226 / 0 | `[pipe-console], invalid request, cmd:%s` |
| 2BC80 / 311 / 0 | `[thread], thread frozen, name:%s, id:0x%08x, frozen-seconds:%d, max-frozen-seconds:%d` |
| 2C420 / 476 / 0 | `[pipe-console], WaitForMultipleObject error, error:%d` |
| 2C420 / 802/834/867 / 0 | `[pipe-console], connect failed, error:%d`; `[pipe-console], invalid pipe state, state:%d` |
| 2D8C0 / 0x20 etc. | `RegisterServiceCtrlHandler failed`, `SetServiceStatus failed`, `Daemon Start failed` |

## 5. Algorithms

### 5.1 Network lifecycle and worker loop

```c
Network* Create(ThreadManager* daemonThreads) {          // 24C60
    assert(!g_network);
    n = alloc(0xE0); Network_ctor(n);                    // 24310
    g_network = n; g_daemonThreads = daemonThreads;
    if (WSAStartup(0x202, &ws) != 0) { log; return NULL; } // leaves g_network set
    return n;
}

bool Initialize(count) {                                // 24400
    assert(g_network);
    ResolveWinsockExtensions();                          // 24F20
    g_running = true;
    g_network->iocp = CreateIoCompletionPort(INVALID_HANDLE_VALUE,0,0,0);
    if (!iocp) { g_running=false; return false; }
    if (!InitWorkers(count)) return false;               // 24DE0
    if (g_cryptCounter <= 0) { g_cryptCounter=4000; Crypto_Init(); return true; }
    log("Crypt Module initialized failed(%d)",4); return false;
}
```

There is no “already initialized” early return and Initialize does not increment `B7B08`. A second call creates another IOCP/worker set and then fails the crypto guard.

```c
void WorkerRun(worker) {                                 // 2F560
    TLS.workerId = worker->id;
    srand(worker->id + time(NULL));
    for (;;) {
        ok = GetQueuedCompletionStatus(net->iocp,&bytes,&key,&ov,1000);
        if (!worker->running) return;
        if (!ok) {
            if (!key || !ov) { if (WSAGetLastError()!=WAIT_TIMEOUT) log; }
            else {
                key->AddRef();
                if (runMode outside 0..2) {
                    if (key->EventClass()==2) Listener_OnFailedEvent(key,ov);
                    if (key->EventClass()==3) Session_OnFailedEvent(key,ov);
                    worker->failedHandler(key);           // 02BB0 accepts class 3/5
                }
                key->Release();
            }
        } else {
            if (key == g_terminationKey) return;         // never posted in this build
            if (key) {
                key->AddRef();
                if (!key->HandleEvent(ov,bytes)) {
                    log("event object handle failed");
                    if (runMode outside 0..2) {
                        if (class==2) Listener_OnFailedEvent(key,ov);
                        if (class==3) Session_OnFailedEvent(key,ov);
                        worker->failedHandler(key);
                    }
                }
                key->Release();
            }
        }
    }
}
```

`Network::Finalize` (`24540`) does not post the termination key. It first signals every worker with wait 0, then manually signals/waits 2000 ms/terminates/removes/frees each worker. It then clears each of 24 ports (calling `Port_Clear` twice), closes the IOCP, and decrements `B7B08`. It never calls `WSACleanup`.

### 5.1.1 Other IOCP job objects and ownership

* **Delayed-release job:** `DelayedRelease_Flush` (`2ABB0`) allocates a 0x20-byte refcount-1 job (vtable `92F40`) only when nodes are due. `PostQueuedCompletionStatus(iocp,0,job,NULL)` transfers the creator reference to the queue. The worker AddRefs it temporarily; job HandleEvent (`2AF40`) drains the node list and Releases the creator reference; the worker then Releases its temporary. On allocation failure, or post failure after Release, the caller drains inline (`2ABB0`, `2AD50`, `2F560`).
* **Timer jobs:** the caller allocates each Timer (for example the application allocates a 0x40-byte `AchievementdFlushTimer`); `TimerQueue_Add` (`27FF0`) AddRefs it for the queue. `TimerQueue_Update` (`27E50`) detaches due wheel timers into the daemon's output list (heap timers are promoted/released inside Update). The daemon loop (`225D0`) calls Timer vtable slot 8 (`+0x40`) synchronously, posts the Timer pointer as a completion key with `overlapped=NULL`, then Releases the queue reference. A worker AddRefs the posted Timer, calls slot 5 (`+0x28`, implemented by derived timers, often a no-op), and Releases it. The post return value is ignored; there is no inline fallback (`225D0`, `27E50`, `27FF0`, `2F560`).
* **Termination key:** `B79E0` is allocated once with refcount 1 by Network_ctor and `IoWorkerThread_PostTermination` (`2F860`) can post it, but Network_Finalize never does. No code frees it.
* **Packet-pump jobs:** none exist in this binary; there is no event-class 0x80 job allocator.

### 5.2 Accept state machine

```c
bool Listener_Init(l,port,iocp,listenPort) {             // 30D00
    s = WSASocketW(...OVERLAPPED); bind(s,INADDR_ANY:htons(port));
    if (!port->noDelayDisabled) setsockopt(TCP_NODELAY,1);
    l->listenSocket=s; l->port=port; l->AddRef();         // self ref for socket lifetime
    CreateIoCompletionPort(s,iocp,l,0); listen(s,128);
    for (i=0;i<128;i++) { init slot(context=2,index=i,socket=-1,lens=0x20); PostAccept(i); }
}

bool OnAccept(l,slot) {                                  // 30FE0
    ok = CompleteAccept(l,slot);                         // 31240
    if (!ok && slot->socket!=-1) closesocket(slot->socket);
    slot->socket=-1;
    return PostAccept(l,slot->index);
}

bool CompleteAccept(l,slot) {                            // 31240
    if (!port->opened) return false;
    setsockopt(slot->socket,SO_UPDATE_ACCEPT_CONTEXT,&l->listenSocket,8);
    setsockopt(l+0x58,SO_DONTROUTE,0,4);                  // slot 0 socket, return ignored
    setsockopt(l+0x58,SO_BROADCAST,0,4);
    GetAcceptExSockaddrs(...); peer = remote sockaddr_in;
    s = port->CreateSession(&id,&slot->socket,peer.ip,ntohs(peer.port),port->option);
    if (!s) return false;
    lock(s); ok=s->StartRecv(); unlock(s);
    s->Release();                                        // caller temporary
    if (!ok) port->RemoveBySession(s);
    return ok;
}
```

### 5.3 Receive state machine

```c
bool HandleEvent(s,ov,bytes) {                            // 29DE0
    switch (*(u32*)(ov+0x20)) {
    case 3: // connect
        if (!Connection_CompleteAsyncConnect(...)) return false;
        lock; state=5; ctx->deadline=0; ++connectCount; unlock;
        if (!mgr->OnConnect(s)) { mgr->OnClose(s,option==2); return false; }
        lock; ok=StartRecv(); if(ok) connectInProgress=false; unlock;
        if(!ok){ mgr->OnClose(...); return false; } break;
    case 0x10:
        if (bytes==0) return false;
        total=recv->used+bytes;
        if (total>4008 || total==0) return false;
        recv->used=total;
        if (!ProcessRecv(s)) return false;
        lock; ok=StartRecv(); unlock;
        if(!ok) return false;
        lastActivity=DaemonMillis(); update diagnostic bitmap; break;
    case 0x12:
        lock; ok=Session_OnSendComplete(s); unlock;
        if(!ok) return false; break;
    default: crash("invalid event");
    }
    return true;
}

bool ProcessRecv(s) {                                    // 2A370
    used=recv->used; consumed=0;
    while (used-consumed >= s->minPacketSize) {
        n=validator->Validate(s, data+consumed, used-consumed, 4008-(used-consumed), &hdr);
        if(n<0) return false; if(n==0) break;
        Packet view = non-owning view of data+consumed;
        if(!mgr->PacketHandler(s,&view)) return false;    // synchronous; no pump/copy
        consumed += n;
    }
    if(consumed>used) return false;
    if(consumed<used) memmove(data,data+consumed,used-consumed);
    recv->used=used-consumed;
    return true;
}
```

`StartRecv` (`29CF0`) requires state 5 and a valid socket, sets WSABUF length `4008-used` and pointer `data+used`, posts one WSARecv, then sets recvPending. It does not check whether a recv is already pending.

### 5.4 Send state machine and buffers

```c
void SendPacket(s,fmt,ap) {                              // 2A600
    buf=TLS packet buffer; buf->size=2;
    n=ComposeFields(buf->fields,4000-2,fmt,-1,ap);
    assert(n <= 4000-buf->size); buf->size += n;
    split/prepare packet contexts;
    lock(s); QueueAndSend(s,&packet); unlock(s);
    Packet_Release(&packet);                             // queue owns its own refs
}

bool QueueAndSend(s,packet) {                            // 2A8B0
    if(state!=5 || socket==-1) return false;
    ctx=SessionSendBuffer_Add(s,packet);                  // 2FE10
    if(ctx) { if(!Connection_AsyncSend(conn,ctx)) return false; sendPending=true; }
    return true;
}

bool OnSendComplete(s) {                                 // 2A7E0
    if((state!=5 && state!=1) || socket==-1) return false;
    next=SessionSendBuffer_RemoveSent(s);                // 2FFB0
    if(next) { if(!AsyncSend(conn,next)) return false; sendPending=true; return true; }
    if(state!=1) { sendPending=false; return true; }
    return false;                                        // Closing + drained -> failure path closes
}
```

`SessionSendBuffer_Add` walks the packet chain (`next` at Packet+0xFD0), AddRefs each packet, asks the prototype's splitter (`vtable+0x30`) for segments of at most 0xFA8 bytes, and appends one WSABUF per segment. It grows a descriptor before adding when `count+1 >= capacity`; initial capacity is 42, growth doubles (`2FE10`, `302D0`). `RemoveSent` ignores the IOCP byte count and releases every packet in the completed descriptor, then returns the next descriptor only if it is nonempty (`2FFB0`).

### 5.5 Close and failed-completion state machine

```c
void OnFailedEvent(s,ov) {                               // 2A1F0
    context=*(u32*)(ov+0x20);
    if(context==3) lock, connectInProgress=false;
    else if(context==0x10) { clear diagnostic bit; mgr->OnClose(s,option==2); lock; recvPending=false; }
    else if(context==0x12) { lock; sendPending=false; ClearSendBuffers(); }
    else crash;
    bool remove=Close(s,false); unlock;
    if(remove) Port_RemoveBySession(port,s);
}

bool Close(s,force) {                                    // 29AD0
    if(state==2 || force) { state=2; close socket; }
    else { state=1; if(!sendPending) close socket; else log("something remain to send"); }
    // The old state has already been overwritten, so the following state==4 branch is unreachable.
    if(state==4) { ...remove reconnect timer...; return result; }
    if(state!=0 && !recvPending && !sendPending && !connectInProgress && socket==-1) {
        recv->used=0; ClearSendBuffers(); state=0;
        if(option==2 && TryReconnect(s)) return true;
        return true;                                     // caller removes from Port
    }
    return false;
}
```

The reconnect implementation is dormant/broken in this build: `Session+0xD8` and `+0xF8` start null and no function in the image allocates/assigns them; `TryReconnect` (`296E0`) dereferences `+0xD8` before any null check. The application passes option 1, so normal operation never enters it. The ranking reconstruction's lazy ConnectionCtx allocation is not present here.

### 5.6 Exact reference flow and the multi-worker teardown hazard

1. `SessionPool_Alloc` ctors a Session with refcount 1 and AddRefs its Port (`2E640`). The slot array stores the Session pointer; **slot insertion does not add another Session reference** (`2EF20`). Thus the ctor reference is the slot's reference.
2. `Port_CreateSession` AddRefs a caller temporary (ref 2). `Listener_CompleteAccept` posts the first recv and Releases that temporary (ref 1) (`2ECE0`, `31240`). The outstanding recv has no extra reference.
3. Each IOCP worker AddRefs the completion key before calling HandleEvent/OnFailedEvent and Releases it afterward (`2F560`). Two concurrent recv/send completions therefore each keep the Session alive during their callback.
4. `Channel_Bind` AddRefs the Session for `Channel+0x18`; if the Session has no channel, it stores the Channel and AddRefs the Channel for `Session+0xC0` (`25AB0`). `Channel_GetSession` and `Session_GetChannel` return temporary AddRef'd pointers (`25D20`, `2A580`).
5. `Channel_Detach(...,immediate=false)` sets invalid/unbound flags and enqueues a 0x30-byte delayed node that AddRefs both Channel and Session (`25B70`, `2AA80`). Drain calls `25CC0`, then Releases both node references (`2AD50`). With immediate=true (including the application's `OnClose` call `Detach(channel,0,0)`), the unbind Releases the Session's channel reference and the Channel's Session reference immediately (`25B70`).
6. `Port_RemoveBySession` clears the slot and Releases the slot reference (`2EDB0`). If that reaches zero, `RefCnt_Release` -> Session vtable slot 2 `2A7A0` -> `Port_RemoveSession` -> Session resource destructor `290A0` -> pool free -> Port Release (`2A7A0`, `2E850`).
7. Send descriptors own one reference per queued Packet until completion/clear (`2FE10`, `2FFB0`, `30440`).

**Hazard:** posting a new WSARecv/WSASend does not AddRef the Session. Consider worker A finishing a recv: it calls StartRecv (posts the next recv), then before A Releases its dispatch reference, worker B fails the send, removes the slot, and drops the slot reference. A still holds one reference, so the Session survives until A returns; then A Releases the last reference and destroys/recycles the Session even though the newly posted recv is outstanding. A later completion can use a freed/recycled key. The same pattern exists around successful recv processing versus send/connect failure. The original code relies on timing/state rather than an operation reference.

**Additional teardown defects that must not be copied into clean C++:**

* `Channel_UnbindIfEqual` (`25CC0`) ignores its Session parameter. If a Channel is detached and rebound before the delayed node drains, the old node unbinds the **new** Session. The delayed node's refs only prevent object deletion; they do not preserve identity. A correct implementation must compare `channel->session == savedSession` under synchronization before clearing anything.
* Channel destructor and immediate Detach clear `session->channel` whenever it is non-null, without checking that it equals this Channel (`25A20`, `25B70`). Use an equality check.
* Session resource destruction Releases `Session+0xC0` while the pointer is still installed (`290A0`). If the Channel's last reference is held by the Session, Channel destruction can re-enter and Release the already-dying Session. Clear the back-pointer and balance both sides before releasing either object.
* `Network::Finalize` stops workers before clearing ports (`24540`), but a Channel/delayed node/application reference can outlive the Port. `Session_Destroy` then cannot find the Port in the global array and does not recycle the Session; its resource destructor may still dereference the released Port manager. Correct teardown should drain channels/delayed nodes, cancel and await all I/O, remove/release all Sessions, and only then destroy Ports/pools.
* `SessionPool` destructor does not VirtualFree its arena chunks (`2E420`); the ranking reconstruction's arena cleanup is not in this binary.

### 5.7 Channel operations

```c
void Bind(ch,s) {                                        // 25AB0
    assert(s && !ch->session);
    s->AddRef(); ch->session=s;
    if(!s->channel) { ch->AddRef(); s->channel=ch; }
}

void Detach(ch,s,immediate) {                            // 25B70
    if(s && s!=ch->session) log(mismatch);
    if(!immediate && ch->useDelayedRelease && s) {
        ch->sessionInvalid=true; s->unbound=true;
        DelayedRelease_Enqueue(daemon->delayedCS,DaemonMillis(),UnbindIfEqual,ch,s);
        return;
    }
    old=ch->session; ch->session=0; ch->sessionInvalid=true;
    if(old) {
        if(old->channel) { old->channel=0; ch->Release(); } // no equality check
        old->Release();
    }
}

void UnbindIfEqual(ch,s) {                               // 25CC0
    old=ch->session;                                     // s is ignored
    if(old) { ch->session=0; if(old->channel){old->channel=0; ch->Release();} old->Release(); }
    ch->sessionInvalid=true;
}
```

### 5.8 Pipe and console algorithms

The pipe thread (`2C420`) waits on four events for 1000 ms. Per slot: state 0 waits for ConnectNamedPipe completion, then posts a 0x2000-byte ReadFile; state 1 processes a successful nonzero read, formats a reply, and posts WriteFile; state 2 waits for the complete reply write, disconnects, and reposts ConnectNamedPipe. Any I/O failure disconnects/reposts. Every 5000 ms it updates thread ticks once and checks for threads whose last tick is more than 60 seconds old (`2BC80`, `2C040`).

The command processor (`2B550`) waits on its event for 1000 ms, detaches the pending list, processes commands, and frees the list. It does not wait for daemon operation completion and does not propagate results.

Window Open (`2D170`) creates the DLL wrapper, calls interface slot 0, allocates/starts a WindowConsoleThread, waits for its started event, and detaches the console. Window Close (`2D440`) stops that thread with a 2000-ms timeout and termination enabled, calls DLL Destroy, DestroyConsoleWindow, and FreeLibrary.

Daemon lifecycle drives console virtual slot 8 (`SetState`) with 3 STARTING, 4 RUNNING, 2 STOPPING, 1 STOPPED (`21400`). PipeConsole mirrors the same state at `PipeConsole+0x58`. Reload/cooldown temporarily use states 9/7/8 (`211F0`, `21310`). Window SetState only maps the state through `A4420` to DLL slot 11; service SetState only accepts 4 and 2.

## 6. Constants, enums, result codes, strings

| Constant | Value / evidence |
|---|---|
| Port count | 24 (`24540`, `2A7A0`) |
| Application port ids | 1 internal/game, 2 management (`02430`) |
| OpenPort capacity | 10000 (`24830`) |
| Session allocation size | 0x2000 (`2E300`) |
| Listener size / slots / backlog | 0x6428 / 128 / 128 (`2E990`, `30D00`) |
| Accept address lengths | 0x20 local + 0x20 remote (`30D00`) |
| Recv capacity | 0xFA8 = 4008 (`29CF0`) |
| Packet length range | 2..4000 (`25280`) |
| Send descriptor initial capacity | 42 = 0x2A (`30170`) |
| Send segment maximum | 0xFA8 (`2FE10`) |
| Send backing arrays | 2 * 0x3F0 bytes (`30170`) |
| IOCP timeout | 1000 ms (`2F560`) |
| Worker stop timeout | 2000 ms (`24540`) |
| Reconnect delay / retries | 5000 ms / close socket when counter > 6 (`296E0`, `298E0`; dormant) |
| Session states | 0,1,2,3,4,5 as above (`29AD0`, `29490`, `29DE0`) |
| Completion contexts | connect 3, recv 0x10, send 0x12, accept 2 (`292E0`, `30D00`) |
| Pipe count / buffer / timeout | 4 / 0x2000 / 5000 ms (`2C760`) |
| Pipe poll / frozen check / frozen limit | 1000 / 5000 / 60 seconds (`2C420`, `2BC80`, `2B860`) |
| Window message timeout | 10000 ms (`2D650`) |
| Service wait hint | 5000 ms (`2D8C0`) |
| Event classes | Listener 2, Session 3, Timer 5 (`2F560`, `02BB0`) |
| Winsock extension GUIDs | AcceptEx `B5367DF1-CBAC-11CF-95CA-00805F48A192`; GetAcceptExSockaddrs `...F2`; ConnectEx `25A207B9-DDF3-4660-8EE9-76E58C74063E`; DisconnectEx `7FDA2E11-8630-436F-A031-F536A6EEC157` (`24F20`) |

Result codes: `GetHostNameEx` 0 success, 3 null, 4 WSAStartup, 5 gethostname; `GetAllIpAddresses` 1 success, 3 invalid args, 4 WSAStartup, 5 null-host path (`27750`, `278B0`).

## 7. Interfaces used from / provided to other subsystems

* **Daemon -> Network:** `Network_Create(daemonThreadManager)` (`24C60`), `Network_Initialize(config.workerThread)` (`24400`), `Network_OpenPort(id,port,&embeddedSessionHandler,&trustedPrototype)` (`24830`), `Network_Finalize` (`24540`). Config offsets used by the application: worker count +0x3C, internal port +0x34, manage port +0x38 (`02430`).
* **Network -> SessionHandler:** vtable +0x18 OnAccept, +0x20 OnConnect, +0x28 OnClose, +0x30 PacketHandler; slot 2 is a no-op resource callback (`29490`, `29DE0`, `2A1F0`, `290A0`).
* **Session -> application:** `Session_GetChannel` (`2A580`), `Session_SendFmt` (`2A5D0`), `Session_SendPacket` (`2A600`), id/peer/state fields. There is no base `Channel::SendFmt`; application channels implement their own send helpers.
* **PacketBufferHandler:** Validate(session,header,available,capacity,out) (`25280`) and cloned per Session via prototype vtable +8 (`28F00`).
* **Consoles -> Daemon:** Console vtable +0x30 Open, +0x38 Close, +0x40 SetState, +0x48 Printf, +0x58 WriteLog, +0x60 control callback (`20860`, `21010`, `21400`). Daemon virtuals used by consoles: +0x08 GetServiceName, +0x10 GetLogTag, +0x18 GetName, +0x20 GetDescription/version-context, +0x38 stop/finalize, +0x70 Reload, +0x78 Cooldown (`2D8C0`, `2CFC0`, `2B660`).
* **Window host -> bsConsole_sv64.dll:** exact 17-slot ABI in §4.3. LogBuffer fields consumed: enabled at +0x8C, embedded refcounted interface at +0x18 (`2D510`, `2D590`).
* **Address selection:** `GetAllIpAddresses` (`278B0`) consumes hostname and fills network-order IPv4 u32s; `Daemon_SelectNetworkAddresses` (`22000`) stores selected addresses and wide strings in Daemon+0x298/+0x2C4 and +0x29C/+0x2C8.
* **Delayed release:** Channel Detach (`25B70`) -> node Enqueue (`2AA80`) -> IOCP job (`2ABB0`, vtable `92F40`) -> worker HandleEvent (`2AF40`) -> node drain (`2AD50`) -> Channel callback (`25CC0`). The 0x20-byte job is allocated with refcount 1; successful post transfers that reference to the completion queue; worker AddRef is temporary; HandleEvent Releases the creator reference; on post failure the creator Releases and drains inline (`2ABB0`, `2F560`, `2AF40`).

## 8. Differences from the ranking reconstruction

1. **Logging macro/build paths:** this build passes only level/file/line/format; ranking passes tag and function. All line numbers and relative `source\...` paths differ. Template assert paths are the Garena absolute paths.
2. **Network object and manager ownership:** actual Network is a plain 0xE0-byte object, has no vtable, and uses the daemon-owned ThreadManager at `B79D8`. `Network::Create` takes that ThreadManager, not a MemoryManager. It allocates an unused termination key at `B79E0` (`24310`, `24C60`). Ranking modeled a refcounted Network and an owned worker manager.
3. **Initialize/Finalize:** actual Initialize has no double-init early return and never increments `B7B08`; actual Finalize does not post a termination completion, stops workers with wait 0 then manually waits 2000 ms, and calls `Port_Clear` twice (`24400`, `24540`). Ranking posts the termination key and uses a simplified StopAll.
4. **OpenPort signature/defaults:** actual takes `(id,port,manager,prototype)`, has no type argument, no worker-based default, and hard-codes 10000 sessions. It checks id!=0 and slot-empty but not id<=24 (`24830`). Ranking takes type/maxSessions and defaults to `max(workers*2+1,16)`.
5. **StopPort:** actual `24B50` ignores its argument and always clears port 1's opened flag. Ranking stops the requested port.
6. **WideToInetAddr:** the ranking helper does not exist in this Network module. Only `IpToWideString` (`24BD0`) is present.
7. **Port fields/ownership:** actual `Port+0x70` is an embedded, non-AddRef'd SessionHandler; `Port+0x78` is the cloned packet prototype. Actual Port+0x12 disables NODELAY and is set unconditionally. Actual Clear calls the prototype destructor but only nulls the manager (`2EB90`). Ranking AddRefs/Releases a ChannelManager and models NODELAY differently.
8. **Listener lifetime:** actual Initialize AddRefs the Listener itself, not its Port; Listener never holds a Port reference (`30D00`). Ranking's constructor/close path AddRefs/Releases the Port. Actual close also does not explicitly close all pending accept-slot sockets.
9. **Session vtable/inheritance and accept order:** actual Session vtable `92DA0` has six slots; slot 2 is the destructor/recycle body `2A7A0`, not a logging/RemoveFromPort virtual. There is no virtual OnFailedEvent. Actual Session initialization (`292E0`) has no ranking counterpart; embedded contexts/static-page allocator differ from ranking's heap `Impl`. Actual `Session_OnAccept` calls manager OnAccept **before** `Connection::Accept`; ranking associates the socket first (`29490`).
10. **Session minimum packet size:** actual ctor reads prototype vtable +0x20 and stores it at +0x78 (`28F00`); Trusted returns 2 (`25280`). This is a minimum, not the maximum. Ranking headers called it max packet size.
11. **Reconnect:** actual `296E0` assumes `Session+0xD8` and `+0xF8` already exist; there is no lazy ConnectionCtx allocation and no timer installation anywhere. Application option is 1. Ranking allocates the context and reconstructs a complete reconnect path.
12. **Close:** actual code is otherwise the same state machine, including the unreachable `state==4` timer-removal branch caused by overwriting state first (`29AD0`). Ranking reproduces this bug.
13. **Failure callbacks:** actual worker hard-codes Listener_OnFailedEvent/Session_OnFailedEvent and then calls `AchievementDaemon::FailedEventObjectHandler` (`02BB0`), which accepts only event classes 3 and 5. Ranking uses a configurable callback and virtual failure methods.
14. **No packet pump:** actual `Session_ProcessRecv` (`2A370`) invokes the application handler synchronously on a non-owning stack Packet view. There is no `ThreadFreePacketPump.cpp`, no event-class 0x80 jobs, and no fragment/async dispatch in this image. Ranking offloads handlers to IOCP jobs.
15. **Channel base API:** actual Channel has only Bind/Detach/GetSession and abstract slot 7. Ranking's `Channel::SendFmt`, `SendPacketPtr`, `CloseSession`, and `DelayedUnbind` wrapper are not present (`25A20..25D20`).
16. **Channel identity checks:** actual destructor/immediate Detach clear `session->channel` without equality checking; actual `25CC0` ignores the saved Session entirely. Ranking added equality checks and a wrapper (`25A20`, `25B70`, `25CC0`).
17. **Session/Channel destruction:** actual Session resource destructor Releases `Session+0xC0` before nulling it (`290A0`), enabling re-entrant double-release if the channel was not detached. Ranking nulls the back-pointer first. This is a concrete UAF/double-release difference.
18. **Session pool:** actual preallocates 100%, uses 0x2000-byte elements and allocation-granularity chunks, leaves protected-deque mode off, uses Session+0x60 as free-list link, and never VirtualFrees arena chunks (`2E300`, `2E510`, `2E640`, `2E420`). Ranking used a vector/deque abstraction and claimed arena cleanup.
19. **Connection::OnSendComplete:** actual function `2A7E0` takes a `Session*` and reads Session+0x50/+0x40/+0x48; it is not a Connection method (`2A7E0`). Ranking's `Connection::owner_` indirection is not in the binary.
20. **Send queue:** actual persistent send context begins at Session+0x1A8, descriptors at +0x1E8/+0x210, and backing arrays inside the Session at +0x800/+0xBF0 (`292E0`, `30170`). Actual Add grows when `count+1 >= capacity`; completion ignores transferred bytes. Ranking's separately allocated two-buffer object is structurally different.
21. **PacketBufferHandler:** actual has an extra `25340` no-copy validator with no ranking counterpart. Trusted ctor allocates only 8 bytes (`25200`).
22. **Pipe command replies:** actual `cooldown-ok`/`reload-ok` mean only successful enqueue; there is no 5000-ms wait, no completion event, and no result propagation (`2BAE0`, `2B700`, `2B660`). Ranking waits and guesses success from daemon state.
23. **Pipe matching:** actual command comparisons are case-sensitive (`repe cmpsw`), ranking used case-insensitive compares.
24. **Pipe watchdog:** actual freezes at >60 seconds, polls every 5 seconds, and its maximum-frozen assert threshold is always zero (`2B860`, `2BC80`). Ranking used 30 seconds and a simplified one-thread watchdog.
25. **Pipe states/response:** actual state 8 string is `COOLDOWNED`; `state-req2` includes the daemon **version** at Daemon+0x58, not name/description (`A4420`, `2C380`). Actual reply is NUL-inclusive UTF-16LE bytes. Full 0x2000-byte reads place the terminator in the reply buffer.
26. **Pipe start/shutdown:** actual returns false immediately if the command thread fails and never starts the pipe thread (`2BA40`). Shutdown manually stops both registered Thread objects with 2000 ms/TerminateThread (`2CC60`).
27. **Window Open:** actual has no fallback, no version check, no error logs on DLL failure, and passes `GetName()` twice (`AchievementDaemon`) as title/class (`2D170`). Ranking uses description/name, checks/logs version, and falls back to text.
28. **Window SetState:** actual only calls DLL SetStateText (`2D4F0`); it does not call SetBusyText, SetConnected, EnableReload, or EnableShutdown. Ranking added those calls.
29. **Window log path:** actual formats the original LogBuffer and calls its own ProcessLogRecords (`2D590`, `2D510`); no pending-record list, no record AddRef, and no OutputDebugString fallback. Ranking invented a pending queue and lifetime scheme.
30. **Window exit:** actual callback only signals the daemon stop event (`2CFC0`); it does not call assorted cleanup functions or a daemon virtual. Ranking's callback description included extra cleanup.
31. **Service status:** actual accepts STOP only, handles SetState only 4/2, and never reports STOPPED after clean Daemon_Run (`2D830`, `2D8C0`). Ranking reports STOPPED after run and accepts STOP/SHUTDOWN.
32. **Service install/uninstall:** actual uninstall poll has no 60-iteration limit and deletes the service even if ControlService fails (`2DFE0`). Ranking caps polling and returns `stopped && deleted`.
33. **Service event log:** actual reports two strings `"<daemon> <message>: <error>"`, event id 0, and stores the error in ServiceConsole+0xB8 (`2DC30`). Ranking reports one string and uses the ranking daemon name.
34. **Address enumeration:** actual `GetAdaptersAddresses` retry does not resize the 0x3C00 buffer, and null-host handling is inverted (`278B0`). Ranking's source suggests a corrected retry. `GetAdaptersInfo` belongs only to crypto NIC (`32020`).
35. **Unreferenced region functions:** `31510` and `31520` have no callers or vtable references and no ranking counterparts; they should not be treated as Listener methods merely because of region attribution.

## 9. Open questions / UNVERIFIED

* **UNVERIFIED: intended purpose of Network+0xD0 and the unused termination key at B79E0.** No code assigns Network+0xD0; no code posts B79E0. They appear to be remnants of an older shutdown design (`24310`, `24540`, `2F560`).
* **UNVERIFIED: exact original class names for RTTI-stripped Network, Port, Session, Listener, Connection, PipeConsole, WindowConsole, WinServiceConsole.** Layouts and virtual behavior are verified; the names are inferred from source modules and the ranking reconstruction. `who.py class` returns no RTTI vtable for Network/Port/Session/Listener/Connection.
* **UNVERIFIED: purpose of `31510`/`31520`.** They are unreferenced leaves in the Listener-attributed region.
* **UNVERIFIED: whether dormant reconnect support was expected to be initialized by an external/plugin caller.** No caller or field assignment exists in this image; normal application sessions use option 1.
* **UNVERIFIED: exact intended synchronization for Channel rebind versus delayed unbind.** The binary's behavior is verified (no identity comparison); the original design intent is not.
* **UNVERIFIED: diagnostic bitmap semantics.** The bit-index packing and update/clear operations are verified at `29490`, `29DE0`, `2A1F0`, but the perf-counter object's meaning is outside this area.
* **UNVERIFIED: full semantics of PipeConsole+0x58 states 4 and 5 beyond the verified text formatting.** The functions that would set these values are not in the assigned console module; `2C1B0` proves only the formatting branch.
* **UNVERIFIED: intended handling of adapter-buffer overflow.** The repeated fixed-size allocation is verified; whether this was a known production bug is not.

## 10. Reconstruction checklist

* [ ] Implement the actual six-slot EventObject ABI and `RefCnt_Release` -> slot 1 -> slot 2 destructor chain; do not copy the ranking inheritance labels.
* [ ] Model Network as a plain singleton with 24 Port slots, daemon-owned ThreadManager, IOCP at +0xD8, and four Winsock extension globals.
* [ ] Preserve OpenPort's fixed 10000-session capacity and application port ids 1/2; fix StopPort's ignored argument deliberately if behavioral compatibility is not required.
* [ ] Implement SessionPool with 0x2000-byte Session allocations, 100% preallocation, free-list link at Session+0x60, and explicit arena ownership/cleanup.
* [ ] Implement Listener's self-reference for socket lifetime, 128 AcceptEx slots, and exact address-buffer layout.
* [ ] Implement Session embedded Connection/RecvContext/SendContext/SessionSendBuffer at the verified offsets; no heap Impl object.
* [ ] Implement synchronous receive framing/dispatch; do not add the ranking packet pump.
* [ ] Implement gathered sends with 42 initial WSABUFs, packet references, two descriptors, and next-group issuance.
* [ ] Add a per-asynchronous-operation Session reference (or equivalent pending-I/O barrier) when posting recv/send, and cancel/await all I/O before destruction. The original binary lacks this and has a multi-worker UAF.
* [ ] Make Channel unbind compare the saved Session, clear both back-pointers before releasing, and avoid re-entrant Session/Channel double-release. Preserve delayed-node AddRefs but drain them before Port destruction.
* [ ] Either implement dormant reconnect setup correctly (allocate ConnectionCtx/Timer before use) or explicitly reject reconnect option 2; do not copy the null dereference.
* [ ] Implement four message-mode UTF-16LE pipes, exact commands/responses/state strings, immediate enqueue acknowledgements, 5-s watchdog, and 60-s frozen threshold.
* [ ] Implement the 17-slot bsConsole ABI; pass `AchievementDaemon` as title/class; use only the host virtual calls verified in §4.3.
* [ ] Implement service name ACHIEVEMENTD, START_PENDING/RUNNING/STOP_PENDING reporting, control forwarding, install/uninstall command lines, and explicitly report SERVICE_STOPPED on clean exit if a correct service is desired.
* [ ] Preserve all log formats, source line numbers, signed/unsigned comparisons, socket option numbers, and timing constants listed in §4/§6.
* [ ] Resize `GetAdaptersAddresses` buffers correctly and fix null-host handling rather than reproducing those defects.
