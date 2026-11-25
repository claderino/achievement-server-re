# REPORT event_process

## 1. Summary

* The daemon has one `AchievementLog` thread and N `AchievementEventThread` workers. `event-thread=0` means `2 * GetSystemInfo().dwNumberOfProcessors`; otherwise the configured positive count is used. Each worker gets `ceil(max-pc-count / N / 1000) * 1000` sparse slots (implemented as `(max/N + 999)/1000*1000`). [`0x083F0`; CPU count captured at `0x209B0`; allocation/start lines 0x1D5..0x1F1]
* There is **no hash function** assigning a PC to a worker. A first login (`event-id 0x709`) with no map entry is posted to the worker with the smallest global routing-map count. Later events look up `event+0x28` in a global `std::map` and use the worker id stored in that node. Each worker also has a local `map<pcdbid,Pc*>`, a sparse direct-index vector, and a dense vector. [`0x08AA0`, `0x07390`, `0x07740`]
* A PC hint is `(sparse_index << 16) | thread_id`; it is stored at `Pc+0x58`. `Pc+0x60` is the dense-vector index. Production logs confirm values such as `hint:0x30000` for thread 3. [`0x07390`; read-only sample `D:\log\AchievementDaemon\achievement-daemon(20260827-101830,19320)20260827-11.log`]
* Workers drain an intrusive event list, dispatch `event->vtable[4]`, then immediately collect/persist dirty state and send a command-7 incremental state packet. A `PcUpdateQueue` timer wheel (6000 buckets, 100 ms tick) expires PCs after `update-cycle`; expiry flushes without sending and unloads the PC. [`0x07220`, `0x07A90`, `0x07C60`, `0x27D70`, `0x27E50`, `0x27FF0`]
* Login creates/reuses a `Pc`, loads registers/completed rows, updates identity on relogin, applies level/mastery/size/duel-grade registers, and sends a full command-7 snapshot. Logout, cluster disconnect, timer expiry, and thread shutdown flush then unload. [`0x183E0`, `0x185C0`, `0x18620`, `0x07040`]
* Event handlers only mutate three in-memory structures: registers (`int64`), completed achievement steps, and claimed step-reward records. Register operations are add, set, or bitwise-or. Achievement completion validates up to five register conditions and notifies the game with command 10. The game performs the actual reward escrow and replies with `AchievementCompleteTakeRewardEvent`; the daemon validates and records the claimed reward or sends command 9 failure. [`0x15B20`, `0x15E40`, `0x160E0`, `0x169D0`, `0x16780`, `0x16E90`, `0x182E0`]
* Dirty state is persisted after every processed event and again before unload. Writes use `usp_InsertRegister`, `usp_UpdateRegister`, `usp_InsertCompleted`, `usp_UpdateCompleted`, and `usp_UpdateTakeStepReward`. Debug delete operations call their delete procedures immediately. [`0x07C60`, `0x03CD0`, `0x041F0`, `0x046F0`, `0x04C60`, `0x054E0`, `0x17D20`, `0x17EF0`]
* `AchievementLog` is a separate asynchronous raw-event audit log, not the normal diagnostic log. It writes CSV-like UTF-16/configured-codepage lines under `<log-path>\event\`, one file per process start and hour. [`0x09CD0`, `0x0A000`, `0x0A100`, `0x0A440`, `0x0A2A0`]

## 2. Functions

All addresses below are RVAs of `AchievementDaemon.unpacked.exe`.

### 2.1 Manager, worker, list, timer queue

| RVA | Inferred signature | Purpose |
|---|---|---|
| `067A0` | `void AchievementEventList_PushBack(AchievementEventList*, AchievementEvent*)` | AddRef and append an event's embedded node. Node address is `event + 0x48 + list_index*0x10`. |
| `068A0` | `void AchievementEventList_Clear(AchievementEventList*)` | Walk and Release every event, then reset head/tail/count. |
| `06A10` | `Thread* Thread_Construct(Thread*)` | Store `Thread` vtable. |
| `06A30` | `void Thread_Stop(Thread*)` | Clear running byte at `+0x28`. |
| `06A40` | `Thread* Thread_Delete(Thread*)` | Store base `Thread` vtable. |
| `06A50` | `void Thread_CloseHandle(HANDLE*)` | Close/null a Win32 handle. |
| `06A90` | `wchar_t* Thread_GetName()` | Return `L"achievement-event"`. |
| `06AA0` | `AchievementEventThread* AchievementEventThread_Construct(manager, tid, capacity)` | Build worker lists, local PC map/vectors, update queue, wake event. `sizeof=0x240`. |
| `06D70` | `AchievementEventThread* AchievementEventThread_Delete(this)` | Call full destructor. |
| `06D90` | `void Thread_Destroy(Thread*)` | Destroy base-thread list storage. |
| `06DF0` | `void AchievementEventThread_Destroy(this)` | Free vectors/map/list/event handle and restore base vtable. |
| `07040` | `void AchievementEventThread_Shutdown(this)` | Stop/wait thread, drain events, flush+unload every PC, clear maps. |
| `07220` | `void AchievementEventThread_Run(this)` | 100 ms loop: process events, pop one timer bucket, expire PCs, sleep remainder. |
| `07390` | `bool AchievementEventThread_LoadPc(this, Pc*)` | Replace same-id PC if present, allocate sparse slot, insert into local map/dense vector, arm update timer. |
| `07740` | `void AchievementEventThread_UnloadPc(this, Pc*)` | Remove from timer, sparse/dense/local map/global map, Release PC. |
| `079E0` | `Pc* AchievementEventManager_FindPc(manager, pcdbid, hint)` | Sparse fast path with hint validation, then global-map fallback. |
| `07A90` | `void AchievementEventThread_ProcessEvents(this)` | Splice pending list under lock, dispatch FIFO through vtable slot 4, Release events. |
| `07C60` | `void AchievementEventThread_FlushPc(this, Pc*, bool sendUpdate)` | Collect dirty rows, run five DB writes, restore dirty flags on failure, optionally send command-7 update. |
| `07E80` | `void AchievementEventThread_UnloadAll(this)` | Flush+unload all dense PCs. |
| `080C0` | `void AchievementEventThread_UnloadCluster(this, int16 clusterId)` | Flush+unload PCs whose `Pc+0xcc` matches. |
| `08360` | `AchievementEventManager* AchievementEventManager_Construct(this)` | Initialize manager CS and global PC map. `sizeof=0x60`. |
| `083F0` | `bool AchievementEventManager_StartThreads(manager, threadCount, maxPcCount)` | Default thread count, allocate arrays, create/start workers. |
| `085F0` | `void AchievementEventManager_StopThreads(manager)` | Shutdown/delete workers and free arrays. |
| `086F0` | `bool AchievementEventManager_QueueClusterDisconnect(manager, clusterId)` | Queue one `0x70c` event per worker and to the audit log. |
| `088D0` | `bool AchievementEventManager_QueueUnloadAll(manager)` | Queue `0x70c` with `disconnected_all=1` to every worker/log. |
| `08AA0` | `bool AchievementEventManager_PostEvent(manager, event)` | Find/create global routing entry, choose worker, append event, signal worker. |
| `08C90` | `bool AchievementEventManager_ContainsPc(manager, pcdbid)` | Locked global-map membership test. |
| `08D20` | `void AchievementEventManager_UnregisterPc(manager, Pc*)` | Decrement global routing refcount; erase node at zero; assert worker count. |
| `08EA0` | `size_t AchievementEventManager_ErasePcMapEntry(map, key*)` | STL-tree erase range/count helper. |
| `09030` | `void AchievementEventManager_ClearPcMap(map)` | Destroy all tree nodes and reset header. |
| `27C40` | `void TimerQueue_Destroy(TimerQueue*)` | Clear wheel/overflow and destroy CS. |
| `27D70` | `bool TimerQueue_Construct(queue, tickMs, buckets)` | Initialize wheel; `PcUpdateQueue` uses `(100,6000)`. |
| `27E50` | `void TimerQueue_Pop(queue, TimerNode* out)` | Advance one bucket, detach due list, promote due overflow timers. |
| `27FF0` | `bool TimerQueue_Add(queue, delayMs, Timer*)` | Put timer in `delay/tick` bucket or overflow heap. |
| `28110` | `bool TimerQueue_Remove(queue, Timer*)` | Remove a queued timer. |
| `28200` | `void TimerQueue_RemoveFromBucket(bucket, Timer*)` | Unlink timer from bucket and Release. |
| `28270` | `void TimerQueue_ClearBucket(bucket*)` | Pop/fire/Release all timers in one bucket. |
| `282E0` | `void TimerQueue_AddOverflow(queue, slot, Timer*)` | Insert into overflow min-heap. |
| `28400` | `void TimerQueue_ClearOverflow(queue)` | Release all overflow timers. |
| `28490` | `void Vector_Reserve8(vector*)` | Grow pointer-vector storage. |
| `28520` | `void Heap_Pop(first,last)` | STL pop-heap helper. |
| `28990` | `void Thread_RunBegin()` | Framework thread-entry bookkeeping. |
| `274A0` | `void Thread_RunEnd()` | Framework thread-exit bookkeeping. |

### 2.2 Event handlers

| RVA | Event / purpose |
|---|---|
| `182E0` | `AchievementCompleteTakeRewardEvent_Process`: validate reward claim, record it, or send command 9. |
| `183E0` | `AchievementPcLoginEvent_Process`: create/load or relogin PC, apply state, send full snapshot. |
| `185C0` | `AchievementPcLogoutEvent_Process`: matching-id flush without update, then unload. |
| `18610` | No-op handler shared by quest acquire/progress/dispose, cluster connected, daemon start/stop, PC-is-logined. |
| `18620` | `AchievementClusterDisconnectedEvent_Process`: unload cluster or all PCs. |
| `18640` | `AchievementKillBossNpcEvent_Process`. |
| `18900` | `AchievementKillNpcEvent_Process`. |
| `18A60` | `AchievementKillPcEvent_Process`. |
| `18B70` | `AchievementEquipItemEvent_Process`. |
| `19040` | `AchievementUseGroceryEvent_Process`. |
| `192F0` | `AchievementExpandInventoryEvent_Process`. |
| `19310` | `AchievementQuestCompleteEvent_Process`. |
| `19540` | `AchievementUseSkillToNpcEvent_Process`. |
| `197F0` | `AchievementDefendNpcSkillEvent_Process`. |
| `19B90` | `AchievementIncrementRegisterFromClientEvent_Process`. |
| `19C70` | `AchievementCompleteRequestFromClientEvent_Process`. |
| `19DC0` | `AchievementPcExhaustionEvent_Process`. |
| `19E20` | `AchievementPcDeadEvent_Process`. |
| `19EB0` | `AchievementPcLevelUpEvent_Process`. |
| `19ED0` | `AchievementManipulateEnv2Event_Process`. |
| `1A010` | `AchievementExchangeFactionScoreEvent_Process`. |
| `1A0A0` | `AchievementTeleportEvent_Process`. |
| `1A120` | `AchievementDetachPostAttachmentEvent_Process`. |
| `1A580` | `AchievementDebugCommandAddRegisterEvent_Process`. |
| `1A5D0` | `AchievementDebugCommandSetRegisterEvent_Process`. |
| `1A620` | `AchievementDebugCommandDeleteAchievementEvent_Process`. |
| `1A630` | `AchievementDebugCommandDeleteAllEvent_Process`. |
| `1A640` | `AchievementDuelResultEvent_Process`. |
| `1A6E0` | `AchievementHelpRestorationEvent_Process`. |
| `1A780` | `AchievementHelpResurrectEvent_Process`. |
| `1A820` | `AchievementGetContributionScoreEvent_Process`. |
| `1AA40` | `AchievementPartyBattleResultEvent_Process`. |
| `1AB20` | `AchievementGiveFactionScoreToRefinerEvent_Process`. |
| `1AC50` | `AchievementDuelBotChallengeAttractionResultEvent_Process`. |
| `1ACC0` | `AchievementGetFieldPlayPointEvent_Process`. |
| `1AD30` | `AchievementSkillTraningSubjectCompleteEvent_Process`. |
| `1AE50` | `AchievementGrowthItemEvent_Process`. |
| `1B030` | `AchievementAwakeningItemEvent_Process`. |
| `1B1B0` | `AchievementAttachEquipGemPieceEvent_Process`. |
| `1B340` | `AchievementDecomposeItemEvent_Process`. |
| `1B6D0` | `AchievementAttachGemToWeaponEvent_Process`. |
| `1B940` | `AchievementTransformItemEvent_Process`. |
| `1BD00` | `AchievementZeroDurabilityEvent_Process`. |
| `1BDF0` | `AchievementRepairItemEvent_Process`. |

### 2.3 PC, persistence, session and audit-log helpers

| RVA | Inferred signature | Purpose |
|---|---|---|
| `15620` | `uint64 Pc_GetDbId(Pc*)` | Return `Pc+0x40`. |
| `15630` | `void PacketComposer_ComposeFields(ctx, type, ...)` | Append fields to repeat composer. |
| `15660` | `Pc* Pc_Construct(Pc*, manager*)` | Initialize `Pc`; `sizeof=0x118`. |
| `15730` / `15750` | `Pc_Delete` / `Pc_Destroy` | Destroy vectors and restore Timer vtable. |
| `15850` | `bool Pc_LoadFromDb(Pc*, tid, pcdbid, pcid, name, race, sex, job, cluster)` | Store identity; load registers/completed; compute score. |
| `159B0` | `void Pc_Relogin(Pc*, tid, pcdbid, pcid, name, race, sex, job, cluster)` | Replace identity without DB reload; recompute score. |
| `15B20` | `void Pc_AddRegister(Pc*, RegisterRecord*, int64 delta)` | Clamp/add; dirty; evaluate linked achievements. |
| `15E40` | `void Pc_SetRegister(Pc*, RegisterRecord*, int64 value)` | Assign; dirty; evaluate linked achievements. |
| `160E0` | `void Pc_OrRegister(Pc*, RegisterRecord*, uint64 bits)` | Bitwise OR; dirty; evaluate linked achievements. |
| `163C0` | `void Pc_CollectRegisterChanges(Pc*, insertVec*, updateVec*)` | Split dirty register entries into insert/update. |
| `16540` | `void Pc_CollectAchievementChanges(Pc*, completedInsert*, completedUpdate*, rewardVec*)` | Split completed/reward dirty entries. |
| `16780` | `int16 Pc_CheckTakeStepReward(Pc*, AchievementRecord*, int16 step, uint8 job)` | Return reward-claim result code (section 6). |
| `16960` | `void Pc_CheckAchievementReferences(Pc*, time, RegisterRecord*)` | Evaluate up to eight linked achievements. |
| `169D0` | `void Pc_CompleteAchievement(Pc*, time, AchievementRecord*)` | Validate conditions, add/update completed step, clear registers, send command 10. |
| `16E90` | `int16 Pc_RecordTakeStepReward(Pc*, AchievementRecord*, int16 step, uint64 escrow, uint8 job, uint32 netError)` | Record claimed reward if validation returns 0. |
| `17030` | `void Pc_SendCompleteTakeRewardFail(Pc*, id, step, job, escrow, reason)` | Send command 9 and diagnostic line. |
| `17120` | `void Pc_SendFullState(Pc*)` | Send command 7 full snapshot. |
| `17620` | `void Pc_FilterClientVisibleRegisters(vector*)` | Keep entries with client-visible byte `+0x15`. |
| `176A0` | `void Pc_SendUpdates(Pc*, regInsert*, regUpdate*, compInsert*, compUpdate*, rewards*)` | Send command 7 incremental packet and clear reward escrow/error. |
| `17D20` | `void Pc_DeleteAchievement(Pc*, uint16 id, ...)` | Delete DB row, remove completed/reward entries, recompute score, resend full state. |
| `17EF0` | `void Pc_DeleteAll(Pc*, ...)` | Delete all DB rows, clear vectors, resend full state. |
| `18030` | `void Pc_CopyName(wchar_t* dst, size_t count, fmt, ...)` | `_vsnwprintf_s` into 33-character PC name. |
| `18060` | `void Pc_SetSizes(Pc*, inventory, depot, wardrobe)` | Set subtype 47/49/48 registers. |
| `18160` | `void Pc_SetLevelMastery(Pc*, level, mastery)` | Set subtype 50/51 registers. |
| `18230` | `void Pc_SetDuelGrades(Pc*, solo, team)` | Set subtype 19 registers according to rule selector. |
| `0BFF0` | `bool AchievementGameChannel_SendFmt(clusterMgr, clusterId, fmt, ...)` | Find channel and send a formatted packet. |
| `0C0B0` | `GameChannel* AchievementGameChannel_FindByCluster(mgr, clusterId)` | Locked map lookup with AddRef. |
| `0C160` | `HandleAchievementGame_Hello(session, packet)` | Validate version 9/event 24 and IP, create channel, queue cluster-connected audit event. |
| `0C6C0` | `HandleAchievementGame_ClientEvents(session, packet)` | Decode repeated client increment/complete requests and post/log each. |
| `0CD70` | `HandleAchievementGame_Event(session, packet)` | Parse one event, post to manager, copy to audit log. |
| `0D650` | `HandleAchievementManage_CheckPcLogin(session, packet)` | Check PC map, reply command 7 management form, queue no-op audit event. |
| `02D70` | `bool AchievementDB_LoadRegisters(...)` | `{? = CALL dbo.usp_LoadRegisters(?)}`. |
| `034F0` | `bool AchievementDB_LoadCompleted(...)` | `{? = CALL dbo.usp_LoadCompleted(?)}`. |
| `03CD0` | `bool AchievementDB_InsertRegisters(...)` | Batch `usp_InsertRegister`. |
| `041F0` | `bool AchievementDB_UpdateRegisters(...)` | Batch `usp_UpdateRegister`. |
| `046F0` | `bool AchievementDB_InsertCompleted(...)` | Batch `usp_InsertCompleted`. |
| `04C60` | `bool AchievementDB_UpdateCompleted(...)` | Batch `usp_UpdateCompleted`. |
| `051D0` | `bool AchievementDB_DeleteCompleted(...)` | `usp_DeleteCompleted`. |
| `054E0` | `bool AchievementDB_UpdateTakeStepReward(...)` | Batch `usp_UpdateTakeStepReward`. |
| `05930` | `bool AchievementDB_DeleteRegistersAll(...)` | `usp_DeleteRegisterAll`. |
| `05BC0` | `bool AchievementDB_DeleteCompletedAll(...)` | `usp_DeleteCompletedAll`. |
| `05E50` / `05F50` | `Vector_PushBack24` / `Vector_PushBack32` | Typed vector insertion helpers. |
| `05F10` | `Vector_Destroy24` | Free 24-byte-element vector. |
| `09AA0` | `AchievementLog* AchievementLog_Construct(this)` | Initialize thread/list, 4000-wchar line buffer, 4 MiB output buffer. |
| `09BF0` / `09C10` | `AchievementLog_Delete` / `Destroy` | Free buffers/handle/CS. |
| `09CD0` | `bool AchievementLog_Start(this, codepage, logPath)` | Build `<log-path>\event\`, filename, start thread. |
| `09D70` | `void AchievementLog_Stop(this)` | Stop/wait up to 5 s, drain and flush. |
| `09E10` | `void AchievementLog_PostEvent(log, event)` | Append to audit list and signal. |
| `09E70` | `void AchievementLog_CreateDirectories(this, path)` | Recursively create directory components. |
| `0A000` | `void AchievementLog_BuildFileName(this, now)` | Format process-start/hour filename. |
| `0A100` | `void AchievementLog_Run(this)` | Wait 1 s, splice list, serialize, flush; final drain on stop. |
| `0A2A0` | `void AchievementLog_FlushBuffer(this, now)` | Open current file append, seek end, WriteFile, clear on success. |
| `0A440` | `void AchievementLog_WriteEvents(this, now, list*)` | Serialize every event field to CSV-like line and append CRLF. |
| `0ABB0` | `AchievementLog_Format(dst, fmt, ...)` | `vswprintf_s` into 260 wchar buffer. |
| `28C90` | `bool StringBuilder_AppendFormatW(builder, fmt, ...)` | Bounded wide-string append. |
| `28D10` | `bool StringBuilder_AppendConvert(builder, codepage, text, len)` | WideCharToMultiByte append. |

## 3. Data structures

### 3.1 Globals

| RVA | Meaning |
|---|---|
| `B7428` | Framework memory-manager singleton pointer. |
| `B763C` | Logical processor count from `GetSystemInfo` (`0x209B0`). |
| `B77A8` | Daemon singleton pointer; `+0x728` config, `+0x738` audit log, `+0x740` event manager, `+0x758` game-channel manager. |
| `B7990` | Daemon/framework singleton; `+0x40` framework tick/time base used by timers. |
| `B77C8` | `DataManager` singleton. |
| `B7980`, `B79C0`, `B77C0`, `B7800` | Live PC/event/refcount diagnostics. |

### 3.2 `AchievementEventManager` (`sizeof=0x60`, allocated at `0x01D00` lines 0x102)

| Offset | Type / meaning |
|---|---|
| `+0x00` | `CRITICAL_SECTION` protecting global routing map. |
| `+0x28` | `std::map<uint64, RoutingEntry>` object. |
| `+0x30` | Tree header pointer. Routing node: key at `+0x18`, pending/login count at `+0x20`, worker id at `+0x24`. |
| `+0x48` | `AchievementEventThread**` array. |
| `+0x50` | `uint64*` per-worker routing/pending counts. |
| `+0x58` | `int32` worker count. |

Evidence: construct `0x08360`; routing node access `0x08AA0`; arrays/count `0x083F0`.

### 3.3 `AchievementEventThread` (`sizeof=0x240`)

| Offset | Type / meaning |
|---|---|
| `+0x00` | Vtable `0x78ED0`. |
| `+0x10` | Framework current thread name/context pointer. |
| `+0x20` | Framework thread object pointer. |
| `+0x28` | `bool running`. |
| `+0x30` | CS protecting pending event list. |
| `+0x58` | Pending intrusive event list (head/tail/count at `+0x58/+0x60/+0x68`). |
| `+0x78` | Processing event list used by `0x07A90`. |
| `+0x98` | Auto-reset wake event. |
| `+0xA8` | Manager pointer. |
| `+0xB0` | `int16 threadId`. |
| `+0xB8` | `std::map<uint64,Pc*>`; node key `+0x18`, value `Pc*` `+0x20`. |
| `+0xD8` | Sparse `vector<Pc*>`, capacity `perThreadCapacity+1`; index 0 unused. |
| `+0xF8` | Dense `vector<Pc*>`. |
| `+0x118` | Round-robin sparse-slot cursor. |
| `+0x128` | Embedded `PcUpdateQueue : TimerQueue`. |
| `+0x1A0` | Temp `vector<RegisterEntry*>` inserts. |
| `+0x1C0` | Temp register updates. |
| `+0x1E0` | Temp completed inserts. |
| `+0x200` | Temp completed updates. |
| `+0x220` | Temp reward updates. |

Vtable: slot 0 `0x06D70`, slot 1 `0x06A20`, slot 2 `0x06A90`, slot 3 `0x07220`, slot 4 `0x06A30`. [`rtti_classes.txt`; `0x06AA0`]

### 3.4 `Pc` (`sizeof=0x118`)

| Offset | Type / meaning |
|---|---|
| `+0x00` | Vtable `0x8CA38`. |
| `+0x0C` | Refcount. |
| `+0x20` | Framework event manager. |
| `+0x30` | Timer index (`-1` when not queued). |
| `+0x38` | `uint64 tid` (name used by daemon logs). |
| `+0x40` | `uint64 pcdbid` / global routing key (name used by daemon logs). |
| `+0x48` | `uint64 pcid` from login packet. |
| `+0x58` | Manager-assigned hint `(sparseIndex<<16)|threadId`; also sent in command 7. |
| `+0x60` | `int32 denseIndex`. |
| `+0x68` | `vector<RegisterEntry>` begin/end/cap (`+0x68/+0x70/+0x78`). |
| `+0x88` | `vector<CompletedEntry>` (`+0x88/+0x90/+0x98`). |
| `+0xA8` | `vector<RewardEntry>` (`+0xA8/+0xB0/+0xB8`). |
| `+0xC8` | `int32 achievementScore`. |
| `+0xCC` | `uint16 clusterId`. |
| `+0xCE` | `bool registersDirty`. |
| `+0xCF` | `bool completedDirty`. |
| `+0xD0` | `bool rewardsDirty`. |
| `+0xD2` | `wchar_t name[33]`. |
| `+0x114` | `uint8 race`. |
| `+0x115` | `uint8 sex`. |
| `+0x116` | `uint8 job`. |

`RegisterEntry` is 24 bytes: `{RegisterRecord* record; int64 value; uint16 id; uint16 version; uint8 dirty; uint8 clientVisible; pad}`. `CompletedEntry` is 24 bytes: `{AchievementRecord* record; time64 completed; uint16 id; uint16 step; uint8 dirty; pad}`. `RewardEntry` is 32 bytes: `{AchievementRecord* record; uint64 escrowId; uint16 id; uint16 rewardStep; uint32 netError; uint8 dirty; pad}`. Evidence: `0x15660`, `0x15850`, `0x15B20`, `0x169D0`, `0x16E90`, `0x17120`.

`Pc` vtable: slot 0 `0x15730`, slots 1-3 refcount helpers, slot 4 `0x01650`, slot 5 `0x4D190`, slot 6 `0x2AFE0`, slot 7 `0x15620`, slot 8 no-op `0x18610`. `PcUpdateQueue` vtable `0x78F00`, slot 0 `0x27C20`.

### 3.5 Event object and dispatch

Common event fields used here: `+0x18 time64`, `+0x20 tid`, `+0x28 pcdbid`, `+0x30 pcid/common payload`, `+0x38 uint16 eventId`, `+0x3A uint16 clusterId`, `+0x40 event descriptor pointer`; event-specific payload begins at `+0x68`. Every concrete event vtable has five slots; slot 4 (`+0x20`) is its handler. [`rtti_classes.txt`; parser common assignment `0x127F0` lines 0x77..]

`AchievementEventList` is an intrusive list. `0x067A0` computes the node as `event + 0x48 + list_index*0x10`, asserts both links are null, AddRefs, and appends.

### 3.6 Data records and derived indexes

`AchievementRegisterRecord` fields used by handlers: `+0x02 subtype`, `+0x08 id`, `+0x0C job`, `+0x10 alias`, `+0x18 version`, `+0x1C maxValue`, `+0x20` reset/visibility control, `+0x21 persistent`, `+0x22 increment-from-client`, `+0x23 client-visible/send flag`, `+0x28[8] linked achievement ids`, subtype payload from `+0x68`.

`AchievementRecord`: `+0x08 id`, `+0x0A step`, `+0x0C job`, `+0x10 alias`, `+0x18 client-only`, `+0x19 complete-from-client`, `+0x20[5] register refs`, `+0x48[5] condition kinds`, `+0x50[5] signed condition values`, `+0x65[5] clear-register flags`, reward fields from `+0x70`, `+0x88` money, `+0x90` reward-presence/type, `+0xAE score`. Evidence: `0x0F550`, `0x169D0`, `0x16780`.

`DataManager` builds 56 pointer vectors at `g+0x1CC8`, counts at `g+0x1E88`, indexed directly by register subtype. Thus vector for subtype s is `g+0x1CC8+8*s`, count `g+0x1E88+4*s`. It also builds keyed multimaps at `g+0xEC8+0x20*s` / `g+0x15C8+0x20*s`. [`0x0FA40`, `0x10190`, `0x10750`]

### 3.7 `AchievementLog` (`sizeof=0x4E8`)

| Offset | Meaning |
|---|---|
| `+0x00` | Vtable `0x792B8`. |
| `+0x28` | Running flag. |
| `+0x30` | List CS. |
| `+0x58` | Pending event list. |
| `+0x78` | Wake event. |
| `+0x80` | Last flush `SYSTEMTIME` (8 bytes) plus millis. |
| `+0x90` | Monotonic line sequence. |
| `+0x98` | Thread handle. |
| `+0xA0` | Output codepage. |
| `+0xA8` | Wide line builder (buffer at `+0xB8`, length `+0xC0`, capacity `+0xC4`). |
| `+0xC0` | Byte output builder: buffer at `+0xC0`, length `+0xC8`, capacity `+0xCC` (4 MiB). |
| `+0xD8` | Directory `<log-path>\event\`. |
| `+0x2E0` | Current filename. |

Vtable: slot 0 `0x09BF0`, slot 1 `0x06A20`, slot 2 `0x09A90`, slot 3 `0x0A100`, slot 4 `0x06A30`. Evidence: `0x09AA0`, `rtti_classes.txt`.

## 4. Externally visible behaviour

### 4.1 Configuration and initialization

Live `achievementd.config.xml` values (read-only): `internal-port=22200`, `manage-port=32200`, `worker-thread=0`, `event-thread=0`, `max-pc-count=500000`, `update-cycle=3000`, `log-register-change=no`, `log-codepage=0`. XML comments state defaults: `event-thread=0` recommended, `max-pc-count=400000`, `update-cycle=3000 ms`, `log-codepage=0` (`CP_ACP`). Binary behaviour: config offsets `+0x4C event-thread`, `+0x50 max-pc-count`, `+0x54 update-cycle`, `+0x58 log-register-change`, `+0x30 log-codepage`, `+0x10 log-path`. [`AchievementDaemon_Initialize 0x01D00`; `0x083F0`; `0x07220`; `0x15B20`]

Initialization order in `0x01D00`: allocate/start `AchievementLog` (`0x09AA0`, `0x09CD0`), construct/start event manager (`0x08360`, `0x083F0`), construct channel managers, load IP list, queue daemon-start audit event `0x70d`. Failure strings/lines: `failed to initialize achievement log` (0xFE), `failed to initialize achievement event manager` (0x105).

Shutdown in `0x026B0`: queue daemon-stop `0x70e` to audit log; stop network; stop/flush audit log; stop/delete event manager; delete channel managers. Diagnostic lines: `[achievement-daemon], start` line 0x14E (`0x02560`), `[achievement-daemon], shutdown` line 0x197 (`0x026B0`).

### 4.2 Queueing and worker selection

1. Game command dispatch parses one event at `0x127F0`, then `0x0CD70` calls `AchievementEventManager_PostEvent` and also posts the same event to `AchievementLog` if running. Client batch events use the same path in `0x0C6C0`.
2. `0x08AA0` locks the manager map and looks up `event+0x28`.
   * Existing entry: worker id is node `+0x24`; for login id `0x709`, node count `+0x20` is incremented.
   * Missing entry: only login id `0x709` is accepted. Scan `manager+0x50[0..threadCount)` for the strictly smallest count (first wins ties), increment it, insert `{count=1, workerId}`.
   * Other missing-PC events fail and log `[event-manager], cannot post event; pc not found, ...` line 0x267.
3. Append/AddRef under worker CS and `SetEvent`. [`0x08AA0`]
4. Worker `0x07A90` splices pending to processing list, then for each event:
   * Find PC with sparse hint fast path (`hint>>16` in range, sparse slot non-null, slot's `Pc+0x40 == event+0x28`), else global map.
   * If no PC: only an event whose descriptor byte `event->descriptor+0x22 == 0` may dispatch with `Pc*=null` (login/system events); otherwise log invalid PC/event id line 0x14F.
   * If PC exists but `Pc+0x38 != event+0x20`, reject except event id `0x709`; log invalid tid line 0x143.
   * Call `vtable[4](event, manager, Pc*)`; Release event. [`0x07A90`, `0x079E0`]
5. After every dispatched event with a PC, `0x07220` calls `FlushPc(..., sendUpdate=true)` and re-arms the PC timer for `config+0x54` ms.

`PcUpdateQueue` is a 6000-bucket wheel with 100 ms ticks. `TimerQueue_Add` uses `slot=delay/tick`; `TimerQueue_Pop` advances one bucket per worker iteration. Therefore `update-cycle=3000` is an idle/unload deadline, not the database flush period. [`0x06AA0`, `0x27D70`, `0x27FF0`, `0x27E50`, `0x07220`]

### 4.3 PC life-cycle

**First login (`0x709`, handler `0x183E0`)**

* Manager routes to least-loaded worker with `Pc*=null`.
* Allocate `Pc` (`0x118` bytes); on failure log `[pc-load], pc create failed; memory allocation failed, pcdbid:0x%I64x, pcname:%s` line 0xA1.
* `Pc_LoadFromDb` stores `tid` at `+0x38`, `pcdbid` at `+0x40`, `pcid` at `+0x48`, name, race/sex/job, cluster; calls `usp_LoadRegisters` then `usp_LoadCompleted`; computes score as the sum of `record+0xAE` for all completed rows. Failure logs `[pc-load], pc load failed, ...` line 0xA7 and Releases the new PC.
* `0x07390` replaces any same-id PC, allocates the next free sparse slot starting at 1, writes sparse/dense/local map, stores hint/dense index, arms update timer, logs `[pc], pc load success, tid:%I64d, pcdbid:0x%I64x, pcname:%s, cluster-id:%d, hint:0x%I64x` line 0xCE.
* Apply login payload: level/mastery (`0x18160`), inventory/depot/wardrobe (`0x18060`), duel solo/team grades (`0x18230`), then send full snapshot (`0x17120`). [`0x183E0`]

Failure-path detail: `0x183E0` does not test the boolean returned by `0x07390`. If DB load fails, the new PC is Released but the manager routing entry created by `0x08AA0` remains. If the sparse vector is full, `0x07390` logs and returns false without inserting or releasing the new PC, and the caller continues. These edge behaviours are preserved here rather than silently “fixed”. [`0x183E0`, `0x07390`, `0x08AA0`]

**Relogin**

If the manager finds an existing PC, `0x183E0` calls `Pc_Relogin` instead of DB load. It logs old/new identity at `Pc.cpp` line 0x60, replaces cluster/tid/pcdbid/pcid/name/race/sex/job, and recomputes score. It then reapplies login state and sends a full snapshot. [`0x159B0`, `0x183E0`]

**Logout (`0x70A`, `0x185C0`)**

Only if `event+0x28 == Pc+0x40`: `FlushPc(sendUpdate=false)` then `UnloadPc`. No reply packet. [`0x185C0`]

**Cluster disconnect (`0x70C`, `0x18620`)**

`disconnected_all=0`: unload every PC on that worker with matching `Pc+0xCC`. `disconnected_all=1`: unload all PCs on that worker. Both flush without sending first. `0x086F0` creates per-cluster events; `0x088D0` creates all-PC events. Session close calls `0x086F0` (`0x0AEE0`). [`0x18620`, `0x080C0`, `0x07E80`]

**Timer expiry / shutdown**

Expired PCs from `TimerQueue_Pop` are fired (`Pc` vtable slot 4 is no-op), flushed without update, and unloaded. Thread shutdown drains queued events first, then flushes/unloads all PCs. [`0x07220`, `0x27E50`, `0x07040`]

**DB load details**

`usp_LoadRegisters` returns `(RegisterId, RegisterVersion, RegisterValue)`. The SQL `@PcId` input is the second argument to `0x02D70`, which `0x15850` supplies as `Pc+0x40` (the same pcdbid used by all writes). Definitions are looked up by `(id, job)` then `(id, job=0)`. Missing definitions log `cannot load achievement record; no data record` line 0x80. Version mismatch logs `reset achievement register; invalid version` line 0x8C, sets value 0, marks update, and sends game command 11 format `"hsqqqhhhqq"`. `usp_LoadCompleted` uses the same key and returns `(AchievementId, AchievementStep, Completed, TakeStepReward)`; positive `TakeStepReward` creates a reward entry. [`0x02D70`, `0x034F0`, `0x15850`]

### 4.4 Per-event semantics

Notation: `Add(r, n)` = `Pc_AddRegister`; `Set(r, n)` = `Pc_SetRegister`; `Or(r, mask)` = `Pc_OrRegister`. Rule arrays are the subtype vectors/multimaps built by `DataManager`.

| Event (id) | Handler | Behaviour and consulted data |
|---|---|---|
| `AchievementKillBossNpcEvent` (1001/0x3E9) | `18640` | Keyed multimap `g+0xEF0` by NPC key. Rule filters: first attacker (`rule+70`), last attacker (`+71`), max level (`+72`, event level `<=`), party type (`+74`), min/max party count (`+75/+76`), max combat seconds (`+78`). If `+77` is set, party type must be `>=2` and all present member jobs equal. `Add(rule,1)`. |
| `AchievementKillNpcEvent` (1002/0x3EA) | `18900` | `NpcData` lookup `g+4A0`; if found, multimap `g+F10` by NPC key. Rule `+A8` must be 0 or equal `NpcRecord+28`. `Add(rule,1)`. |
| `AchievementKillPcEvent` (1003/0x3EB) | `18A60` | Linear subtype-3 vector `g+1CE0`. Match attacker faction (`rule+68` vs event+80), killed job (`+71` vs +82), killed faction (`+70` vs +83), signed level difference `event+81-event+69` within `[rule+72,rule+73]`, and zone list `rule+74..84` containing event+88 (empty list matches). `Add(rule,1)`. |
| `AchievementEquipItemEvent` (1004/0x3EC) | `18B70` | `ItemData` lookup `g+3E0` for 24 equipped slots: event `+68..+F0` (18 keys) plus `+158,+160,+168,+170,+178,+180` (6 keys). Summoned-body/head/attach (`+F8/+100/+108`) and preset gems (`+118..+150`) are skipped. Subtype 4 (`g+1CE8`): eight `(brand,equipType,minGrade)` conditions; set one bit per matched slot and `Or`. Subtype 5 (`g+1CF0`): eight item-id conditions; `Or`. |
| `AchievementUseGroceryEvent` (1005/0x3ED) | `19040` | Multimaps `g+F90` (subtype 6) and `g+FB0` (subtype 7) by item key: `Add(rule,1)`. ItemData lookup; subtype 8 (`g+1D08`) matches any of eight brands against `Item+18`: `Or(1<<slot)`. |
| `AchievementExpandInventoryEvent` (1006/0x3EE) | `192F0` | `Pc_SetSizes(inventory,depot,wardrobe)`; sets subtype 47, 49, 48 registers. |
| `AchievementQuestAcquireEvent` (1007/0x3EF) | `18610` | No-op. |
| `AchievementQuestProgressEvent` (1008/0x3F0) | `18610` | No-op. |
| `AchievementQuestCompleteEvent` (1009/0x3F1) | `19310` | Multimap `g+10B0` by quest id: rule `+68` 0 or quest id -> `Add(1)`. QuestData lookup `g+E80`; subtype 16 (`g+1D48`) matches quest tendency fields `+19/+1A`; for quest types 5/6 with tendency object at `+150`, subtype 17 (`g+1D50`) matches tendency id/type. |
| `AchievementQuestDisposeEvent` (1010/0x3F2) | `18610` | No-op. |
| `AchievementUseSkillToNpcEvent` (1011/0x3F3) | `19540` | Multimap `g+1010` by skill key. Rule target `+70` must match; target must occur in rule NPC list `+98..+B8`. If `+B9` requires kill, event `is_dead` must be true. `+B8` selects an effect-attribute bit (`1..64` in event+78, `A..0x80` in event+80). Then multimap `g+1090` by target NPC for gadget rules (`rule+70`). `Add(1)`. |
| `AchievementDefendNpcSkillEvent` (1012/0x3F4) | `197F0` | Collect up to 13 nonzero defender skill keys. Multimap `g+1030` by NPC skill; rule result `+9A` must equal event+78. A supplied skill matches when the derived map at `g+1730` contains an entry whose `+8` equals rule `+8`. `Add(1)` on any match. |
| `AchievementIncrementRegisterFromClientEvent` (1013/0x3F5) | `19B90` | RegisterData lookup `g+E0`; invalid id logs line 0x30D; `record+22` must permit client increment or log line 0x313. `Add(record, signed int16 event+6A)`. |
| `AchievementCompleteRequestFromClientEvent` (1014/0x3F6) | `19C70` | AchievementData lookup `(id,step,job)` then `(id,step,0)`; invalid logs 0x325; `record+19` must permit client completion or log 0x32C. Call `Pc_CompleteAchievement(now, record)`. |
| `AchievementPcLevelUpEvent` (1015/0x3F7) | `19EB0` | `Pc_SetLevelMastery(event level, mastery)`; subtypes 50/51. |
| `AchievementPcExhaustionEvent` (1016/0x3F8) | `19DC0` | `Add(rule,1)` for every subtype-12 rule (`g+1D28`). |
| `AchievementPcDeadEvent` (1017/0x3F9) | `19E20` | Subtype 13 (`g+1D30`): rule `+68` requires event `restoration` (+69) nonzero; rule `+69` requires event `timeout` (+68) nonzero. `Add(1)`. |
| `AchievementExchangeFactionScoreEvent` (1019/0x3FB) | `1A010` | Subtype 21 (`g+1D70`): NPC `+68` 0/match and signed `rule+70 <= event faction_score`. `Add(1)`. |
| `AchievementDetachPostAttachmentEvent` (1020/0x3FC) | `1A120` | Delivery reason must be 0..9. Subtype 43 (`g+1E20`): reason and minimum money -> `Add(1)`. Subtype 44 (`g+1E28`): reason -> `Add(money)` if money>0. Subtype 45 (`g+1E30`): reason and item id -> add summed matching counts. Subtype 46 (`g+1E38`): reason and up to eight item ids -> `Or` bits for positive counts. Reason 10 matches reasons 6/7 as a wildcard. |
| `AchievementTeleportEvent` (1021/0x3FD) | `1A0A0` | Subtype 22 (`g+1D78`): rule teleport `+68` 0/match. `Add(1)`. |
| `AchievementManipulateEnv2Event` (1022/0x3FE) | `19ED0` | Multimap `g+1150` by env2 key; rule state byte `rule+A8+nodeIndex` 0/match event+70. `Add(1)`. |
| `AchievementDuelResultEvent` (1023/0x3FF) | `1A640` | If result==1, subtype 18 (`g+1D58`) rules whose duel type is 0 or not the opposite of event type: `Add(1)`. Then set subtype-19 duel-grade registers from solo/team grades (`0x18230`). |
| `AchievementHelpRestorationEvent` (1024/0x400) | `1A6E0` | Ignore self-help. Subtype 23 (`g+1D80`): zone list `+68..78` empty or contains event zone. `Add(1)`. |
| `AchievementHelpResurrectEvent` (1025/0x401) | `1A780` | Same as restoration, subtype 24 (`g+1D88`). |
| `AchievementGetContributionScoreEvent` (1026/0x402) | `1A820` | Multimap `g+11F0` (subtype 25 count) by NPC: matching indexed NPC slot -> `Add(1)`. Multimap `g+1210` (subtype 26 score): matching slot -> `Add(event contribution_score)`. |
| `AchievementGiveFactionScoreToRefinerEvent` (1027/0x403) | `1AB20` | Multimap `g+1230` (subtype 27) by env2; matching indexed env2 slot -> `Add(faction_score)`. |
| `AchievementPartyBattleResultEvent` (1028/0x404) | `1AA40` | Result 1: first matching subtype-53 win rule (`g+1E70`) -> `Add(1)`. Result 1..3: first matching subtype-54 challenge rule (`g+1E78`) -> `Add(1)`. |
| `AchievementDuelBotChallengeAttractionResultEvent` (1029/0x405) | `1AC50` | `Set(rule, int32 finished_floor)` for every subtype-28 rule (`g+1DA8`). |
| `AchievementGetFieldPlayPointEvent` (1030/0x406) | `1ACC0` | `Add(rule, int32 field_play_point)` for every subtype-29 rule (`g+1DB0`). |
| `AchievementSkillTraningSubjectCompleteEvent` (1031/0x407) | `1AD30` | Multimap `g+15B0` by subject id; `Or(rule, 1<<nodeIndex)`. |
| `AchievementGrowthItemEvent` (1100/0x44C) | `1AE50` | ItemData lookups for before/after/feed. Subtype 30 (`g+1DB8`): after brand, feed brand, before grade, growth-level transition (`rule+79`: after grade equals rule and before grade < after grade), feed grade. `Add(1)`. Invalid keys log lines 0x19/0x20/0x27. |
| `AchievementAwakeningItemEvent` (1101/0x44D) | `1B030` | ItemData before/after. Subtype 38 (`g+1DF8`): after brand, equip type, result selector (`+71`: 1 requires nonzero result, 2 requires zero). `Add(1)`. Invalid keys log 0x5D/0x64. |
| `AchievementAttachEquipGemPieceEvent` (1102/0x44E) | `1B1B0` | ItemData primary/secondary. Subtype 31 (`g+1DC0`): brands, grades, and `max-potential` requiring `revealed_value == potential_value`. `Add(1)`. Invalid keys log 0x8C/0x93. |
| `AchievementDecomposeItemEvent` (1103/0x44F) | `1B340` | ItemData lookup `event+D0`; invalid logs 0xC5. Gem kind is `(item+2)==3` and `item+28==1/2`. Subtype 32 (`g+1DC8`) matches brand/type/grade and gem-only/level conditions: `Add(1)`. Multimap `g+12F0` by decomposed key: `Or(1<<nodeIndex)`. Subtype 34 (`g+1DD8`) matches equip-type slot; subtype 35 (`g+1DE0`) matches weapon-gem-level slot when kind 1. |
| `AchievementAttachGemToWeaponEvent` (1104/0x450) | `1B6D0` | ItemData weapon/gem; gem must `(item+2)==3` and `item+28==1`, else logs 0x168/0x174. Subtype 36 (`g+1DE8`) matches weapon brand/type and gem grade/level: `Add(1)`. Subtype 37 (`g+1DF0`) matches one of eight gem item ids: `Or`. |
| `AchievementTransformItemEvent` (1105/0x451) | `1B940` | ItemData lookups for result keys 1..10; no valid result logs 0x1D4. Transform result must be 1..4, else 0x1E0. Subtype 39 (`g+1E00`) matches result, brand/equip-type/item-level: `Add(1)` once. Subtype 40 (`g+1E08`) matches result and item id: `Add(1)` once. |
| `AchievementZeroDurabilityEvent` (1106/0x452) | `1BD00` | ItemData lookup; subtype 41 (`g+1E10`) brand/equip-type: `Add(1)`. Invalid key logs 0x23C. |
| `AchievementRepairItemEvent` (1107/0x453) | `1BDF0` | ItemData lookup; subtype 42 (`g+1E18`) brand/equip-type: `Add(1)`. Invalid key logs 0x25C. |
| `AchievementCompleteTakeRewardEvent` (1108/0x454) | `182E0` | Look up achievement `(id,step,job)` with job fallback. Missing -> command 9 reason 6. Otherwise `Pc_CheckTakeStepReward`; result 0 records reward, any other result sends command 9 with that reason. |
| `AchievementPcLoginEvent` (1801/0x709) | `183E0` | Create/load or relogin, apply state, full snapshot. |
| `AchievementPcLogoutEvent` (1802/0x70A) | `185C0` | Flush+unload on matching pcdbid. |
| `AchievementClusterConnectedEvent` (1803/0x70B) | `18610` | No-op; audit only. |
| `AchievementClusterDisconnectedEvent` (1804/0x70C) | `18620` | Flush+unload cluster/all. |
| `AchievementDaemonStartEvent` (1805/0x70D) | `18610` | No-op; audit only. |
| `AchievementDaemonStopEvent` (1806/0x70E) | `18610` | No-op; audit only. |
| `AchievementPcIsLoginedEvent` (1807/0x70F) | `18610` | No-op; management request already replied separately. |
| `AchievementDebugCommandAddRegisterEvent` (1901/0x76D) | `1A580` | RegisterData lookup; `Add(record, int64 event+70)`. |
| `AchievementDebugCommandSetRegisterEvent` (1902/0x76E) | `1A5D0` | RegisterData lookup; `Set(record, int64 event+70)`. |
| `AchievementDebugCommandDeleteAchievementEvent` (1903/0x76F) | `1A620` | `Pc_DeleteAchievement(id)`. |
| `AchievementDebugCommandDeleteAllEvent` (1904/0x770) | `1A630` | `Pc_DeleteAll()`. |

### 4.5 Register mutation rules

All three operations search `Pc+0x68` by register id. On insertion they copy `{record,value,id,version,dirty=0/1,clientVisible}`; `clientVisible` is `record+23`, falling back to 1 when `record+20==1`. On update, a change is logged/marked dirty only when the entry is not already dirty state 1 and the definition is persistent (`record+21`) or client-visible (`record+23`). [`0x15B20`, `0x15E40`, `0x160E0`]

* Add: if `record+1C != 0`, clamp delta to `maxValue`; add; clamp result to `[0,maxValue]` (or only `>=0` when max is 0). [`0x15B20`]
* Set: assign the supplied 64-bit value without clamping. [`0x15E40`]
* Or: `value |= bits`. [`0x160E0`]

After mutation, linked achievement ids at `record+28[0..7]` are looked up and completed in order until the first zero id. [`0x16960`]

### 4.6 Achievement completion and step rewards

`Pc_CompleteAchievement` (`0x169D0`):

1. Return immediately if `record+18` (client-only) is nonzero.
2. Find an existing completed entry by achievement id; return if its step is `>=` the new step.
3. If `record+19==0` and `register_ref[0]!=0`, evaluate up to five refs:
   * kind 1: register value `>=` signed threshold;
   * kind 2: register value `<=` threshold;
   * kind 3: all bits below threshold are set (`(1<<threshold)-1 == value & mask`);
   * any other kind fails.
   Stop at first zero ref; any failed condition aborts.
4. Add a completed entry (dirty=1) or update the existing one (dirty=2 unless already insert-dirty). Store record, current `time64`, id and step. Adjust score by subtracting old `record+AE` and adding new.
5. For each of five refs with clear flag `record+65+i`, set that register to 0.
6. If a game channel exists, look up the next step and send command 10 with old step, new step, and a `hasNext` byte.

Logs (level 1, `Pc.cpp`): `completed add` line 0x26E and `completed step update` line 0x27E, both including old/new score.

`Pc_CheckTakeStepReward` (`0x16780`) returns:

| Code | Meaning |
|---|---|
| 0 | Accept and record reward. |
| 5 | Invalid state/data: no completion/reward, client-completion/no-register invariant, or missing previous-step record. Logs lines 0x1CD, 0x1D8, or 0x1F8. |
| 7 | Achievement is client-only (`record+18`). |
| 8 | Requested reward step is already taken (`step <= nowRewardStep`). |
| 9 | Requested step exceeds completed step, or a previous unclaimed step has a reward. |

Otherwise, for `step>1`, it walks previous steps down toward the claimed reward step; each previous record must exist and have `record+90 == 0`. On 0, `Pc_RecordTakeStepReward` inserts/updates a 32-byte reward entry with escrow id and `net_error`, dirty=2. [`0x16780`, `0x16E90`]

### 4.7 Packets sent to the game

All are sent through `AchievementGameChannel_SendFmt` (`0x0BFF0`) or channel/session send. Wire header and field encoding follow the brief's packet engine.

| Command | Format | Fields |
|---|---|---|
| 7 full/update state | `"hiqqqihcChq;Chhq;Chhiq;"` | `h command=7`, `i clusterId`, `q tid`, `q pcdbid`, `q hint(Pc+58)`, `i score`, `h kind` (0 full at `0x17120`, 1 update at `0x176A0`), `c registerCount`, repeat `{h registerId,q value}`, `c completedCount`, repeat `{h achievementId,h step}`, `c rewardCount`, repeat `{h achievementId,h rewardStep,q escrowId,i netError}`. Full state includes only registers with `entry+15 != 0`; update sends only collected changes. Sending rewards clears escrow/error in memory. |
| 10 achievement completion | `"hsqqqhhhc"` | `h 10`, `s pcName`, `q pcId`, `q pcDbId`, `h achievementId`, `h oldStep` (0 on first completion), `h newStep`, `c hasNextStep`. [`0x169D0`] |
| 9 reward failure | `"hEqqhhh"` | `h 9`, `E achievementId`, `q escrowId`, `q pcDbId`, `h rewardStep`, `h job`, `h reason`. [`0x17030`] |
| 11 register reset on DB version mismatch | `"hsqqqhhhqq"` | `h 11`, `s pcName`, `q pcdbid(Pc+40)`, `q pcid(Pc+48)`, `q tid(Pc+38)`, `h registerId`, `h oldVersion`, `h newVersion`, `q oldValue`, `q newValue(0)`. [`0x02D70` line 0x8C branch] |

Management PC-login check replies with format `"hqqc"`, command 7, pcdbid, tid, found byte. [`0x0D650`]

### 4.8 Database writes

`0x07C60` clears five temp vectors, calls `Pc_CollectRegisterChanges` and `Pc_CollectAchievementChanges`, then executes in this order:

1. `{? = CALL dbo.usp_InsertRegister(?,?,?,?)}` with `(Pc+40, registerId, registerVersion, value)`.
2. `{? = CALL dbo.usp_UpdateRegister(?,?,?,?)}` with the same four values.
3. `{? = CALL dbo.usp_InsertCompleted(?,?,?,?)}` with `(Pc+40, achievementId, achievementStep, localtime->SMALLDATETIME)`.
4. `{? = CALL dbo.usp_UpdateCompleted(?,?,?,?)}` with the same four values.
5. `{? = CALL dbo.usp_UpdateTakeStepReward(?,?,?)}` with `(Pc+40, achievementId, rewardStep)`.

If a batch succeeds, its dirty entries were already reset to 0 by the collectors. If it fails, `0x07C60` restores `Pc+CE/+CF/+D0` so failed categories are retried. Calls are made after every event (`sendUpdate=true`) and before unload (`sendUpdate=false`). [`0x07C60`, `0x163C0`, `0x16540`; SQL text at `0x75020..0x75350`]

Debug delete achievement: `usp_DeleteCompleted(Pc+40,id)`, then on DB success remove in-memory completed/reward entries and recompute score; resend full state when the achievement was found. Debug delete all: on `usp_DeleteCompletedAll(Pc+40)` success clear completed/reward vectors and score; on `usp_DeleteRegisterAll(Pc+40)` success clear registers; then resend full state. [`0x17D20`, `0x17EF0`, `0x051D0`, `0x05930`, `0x05BC0`]

All reads and writes use `Pc+0x40` (the daemon's `pcdbid`) as SQL `@PcId`. In `0x15850`, `Pc+0x38` is passed as the first C++ argument to the DB helper for diagnostics/packet context, while the actual ODBC input bind at `0x02F03` points at the second argument, `Pc+0x40`.

### 4.9 Diagnostic logs

Register logs are level 1 and gated by config `log-register-change` (`config+0x58`). Exact formats:

* `Pc.cpp` 0xB4/0xBE: `[pc], register add(add), pcdbid:0x%I64x, pcname:%s, register-id:%d, alias:%s, new:%I64d`
* `Pc.cpp` 0x9B: `[pc], register update(add), pcdbid:0x%I64x, pcname:%s, register-id:%d, alias:%s, old:%I64d, new:%I64d`
* `Pc.cpp` 0xF3/0xFD: `[pc], register add(set), pcdbid:0x%I64x, pcname:%s, register-id:%d, alias:%s, new:%I64d`
* `Pc.cpp` 0xE7: `[pc], register update(set), pcdbid:0x%I64x, pcname:%s, register-id:%d, alias:%s, old:%I64d, new:%I64d`
* `Pc.cpp` 0x122/0x12C: `[pc], register add(bitwise or), pcdbid:0x%I64x, pcname:%s, register-id:%d, alias:%s, new:0x%I64x`
* `Pc.cpp` 0x117: `[pc], register update(bitwise or), pcdbid:0x%I64x, pcname:%s, register-id:%d, alias:%s, old:0x%I64x, new:0x%I64d`
* `Pc.cpp` 0x26E: `[pc], completed add, pcdbid:0x%I64x, pcname:%s, achievement-id:%d, achievement-step:%d, alias:%s, score-old:%d, score-new:%d`
* `Pc.cpp` 0x27E: `[pc], completed step update, pcdbid:0x%I64x, pcname:%s, achievement-id:%d, achievement-step-old:%d, achievement-step-new:%d, old-alias:%s, new-alias:%s, score-old:%d, score-new:%d`
* `Pc.cpp` 0x2CE: `[pc], SendCompleteTakeRewardFail, pcName:%s, pcId:0x%I64x, pcDbId:0x%I64x, achievementId:%d, rewardStep:%d, job:%d, escrowId:0x%I64x, reason:%d, `

Manager diagnostics include PC load/unload lines 0xCE/0x10A, invalid-PC replacement 0xA4, sparse-full 0xBF, invalid tid 0x143, invalid PC/event id 0x14F, post failure 0x267, and allocation/start failures 0x1D8/0x1DC/0x1DF/0x1EA/0x1F1. Item-event invalid-key formats are listed in section 6.

### 4.10 `AchievementLog` file format

* Directory: `PathCombine(logPath, L"event")` plus trailing backslash. [`0x09CD0`]
* Filename format: `%sachievement-event(%04d%02d%02d-%02d%02d%02d,%05d)%04d%02d%02d-%02d.log`, where the first timestamp is daemon start time (`daemon+0x48`), then PID, then current local year/month/day/hour. [`0x0A000`]
* Example real file: `D:\log\AchievementDaemon\event\achievement-event(20260827-101830,19320)20260827-11.log`.
* Each line has header:
  `sequence,wallclock-with-ms,event-id,pcdbid,tid,cluster-id,event-time-without-ms`
  followed by one comma-prefixed value per descriptor field, then `\r\n`.
* Timestamp formats: `%04d/%02d/%02d-%02d:%02d:%02d.%03d%s%s` and `%04d/%02d/%02d-%02d:%02d:%02d%s%s`; the `%s` separators are empty in this build.
* Field rendering: type 0/1/2 as signed `%d`; type 3 as `%I64d`, or `%s[%I64d]` after alias lookup for selected NPC/item/skill/quest/etc. descriptor kinds; type 4 as GUID `%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X`; type 5 as raw string characters. Types are read from the event descriptor's field array (`event+0x40 -> +0x08`). Before an event string is stored, `0x065F0` rewrites `,` to `#` and `#` to `##`; the audit log writes the rewritten string without further quoting. [`0x0A440`, `0x065F0`]
* Real sample line (login): `7,2026/08/27-11:02:09.341,1801,3,165,7801,2026/08/27-11:02:09,7801,55,13,2,0,96,32,80,3,2,9,281474976710659,2,1,...,Ragana,...`
* The wide line buffer is 4000 wchar; byte buffer is 4 MiB. The thread waits up to 1000 ms, drains all pending events, flushes, and repeats. On shutdown it performs a final drain/flush. File is opened `GENERIC_WRITE`, share mode 1 (`FILE_SHARE_READ`), `OPEN_ALWAYS`, `FILE_ATTRIBUTE_NORMAL`, seeked to end. Conversion uses configured `log-codepage`. [`0x09AA0`, `0x0A100`, `0x0A2A0`, `0x28D10`]

## 5. Algorithms

### 5.1 Manager startup

```cpp
// 0x083F0
if (threadCount == 0) threadCount = 2 * logicalProcessorCount;
manager.threadCount = 0;
manager.threads = allocate(threadCount * 8);
manager.perThreadCounts = allocate(threadCount * 8);
for (i = 0; i < threadCount; ++i) {
    perThreadCounts[i] = 0;
    capacity = ((maxPcCount / threadCount + 999) / 1000) * 1000;
    threads[i] = new AchievementEventThread(manager, i, capacity);
    ++manager.threadCount;
    if (!Thread_Start(threads[i])) return false;
}
return true;
```

### 5.2 Post and dispatch

```cpp
// 0x08AA0
lock(manager.cs);
node = manager.map.find(event->pcdbid);
if (node) {
    workerId = node->workerId;
    if (event->id == 0x709) ++node->pendingCount;
} else if (event->id == 0x709) {
    workerId = argmin(manager.perThreadCounts[0..threadCount));
    ++manager.perThreadCounts[workerId];
    manager.map.insert({event->pcdbid, {1, workerId}});
} else {
    unlock; log; return false;
}
unlock;
AchievementEventList_PushBack(&threads[workerId]->pending, event); // AddRef
SetEvent(threads[workerId]->wakeEvent);
return true;
```

```cpp
// 0x07220 + 0x07A90
while (running) {
    wait(wakeEvent, remaining <= 100ms);
    ProcessPendingEvents();
    TimerQueue_Pop(&updateQueue, &expired);
    for (pc : expired) {
        call pc->vtable[4](pc);       // no-op for Pc
        FlushPc(pc, false);
        UnloadPc(pc);
    }
    sleep(max(0, 100 - elapsedMs));
}
```

```cpp
// 0x07A90, per event
pc = FindPc(event->pcdbid, event->hint);
if (!pc) {
    if (event->descriptor->flags22 == 0) event->vtable[4](event, manager, nullptr);
    else logInvalidPc();
} else if (pc->tid == event->tid || event->id == 0x709) {
    event->vtable[4](event, manager, pc);
} else logInvalidTid();
Release(event);
```

### 5.3 Load / unload

```cpp
// 0x07390
if (localMap.find(pc->pcdbid)) {
    logInvalidOldPc();
    UnloadPc(oldPc);
}
for (attempt = 0; attempt < sparse.size(); ++attempt) {
    cursor = (cursor + 1) % sparse.size();
    if (cursor == 0) cursor = 1;
    if (sparse[cursor] == nullptr) break;
}
if (cursor == 0) { logSparseFull(); return false; }
localMap[pcdbid] = pc;
sparse[cursor] = pc;
dense.push_back(pc);
pc->hint = (cursor << 16) | threadId;
pc->denseIndex = dense.size() - 1;
TimerQueue_Add(&updateQueue, config.updateCycle, pc);
logPcLoadSuccess();
```

```cpp
// 0x07740
EraseGlobalRoutingEntry(pc->pcdbid);
if (sparse[hint>>16] == pc) sparse[hint>>16] = nullptr;
else logSparseMismatch();
if (dense[pc->denseIndex] == pc) {
    dense[pc->denseIndex] = dense.back();
    dense[pc->denseIndex]->denseIndex = pc->denseIndex;
    dense.pop_back();
} else logDenseMismatch();
localMap.erase(pc->pcdbid);
TimerQueue_Remove(&updateQueue, pc);
logPcUnloadSuccess();
Release(pc);
```

### 5.4 Flush

```cpp
// 0x07C60
clear(tempInsertRegs, tempUpdateRegs, tempInsertCompleted,
      tempUpdateCompleted, tempRewards);
Pc_CollectRegisterChanges(pc, tempInsertRegs, tempUpdateRegs);
Pc_CollectAchievementChanges(pc, tempInsertCompleted,
                             tempUpdateCompleted, tempRewards);
okReg = InsertRegisters(pc->pcdbid, tempInsertRegs)
      && UpdateRegisters(pc->pcdbid, tempUpdateRegs);
okComp = InsertCompleted(pc->pcdbid, tempInsertCompleted)
       && UpdateCompleted(pc->pcdbid, tempUpdateCompleted);
okReward = UpdateTakeStepReward(pc->pcdbid, tempRewards);
pc->registersDirty = !okReg;
pc->completedDirty = !okComp;
pc->rewardsDirty = !okReward;
if (sendUpdate) Pc_SendUpdates(...);
```

### 5.5 Register mutation

```cpp
// 0x15B20 / 0x15E40 / 0x160E0
entry = find by record->id;
if (!entry) entry = insert {record, initialValue, id, version,
                            dirty = persistentOrVisible ? 1 : 0,
                            clientVisible = record->sendFlag};
else {
    old = entry->value;
    if (op == Add) {
        if (record->maxValue != 0) delta = min(delta, record->maxValue);
        entry->value += delta;
        if (record->maxValue != 0) entry->value = min(entry->value, maxValue);
        entry->value = max(entry->value, 0);
    } else if (op == Set) entry->value = value;
    else entry->value |= bits;
    if (changed && entry->dirty != 1 && (persistent || visible)) {
        logOldNew(); entry->dirty = 2; pc->registersDirty = true;
    }
}
for (i = 0; i < 8 && record->linked[i]; ++i)
    Pc_CompleteAchievement(pc, now, lookupAchievement(record->linked[i]));
```

### 5.6 Completion and reward claim

```cpp
// 0x169D0
if (record->clientOnly) return;
old = completed.find(id);
if (old && old->step >= record->step) return;
valid = true;
if (!record->completeFromClient && record->registerRef[0]) {
    for (i = 0; i < 5 && record->registerRef[i]; ++i) {
        v = registerValue(record->registerRef[i]);
        switch (record->condition[i]) {
          case 1: valid &= v >= threshold; break;
          case 2: valid &= v <= threshold; break;
          case 3: { uint64 mask = (1ULL << (threshold & 63)) - 1;
                    valid &= (mask & v) == mask; break; }
          default: valid = false;
        }
    }
}
if (!valid) return;
addOrUpdateCompleted(record, now);
score = score - oldScore + record->score;
for each clear flag: SetRegister(ref, 0);
pc->completedDirty = true;
if (channel) SendFmt("hsqqqhhhc", 10, name, pcid, pcdbid,
                    id, oldStep, newStep, nextStepExists);
```

```cpp
// 0x16780 + 0x16E90 + 0x182E0
code = CheckTakeStepReward(pc, record, requestedStep, job);
if (code == 0) {
    reward = findOrInsert {record, escrowId, id, requestedStep,
                           netError, dirty=2};
    pc->rewardsDirty = true;
} else {
    SendFmt("hEqqhhh", 9, id, escrowId, pcdbid,
            requestedStep, job, code);
}
```

### 5.7 Audit log

```cpp
// 0x0A100 + 0x0A440 + 0x0A2A0
while (running) {
    wait(wakeEvent, 1000);
    reset(wakeEvent);
    splice(pending -> local);
    if (local) {
        for (event : local) {
            ++sequence;
            append("%I64d,%s,%d,%I64d,%I64d,%d,%s",
                   sequence, nowWithMs, eventId, pcdbid, tid,
                   clusterId, eventTimeWithoutMs);
            for (field : event->descriptor->fields)
                appendFieldByType(field, event);
            append("\r\n");
            Release(event);
        }
    }
    FlushBuffer(now);
}
final drain; final flush;
```

## 6. Constants, enums, result codes, strings

### 6.1 Event ids

`0x3E9..0x3F9` and `0x3FB..0x407`, `0x44C..0x454`, `0x709..0x70F`, `0x76D..0x770` as mapped in section 4.4. There is no event class at `0x3FA`. Hello protocol versions are packet 9 and event 24 (`0x0C160`).

### 6.2 Register subtype enum

Recovered from the descriptor enum table beginning at RVA `0x6AF10` (stride 0x20) and confirmed by handler indexes:

| Value | Name | Value | Name |
|---:|---|---:|---|
| 0 | null | 28 | duel-bot-challenge-finished-floor |
| 1 | kill-boss-npc | 29 | accumulate-field-play-point |
| 2 | kill-npc | 30 | growth-item |
| 3 | kill-pc | 31 | attach-equip-gem-piece |
| 4 | equip-item-brand-n | 32 | decompose-item |
| 5 | equip-item-n | 33 | decompose-item-n |
| 6 | use-grocery | 34 | decompose-item-equip-type-n |
| 7 | use-grocery-n | 35 | decompose-item-weapon-gem-level-n |
| 8 | use-grocery-brand-n | 36 | attach-gem-to-weapon |
| 9 | time | 37 | attach-gem-to-weapon-n |
| 10 | use-skill-to-npc | 38 | awakening-item |
| 11 | defend-npc-skill | 39 | transform-item-brand |
| 12 | pc-exhaustion | 40 | transform-item |
| 13 | pc-dead | 41 | zero-durability |
| 14 | use-gadget-to-npc | 42 | repair-item |
| 15 | quest-complete | 43 | detach-post-attachment-count |
| 16 | quest-complete-count | 44 | detach-post-attachment-money |
| 17 | tendency-quest-complete-count | 45 | detach-post-attachment-item |
| 18 | duel-win-count | 46 | detach-post-attachment-item-n |
| 19 | duel-grade | 47 | inventory-size |
| 20 | manipulate-env | 48 | wardrobe-size |
| 21 | exchange-faction-score-count | 49 | depot-size |
| 22 | teleport-count | 50 | pc-level |
| 23 | help-restoration | 51 | pc-mastery-level |
| 24 | help-resurrect | 52 | client-only |
| 25 | get-contribution-count | 53 | party-battle-win-count |
| 26 | get-contribution-score | 54 | party-battle-challenge-count |
| 27 | give-faction-score-to-refiner | 55 | skill-training-subject-complete |

### 6.3 Reward result codes

`0` success; `5` invalid data/state; `7` client-only; `8` already claimed; `9` incomplete prerequisite chain. [`0x16780`]

### 6.4 Exact item-event error strings

All level 0, file `ProcessAchievementItemEvent.cpp`:

* 0x19: `[achievement-event], AchievementGrowthItemEvent; invalid seed item before key, pcdbid:0x%I64x, cluster-id:%d, seed-item-before-key:0x%I64x`
* 0x20: `[achievement-event], AchievementGrowthItemEvent; invalid seed item after key, pcdbid:0x%I64x, cluster-id:%d, seed-item-after-key:0x%I64x`
* 0x27: `[achievement-event], AchievementGrowthItemEvent; invalid feed item key, pcdbid:0x%I64x, cluster-id:%d, feed-item-key:0x%I64x`
* 0x5D/0x64: corresponding `AchievementAwakeningItemEvent` before/after strings.
* 0x8C/0x93: `[achievement-event], AchievementAttachEquipGemPieceEvent; invalid primary item key, ...` / `invalid secondary item key, ...`
* 0xC5: `[achievement-event], AchievementDecomposeItemEvent; invalid decompose item key, pcdbid:0x%I64x, cluster-id:%d, decompose-item-key:0x%I64x`
* 0x161: `[achievement-event], AchievementAttachGemToWeaponEvent; invalid weapon item key, pcdbid:0x%I64x, cluster-id:%d, weapon-item-key:0x%I64x`
* 0x168: `[achievement-event], AchievementAttachGemToWeaponEvent; invalid gem item key (invalid key), pcdbid:0x%I64x, cluster-id:%d, gem-item-key:0x%I64x`
* 0x174: `[achievement-event], AchievementAttachGemToWeaponEvent; invalid gem item key (not weapon gem), pcdbid:0x%I64x, cluster-id:%d, gem-item-key:0x%I64x`
* 0x1D4: `[achievement-event], AchievementTransformItemEvent; invalid transformed item key, pcdbid:0x%I64x, cluster-id:%d, result-01:0x%I64x`
* 0x1E0: `[achievement-event], AchievementTransformItemEvent; invalid transform result, pcdbid:0x%I64x, cluster-id:%d, result:%d`
* 0x23C: `[achievement-event], AchievementZeroDurabilityEvent; invalid item key, pcdbid:0x%I64x, cluster-id:%d, item-key:0x%I64x`
* 0x25C: `[achievement-event], AchievementRepairItemEvent; invalid item key, pcdbid:0x%I64x, cluster-id:%d, item-key:0x%I64x`

### 6.5 Other exact strings

* `ProcessAchievementEvent.cpp` 0x30D: `[achievement-event], invalid register id, pcdbid:0x%I64x, cluster-id:%d, register-id:%d, register-value:%d`
* 0x313: `[achievement-event], cannot increment from client, pcdbid:0x%I64x, cluster-id:%d, register-id:%d, register-value:%d`
* 0x325: `[achievement-event], invalid achievement id / step, pcdbid:0x%I64x, cluster-id:%d, achievement-id:%d, achievement-step:%d`
* 0x32C: `[achievement-event], cannot complete from client, pcdbid:0x%I64x, cluster-id:%d, achievement-id:%d, achievement-step:%d`
* 0x3CF: `[achievement-event], unknown delivery reason, pcdbid:0x%I64x, cluster-id:%d, reason:%d`
* `AchievementLog.cpp` 0x15A: `[achievement-log], write to line failed; invalid length, event-id:%d`
* 0x162: `[achievement-log], write to buffer failed; invalid length, event-id:%d`
* `AchievementEventManager.cpp` 0x1D8: `[event-manager], cannot create event thread array; memory allocation failed`
* 0x1DF: `[event-manager], cannot create pc count per thread; memory allocation failed`
* 0x1EA: `[event-manager], cannot create event thread; memory allocation failed`
* 0x1F1: `[event-manager], event thread start failed, error:%d`
* 0x217: `[event-manager], cannot create pc unload all event, cluster-id:%d`
* 0x22B: `[event-manager], cannot create pc unload all event`

## 7. Interfaces used from / provided to other subsystems

* **Incoming game channel:** `HandleAchievementGame_Event` (`0x0CD70`) consumes parsed `AchievementEvent` objects; `0x0C6C0` consumes repeated client increment/complete requests. Event parsing/layout is owned by `event_parse`.
* **DataManager:** handlers use register/achievement vectors and keyed multimaps, plus ItemData (`g+3E0`), NpcData (`g+4A0`), QuestData (`g+E80`), and the derived skill map at `g+1730`. Data loading is owned by `data`.
* **Persistence:** `AchievementDB_*` functions use the framework ODBC transaction wrapper and the 10 stored procedures listed above. Schema/procedure details are owned by `db`.
* **Outgoing game channel:** command 7 state, command 10 completion, command 9 reward failure, command 11 register reset.
* **Management channel:** command-7 `"hqqc"` PC-login check (`0x0D650`).
* **Audit log:** every parsed/synthetic event is copied to `AchievementLog`; processing success is irrelevant to audit logging.
* **Framework:** `Thread`, `TimerQueue`, refcounting, memory manager, logging, packet composer/session send.

## 8. Differences from the ranking reconstruction

n/a for the achievement-specific application. Shared `Thread`/`TimerQueue` behaviour matches the framework model used by the ranking reconstruction; no achievement-daemon counterpart exists there. This binary's logging macro has no tag/function arguments and uses the literal line numbers recorded above.

## 9. Open questions / UNVERIFIED

* **UNVERIFIED game-side meaning of command-7 `hint`:** the daemon sends manager-assigned `Pc+58`; the client’s use is not present in this binary.
* **UNVERIFIED builder of derived skill map `g+1730`:** `0x197F0` consumes it and compares entry `+8` to rule `+8`, but the exact Skill3/SkillInheritance construction path was not fully traced.
* **UNVERIFIED semantic names of some XML record offsets:** e.g. `NpcRecord+28`, `Item+21`, and the two gem-kind bytes are inferred from matching handler logic and live XML; numeric offsets/comparisons are verified.
* **UNVERIFIED default `max-pc-count` in binary:** the XML comment says 400,000, live config says 500,000; the generic config loader's hard default was not isolated.
* **UNVERIFIED `AttachGemToWeapon` grade comparisons:** the code compares a rule qword at `+78` to a sign-extended item-grade byte and separately compares rule byte `+80` to the same grade. This is reproduced exactly rather than “corrected”.

## 10. Reconstruction checklist

* [ ] Implement manager/worker layouts, global routing map, per-worker map/sparse/dense vectors, hint encoding, and least-loaded first-login routing.
* [ ] Implement intrusive event lists and worker 100 ms loop with `TimerQueue` 6000x100 ms wheel.
* [ ] Implement login/relogin/logout/cluster-disconnect/timer/shutdown paths and full/incremental command-7 packets.
* [ ] Implement all 50 concrete event handlers with the exact rule offsets, signedness, bit masks, and table indexes in section 4.4.
* [ ] Implement add/set/or register semantics, max clamping, dirty states, old/new logs, and linked-achievement evaluation.
* [ ] Implement completion condition kinds 1/2/3, score adjustment, clear flags, and command-10 fields.
* [ ] Implement reward validation codes 0/5/7/8/9, reward records, command-9 fields, and DB `TakeStepReward`.
* [ ] Implement per-event and pre-unload flush, dirty retry flags, all 10 SQL procedures and parameter order.
* [ ] Implement debug delete-one/delete-all and command-11 version-reset notification.
* [ ] Implement `AchievementLog` thread, filename, codepage conversion, field rendering, CRLF, and final flush.
* [ ] Preserve exact diagnostic formats and source line numbers.
