# IMPL events — reconstruction notes

Status: **implementation complete; single-translation-unit compile checks passed with MSVC 14.44 x64**.

Scope: achievement events, descriptor parser, intrusive FIFO, routing/worker pool, all event handlers, and per-character `Pc` state.

## 1. Source-of-truth inputs

- `AGENT_BRIEF.md`
- `REPORT_event_parse.md`
- `REPORT_event_process.md`
- `REPORT_data.md`
- `WIRE_PROTOCOL.md` §§3.4–3.10
- named decompilation: `ParseAchievementEvent.cpp.c`, `Pc.cpp.c`, `ProcessAchievementEvent.cpp.c`, `AchievementEventManager.cpp.c`, `AchievementSessionHandler.cpp.c`, `ProcessAchievementItemEvent.cpp.c`

All RVAs in these notes refer to `AchievementDaemon.unpacked.exe`.

## 2. Files written

Under `AchievementDaemon/src/Achievement/`:

- `AchievementEvent.h/.cpp` — 0x68-byte base event, reference counting, string ownership, descriptor types.
- `AchievementEvents.h/.cpp` — all 50 RTTI event class names and recovered object sizes.
- `ParseAchievementEvent.h/.cpp` — command-5 parser, descriptor initialization, event factory, string unescaping.
- `AchievementEventList.h/.cpp` — intrusive reference-counted FIFO and splicing.
- `AchievementEventManager.h/.cpp` — routing map, workers, sparse/dense PC maps, 100 ms update wheel, DB flush.
- `ProcessAchievementEvent.h/.cpp` — dispatch and all non-item handlers.
- `ProcessAchievementItemEvent.cpp` — all eight item handlers.
- `Pc.h/.cpp` — 0x118-byte PC state, register/completion/reward logic, dirty collection, commands 7/9/10.

No `DataManager`, `AchievementDB`, logging, packet, channel, or audit-log implementation files were created.

## 3. Event-id table

`Size` is the recovered object size. Payload offsets are relative to the event object; payload begins at `+0x68`.

| id | class | size | payload summary / handler |
|---:|---|---:|---|
| 1001 | `AchievementKillBossNpcEvent` | 0xF0 | NPC key, first/last attacker, level, party type/count, six member DB-id/level/job triples, combat seconds; boss-NPC indexed rules |
| 1002 | `AchievementKillNpcEvent` | 0x70 | NPC key; NPC table + kill-NPC indexed rules |
| 1003 | `AchievementKillPcEvent` | 0x90 | faction/level/skill/killed PC attributes/zone; subtype-3 matching rules |
| 1004 | `AchievementEquipItemEvent` | 0x188 | 36 equipment keys; subtype-4 brand/equip/level and subtype-5 item masks |
| 1005 | `AchievementUseGroceryEvent` | 0x70 | item key; subtype 6/7 indexed rules and subtype-8 brand mask |
| 1006 | `AchievementExpandInventoryEvent` | 0x70 | inventory/depot/wardrobe bytes; sets subtype 47/49/48 |
| 1007 | `AchievementQuestAcquireEvent` | 0x70 | quest id; no-op |
| 1008 | `AchievementQuestProgressEvent` | 0x70 | quest id + mission step; no-op |
| 1009 | `AchievementQuestCompleteEvent` | 0x70 | quest id; subtype 15/16/17 rules |
| 1010 | `AchievementQuestDisposeEvent` | 0x70 | quest id; no-op |
| 1011 | `AchievementUseSkillToNpcEvent` | 0x90 | skill/target/effect attributes/critical/dead; subtype 10/14 rules |
| 1012 | `AchievementDefendNpcSkillEvent` | 0xD0 | caster NPC, NPC skill, result, ten skill keys; subtype 11 rules |
| 1013 | `AchievementIncrementRegisterFromClientEvent` | 0x70* | register id + signed i16 delta; internal command-6 creator |
| 1014 | `AchievementCompleteRequestFromClientEvent` | 0x70* | achievement id + step; internal command-6 creator |
| 1015 | `AchievementPcLevelUpEvent` | 0x70 | faction bytes, level, mastery; sets subtype 50/51 |
| 1016 | `AchievementPcExhaustionEvent` | 0x70 | dummy byte; adds every subtype-12 rule |
| 1017 | `AchievementPcDeadEvent` | 0x70 | timeout/restoration bytes; subtype-13 rules |
| 1019 | `AchievementExchangeFactionScoreEvent` | 0x88 | NPC key, score/reputation/level transition; subtype-21 rules |
| 1020 | `AchievementDetachPostAttachmentEvent` | 0xF8 | ten item keys/counts, delivery reason, money, hint; subtype 43–46 |
| 1021 | `AchievementTeleportEvent` | 0x70 | teleport key; subtype-22 rules |
| 1022 | `AchievementManipulateEnv2Event` | 0x78 | env2 key/state; indexed subtype-20 rules |
| 1023 | `AchievementDuelResultEvent` | 0x70 | type/result/solo/team grades; subtype 18/19 |
| 1024 | `AchievementHelpRestorationEvent` | 0x78 | target PC DB-id + zone; subtype-23 rules, self-help ignored |
| 1025 | `AchievementHelpResurrectEvent` | 0x78 | target PC DB-id + zone; subtype-24 rules, self-help ignored |
| 1026 | `AchievementGetContributionScoreEvent` | 0x78 | NPC key + score; indexed subtype 25/26 |
| 1027 | `AchievementGiveFactionScoreToRefinerEvent` | 0x78 | env2 + score; indexed subtype-27 |
| 1028 | `AchievementPartyBattleResultEvent` | 0x70 | type/result; first matching subtype 53/54 |
| 1029 | `AchievementDuelBotChallengeAttractionResultEvent` | 0x70 | finished floor; sets all subtype-28 rules |
| 1030 | `AchievementGetFieldPlayPointEvent` | 0x70 | play point; adds to all subtype-29 rules |
| 1031 | `AchievementSkillTraningSubjectCompleteEvent` | 0x70 | subject id; indexed subtype-55 bit mask |
| 1100 | `AchievementGrowthItemEvent` | 0x98 | before/after/feed/BM item keys, exp, money; subtype-30 rules |
| 1101 | `AchievementAwakeningItemEvent` | 0x98 | before/after/feed/BM keys, result, money; subtype-38 rules |
| 1102 | `AchievementAttachEquipGemPieceEvent` | 0x80 | primary/secondary keys, ability, revealed/potential; subtype-31 rules |
| 1103 | `AchievementDecomposeItemEvent` | 0xD8 | ten result keys/counts + decomposed key; subtype 32–35 |
| 1104 | `AchievementAttachGemToWeaponEvent` | 0x78 | weapon/gem keys; subtype 36/37 |
| 1105 | `AchievementTransformItemEvent` | 0xE0 | ten result keys/counts, recipe key, result; subtype 39/40 |
| 1106 | `AchievementZeroDurabilityEvent` | 0x70 | item key; subtype-41 rules |
| 1107 | `AchievementRepairItemEvent` | 0x78 | item key + old/new durability; subtype-42 rules |
| 1108 | `AchievementCompleteTakeRewardEvent` | 0x80 | escrow id, achievement id/step/job, net error; reward validation |
| 1801 | `AchievementPcLoginEvent` | 0x98 | world/level/mastery/factions/sizes/demographics/pcid/duel grades/name; PC load/relogin |
| 1802 | `AchievementPcLogoutEvent` | 0x80 | world id + name; flush without update, unload |
| 1803 | `AchievementClusterConnectedEvent` | 0x70* | dummy; no-op/audit only |
| 1804 | `AchievementClusterDisconnectedEvent` | 0x70 | disconnected-all + worker id; unload cluster/all |
| 1805 | `AchievementDaemonStartEvent` | 0x70* | dummy; no-op/audit only |
| 1806 | `AchievementDaemonStopEvent` | 0x70* | dummy; no-op/audit only |
| 1807 | `AchievementPcIsLoginedEvent` | 0x70* | logined byte; no-op/audit only |
| 1901 | `AchievementDebugCommandAddRegisterEvent` | 0x78 | register id + i64 value; add |
| 1902 | `AchievementDebugCommandSetRegisterEvent` | 0x78 | register id + i64 value; set |
| 1903 | `AchievementDebugCommandDeleteAchievementEvent` | 0x70 | achievement id; delete one |
| 1904 | `AchievementDebugCommandDeleteAllEvent` | 0x70 | dummy; delete all |

`*` Internal creators were not present in `sub_127F0`; 0x70 is the inferred minimum aligned size. `AchievementClusterDisconnectedEvent` is confirmed at 0x70 by manager allocations.

## 4. Wire and object layouts

### 4.1 Command 5 event frame

```text
u16 length including itself
u16 command = 5
i64 time
i64 tid
i64 pcdbid
i64 hint
u16 eventId
i16 clusterId
... descriptor fields, no padding ...
```

The fixed header is 40 bytes total; descriptor payload starts at absolute offset `0x28`.

Descriptor field types: `0=u8`, `1=u16`, `2=u32`, `3=u64`, `4=16 raw bytes`, `5=u16 character count + UTF-16LE`.

String decoding allocates `(2*n+1)` wchar slots and rewrites `,`→`#`, `#`→`##`.

### 4.2 `AchievementEvent`

Base size `0x68`: vptr `+0x00`, tag/ref `+0x08/+0x0c`, history `+0x10`, time/tid/pcdbid/hint `+0x18/+0x20/+0x28/+0x30`, id/cluster `+0x38/+0x3a`, descriptor `+0x40`, intrusive node 0 `+0x48/+0x50`, event-list node 1 `+0x58/+0x60`.

The original five-slot RTTI dispatch is represented by normal C++ virtual destruction plus `Process`; all concrete class names and sizes are retained.

### 4.3 `AchievementEventList`

Header size `0x20`: head `+0x00`, tail `+0x08`, u32 count `+0x10`, node index `+0x14`, node byte offset `+0x18`. Achievement events use index 1/offset `0x58`. Push AddRefs; pop transfers the list reference; clear/splice preserve ownership.

### 4.4 `Pc`

Size `0x118`: identity `+0x38/+0x40/+0x48`, owner `+0x50`, hint `+0x58`, dense index `+0x60`, register vector `+0x68`, completed vector `+0x88`, reward vector `+0xa8`, score `+0xc8`, cluster `+0xcc`, dirty bytes `+0xce..d0`, name[33] `+0xd2`, race/sex/job `+0x114..116`.

The original vectors have 32-byte spacing; the reconstruction keeps explicit 8-byte padding after each 24-byte MSVC vector.

Entries:

- `RegisterEntry` 0x18: definition, i64 value, u16 id/version, dirty, client-visible.
- `CompletedEntry` 0x18: definition, completed time, u16 id/step, dirty.
- `RewardEntry` 0x20: definition, escrow id, u16 id/reward-step, u32 net-error, dirty. **There is no stored job field**; `+0x14` is `netError`.

## 5. Handler semantics

- Register add clamps an inserted delta to `maxValue` and `[0,maxValue]`; set is unclamped; OR is bitwise.
- New register entries are insert-dirty only for persistent/client-visible definitions. Updates become update-dirty only on a real change and when not already insert-dirty.
- Completion rejects non-advancing steps, evaluates up to five register refs with operators `1=>=`, `2=<=`, `3=mask`, updates score, clears flagged registers, and sends command 10.
- Reward result codes: `0` accept; `5` invalid state/missing previous record; `7` deprecated/client-only record; `8` requested step not beyond reward state; `9` requested step beyond completed state. Missing achievement data is command-9 reason `6`.
- Manager routing is least pending-login count, not hashing. Repeated login events increment the route count; unload decrements it and erases at zero.
- Worker sparse hint is `(sparseIndex << 16) | workerId`; stale/zero hints fall back to the local map.
- **Named decompilation corrects the summary report:** the 100 ms timer wheel does not unload PCs at `update-cycle`. It flushes dirty state with `sendUpdate=true`, then re-arms the same PC. Logout/cluster disconnect/shutdown unload.
- Login sends the loaded full snapshot first, then applies level/mastery, inventory/depot/wardrobe, and duel-grade registers.
- All subtype and keyed-map rule filters from `REPORT_event_process.md` §4.4 are implemented, including boss party filters, equipment masks, quest tendency rules, skill effect bits, delivery reason 10 wildcard, item gem-kind checks, and first-match party-battle rules.

## 6. Server notifications

### Command 7 — fragmented PC state

Logical format remains:

```text
"hiqqqihcChq;Chhq;Chhiq;"
```

Fragment header is `[u16 frameLength][u16 7][u32 fragmentMeta]`; body is:

```text
q tid, q pcdbid, q hint, i score, h clusterId, c updateKind,
C {h registerId, q value},
C {h achievementId, h step, q completedTime},
C {h achievementId, h rewardStep, i netError, q escrowId}
```

`updateKind=0` full, `1` incremental. Full sends all client-visible registers, all completed rows, all pending rewards. Incremental sends collected changes only. Reward escrow/error fields are cleared after composition.

### Command 9 — reward failure

Named assembly at `sub_17030` resolves the report conflict:

```text
"hEqqhhh"
h 9, E reason, q escrowId, q pcdbid, h achievementId, h rewardStep, h job
```

### Command 10 — achievement update

```text
"hsqqqhhhc"
h 10, s pcname, q pcdbid, q pcid, q tid,
h achievementId, h oldStep, h newStep, c hasNextStep
```

### Command 11 — DB register-version reset

Implemented by the AchievementDB subsystem, not `Pc.cpp`. Assembly confirms:

```text
"hsqqqhhhqq"
h 11, s pcname, q pcdbid, q pcid, q tid,
h registerId, h oldVersion, h newVersion, q oldValue, q newValue(0)
```

## 7. Externs needed for integration

Declared in `Pc.h`; no definitions are supplied here:

- `LogWrite(level, file, line, fmt, ...)`.
- `DM_FindAchievement`, `DM_FindRegister`, `DM_FindItem`, `DM_FindNpc`, `DM_FindQuest`.
- `DM_Rules(subtype, count)` and `DM_IndexedRules(mapId, key, count)`.
- `DM_SkillDerivedMatches(skillKey, registerId)`.
- `AchievementDB_LoadRegisters`, `AchievementDB_LoadCompleted`.
- `AchievementDB_InsertRegisters`, `AchievementDB_UpdateRegisters`.
- `AchievementDB_InsertCompleted`, `AchievementDB_UpdateCompleted`.
- `AchievementDB_UpdateTakeStepReward`.
- `AchievementDB_DeleteCompleted`, `AchievementDB_DeleteCompletedAll`, `AchievementDB_DeleteRegistersAll`.
- `AchievementGameChannel_SendFmt(u16 clusterId, fmt, ...)` and the raw command-7 fragment adapter `AchievementGameChannel_SendRawPacket`.
- `gAchievementLogRegisterChange`.
- Manager compatibility wrappers: `AchievementEventManager_PostEvent`, `AchievementEventManager_ContainsPc`, `AchievementEventManager_QueueClusterDisconnect`, `AchievementEventManager_QueueUnloadAll`, and `g_daemonEventManager`.

The DataManager agent must either implement these wrappers or provide adapters. `RuleMapId` documents the original DataManager map offsets.

## 8. Build verification

Each `.cpp` was compiled independently, x64, with MSVC 14.44.35207:

```text
cl /nologo /std:c++17 /O2 /MT /EHsc /c <single-file> /FoNUL
```

No produced binary was executed. No port or database was opened.

## 9. UNVERIFIED / integration questions

1. DataManager wrapper implementations and exact table-key packing remain the DataManager agent’s responsibility. `AchievementDef::registerRef` is represented as numeric u64 keys because `Pc_CompleteAchievement` compares their low u16 and passes them directly to register-table lookup; `REPORT_data.md` calls the XML source columns strings.
2. Internal-event object sizes marked `*` are inferred as 0x70; only cluster-disconnect is directly confirmed by manager allocation assembly.
3. Audit-log posting is not wired: `AchievementEventManager_QueueClusterDisconnect/QueueUnloadAll` queue worker events but do not post the same events to `AchievementLog`. The audit-log owner must add that extern/hook.
4. Command-6 session code must use `CreateAchievementEvent(1013/1014)` and fill common/payload fields directly; those ids are intentionally rejected by the command-5 parser. The current session draft writes `registerValue` at `+0x68` and `registerId` at `+0x6a` (and swaps achievement step/id), which is opposite the descriptor/handler layout and needs correction by the session owner.
5. Framework allocation counters, ref-history hooks, and the original five-slot event vtables are not reproduced; clean C++ virtual dispatch and intrusive refcounting preserve behavior.
6. The manager uses `std::thread`/condition variables rather than BloodLib `Thread`; it preserves the 2×logical-processor default, least-count routing, and 100 ms loop.
7. Packet command-5 parsing rejects a declared length larger than the supplied buffer. The original trusted `PacketBuffer` bounds; this is a deliberate safety check.
8. Minimal `ItemDef`/`NpcDef`/`QuestDef` views cover only fields consumed by these handlers. The DataManager implementation must keep these offsets compatible or adapt the wrappers.
9. The current daemon draft allocates placeholder byte arrays for the log/manager/channel objects rather than constructing the reconstructed C++ classes; the integration owner must replace those placeholders and assign `g_daemonEventManager`.
