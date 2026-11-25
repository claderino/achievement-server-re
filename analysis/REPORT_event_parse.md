# REPORT event_parse

Scope: `ParseAchievementEvent.cpp` (sub_127F0, sub_14400, sub_154E0), `AchievementEvent.cpp`
(0x065F0, 0x154E0..0x15850 and every constructor/destructor that stores an event vtable),
`AchievementEventList.cpp` (0x067A0..0x06DF0), `Pc.cpp` (0x159B0..0x17030), plus the
~50 `Achievement*Event` classes from `rtti_classes.txt`. All addresses are RVAs of
`AchievementDaemon.unpacked.exe` (image base 0x140000000).

## 1. Summary

* Game events arrive on the **game channel** as normal framework packets. The game-session
  packet dispatcher (sub_0B0C0) indexes a handler table at `data_000AEB60` (RVA 0xAEB60) by the
  u16 command at packet offset 2. **Command 6 -> sub_0CD70** (0xAEB90); command 1 = hello
  (sub_0C160), 4 = ping (sub_0C590), 8 = client request (sub_0C6C0). 0x0CD70 calls the event
  parser **sub_127F0**, and on success AddRefs the event and pushes it into an intrusive FIFO
  embedded in the `AchievementLog` object at daemon+0x738+0x58 under a critical section at
  daemon+0x738+0x30, then SetEvent on daemon+0x738+0x78 and releases its own reference
  (0x0CD70, annotated disassembly).
* **sub_127F0** is the single parser/dispatcher for all network-originated achievement events.
  It reads the 40-byte fixed header, validates the event id (id <= 0x770, descriptor non-null),
  allocates the concrete event object with a `new(size, file, line)` call whose *size* identifies
  the class, stores the shared `AchievementEvent` vtable then overwrites it with the concrete
  vtable (43 cases), fills common fields, and decodes the variable field list using a
  global, data-driven descriptor table at **0xBCD60** built at startup by **sub_14400** from
  `AchievementDaemon_Initialize` (0x01D00).
* All event objects derive from `AchievementEvent : DynamicRefCntObj, RefCntObject`, vtable
  77B58 with 5 slots (slots 0-3 = framework destructor/refcount helpers sub_06580, 015B0,
  015E0, 015C0; slot 4 = `_purecall` for the base, the event-specific handler for subclasses).
  Base object size = 0x68 bytes; concrete sizes 0x70..0x188.
* Strings on the wire are `u16 char-count + UTF-16LE`; the decoder sub_065F0 allocates a
  NUL-terminated `wchar_t` buffer with the framework allocator (slot +0x20, line 0x26 of
  `AchievementEvent.cpp`), escaping `,`(0x2C) -> `#`(0x23) and `#` -> `##`, and returns the
  number of `wchar_t`s written (at +0x08 of the field descriptor's object offsets).
* `AchievementEventList` is a generic intrusive doubly-linked FIFO: head(+0), tail(+8),
  u32 count(+0x10), i32 node index(+0x14), i64 node byte offset(+0x18). For events the node
  is at event+0x58 (`next` at +0x58, `prev` at +0x60); the list in `AchievementLog` is
  configured with index 1 and byte offset 0x58 (0x09AA0: `+0x6c=1`, `+0x70=0x58`). Push =
  sub_067A0, clear-and-release-all = sub_068A0; callers serialize with the outer critical
  section.
* Per-character state is `Pc` (vtable 8CA38, allocated 0x118 bytes at sub_183E0+0x0B/line
  0x9e). sub_15660 zeroes/initializes it, sub_15850 loads registers + completed achievements
  from the DB (sub_02D70 / sub_034F0) and fills name/id/cluster/flags. It holds three
  vectors: registers at +0x68, completed achievements at +0x88, reward steps at +0xa8, plus
  three dirty flags +0xce/+0xcf/+0xd0 and a score at +0xc8.

## 2. Functions

| RVA | inferred C++ signature | purpose |
|---|---|---|
| 06540 | `void DynamicRefCntObj::_Dtor(void* p)` | vtable 77B30 slot 0; sets its own vtable then tail-calls sub_013D0 (framework) |
| 06550 | `void DynamicRefCntObj::dtor(void* p)` | vtable 77B30 common dtor, calls sub_013D0 |
| 06580 | `void AchievementEvent::dtor(AchievementEvent* p)` | vtable 77B58 slot 0 for ~all events: set base vtbl, `--refcnt_total`, set 77B30, sub_013D0 |
| 065C0 | `void AchievementEvent::dtor2(AchievementEvent* p)` | same as 06580 without saving rbx |
| 065F0 | `bool AchievementEvent_DecodeString(const wchar_t* src, int n, wchar_t** dst, int* outLen)` | allocate `(2*n+1)*2` bytes via memory manager slot +0x20 (AchievementEvent.cpp line 0x26), copy n UTF-16 chars escaping `,`->`#` and `#`->`##`, NUL terminate, return length |
| 066C0 | `RefCnt_AddRef(obj, file, line)` | framework interlocked increment of refcount at +0x0c, optional history hook +0x10 |
| 067A0 | `void AchievementEventList_PushBack(List* l, RefCntObject* item)` | intrusive FIFO push, AddRef, asserts node empty, increments count |
| 068A0 | `void AchievementEventList_Clear(List* l)` | walks head via node->prev, Release()s every item, resets head/tail/count |
| 06A10 | `void Thread::_SetVtbl(Thread* p)` | stores Thread::vftable (78EA0) |
| 06A30 | `void Thread::ClearStopFlag(Thread* p)` | `*(u8*)(p+0x28)=0` |
| 06A40 | `Thread* Thread::ctor(Thread* p)` | 06A10 + return this |
| 06A50 | `void Thread::CloseHandle(Thread* p)` | CloseHandle(*p), zero it |
| 06A90 | `const wchar_t* AchievementEventThread_GetName(void)` | returns `L"achievement-event"` |
| 06AA0 | `AchievementEventThread* AchievementEventThread::ctor(p, daemon, u16, u32 maxPc)` | builds thread, two TimerQueues/node pools, PcUpdateQueue (78F00), CS +0x6 and +0x27, event handle, timers 100/6000 |
| 06D70 | `AchievementEventThread* AchievementEventThread::Destroy(p)` | calls 06DF0 (dtor) |
| 06D90 | `void AchievementEventThread::ProcessOne(p)` | pops one queued event (sub_091B0), releases it, Release(obj) |
| 06DF0 | `void AchievementEventThread::dtor(p)` | frees queues/CS/handle, restores Thread vtbl |
| 127F0 | `AchievementEvent* ParseAchievementEvent_CreateFromPacket(PacketBuffer* pb)` | **main event parser**: header check, id check, descriptor lookup, per-id allocation + vtable, field decode; returns refcounted event or NULL |
| 14400 | `void ParseAchievementEvent_InitDescriptors(void)` | static initializer: writes all 40-byte descriptors at 0xBCD60 + field arrays + `EVENT_*` names |
| 154E0 | `void AchievementPcLoginEvent::Destroy(p)` | vtable slot 0 wrapper -> 15500 |
| 15500 | `void AchievementPcLoginEvent::dtor(p)` | frees name at p+0x88 (allocator slot +0x38), --global event count, base dtor |
| 15580 | `void AchievementPcLogoutEvent::Destroy(p)` | vtable slot 0 wrapper -> 155A0 |
| 155A0 | `void AchievementPcLogoutEvent::dtor(p)` | frees name at p+0x70, --global event count, base dtor |
| 15620 | `u64 Pc::GetPcDbId(Pc* p)` | vtable slot 7: returns p->pcDbid (+0x40) |
| 15630 | `void AchievementEvent_ComposePacketFields(Packet* p, FormatCursor* f, int n, ...)` | varargs wrapper of Packet_ComposeAt (sub_1D4C0); used by reward senders |
| 15660 | `Pc* Pc::ctor(Pc* p, void* owner)` | allocates nothing; zeroes all fields, sets Pc vtable, ctor counters +1 |
| 15730 | `Pc* Pc::Destroy(Pc* p)` | vtable slot 0 wrapper -> 15750 |
| 15750 | `void Pc::dtor(Pc* p)` | frees name buffer +0xd2, registers/completed/reward vectors; --counters; Timer dtor |
| 15850 | `bool Pc::Load(Pc* p, u64 tid, u64 pcdbid, wchar_t* pcid, wchar_t* name, u8 race,u8 sex,u8 job,u16 cluster)` | copies identity into p+0x38/+0x40/+0x48/+0xcc/+0xd2/+0x114..+0x116, calls sub_02D70 (registers) + sub_034F0 (completed), computes score |
| 159B0 | `void Pc::Relogin(p, u64 tid, u64 dbid, u64 pcid, wchar_t* name, u8 a,u8 b,u8 c,u16 cluster)` | logs old/new identity and re-computes score |
| 15B20 | `void Pc::AddRegister(p, const RegisterDef* def, i64 delta)` | find register by id; add with clamp to def.max and floor 0; insert if absent; log; notify up to 8 refs |
| 15E40 | `void Pc::SetRegister(p, const RegisterDef* def, i64 value)` | same but assignment instead of addition |
| 160E0 | `void Pc::OrRegister(p, const RegisterDef* def, u64 bits)` | same but bitwise OR |
| 163C0 | `void Pc::CollectDirtyRegisters(p, Vector* inserts, Vector* updates)` | collects entries whose dirty flag is 1/2 into DB parameter vectors, clears flags |
| 16540 | `void Pc::CollectDirtyCompleted(p, Vector* ins, Vector* upd, Vector* rewardUpd)` | same for completed (+0x88) and reward-step (+0xa8) entries |
| 16780 | `int Pc::CheckCanCompleteStep(p, const AchievementDef* def, int step, u8 job)` | validates register requirements, score, client flags; returns 0/5/7/8/9 |
| 16960 | `void Pc::NotifyRegisterRefs(p, time_t now, const AchievementDef* def)` | for up to 8 register refs calls 169D0 |
| 169D0 | `void Pc::OnCompletedStep(p, time_t now, const AchievementDef* def)` | evaluates rules, inserts/updates completed records, updates score, sends packet |
| 16E90 | `u64 Pc::SetRewardStep(p, const AchievementDef* def, u16 step, u64 alias, u8 op, u32 job)` | sets/updates reward-step record in +0xa8 vector, sets dirty +0xd0 |
| 17030 | `void Pc::SendCompleteTakeRewardFail(p)` | logs `[pc], SendCompleteTakeRewardFail, ...` after a packet compose failure |
| 0CD70 | `bool GameSession_OnEventPacket(Session*, PacketBuffer*)` | boundary: command-6 handler, calls 127F0 and enqueues (attributed to PacketUtil.cpp but logs AchievementSessionHandler.cpp:0x2ca) |

## 3. Data structures

### 3.1 Network packet carrying events (vertex at 0x0B0C0, 0xAEB60)

Wire header of *every* game-channel packet: `[u16 length_including_itself][u16 command]`.
For command 6 the parser starts at `rdx+4` (Ghidra `psVar4+2` as short*). Minimum accepted
length is 0x28 (check `(*psVar4 - 2) < 0x26` at 0x127F0/0x12811 rejects anything shorter),
so the fixed event header is exactly 36 bytes after the 4-byte packet header:

| wire offset | size | meaning (evidence) | object offset after parse |
|---:|---:|---|---:|
| 0x00 | u16 | packet length including itself (0x127FF) | - |
| 0x02 | u16 | command = 6 for events (0xAEB90 -> sub_0CD70) | - |
| 0x04 | i64 | `time` (parser error log 3rd `%I64d`; 0x142AC/0x142C7) | +0x18 |
| 0x0c | i64 | `tid` (transaction id; Pc relogin log `new-tid`, 0x159B0) | +0x20 |
| 0x14 | i64 | `pcdbid` (parser error log 2nd `%I64x`; Pc `new-pcdbid`, 0x18483/0x159B0) | +0x28 |
| 0x1c | i64 | UNVERIFIED (stored to event+0x30, never read by any code inspected) | +0x30 |
| 0x24 | u16 | event id, 0x3e9..0x770 (0x12863, 0x128A1) | +0x38 |
| 0x26 | i16 | cluster id (Pc::Load param_9 from event+0x3a, 0x1847B) | +0x3a |
| 0x28 | ... | variable field list, decoded via descriptor (0x12890, 0x140E4..0x141CC) | +0x68... |

One packet carries exactly one event; the parser returns a single `AchievementEvent*`.

### 3.2 Descriptor table (0xBCD60), built by sub_14400

Indexed by u16 event id: `descriptor = 0xBCD60 + 40*id` (0x128B5: `lea rcx,[rax+rax*4]`,
`lea r13,[rdx+rcx*8+0xbcd60]`). 40-byte descriptor:

| off | type | meaning (verified against 0x140D0 and 0x140E4..) |
|---:|---|---|
| +0x00 | ptr | field array, N entries x 32 bytes |
| +0x08 | ptr | auxiliary pointer table (often points back to field array; `-1` = none) - UNVERIFIED purpose |
| +0x10 | i32 | N, number of fields (`(&0xBCD70)[id*10]`, 0x1205 / 0x140D0) |
| +0x14 | i32 | 0 |
| +0x18 | ptr | wide name `L"EVENT_KILLNPC"`, `L"EVENT_PCLOGIN"`, ... |
| +0x20 | u16 | id (redundant) |
| +0x22 | u8 | category: 1 for ids 1001..1108 and 1901..1904; 0 for 1801..1807 (UNVERIFIED meaning) |
| +0x23 | u8 | 2 for all descriptors (UNVERIFIED) |
| +0x24 | i32 | 0 |

Field entry (32 bytes, `piVar11` in 0x1208/0x1223/0x140F0..):

| off | type | meaning |
|---:|---|---|
| +0x00 | wchar_t* | field name, e.g. `L"npc"`, `L"pcname"` |
| +0x08 | i32 | wire type: 0=u8, 1=u16, 2=u32, 3=u64, 4=16 raw bytes, 5=string (switch at 0x1410A, jump table 0x143E0) |
| +0x0c | i32 | "A" code, UNVERIFIED (values 0x00..0x3b; first field of key-like fields often 0x28) |
| +0x10 | i32 | destination byte offset in the event object (`piVar11[-2]` -> 0x140F3/0x140FA) |
| +0x14 | i32 | secondary offset, used to store the decoded string length (`piVar11[-1]` -> 0x14163/0x14172) |
| +0x18 | i32 | wire size of this field, used for bounds check (`*piVar11` -> 0x140F0/0x140FD) |
| +0x1c | i32 | "B" code, UNVERIFIED (10=item key, 12=npc key, 13=quest id, 14=skill key, 19=teleport, 21=env2, 0=plain) |

### 3.3 `AchievementEvent` object layout (base size 0x68)

| off | type | meaning / initialization site |
|---:|---|---|
| +0x00 | vptr | `AchievementEvent::vftable` (77B58) then concrete vtable (0x1296B/0x12995 etc.) |
| +0x08 | u32 | tag = 10 (`mov [rax+8],0xa`, 0x1294D); OR 0xf0 by sub_013D0 |
| +0x0c | i32 | ref count = 1 (0x12946), interlocked +/- by 066C0/014C0 |
| +0x10 | u64 | 0 (0x12954) |
| +0x18 | i64 | `time` from wire +0x04 (0x140A7) |
| +0x20 | i64 | `tid` from wire +0x0c (0x140AF) |
| +0x28 | i64 | `pcdbid` from wire +0x14 (0x140AB) |
| +0x30 | i64 | wire +0x1c, UNVERIFIED (0x140BC) |
| +0x38 | u16 | event id (0x140B8) |
| +0x3a | i16 | cluster id from wire +0x26 (0x140CC) |
| +0x40 | ptr | descriptor pointer 0xBCD60+40*id (0x140C8) |
| +0x48,+0x50 | qwords | 0 - possible intrusive node slot 0 (UNVERIFIED use) |
| +0x58 | node.next | intrusive list node at event+0x58 (AchievementLog list config: index 1, offset 0x58) |
| +0x60 | node.prev | 0 on push (0x067A0) |
| +0x68.. | fields | decoded according to descriptor, see generated field tables |

Vtable: 5 slots; slot0 = sub_06580 (generic dtor), slot1 = sub_015B0, slot2 = sub_015E0,
slot3 = sub_015C0, slot4 = concrete handler (base: `_purecall` at 0x4F320+0x20).
Exceptions: `AchievementPcLoginEvent` slot0 = sub_154E0, `AchievementPcLogoutEvent` slot0 =
sub_15580. Refcount prefix is inherited from `RefCntObject` (vtable 74D60): +0x08 tag,
+0x0c ref, +0x10 optional ref-history pointer (sub_013D0 / sub_066C0 / sub_014C0).

### 3.4 `AchievementEventList` (intrusive FIFO)

Generic list header (embedded in `AchievementLog` at +0x58, created by sub_09AA0):

| off | type | value/use |
|---:|---|---|
| +0x00 | node* | head (oldest) |
| +0x08 | node* | tail (newest) |
| +0x10 | i32 | element count (0x067A0: `count+1`; 0x068A0: reset) |
| +0x14 | i32 | node index within item = 1 (`[rbx+0x6c]=1` at 0x09AED) |
| +0x18 | i64 | node byte offset within item = 0x58 (`[rbx+0x70]=0x58` at 0x09AF4) |

Node layout: `{node* next; node* prev;}` at `item + 0x14*16 + 0x18` = `item+0x58`.
Push (0x067A0): assert node zeroed, AddRef, if head==0 head=tail=node else
`node.next=tail; tail.prev=node; node.prev=0; tail=node; count++`.
Clear (0x068A0): for `node=head; node; node=node.prev` compute `item=node-0x58`, Release(item,
file, line), then zero head/tail/count. The caller wraps push in the outer critical section at
`AchievementLog+0x30` (0x0CD70/0x0CDD4) and calls SetEvent at `+0x78`.

### 3.5 `Pc` object (vtable 8CA38, allocated 0x118 bytes)

| off | type | meaning (site) |
|---:|---|---|
| +0x00 | vptr | Pc::vftable (8CA38). Slots: 0=sub_15730(dtor),1=015B0,2=015E0,3=015C0,4=01650,5=4D190,6=2AFE0,7=15620(GetPcDbId),8=18610(no-op handler) |
| +0x08 | u32 | 10 (tag, 0x15660) |
| +0x0c | i32 | ref count = 1 (0x15663); no second store to it in the ctor - the pseudo-C line `*(u4*)(param_1+0xc)=0` is byte 0x60 on an `undefined8*` (0x15703) |
| +0x10,+0x18 | qwords | 0 |
| +0x20,+0x28,+0x30 | qwords | 0; +0x30 = -1 (`*(u4*)(param_1+6)=0xffffffff` => byte 0x30) |
| +0x34 | u8 | 0 |
| +0x38 | i64 | `tid` (From Pc relogin log `old-tid/new-tid`; set by sub_15850/sub_159B0) |
| +0x40 | i64 | `pcdbid` (log `old-pcdbid/new-pcdbid`; sub_15620 returns it) |
| +0x48 | i64 | `pcid` (log `old-pcid/new-pcid`) |
| +0x50 | ptr | ctor param_2 (owner pointer, UNVERIFIED meaning) |
| +0x58,+0x60 | qwords | 0 |
| +0x68 | reg.begin | vector of register entries, stride 0x18 |
| +0x70 | reg.end | |
| +0x78 | reg.cap | (inferred vector layout from sub_163C0 param_2) |
| +0x88 | done.begin | vector of completed achievements, stride 0x18 |
| +0x90 | done.end | |
| +0x98 | done.cap | (inferred) |
| +0xa8 | reward.begin | vector of reward-step records, stride 0x20 |
| +0xb0 | reward.end | |
| +0xb8 | reward.cap | (inferred) |
| +0xc8 | i32 | total score (starts 0, summed from completed records at +0xae) |
| +0xcc | u16 | cluster id; ctor sentinel 0xffff (0x156E8), overwritten by sub_15850/sub_159B0 |
| +0xce | u8 | register dirty flag (1=insert, 2=update) |
| +0xcf | u8 | completed dirty flag |
| +0xd0 | u8 | reward-step dirty flag |
| +0xd2 | wchar[] | pc name buffer, filled by sub_2A9B0(vtable) with `L"%s"`; allocated length at +0xb4 (0x09AA0 style) |
| +0x114,+0x115,+0x116 | u8,u8,u8 | login flags from PcLogin fields race/sex/job-like values (0x15850 args param_6/7/8) |

Register entry (24 bytes): +0x00 pointer to `RegisterDef` (id at def+8, version at def+0x18,
alias at def+0x10), +0x08 i64 value, +0x14 u8 dirty (1 new, 2 updated).
Completed entry (24 bytes): +0x00 ptr to `AchievementDef` (id at +8, step at +0xa, alias at
+0x10, score at +0xae), +0x08 i64 timestamp, +0x10 alias pointer, +0x14 u8 dirty.
Reward-step entry (32 bytes): +0x00 ptr to `AchievementDef`, +0x08 qword alias, +0x10 u16
reward step, +0x14 u32 job, +0x18 u8 dirty (0x16E90).
`AchievementDef` (data-manager object, read only): +0x08 u16 id, +0x0a u16 step, +0x18 u8
complete_from_client, +0x19 u8 register_ref_empty, +0x20.. register refs (max 5), +0x48..
operator codes, +0x50.. required values, +0xae i16 score (0x169D0/0x16780).

## 4. Externally visible behaviour

### Wire/format strings and boundaries
* Packet command table `data_000AEB60`: [1]=sub_0C160 (hello), [4]=sub_0C590 (ping),
  [6]=sub_0CD70 (achievement event), [8]=sub_0C6C0 (client request), others NULL.
* Field type codes in descriptor: `0=u8(1B)`, `1=u16(2B)`, `2=u32(4B)`, `3=u64(8B)`,
  `4=o16(16B raw, two qwords)`, `5=str(u16 count + 2*count bytes of UTF-16LE)`.
* String decoding (sub_065F0, 0x065F0..0x066B4): for each UTF-16 code unit:
  `0x2C` (`,`) is written as `0x23` (`#`); `0x23` (`#`) is written twice (`##`); all other
  units copied verbatim; NUL appended. Output length = number of wchar_t written, stored at
  `event + field.objOff2` (u16). Allocation `(n*2+1)*2` bytes via memory manager vtable+0x20,
  `L"AchievementEvent.cpp", line 0x26`. On allocation failure returns 0 -> error log.
* Log lines emitted by the parser (all `LogWrite(level=0, L"ParseAchievementEvent.cpp", line, fmt, id, pcdbid, time)`):
  - line 0x1e (30): `L"[achievement-parse], packet decompose failed"` (length < 0x28)
  - line 0x2d (45): `L"[achievement-parse], create event failed; invalid event id, event-id:%d, pcdbid:%I64x, time:%I64d"`
  - line 0x63 (99), same format (event object allocation returned NULL or no case matched)
  - line 0x77 (119)/0x78 (120): `...decompose failed...` (field exceeds packet end; Release at 0x77)
  - line 0x88 (136)/0x89 (137): `...decompose string failed...` (string exceeds packet end)
  - line 0x8e (142)/0x8f (143): `...string allocation failed...` (sub_065F0 returned false)
  Args in the disassembly: `[rsp+0x20]=event id`, `[rsp+0x28]=i64 wire+0x14`, `[rsp+0x30]=i64 wire+0x04` (0x14272/0x142AC).
* `EVENT_*` wide names in the descriptor table (e.g. `L"EVENT_KILLNPC"`, `L"EVENT_PCLOGIN"`)
  are metadata only - not logged by the parser itself.
* Pc log lines (tags/levels/lines are part of the output format):
  - level 1, `Pc.cpp` 0x60: `[pc], relogin, old-pcname:%s, old-pcdbid:0x%I64x, old-pcid:0x%I64x, old-cluster-id:%d, old-tid:0x%I64x, new-pcname:%s, new-pcdbid:0x%I64x, new-pcid:0x%I64x, new-cluster-id:%d, new-tid:0x%I64x`
  - level 1, 0x9b/0xb4/0xbe: `[pc], register update(add)/add(add)` ... (gated by config flag at `*(char*)(*(daemon+0x728)+0x58)`)
  - level 1, 0xe7/0xf3/0xfd: register update(add)/add(set) variants
  - level 1, 0x117/0x122/300: register update(bitwise or)/add(bitwise or)
  - level 0, 0x1cd: `[pc], 0 == nowCompleteStep && -1 == nowRewardStep`
  - level 0, 0x1d8: `[pc], true == record->complete_from_client || 0 == record->register_ref[0]`
  - level 0, 0x1f8: `[pc], false == prevRecord.IsValid(), id:%d, step:%d, job:%d(%d)`
  - level 1, 0x26e/0x27e: `[pc], completed add` / `completed step update`
  - level 0, 0x2ce: `[pc], SendCompleteTakeRewardFail, pcName:%s, pcId:0x%I64x, pcDbId:0x%I64x, achievementId:%d, rewardStep:%d, job:%d, escrowId:0x%I64x, reason:%d, `
* Event-list asserts (level 0 + Assert_FailW), `AchievementEventList.cpp` line 0x1b:
  `== CRASH == [achievement-event-list], cannot pushback item node; item is NULL`;
  line 0x22: `... invalid item node`. RefCnt asserts in sub_068A0 via `RefCntObject.h:0xa7`.

### Event table
The complete event-id -> class -> field-name/type/wire-offset/object-offset table is in the
generated `event_parse_table.md` (same directory; scratch file prefixed `event_parse_`) and is
embedded below for the implementation step. All field names come from the wide strings in the
descriptor field arrays. The `wire offset` column is **relative to the start of the field list**,
which begins at absolute packet offset 0x28 (add 0x28 to get the absolute packet offset).
For type 5 (`str`) `wire size` in the table counts only the 2-byte character-count field; the
actual wire bytes are `2 + 2*count`.

| id | EVENT_* name | achievement class | vtable | sizeof | creator RVA | slot-4 handler RVA | #fields | wire bytes |
|---:|---|---|---|---:|---|---|---:|---:|
| 1001 | EVENT_KILLBOSSNPC | AchievementKillBossNpcEvent | 8B538 | 0xf0 | sub_127F0 | sub_18640 | 25 | 95 |
| 1002 | EVENT_KILLNPC | AchievementKillNpcEvent | 8B568 | 0x70 | sub_127F0 | sub_18900 | 1 | 8 |
| 1003 | EVENT_KILLPC | AchievementKillPcEvent | 8B598 | 0x90 | sub_127F0 | ProcessAchievementEvent_CheckMatchingRule | 10 | 27 |
| 1004 | EVENT_EQUIPITEM | AchievementEquipItemEvent | 8B5C8 | 0x188 | sub_127F0 | sub_18B70 | 36 | 288 |
| 1005 | EVENT_USEGROCERY | AchievementUseGroceryEvent | 8B5F8 | 0x70 | sub_127F0 | sub_19040 | 1 | 8 |
| 1006 | EVENT_EXPANDINVENTORY | AchievementExpandInventoryEvent | 8B628 | 0x70 | sub_127F0 | sub_192F0 | 3 | 3 |
| 1007 | EVENT_QUESTACQUIRE | AchievementQuestAcquireEvent | 8B658 | 0x70 | sub_127F0 | sub_18610 | 1 | 2 |
| 1008 | EVENT_QUESTPROGRESS | AchievementQuestProgressEvent | 8B688 | 0x70 | sub_127F0 | sub_18610 | 2 | 4 |
| 1009 | EVENT_QUESTCOMPLETE | AchievementQuestCompleteEvent | 8B6B8 | 0x70 | sub_127F0 | sub_19310 | 1 | 2 |
| 1010 | EVENT_QUESTDISPOSE | AchievementQuestDisposeEvent | 8B6E8 | 0x70 | sub_127F0 | sub_18610 | 1 | 2 |
| 1011 | EVENT_USESKILLTONPC | AchievementUseSkillToNpcEvent | 8B718 | 0x90 | sub_127F0 | sub_19540 | 6 | 34 |
| 1012 | EVENT_DEFENDNPCSKILL | AchievementDefendNpcSkillEvent | 8B748 | 0xd0 | sub_127F0 | sub_197F0 | 13 | 97 |
| 1013 | EVENT_INCREMENTREGISTERFROMCLIENT | AchievementIncrementRegisterFromClientEvent | 8B778 | ? | sub_0C6C0 | sub_19B90 | 2 | 4 |
| 1014 | EVENT_COMPLETEREQUESTFROMCLIENT | AchievementCompleteRequestFromClientEvent | 8B7A8 | ? | sub_0C6C0 | sub_19C70 | 2 | 4 |
| 1015 | EVENT_PCLEVELUP | AchievementPcLevelUpEvent | 8B7D8 | 0x70 | sub_127F0 | sub_19EB0 | 4 | 6 |
| 1016 | EVENT_PCEXHAUSTION | AchievementPcExhaustionEvent | 8B808 | 0x70 | sub_127F0 | sub_19DC0 | 1 | 1 |
| 1017 | EVENT_PCDEAD | AchievementPcDeadEvent | 8B838 | 0x70 | sub_127F0 | sub_19E20 | 2 | 2 |
| 1019 | EVENT_EXCHANGEFACTIONSCORE | AchievementExchangeFactionScoreEvent | 8B868 | 0x88 | sub_127F0 | sub_1A010 | 6 | 28 |
| 1020 | EVENT_DETACHPOSTATTACHMENT | AchievementDetachPostAttachmentEvent | 8B898 | 0xf8 | sub_127F0 | sub_1A120 | 23 | 137 |
| 1021 | EVENT_TELEPORT | AchievementTeleportEvent | 8B8C8 | 0x70 | sub_127F0 | sub_1A0A0 | 1 | 8 |
| 1022 | EVENT_MANIPULATEENV2 | AchievementManipulateEnv2Event | 8B8F8 | 0x78 | sub_127F0 | sub_19ED0 | 2 | 9 |
| 1023 | EVENT_DUELRESULT | AchievementDuelResultEvent | 8B928 | 0x70 | sub_127F0 | sub_1A640 | 4 | 4 |
| 1024 | EVENT_HELPRESTORATION | AchievementHelpRestorationEvent | 8B958 | 0x78 | sub_127F0 | sub_1A6E0 | 2 | 12 |
| 1025 | EVENT_HELPRESURRECT | AchievementHelpResurrectEvent | 8B988 | 0x78 | sub_127F0 | sub_1A780 | 2 | 12 |
| 1026 | EVENT_GETCONTRIBUTIONSCORE | AchievementGetContributionScoreEvent | 8B9B8 | 0x78 | sub_127F0 | sub_1A820 | 2 | 16 |
| 1027 | EVENT_GIVEFACTIONSCORETOREFINER | AchievementGiveFactionScoreToRefinerEvent | 8B9E8 | 0x78 | sub_127F0 | sub_1AB20 | 2 | 16 |
| 1028 | EVENT_PARTYBATTLERESULT | AchievementPartyBattleResultEvent | 8BA18 | 0x70 | sub_127F0 | sub_1AA40 | 2 | 2 |
| 1029 | EVENT_DUELBOTCHALLENGEATTRACTIONRESULT | AchievementDuelBotChallengeAttractionResultEvent | 8BA48 | 0x70 | sub_127F0 | sub_1AC50 | 1 | 4 |
| 1030 | EVENT_GETFIELDPLAYPOINT | AchievementGetFieldPlayPointEvent | 8BA78 | 0x70 | sub_127F0 | sub_1ACC0 | 1 | 4 |
| 1031 | EVENT_SKILLTRANINGSUBJECTCOMPLETE | AchievementSkillTraningSubjectCompleteEvent | 8BAA8 | 0x70 | sub_127F0 | sub_1AD30 | 1 | 4 |
| 1100 | EVENT_GROWTHITEM | AchievementGrowthItemEvent | 8BAD8 | 0x98 | sub_127F0 | sub_1AE50 | 6 | 44 |
| 1101 | EVENT_AWAKENINGITEM | AchievementAwakeningItemEvent | 8BB08 | 0x98 | sub_127F0 | sub_1B030 | 6 | 41 |
| 1102 | EVENT_ATTACHEQUIPGEMPIECE | AchievementAttachEquipGemPieceEvent | 8BB38 | 0x80 | sub_127F0 | sub_1B1B0 | 5 | 21 |
| 1103 | EVENT_DECOMPOSEITEM | AchievementDecomposeItemEvent | 8BB68 | 0xd8 | sub_127F0 | sub_1B340 | 21 | 108 |
| 1104 | EVENT_ATTACHGEMTOWEAPON | AchievementAttachGemToWeaponEvent | 8BB98 | 0x78 | sub_127F0 | sub_1B6D0 | 2 | 16 |
| 1105 | EVENT_TRANSFORMITEM | AchievementTransformItemEvent | 8BBC8 | 0xe0 | sub_127F0 | sub_1B940 | 22 | 109 |
| 1106 | EVENT_ZERODURABILITY | AchievementZeroDurabilityEvent | 8BBF8 | 0x70 | sub_127F0 | sub_1BD00 | 1 | 8 |
| 1107 | EVENT_REPAIRITEM | AchievementRepairItemEvent | 8BC28 | 0x78 | sub_127F0 | sub_1BDF0 | 3 | 12 |
| 1108 | EVENT_COMPLETETAKEREWARD | AchievementCompleteTakeRewardEvent | 8BC58 | 0x80 | sub_127F0 | sub_182E0 | 5 | 18 |
| 1801 | EVENT_PCLOGIN | AchievementPcLoginEvent | 8BC88 | 0x98 | sub_127F0, sub_15500 | sub_183E0 | 15 | 26 |
| 1802 | EVENT_PCLOGOUT | AchievementPcLogoutEvent | 8BCB8 | 0x80 | sub_127F0, sub_155A0 | sub_185C0 | 2 | 4 |
| 1803 | EVENT_CLUSTERCONNECTED | AchievementClusterConnectedEvent | 8BCE8 | ? | sub_0C160 | sub_18610 | 1 | 2 |
| 1804 | EVENT_CLUSTERDISCONNECTED | AchievementClusterDisconnectedEvent | 8BD18 | ? | sub_086F0, sub_088D0 | sub_18620 | 2 | 4 |
| 1805 | EVENT_DAEMONSTART | AchievementDaemonStartEvent | 8BD48 | ? | AchievementDaemon_Initialize | sub_18610 | 1 | 2 |
| 1806 | EVENT_DAEMONSTOP | AchievementDaemonStopEvent | 8BD78 | ? | sub_026B0 | sub_18610 | 1 | 2 |
| 1807 | EVENT_PCISLOGINED | AchievementPcIsLoginedEvent | 8BDA8 | ? | sub_0D650 | sub_18610 | 1 | 2 |
| 1901 | EVENT_DEBUGCOMMANDADDREGISTER | AchievementDebugCommandAddRegisterEvent | 8BDD8 | 0x78 | sub_127F0 | sub_1A580 | 2 | 10 |
| 1902 | EVENT_DEBUGCOMMANDSETREGISTER | AchievementDebugCommandSetRegisterEvent | 8BE08 | 0x78 | sub_127F0 | sub_1A5D0 | 2 | 10 |
| 1903 | EVENT_DEBUGCOMMANDDELETEACHIEVEMENT | AchievementDebugCommandDeleteAchievementEvent | 8BE38 | 0x70 | sub_127F0 | sub_1A620 | 1 | 2 |
| 1904 | EVENT_DEBUGCOMMANDDELETEALL | AchievementDebugCommandDeleteAllEvent | 8BE68 | 0x70 | sub_127F0 | sub_1A630 | 1 | 2 |

### Field tables

### id 1001 - EVENT_KILLBOSSNPC (25 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | npc | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 12 |
| 1 | pc_first_attacker_dbid | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x00 | 0 |
| 2 | pc_last_attacker_dbid | u64 | 8 | 0x10 | 0x078 (+0x000 for length) | 0x01 | 0 |
| 3 | level | u8  | 1 | 0x18 | 0x080 (+0x000 for length) | 0x02 | 0 |
| 4 | party_type | u8  | 1 | 0x19 | 0x081 (+0x000 for length) | 0x03 | 0 |
| 5 | party_member_count | u8  | 1 | 0x1a | 0x082 (+0x000 for length) | 0x04 | 0 |
| 6 | pc1_pcdbid | u64 | 8 | 0x1b | 0x088 (+0x000 for length) | 0x05 | 0 |
| 7 | pc1_level | u8  | 1 | 0x23 | 0x090 (+0x000 for length) | 0x06 | 0 |
| 8 | pc1_job | u8  | 1 | 0x24 | 0x091 (+0x000 for length) | 0x07 | 0 |
| 9 | pc2_pcdbid | u64 | 8 | 0x25 | 0x098 (+0x000 for length) | 0x08 | 0 |
| 10 | pc2_level | u8  | 1 | 0x2d | 0x0a0 (+0x000 for length) | 0x09 | 0 |
| 11 | pc2_job | u8  | 1 | 0x2e | 0x0a1 (+0x000 for length) | 0x0a | 0 |
| 12 | pc3_pcdbid | u64 | 8 | 0x2f | 0x0a8 (+0x000 for length) | 0x0b | 0 |
| 13 | pc3_level | u8  | 1 | 0x37 | 0x0b0 (+0x000 for length) | 0x0c | 0 |
| 14 | pc3_job | u8  | 1 | 0x38 | 0x0b1 (+0x000 for length) | 0x0d | 0 |
| 15 | pc4_pcdbid | u64 | 8 | 0x39 | 0x0b8 (+0x000 for length) | 0x0e | 0 |
| 16 | pc4_level | u8  | 1 | 0x41 | 0x0c0 (+0x000 for length) | 0x0f | 0 |
| 17 | pc4_job | u8  | 1 | 0x42 | 0x0c1 (+0x000 for length) | 0x10 | 0 |
| 18 | pc5_pcdbid | u64 | 8 | 0x43 | 0x0c8 (+0x000 for length) | 0x11 | 0 |
| 19 | pc5_level | u8  | 1 | 0x4b | 0x0d0 (+0x000 for length) | 0x12 | 0 |
| 20 | pc5_job | u8  | 1 | 0x4c | 0x0d1 (+0x000 for length) | 0x13 | 0 |
| 21 | pc6_pcdbid | u64 | 8 | 0x4d | 0x0d8 (+0x000 for length) | 0x14 | 0 |
| 22 | pc6_level | u8  | 1 | 0x55 | 0x0e0 (+0x000 for length) | 0x15 | 0 |
| 23 | pc6_job | u8  | 1 | 0x56 | 0x0e1 (+0x000 for length) | 0x16 | 0 |
| 24 | npc_combat_sec | u64 | 8 | 0x57 | 0x0e8 (+0x000 for length) | 0x17 | 0 |

### id 1002 - EVENT_KILLNPC (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | npc | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 12 |

### id 1003 - EVENT_KILLPC (10 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | activate_faction | u8  | 1 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | level | u8  | 1 | 0x01 | 0x069 (+0x000 for length) | 0x01 | 0 |
| 2 | skill | u64 | 8 | 0x02 | 0x070 (+0x000 for length) | 0x02 | 0 |
| 3 | killed_pcdbid | u64 | 8 | 0x0a | 0x078 (+0x000 for length) | 0x03 | 0 |
| 4 | killed_activate_faction | u8  | 1 | 0x12 | 0x080 (+0x000 for length) | 0x04 | 0 |
| 5 | killed_level | u8  | 1 | 0x13 | 0x081 (+0x000 for length) | 0x05 | 0 |
| 6 | killed_job | u8  | 1 | 0x14 | 0x082 (+0x000 for length) | 0x06 | 0 |
| 7 | killed_race | u8  | 1 | 0x15 | 0x083 (+0x000 for length) | 0x07 | 0 |
| 8 | killed_sex | u8  | 1 | 0x16 | 0x084 (+0x000 for length) | 0x08 | 0 |
| 9 | zone | u32 | 4 | 0x17 | 0x088 (+0x000 for length) | 0x09 | 0 |

### id 1004 - EVENT_EQUIPITEM (36 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | hand | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | body | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x01 | 0 |
| 2 | ear | u64 | 8 | 0x10 | 0x078 (+0x000 for length) | 0x02 | 0 |
| 3 | eye | u64 | 8 | 0x18 | 0x080 (+0x000 for length) | 0x03 | 0 |
| 4 | head | u64 | 8 | 0x20 | 0x088 (+0x000 for length) | 0x04 | 0 |
| 5 | finger | u64 | 8 | 0x28 | 0x090 (+0x000 for length) | 0x05 | 0 |
| 6 | neck | u64 | 8 | 0x30 | 0x098 (+0x000 for length) | 0x06 | 0 |
| 7 | gem1 | u64 | 8 | 0x38 | 0x0a0 (+0x000 for length) | 0x07 | 0 |
| 8 | gem2 | u64 | 8 | 0x40 | 0x0a8 (+0x000 for length) | 0x08 | 0 |
| 9 | gem3 | u64 | 8 | 0x48 | 0x0b0 (+0x000 for length) | 0x09 | 0 |
| 10 | gem4 | u64 | 8 | 0x50 | 0x0b8 (+0x000 for length) | 0x0a | 0 |
| 11 | gem5 | u64 | 8 | 0x58 | 0x0c0 (+0x000 for length) | 0x0b | 0 |
| 12 | gem6 | u64 | 8 | 0x60 | 0x0c8 (+0x000 for length) | 0x0c | 0 |
| 13 | gem7 | u64 | 8 | 0x68 | 0x0d0 (+0x000 for length) | 0x0d | 0 |
| 14 | gem8 | u64 | 8 | 0x70 | 0x0d8 (+0x000 for length) | 0x0e | 0 |
| 15 | wrist | u64 | 8 | 0x78 | 0x0e0 (+0x000 for length) | 0x0f | 0 |
| 16 | waist | u64 | 8 | 0x80 | 0x0e8 (+0x000 for length) | 0x10 | 0 |
| 17 | body_attach | u64 | 8 | 0x88 | 0x0f0 (+0x000 for length) | 0x11 | 0 |
| 18 | summoned_body | u64 | 8 | 0x90 | 0x0f8 (+0x000 for length) | 0x12 | 0 |
| 19 | summoned_head | u64 | 8 | 0x98 | 0x100 (+0x000 for length) | 0x13 | 0 |
| 20 | summoned_attach | u64 | 8 | 0xa0 | 0x108 (+0x000 for length) | 0x14 | 0 |
| 21 | soul | u64 | 8 | 0xa8 | 0x110 (+0x000 for length) | 0x15 | 0 |
| 22 | preset_gem1 | u64 | 8 | 0xb0 | 0x118 (+0x000 for length) | 0x16 | 0 |
| 23 | preset_gem2 | u64 | 8 | 0xb8 | 0x120 (+0x000 for length) | 0x17 | 0 |
| 24 | preset_gem3 | u64 | 8 | 0xc0 | 0x128 (+0x000 for length) | 0x18 | 0 |
| 25 | preset_gem4 | u64 | 8 | 0xc8 | 0x130 (+0x000 for length) | 0x19 | 0 |
| 26 | preset_gem5 | u64 | 8 | 0xd0 | 0x138 (+0x000 for length) | 0x1a | 0 |
| 27 | preset_gem6 | u64 | 8 | 0xd8 | 0x140 (+0x000 for length) | 0x1b | 0 |
| 28 | preset_gem7 | u64 | 8 | 0xe0 | 0x148 (+0x000 for length) | 0x1c | 0 |
| 29 | preset_gem8 | u64 | 8 | 0xe8 | 0x150 (+0x000 for length) | 0x1d | 0 |
| 30 | soul_2 | u64 | 8 | 0xf0 | 0x158 (+0x000 for length) | 0x1e | 0 |
| 31 | gloves | u64 | 8 | 0xf8 | 0x160 (+0x000 for length) | 0x1f | 0 |
| 32 | pet_1 | u64 | 8 | 0x100 | 0x168 (+0x000 for length) | 0x20 | 0 |
| 33 | pet_2 | u64 | 8 | 0x108 | 0x170 (+0x000 for length) | 0x21 | 0 |
| 34 | rune_1 | u64 | 8 | 0x110 | 0x178 (+0x000 for length) | 0x22 | 0 |
| 35 | rune_2 | u64 | 8 | 0x118 | 0x180 (+0x000 for length) | 0x23 | 0 |

### id 1005 - EVENT_USEGROCERY (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | item | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 10 |

### id 1006 - EVENT_EXPANDINVENTORY (3 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | inventory | u8  | 1 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | depot | u8  | 1 | 0x01 | 0x069 (+0x000 for length) | 0x01 | 0 |
| 2 | wardrobe | u8  | 1 | 0x02 | 0x06a (+0x000 for length) | 0x02 | 0 |

### id 1007 - EVENT_QUESTACQUIRE (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | quest | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 13 |

### id 1008 - EVENT_QUESTPROGRESS (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | quest | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 13 |
| 1 | mission_step | u16 | 2 | 0x02 | 0x06a (+0x000 for length) | 0x00 | 0 |

### id 1009 - EVENT_QUESTCOMPLETE (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | quest | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 13 |

### id 1010 - EVENT_QUESTDISPOSE (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | quest | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 13 |

### id 1011 - EVENT_USESKILLTONPC (6 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | skill_key | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 14 |
| 1 | target_npc | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x29 | 12 |
| 2 | effect_attribute1 | u64 | 8 | 0x10 | 0x078 (+0x000 for length) | 0x00 | 0 |
| 3 | effect_attribute2 | u64 | 8 | 0x18 | 0x080 (+0x000 for length) | 0x01 | 0 |
| 4 | is_critical | u8  | 1 | 0x20 | 0x088 (+0x000 for length) | 0x02 | 0 |
| 5 | is_dead | u8  | 1 | 0x21 | 0x089 (+0x000 for length) | 0x03 | 0 |

### id 1012 - EVENT_DEFENDNPCSKILL (13 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | caster_npc | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 12 |
| 1 | npc_skill | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x29 | 14 |
| 2 | skill_result | u8  | 1 | 0x10 | 0x078 (+0x000 for length) | 0x00 | 0 |
| 3 | skill_key_01 | u64 | 8 | 0x11 | 0x080 (+0x000 for length) | 0x32 | 14 |
| 4 | skill_key_02 | u64 | 8 | 0x19 | 0x088 (+0x000 for length) | 0x33 | 14 |
| 5 | skill_key_03 | u64 | 8 | 0x21 | 0x090 (+0x000 for length) | 0x34 | 14 |
| 6 | skill_key_04 | u64 | 8 | 0x29 | 0x098 (+0x000 for length) | 0x35 | 14 |
| 7 | skill_key_05 | u64 | 8 | 0x31 | 0x0a0 (+0x000 for length) | 0x36 | 14 |
| 8 | skill_key_06 | u64 | 8 | 0x39 | 0x0a8 (+0x000 for length) | 0x37 | 14 |
| 9 | skill_key_07 | u64 | 8 | 0x41 | 0x0b0 (+0x000 for length) | 0x38 | 14 |
| 10 | skill_key_08 | u64 | 8 | 0x49 | 0x0b8 (+0x000 for length) | 0x39 | 14 |
| 11 | skill_key_09 | u64 | 8 | 0x51 | 0x0c0 (+0x000 for length) | 0x3a | 14 |
| 12 | skill_key_10 | u64 | 8 | 0x59 | 0x0c8 (+0x000 for length) | 0x3b | 14 |

### id 1013 - EVENT_INCREMENTREGISTERFROMCLIENT (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | register_id | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | register_value | u16 | 2 | 0x02 | 0x06a (+0x000 for length) | 0x01 | 0 |

### id 1014 - EVENT_COMPLETEREQUESTFROMCLIENT (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | achievement_id | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | achievement_step | u16 | 2 | 0x02 | 0x06a (+0x000 for length) | 0x01 | 0 |

### id 1015 - EVENT_PCLEVELUP (4 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | faction | u8  | 1 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | faction2 | u8  | 1 | 0x01 | 0x069 (+0x000 for length) | 0x01 | 0 |
| 2 | level | u16 | 2 | 0x02 | 0x06a (+0x000 for length) | 0x02 | 0 |
| 3 | mastery_level | u16 | 2 | 0x04 | 0x06c (+0x000 for length) | 0x03 | 0 |

### id 1016 - EVENT_PCEXHAUSTION (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | dummy | u8  | 1 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |

### id 1017 - EVENT_PCDEAD (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | timeout | u8  | 1 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | restoration | u8  | 1 | 0x01 | 0x069 (+0x000 for length) | 0x01 | 0 |

### id 1019 - EVENT_EXCHANGEFACTIONSCORE (6 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | npc_key | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 12 |
| 1 | faction_score | u32 | 4 | 0x08 | 0x070 (+0x000 for length) | 0x00 | 0 |
| 2 | old_faction_reputation | u32 | 4 | 0x0c | 0x074 (+0x000 for length) | 0x01 | 0 |
| 3 | new_faction_reputation | u32 | 4 | 0x10 | 0x078 (+0x000 for length) | 0x02 | 0 |
| 4 | old_faction_level | u32 | 4 | 0x14 | 0x07c (+0x000 for length) | 0x03 | 0 |
| 5 | new_faction_level | u32 | 4 | 0x18 | 0x080 (+0x000 for length) | 0x04 | 0 |

### id 1020 - EVENT_DETACHPOSTATTACHMENT (23 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | item_key_01 | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 10 |
| 1 | item_key_02 | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x29 | 10 |
| 2 | item_key_03 | u64 | 8 | 0x10 | 0x078 (+0x000 for length) | 0x2a | 10 |
| 3 | item_key_04 | u64 | 8 | 0x18 | 0x080 (+0x000 for length) | 0x2b | 10 |
| 4 | item_key_05 | u64 | 8 | 0x20 | 0x088 (+0x000 for length) | 0x2c | 10 |
| 5 | item_key_06 | u64 | 8 | 0x28 | 0x090 (+0x000 for length) | 0x2d | 10 |
| 6 | item_key_07 | u64 | 8 | 0x30 | 0x098 (+0x000 for length) | 0x2e | 10 |
| 7 | item_key_08 | u64 | 8 | 0x38 | 0x0a0 (+0x000 for length) | 0x2f | 10 |
| 8 | item_key_09 | u64 | 8 | 0x40 | 0x0a8 (+0x000 for length) | 0x30 | 10 |
| 9 | item_key_10 | u64 | 8 | 0x48 | 0x0b0 (+0x000 for length) | 0x31 | 10 |
| 10 | item_count_01 | u32 | 4 | 0x50 | 0x0b8 (+0x000 for length) | 0x00 | 0 |
| 11 | item_count_02 | u32 | 4 | 0x54 | 0x0bc (+0x000 for length) | 0x01 | 0 |
| 12 | item_count_03 | u32 | 4 | 0x58 | 0x0c0 (+0x000 for length) | 0x02 | 0 |
| 13 | item_count_04 | u32 | 4 | 0x5c | 0x0c4 (+0x000 for length) | 0x03 | 0 |
| 14 | item_count_05 | u32 | 4 | 0x60 | 0x0c8 (+0x000 for length) | 0x04 | 0 |
| 15 | item_count_06 | u32 | 4 | 0x64 | 0x0cc (+0x000 for length) | 0x05 | 0 |
| 16 | item_count_07 | u32 | 4 | 0x68 | 0x0d0 (+0x000 for length) | 0x06 | 0 |
| 17 | item_count_08 | u32 | 4 | 0x6c | 0x0d4 (+0x000 for length) | 0x07 | 0 |
| 18 | item_count_09 | u32 | 4 | 0x70 | 0x0d8 (+0x000 for length) | 0x08 | 0 |
| 19 | item_count_10 | u32 | 4 | 0x74 | 0x0dc (+0x000 for length) | 0x09 | 0 |
| 20 | delivery_reason | u8  | 1 | 0x78 | 0x0e0 (+0x000 for length) | 0x14 | 0 |
| 21 | money | u64 | 8 | 0x79 | 0x0e8 (+0x000 for length) | 0x15 | 0 |
| 22 | hint1 | u64 | 8 | 0x81 | 0x0f0 (+0x000 for length) | 0x16 | 0 |

### id 1021 - EVENT_TELEPORT (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | teleport | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 19 |

### id 1022 - EVENT_MANIPULATEENV2 (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | env2_key | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 21 |
| 1 | env2_state | u8  | 1 | 0x08 | 0x070 (+0x000 for length) | 0x00 | 0 |

### id 1023 - EVENT_DUELRESULT (4 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | duel_type | u8  | 1 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | duel_result | u8  | 1 | 0x01 | 0x069 (+0x000 for length) | 0x01 | 0 |
| 2 | duel_solo_grade | u8  | 1 | 0x02 | 0x06a (+0x000 for length) | 0x02 | 0 |
| 3 | duel_team_grade | u8  | 1 | 0x03 | 0x06b (+0x000 for length) | 0x03 | 0 |

### id 1024 - EVENT_HELPRESTORATION (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | target_pcdbid | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | zone | u32 | 4 | 0x08 | 0x070 (+0x000 for length) | 0x01 | 0 |

### id 1025 - EVENT_HELPRESURRECT (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | target_pcdbid | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | zone | u32 | 4 | 0x08 | 0x070 (+0x000 for length) | 0x01 | 0 |

### id 1026 - EVENT_GETCONTRIBUTIONSCORE (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | npc_key | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 12 |
| 1 | contribution_score | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x01 | 0 |

### id 1027 - EVENT_GIVEFACTIONSCORETOREFINER (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | env2 | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 21 |
| 1 | faction_score | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x01 | 0 |

### id 1028 - EVENT_PARTYBATTLERESULT (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | party_battle_type | u8  | 1 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | party_battle_result | u8  | 1 | 0x01 | 0x069 (+0x000 for length) | 0x01 | 0 |

### id 1029 - EVENT_DUELBOTCHALLENGEATTRACTIONRESULT (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | finished_floor | u32 | 4 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |

### id 1030 - EVENT_GETFIELDPLAYPOINT (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | field_play_point | u32 | 4 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |

### id 1031 - EVENT_SKILLTRANINGSUBJECTCOMPLETE (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | skill_training_room_subject_id | u32 | 4 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |

### id 1100 - EVENT_GROWTHITEM (6 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | seed_item_before_key | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 10 |
| 1 | seed_item_after_key | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x29 | 10 |
| 2 | feed_item_key | u64 | 8 | 0x10 | 0x078 (+0x000 for length) | 0x2a | 10 |
| 3 | bm_item_key | u64 | 8 | 0x18 | 0x080 (+0x000 for length) | 0x2b | 10 |
| 4 | exp | u32 | 4 | 0x20 | 0x088 (+0x000 for length) | 0x00 | 0 |
| 5 | money | u64 | 8 | 0x24 | 0x090 (+0x000 for length) | 0x01 | 0 |

### id 1101 - EVENT_AWAKENINGITEM (6 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | seed_item_before_key | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 10 |
| 1 | seed_item_after_key | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x29 | 10 |
| 2 | feed_item_key | u64 | 8 | 0x10 | 0x078 (+0x000 for length) | 0x2a | 10 |
| 3 | bm_item_key | u64 | 8 | 0x18 | 0x080 (+0x000 for length) | 0x2b | 10 |
| 4 | result | u8  | 1 | 0x20 | 0x088 (+0x000 for length) | 0x00 | 0 |
| 5 | money | u64 | 8 | 0x21 | 0x090 (+0x000 for length) | 0x01 | 0 |

### id 1102 - EVENT_ATTACHEQUIPGEMPIECE (5 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | primary_item_key | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 10 |
| 1 | secondary_item_key | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x29 | 10 |
| 2 | item_ability | u8  | 1 | 0x10 | 0x078 (+0x000 for length) | 0x00 | 0 |
| 3 | revealed_value | u16 | 2 | 0x11 | 0x07a (+0x000 for length) | 0x01 | 0 |
| 4 | potential_value | u16 | 2 | 0x13 | 0x07c (+0x000 for length) | 0x02 | 0 |

### id 1103 - EVENT_DECOMPOSEITEM (21 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | result_01 | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 10 |
| 1 | result_02 | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x29 | 10 |
| 2 | result_03 | u64 | 8 | 0x10 | 0x078 (+0x000 for length) | 0x2a | 10 |
| 3 | result_04 | u64 | 8 | 0x18 | 0x080 (+0x000 for length) | 0x2b | 10 |
| 4 | result_05 | u64 | 8 | 0x20 | 0x088 (+0x000 for length) | 0x2c | 10 |
| 5 | result_06 | u64 | 8 | 0x28 | 0x090 (+0x000 for length) | 0x2d | 10 |
| 6 | result_07 | u64 | 8 | 0x30 | 0x098 (+0x000 for length) | 0x2e | 10 |
| 7 | result_08 | u64 | 8 | 0x38 | 0x0a0 (+0x000 for length) | 0x2f | 10 |
| 8 | result_09 | u64 | 8 | 0x40 | 0x0a8 (+0x000 for length) | 0x30 | 10 |
| 9 | result_10 | u64 | 8 | 0x48 | 0x0b0 (+0x000 for length) | 0x31 | 10 |
| 10 | result_count_01 | u16 | 2 | 0x50 | 0x0b8 (+0x000 for length) | 0x00 | 0 |
| 11 | result_count_02 | u16 | 2 | 0x52 | 0x0ba (+0x000 for length) | 0x01 | 0 |
| 12 | result_count_03 | u16 | 2 | 0x54 | 0x0bc (+0x000 for length) | 0x02 | 0 |
| 13 | result_count_04 | u16 | 2 | 0x56 | 0x0be (+0x000 for length) | 0x03 | 0 |
| 14 | result_count_05 | u16 | 2 | 0x58 | 0x0c0 (+0x000 for length) | 0x04 | 0 |
| 15 | result_count_06 | u16 | 2 | 0x5a | 0x0c2 (+0x000 for length) | 0x05 | 0 |
| 16 | result_count_07 | u16 | 2 | 0x5c | 0x0c4 (+0x000 for length) | 0x06 | 0 |
| 17 | result_count_08 | u16 | 2 | 0x5e | 0x0c6 (+0x000 for length) | 0x07 | 0 |
| 18 | result_count_09 | u16 | 2 | 0x60 | 0x0c8 (+0x000 for length) | 0x08 | 0 |
| 19 | result_count_10 | u16 | 2 | 0x62 | 0x0ca (+0x000 for length) | 0x09 | 0 |
| 20 | decompose_item_key | u64 | 8 | 0x64 | 0x0d0 (+0x000 for length) | 0x3b | 10 |

### id 1104 - EVENT_ATTACHGEMTOWEAPON (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | weapon_item_key | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 10 |
| 1 | gem_item_key | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x29 | 10 |

### id 1105 - EVENT_TRANSFORMITEM (22 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | result_01 | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 10 |
| 1 | result_02 | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x29 | 10 |
| 2 | result_03 | u64 | 8 | 0x10 | 0x078 (+0x000 for length) | 0x2a | 10 |
| 3 | result_04 | u64 | 8 | 0x18 | 0x080 (+0x000 for length) | 0x2b | 10 |
| 4 | result_05 | u64 | 8 | 0x20 | 0x088 (+0x000 for length) | 0x2c | 10 |
| 5 | result_06 | u64 | 8 | 0x28 | 0x090 (+0x000 for length) | 0x2d | 10 |
| 6 | result_07 | u64 | 8 | 0x30 | 0x098 (+0x000 for length) | 0x2e | 10 |
| 7 | result_08 | u64 | 8 | 0x38 | 0x0a0 (+0x000 for length) | 0x2f | 10 |
| 8 | result_09 | u64 | 8 | 0x40 | 0x0a8 (+0x000 for length) | 0x30 | 10 |
| 9 | result_10 | u64 | 8 | 0x48 | 0x0b0 (+0x000 for length) | 0x31 | 10 |
| 10 | result_count_01 | u16 | 2 | 0x50 | 0x0b8 (+0x000 for length) | 0x00 | 0 |
| 11 | result_count_02 | u16 | 2 | 0x52 | 0x0ba (+0x000 for length) | 0x01 | 0 |
| 12 | result_count_03 | u16 | 2 | 0x54 | 0x0bc (+0x000 for length) | 0x02 | 0 |
| 13 | result_count_04 | u16 | 2 | 0x56 | 0x0be (+0x000 for length) | 0x03 | 0 |
| 14 | result_count_05 | u16 | 2 | 0x58 | 0x0c0 (+0x000 for length) | 0x04 | 0 |
| 15 | result_count_06 | u16 | 2 | 0x5a | 0x0c2 (+0x000 for length) | 0x05 | 0 |
| 16 | result_count_07 | u16 | 2 | 0x5c | 0x0c4 (+0x000 for length) | 0x06 | 0 |
| 17 | result_count_08 | u16 | 2 | 0x5e | 0x0c6 (+0x000 for length) | 0x07 | 0 |
| 18 | result_count_09 | u16 | 2 | 0x60 | 0x0c8 (+0x000 for length) | 0x08 | 0 |
| 19 | result_count_10 | u16 | 2 | 0x62 | 0x0ca (+0x000 for length) | 0x09 | 0 |
| 20 | recipe_key | u64 | 8 | 0x64 | 0x0d0 (+0x000 for length) | 0x32 | 11 |
| 21 | transform_result | u8  | 1 | 0x6c | 0x0d8 (+0x000 for length) | 0x0a | 0 |

### id 1106 - EVENT_ZERODURABILITY (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | item_key | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 10 |

### id 1107 - EVENT_REPAIRITEM (3 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | item_key | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 10 |
| 1 | old_durability | u16 | 2 | 0x08 | 0x070 (+0x000 for length) | 0x00 | 0 |
| 2 | new_durability | u16 | 2 | 0x0a | 0x072 (+0x000 for length) | 0x01 | 0 |

### id 1108 - EVENT_COMPLETETAKEREWARD (5 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | escrow_id | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | id | u16 | 2 | 0x08 | 0x070 (+0x000 for length) | 0x01 | 0 |
| 2 | step | u16 | 2 | 0x0a | 0x072 (+0x000 for length) | 0x02 | 0 |
| 3 | job | u16 | 2 | 0x0c | 0x074 (+0x000 for length) | 0x03 | 0 |
| 4 | net_error | u32 | 4 | 0x0e | 0x078 (+0x000 for length) | 0x04 | 0 |

### id 1801 - EVENT_PCLOGIN (15 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | worldId | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | level | u16 | 2 | 0x02 | 0x06a (+0x000 for length) | 0x01 | 0 |
| 2 | mastery_level | u16 | 2 | 0x04 | 0x06c (+0x000 for length) | 0x02 | 0 |
| 3 | faction | u8  | 1 | 0x06 | 0x06e (+0x000 for length) | 0x03 | 0 |
| 4 | faction2 | u8  | 1 | 0x07 | 0x06f (+0x000 for length) | 0x04 | 0 |
| 5 | inventory | u8  | 1 | 0x08 | 0x070 (+0x000 for length) | 0x05 | 0 |
| 6 | depot | u8  | 1 | 0x09 | 0x071 (+0x000 for length) | 0x06 | 0 |
| 7 | wardrobe | u8  | 1 | 0x0a | 0x072 (+0x000 for length) | 0x07 | 0 |
| 8 | race | u8  | 1 | 0x0b | 0x073 (+0x000 for length) | 0x08 | 0 |
| 9 | sex | u8  | 1 | 0x0c | 0x074 (+0x000 for length) | 0x09 | 0 |
| 10 | job | u8  | 1 | 0x0d | 0x075 (+0x000 for length) | 0x0a | 0 |
| 11 | pcid | u64 | 8 | 0x0e | 0x078 (+0x000 for length) | 0x0b | 0 |
| 12 | duel_solo_grade | u8  | 1 | 0x16 | 0x080 (+0x000 for length) | 0x0c | 0 |
| 13 | duel_team_grade | u8  | 1 | 0x17 | 0x081 (+0x000 for length) | 0x0d | 0 |
| 14 | pcname | str | 2 | 0x18 | 0x088 (+0x090 for length) | 0x28 | 0 |

### id 1802 - EVENT_PCLOGOUT (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | worldId | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | pcname | str | 2 | 0x02 | 0x070 (+0x078 for length) | 0x28 | 0 |

### id 1803 - EVENT_CLUSTERCONNECTED (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | dummy | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |

### id 1804 - EVENT_CLUSTERDISCONNECTED (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | disconnected_all | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | thread_id | u16 | 2 | 0x02 | 0x06a (+0x000 for length) | 0x01 | 0 |

### id 1805 - EVENT_DAEMONSTART (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | dummy | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |

### id 1806 - EVENT_DAEMONSTOP (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | dummy | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |

### id 1807 - EVENT_PCISLOGINED (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | logined | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |

### id 1901 - EVENT_DEBUGCOMMANDADDREGISTER (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | register_id | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | register_value | u64 | 8 | 0x02 | 0x070 (+0x000 for length) | 0x01 | 0 |

### id 1902 - EVENT_DEBUGCOMMANDSETREGISTER (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | register_id | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | register_value | u64 | 8 | 0x02 | 0x070 (+0x000 for length) | 0x01 | 0 |

### id 1903 - EVENT_DEBUGCOMMANDDELETEACHIEVEMENT (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | achievement_id | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |

### id 1904 - EVENT_DEBUGCOMMANDDELETEALL (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | dummy | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
Events 1803-1807 and 1013/1014 have descriptors but are **not** created by sub_127F0; their
creators are: sub_0C160 (ClusterConnected), sub_086F0/sub_088D0 (ClusterDisconnected),
sub_01D00 (DaemonStart), sub_026B0 (DaemonStop), sub_0D650 (PcIsLogined),
sub_0C6C0 (IncrementRegister/CompleteRequestFromClient). Their sizes are UNVERIFIED here.

## 5. Algorithms

### 5.1 ParseAchievementEvent_CreateFromPacket (sub_127F0)
```
PacketBuffer* pb; short* p = (short*)pb[1];             // 0x127FB
u16 len = p[0];
if (len - 2 < 0x26) { LOG(0,30,"packet decompose failed"); return null; }
// wire: time = *(i64*)(p+2), tid = *(i64*)(p+6), pcdbid = *(i64*)(p+0xa),
//       unknown = *(i64*)(p+0xe), id = p[0x12], cluster = p[0x13], fields start p+0x14
if (id > 0x770) goto invalid_id;
desc = (Desc*)(0xBCD60 + id*40);
if (!desc) goto invalid_id;
// switch: id==0x709 => PcLogin (size 0x98);
//         id>0x709: 0x70a PcLogout(0x80), 0x76d..0x770 debug events(0x70/0x78);
//         else jump table 0x142DC indexed via byte table 0x14374 for id 0x3e9..0x454
obj = (Event*)memoryManager->alloc(vtable_mm, size, L"ParseAchievementEvent.cpp", line);
if (!obj) goto invalid_id;                              // line 99
obj->tag=10; obj->ref=1; zero +0x10..+0x60;
obj->vptr = &AchievementEvent::vftable;
++global_event_counter[0xB77C0]; ++global_event_counter[0xB7800];
obj->vptr = concrete_vtable;                           // from RTTI table
obj->time=wire+4; obj->tid=wire+0xc; obj->pcdbid=wire+0x14; obj->unknown=wire+0x1c;
obj->id=id; obj->cluster=wire+0x26; obj->desc=desc;
field = (Field*)(desc->fields + 0x18); src = p+0x14;
for (i=0; i<desc->N; i++, field=(Field*)((char*)field+0x20)) {
    dst = (char*)obj + field->objOff;
    if (end < src + field->wireSize) { Release(obj,0x77); LOG(0,120,"...decompose failed..."); return null; }
    switch (field->type) {
      case 0: *(u8*)dst = *src++; break;
      case 1: *(u16*)dst = *(u16*)src; src+=2; break;
      case 2: *(u32*)dst = *(u32*)src; src+=4; break;
      case 3: *(u64*)dst = *(u64*)src; src+=8; break;
      case 4: *(u64*)dst=*(u64*)src; *(u64*)(dst+8)=*(u64*)(src+8); src+=16; break;
      case 5: n=*(i16*)src; src+=2; len2=0;
              if (end < src + 2*n) { Release(obj,0x88); LOG(0,137,"...decompose string failed..."); return null; }
              if (!AchievementEvent_DecodeString(src,n,(wchar_t**)dst,&len2)) {
                  Release(obj,0x8e); LOG(0,143,"...string allocation failed..."); return null; }
              *(u16*)((char*)obj+field->objOff2) = len2;
              src += 2*n; break;
    }
}
return obj;
```
Notes: the bounds check uses `field.wireSize`, and for type 5 `wireSize=2`, so the explicit
`src+2*n` check (0x1413F) protects the string body. Object memory is not otherwise zeroed by
the parser beyond the common fields; the allocator is assumed to zero (UNVERIFIED).

### 5.2 List push / clear (sub_067A0 / sub_068A0)
See section 3.4; push holds AddRef and appends at tail; clear walks via `prev` and releases.

### 5.3 Pc lifecycle
```
Pc* Pc::ctor(Pc* p, owner):                         // 0x15660
    p->tag=10; p->ref=1; zero +0x10..+0xb0; p->vptr=Pc; p->timer=-1;
    zero +0xcc/+0xce/+0xcf/+0xd0,+0x114..+0x116; ++counters[0xB7980/0xB79C0];
bool Pc::Load(Pc* p, u64 tid, u64 pcdbid, wchar_t* pcid, wchar_t* name,
              u8 race, u8 sex, u8 job, u16 cluster):          // 0x15850
    p->tid=tid; p->pcdbid=pcdbid; p->pcid=pcid; p->cluster=cluster;
    StringBuilder_Set(p+0xd2, L"%s", name);
    p->race=race (+0x114); p->sex=sex (+0x115); p->job=job (+0x116); p->score=0;
    if (!sub_2D70(tid, pcdbid, pcid, name, job, cluster, &p->reg)) return false;
    if (!sub_34F0(pcdbid, job, &p->done, &p->reward)) return false;
    p->score = sum of done[i].def->score;
```
`Pc::AddRegister` (0x15B20): linear search of the 0x18-byte register vector by
`def->id`; if missing: insert with value 0 (clamped `if (def->max && def->max < value)`),
set dirty 1; if present: `old=val; val+=delta; if (def->max && def->max<=val) val=def->max;
if (val<0) val=0; if (val!=old && dirty!=1 && def has alias) { dirty=2; Pc.dirtyRegs=1; }`;
then for up to 8 register references call sub_0169D0(now, def) (0x15B20:0x116-0x126).
`SetRegister` (0x15E40) and `OrRegister` (0x160E0) follow the same shape with `=` and `|=`.
`Pc::OnCompletedStep` (0x169D0): checks completion validity, register thresholds via
operators 1=<,2=>,3=mask, inserts or updates a 0x18-byte completed entry (dirty 1/2),
adjusts `score` by the def's score field, then for up to 5 register refs may call
sub_015E40 with delta 0, sets dirty +0xcf and optionally sends a packet via sub_025d60
with format `"hsqqqhhhc"`.
`Pc::SetRewardStep` (0x16E90): finds/creates a 0x20-byte entry in +0xa8, sets step (+0x10),
alias (+0x08), job (+0x14), dirty 2 at +0x18, and flag +0xd0 = 1.
`Pc::CollectDirtyRegisters/Completed` (0x163C0/0x16540) copy pointers of dirty entries into
the caller's parameter vectors for the stored procedures, then clear the dirty bytes.

## 6. Constants, enums, result codes, strings

* Event ids: 0x3e9..0x411 (1001-1031 with 1018 absent), 0x44c..0x454 (1100-1108),
  0x709..0x70a (1801-1802), 0x76d..0x770 (1901-1904). Extra descriptor ids 1013/1014 and
  1803..1807 are internal. Max accepted id = 0x770 (0x1288B).
* Switch index range: `id-0x3e9 <= 0x6b` (0x128F3/0x128FC), jump table at 0x142DC, byte
  index table at 0x14374, field-type jump table at 0x143E0.
* Field type enum: 0 u8, 1 u16, 2 u32, 3 u64, 4 16-byte block, 5 UTF-16 string.
* Minimum packet payload after 4-byte header: 0x26 (38) bytes; total minimum packet = 0x28.
* Memory manager vtable slots: +0x18 = `new(size,file,line)`; +0x20 = allocation for strings;
  +0x38 = deallocation (file,line); sizeof from case allocations = 0x70..0x188.
* Global counters: 0xB77C0 (live event objects), 0xB7800 (events created), 0xB7980 (live Pcs),
  0xB79C0 (Pcs created). Incremented under `LOCK()` (`lock inc`) in the ctor cases.
* Tag values: event/Pc `+0x08 = 10`; `RefCntObject` dtor ORs it with 0xf0.
* Config flag controlling register-change logs: `*(char*)(*(daemon+0x728)+0x58)`.
* Result codes of `Pc::CheckCanCompleteStep` (0x16780): 0 = proceed, 5 = invalid record/
  precondition failure, 7 = already complete from client, 8 = reward step <= now step,
  9 = retry next step (UNVERIFIED names; values read at 0x569/0x574/0x577/0x57D/0x605/0x612).

## 7. Interfaces used from / provided to other subsystems

* **From network**: game-channel packet command 6 (sub_0B0C0 -> table 0xAEB60 -> sub_0CD70).
* **To event processing**: sub_0CD70 pushes into AchievementLog's list (+0x58), signals event
  handle (+0x78); consumer is `AchievementEventThread` (vtable 78ED0) whose slot-3 process
  function sub_07220 / sub_06D90 pops and dispatches events (slot 4 handler on the event).
* **Ref counting**: sub_066C0 AddRef / sub_014C0 Release; ref-history hook at +0x10;
  deletion only through vtable slot 0 (sub_06580, sub_154E0, sub_15580, sub_15730).
* **Data manager**: descriptor table `EVENT_*` names and field names; `RegisterDef` /
  `AchievementDef` objects referenced by Pc vectors.
* **Database**: sub_02D70 and sub_034F0 called by Pc::Load; dirty vectors consumed by
  sub_163C0 / sub_16540 (owning code in AchievementDB.cpp).
* **Session/reply**: Pc::ComposePacketFields (sub_15630) -> Packet_ComposeAt (sub_1D4C0);
  senders sub_17120 / sub_176A0; failure logged by sub_17030.
* **Strategies**: sub_18160/0x18060/0x18230 (called from PcLogin handler sub_183E0) consume
  PcLogin fields worldId/level/mastery/faction/race/sex/job (UNVERIFIED detail, handler agent).

## 8. Differences from the ranking reconstruction

The parser, descriptor table, event classes and Pc are application-specific: no counterpart in
the RankingDaemon reconstruction (n/a). Shared framework pieces verified here match the
ranking model: packet header `[u16 len][u16 cmd]`; `Packet_ComposeAt` (ranking sub_2C560) =
sub_1D4C0; intrusive list/CS patterns; memory-manager `new(file,line)` at slot +0x18.
Difference: this build's logging macro has no tag/__FUNCTION__ argument; tags are baked into
format strings; the `AchievementSessionHandler.cpp` line numbers (0x2ca, 0x2ce) belong to this
build only.

## 9. Open questions / UNVERIFIED

1. Meaning of the three wire header qwords: +0x0c -> event+0x20 is `tid` (Pc log), +0x14 ->
   +0x28 is `pcdbid`, +0x04 -> +0x18 is `time`; **+0x1c -> event+0x30 is UNVERIFIED** (no reader
   found). Note the source-level log arguments are `pcdbid = wire+0x14`, `time = wire+0x04`
   (0x14272/0x142AC), which is the reverse of what the field names suggests at first glance.
2. Interpretation of field descriptor bytes "A" (0x0c) and "B" (0x1c); likely key-table ids;
   the parser itself ignores both.
3. Purpose of descriptor `+0x08` pointer (auxiliary pointer table, sometimes -1).
4. `Pc+0x50` (ctor argument) - probably an owner/session pointer; UNVERIFIED.
5. Exact sizes of events created outside sub_127F0 (1803-1807, 1013/1014) - their `new` call
   sites were not examined here.
6. `Pc+0x114..+0x116` flag meanings beyond "copied from PcLogin fields"; mapping to
   race/sex/job in 0x183E0 suggests +0x114=race, +0x115=sex, +0x116=job (UNVERIFIED).
7. `CheckCanCompleteStep` return-code names and the exact operator semantics of
   `AchievementDef+0x48` codes (1/<,2/>,3/bitmask inferred from sub_169D0).
8. Whether event object memory is zero-initialized by the framework allocator (only +0x08
   ..+0x60 are explicitly written by the parser).

## 10. Reconstruction checklist

1. Define `struct AchievementEvent` with the 0x68-byte base layout and refcount prefix; define
   the 5-slot vtable and all 50 concrete subclasses with the sizes/vtables/handlers listed in
   the table.
2. Reproduce `ParseAchievementEvent_InitDescriptors` (sub_14400) as a static table of 40-byte
   descriptors and 32-byte field entries with the exact `EVENT_*` and field-name strings.
3. Implement `ParseAchievementEvent_CreateFromPacket` exactly: length check, id check,
   descriptor lookup, switch, allocation sizes, common field assignment, type switch, string
   escape, all error logs with their line numbers and Release calls.
4. Implement `AchievementEvent_DecodeString` with the `,`/`#` escaping and `(2n+1)*2` allocation.
5. Implement the intrusive FIFO (`AchievementEventList`) with node at +0x58 (index 1,
   offset 0x58), AddRef on push, Release on clear; wire it to AchievementLog+0x58/+0x30/+0x78.
6. Implement `Pc` (0x118 bytes) with ctor/dtor/Load/Relogin, the three vectors and dirty
   flags, register add/set/or, completed-step check/insert/update, reward-step update,
   dirty-vector collection and all log lines with their verbatim formats and line numbers.
7. Wire game packet command 6 to the parser and the resulting object into the event thread.
