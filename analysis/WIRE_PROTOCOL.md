# AchievementDaemon wire protocol

This document specifies the two TCP protocols implemented by `AchievementDaemon.exe` 0.0.210.567. It is derived from the binary and is intended to be sufficient to implement a compatible client or server. All integers are little-endian. Items marked **UNVERIFIED** are not determined by the binary evidence.

## 1. Transport, framing, and field encoding

### 1.1 Ports

| Port | Config key | Protocol |
|---:|---|---|
| 22200 | `internal-port` | `achievement-game` |
| 32200 | `manage-port` | `achievement-manage` |

The values are configuration-driven; 22200/32200 are the live installation values.

### 1.2 Normal packet frame

```text
offset  size  field
0       2     totalLength, including this u16
2       2     command
4       ...   fields
```

* Minimum meaningful application packet: 4 bytes.
* The trusted receive path accepts total lengths 2..4000.
* The application dispatchers reject total lengths 2 and 3.
* No alignment or padding is inserted.
* No TLS, encryption, checksum, sequence number, or session token is used by this protocol.

Useful exact sizes: game hello 14 bytes, game ping 14 bytes, management hello 8 bytes, management ping 20 bytes, command-5 event header 40 bytes before event-specific fields, and command-6 batch 50 bytes before list entries.

### 1.3 Field format language

A handler's ASCII format string describes fields after the frame header. The first `h` in a handler format consumes the command word.

| Code | Wire type | Bytes |
|---|---|---:|
| `c`, `Q` | u8 | 1 |
| `h`, `E`, `U`, `C`, `u` | u16 | 2 |
| `i`, `d` | u32 | 4 |
| `f` | float32 | 4 |
| `q` | u64 | 8 |
| `o` | raw 16 bytes | 16 |
| `s` | u16 UTF-16 code-unit count, then UTF-16LE data | `2 + 2*count` |
| `b`, `K` | u16 byte count, then raw bytes | `2 + count` |
| `P` | property: u8 type, u16 id, u16 length, bytes | `5 + length` |
| `C ... ;` | u16 count, then the enclosed format repeated count times | variable |

`C...;` blocks may be nested at most two levels. Strings do not include a terminating NUL. Event descriptor type 1 is copied as signed i16, but its wire representation is the same two bytes as `h`.

For descriptor-driven event strings, the daemon copies the UTF-16 text into an internal buffer while escaping `,` as `#` and `#` as `##` for log safety. The wire string itself is not escaped.

### 1.4 Command-7 fragmented update frame

PC-state updates use a special frame:

```text
u16 frameLength       // includes the 8-byte header below
u16 7
u32 fragmentMeta
payload...
```

* First or only fragment: `fragmentMeta` is the total number of payload bytes across all fragments.
* Later fragments: `fragmentMeta` is zero.
* Reassemble by appending payloads until the accumulated payload length equals the first fragment's `fragmentMeta`.
* Each frame is at most 4000 bytes.
* The logical update format begins `hi...`; those first two logical fields are the fragment header's `command=7` and `totalPayloadBytes`.

There is no inbound command-7 handler. Clients should send normal requests as single frames of at most 4000 bytes. Inbound fragmentation beyond that is **UNVERIFIED** and was not found in the application receive path.

## 2. Connection state machines

### 2.1 Game channel

```text
CONNECTED -> send command 1 hello
          -> receive command 2 + clusterId: AUTHENTICATED
          -> receive command 3 + reason:    REJECTED
AUTHENTICATED -> commands 3, 5, 6 allowed
              -> asynchronous commands 7, 9, 10, 11 allowed from server
              -> TCP close: DISCONNECTED
```

Before a channel is bound, only command 1 is accepted. Any other command is logged and ignored without a reply.

### 2.2 Management channel

```text
CONNECTED -> send command 1 hello
          -> receive command 2:        AUTHENTICATED
          -> receive command 3+reason: REJECTED
AUTHENTICATED -> commands 3 and 5 allowed
              -> asynchronous command 7 allowed from server
```

Before a manager channel is bound, only command 1 is accepted. The daemon retains only one manager session; a new successful hello replaces and closes the old one.

## 3. `achievement-game` protocol

### 3.1 Client-to-server command table

| Command | Format | Handler RVA | Meaning | Reply |
|---:|---|---:|---|---|
| 1 | `hiih` | 0C160 | Hello: `i packetVersion`, `i eventVersion`, `h clusterId` | Command 2 on success, command 3 on failure |
| 4 | `hqh` | 0C590 | Ping: `q count`, `h clusterId` | Command 5 echo |
| 6 | `hqqqqhh` + event descriptor fields | 0CD70 | One achievement event | No direct reply |
| 7 | `hqqqqhChh;Chh;` | 0C6C0 | Batched client register increments and achievement completions | No direct reply |
| 2, 4, 7..11 | — | none | Not accepted from clients | `invalid command`, no reply |

### 3.2 Hello

Request:

```text
"hiih"
i packetVersion   // must be 9
i eventVersion    // must be 24
h clusterId       // u16
```

Success reply:

```text
"hh"
h 2
h clusterId
```

Failure reply:

```text
"hh"
h 3
h reason
```

| Reason | Meaning |
|---:|---|
| 2 | Decomposition failed, channel allocation failed, or channel registration failed |
| 3 | `packetVersion != 9` or `eventVersion != 24` |
| 4 | Remote IP/cluster-id pair is not allowed |

Authentication is an exact match between the TCP peer's IPv4 address and `(ip, cluster-id)` in `achievementd-iplist.xml`. No password or token is transmitted. A new hello for an already registered cluster id replaces the old channel and closes the old session.

### 3.3 Ping

Request and reply:

```text
"hqh"
h command        // request 3, reply 5
q count
h clusterId
```

The reply echoes both fields exactly. The server does not check that the packet's cluster id equals the bound channel id. A valid ping refreshes the bound channel's idle timestamp.

The server checks idle channels every 3000 ms. With configured timeout `T` milliseconds, a channel is timed out when:

```c
T < (GetTickCount64() - daemonBaseTick) - lastPingTick
```

The comparison is strict: elapsed time must be greater than `T`. The live `T` is 30000. Up to 100 channels are examined per timer tick. Timed-out channels are removed from the manager; the socket is closed only if `disconnect-when-ping-timeout` is enabled.

### 3.4 Command 6: one achievement event

Fixed header:

```text
"hqqqqhh"
h command        // 5
q time           // Unix time64 seconds
q tid            // opaque client token retained by the daemon in Pc
q pcdbid         // persistent character DB id
q hint           // sparse-map hint; zero is accepted
h eventId
h clusterId
```

`tid` and `hint` behavior:

* On `EVENT_PCLOGIN`, the daemon creates the `Pc` and retains the supplied `tid`.
* Later events for that `Pc` must repeat the same `tid`; the event thread rejects normal events when `Pc.tid != event.tid`.
* The daemon assigns a sparse-map `hint` after loading the PC and returns it in command-7 updates. Echoing the correct hint enables the fast lookup path; zero or a stale hint falls back to the map lookup.
* The event header's `clusterId` is stored and logged but is not checked against the authenticated session by the parser.

After the fixed header, event-specific fields are parsed in the order below. There is no padding.

#### Event catalog

| Event id | Name | Event-specific format | Fields in order |
|---:|---|---|---|
| 03E9 | `EVENT_KILLBOSSNPC` | `qqqcccqccqccqccqccqccqccq` | `pc_first_attacker_dbid:q`, `pc_last_attacker_dbid:q`, `level:q`, `party_type:c`, `party_member_count:c`, `pc1_pcdbid:c`, `pc1_level:q`, `pc1_job:c`, `pc2_pcdbid:c`, `pc2_level:q`, `pc2_job:c`, `pc3_pcdbid:c`, `pc3_level:q`, `pc3_job:c`, `pc4_pcdbid:c`, `pc4_level:q`, `pc4_job:c`, `pc5_pcdbid:c`, `pc5_level:q`, `pc5_job:c`, `pc6_pcdbid:c`, `pc6_level:q`, `pc6_job:c`, `npc_combat_sec:c`, `?1:q` |
| 03EA | `EVENT_KILLNPC` | `q` | `?1:q` (NPC key, handler-inferred) |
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
| 0709 | `EVENT_PCLOGIN` | `hhhccccccccqccs` | `worldId:h`, `level:h`, `mastery_level:h`, `faction:c`, `faction2:c`, `inventory:c`, `depot:c`, `wardrobe:c`, `race:c`, `sex:c`, `job:c`, `pcid:q`, `duel_solo_grade:c`, `duel_team_grade:c`, `pcname:s` |
| 070A | `EVENT_PCLOGOUT` | `hs` | `worldId:h`, `pcname:s` |
| 070B | `EVENT_CLUSTERCONNECTED` | `h` | `dummy:h`; normally server-internal |
| 070C | `EVENT_CLUSTERDISCONNECTED` | `hh` | `disconnected_all:h`, `thread_id:h`; normally server-internal |
| 070D | `EVENT_DAEMONSTART` | `h` | `dummy:h`; internal |
| 070E | `EVENT_DAEMONSTOP` | `h` | `dummy:h`; internal |
| 070F | `EVENT_PCISLOGINED` | `h` | `logined:h`; internal |
| 076D | `EVENT_DEBUGCOMMANDADDREGISTER` | `hq` | `register_id:h`, `register_value:q` |
| 076E | `EVENT_DEBUGCOMMANDSETREGISTER` | `hq` | `register_id:h`, `register_value:q` |
| 076F | `EVENT_DEBUGCOMMANDDELETEACHIEVEMENT` | `h` | `achievement_id:h` |
| 0770 | `EVENT_DEBUGCOMMANDDELETEALL` | `h` | `dummy:h` |

`?N` means the field's type and position are verified, but the binary stores no usable semantic label. The original member name is **UNVERIFIED**. Quest-id, NPC-key, pcname, and weapon/gem-key descriptions are handler-inferred where noted.

Event acceptance:

* Defined ids in the table are accepted up to `0x0770`.
* Undefined ids fail event creation.
* Normal events require an already-loaded `Pc`; `EVENT_PCLOGIN` is the exception that creates it.
* Parse or post failure produces no protocol error packet; it is log-only.

### 3.5 Command 7: batched client requests

```text
"hqqqqhChh;Chh;"
h command
q time
q tid
q pcdbid
q hint
h clusterId
C incrementCount
    h registerId
    h registerValue        // repeated incrementCount times
C completionCount
    h achievementId
    h achievementStep      // repeated completionCount times
```

Processing order is all increments first, then all completions. Each entry creates the same event object as command-5 event `0x03F5` or `0x03F6` and is posted independently. There is no direct reply.

`registerValue` is a signed i16 amount. The target register must exist and have its `increment-from-client` flag enabled. Completion requires the target achievement/step to exist and have its `complete-from-client` flag enabled.

### 3.6 Server-to-client command table

| Command | Format | Meaning |
|---:|---|---|
| 2 | `hh` | Hello success: `{2, clusterId}` |
| 3 | `hh` | Hello failure: `{3, reason}` |
| 5 | `hqh` | Ping echo: `{5, count, clusterId}` |
| 7 | fragmented `hiqqqihcChq;Chhq;Chhiq;` | Full or incremental PC-state update |
| 9 | `hEqqhhh` | Step-reward failure |
| 10 | `hsqqqhhhc` | Achievement completion/step update |
| 11 | `hsqqqhhhqq` | Register-version reset notification |

### 3.7 Command 7: PC-state update

Reassembled logical format:

```text
"hiqqqihcChq;Chhq;Chhiq;"
h command              // 7
i totalPayloadBytes    // first fragment's metadata
q tid
q pcdbid
q hint
i score
h clusterId
c updateKind           // 0 = full snapshot, 1 = incremental
C registerCount
    h registerId
    q value
C completedCount
    h achievementId
    h achievementStep
    q completedTime     // Unix time64 seconds
C rewardCount
    h achievementId
    h rewardStep
    i netError
    q escrowId
```

Fragment construction:

1. Begin a frame with `frameLength`, command 7, and a placeholder `u32`.
2. Put `totalPayloadBytes` in the first fragment's metadata when finalized.
3. Put zero in every later fragment's metadata.
4. Fill frames with body bytes in the order above.
5. Set each `frameLength` to its actual byte length, including the 8-byte fragment header.

The body begins with `tid`; the logical `h` and `i` at the start of the format are already represented by the fragment header. `totalPayloadBytes` counts only body bytes, not the 8-byte fragment headers.

A full update includes every register marked dirty, every completed record, and every pending reward. An incremental update includes only changed register/completion records plus pending rewards. Reward entries are cleared after being sent.

### 3.8 Command 9: reward failure

```text
"hEqqhhh"
h command              // 9
E reason               // u16
q pcdbid
q pcid
q escrowId
h achievementId
h rewardStep
h job
```

Reason values observed:

| Reason | Meaning |
|---:|---|
| 5 | Invalid state or prerequisite |
| 6 | Achievement/step record not found |
| 7 | Reward already taken |
| 8 | Requested step is not beyond current completion/reward state |
| 9 | Completion/register prerequisite not satisfied |

The exact boundary names for 8 and 9 are **UNVERIFIED**; the branch logic is recovered.

### 3.9 Command 10: achievement update

```text
"hsqqqhhhc"
h command              // 10
s pcname               // UTF-16LE
q pcdbid
q pcid
q tid
h achievementId
h oldStep              // 0 when newly added
h newStep
c terminalStep         // 1 if no record exists for (achievementId, newStep+1)
```

### 3.10 Command 11: register-version reset

```text
"hsqqqhhhqq"
h command              // 11
s pcname
q pcdbid
q pcid
q tid
h registerId
h newVersion
h oldVersion
q oldValue
q newValue            // sent as zero by the reset path
```

This is emitted when a loaded register's persisted version differs from the current data-table version.

## 4. `achievement-manage` protocol

### 4.1 Commands

| Command | Direction | Format | Meaning | Reply |
|---:|---|---|---|---|
| 1 | C→S | `hi` | Hello: `i version` must be 4 | Command 2 success or command 3 failure |
| 2 | S→C | `h` | Hello success `{2}` | — |
| 3 | C→S / S→C | `hqq` / `hh` | Ping request / hello failure | Ping reply command 5 |
| 5 | C→S / S→C | `hqq` / `hqqc` | PC-login check / check result | — |
| 7 | S→C | `hqqc` | Check result `{7, pcdbid, tid, result}` | — |
| 4, 6 | — | — | No handler | — |

Management hello failure reasons:

| Reason | Meaning |
|---:|---|
| 2 | Decomposition failed or manager channel allocation failed |
| 3 | Version mismatch |

There is no management password or source-IP validation in the binary.

### 4.2 Ping

```text
request:  "hqq" {3, field1, field2}
response: "hqq" {5, field1, field2}
```

Both u64 values are echoed unchanged.

### 4.3 PC-login check

Request:

```text
"hqq"
h command              // 5
q pcdbid
q tid
```

Response:

```text
"hqqc"
h command              // 7
q pcdbid
q tid
c result               // 1 if pcdbid is currently loaded, otherwise 0
```

The lookup uses only `pcdbid`; `tid` is echoed for correlation. The response is sent to the daemon's current manager session.

## 5. `achievementd-iplist.xml`

Location: under the configured root path, file name `achievementd-iplist.xml`.

```xml
<?xml version='1.0' encoding='UTF-8'?>
<cluster-list>
  <cluster ip='127.0.0.1' cluster-id='7801'/>
  <cluster ip='127.0.0.1' cluster-id='17801'/>
  <cluster ip='127.0.0.1' cluster-id='17802'/>
</cluster-list>
```

* Root: `cluster-list`.
* Child: `cluster`.
* Attributes: `ip`, `cluster-id`.
* `ip` is parsed with `inet_addr`.
* `cluster-id` is parsed as an integer and stored as u16.
* XmlReader interface version must be `"13"`.

Built-in default content used when the file is missing:

```xml
<?xml version='1.0' encoding='UTF-8'?>
<cluster-list>
	<cluster ip='70.1.2.117' cluster-id='1'/>
	<cluster ip='70.1.2.117' cluster-id='10001'/>
</cluster-list>
```

## 6. Minimal client sequences

### 6.1 Game login and first event

1. Connect to port 22200.
2. Send command 1, `"hiih"`, version 9, event version 24, cluster id.
3. Receive command 2 `{2, clusterId}`.
4. Send command 3 ping periodically, before the configured timeout.
5. Send `EVENT_PCLOGIN` as command 5 with a chosen `tid`, `pcdbid`, `hint=0`, and login fields.
6. Receive command-7 full update. Record its `tid` and `hint`.
7. Use those values in subsequent event headers.

### 6.2 Batch increment/complete

Send command 6 with a shared event header and two repeat blocks. Keep the total frame at or below 4000 bytes; split large logical batches into multiple command-6 packets.

### 6.3 Management login/check

1. Connect to port 32200.
2. Send command 1, `"hi"`, version 4.
3. Receive command 2.
4. Send command 5, `"hqq"`, `pcdbid`, `tid`.
5. Receive command 7, `"hqqc"`, with the loaded result.

## 7. Error behavior and compatibility notes

* Invalid command, invalid size, unauthenticated command, and event parse failures generally produce logs but no error packet.
* Hello is the only request with a structured failure reply.
* Command 5 and command 6 events are asynchronous; a client must not assume an immediate acknowledgement.
* Command 7, 9, 10, and 11 may arrive after any event that changes PC state.
* Debug event ids `0x076D..0x0770` travel on the game port inside command 5 and require the same IP/cluster authentication as ordinary game events. They are not management-port commands.
* The binary does not validate an event header's `clusterId` against the authenticated channel.
* No evidence of inbound command-7 fragmentation was found. Treat inbound fragmented updates as a server-to-client feature only unless further evidence is obtained.
