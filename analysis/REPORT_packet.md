# REPORT packet

Area: the "BloodLib" packet engine of `AchievementDaemon.unpacked.exe` (all RVAs below are of that
image, ImageBase 0x140000000). Sources: `decomp/Packet.cpp.c`, `decomp/PacketUtil.cpp.c`,
`decomp/PacketUtil.h.c`, `decomp/PacketBuffer.cpp.c`, `decomp/FragmentPacket.cpp.c`,
`decomp/PacketBufferHandler.cpp.c`, `decomp/Session.cpp.c`, `decomp/SessionBuffer.cpp.c`,
plus `showfn.py` / `callsites.py` / `who.py` on this binary. Ranking equivalents were verified
with `python who.py rank <rva>` (results quoted per function).

## 1. Summary

* Wire stream: little-endian `u16 length` **including itself**, followed directly by fields. First
  field is always `h` = command. No checksum / flag / sequence word. Body capacity 3998 bytes,
  max packet 4000 (`0xfa0`). Receive handler accepts `2 <= announced size <= 4000` and requires
  the bytes to be present.
* The field engine (`Packet_ComposeFields` sub_26990, `Packet_DecomposeFields` sub_26D20) is the
  same as the ranking reconstruction; the complete format-character set was verified from the
  binary's jump tables at RVA `0x26CB8` (11 handlers) / `0x26CE4` (char→handler byte map). See §4.2.
* `PacketUtil` (format cursor) and its vtable exist here in two variants: `RepeatPacketComposer`
  (vtable `0x53F68`) and `RepeatPacketDecomposer` (vtable `0x7B238`), each with 8 slots. The
  ranking "full PacketUtil" vtable (`2c570`) and the concatenater are **not present** in this
  binary. The decomposer has a different repeat-state layout (inline u16 count values at
  `+0x20`, start indices at `+0x28`, depth at `+0x34`) from the composer (count **pointers** at
  `+0x18`, start indices at `+0x30`, depth at `+0x3c`).
* Nesting of `C ... ;` repeat blocks: compose `depth = 0..2` (3 levels; `depth > 2` is rejected
  by a *non-fatal* log), decompose likewise. A repeat is not interpreted by the field engine:
  the caller writes a u16 count, composes the element fields, increments the count and rewinds /
  skips with the cursor methods.
* Fragmentation on send: `[u16 len][u16 cmd][u32 total/flag][payload]`, 8-byte header per
  fragment. `total > 0` first, `0xFFFFFFFF` MORE_DATA, `0` END_DATA (finalised by the caller,
  inline vtable slot 1 call in `sub_17120`/`sub_176A0`). There is no reassembly code in this build.
* `Session_SendFmt` (sub_2A5D0) forwards up to two register varargs plus the caller's stack
  varargs to `Session_SendPacket` (sub_2A600), which composes the **whole** remaining format
  with `fieldCount = -1`, encrypts and queues.
* All real application format strings (filtered from `strings_survey.txt` FORMAT, §4.5):
  `hiih`, `hh`, `h`, `hqh`, `hi`, `hqq`, `hqqc`, `hqqqqhChh;Chh;`,
  `hiqqqihcChq;Chhq;Chhiq;`, `hsqqqhhhqq`, `hsqqqhhhc`, `hEqqhhh`. The many `.bns0/.bns1`
  "FORMAT" candidates are packed machine-code bytes, not strings (false positives).
* Differences vs the ranking reconstruction are itemised in §8 (notably log file names
  `src\...` vs `source\...`, no tag/`__FUNCTION__` in logs, 3-slot splitter vtable and
  `Packet_Release` calling `Clear` rather than `Destroy`, no concatenater, no `PacketBufferPool`
  "full" implementation, `PacketUtil_ctor` = SetFormat only).

---

## 2. Functions

`who.py rank` similarity is given for framework functions ("1.000" = identical code shape).
"n/a" = no counterpart recorded.

### 2.1 FragmentPacket.cpp (module 0x011D0..0x01380)

| RVA | inferred C++ signature | purpose / rank |
|---|---|---|
| `011D0` | `bool FragmentPacketSplitter::AddBuffer(u16* prev, u16* next)` | writes `[cmd][0xFFFFFFFF]`, grows size by 6, first fragment gets total 0, later ones accumulate `prevSize-8`. rank `022A0` 1.000 |
| `012F0` | `bool FragmentPacketSplitter::Finalize(u16* last)` | adds `lastSize-8` to total, writes END_DATA `0` unless last==first, clears `first`. rank `023C0` 1.000 |
| `01360` | `void FragmentPacketSplitter::Clear()` | zeroes `first` and `last` qwords (`+0x10`,`+0x18`). rank `10740` 1.000 (aligned) |
| `01370` | `void Packet_ReleaseThunk(Packet* p)` | `Packet_Release(p+8)` — release helper emitted in this COMDAT, no direct callers. n/a |
| `01380` | `void Stmt_Release(DbStmt** p)` | ODBC `SQLSetStmtAttrW` + `sub_1FD80`; **misattributed to FragmentPacket.cpp by COMDAT layout**, not packet code. rank `17BF0` 1.000 |

### 2.2 Packet.cpp (module 0x1D1D0..0x2A370)

| RVA | inferred C++ signature | purpose / rank |
|---|---|---|
| `1D1D0` | `void Packet_Release(Packet* p)` | walks `first` chain via `buf->next (+0xfd0)`, decrements each refcount (tag `source\Packet.cpp`, line `0x23`), calls the buffer's vtable slot 1 when refcount hits 0, then calls **splitter slot 2 (`Clear`)**, clears `first/last/current`. rank `2C170` 0.867 |
| `1D360` | `u8* Packet_BeginAppend(Packet* p)` | acquire 0x1000-byte buffer from TLS pool, size=2, link to chain, set `current = buf+0x20`, call splitter slot 0 with (old write ptr, new write ptr), return `buf+0x22`. rank `2C300` 1.000 |
| `1D400` | `u8* Packet_AppendAndCompose(Packet* p, PacketUtil* f)` | assert f!=0 (`Packet.cpp:0x41`), save old end, BeginAppend, `f->AdjustCounts(p, oldEnd)` (slot 4). rank `2C3A0` 1.000 |
| `1D4C0` | `u16 Packet_ComposeAtV(Packet* p, PacketUtil* f, int fieldCount, va_list* ap)` | if `fieldCount<0` use `formatLen-index`; `f->CurrentFormat()` (slot 5); `Packet_ComposeFields(wp+size, 4000-size, fmt, n, ap)`; `f->AddIndex(fieldCount)` (slot 2); `Packet_Advance(p, written)`. rank `2C560` 1.000 |
| `1D5C0` | `void Packet_Advance(Packet* p, i16 delta)` | assert `4000-size >= (u16)delta` (`Packet.cpp:0xf6`), `size += delta` (assert path still writes). rank `2C730` 1.000 |
| `1D660` | `short Packet_Decompose(Packet* p, const char* fmt, ...)` | assert fmt/write ptr (`0x1a9`); `Packet_DecomposeFields(current+1, size-2, fmt, -1, &ap)`; **discards return value**. rank `2C7D0` 1.000 |
| `1D700` | `u16 Packet_DecomposeAt(Packet* p, PacketDecomposer* pdr, int fieldCount, va_list* ap)` | **not in ranking** (rank `2C460` 0.640 look-alike). offset-aware decompose for repeat blocks: see §5.4 |
| `25690` | `void Packet_BroadcastConsoleMessage(Daemon* d, PcList* list)` | builds `[cmd][u64][u64][u16][u16]"%c> "+wide text`, encrypts, sends to up to 16 sessions under critical sections. n/a |
| `28DE0` | `Session* Session_ctor(Session* s)` | vtable `0x792DA0`, refcnt 1, tag `0x70a`, critical section at `+0x18`, counters at `+0x60..`. rank `2C870` 0.667 |
| `28EE0` | `Session* Session_DtorThunk(Session* s, ...)` | calls `sub_290A0`, returns `s`. n/a |
| `2A370` | `bool Session_ProcessRecv(Session* s)` | loop: `Validate(handler, s, recvData+consumed, used-consumed, ..., &out)` (vtable slot 5); dispatch `Channel::OnPacket` (slot 0x30); memmove remainder; recv buffer `+0xe0`, used `+0x48`, data `+0x4c`, capacity `0xfa8`. rank `2DE00` 1.000 |

### 2.3 PacketUtil.cpp / PacketUtil.h (modules 0x01040..0x1E1F0)

| RVA | inferred C++ signature | purpose / rank |
|---|---|---|
| `01040` | `void PacketUtil_SetFormat(PacketFormatIterator* f, const char* fmt, int start)` | asserts `fmt && start>=0` (`<bloodlib>\include\PacketUtil.h:0x34`); `+0x08=fmt`, `+0x10=strlen`, `+0x14=start`, assert `strlen>start` (`:0x38`). rank `02110` 1.000 |
| `01130` | `void PacketUtil_AddIndex(f, int n)` | `index += n` (top level). rank `2E6F0`? no: `02200` 1.000 |
| `01140` | `void PacketUtil_SubIndex(f, int n)` | `index -= n`. rank `02210` 1.000 |
| `01150` | `const char* PacketUtil_GetFormatEnd(f)` | `fmt + index` (decomposer's `CurrentFormat`). rank `02220` 1.000 |
| `01160` | `int PacketUtil_GetIndex(f)` | returns `+0x14`. rank `02230` 1.000 |
| `01170` | `void PacketUtil_Reset(f)` | index=0, depth(`+0x3c`)=-1, subTop(`+0xa0`)=-1. rank `02240` 1.000 |
| `01190` / `011B0` | `AddSubIndex` / `SubSubIndex` | inline thunks immediately after `01170`, **not separate functions in functions.tsv**: if subTop>=0 modify `sub[subTop].index (+0x58+0x20*i)` else `index (+0x14)`. rank `02260`/`02280` |
| `0C6C0` | `bool AchievementSessionHandler::OnClientEvents(Session*, Packet*)` | application: format `hqqqqhChh;Chh;`, `RepeatPacketDecomposer`, creates AchievementIncrementRegister / AchievementComplete events. n/a |
| `0CD70` | `bool AchievementSessionHandler::ParseDebugEvent(...)` | calls `sub_127F0` (ParseAchievementEvent.cpp) to build an event from the packet and enqueues it; emitted in PacketUtil.cpp COMDAT. n/a (no direct callers, probably a vtable slot) |
| `1D850` | `void PacketUtil_SkipRepeatBlock(f)` | nesting-aware skip in **top-level** fmt (`+0x08`/`+0x14`); asserts previous char `C` (`0x18`) and NUL (`0x1c`). Decomposer vtable slot 7. rank `2E5F0` 1.000 |
| `1D950` | `void PacketUtil_BeginRepeat(f, Packet* p)` | writes u16 count placeholder, pushes state. rank `2E6F0` 1.000 |
| `1DC20` | `void PacketUtil_EndRepeat(f)` | validates, clears slot, depth--, tail-calls slot 7 (`SkipRepeatBlockAt`). rank `2E9C0` 1.000 |
| `1DDF0` | `const char* PacketUtil_CurrentFormat(f)` | active fmt + index (sub-format aware). rank `2EB90` 1.000 |
| `1DE90` | `void PacketUtil_AdjustCounts(f, Packet* p, char oldEndLow)` | patches one byte per active sub-format. rank `2EC30` 1.000 |
| `1DF20` | `void PacketUtil_SkipRepeatBlockAt(f)` | same skip, writes back top or sub-format index. Composer vtable slot 7. rank `2ECC0` 1.000 |
| `1E060` | `u16 RepeatPacketDecomposer::BeginRepeat(pdr, const u16* wireCount, u16 avail)` | depth `+0x34`, reads count from wire, stores it inline at `+0x20+2*d`, start index at `+0x28+4*d`, `offset += 2`. Ghidra's name `FragmentPacketConcatenater_Clone` is WRONG. rank `2EF30` 0.760 (shape-only) |
| `1E1F0` | `void CrashHelper_TailJump()` | tail-jmp to assert helper. rank `2F090` 1.000 |

### 2.4 PacketBuffer.cpp (module 0x26990..0x2B550)

| RVA | inferred C++ signature | purpose / rank |
|---|---|---|
| `26990` | `u16 Packet_ComposeFields(u8* dst, u32 cap, const char* fmt, u64 fieldCount, va_list* ap)` | field engine, compose. rank `35CC0` 1.000 |
| `26D20` | `u16 Packet_DecomposeFields(const u8* src, u32 avail, const char* fmt, u64 fieldCount, va_list* ap)` | field engine, decompose. rank `36050` 0.966 |
| `271A0` | `bool Packet_EncryptChain(PacketBuffer* first, Crypto* enc, Crypto* dec)` | encrypts every unencrypted buffer in chain, log `PacketBuffer.cpp:0x3c7`. rank `36490` 1.000 |
| `272D0` | `PacketBuffer* PacketBuffer_Acquire(TLSList* tls)` | pop cached 0x1000-byte block or allocate; size word = **0**, tag `0x50a`, refcnt 1, next=0. rank `365C0` 0.903 |
| `274A0` | `void PacketBuffer_TLS_Init()` | TLS list allocate (0x10 bytes), `StlMemory.h:0x3c`. rank `36790` 0.791 |
| `27510` | `void PacketBuffer_TLS_GlobalInit()` | global page allocator init (0x48 bytes). rank `36800` 0.752 |
| `275C0` | `PacketBuffer* PacketBufferPool_AllocBatch()` | `VirtualAlloc(0, 0x1000*? , 0x3000, PAGE_READWRITE=4)` chunk; hands out 16 blocks at a time from a global list. rank `368B0` 0.788 |
| `288A0` | `void PacketBufferPool_Release(TLSList*, PacketBuffer*)` | push onto per-thread list; if count > `0x200` (512) halve and move half to the global list. rank `36690` 0.950 |
| `2B3C0` | `FreePacketThread* FreePacketThread_ctor(...)` | thread object ctor (event, lists, critical sections). rank `36A60` 0.714 |
| `2B470` | `FreePacketThread_Destroy(...)` | vtable teardown. rank `36B10` 0.714 |
| `2B4E0` | `FreePacketThread_dtor(...)` | same, alternate thunk. rank `36B80` 0.714 |
| `2B550` | `void FreePacketThread_Run(...)` | pump loop. rank `36BF0` 1.000 |

### 2.5 PacketBufferHandler.cpp / Session.cpp send helpers

| RVA | inferred C++ signature | purpose / rank |
|---|---|---|
| `25200` | `TrustedPacketBufferHandler* TrustedPacketBufferHandler::Create(this, obj)` | vtable `0x74F48`; allocate **8 bytes** when obj==0 (`PacketBufferHandler.cpp`), no memset. rank `34930` 0.728 |
| `25250` | `void TrustedPacketBufferHandler::Destroy(obj, mem)` | memory-free hook, file tag `source\PacketBufferHandler.cpp:0x2e`. rank `34980` 0.825 |
| `25280` | `int TrustedPacketBufferHandler::Validate(h, Session* s, u16* hdr, int avail, void*, PacketBuffer** out)` | 2..4000 size check, hand raw pointer to `*out`. rank `349B0` 1.000 |
| `25340` | `int PacketBuffer_GetSize(PacketBuffer** out, const u16* hdr)` | `*out = hdr; return *hdr`. n/a |
| `2A580` | `PacketBuffer* Session_GetPacketForSend(Session* s)` | AddRef `s->+0xc0` unless `s->+0xd0` set; file tag `source\Session.cpp:0x407`. rank `2E010` (not printed, shape) |
| `2A5D0` | `void Session_SendFmt(Session* s, const char* fmt, ...)` | copies rdx/r8/r9 into a local array and forwards `&array` to `Session_SendPacket`. n/a (ranking `2E060`) |
| `2A600` | `void Session_SendPacket(Session* s, const char* fmt, va_list* ap)` | acquire buffer, size=2, compose all fields with cap `0xf9e`/count `-1`, encrypt, enqueue under `s+0x18`. rank `2E0F0` 1.000 |
| `2A7A0` | `void Session_NotifyPorts(PacketBuffer* b)` | notify up to 24 global port objects. n/a |
| `2A8B0` | `bool Session_Enqueue(Session* s, PacketBuffer** chain)` | check state 5/connected, `SessionSendBuffer::Add`, `Connection::AsyncSend`; logs `0x4e6`,`0x4f0`. rank `2E4E0` 1.000 |

### 2.6 SessionBuffer.cpp = outgoing send queue (not the receive buffer)

| RVA | inferred C++ signature | purpose / rank |
|---|---|---|
| `2E300` | `SessionSendBuffer* SessionSendBuffer::ctor(obj, int size)` | vtable `0x794268`, two critical sections, desc array at `+0x48`, list allocator `0x2000`. rank `3B750` 0.737 |
| `2E400` | `SessionSendBuffer* SessionSendBuffer::dtor(obj)` | calls `sub_2E420`; returns obj. rank `3B850` 1.000 |
| `2FE10` | `SendBufferDesc* SessionSendBuffer::Add(sb, Packet* p)` | assert `p && p->first`; grow when `cap <= count+1`; AddRef each buffer, WSABUF `{len=size, buf=&size}`, store packet ptr. rank `3AF20` 1.000 |
| `2FFB0` | `SendBufferDesc* SessionSendBuffer::RemoveSent(sb)` | assert current list; release each packet (`:0xaf`), advance to next desc. n/a |
| `30170` | `bool SessionSendBuffer::Initialize(sb, void* mem)` | sets up 2 descs: capacity `0x2a` (42), WSABUF array `0x2a0` bytes, packet array `0x150` bytes, strides `0x3f0`, circular `next`. n/a |
| `30210` | `void SessionSendBuffer::Clear(sb)` | releases both descs, frees arrays (`:0xff`,`:0x104`). n/a |
| `302D0` | `void SessionSendBuffer::Grow(desc)` | doubles capacity (initial path uses 2→next power of 2), reallocs both arrays, copies. n/a |
| `30440` | `void SessionSendBuffer::ReleasePackets(desc)` | releases each buffer via RefCnt (tag `source\SessionBuffer.cpp`) and clears arrays. n/a |

---

## 3. Data structures

### 3.1 `PacketFormatIterator` / `PacketUtil` (format cursor)

Verified by `sub_01040`, `sub_01130..01170`, `sub_1D850..1DF20` and the vtables.

| Offset | type | meaning |
|---|---|---|
| `+0x00` | vtable ptr | `0x53F68` (compose / `RepeatPacketComposer`) or `0x7B238` (decompose / `RepeatPacketDecomposer`) |
| `+0x08` | `const char*` | format string (set by `SetFormat`) |
| `+0x10` | `int` | `strlen(format)` |
| `+0x14` | `int` | current format index |
| `+0x18` | `u16* [3]` | compose only: pointers to the u16 count words in the wire buffer (one per active repeat) |
| `+0x30` | `int [3]` | compose only: format index of each active `C` |
| `+0x3c` | `int` | compose repeat depth (`-1` = none; 0,1,2 valid) |
| `+0x40` | `SubFormat[3]` | sub-format stack; **each record 0x20 bytes** |
| `+0xa0` | `int` | sub-format stack top (`-1` = none) |

Sub-format record `i` at `+0x40+0x20*i`:
`+0x00` `u8* countByte` (byte in wire buffer patched by `AdjustCounts`), `+0x08` `u8* savedEnd`
(pointer whose low byte is the delta base), `+0x10` `const char* sub-format string`, `+0x18`
`int index into sub-format`. (So record 0 occupies `+0x40,+0x48,+0x50,+0x58` — the brief's
"stack at +0x58" refers to the record-0 index field.)

Vtable `0x53F68` (`RepeatPacketComposer`, 8 slots; set by `sub_17120`, `sub_176A0`):

```
+0x00 sub_01170  Reset                 (+0x14=0, +0x3c=-1, +0xa0=-1)
+0x08 sub_01040  SetFormat(fmt,start)
+0x10 sub_01190  AddIndex (sub-aware)
+0x18 sub_011B0  SubIndex (sub-aware)
+0x20 sub_1DE90  AdjustCounts(p, oldEndLow)
+0x28 sub_1DDF0  CurrentFormat
+0x30 sub_01160  GetIndex
+0x38 sub_1DF20  SkipRepeatBlockAt
```

Vtable `0x7B238` (`RepeatPacketDecomposer`, 8 slots; set by `sub_0C6C0`):

```
+0x00 sub_0ABE0  Reset       (+0x34=-1; qword +0x14=0 -> index and offset)
+0x08 sub_01040  SetFormat
+0x10 sub_01130  AddIndex
+0x18 sub_01140  SubIndex
+0x20 sub_18610  AdjustCounts -> immediate `ret` (no-op)
+0x28 sub_01150  GetFormatEnd (= fmt+index, used as CurrentFormat)
+0x30 sub_01160  GetIndex
+0x38 sub_1D850  SkipRepeatBlock (top-level fmt only)
```

**`RepeatPacketDecomposer` repeat state** (different from the composer!): depth is `+0x34`; the
count **values** read from the wire are stored inline at `+0x20 + 2*depth`; the start indices at
`+0x28 + 4*depth`; the packet byte offset is `+0x18` (advanced by the decomposed byte count in
`sub_1D700` and by 2 in `sub_1E060`). No sub-format stack is used (`AdjustCounts` is a no-op).

### 3.2 `Packet` (under-construction / received packet)

| Offset | type | meaning |
|---|---|---|
| `+0x00` | `FragmentPacketSplitter*` | subobject (or 0 for a plain packet) |
| `+0x08` | `u16*` | current write pointer = `PacketBuffer+0x20` (the size word) |
| `+0x10` | `PacketBuffer*` | first buffer of chain |
| `+0x18` | `PacketBuffer*` | last buffer of chain |

`sub_17120` shows the full object: `RepeatPacketComposer` at `rsp+0x50` = `{?; Packet packet @+8;
...; PacketFormatIterator cursor @+0x48}`, splitter at `packet.splitter` with command `7` at
`splitter+0x08`, format `"hiqqqihcChq;Chhq;Chhiq;"`, `SetFormat(fmt, 2)`.

### 3.3 `PacketBuffer` (pool object, 0x1000 bytes allocated)

| Offset | type | meaning |
|---|---|---|
| `+0x00` | vtable `0x791A90` | slots: `sub_35C90`-equivalent, `sub_01100`, `sub_365A0`-equivalent, `sub_01110` (UNVERIFIED names) |
| `+0x08` | u32 | tag `0x50a` |
| `+0x0c` | i32 | reference count (locked inc/dec; release tag `source\Packet.cpp`, line `0x23`) |
| `+0x10` | u64 | scratch, zeroed on acquire |
| `+0x18` | ptr | zeroed on acquire |
| `+0x1e` | u8* | plaintext/encryption destination (passed as `buf+0x1e` to crypto) |
| `+0x20` | u16 LE | **wire size incl. this word**, starts at 2 (0 in pool, set to 2 by caller) |
| `+0x22..0xf9f` | bytes | fields (max 3998) |
| `+0xfc0` | u32 | ciphertext length |
| `+0xfc8` | u8* | ciphertext pointer (`buf+0x1e`) or 0 |
| `+0xfd0` | PacketBuffer* | next in chain / pool free-list link |

Pool: per-thread list (TLS slot `0x20`) with count+head; global allocator `0x7b7a10` uses
`VirtualAlloc(...,0x3000,PAGE_READWRITE)` and hands out batches of 16; list trimmed when
count > 0x200 (512) by halving. Chunk size from `sub_27510`: `0x400` doubled until `>=0xfd8`
(=> 0x1000).

### 3.4 `FragmentPacketSplitter` (vtable `0x53FB0`, **3 slots only**)

| Offset | type | meaning |
|---|---|---|
| `+0x00` | vtable | `0x53FB0` |
| `+0x08` | u16 | command (must be non-zero), repeated in every fragment header |
| `+0x10` | u32* | first fragment's total/flag word, also the running accumulator |
| `+0x18` | u32* | last fragment's total/flag word |
| `+0x20` | u64 | zero (unused) |

```
slot 0 (+0x00) sub_011D0 AddBuffer
slot 1 (+0x08) sub_012F0 Finalize
slot 2 (+0x10) sub_01360 Clear
```
No `Reset`, `GetInitialSize`, `Create`, `Destroy`, `dtor` slots exist in this image.

### 3.5 `TrustedPacketBufferHandler` (vtable `0x74F48`, 7 slots)

```
+0x00 sub_3A760 (Crypto.cpp thunk)   +0x08 sub_25200 Create
+0x10 sub_25250 Destroy              +0x18 sub_18610 (ret)
+0x20 sub_4D010                      +0x28 sub_25280 Validate
+0x30 sub_25340 GetSize
```
Object itself is 8 bytes (just the vptr). Constructed by `sub_02430` (AchievementDaemon.cpp) and
by `Create`.

### 3.6 Receive `SessionBuffer` and send queue

* Receive: `Session+0xe0` = buffer object, `+0x48` = bytes used, `+0x4c` = data start, total
  capacity `0xfa8` = 4008 bytes (`Session_ProcessRecv` uses `0xfa8 - used`).
* `SessionSendBuffer` (this build's SessionBuffer.cpp): object layout
  `+0x00` init flag, `+0x04` capacity (0x2a), `+0x08` count, `+0x10` `WSABUF*` (16-byte entries),
  `+0x18` `PacketBuffer**`, `+0x20` next desc; two descs at `+0x48` and `+0x70` (stride 0x28),
  `+0x98` current desc, `+0xa0` high-water mark. `Initialize` uses a 0x3f0-byte stride per desc
  for the two arrays.
* Session fields used by this area: `+0x18` critical section, `+0x40` Connection, `+0x48`
  SessionSendBuffer, `+0x50` state (5 = connected), `+0x68` id, `+0x78` min packet size,
  `+0xb8` Channel, `+0xc0` current outgoing packet buffer, `+0xd0` send-in-progress flag,
  `+0xe0` receive buffer, `+0xe8` receive handler, `+0x108` enc ctx, `+0x120` dec ctx.

---

## 4. Externally visible behaviour

### 4.1 Wire header

Normal packet (`Session_SendFmt(s,"hh",3,5)` → 6 bytes `06 00 03 00 05 00`):

```
[u16 len = total bytes incl. itself][u16 cmd][fields ...]
```

Fragmented packet (built by `RepeatPacketComposer`, `sub_17120`/`176A0`):

```
[u16 len][u16 cmd][u32 total_or_flag][payload]   -- 8-byte header, repeated per buffer
```
* first fragment: `total_or_flag` = declared total payload of the **whole** message (running
  accumulator; starts at 0 and gets the previous fragments' `len-8` added by `AddBuffer`, then the
  last fragment's `len-8` by `Finalize`).
* middle fragments: `0xFFFFFFFF` (MORE_DATA).
* last fragment: `0` (END_DATA) — written by `Finalize` unless it is also the first fragment.
* `cmd` must be non-zero; assert/message if 0.
* No reassembly code exists in this build (no concatenater functions or strings).

### 4.2 Field engine spec — verified against THIS binary

Complete character set, from jump table `0x26CB8`/`0x26CE4` (index = `char - 0x3b`, range
`0x3b..0x75`; index 10 = default "Unknown type %C"):

| char(s) | wire bytes | value / varargs (compose) | decompose output |
|---|---|---|---|
| `;`, default for unlisted chars | 0 | block/format separator, no field | same |
| `c`, `Q` | 1 | `(u8)(int)arg` | `u8*` |
| `h`, `E`, `U`, `C`, `u` | 2 LE | `(u16)(int)arg` | `u16*` (raw 2-byte copy) |
| `i`, `d` | 4 LE | `(u32)(int)arg` | `u32*` (raw 4-byte copy) |
| `f` | 4 LE IEEE754 | `(float)(double)arg` | raw 4 bytes into `void*` (no float conversion) |
| `q` | 8 LE | `u64 arg` | `u64*` (raw 8-byte copy) |
| `o` | 16 | `memcpy(dst, (const void*)arg, 16)` | two qwords into `void*` |
| `s` | `2 + 2*n` | `n = wcslen((wchar_t*)arg)` truncated to u16; write u16 n then UTF-16LE | `wchar_t* buf`, `short cap` (in/out); write n u16 chars + NUL |
| `b`, `K` | `2 + n` | `const void* data`, `short n` (signed 16-bit from the vararg); write u16 n + n bytes | `void* buf`, `short* cap` (in/out); write n bytes, `*cap=n` |
| `P` | `5 + n` | `int type`, `int id`, `const void* data`, `int n`; layout `[u8 type][u16 id][u16 n][n bytes]` | `u8* type`, `u16* id`, `void* buf`, `short* cap` |

All multi-byte fields are little-endian; raw `mov`/`memmove` is used, so bytes are host order on
this x64 build. Sign handling: compose writes only the low 1/2/4/8 bits of the integer vararg;
decompose copies raw bytes into the output pointer (the caller interprets signedness). `s`/`b`/
`K` counts on the wire are u16 but are read back as **signed** `short` in both engines.

Field counts: `fieldCount == 0` → `strlen(fmt)`; `fieldCount == -1` (u64 max) → unsigned
comparison never terminates by count, so it also means "until NUL". Loop stops when
`fieldCount <= index` (unsigned `jbe`, see `0x26A05`). Returns `(bytes moved) & 0xffff`.

Error behaviour:
* Compose unknown char → `LogWrite(0, L"src\PacketBuffer.cpp", 0xb1, L"Unknown type %C", (int)ch)`,
  then assert at `0xb2`, return 0. Compose overflow → `0xbc "Compose overflow."`, assert `0xbd`,
  return 0. **No tag / `__FUNCTION__` arguments** (ranking's has them).
* Decompose unknown char → `0x193 "Unknown type %C"`, return 0 (no assert). Fixed-width overrun
  → `0x19d "Decompose overflow."`, return 0.
* `s`: count<0 → `0x10c "length underflow"`; caller cap < count+1 → `0x111 "string buffer is too
  small"`; src overrun → `0x116 "length overflow"`.
* `b`/`K`: count<0 → `0x12c (300) "src size underflow"`; cap < count → `0x131 "not enough
  buffer"`; src overrun → `0x136 "buffer overflow"`.
* `P`: type<=0 → `0x150 "invalid property type id"`; id<0 (signed short) → `0x155 "src count
  underflow"`; count<0 → `0x15a "src size underflow"`; cap<count → `0x15f "not enough buffer"`;
  `r + 5 + count + 4 > end` → `0x164 "buffer overflow"` (the original demands 4 spare bytes).
* Note: on `s`/`b`/`K`/`P` errors the wide/byte destination may already have been zeroed before
  the checks (e.g. `*_Dst = 0` in `s`) — match the order in §5.2 exactly.

### 4.3 Repeat format `C ... ;`

* The engine itself ignores `;` and treats `C` as an ordinary u16 (it is the count word).
* Compose (`PacketUtil_BeginRepeat`/`EndRepeat`): writes u16 0 at the current end, advances size
  by 2, remembers the count-word pointer and the `C` index; caller composes element fields and
  increments `*(u16*)countSlot[depth]` itself; `EndRepeat` skips past the matching `;` (nesting
  aware) and decrements depth. Max 3 nested levels (depth 0,1,2; `depth>2` logs and **returns
  without writing**). Requires ≥2 free bytes.
* Decompose (`RepeatPacketDecomposer::BeginRepeat`, sub_1E060): reads the u16 count **from the
  wire**, stores it at `+0x20+2*d`, sets the element start index, advances `index` by 1 and
  `offset` by 2. The caller decomposes element fields with `Packet_DecomposeAt` (sub_1D700),
  then calls slot 7 (`SkipRepeatBlock`) and decrements `+0x34`.
* `Session_SendFmt` (sub_2A5D0) cannot express repeats — it is the simple whole-format send path.

### 4.4 All ASCII field-format strings really used (filtered)

`strings_survey.txt` FORMAT has 138 lines, but all `.bns0/.bns1` entries and most `.text`
entries are byte patterns in packed code (false positives). `.rdata` true positives, with users
verified by `who.py str <format>` and `who.py call`:

| format | direction / user function(s) | meaning |
|---|---|---|
| `hiih` | **decompose** `sub_0C160` (game hello) | cmd, version(9), event-count(0x18), cluster-id |
| `hh` | **send** `sub_0C160`: success = cmd **2** + cluster-id, failures = cmd **3** + code 2/3/4; `sub_0D3E0`: manage hello failures cmd **3** + code 2/3/4 | cmd + result/cluster-id |
| `h` | **send** `sub_0D3E0` (manage hello success, cmd 2) | cmd only |
| `hqh` | **decompose + send** `HandleAchievementGame_PingReq` sub_0C590 (cmd 5) | cmd, cluster-id (q), count (h) |
| `hi` | **decompose** `sub_0D3E0` (manage hello, expected version 4) | cmd, version |
| `hqq` | **decompose** `sub_0D5C0` and `sub_0D650` (manage ping/check); **send** `sub_0D5C0` (cmd 5 echo) | cmd, pcdbid, tid |
| `hqqc` | **send** `sub_0D650` via `sub_0D310` (cmd 7, pc-login check) | cmd, pcdbid, tid, result byte |
| `hqqqqhChh;Chh;` | **decompose** `sub_0C6C0` (client-driven register increment / achievement complete) | cmd, pcdbid, cluster, then two repeat blocks of (register/achievement id, value) |
| `hiqqqihcChq;Chhq;Chhiq;` | **compose** `sub_17120` and `sub_176A0` (large replies to clusters; cmd 7 — see `splitter+0x08` set to 7); uses three repeat blocks | cmd, total/flag, pcdbid, 3×q, i, h, c, then three lists (h,q), (h,h,q), (c,h,i,q) |
| `hsqqqhhhqq` | **send** `sub_02D70` (AchievementDB) via channel wrapper `sub_25D60` | cmd, wchar text, 3×q, 3×h, 2×q |
| `hsqqqhhhc` | **send** `sub_169D0` (Pc) via `sub_25D60` | cmd, wchar text, 3×q, 3×h, c |
| `hEqqhhh` | **send** `sub_17030` (Pc) via `sub_0BFF0` → `Session_SendPacket` | cmd, u16, 2×q, 3×h |

(`hqh` appears twice in `sub_0C590`: decompose request and compose reply. The reply's third
field is the u16 truncation of the received qword count.)

### 4.5 Log/assert strings from this area (verbatim, level 0 unless noted)

* `src\PacketBuffer.cpp` — `Unknown type %C` (0xb1), `== CRASH == ASSERT CRASH` (0xb2, 0xbd),
  `Compose overflow.` (0xbc), `Unknown type %C` (0x193), `Decompose overflow.` (0x19d),
  `length underflow` (0x10c), `string buffer is too small` (0x111), `length overflow` (0x116),
  `src size underflow` (0x12c/0x15a), `not enough buffer` (0x131/0x15f), `buffer overflow`
  (0x136/0x164), `invalid property type id` (0x150), `src count underflow` (0x155),
  `PacketBuffer, cannot ecrypt packet, error-code:%d` (0x3c7, typo `ecrypt` verbatim),
  Korean pool invariant at 0x407.
* `src\Packet.cpp` — asserts at 0x41, 0x7a, 0x8b, 0xf6, 0x1a9; `[packet], invalid pdr`
  (0x1b8), `== CRASH == [packet], invalid CurHeader` (0x1bd),
  `[packet], pdr->offset %d >= CurHeader->size %d - HEADER_SIZE %d` (0x1c5),
  `[session], packet handler failed, id:%I64x, this:%p, port-running:%s` (0x3c4),
  `[session], clear recv buffer error, id:%I64x, this:%p` (0x3d2).
* `src\PacketUtil.cpp` — `== CRASH == ASSERT CRASH` (0x18,0x1c,0x37,0x40,0x46,0x5a,0x5f,
  0x64,0x90,0xd7,0xdb,0x113,0x114,99/100), `[packet], packet is null pointer` (0x31),
  `[packet], not enough free size in packet, free size:%d, format:%s` (0x36),
  `[packet], too many nested Repeat Format, current depth:%d, format:%s` (0x3b),
  `[packet], invalid PushRepeatCount call when format is not 'C', format:%s, index:%d` (0x3f),
  `... when inner format is not 'C', format:%s, index:%d, innerFormat:%s, innerIndex:%d` (0x45),
  `[packet], invalid pop opertion , top:%d` (0x59, typo),
  `... format's start[top] is not 'C', format:%s, top:%d, start[top]:%d` (0x5e),
  `... sub format's start[top] is not 'C', format:%s, subformat:%s, top:%d, start[top]:%d`
  (0x63/99), `[packet], invalid buffer size, size:%d` (0x108),
  `== CRASH == [packet], invalid format index, index:%d, char:%d` (0x10f).
* `<bloodlib>\include\PacketUtil.h` — assert at 0x34/0x38.
* `..\Packet\FragmentPacket.cpp` — splitter messages at 0x39,0x3f,0x51,0x5f (verbatim in §6).
* `src\PacketBufferHandler.cpp` — invalid packet size message at 0x3f.
* `src\Session.cpp` — assert 0x46d, `cannot send packet; not connected` 0x4e6,
  `async send failed` 0x4f0.
* `src\SessionBuffer.cpp` — `send parameter is invalid` 0x5e, Initialize error 0xd8,
  `cannot remove send buffer` 0xa3.
* All `LogWrite` calls here take `level, file, line, message, value...` — no tag / function-name
  parameters (see brief §4).

---

## 5. Algorithms (C-like pseudocode, checked order/signedness)

### 5.1 `Packet_ComposeFields` (sub_26990)

```c
u16 Compose(u8* dst, u32 cap, const char* fmt, u64 count, va_list* ap) {
    const u8* end = dst + cap; const u8* start = dst;
    if (count == 0) count = strlen(fmt);            // -1 (u64 max) also "to NUL"
    if (*fmt) {
        short** arg = (short**)((char*)ap - 8);      // one 8-byte slot per argument
        const char* p = fmt;
        while (count > (u64)(p - fmt)) {
            switch (*p) {
              case ';': break;
              case 'c': case 'Q': C1: if (dst+1 > end) goto overflow;
                        *(u8*)dst = (u8)**arg; arg = (short**)((char*)arg+8); dst++; break;
              case 'h': case 'E': case 'U': case 'C': case 'u': // same handler as C2
                        if (dst+2 > end) goto overflow;
                        *(u16*)dst = (u16)(**arg); arg++; dst += 2; break;
              case 'i': case 'd': case 'f': // 4 bytes; 'f' converts double -> float
                        if (dst+4 > end) goto overflow;
                        if (*p=='f') { float f=(float)*(double*)arg; memcpy(dst,&f,4); }
                        else *(u32*)dst = *(u32*)arg; arg++; dst += 4; break;
              case 'q': if (dst+8 > end) goto overflow;
                        *(u64*)dst = *(u64*)arg; arg++; dst += 8; break;
              case 'o': if (dst+16 > end) goto overflow;
                        memcpy(dst, *(void**)arg, 16); arg++; dst += 16; break;
              case 's': { const wchar_t* s = *(const wchar_t**)arg; int n = wcslen(s);
                          short sn = (short)(u16)n; size_t bytes = (long long)sn * 2;
                          if (dst + 2 + bytes > end) goto overflow;
                          *(u16*)dst = (u16)sn; memmove(dst+2, s, bytes);
                          dst += 2 + bytes; arg++; break; }
              case 'b': case 'K': { short n = (short)arg[2]; void* data = *(void**)arg;
                          if (dst + 2 + n > end) goto overflow;
                          *(u16*)dst = (u16)n; memmove(dst+2, data, n);
                          dst += 2 + n; arg = (short**)((char*)arg+16); break; }
              case 'P': { u8 type=(u8)(**arg); u16 id=(u16)arg[2];
                          void* data=*(void**)((char*)arg+24); short n=arg[4];
                          if (dst+1 > end || dst+3 > end || dst+5+n > end) goto overflow;
                          *dst=type; *(u16*)(dst+1)=id; *(u16*)(dst+3)=(u16)n;
                          memmove(dst+5,data,n); dst += 5+n;
                          arg = (short**)((char*)arg+32); break; }
              default: LogWrite(0,L"src\\PacketBuffer.cpp",0xb1,L"Unknown type %C",(int)*p);
                       Crash(0xb2); return 0;
            }
            p++;
        }
    }
    return (u16)(dst - start);
overflow:
    LogWrite(0,L"src\\PacketBuffer.cpp",0xbc,L"Compose overflow."); Crash(0xbd); return 0;
}
```
`Crash(line)` = `LogWrite(0,file,line,L"== CRASH == ASSERT CRASH")` +
`Assert_FailW(file,line,...)` + `Assert_FailA(file,line,"")`.

### 5.2 `Packet_DecomposeFields` (sub_26D20)

Same loop/format; out pointers are consumed in format order. Fixed-width fields:
`if (src + width > end) { log 0x19d "Decompose overflow."; return 0; } memcpy(*arg, src, width); src+=width; arg++;`
Special cases (order of checks matters):

```c
case 's': if (src+2 > end) goto overflow;
          short n = *(short*)src; wchar_t* out = *(wchar_t**)arg; short cap = ((short*)arg)[2];
          *out = 0;
          if (n < 0) return err(0x10c,"length underflow");
          if (cap < n+1) return err(0x111,"string buffer is too small");
          if (src + 2 + n*2 > end) return err(0x116,"length overflow");
          memcpy(out, src+2, n*2); out[n]=0; src += 2+n*2; arg += 2; break;
case 'b': case 'K': if (src+2 > end) goto overflow;
          short n = *(short*)src; u8* out = *(u8**)arg; short* cap = arg[2];
          if (n < 0) return err(300,"src size underflow");
          if (*cap < n) return err(0x131,"not enough buffer");
          if (src+2+n > end) return err(0x136,"buffer overflow");
          memcpy(out, src+2, n); *cap=n; src += 2+n; arg += 2; break;
case 'P': if (src+5 > end) goto overflow;
          u8 type=src[0]; short id=*(short*)(src+1); short n=*(short*)(src+3);
          u8* typeOut=*(u8**)arg; u16* idOut=arg[2]; u8* buf=arg[4]; short* cap=arg[6];
          if ((char)type < 1) return err(0x150,"invalid property type id");
          if (id < 0) return err(0x155,"src count underflow");
          if (n < 0) return err(0x15a,"src size underflow");
          if (*cap < n) return err(0x15f,"not enough buffer");
          if (src+5+n+4 > end) return err(0x164,"buffer overflow");
          memcpy(buf,src+5,n); *typeOut=type; *cap=n; *idOut=(u16)id; src += 5+n; arg += 4; break;
```
`Packet_Decompose` (sub_1D660) passes `fieldCount = -1` and ignores the returned byte count;
`Packet_DecomposeAt` (sub_1D700) uses it to advance `pdr->offset`.

### 5.3 Packet assembly / send

```c
u8* Packet_BeginAppend(Packet* p) {                    // sub_1D360
    old = p->current; b = PacketBuffer_Acquire(tls); b->size = 2;
    if (!p->first) p->first=b; else p->last->next=b;
    p->last=b; p->current=&b->size;
    if (p->splitter && !p->splitter->vtbl[0](p->splitter, old, &b->size)) return 0;
    return (u8*)&b->size + b->size;
}
u16 Packet_ComposeAtV(Packet* p, PacketUtil* f, int fc, va_list* ap) {   // sub_1D4C0
    assert(p && f && p->current); // Packet.cpp:0x8b
    int n = fc < 0 ? f->formatLen - f->index : fc;
    wp = p->current; written = Compose((u8*)wp+*wp, 4000-*wp, f->CurrentFormat(f), n, ap);
    f->AddIndex(fc);               // NOTE: original fc, so -1 moves back one char
    Packet_Advance(p, (i16)written); return written & 0xffff;
}
void Session_SendFmt(Session* s, const char* fmt, ...) {    // sub_2A5D0
    u64 a[2] = { r8, r9 };  // rdx=fmt, rcx=session; further args stay on caller stack
    Session_SendPacket(s, fmt, &a[0]);
}
void Session_SendPacket(Session* s, const char* fmt, va_list* ap) {  // sub_2A600
    assert(fmt); b = Acquire(tls); b->size=2;
    n = Compose(&b->fields, 0xf9e, fmt, -1, ap);
    assert((u16)(4000-b->size) >= (i16)n);
    b->size += (i16)n;
    EncryptChain(b, s->enc /*+0x108*/, s->dec /*+0x120*/);
    EnterCriticalSection(s+0x18); Enqueue(s,&b); LeaveCriticalSection(s+0x18);
    Release(b);
}
```
`Session_Enqueue` (sub_2A8B0): if `state(+0x50)!=5 || socket==-1` log 0x4e6 and return false;
`SendBufferDesc* d = SessionSendBuffer::Add(s->+0x48, chain)`;
`Connection::AsyncSend(..., WSABUFs, ..., ctx)`; failure → log 0x4f0.

### 5.4 Repeat handling

Compose (sub_1D950 / sub_1DC20 — same as ranking §5.3/5.4 but check THIS build's offsets):

```c
void BeginRepeat(PacketUtil* u, Packet* p) {
    int d = ++u->depth /*+0x3c*/;
    if (!p) { log(0x31); crash(0x32); return; }
    u16* wp = p->current;                 // may be null
    int freeBytes = wp ? 4000 - *wp : 0;
    if ((u16)freeBytes < 2) { log(0x36,freeBytes,u->fmt); crash(0x37); return; }
    if (d > 2) { log(0x3b,d,u->fmt); return; }          // non-fatal
    if (u->subTop < 0) { if (u->fmt[u->index] != 'C') { log(0x3f); crash(0x40); return; } }
    else if (u->sub[u->subTop].fmt[u->sub[u->subTop].index] != 'C') { log(0x45); crash(0x46); return; }
    u->countSlot[d] = (u16*)((u8*)wp + *wp);           // +0x18+8*d
    u->startIndex[d] = u->subTop<0 ? u->index : u->sub[u->subTop].index;  // +0x30+4*d
    if (u->subTop<0) u->index++; else u->sub[u->subTop].index++;
    *u->countSlot[d] = 0; Packet_Advance(p, 2);
}
void EndRepeat(PacketUtil* u) { ... validate fmt[startIndex[d]]=='C' ...;
    u->countSlot[d]=0; u->depth--; u->vtbl[7](u); }
```
`SkipRepeatBlock` (1D850) / `SkipRepeatBlockAt` (1DF20):
```c
fmt/idx = subTop<0 ? (u->fmt,&u->index) : (u->sub[subTop].fmt,&u->sub[subTop].index);
assert(fmt[*idx-1]=='C');
int nest=1; while (fmt[*idx]) { if (fmt[*idx]=='C') nest++; else if (fmt[*idx]==';') nest--;
                               (*idx)++; if (nest<=0) break; }
assert(NUL not reached);
```
`AdjustCounts` (1DE90): `for i=0..subTop: *countByte += (char)(oldEndLow - (char)savedEnd);
savedEnd = Packet_GetEnd(p);`

Decomposer (used by sub_0C6C0):
```c
u16 Decomposer_BeginRepeat(pdr, const u16* wireCount, u16 avail) {  // sub_1E060
    int d = ++pdr->depth /*+0x34*/;
    if (avail < 2) { log(0x108,avail); return 0xFFFF; }
    if (pdr->fmt[pdr->index] != 'C') { log/crash(0x10f,...); return 0xFFFF; }
    if (d > 2) crash(0x113); assert(wireCount != 0); // 0x114
    u16 n = *wireCount;
    *(u16*)((char*)pdr+0x20+2*d) = n;
    *(int *)((char*)pdr+0x28+4*d) = pdr->index;
    pdr->index++; pdr->offset /*+0x18*/ += 2;
    return n;
}
u16 Packet_DecomposeAt(Packet* p, PacketDecomposer* pdr, int fc, va_list* ap) {  // sub_1D700
    if (!pdr) { log/crash(0x1b8,"[packet], invalid pdr"); return 0; }
    if (!p->current) { log/crash(0x1bd,"invalid CurHeader"); return 0; }
    int size = p->current->size;
    if ((int)pdr->offset >= size-2) { log(0x1c5, pdr->offset, size, 2); return 0; }
    int n = fc<0 ? pdr->formatLen /*+0x10*/ - pdr->index : fc;
    const char* fmt = pdr->vtbl[5](pdr);                    // sub_01150: fmt+index
    u16 r = DecomposeFields((u8*)p->current + 2 + pdr->offset,
                            size - pdr->offset - 2, fmt, n, ap);
    pdr->index += fc;                                       // original fc!
    pdr->offset += (u16)r;
    return r;
}
// caller loop (sub_0C6C0): n = BeginRepeat(...); for(i=0;i<n;i++) DecomposeAt(p,pdr,
// fieldCount,&out...); pdr->vtbl[7](pdr) /* SkipRepeatBlock */; pdr->depth--;
```

### 5.5 Fragmentation

```c
bool Splitter_AddBuffer(Splitter* s, u16* prev, u16* next) {  // sub_011D0
    if (!s->cmd) { log/assert(0x39); return false; }
    if (!next) { log/assert(0x3f); return false; }
    s->last = (u32*)((u8*)next + *next + 2);
    *(u16*)((u8*)next + *next) = s->cmd;
    *s->last = 0xffffffff;
    *next += 6;                                     // size now 8
    if (!s->first) { s->first=s->last; *s->last=0; return true; }
    if (!prev) { log/assert(0x51); return false; }
    *s->first += (i16)(*prev - 8); return true;
}
bool Splitter_Finalize(Splitter* s, u16* last) {      // sub_012F0
    if (!s->cmd || !s->first) { log/assert(0x5f); return false; }
    *s->first += (i16)(*last - 8);
    u32* f = s->last; if (f != s->first) *f = 0;      // END_DATA
    s->first = 0; return true;
}
// inline in sub_17120 / sub_176A0 after the last EndRepeat:
if (packet.splitter) packet.splitter->vtbl[1](splitter, packet.last->size_word);
// Packet_Release then calls splitter->vtbl[2] = Clear (NOT Destroy as in ranking)
```

### 5.6 Receive validation and dispatch

```c
int Validate(handler, Session* s, u16* hdr, int avail, ..., PacketBuffer** out) { // sub_25280
    if (avail > 1) { short sz = *hdr;
        if (sz < 2 || sz > 4000) {
            LogWrite(0,L"src\\PacketBufferHandler.cpp",0x3f,
              L"== CRASH == [session], TrustedPacketBufferHandler; invalid packet size, "
              L"id:%I64X, header->size:%d", s->id, sz);
            Assert_FailW(..., same ...); return -1; }
        if (sz <= avail) { if (out) *out = (PacketBuffer*)hdr; return sz; } }
    return 0;                                   // need more bytes
}
bool Session_ProcessRecv(Session* s) {           // sub_2A370
    sb=s->recvBuf /*+0xe0*/; used=sb->used /*+0x48*/; consumed=0;
    while (s->minPacketSize /*+0x78*/ <= used-consumed) {
        n = s->handler /*+0xe8*/->vtbl[5](..., sb->data+consumed+0x4c, used-consumed, ..., &out);
        if (n < 0) goto fail; if (n == 0) break;
        if (!out) crash(0x235);
        Packet_Release(&local); local=out;
        if (!s->channel /*+0xb8*/->vtbl[0x30](channel,s,&local)) { log 0x3c4; goto fail; }
        consumed += n;
    }
    if (used < consumed) { log 0x3d2; goto fail; }
    if (consumed < used) memmove(sb->data+0x4c, sb->data+0x4c+consumed, used-consumed);
    sb->used -= consumed; return true;
fail: Packet_Release(&local); return false;
}
```

### 5.7 Encryption hook (sub_271A0)

```c
bool EncryptChain(PacketBuffer* b, Crypto* enc, Crypto* dec) {
    if (!enc) return true;
    for (; b; b = b->next) {
        if (b->encData) continue;
        u32 outLen = 0xfa2; int inLen = b->size - 2;
        if (dec) { int n = inLen; if (!dec->vtbl[8](dec, b+0x22, &n, ..., local)) inLen = n+2; }
        int err = enc->vtbl[0x20](enc, b+0x1e, &outLen, inLen, local);
        if (err) { log(0x3c7,"PacketBuffer, cannot ecrypt packet, error-code:%d",err); return false; }
        b->encData = b+0x1e; b->encLen = outLen;
    }
    return true;
}
```
UNVERIFIED which of `s+0x108`/`s+0x120` is encrypt vs decrypt (as in ranking).

---

## 6. Constants, enums, result codes, strings

* `0xfa0` 4000 max wire packet; `0xf9e` 3998 compose capacity; `0xfa8` 4008 receive buffer;
  `0xfa2` 4002 initial cipher capacity.
* `0x50a` PacketBuffer tag; `0x1000` pool block size; `0x2a` send-desc capacity; `0x200` (512)
  pool-list trim threshold; `0x3f0`/`0x28` send-desc strides.
* Fragment flags: `0xFFFFFFFF` MORE_DATA, `0` END_DATA, `>0` FIRST/total. 6 extra header bytes
  (8 including the length word).
* Repeat: depth 0..2, `-1` = none; subTop `-1` = none. `fieldCount` 0 or -1 = to NUL.
* `TrustedPacketBufferHandler::Validate`: -1 invalid size, 0 need more bytes, positive = size.
* Vtables: `0x53F68` RepeatPacketComposer(cursor), `0x7B238` RepeatPacketDecomposer(cursor),
  `0x53FB0` FragmentPacketSplitter, `0x74F48` TrustedPacketBufferHandler, `0x791A90`
  PacketBuffer, `0x792DA0` Session, `0x794268` SessionSendBuffer.
* Log source strings in this build use `src\...` (ranking uses `source\...`); the FragmentPacket
  file literal is `..\Packet\FragmentPacket.cpp`; PacketUtil.h asserts use the full garena build
  path under `...\bloodlib\include\PacketUtil.h`.
* Other verbatim strings (all level 0):
  `== CRASH == [fragment-packet-splitter], add buffer; command is null` (0x39),
  `... newHeader is null` (0x3f), `... prev header is null` (0x51),
  `== CRASH == [fragment-packet-splitter], finalize; command or total size is 0` (0x5f),
  `[packet], invalid pdr` (Packet.cpp 0x1b8),
  `== CRASH == [packet], invalid CurHeader` (0x1bd),
  `[packet], pdr->offset %d >= CurHeader->size %d - HEADER_SIZE %d` (0x1c5),
  `[packet], invalid buffer size, size:%d` (PacketUtil.cpp 0x108),
  `== CRASH == [packet], invalid format index, index:%d, char:%d` (0x10f),
  `== CRASH == [session], TrustedPacketBufferHandler; invalid packet size, id:%I64X, header->size:%d`
  (PacketBufferHandler.cpp 0x3f),
  `[session], cannot send packet; not connected, ...` / `async send failed` (Session.cpp 0x4e6/0x4f0),
  `[session], packet handler failed, ...` / `clear recv buffer error, ...` (0x3c4/0x3d2),
  `[session], send parameter is invalid, count %d, pbufferList: %p` (SessionBuffer.cpp 0x5e),
  `== CRASH == [session], SessionSendBuffer Initialize error` (0xd8),
  `== CRASH == [session], cannot remove send buffer; ...` (0xa3).
  No `FragmentPacketConcatenater::Add() failed, ...` messages exist in this binary.

---

## 7. Interfaces used from / provided to other subsystems

Provided: `Packet_ComposeFields` / `Packet_DecomposeFields`, `PacketUtil_*` cursor API,
`Packet_BeginAppend` / `Packet_AppendAndCompose` / `Packet_ComposeAtV` (via `sub_15630`),
`Packet_Decompose` / `Packet_DecomposeAt`, `Packet_Release`, `Session_SendFmt` (sub_2A5D0),
`Session_SendPacket` (sub_2A600), `Channel::SendPacket` (sub_25D60), `TrustedPacketBufferHandler`
(vtable slot 5 of the receive handler), `FragmentPacketSplitter` (3-slot vtable).
Used: TLS `PacketBuffer` pool / `VirtualAlloc` chunk allocator, `RefCntObject`
(`sub_066C0`/`sub_014C0`), `Crypto` vtable (+8 optional transform, +0x20 encrypt),
`Connection::AsyncSend`, IOCP completion, `LogWrite` / `Assert_FailW` / `Assert_FailA`,
`InitializeCriticalSection` / `EnterCriticalSection`, ODBC `SQLSetStmtAttrW` (only in the
misattributed `sub_01380`).

---

## 8. Differences from the ranking reconstruction

Verified with `python who.py rank <rva>`; all references below are to
`C:\serverside_re\ranking\RankingDaemon\src\BloodLib\` and `REPORT_packet.md`.

1. **No concatenater / no receive-side fragmentation.** Ranking has `FragmentPacketConcatenater`
   (`sub_02590`, `sub_02810`, `sub_25D0`, `sub_2EE20`, `sub_2EF30`) and its log messages. This
   binary has **none** (no functions, no strings). Ghidra's label
   `FragmentPacketConcatenater_Clone` on `sub_1E060` is spurious — that function is
   `RepeatPacketDecomposer::BeginRepeat`.
2. **Splitter vtable has 3 slots, not 8** (`0x53FB0`: AddBuffer/Finalize/Clear). Ranking's
   `Reset/GetInitialSize/Create/Destroy/dtor` and `PacketComposer::ctor` (`sub_02440`) do not
   exist; composers are built inline in the application handlers (`sub_17120`, `sub_176A0`).
   `Packet_Release` (sub_1D1D0) calls splitter slot **2 = Clear**; ranking calls slot 1 = Destroy.
3. **`PacketUtil` is split into two vtable variants** here: compose `0x53F68` (8 slots) and
   decompose `0x7B238` (8 slots). Ranking's single `PTR_LAB_2c570` (15 slots) plus cursor
   `PTR_FUN_2870` do not exist. The decomposer uses a different repeat layout (u16 values at
   `+0x20`, start indices at `+0x28`, depth `+0x34`, offset `+0x18`) and a no-op `AdjustCounts`
   (`sub_18610`); ranking has no repeat-decompose support.
4. **`PacketUtil_SetFormat` (sub_01040) is only the ranking `sub_02110`**; the full ctor that
   zeroes the repeat stacks is absent — callers zero the stack slots themselves (e.g.
   `sub_0C6C0`). `Reset` (sub_01170) is the only initialiser of depth/subTop.
5. **`PacketUtil_BeginRepeat` free-size test** is `(u16)(4000-*wp) < 2` → error here (ranking
   uses `freeBytes < 2` after a null check; same effective result). The `depth > 2` branch logs
   and returns **without** incrementing the count word in both.
6. **Source-file literals** are `src\Packet.cpp`, `src\PacketUtil.cpp`, `src\PacketBuffer.cpp`,
   `src\PacketBufferHandler.cpp`, `src\Session.cpp`, `src\SessionBuffer.cpp` (ranking: `source\...`).
   `FragmentPacket.cpp` keeps `..\Packet\FragmentPacket.cpp` in both.
7. **Log/assert macro**: this build passes no tag and no `__FUNCTION__`; line numbers differ from
   ranking's (e.g. `Unknown type %C` at `0xb1` here, same line in ranking but with extra args;
   EndRepeat sub-format assert at 99/100 here = `0x63/0x64` in ranking).
8. **Field engine `fieldCount == -1`**: here the caller `Session_SendPacket` passes `-1` directly,
   and the engine's unsigned `count <= index` test makes it mean "to NUL" (ranking's
   `Packet_ComposeAtV` converts -1 to `formatLen-index` first). `Packet_Decompose` also passes -1.
9. **`PacketBuffer_Acquire` leaves the size word 0**; `Packet_BeginAppend` / `Session_SendPacket`
   set it to 2. Ranking's `Acquire()` sets size=2 itself.
10. **Pool list trim threshold 0x200 (512)** here vs 64 in the ranking reconstruction
    (`PacketBufferPool_Release`); the batch allocator hands out 16 blocks at a time here.
11. **`Session_SendPacketPtr` / `Session_SendFmt` split**: ranking has both `sub_2E090` (send
    prebuilt packet) and `sub_2E060` (varargs wrapper). Here the varargs wrapper is `sub_2A5D0`
    and the prebuilt-packet path is inlined in the composer handlers (`sub_17120`/`176A0` call
    `sub_271A0` + `sub_2A8B0` directly). There is no standalone `Session_SendPacketPtr`.
12. **No `Packet_Finalize` helper**: ranking has `Packet_Finalize` calling splitter->Finalize;
    here the finalise call is inlined in each composer handler (vtable slot 1 with `packet.last`).
13. **`RepeatPacketComposer`/`RepeatPacketDecomposer` classes are RTTI-visible here** (vtables
    `0x53F68`/`0x7B238`) and are used with nested-looking `C ... ;` formats; ranking's
    reconstruction only had an implicit `PacketUtil` cursor and no repeat-decompose class.
14. `SessionSendBuffer` differs slightly: capacity 42 in both, but this build's `Grow`
    (sub_302D0) computes the next power of two on the initial path and `Initialize` uses
    strides `0x3f0`/`0x28` (not fully reconstructible from ranking).
15. `sub_01370` (Packet_ReleaseThunk) and `sub_01380` (ODBC statement release) are emitted in
    FragmentPacket.cpp's COMDAT region in this binary; no equivalent in ranking.
16. The shape-based rank matcher swaps two wrappers: `sub_1D4C0` (takes `va_list*`, i.e. the real
    `ComposeAtV`) maps to ranking `sub_2C560` (the varargs wrapper), while the varargs wrapper here
    is `sub_15630` (maps to no counterpart). Use the signatures in §2, not the rank names.

---

## 9. Open questions / UNVERIFIED

* `UNVERIFIED`: exact semantics of the byte patched by `sub_1DE90` (`AdjustCounts`). It adds
  `(char)(oldEndLow - (char)savedEnd)` to a byte per sub-format and refreshes `savedEnd` with
  `Packet_GetEnd`; no caller in this binary has `subTop >= 0`, so the path is dead here.
* `UNVERIFIED`: which of `Session+0x108` / `+0x120` is encrypt vs decrypt (same as ranking).
* `UNVERIFIED`: `f` decompose writes raw 4 bytes to a pointer (no float conversion) — whether
  callers always pass a `float*` is not determinable; no `f` format is used by this application.
* `UNVERIFIED`: the `o`, `s`, `b`, `K`, `P` format chars are implemented in the engine but **never
  used** by this daemon's application code; their vararg contracts are inferred from the
  engine switch only (they match ranking's verified implementation).
* `UNVERIFIED`: `sub_011D0`/`sub_012F0`/`sub_01360` are only reached through the 3-slot vtable;
  no direct callers, so the exact runtime values of the `total` field in a real fragmented packet
  were not observed (no live traffic used).
* `UNVERIFIED`: `sub_25690` is a console/broadcast helper with no direct callers in the image
  (probably invoked through a channel vtable); its exact caller and command id are unknown.
* `UNVERIFIED`: `sub_28EE0`, `2B4E0`, `2A7A0`, `1E1F0`, `01370` are tiny thunks with no direct
  callers; names are inferred from their bodies/vtable adjacency.
* `UNVERIFIED`: whether the `P` decompose "+4 spare bytes" quirk is intentional; verified only as
  `psVar13 < psVar11 + _Size + 4` in `sub_26D20`.

---

## 10. Reconstruction checklist

1. Implement `Compose`/`Decompose` exactly per §5.1/§5.2 including `u`, signed 16-bit `b/K/P`
   counts, the `P` +4-byte quirk, `fieldCount` 0/-1 semantics, and the file/line/log/assert
   literals in §4.5 (no tag/`__FUNCTION__`).
2. Define `PacketUtil` layout §3.1 with both vtables §3.1; `BeginRepeat`/`EndRepeat`/skip loops
   with depth limit 3 and sub-format awareness; define the **decomposer's different layout**
   (`+0x20` u16 counts, `+0x28` indices, `+0x34` depth, `+0x18` byte offset).
3. Define `Packet` (splitter/current/first/last at `+0x00/+0x08/+0x10/+0x18`) and `PacketBuffer`
   (§3.3) with the 4000-byte limit and 0x1000 pool blocks. `Packet_Release` calls splitter
   slot 2 (`Clear`), not `Destroy`.
4. Implement `Packet_BeginAppend`/`AppendAndCompose`/`ComposeAtV`/`Advance`/`Decompose`/
   `DecomposeAt` and the FragmentPacketSplitter 3-slot vtable; finalise explicitly at the end of
   a large reply (inline vtable slot 1 call in the handler). Do **not** implement a concatenater —
   this binary has none.
5. `Session_SendFmt` (sub_2A5D0): forward two register varargs in a local array; stack varargs are
   read directly from the caller's frame by the engine. `Session_SendPacket`: compose with
   `fieldCount=-1`, capacity `0xf9e`, encrypt, enqueue under `Session+0x18`.
6. `TrustedPacketBufferHandler::Validate`: `avail>1`, 2<=size<=4000, `size<=avail`, output raw
   pointer; return -1/0/size with the exact log text and session id argument.
7. `SessionProcessRecv`: min packet size at `Session+0x78`, receive buffer at `Session+0xe0`
   (used `+0x48`, data `+0x4c`, 4008 capacity), handler vtable slot 5, channel slot 0x30.
8. Reproduce the twelve format strings in §4.4 and their command ids where known (game hello
   success 2 / failures 3, game ping 5, manage hello success 2 / failures 3, manage ping 5,
   manage check 7, large replies 7).
