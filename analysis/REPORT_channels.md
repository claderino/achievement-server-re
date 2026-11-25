# REPORT channels

## 1. Summary

* The daemon listens on two TCP ports. `AchievementDaemon::initNetwork` (`sub_02430`) opens port id 1 from config offset `+0x34` (`internal-port`, live value **22200**) with `AchievementGameSessionHandler`, and port id 2 from config offset `+0x38` (`manage-port`, live value **32200**) with `AchievementManageSessionHandler`. The config descriptor table at RVA `0xB5100/0xB5128` verifies the key-to-offset mapping.
* Both ports use the same little-endian packet frame: `u16 totalLength` (including the length word), `u16 command`, then fields. The trusted receive handler accepts lengths 2..4000; the application dispatchers reject lengths 2 and 3. There is no TLS, password, token, or cryptographic session handshake in this path.
* Game authentication is an exact `(remote IPv4, u16 cluster-id)` lookup in `achievementd-iplist.xml`. A successful hello binds an `AchievementGameChannel`; another hello for the same cluster id replaces the map entry and closes the old channel/session.
* The game command table at RVA `0xAEB60` has only four populated request handlers: command 1 hello, 3 ping, 5 achievement event, 6 batched client achievement requests. Commands 2, 4, and 7..11 are not accepted from clients.
* The management table at RVA `0xAEB20` has only command 1 hello, 3 ping, and 5 PC-login check. Management authentication is only `version == 4`; there is no IP allowlist in the binary.
* Command 5 is a descriptor-driven achievement-event packet. Command 6 is an optimized batch of `increment-register-from-client` and `complete-achievement-from-client` records. The four debug commands are event ids `0x76D..0x770` inside command 5, not management-port commands.
* Server-to-client game traffic is: hello ack/fail, ping ack, fragmented PC-state updates (command 7), reward failure (9), achievement completion update (10), and register-version reset notification (11).

## 2. Functions

Addresses are RVAs. Signatures are inferred from the Windows x64 ABI and call sites.

| RVA | Inferred C++ signature | Purpose |
|---|---|---|
| 0A440 | `void AchievementLog_ProcessEvents(AchievementLog*, EventLogHeader*, AchievementEventList*)` | Formats and writes queued achievement events. |
| 0ABB0 | `void AchievementLog_VFormat(wchar_t*, wchar_t*, ...)` | `vswprintf_s` wrapper, capacity `0x104`. |
| 0ABE0 | `void PacketDecomposer_Reset(PacketDecomposer*)` | Sets repeat depth/current index to `-1/0`. |
| 0ABF0 | `u16 AchievementGameChannel_GetClusterId(AchievementGameChannel*)` | Channel vtable slot 7; returns `+0x28`. |
| 0AC00 | `u64 AchievementManageChannel_GetSessionId(AchievementManageChannel*)` | Channel vtable slot 7; returns `+0x28`. |
| 0AC10 | `AchievementManageChannel* AchievementManageChannel_Ctor(AchievementManageChannel*)` | Calls framework `Channel` ctor. |
| 0AC30 | `int AchievementLog_GetEventObjectId()` | Returns 3. |
| 0AC40 | `int AchievementLog_GetTimerId()` | Returns `0x83` (131). |
| 0AC50 | `bool AchievementdFlushTimer_OnTimer(AchievementdFlushTimer*)` | Five-second delayed flush; forces shutdown after 300000 ms accumulated wait. |
| 0AE30 | `bool AchievementGameSessionHandler_OnAccept(SessionHandler*, Session*)` | Logs accepted game session. |
| 0AE80 | `bool AchievementGameSessionHandler_OnConnectForbidden(SessionHandler*, Session*)` | Assert/crash stub. |
| 0AEE0 | `void AchievementGameSessionHandler_OnClose(SessionHandler*, Session*)` | Unregisters channel, unloads cluster PCs, starts flush when last game channel closes. |
| 0B0C0 | `bool AchievementGameSessionHandler_OnPacket(SessionHandler*, Session*, Packet*)` | Game command validation and dispatch. |
| 0B260 | `AchievementGameChannel* AchievementGameChannel_Ctor(AchievementGameChannel*)` | Installs game-channel vtable and calls `Channel` ctor. |
| 0B290 | `GameChannelMgr* GameChannelMgr_Ctor(GameChannelMgr*)` | Critical section, channel count, map sentinel, IP-list vector. |
| 0B320 | `void GameChannelMgr_Dtor(GameChannelMgr*)` | Destroys map and frees its sentinel. |
| 0B370 | `void GameChannelMgr_Finalize(GameChannelMgr*)` | Closes/removes every registered game channel. |
| 0B410 | `bool GameChannelMgr_LoadIpListXml(GameChannelMgr*, const wchar_t*)` | Loads `<cluster-list>` through `XmlReader_sv64.dll` interface version `"13"`. |
| 0B930 | `void GameChannelMgr_CreateDefaultIpListXml(const wchar_t*)` | Writes the built-in two-cluster default XML. |
| 0B9C0 | `void GameChannelMgr_Dump(GameChannelMgr*)` | Logs every allowed `(cluster-id, ip)` pair. |
| 0BAD0 | `void GameChannelMgr_Shutdown(GameChannelMgr*)` | Finalizes all channels under the manager lock. |
| 0BC00 | `bool GameChannelMgr_AddOrReplace(GameChannelMgr*, AchievementGameChannel*)` | Inserts by cluster id or replaces and closes the old channel. |
| 0BCF0 | `bool GameChannelMgr_Remove(GameChannelMgr*, AchievementGameChannel*)` | Erases only if both key and pointer match. |
| 0BDB0 | `void GameChannelMgr_CheckPingTimeout(GameChannelMgr*, int timeoutMs)` | Removes up to 100 idle channels per tick; optionally closes timed-out sockets. |
| 0BFF0 | `bool GameChannelMgr_SendPacket(GameChannelMgr*, u16 clusterId, const char* fmt, ...)` | Finds a cluster channel and sends a formatted packet. |
| 0C0B0 | `AchievementGameChannel* GameChannelMgr_Find(GameChannelMgr*, u16 clusterId)` | AddRefs a channel from the cluster-id map. |
| 0C160 | `bool HandleAchievementGame_HelloReq(Session*, Packet*)` | Version, IP/cluster authentication, channel registration, connect event. |
| 0C590 | `bool HandleAchievementGame_PingReq(Session*, Packet*)` | Echoes count/cluster id and refreshes channel idle time. |
| 0C6C0 | `bool HandleAchievementGame_ClientRequestsReq(Session*, Packet*)` | Parses and posts batched increment/complete events. Attributed to `PacketUtil.cpp`. |
| 0CD70 | `bool HandleAchievementGame_EventReq(Session*, Packet*)` | Parses and posts one descriptor-driven achievement event. Attributed to `PacketUtil.cpp`. |
| 0CE20 | `bool AchievementManageSessionHandler_OnAccept(SessionHandler*, Session*)` | Logs accepted management session. |
| 0CE60 | `bool AchievementManageSessionHandler_OnConnectForbidden(SessionHandler*, Session*)` | Assert/crash stub. |
| 0CEC0 | `void AchievementManageSessionHandler_OnClose(SessionHandler*, Session*)` | Removes the manager channel if it is the current one. |
| 0CF70 | `bool AchievementManageSessionHandler_OnPacket(SessionHandler*, Session*, Packet*)` | Management command validation and dispatch. |
| 0D110 | `void ManageChannelMgr_RemoveAll(ManageChannelMgr*)` | Clears and closes the single manager channel. |
| 0D1A0 | `void ManageChannelMgr_Set(ManageChannelMgr*, AchievementManageChannel*)` | Replaces the single manager channel and closes the previous one. |
| 0D270 | `void ManageChannelMgr_RemoveIf(ManageChannelMgr*, AchievementManageChannel*)` | Pointer-conditional removal. |
| 0D310 | `bool ManageChannelMgr_SendPacket(ManageChannelMgr*, const char* fmt, ...)` | Sends to the current manager session, if any. |
| 0D3E0 | `bool HandleAchievementManage_HelloReq(Session*, Packet*)` | Requires version 4, binds manager channel, replies. |
| 0D5C0 | `bool HandleAchievementManage_PingReq(Session*, Packet*)` | Echoes both u64 ping fields. |
| 0D650 | `bool HandleAchievementManage_CheckReq(Session*, Packet*)` | Checks whether a `pcdbid` is loaded; replies to manager and logs an event. |
| 0D850 | `iterator StdMapErase(map*, outIter, node)` | MSVC red-black-tree erase. |
| 0DBC0 | `void StdVectorDestroy(vector*)` | Frees and zeroes vector storage. |
| 0DC00 | `void StdTreeRotateLeft(tree*, node*)` | Tree rotation helper. |
| 0DC60 | `void StdTreeDestroy(tree*)` | Frees map sentinel. |
| 0DC80 | `iterator StdTreeEraseRange(tree*, outIter, first, last)` | Erases a node range. |
| 0DD60 | `void StdVectorReserve(vector*, size_t)` | Grows an 8-byte-element vector. |
| 0DE50 | `void StdTreeClear(tree*)` | Destroys all map nodes. |
| 0DEE0 | `void StdTreeDestroyRecursive(tree*, node*)` | Recursive node destruction. |
| 0DF50 | `void WcsVFormat(wchar_t*, wchar_t*, ...)` | `vswprintf_s`, capacity `0x80`. |
| 0DF80 | `iterator StdMapInsertHint(tree*, outIter, hint, node)` | Tree insertion with hint. |
| 0E1A0 | `iterator StdMapLowerBound(tree*, outIter, node)` | Tree lower-bound search. |
| 0E2D0 | `iterator StdMapInsertNode(tree*, outIter, insertLeft, hint, node)` | Allocates/links a tree node. |
| 0E580 | `node* StdMapNodeAlloc(tree*, key*)` | Allocates a 0x30-byte tree node. |
| 0E600 | `DrTable* DrTable_Ctor(DrTable*)` | Installs `DrTable` vtable. |
| 0E610 | `int StubReturnZero()` | Returns zero. |
| 0E620 | `void DrTable_Destroy(DrTable**)` | Destroys a table through its owner. |
| 0E640 | `void DatareaderLogV(int, const char*, int, wchar_t*, va_list)` | Prefixes datareader messages with `[datareader], %s`. |
| 17120 | `void Pc_SendFullUpdate(Pc*)` | Composes/sends a full PC snapshot using fragmented command 7. |
| 17620 | `void Pc_CompactIncrementalVectors(vector*)` | Removes entries whose dirty byte `+0x15` is zero. |
| 176A0 | `void Pc_SendIncrementalUpdate(Pc*, registers, completed1, completed2, rewards, ...)` | Composes/sends changed PC state using fragmented command 7. |
| 17D20 | `void Pc_DeleteAchievement(Pc*, u16 achievementId, ...)` | Deletes DB/in-memory completion and pending reward records, then sends an update. |
| 17EF0 | `void Pc_DeleteAllAchievements(Pc*, ...)` | Clears completion/reward state and sends an update. |
| 18030 | `void WcsFormat(wchar_t*, size_t, wchar_t*, ...)` | `_vsnwprintf_s`, capacity `0x21`. |
| 18060 | `void Pc_ApplyInventorySizes(Pc*, u8 inventory, u8 depot, u8 wardrobe)` | Applies inventory/depot/wardrobe achievement registers. |
| 18160 | `void Pc_ApplyLevels(Pc*, i16 level, i16 masteryLevel)` | Applies level/mastery registers. |
| 18230 | `void Pc_ApplyDuelGrades(Pc*, u8 solo, u8 team)` | Applies duel-grade registers. |
| 182E0 | `void Pc_ProcessRewardQueueItem(rewardRecord*, u64 scheduledTime, Pc*)` | Validates/applies a pending step reward; sends command 9 on failure. The old decompiler name `FragmentPacketConcatenater_Add` is incorrect. |

## 3. Data structures

### 3.1 Framework objects used by the channels

| Object/offset | Type | Meaning |
|---|---|---|
| `Session+0x18` | `CRITICAL_SECTION` | Serializes send queue insertion. |
| `Session+0x40` | `Connection*` | `Connection+0x10` is the remote IPv4 address in network byte order. |
| `Session+0x50` | `int` | Connection state; sends require state 5. |
| `Session+0x68` | `u64` | Session id (logs print it as hex). |
| `Session+0xC0` | `Channel*` | Bound channel; null means unauthenticated. |
| `Session+0xD0` | `u8` | Closing/unbound flag. |
| `Session+0x108/+0x120` | packet-list pointers | Send-buffer contexts used by `Session_SendPacket`. |

### 3.2 Channel vtables

`AchievementGameSessionHandler`, vtable RVA `0x74E18`:

| Slot | Function |
|---:|---|
| 0 | `sub_019B0` base destructor |
| 1, 2 | `sub_18610` no-op framework callbacks |
| 3 (+0x18) | `sub_0AE30` accept |
| 4 (+0x20) | `sub_0AE80` forbidden connect |
| 5 (+0x28) | `sub_0AEE0` close |
| 6 (+0x30) | `sub_0B0C0` packet |

`AchievementManageSessionHandler`, vtable RVA `0x74E58`: same layout, slots 3..6 are `0CE20`, `0CE60`, `0CEC0`, `0CF70`.

`AchievementGameChannel`, vtable RVA `0x7B288`, size `0x38`:

| Offset | Meaning |
|---:|---|
| 0x00 | vptr |
| 0x0C / 0x10 | refcount / allocation tag |
| 0x18 | bound `Session*` |
| 0x20 | `u16` bound flag (set to 1) |
| 0x28 | `u16 cluster-id` |
| 0x30 | `u64 lastPingTick = GetTickCount64() - daemonBaseTick` |

Vtable slots 4..6 are framework `Channel_Bind`, `Channel_Unbind`, `Channel_GetSession`; slot 7 is `sub_0ABF0` (get cluster id).

`AchievementManageChannel`, vtable RVA `0x7B2D8`, size `0x30`: `+0x18` bound session, `+0x28` `u64 session-id`; slot 7 is `sub_0AC00`.

### 3.3 Managers

`GameChannelMgr`, allocated size `0x68`:

| Offset | Meaning |
|---:|---|
| 0x00 | `CRITICAL_SECTION` |
| 0x30 | red-black-tree head/sentinel for `cluster-id -> channel*` |
| 0x38 | `int` map size / active game-channel count |
| 0x40/0x48/0x50 | allowed-IP vector begin/end/capacity |
| 0x58 | allowed-IP vector size |

Allowed-IP vector records are 8 bytes: `{u32 ipv4NetworkOrder, u16 clusterId, u16 padding}` and are kept sorted by the packed 6-byte key.

`ManageChannelMgr`, allocated size `0x30`: critical section at `+0x00`, one current `AchievementManageChannel*` at `+0x28`.

### 3.4 Packet dispatch tables

Game table RVA `0xAEB60`, 8-byte pointers, valid index range 1..11:

| Command | Pointer |
|---:|---|
| 1 | `0x0C160` |
| 3 | `0x0C590` |
| 5 | `0x0CD70` |
| 6 | `0x0C6C0` |
| 0, 2, 4, 7..11 | null |

Management table RVA `0xAEB20`, valid index range 1..7:

| Command | Pointer |
|---:|---|
| 1 | `0x0D3E0` |
| 3 | `0x0D5C0` |
| 5 | `0x0D650` |
| 0, 2, 4, 6, 7 | null |

### 3.5 Achievement event objects and descriptors

All achievement events share this prefix:

| Offset | Type | Meaning |
|---:|---|---|
| 0x00 | vptr | concrete event class |
| 0x0C | `int` | refcount |
| 0x10 | `int` | allocation tag |
| 0x18 | `__time64_t` | event time, Unix seconds |
| 0x20 | `u64` | `tid` (opaque client-supplied token retained by `Pc`; later events must repeat it) |
| 0x28 | `u64` | `pcdbid` |
| 0x30 | `u64` | sparse-map `hint` |
| 0x38 | `u16` | event id |
| 0x3A | `u16` | cluster id |
| 0x40 | `EventDescriptorRecord*` | table record at `0xBCD60 + eventId*40` |
| 0x68 | event-specific fields | parsed from the packet |

A descriptor record is 40 bytes: `{fieldDescriptorBlock*, fieldNamePointerArray*, u64 fieldCount, wchar_t* eventName, u64 code}` where `code = 0x0201_0000 | eventId`. Each 0x20-byte field descriptor contains type at `+0x00`, destination offset at `+0x08`, string-length destination at `+0x0C`, and unit size at `+0x10`. Types are 0=u8, 1=i16, 2=i32, 3=i64, 4=16 raw bytes, 5=UTF-16 string.

Relevant concrete vtables (slot 4 is the event handler):

| Event | Vtable | Handler |
|---|---:|---:|
| `AchievementPcLoginEvent` | 8BC88 | `sub_183E0` |
| `AchievementPcLogoutEvent` | 8BCB8 | `sub_185C0` |
| `AchievementClusterConnectedEvent` | 8BCE8 | `sub_18610` |
| `AchievementClusterDisconnectedEvent` | 8BD18 | `sub_18620` |
| `AchievementPcIsLoginedEvent` | 8BDA8 | `sub_18610` |
| `AchievementIncrementRegisterFromClientEvent` | 8B778 | `sub_19B90` |
| `AchievementCompleteRequestFromClientEvent` | 8B7A8 | `sub_19C70` |
| `AchievementCompleteTakeRewardEvent` | 8BC58 | `sub_182E0` |
| `AchievementDebugCommandAddRegisterEvent` | 8BDD8 | `sub_1A580` |
| `AchievementDebugCommandSetRegisterEvent` | 8BE08 | `sub_1A5D0` |
| `AchievementDebugCommandDeleteAchievementEvent` | 8BE38 | `sub_1A620` |
| `AchievementDebugCommandDeleteAllEvent` | 8BE68 | `sub_1A630` |

## 4. Externally visible behaviour

### 4.1 Common packet encoding

Every normal packet is:

```text
u16 littleEndian totalLength       // includes these two bytes
u16 littleEndian command
fields in format-string order
```

Maximum normal packet size is 4000 bytes. `Packet_ComposeFields`/`Packet_DecomposeFields` are `sub_26990`/`sub_26D20`. Field codes used here:

| Code | Wire representation |
|---|---|
| `c`, `Q` | u8 |
| `h`, `E`, `U`, `C`, `u` | u16 |
| `i`, `d` | u32 |
| `q` | u64 |
| `s` | u16 UTF-16 code-unit count, then that many UTF-16LE code units; no NUL |
| `C ... ;` | u16 repeat count followed by the enclosed block repeated count times; maximum nesting 2 |

All multi-byte integers are little-endian. No alignment or padding is inserted.

### 4.2 Ports and connection lifecycle

| Config key | Config offset | Port id | Live value | Handler |
|---|---:|---:|---:|---|
| `internal-port` | +0x34 | 1 | 22200 | `AchievementGameSessionHandler` |
| `manage-port` | +0x38 | 2 | 32200 | `AchievementManageSessionHandler` |

A game session may send only command 1 until a channel is bound. A management session may send only command 1 until a manager channel is bound. Any other command on an unbound session is logged as `invalid packet; not authorized` and receives no reply.

There is no server greeting. The client sends hello first.

### 4.3 Game channel requests and replies

| Cmd | Direction | Format | Handler | Fields and meaning | Reply/result |
|---:|---|---|---|---|---|
| 1 | C→S | `hiih` | `sub_0C160` | `i packetVersion` must be 9; `i eventVersion` must be 24; `h clusterId` | Success: cmd 2, `hh` = `{2, clusterId}`. Failure: cmd 3, `hh` = `{3, reason}`. |
| 3 | C→S | `hqh` | `sub_0C590` | `q count`; `h clusterId` | cmd 5, `hqh` = `{5, count, clusterId}`. No result code. |
| 5 | C→S | `hqqqqhh` + descriptor fields | `sub_0CD70` → `sub_127F0` | `q time`, `q tid`, `q pcdbid`, `q hint`, `h eventId`, `h clusterId`, then event-specific fields | No direct ack. Asynchronous commands 7/9/10/11 may follow. Parse/post failures are log-only. |
| 6 | C→S | `hqqqqhChh;Chh;` | `sub_0C6C0` | Shared `q time,q tid,q pcdbid,q hint,h clusterId`; first `C` block is count + `{h registerId,h registerValue}`; second `C` block is count + `{h achievementId,h achievementStep}` | No direct ack. One event is posted per list entry, increments first, then completions. |
| 2,4,7..11 | C→S | — | none | — | `invalid command`; no reply. |

Game hello failure reasons:

| Reason | Meaning |
|---:|---|
| 2 | Packet decomposition failed, channel allocation failed, or channel registration failed |
| 3 | Packet version != 9 or event version != 24 |
| 4 | Remote IP/cluster-id pair is not present in `achievementd-iplist.xml` |

The hello handler does **not** compare the packet cluster id with an existing session; it authenticates the pair, creates a new channel, and `GameChannelMgr_AddOrReplace` closes any old channel with the same cluster id.

### 4.4 Game hello, ping, and authentication details

Hello decomposes `"hiih"`. The required constants are 9 and 24. It reads the remote IPv4 from `Session->Connection+0x10` and scans the sorted allowed vector for an exact 8-byte record match. No secret is sent or checked.

Ping decomposes `"hqh"` into `{command, count, clusterId}` and replies with the same count and cluster id. The log at source line **627** is:

```text
level=1 [achievement-game], ping received, cluster-id:%d, count:%I64d
```

`cluster-id` is the u16 from the ping packet (`Packet_Decompose` output at stack `[rsp+0x60]` in `sub_0C590`), and `count` is the u64 from the packet (`[rsp+0x30]`). The handler does not verify that this cluster id equals the bound channel's id. It then sets the bound channel's `+0x30` to `GetTickCount64() - daemonBaseTick`.

The ping timer runs every 3000 ms and passes config `check-ping-time` (live 30000 ms). A channel is timed out when:

```c
timeoutMs < (GetTickCount64() - daemonBaseTick) - channel->lastPingTick
```

The comparison is strict `<` on the timeout value, i.e. elapsed must be greater than the threshold. Up to 100 channels are removed per tick. Every timed-out channel is erased from the manager map; the socket is closed only when `disconnect-when-ping-timeout` is true. The timeout path itself does not call `AchievementEventManager_UnloadCluster`.

On a normal session close, `sub_0AEE0` AddRefs the bound channel, removes it from the cluster-id map only if the pointer matches, calls `AchievementEventManager_UnloadCluster(clusterId)`, unbinds/closes the channel, and releases it. If the active game-channel count becomes zero, it logs `[achievementd], flush started`, changes daemon/log state to 6, and schedules a 5000 ms flush timer.

### 4.5 Cluster IP-list file and defaults

File name: `achievementd-iplist.xml`, resolved under config `root-path` (`PathCombineW`). Required XML shape:

```xml
<?xml version='1.0' encoding='UTF-8'?>
<cluster-list>
  <cluster ip='127.0.0.1' cluster-id='7801'/>
  <cluster ip='127.0.0.1' cluster-id='17801'/>
  <cluster ip='127.0.0.1' cluster-id='17802'/>
</cluster-list>
```

* Root element: `cluster-list`.
* Child element: `cluster`.
* Attributes: `ip`, `cluster-id`.
* `ip` is converted with `WideCharToMultiByte` then `inet_addr`.
* `cluster-id` is parsed with `_wtoi` and truncated to u16.
* XmlReader interface version must be the case-insensitive string `"13"`.

Built-in default strings:

| RVA | Literal |
|---:|---|
| 79C10 | `<?xml version='1.0' encoding='UTF-8'?>\n` |
| 79C38 | `<cluster-list>\n` |
| 79C49 | `\t<cluster ip='70.1.2.117' cluster-id='1'/>\n` |
| 79C79 | `\t<cluster ip='70.1.2.117' cluster-id='10001'/>\n` |
| 79CA8 | `</cluster-list>\n` |

If loading fails and the file does not exist, the daemon writes this default. Initial startup still fails that run; the created file can be used on the next start/reload.

### 4.6 Command 5 achievement-event catalog

The fixed event header is:

```text
q time        Unix time64 seconds
q tid         opaque u64 token supplied by the client and retained in Pc; later events for that Pc must repeat it
q pcdbid      persistent character DB id
q hint        sparse-map hint supplied by the daemon; zero is accepted
h eventId
h clusterId
```

After that, fields are parsed in descriptor order with no padding. Labels below come from the binary's field-name metadata. `?N` means the binary stores no usable label; its type and position are verified, but its semantic name is **UNVERIFIED**. Descriptor strings are copied into internal storage with `,` escaped as `#` and `#` doubled; the wire string is unescaped.

| Event id | Name | Event-specific format | Fields in order |
|---:|---|---|---|
| 03E9 | `EVENT_KILLBOSSNPC` | `qqqcccqccqccqccqccqccqccq` | `pc_first_attacker_dbid:q`, `pc_last_attacker_dbid:q`, `level:q`, `party_type:c`, `party_member_count:c`, `pc1_pcdbid:c`, `pc1_level:q`, `pc1_job:c`, `pc2_pcdbid:c`, `pc2_level:q`, `pc2_job:c`, `pc3_pcdbid:c`, `pc3_level:q`, `pc3_job:c`, `pc4_pcdbid:c`, `pc4_level:q`, `pc4_job:c`, `pc5_pcdbid:c`, `pc5_level:q`, `pc5_job:c`, `pc6_pcdbid:c`, `pc6_level:q`, `pc6_job:c`, `npc_combat_sec:c`, `?1:q` |
| 03EA | `EVENT_KILLNPC` | `q` | `?1:q` (used as NPC key by the handler) |
| 03EB | `EVENT_KILLPC` | `ccqqccccci` | `activate_faction:c`, `level:c`, `skill:q`, `killed_pcdbid:q`, `killed_activate_faction:c`, `killed_level:c`, `killed_job:c`, `killed_race:c`, `killed_sex:c`, `zone:i` |
| 03EC | `EVENT_EQUIPITEM` | 36 × `q` | `hand,body,ear,eye,head,finger,neck,gem1..gem8,wrist,waist,body_attach,summoned_body,summoned_head,summoned_attach,soul,preset_gem1..preset_gem8` (all q), then `?1:q,?2:q,?3:q,?4:q,?5:q,?6:q` |
| 03ED | `EVENT_USEGROCERY` | `q` | `item:q` |
| 03EE | `EVENT_EXPANDINVENTORY` | `ccc` | `inventory:c`, `depot:c`, `wardrobe:c` |
| 03EF | `EVENT_QUESTACQUIRE` | `h` | `?1:h` (quest id, handler-inferred) |
| 03F0 | `EVENT_QUESTPROGRESS` | `hh` | `mission_step:h`, `?1:h` (quest id, handler-inferred) |
| 03F1 | `EVENT_QUESTCOMPLETE` | `h` | `?1:h` (quest id, handler-inferred) |
| 03F2 | `EVENT_QUESTDISPOSE` | `h` | `?1:h` (quest id, handler-inferred) |
| 03F3 | `EVENT_USESKILLTONPC` | `qqqqcc` | `effect_attribute1:q`, `effect_attribute2:q`, `is_critical:q`, `is_dead:q`, `?1:c`, `?2:c` |
| 03F4 | `EVENT_DEFENDNPCSKILL` | `qqcqqqqqqqqqq` | `skill_result:q`, `?1:q`, `?2:c`, `?3:q`, `?4:q`, `?5:q`, `?6:q`, `?7:q`, `?8:q`, `?9:q`, `?10:q`, `?11:q`, `?12:q` |
| 03F5 | `EVENT_INCREMENTREGISTERFROMCLIENT` | `hh` | `register_id:h`, `register_value:h` (signed i16 amount) |
| 03F6 | `EVENT_COMPLETEREQUESTFROMCLIENT` | `hh` | `achievement_id:h`, `achievement_step:h` |
| 03F7 | `EVENT_PCLEVELUP` | `cchh` | `faction:c`, `faction2:c`, `level:h`, `mastery_level:h` |
| 03F8 | `EVENT_PCEXHAUSTION` | `c` | `dummy:c` |
| 03F9 | `EVENT_PCDEAD` | `cc` | `timeout:c`, `restoration:c` |
| 03FB | `EVENT_EXCHANGEFACTIONSCORE` | `qiiiii` | `faction_score:q`, `old_faction_reputation:i`, `new_faction_reputation:i`, `old_faction_level:i`, `new_faction_level:i`, `?1:i` |
| 03FC | `EVENT_DETACHPOSTATTACHMENT` | `qqqqqqqqqqiiiiiiiiiicqq` | `item_count_01..item_count_10:q`, `?1..?10:i`, `delivery_reason:c`, `money:q`, `hint1:q` |
| 03FD | `EVENT_TELEPORT` | `q` | `?1:q` |
| 03FE | `EVENT_MANIPULATEENV2` | `qc` | `env2_state:q`, `?1:c` |
| 03FF | `EVENT_DUELRESULT` | `cccc` | `duel_type:c`, `duel_result:c`, `duel_solo_grade:c`, `duel_team_grade:c` |
| 0400 | `EVENT_HELPRESTORATION` | `qi` | `target_pcdbid:q`, `zone:i` |
| 0401 | `EVENT_HELPRESURRECT` | `qi` | `target_pcdbid:q`, `zone:i` |
| 0402 | `EVENT_GETCONTRIBUTIONSCORE` | `qq` | `npc_key:q`, `contribution_score:q` |
| 0403 | `EVENT_GIVEFACTIONSCORETOREFINER` | `qq` | `env2:q`, `faction_score:q` |
| 0404 | `EVENT_PARTYBATTLERESULT` | `cc` | `party_battle_type:c`, `party_battle_result:c` |
| 0405 | `EVENT_DUELBOTCHALLENGEATTRACTIONRESULT` | `i` | `finished_floor:i` |
| 0406 | `EVENT_GETFIELDPLAYPOINT` | `i` | `field_play_point:i` |
| 0407 | `EVENT_SKILLTRANINGSUBJECTCOMPLETE` | `i` | `skill_training_room_subject_id:i` |
| 044C | `EVENT_GROWTHITEM` | `qqqqiq` | `exp:q`, `money:q`, `?1:q`, `?2:q`, `?3:i`, `?4:q` |
| 044D | `EVENT_AWAKENINGITEM` | `qqqqcq` | `result:q`, `money:q`, `?1:q`, `?2:q`, `?3:c`, `?4:q` |
| 044E | `EVENT_ATTACHEQUIPGEMPIECE` | `qqchh` | `item_ability:q`, `revealed_value:q`, `potential_value:c`, `?1:h`, `?2:h` |
| 044F | `EVENT_DECOMPOSEITEM` | `qqqqqqqqqqhhhhhhhhhhq` | `result_count_01..result_count_10:q`, `?1..?10:h`, `?11:q` |
| 0450 | `EVENT_ATTACHGEMTOWEAPON` | `qq` | `?1:q`, `?2:q` (handler logs use weapon/gem item keys) |
| 0451 | `EVENT_TRANSFORMITEM` | `qqqqqqqqqqhhhhhhhhhhqc` | `result_count_01..result_count_10:q`, `transform_result:h`, `?1..?9:h`, `?10:q`, `?11:c` |
| 0452 | `EVENT_ZERODURABILITY` | `q` | `?1:q` |
| 0453 | `EVENT_REPAIRITEM` | `qhh` | `old_durability:q`, `new_durability:h`, `?1:h` |
| 0454 | `EVENT_COMPLETETAKEREWARD` | `qhhhi` | `escrow_id:q`, `id:h`, `step:h`, `job:h`, `net_error:i` |
| 0709 | `EVENT_PCLOGIN` | `hhhccccccccqccs` | `worldId:h`, `level:h`, `mastery_level:h`, `faction:c`, `faction2:c`, `inventory:c`, `depot:c`, `wardrobe:c`, `race:c`, `sex:c`, `job:c`, `pcid:q`, `duel_solo_grade:c`, `duel_team_grade:c`, `pcname:s` (name inferred from handler use) |
| 070A | `EVENT_PCLOGOUT` | `hs` | `worldId:h`, `pcname:s` (name inferred from handler use) |
| 070B | `EVENT_CLUSTERCONNECTED` | `h` | `dummy:h`; normally generated internally |
| 070C | `EVENT_CLUSTERDISCONNECTED` | `hh` | `disconnected_all:h`, `thread_id:h`; normally generated internally |
| 070D | `EVENT_DAEMONSTART` | `h` | `dummy:h`; internal |
| 070E | `EVENT_DAEMONSTOP` | `h` | `dummy:h`; internal |
| 070F | `EVENT_PCISLOGINED` | `h` | `logined:h`; internal management-check log event |
| 076D | `EVENT_DEBUGCOMMANDADDREGISTER` | `hq` | `register_id:h`, `register_value:q` |
| 076E | `EVENT_DEBUGCOMMANDSETREGISTER` | `hq` | `register_id:h`, `register_value:q` |
| 076F | `EVENT_DEBUGCOMMANDDELETEACHIEVEMENT` | `h` | `achievement_id:h` |
| 0770 | `EVENT_DEBUGCOMMANDDELETEALL` | `h` | `dummy:h` |

The parser accepts ids up to `0x770` but undefined ids fail event creation. It does not validate the packet's `clusterId` against the authenticated session/channel.

### 4.7 Server-to-client game packets

| Cmd | Format | Fields |
|---:|---|---|
| 2 | `hh` | `command=2`, `clusterId` (hello success) |
| 3 | `hh` | `command=3`, `reason` (hello failure) |
| 5 | `hqh` | `command=5`, `count:q`, `clusterId:h` (ping echo) |
| 7 | fragmented; reassembled format `hiqqqihcChq;Chhq;Chhiq;` | `command=7`, `totalBodyBytes:i`, `tid:q`, `pcdbid:q`, `hint:q`, `score:i`, `clusterId:h`, `updateKind:c` (0 full, 1 incremental), then register/completed/reward lists |
| 9 | `hEqqhhh` | `command=9`, `reason:E`, `pcdbid:q`, `pcid:q`, `escrowId:q`, `achievementId:h`, `rewardStep:h`, `job:h` |
| 10 | `hsqqqhhhc` | `command=10`, `pcname:s`, `pcdbid:q`, `pcid:q`, `tid:q`, `achievementId:h`, `oldStep:h`, `newStep:h`, `terminalStep:c` |
| 11 | `hsqqqhhhqq` | `command=11`, `pcname:s`, `pcdbid:q`, `pcid:q`, `tid:q`, `registerId:h`, `newVersion:h`, `oldVersion:h`, `oldValue:q`, `newValue:q` (new value is sent as zero on reset) |

Command 7 list entries:

```text
C count; { h registerId, q value }
C count; { h achievementId, h achievementStep, q completedTime }
C count; { h achievementId, h rewardStep, i netError, q escrowId }
```

Command 7 fragmentation is exact:

```text
Each TCP frame:
  u16 frameLength        // includes the 8-byte fragment header
  u16 7
  u32 fragmentMeta
  payload bytes

First (or only) fragment: fragmentMeta = total payload byte count
Later fragments:         fragmentMeta = 0
```

The first two fields of the logical format (`h`, `i`) are the fragment header's command and total-size field. The composer starts at format index 2, so the first payload field is `tid`. Reassembly ends when the accumulated payload length equals the first fragment's `fragmentMeta`. Frames are at most 4000 bytes.

Command 10 is emitted when a completion record is added or advanced. `oldStep` is 0 on add and the previous step on update. `terminalStep` is 1 when the data manager has no record for `(achievementId, newStep+1)`.

Command 9 reasons come from `Pc_ValidateReward`/reward processing: 5 invalid state/prerequisite, 6 missing achievement record, 7 reward already taken, 8 requested step not beyond current completion/reward state, 9 unsatisfied completion/register prerequisite. Exact boundary semantics are in `sub_16780`.

### 4.8 Management protocol

| Cmd | Direction | Format | Handler | Fields | Reply/result |
|---:|---|---|---|---|---|
| 1 | C→S | `hi` | `sub_0D3E0` | `i version` must be 4 | Success cmd 2, `h` = `{2}`. Failure cmd 3, `hh` = `{3, reason}`. |
| 3 | C→S | `hqq` | `sub_0D5C0` | `q field1`, `q field2` | cmd 5, `hqq`, echoes both in the same order. |
| 5 | C→S | `hqq` | `sub_0D650` | `q pcdbid`, `q tid` | cmd 7, `hqqc` = `{7, pcdbid, tid, result}` where result is 1 if the event manager currently has that `pcdbid`, else 0. |
| 2,4,6,7 | C→S | — | none | — | `invalid command`; no reply. |

Management hello failure reasons: 2 = decomposition/channel allocation failure, 3 = version mismatch. There is no management password or source-IP check. Only one manager channel is retained; a new successful hello closes the previous manager session.

The check reply is sent through `ManageChannelMgr_SendPacket`, i.e. to the currently registered manager session, not necessarily unconditionally to the requesting socket. The handler also creates an `AchievementPcIsLoginedEvent` with `pcdbid`, event id `0x70F`, cluster 0, and `logined=0`, and queues it only to the achievement log.

### 4.9 Debug commands and event-manager calls

All debug commands use game command 5 with the common event header. They require an already-loaded `Pc`; otherwise `AchievementEventManager_PostEvent` rejects the event.

| Event id | Handler | Exact downstream call |
|---:|---|---|
| 076D AddRegister | `sub_1A580` | `DataManager_GetRegister(g_data+0xE0, registerId)`; if non-null, `Pc_AddRegister(pc, record, registerValue)` (`sub_15B20`). |
| 076E SetRegister | `sub_1A5D0` | same lookup; `Pc_SetRegister(pc, record, registerValue)` (`sub_15E40`). |
| 076F DeleteAchievement | `sub_1A620` | `Pc_DeleteAchievement(pc, achievementId, ...)` (`sub_17D20`). |
| 0770 DeleteAll | `sub_1A630` | `Pc_DeleteAllAchievements(pc, ...)` (`sub_17EF0`). |
| 03F5 IncrementFromClient | `sub_19B90` | lookup register; reject if `record+0x22 == 0`; otherwise `Pc_AddRegister(pc, record, (i16)registerValue)`. |
| 03F6 CompleteFromClient | `sub_19C70` | lookup `(achievementId, step, pcJob)` then fallback `(achievementId, step)`; reject if `record+0x19 == 0`; otherwise `Pc_AddCompleted(pc, _time64(nullptr), record)` (`sub_169D0`). |

For every accepted command-5 event, `sub_0CD70` calls:

```c
AchievementEvent* e = ParseAchievementEvent_Create(packet); // sub_127F0
if (e) {
    AchievementEventManager_PostEvent(g_daemon->eventManager /* +0x740 */, e); // sub_08AA0
    if (g_achievementLog->enabled) {
        lock(g_achievementLog->lock);
        AchievementEventList_Append(&g_achievementLog->queue, e); // sub_067A0
        unlock;
        SetEvent(g_achievementLog->event);
    }
    RefCnt_Release(e);
}
```

Command 6 constructs the same two concrete event types itself and performs the same post/log sequence once per list entry.

Hello success creates `AchievementClusterConnectedEvent` (`id=0x70B`, cluster id from hello, current `_time64`) and calls only `AchievementLog_Enqueue` (`sub_09E10`). Normal game-session close calls `AchievementEventManager_UnloadCluster` (`sub_086F0`), which creates one `AchievementClusterDisconnectedEvent` (`id=0x70C`, `disconnected_all=0`, `thread_id=N`) per event thread and posts it to that thread and the log.

### 4.10 Configuration, constants, and log lines

Network-related config keys and verified offsets:

| Key | Offset | Type/default evidence |
|---|---:|---|
| `internal-port` | 0x34 | u16; live 22200 |
| `manage-port` | 0x38 | u16; live 32200 |
| `ping-enable` | 0x48 | bool; live yes |
| `check-ping-time` | 0x44 | int milliseconds; live 30000 |
| `disconnect-when-ping-timeout` | 0x49 | bool; live yes |
| `update-cycle` | 0x54 | int milliseconds; live 3000 |

Other channel constants: game packet version 9, event version 24, management version 4, XmlReader interface `"13"`, packet limit 4000, ping timer period 3000 ms, timeout scan cap 100 channels/tick, flush timer 5000 ms with 300000 ms force limit.

Selected log formats (file is `AchievementSessionHandler.cpp` unless noted):

| Line | Level | Format |
|---:|---:|---|
| 86 | 1 | `[achievement-game], session accepted, session-id:0x%I64x` |
| 93 | 0 | `== CRASH == [achievement-game], cannot connect session, session-id:0x%I64x` |
| 99 | 1 | `[achievement-game], session closeed, session-id:0x%I64x` |
| 113 | 1 | `[achievementd], flush started` |
| 130 | 0 | `[achievement-game], invalid packet size, session:0x%I64x, size:%d` |
| 137 | 0 | `[achievement-game], invalid command, session:0x%I64x, command:%d` |
| 146/156 | 0 | `[achievement-game], packet process failed, session:0x%I64x, command:%d` |
| 164 | 0 | `[achievement-game], invalid packet; not authorized, session:0x%I64x, command:%d` |
| 207 | 0 | `[daemon-list], %s missing.` |
| 214 | 0 | `[daemon-list], xml-reader version invalid` |
| 219 | 0 | `[daemon-list], xml-reader version invalid, current version:%s, loaded version:%s` |
| 226 | 0 | `[daemon-list], xml-reader create failed` |
| 232 | 0 | `[daemon-list], xml-reader initialize failed` |
| 239 | 0 | `[daemon-list], no root in document` |
| 323 | 1 | `[daemon-list], dump, cluster-id:%d, ip:%s` |
| 441 | 0 | `[achievement-game], ping timeout, session-id:0x%I64x, cluster-id:%d, last-received:%I64d, current:%I64d, diff:%I64d` |
| 446 | 0 | `[achievement-game], disconnect by ping, session-id:0x%I64x, cluster-id:%d, last-received:%I64d, current:%I64d, diff:%I64d` |
| 484 / 502 | 0 | `[achievement-game], channel get failed, cluster-id:%d` |
| 550 | 0 | `[achievement-game], hello failed; decompose failed, session:0x%I64x` |
| 559 | 0 | `[achievement-game], hello failed; invalid version, session:0x%I64x, received-version:%d, received-event:%d, current-version:%d, current-event:%d` |
| 567 | 0 | `[achievement-game], hello failed; not allowed ip, session:0x%I64x, ip:%s` |
| 576/586 | 0 | `[achievement-game], hello failed; cannot create channel, session:0x%I64x` |
| 600 | 1 | `[achievement-game], hello success, session:0x%I64x, cluster-id:%d` |
| 614 | 0 | `[achievement-game], ping failed; decompose failed` |
| 627 | 1 | `[achievement-game], ping received, cluster-id:%d, count:%I64d` |
| 723 | 1 | `[achievement-manage], session accepted, session-id:0x%I64x` |
| 729 | 0 | `== CRASH == [achievement-manage], cannot connect session, session-id:0x%I64x` |
| 735 | 1 | `[achievement-manage], session closeed, session-id:0x%I64x` |
| 754 | 0 | `[achievement-manage], invalid packet size, session:0x%I64x, size:%d` |
| 761 | 0 | `[achievement-manage], invalid command, session:0x%I64x, command:%d` |
| 770 | 0 | `[achievement-game], packet process failed, session:0x%I64x, command:%d` (tag typo in binary) |
| 780 | 0 | `[achievement-manage], packet process failed, session:0x%I64x, command:%d` |
| 788 | 0 | `[achievement-manage], invalid packet; not authorized, session:0x%I64x, command:%d` |
| 817/837/858 | 1 | `[achievement-manage], remove from manager, session-id:0x%I64x` |
| 829 | 1 | `[achievement-manage], add to manager, session-id:0x%I64x` |
| 920 | 0 | `[achievement-manage], hello failed; decompose failed, session:0x%I64x` |
| 928 | 0 | `[achievement-manage], hello failed, invalid version, session:0x%I64x, received-version:%d, current-version:%d` |
| 937 | 0 | `[achievement-manage], hello failed, cannot create channel, session:0x%I64x` |
| 947 | 1 | `[achievement-manage], hello success, session:0x%I64x` |
| 961 | 0 | `[achievement-manage], ping failed; decompose failed, session:0x%I64x` |
| 978 | 0 | `[achievement-manage], check failed; decompose failed, session:0x%I64x` |
| 993 | 1 | `[achievement-manage], pc login check, session:0x%I64x, pcdbid:0x%I64x, tid:%I64d, result:%d` |

## 5. Algorithms

### 5.1 Packet dispatch

```c
bool GameOnPacket(Session* s, Packet* p) {
    u16 len = *(u16*)p->buf;
    if ((u16)(len - 2) < 2) { log invalid size; return true; }
    u16 cmd = p->buf[1];
    if (cmd < 1 || cmd > 11 || gameHandlers[cmd] == nullptr) {
        log invalid command; return true;
    }
    if (cmd == 1) return gameHandlers[cmd](s, p); // hello allowed before auth

    Channel* ch = Session_GetBoundChannel(s);
    if (!ch) { log not authorized; return true; }
    bool ok = gameHandlers[cmd](s, p);
    RefCnt_Release(ch);
    return ok;
}
```

Management dispatch is identical with range 1..7 and `manageHandlers[]`.

### 5.2 Game hello

```c
bool GameHello(Session* s, Packet* p) {
    u16 cmd, cluster = 0; u32 version = 0, eventVersion = 0;
    if (!Decompose(p, "hiih", &cmd, &version, &eventVersion, &cluster))
        return Send(s, "hh", 3, 2), true;

    if (version != 9 || eventVersion != 24)
        return Send(s, "hh", 3, 3), true;

    lock(gameMgr->cs);
    bool allowed = false;
    for (auto& e : gameMgr->allowed)
        if (e.ip == s->connection->remoteIp && e.clusterId == cluster)
            allowed = true;
    unlock(gameMgr->cs);
    if (!allowed) return Send(s, "hh", 3, 4), true;

    auto* ch = new AchievementGameChannel;
    if (!ch) return Send(s, "hh", 3, 2), true;
    ch->clusterId = cluster;
    ch->lastPingTick = GetTickCount64() - daemonBaseTick;
    Channel_Bind(ch, s);
    if (!GameChannelMgr_AddOrReplace(gameMgr, ch))
        return Send(s, "hh", 3, 2), Release(ch), true;

    AchievementClusterConnectedEvent* e = new ...;
    e->time = _time64(nullptr); e->clusterId = cluster; e->id = 0x70B;
    AchievementLog_Enqueue(log, e); Release(e);

    Send(s, "hh", 2, cluster);
    return true;
}
```

### 5.3 Ping and timeout

```c
bool GamePing(Session* s, Packet* p) {
    u16 cmd = 0, cluster = 0; u64 count = 0;
    if (!Decompose(p, "hqh", &cmd, &count, &cluster)) {
        log ping failed; return true;
    }
    Send(s, "hqh", 5, count, cluster);
    Channel* ch = Session_GetBoundChannel(s);
    if (ch) {
        ((AchievementGameChannel*)ch)->lastPingTick =
            GetTickCount64() - daemonBaseTick;
        Release(ch);
    }
    log ping received(cluster, count);
    return true;
}

void CheckPingTimeout(int timeoutMs) {
    u64 now = GetTickCount64() - daemonBaseTick;
    lock(gameMgr->cs);
    for (int n = 0; n < 100; ++n) {
        node = first map node;
        if (!node) break;
        ch = node->value;
        if (timeoutMs < now - ch->lastPingTick) {
            erase node; AddRef(ch); timedOut[n] = ch;
        } else advance iterator;
    }
    unlock;
    for each ch in timedOut {
        log timeout;
        if (config.disconnectWhenPingTimeout) { log disconnect; Channel_Close(ch); }
        Release(ch);
    }
}
```

### 5.4 Event request and batch request

```c
bool EventReq(Session*, Packet* p) {
    e = ParseAchievementEvent_Create(p); // fixed qqqqhh header + descriptors
    if (!e) return true;
    PostAndLog(e);
    Release(e);
    return true;
}

bool ClientRequestsReq(Session*, Packet* p) {
    RepeatDecomposer d("hqqqqhChh;Chh;");
    if (!d.ReadFixed(&cmd, &time, &tid, &pcdbid, &hint, &cluster)) return true;

    n = d.CloneRepeatCount(); // first C block
    for (i = 0; i < n; ++i) {
        if (!d.Read(&registerId, &registerValue)) goto done;
        e = new AchievementIncrementRegisterFromClientEvent;
        FillCommon(e, time, tid, pcdbid, hint, cluster, 0x3F5);
        e->registerId = registerId; e->registerValue = registerValue;
        PostAndLog(e); Release(e);
    }
    d.EndRepeat();

    n = d.CloneRepeatCount(); // second C block
    for (i = 0; i < n; ++i) {
        if (!d.Read(&achievementId, &step)) goto done;
        e = new AchievementCompleteRequestFromClientEvent;
        FillCommon(e, time, tid, pcdbid, hint, cluster, 0x3F6);
        e->achievementId = achievementId; e->achievementStep = step;
        PostAndLog(e); Release(e);
    }
done:
    d.EndRepeat();
    return true;
}
```

### 5.5 PC-state update composer

```c
void SendUpdate(Pc* pc, bool full) {
    FragmentSplitter split(command = 7);
    RepeatComposer c("hiqqqihcChq;Chhq;Chhiq;", startIndex = 2);
    StartFragment(); // writes [u16 len][u16 7][u32 total] and skips logical h/i

    Compose(c, 6, pc->tid, pc->pcdbid, pc->hint,
                 pc->score, pc->clusterId, full ? 0 : 1);

    BeginRepeat();
    for (r : full ? pc->registers : changedRegisters)
        if (!full || r->dirty) Compose(c, 2, r->id, r->value);
    EndRepeat();

    BeginRepeat();
    for (a : full ? pc->completed : changedCompleted)
        Compose(c, 3, a->id, a->step, a->completedTime);
    EndRepeat();

    BeginRepeat();
    for (rw : pc->pendingRewards) {
        Compose(c, 4, rw->achievementId, rw->step, rw->netError, rw->escrowId);
        rw->escrowId = 0; rw->netError = 0;
    }
    EndRepeat();

    FinishFragments(); // first meta=total payload bytes, later meta=0
    ch = GameChannelMgr_Find(pc->clusterId);
    if (ch) Session_SendPacketPtr(ch->session, fragmentList);
    Release(ch);
}
```

### 5.6 Management hello/check

```c
bool ManageHello(Session* s, Packet* p) {
    u16 cmd; u32 version;
    if (!Decompose(p, "hi", &cmd, &version)) return Send(s, "hh", 3, 2), true;
    if (version != 4) return Send(s, "hh", 3, 3), true;
    ch = new AchievementManageChannel;
    ch->sessionId = s->id; Channel_Bind(ch, s);
    ManageChannelMgr_Set(manager, ch);
    Send(s, "h", 2);
    return true;
}

bool ManageCheck(Session* s, Packet* p) {
    u16 cmd; u64 pcdbid, tid;
    if (!Decompose(p, "hqq", &cmd, &pcdbid, &tid)) return true;
    bool loaded = AchievementEventManager_HasPc(eventMgr, pcdbid); // sub_08C90
    ManageChannelMgr_SendPacket(manager, "hqqc", 7, pcdbid, tid, loaded);

    e = new AchievementPcIsLoginedEvent;
    e->time = _time64(nullptr); e->pcdbid = pcdbid; e->id = 0x70F;
    e->logined = 0;
    AchievementLog_Enqueue(log, e); Release(e);
    return true;
}
```

The MSVC tree/vector functions `0D850..0E580` are standard `std::map`/`std::vector` internals and should be replaced by their C++ standard-library equivalents rather than transliterated instruction by instruction.

## 6. Constants, enums, result codes, strings

* Game hello: packet version `9`, event version `24`.
* Management hello: version `4`.
* XmlReader interface: `"13"`.
* Packet size: maximum `4000`; application rejects total lengths 2 and 3.
* Game request commands: 1, 3, 5, 6.
* Management request commands: 1, 3, 5.
* Game hello failure: 2 decode/allocation/register, 3 version, 4 IP/cluster.
* Management hello failure: 2 decode/allocation, 3 version.
* Ping timer: 3000 ms; live threshold 30000 ms; strict elapsed `>` threshold.
* Timeout scan limit: 100 channels per tick.
* Flush timer: 5000 ms; force after 300000 ms.
* Event ids and formats: see §4.6.
* Default IP-list XML literals: see §4.5.

## 7. Interfaces used from / provided to other subsystems

### Used

* `Packet_Decompose` `sub_1D660`, `Packet_ComposeFields` `sub_26990`, `Session_SendPacket` `sub_2A600`, `Session_SendFmt` `sub_2A5D0`.
* `Channel_Bind` `sub_25AB0`, `Channel_Unbind` `sub_25B70`, `Channel_GetSession` `sub_25D20`, `Channel_Close` `sub_25DC0`, `Channel_SendFmt` `sub_25D60`.
* `AchievementEventManager_PostEvent` `sub_08AA0`, `AchievementEventManager_HasPc` `sub_08C90`, `AchievementEventManager_UnloadCluster` `sub_086F0`.
* `AchievementLog_Enqueue` `sub_09E10`, event-list append `sub_067A0`.
* `ParseAchievementEvent_Create` `sub_127F0`.
* `XmlReader_sv64.dll`: `GetInterfaceVersion`, `CreateXmlReader`, `DestroyXmlReader`.
* Data-manager lookups through table vtables; PC mutation functions in `Pc.cpp`.

### Provided

* `AchievementGameSessionHandler` and `AchievementManageSessionHandler` vtables to the port/listener framework.
* `AchievementGameChannel::GetClusterId` and `AchievementManageChannel::GetSessionId` to framework channel code.
* Network command handlers and the command-5/6 event objects consumed by `AchievementEventManager`.
* Server notifications 7/9/10/11 consumed by game-server clients.

## 8. Differences from the ranking reconstruction

* The shared packet field engine and `TrustedPacketBufferHandler` match the ranking build (`sub_25280` similarity 1.000).
* Application protocols are different: ranking game hello is `"hhh"` with version 6; achievement game hello is `"hiih"` with versions 9 and 24.
* Ranking authenticates `(serviceType, cluster-id)` and compares a configured game IP/port. Achievement authenticates `(remote IPv4, cluster-id)` from a dedicated `<cluster-list>`.
* Achievement dispatch lives in `SessionHandler` subclasses with static pointer tables, not a channel-manager handler table.
* Achievement has descriptor-driven event command 5 and batch command 6; ranking has ranking/job commands instead.
* Achievement server updates use fragmented command 7 plus notifications 9/10/11. Ranking uses season snapshots and ranking-result packets.
* Achievement management has hello/ping/PC-login check only. Ranking management has blacklist insert/delete jobs.
* This build's logging macro has no tag/function parameters; tags are embedded in format strings, and one management failure log mistakenly uses `[achievement-game]`.

## 9. Open questions / UNVERIFIED

* `?N` fields in §4.6 have verified type/order but no usable semantic label in the binary metadata. Several can be inferred from handlers (for example NPC key, quest id, weapon/gem item keys), but the exact original member names are UNVERIFIED.
* The exact intended meanings of reward-failure reasons 8 and 9 at every boundary are not named in the binary; the branch logic is verified in `sub_16780`, but the enum names are UNVERIFIED.
* The server's command-7 reassembler was not found in the application handler path. Outbound fragmentation is fully verified; inbound command 7 has no handler and the trusted receive handler rejects frames over 4000. A compatible client should therefore send ordinary commands only as single frames no larger than 4000 bytes.
* Whether management-port source-IP restrictions are imposed by an external firewall or deployment policy is UNVERIFIED; the binary itself has none.
* Ping timeout removes the channel from the manager and optionally closes the socket, but does not directly enqueue `AchievementClusterDisconnectedEvent`. Any indirect cleanup dependent on `Channel_Close` ordering should be reproduced exactly; no extra unload event was verified.
* The event parser does not check the packet `clusterId` against the authenticated channel. This is verified absence of a check, not an assumption about intended security policy.

## 10. Reconstruction checklist

* [ ] Create ports 1 and 2 from config offsets `+0x34` and `+0x38`; install the two session-handler vtables.
* [ ] Implement the common `u16 length/u16 command` packet engine and all field codes, especially UTF-16 strings and two-level repeats.
* [ ] Implement the four game request handlers and three management request handlers with exact formats.
* [ ] Load and sort `achievementd-iplist.xml`; authenticate game hello by exact remote-IP/cluster-id pair.
* [ ] Implement channel replacement, normal close cleanup, and the 3000 ms ping-timeout scan.
* [ ] Implement command 5's fixed `qqqqhh` header and all descriptor records/field types.
* [ ] Implement command 6's two repeat blocks and per-entry event construction.
* [ ] Post accepted events to the event manager and achievement log with correct refcounts.
* [ ] Implement server notifications 9/10/11 and fragmented command-7 full/incremental PC updates.
* [ ] Preserve hello/ping/check result codes and the exact log formats/line numbers.
* [ ] Replace `0D850..0E580` with standard C++ containers.
* [ ] Keep all unresolved field labels marked UNVERIFIED rather than inventing names.
