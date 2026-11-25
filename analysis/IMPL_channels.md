# IMPL channels — network-facing application layer (implementation notes)

Scope: `AchievementDaemon\src\Achievement\` files written by this agent:
`AchievementSessionHandler.h/.cpp`, `AchievementGameChannel.h/.cpp`,
`AchievementManageChannel.h/.cpp`, `AchievementLog.h/.cpp`.
Sources of truth: `WIRE_PROTOCOL.md`, `REPORT_channels.md`, `REPORT_packet.md`,
`REPORT_daemon.md`, `REPORT_event_process.md` (finding 10 / §4.10), decompiled
`AchievementSessionHandler.cpp.c`, `PacketUtil.cpp.c`, `AchievementLog.cpp.c`,
`StringBuilder.cpp.c`, and the ranking reconstruction for framework style.

## 1. Command table implemented

### Game port (`internal-port`, live 22200) — `AchievementGameSessionHandler`

| Cmd | Direction | Format | Handler | Action / reply |
|---:|---|---|---|---|
| 1 | C→S | `hiih` | `HandleGameHello` | `i packetVersion==9`, `i eventVersion==24`, `h clusterId`. Success reply `hh` `{2, clusterId}`; failure `hh` `{3, 2\|3\|4}`. |
| 3 | C→S | `hqh` | `HandleGamePing` | Echo `hqh` `{5, count, clusterId}`; refresh channel idle tick. |
| 5 | C→S | `hqqqqhh` + descriptor fields | `HandleGameEvent` | `ParseAchievementEvent_CreateFromPacket` → `PostEvent` + audit log. Event ids `0x03E9..0x0770`; no direct reply. |
| 6 | C→S | `hqqqqhChh;Chh;` | `HandleGameClientRequests` | Batched `0x03F5` increments then `0x03F6` completions; no direct reply. |
| 2,4,7..11 | C→S | — | none | Log `invalid command`, no reply. |

Server→client packets emitted elsewhere (documented in my headers for completeness):
2 `hh`, 3 `hh`, 5 `hqh`, 7 fragmented `hiqqqihcChq;Chhq;Chhiq;`, 9 `hEqqhhh`,
10 `hsqqqhhhc`, 11 `hsqqqhhhqq`.

### Management port (`manage-port`, live 32200) — `AchievementManageSessionHandler`

| Cmd | Direction | Format | Handler | Action / reply |
|---:|---|---|---|---|
| 1 | C→S | `hi` | `HandleManageHello` | `i version==4`; success `h` `{2}`, failure `hh` `{3,2\|3}`. Keeps one manager session. |
| 3 | C→S | `hqq` | `HandleManagePing` | Echo `hqq` `{5, a, b}`. |
| 5 | C→S | `hqq` | `HandleManageCheckPcLogin` | Looks up `pcdbid`; reply `hqqc` `{7, pcdbid, tid, result}` via current manager; also enqueues `0x070F` audit event. |
| 2,4,6,7 | C→S | — | none | Log `invalid command`, no reply. |

## 2. Result / reason codes

* Game hello: 2 = decompose / channel allocation / registration failure; 3 = `packetVersion != 9 || eventVersion != 24`; 4 = `(remote IPv4, clusterId)` not in IP list.
* Manage hello: 2 = decompose / allocation failure; 3 = `version != 4`.
* Manage PC-login check result byte: 1 = `pcdbid` currently loaded, 0 otherwise.
* Reward-failure reasons (emitted by other modules, documented only): 5 invalid state, 6 no record, 7 already taken, 8 step not beyond current, 9 prerequisite unsatisfied.

## 3. Authentication flow

1. Session accepted; until hello only command 1 is accepted. Any other command is logged `invalid packet; not authorized` with no reply.
2. Game hello decomposes `hiih`, checks 9/24, then scans the sorted IP vector under the manager lock for an exact `{u32 ip (network order), u16 clusterId}` match. The IP comes from `Session+0x40` (`Connection+0x10`), converted with `inet_addr` when the XML was loaded.
3. A `AchievementGameChannel` is created (`sizeof 0x38`), `lastPingTick = DaemonMillis()`, `Bind(session)`, `AddOrReplace(clusterId)` (a previous channel for the same id is detached/closed). A `0x070B` `AchievementClusterConnectedEvent` is queued to the audit log only.
4. Management hello only checks version 4; `ManageChannelMgr_Set` replaces and closes the previous manager channel.
5. Ping timeout scan (3 s): remove up to 100 channels where `timeoutMs < DaemonMillis() - lastPingTick`; optional socket close. Normal close unregisters the channel, unloads the cluster and may start the flush timer when the last game channel closes.

## 4. Externs needed (from other agents' files; declared in comments in the sources)

From BloodLib: `LogWrite(int,const wchar_t*,int,const wchar_t*,...)`, `LogWrite0`,
`Assert_FailW`, `Assert_FailA`, `DaemonMillis()`, `IpToWideString(u32)`,
`RefCnt_AddRef`/`RefCnt_Release`, `Memory_Allocate`, `Session_SendFmt`,
`Session_SendPacket`, `Session_GetPacketForSend`, `Packet_Decompose`,
`Channel_Bind`/`Detach`/`GetSession`, `Channel::session`,
`Session::channel`, `Session::unbound`, `Session::peerAddress` (`in_addr`),
`SESSION_ID(session)` (`Session+0x68`), `ThreadManager_Start/Stop`, `TimerQueue_Add`.

From app files: `achievement::AchievementEvent`, concrete event classes,
`ParseAchievementEvent_CreateFromPacket`, `AchievementEventManager_PostEvent`,
`AchievementEventManager_ContainsPc`, `AchievementEventManager_QueueClusterDisconnect`,
`AchievementEventManager_QueueUnloadAll`, `AchievementLog_QueueRecord`,
`AchievementLog_WriteEvents`, `AchievementLog_FlushFile`, `AchievementEventList_*`,
`XmlReader` interface (`GetInterfaceVersion`, `CreateXmlReader`, `DestroyXmlReader`),
daemon config/globals (`g_daemon`, `config.rootPath`, `config.logPath`, `config.logCodepage`,
`config.checkPingTime`, `config.disconnectWhenPingTimeout`).

XmlReader is loaded dynamically by the original; the extern set is documented in
`AchievementGameChannel.cpp` (`GetInterfaceVersion`, `CreateXmlReader`,
`DestroyXmlReader`, version `"13"`). This layer parses the same simple XML shape
directly so it has no link dependency on the DLL.

## 5. Original line numbers used in log calls

Game handler file name `AchievementSessionHandler.cpp`:
86 accept, 93 forbidden, 99 close, 113 flush start, 130 bad size, 137 bad command,
146/156 process failed, 164 not authorized, 550/559/567/576/586/600 hello,
614/627 ping, 654/663/669/682/691/697/714 batch events.
Manage: 723 accept, 729 forbidden, 735 close, 754 bad size, 761 bad command,
770 (tag typo `[achievement-game]`), 780 process failed, 788 not authorized,
817/831/837/858/871/882 manager add/remove, 920/928/937/947 hello,
961 ping, 978/993 check.
Flush timer: 71 completed, 77 flushing.
AchievementLog.cpp: 346 (`write to line failed`), 354 (`write to buffer failed`) —
the original source line numbers are 0x15A=346 and 0x162=354.

## 6. Implementation status (all six files written)

| File | Contents |
|---|---|
| `AchievementSessionHandler.h/.cpp` | Both `SessionHandler` subclasses, exact size/command dispatch, game hello/ping/event/batch handlers, manage hello/ping/PC-check, delayed flush timer, command tables (RVA 0xAEB60 / 0xAEB20), original log line numbers. |
| `AchievementGameChannel.h/.cpp` | `AchievementGameChannel`, `GameChannelMgr` (IP list, add/replace/remove/find, ping-timeout scan, formatted send), default IP-list XML. |
| `AchievementManageChannel.h/.cpp` | `AchievementManageChannel`, single-slot `ManageChannelMgr` (set/remove/removeIf/sendFmt). |
| `AchievementLog.h/.cpp` | Async CSV audit log: `<log-path>\event\` file, per-hour naming, 4000-wchar line builder, 4 MiB byte buffer, codepage conversion, descriptor field rendering, final drain. |

Compile check (MSVC 14.44, `/std:c++17 /O2 /MT /c`, x64): all four `.cpp` files compile
cleanly (one benign `inet_addr` deprecation warning). The check used
`analysis\IMPL_channels_stubs\src\`, a **scratch snapshot** of the framework headers with
three in-flight framework bugs patched locally (no project file was modified):
1. `MemoryManager.h` uses `u8` before `BloodLib.h` defines it;
2. `Channel.h` calls `RefCount()` but `RefCntObject` does not expose it;
3. `Packet.h` instantiates abstract `FragmentPacketSplitter`.

The live framework `BloodLib.h` also declares `Session_SendFmt` as a variadic template that
calls `va_start`, which MSVC rejects. To keep this layer buildable the handlers use a local
`SendFmt()` wrapper that forwards one `va_list` to `Session_SendPacket` (the same sub_2A5D0
behaviour); once the framework fixes the template the calls can be swapped one-for-one.

## 7. UNVERIFIED / open questions

* Exact C++ signatures/vtable slot numbers of the achievement framework `Session` and
  `Packet` are still being written by the framework agent. My files depend on the
  published `BloodLib.h`/`Channel.h` interfaces and on small declarations in comments;
  no framework file is created or modified here.
* The `hqq`/`hqqc` management check reply is sent to the *current* manager channel, not
  necessarily the requesting socket — reproduced exactly.
* Event-specific descriptor field semantics (`?N`) come from the reports; only the fixed
  `hqqqqhh` header and the two repeat blocks are implemented in this layer.
* The `XmlReader` interface version required is the string `"13"`; the loader follows
  the ranking reconstruction's `XmlReader_Open`/`XmlReader_CheckVersion` helpers, but this
  layer parses the simple XML shape directly so it has no link dependency on the DLL.
* `AchievementLog.cpp` defines `g_daemonLog` (initialised to null). The daemon file should
  ASSIGN to it rather than define a second copy. Same pattern for the commented
  `g_daemonEventManager`, `g_daemonTimerQueue` and `g_achievementConfig` externs.
* The audit log's alias lookup for descriptor type 3 (DataManager tables at
  `+0x2c0/+0x3e0/+0x440/+0x4a0/+0x560/+0x740/+0x800`) is not reproduced; plain `%I64d`
  is written. The report marks the alias-code mapping UNVERIFIED.
* The flush timer is a plain helper here: `TimerQueue_Add` and `Network::StartPort/StopPort`
  are the integration points; the daemon must supply the timer queue pointer.
* `Session_SendFmt` template bug in the live framework header is noted above; a local
  `SendFmt()` wrapper is used instead.



