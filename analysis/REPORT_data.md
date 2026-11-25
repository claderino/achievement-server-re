# REPORT data

## 1. Summary

The daemon's `DataManager` (singleton at RVA `0xB77C8`, size `0x1F68` = allocation at `0xE770:line 0xAD`) owns **22 table handles**
(`TableHandle tables[22]`, stride `0x60`, at `DataManager+0x20`, count `0x16` at `+0x860`).
Each handle names one wildcard pattern (e.g. `AchievementData*.xml`), one schema descriptor
(a static `TableSchemaDesc` in `.rdata`, alias `L"achievement"`, etc.), the data root directory and
a per-file flag. All XML decoding is done by the statically linked **datareader** library; the
daemon calls its 5 exported entry points through pointers bound in `DataManager::InitInstance`
(`0xE770`) and then two `IDataReader` vtable methods (`LoadXml` slot `0x30`, `Finalize` slot
`0x40`). The wildcard enumeration itself is performed by `XmlReader_sv64.dll` (`FindFirstFileW`),
which `0xF2F0` loads with `LoadLibraryW` and initializes through `CreateXmlReader` + vtable slot 0.

The daemon never asks the library for an attribute by name. The complete XML schema — element
names, attribute names, numeric types, array counts, min/max and byte offsets inside each record —
is encoded in 20 static `TableSchemaDesc` objects in `.rdata` (aliases listed in §6). I decoded
them from the image; §3 gives the record layouts with offsets and types. The two most important
tables are `achievement` (key `(id,step)`, record `0xB0`-ish bytes) and `achievement-register`
(key `(id,type)`, record at least `0x68..0xB0` bytes depending on subtype; 56 subtypes numbered
0..55).

After loading, `0xF550` links achievement records to the registers they reference and recomputes
`score-sum`; `0xFA40` validates register subtype invariants and groups every register record into
56 arrays at `DataManager+0x1CC8 + subtype*8` with counts at `+0x1E88 + subtype*4`. Those arrays
are the "matching rules" consumed inline by the event handlers (vtable slot `0x70` of a table =
`FindByKey`). No dedicated public lookup wrapper exists: every lookup is a direct
`table->vt[0x70](table, key)` call from `Pc.cpp`, `ProcessAchievementEvent.cpp`, etc. (47 sites,
listed in §7).

**Everything in this report is derived from the unpacked image (ImageBase `0x140000000`; all RVAs
here are of that image) and from read-only XML under `D:\service\AchievementDaemon\data\`.**

## 2. Functions

### DataManager.cpp (all 32 functions, RVA `0x0E770..0x12760`)

| RVA | Inferred C++ signature | Purpose |
|---|---|---|
| `0x0E770` | `bool DataManager::InitInstance(int version)` | Binds 5 datareader entry points into globals `0xB6D98..0xB6DB8`, checks version `L"32"`, calls Setup, CreateDataReader, CreateAliasMap (`vt+0x10`), CreateElReader (`vt+0`), allocates the manager (0x1F68 bytes, `data\DataManager.cpp:0xAD`) and calls ctor `0xEAA0`. Logs at lines 0x88/0x90/0x99/0xA5. |
| `0x0EA00` | `void DataManager::dtor_alias_vector(void)` | Clears the vector at `+0xEC8` (dtor `0x10FA0`) and frees `+8` via memory manager `vt+0x38`. |
| `0x0EA50` | `void DataManager::dtor_register_vector(void)` | Same for the vector at `+0x15C8` (dtor `0x10EC0`). |
| `0x0EAA0` | `DataManager* DataManager::DataManager(IDataReader*, IAliasMap*, IElReader*)` | Initializes fields `+8/+0x10/+0x18`, zeroes the 21 tables and the 56 index arrays, builds data-path strings (`"%s"`, `"%s\\zone\\*"`, `"%s\\quest"` at `+0x864/+0xA6C/+0xC74`), fills all 22 `TableHandle`s (schema pointer, directory, wildcard), sets `tableCount=0x16`, initializes two std::map objects (`+0xE90`, `+0xEB0`) and two vectors (`+0xEC8`, `+0x15C8`). |
| `0x0F2F0` | `bool DataManager::LoadAllXml(void)` | `LoadLibraryW(L"XmlReader_sv64.dll")`, `GetProcAddress("GetInterfaceVersion"/"CreateXmlReader"/"DestroyXmlReader")`, calls XmlReader `vt[0](0,0,0)`, `ElReader::Initialize` (`vt[0]`) with 0x16-byte descriptor `0x7AA4F0`, `IDataReader::LoadXml` (`vt[0x30]`) with table array `+0x20`, count 0x16, flag 1; `IDataReader::Finalize` (`vt[0x40]`); replaces NULL tables by `DrNullDataTable` vtable `0x7F098`; calls `0xF550` and `0xFA40`; destroys reader and frees library. Logs at 0x13E/0x148/0x14D/0x152/0x157/0x161. |
| `0x0F550` | `bool DataManager::LinkAchievementsToRegisters(void)` | Iterates the `achievement-register` table, marks chained subtypes 1..N as hidden, then for each achievement resolves up to 5 `register-ref-N` via the register table (`vt[0x70]`), checks job match, fills `register->achievement[0..7]` (`+0x28..+0x60`) and ORs `register->flags(+0x23)`, computes `achievement->score_sum(+0xAE)`, sets `reward_kind(+0x90)` and asserts on duplicate reward. Lines 0x1BF/0x1C6/0x1D8/0x208. |
| `0x0FA40` | `bool DataManager::ValidateRegistersAndBuildIndices(void)` | Iterates registers: validates subtype-specific invariants (increment-from-client, persistent, party-battle-type, skill-training-subject), then counts records per subtype (0..0x37) and calls `0x10190` to build 56 arrays `+0x1CC8[subtype]` / counts `+0x1E88[subtype]`. Lines 0x236/0x249/0x258/0x263/0x278/0x281/0x288/0x2CF. |
| `0x10190` | `bool DataManager::BuildRegisterIndex(subtype)` | Switch on register `type` (0..0x37): for the 1-element cases copies `+0x68` pointer, for the 8-element cases iterates `+0x68..+0xA0`, for cases 9/10 builds a range map, for case 0xD looks up a `fielditem` and iterates its 4 `use-skill3` values, for 0x36 looks up `skill-training-room-group` and iterates its 8 `subject-id` values. Calls `0x10750` / `0x108F0`. |
| `0x10750` | `void DataManager::IndexInsert(map*, key64, record**)` | Inserts `(name-pointer from record+8, int from extra param)` into one of the three private std::maps (`+0xE90` / `+0xEB0` / `+0xEC8` families), skipping duplicates; uses node ctor `0x12760` and tree-insert `0x12100`. |
| `0x108F0` | `void DataManager::IndexInsertRanges(map*, map*, record*, int* values, bool* flags, bool, bool)` | 8 iterations: if flag false → `0x10BB0` else `0x10CF0`; then expands the neighbour range via the map's lower/upper bound. |
| `0x10BB0` | `void DataManager::IndexInsertRangeUnfiltered(...)` | Iterates map range `[lower,upper)` and calls `0x10750` for each element's `+8` string. |
| `0x10CF0` | `void DataManager::IndexInsertRangeFiltered(..., char lo, char hi)` | Same, but calls `0x10750` only when `values[i] >= lo` (the `+0xF` byte of the node's key buffer). |
| `0x10E60` | `MapNodeAllocator::MapNodeAllocator()` | std::_Tree allocator shim: node-size 0x38, sentinel flags `+0x20/+0x21 = 1` (allocator from `0xB7428 vt[0x18]`). |
| `0x10EC0` | `void MapZero_Destroy(map*, out*, iterator, iterator)` | std::_Tree erase range, sentinel byte `+0x21`. |
| `0x10FA0` | `void MapOne_Destroy(map*, out*, iterator, iterator)` | std::_Tree erase range, sentinel byte `+0x31`. |
| `0x11080` | `void* MapZero_Erase(map*, out*, iterator)` | std::_Tree erase one node (sentinel `+0x31`). |
| `0x113F0` | `void MapZero_Clear(map*)` | recursive tree destroy + reset. |
| `0x11480` | `void* MapOne_Erase(map*, out*, iterator)` | std::_Tree erase one node (sentinel `+0x21`). |
| `0x117F0` | `void MapOne_Clear(map*)` | recursive tree destroy + reset. |
| `0x11880` | `void* MapTwo_Erase(map*, out*, iterator)` | std::_Tree erase one node (sentinel `+0x29`). |
| `0x11BF0` | `void MapTwo_Clear(map*)` | recursive tree destroy + reset. |
| `0x11C60` | `void MapTree_RotateLeft(map*, node*)` | std::_Tree rotation (child `+0x10`). |
| `0x11CC0` | `void MapTree_RotateRight(map*, node*)` | std::_Tree rotation (child `+0`). |
| `0x11D20` | `void MapZero_DestroyRecursive(map*, node*)` | recursive post-order free. |
| `0x11D90` | `void MapTree_RotateLeft2(map*, node*)` | rotation variant. |
| `0x11DF0` | `void MapTree_RotateRight2(map*, node*)` | rotation variant. |
| `0x11E50` | `void* MapZero_Insert(map*, out*, bool left, node* parent, node* new)` | std::_Tree insert + rebalance (max `0xAAAAAAAAAAAAAA8` nodes). |
| `0x12100` | `void* MapOne_Insert(...)` | same, sentinel `+0x20` (max `0x1FFFFFFFFFFFFFFD`). |
| `0x123B0` | `void* MapTwo_Insert(...)` | same, sentinel `+0x28`. |
| `0x12660` | `Node0* MapNode0_Ctor(allocator*, void const* key)` | allocates 0x28; key fields at `+0x18/+0x1C`. |
| `0x126E0` | `Node1* MapNode1_Ctor(allocator*, void const* key)` | allocates 0x30; key fields at `+0x18/+0x20`. |
| `0x12760` | `Node2* MapNode2_Ctor(allocator*, void const* key)` | allocates 0x38; key fields at `+0x18/+0x20/+0x28`. |

### Compiled-in template instances in the scope range (`0x064A0..0x12760`)

| RVA | Module | Inferred C++ signature / purpose |
|---|---|---|
| `0x064A0` | AutoKeyTable.cpp | `wchar_t** CopyKeys0(wchar_t** first, wchar_t** last, wchar_t** dst)` — copies 0x18-byte key records. |
| `0x064F0` | AutoKeyTable.cpp | same for 0x20-byte key records. |
| `0x06540` | AutoKeyTable.cpp | vtable setter for a table object (installs `0x6550` in slot 0). |
| `0x06550` | AutoKeyTable.cpp | destructor/Release shim (installs vtable then calls `0x13D0`). |
| `0x06575` | AutoKeyTable.cpp | tiny helper (leaf, 11 bytes). |
| `0x06580` | AutoKeyTable.cpp | vtable setter (companion of `0x6540`). |
| `0x065C0` | AutoKeyTable.cpp | destructor/Release shim (companion of `0x6550`). |
| `0x065F0` | AchievementEvent.cpp | `AchievementEvent::AchievementEvent()` — base event ctor (vtable slot 4 = `_purecall`). |
| `0x066C0` | DataReaderLib_StlMemory.h | `RefCnt_AddRef` (already named). |
| `0x090C0` | AutoKeyTable.cpp | `std::vector<T>::insert` for 0x18-byte elements. |
| `0x09150` | AutoKeyTable.cpp | `std::vector<T>::erase`/shrink for 0x18-byte elements. |
| `0x091B0` | AutoKeyTable.cpp | `AutoKeyTable<...>::ReleaseIterator`-style helper. |
| `0x09290` | AutoKeyTable.cpp | vector capacity helper. |
| `0x09300` | AutoKeyTable.cpp | leaf helper (31 bytes). |
| `0x09320` | AutoKeyTable.cpp | vector growth (`vector<T> too long`, allocation via `0xB7428 vt[0x18]`). |
| `0x09570` | AssociativeTable.cpp | leaf: table vtable setter. |
| `0x095D0` | AssociativeTable.cpp | table destruction / release helper. |
| `0x097E0` | AssociativeTable.cpp | map/vector cleanup helper. |
| `0x09910` | AssociativeTable.cpp | iterator helper. |
| `0x099A0` | AssociativeTable.cpp | iterator helper. |
| `0x09A20` | Timer.cpp | `Timer` helper (vector/allocator shim). |
| `0x09A50` | Timer.cpp | `Timer` helper. |
| `0x09A90` | Timer.cpp | leaf helper. |

UNVERIFIED: the exact class/template specializations of the small `AutoKeyTable.cpp` /
`AssociativeTable.cpp` functions at `0x064A0..0x099A0` (the compiler emitted them as COMDATs
without RTTI); the sizes/strides above are taken from their assembly. They are framework code,
not data semantics.

## 3. Data structures

### 3.1 DataManager object (size `0x1F68`, allocated at `0xE770:line 0xAD`)

| Off | Type | Meaning |
|---|---|---|
| `+0x08` | `IDataReader*` | library manager (`0x3CEB0`), methods via vtable. |
| `+0x10` | `IAliasMap*` | alias map (`vt[0x10]` of manager). |
| `+0x18` | `IElReader*` | element reader (`vt[0]` of manager). |
| `+0x20..+0x81F` | `TableHandle tables[22]` | 0x60-byte descriptors; index = `subtype`-independent table number. |
| `+0x860` | `u32` | table count = 0x16 (`0xEAA0`). |
| `+0x864` | `wchar_t[0x104]` | data root, `swprintf_s("%s", config data-path)`. |
| `+0xA6C` | `wchar_t[0x104]` | `swprintf_s("%s\\zone\\*")` (strings `0x7DFA0`). |
| `+0xC74` | `wchar_t[0x104]` | `swprintf_s("%s\\quest")` (string `0x7DFB8`) — used by the quest table. |
| `+0xE80` | table pointer | seeded with `IDataReader::vt[0x20]` object; default/null table slot. |
| `+0xE90` | `std::map` | index; nodes size 0x28 (ctor `0x12660`, insert `0x12100`). |
| `+0xEB0` | `std::map` | index; nodes size 0x30 (ctor `0x126E0`, insert `0x123B0`). |
| `+0xEC8` | `std::vector` | 0x38-byte elements, dtor `0xEA50`/`0x10FA0`. |
| `+0x15C8` | `std::vector` | 0x38-byte elements, dtor `0xEA50`/`0x10EC0`. |
| `+0x1CC8..+0x1E87` | `Record* by_subtype[56]` | 56 arrays filled at `0xFA40`; array for subtype N at `+0x1CC8+N*8`, count at `+0x1E88+N*4`. |
| `+0x1E88..+0x1F77` | `int subtype_count[56]` | counts for the arrays above. |

Other table handles as used by event code: `+0xEF0`, `+0xF10`, `+0xF90`, `+0xFB0`, `+0x10B0`
(iterators over other tables), `+0xE80` (achievement id→records with slot `0x60` call in
`sub_1AC50` etc.).

### 3.2 TableHandle (0x60 bytes; from `0xEAA0`)

| Off | Type | Meaning |
|---|---|---|
| `+0x00` | `void* table` | filled by the loader; NULL → replaced by `DrNullDataTable` vtable `0x7F098` (`0xF2F0`). |
| `+0x08` | `TableSchemaDesc** schema` | pointer to the static alias-pointer slot (e.g. `&PTR_u_achievement` at `0x6BE10`). |
| `+0x10` | `wchar_t* dir` | data root (`+0x864`) or `+0xC74` for quests. |
| `+0x18` | `wchar_t* pattern` | wildcard string (`0x7DFD0..0x7E418`). |
| `+0x20` | `u8` | flag = 0. |
| `+0x28` | `u16*` | `&DAT_0x753AAC` (packed constant, likely a default/separator descriptor; UNVERIFIED). |
| `+0x30,+0x38` | `u64` | 0 (runtime). |
| `+0x40` | `u32` | 0 (runtime). |

**Table handle index → file / schema** (from `0xEAA0`; base `+0x20`, stride `0x60`):

| idx | handle | alias / schema RVA | wildcard (string RVA) |
|---|---|---|---|
| 1 | `+0x80` | achievement `0x6BE10` | `AchievementData*.xml` (`0x7DFD0`) |
| 2 | `+0xE0` | achievement-register `0x6B6A0` | `AchievementRegisterData*.xml` (`0x7E000`) |
| 3 | `+0x140` | bossnpc `0x68350` | `BossNpcData*.xml` (`0x7E040`) |
| 5 | `+0x200` | effect `0x67F70` | `EffectData*.xml` (`0x7E068`) |
| 6 | `+0x260` | faction `0x64360` | `FactionData*.xml` (`0x7E088`) |
| 7 | `+0x2C0` | fielditem `0x64120` | `FielditemData*.xml` (`0x7E0B0`) |
| 8 | `+0x320` | filter `0x63F30` | `FilterData*.xml` (`0x7E0D8`) |
| 9 | `+0x380` | item-brand `0x63820` | `ItemBrandData*.xml` (`0x7E1F0`) |
| 10 | `+0x3E0` | item `0x63690` | 7 semicolon-separated patterns `0x7E100` |
| 11 | `+0x440` | itemtransformrecipe `0x63070` | `ItemTransformRecipeData*.xml` (`0x7E218`) |
| 12 | `+0x4A0` | npc `0x62F30` | `NpcData*.xml` (`0x7E258`) |
| 13 | `+0x500` | quest `0x62C90` | `QuestData*.xml` (`0x7E418`), dir `+0xC74` |
| 14 | `+0x560` | skill3 `0x618D0` | `Skill3Data*.xml` (`0x7E278`) |
| 15 | `+0x5C0` | skill-inheritance `0x61680` | `SkillInheritanceData*.xml` (`0x7E298`) |
| 16 | `+0x620` | skill-training-room-group `0x614F0` | `SkillTrainingRoomGroupData*.xml` (`0x7E310`) |
| 17 | `+0x680` | skill-training-room-subject `0x61300` | `SkillTrainingRoomSubjectData*.xml` (`0x7E350`) |
| 18 | `+0x6E0` | skillvariation3 `0x61180` | `SkillVariation3Data*.xml` (`0x7E2D0`) |
| 19 | `+0x740` | teleport `0x60F90` | `TeleportData*.xml` (`0x7E398`) |
| 20 | `+0x7A0` | tendency-field `0x60D50` | `TendencyFieldData*.xml` (`0x7E3C0`) |
| 21 | `+0x800` | zoneenv2 `0x60BC0` | `ZoneEnv2Data*.xml` (`0x7E3F0`) |

Indices 0 and 4 have no descriptor (the loader is still told 22 handles).

### 3.3 Static schema descriptors (`.rdata`; decoded from the image)

`TableSchemaDesc`: `+0` alias wide string, `+8` u32 type id, `+0xC` u32 data version,
`+0x10` `ElementDesc*`, `+0x18` u8 element count, `+0x20` u16 record-size hint, `+0x24` u32 flags.
`ElementDesc` (0x38): `+0` element name (`table`, `record`, `quest`, …), `+8` u8 flags
(1 = record element), `+0x10` `ColumnSet*`, `+0x18` u16 column count, `+0x1A` u16 record size.
`ColumnSet`: `+0` `ColumnDesc*`, `+8` child-element array, `+0x10` buffer, `+0x18` u16 column
count, `+0x1A` u16 child count.
`ColumnDesc` (0x58): `+0` attribute name, `+8` aux (indexed alias table / default), `+0x10` u8
type code, `+0x11` u8 required flag, `+0x12` u8 array length, `+0x13` u8 min count, `+0x20` i64
min, `+0x28` i64 max, `+0x38` default wide string, `+0x48` u16 offset in record, `+0x4A` u16
element size. Child entry (0x20): `+0` name (matched against XML attribute `type=`), `+8`
`ColumnDesc*` (its columns), `+0x10` buffer, `+0x18` u16 count, `+0x1A` u16 record size.

Aliases / ids / versions (`type-id`/`version` pair as u32/u32):
`achievement 1/0xE`, `achievement-register 2/0x1F`, `bossnpc 3/0x10`, `effect 5/0xED`,
`faction 6/0x13`, `fielditem 7/0x38`, `filter 8/0x3A`, `item-brand 9/3`,
`item 0x1000A/0x136`, `itemtransformrecipe 0xB/0x1A`, `npc 0xC/0xE8`,
`quest 0x1000D/0x100`, `skill3 0x3000E/0xE1`, `skill-inheritance 0xF/3`,
`skill-training-room-group 0x10/6`, `skill-training-room-subject 0x11/5`,
`skillvariation3 0x10012/4`, `teleport 0x13/0x14`, `tendency-field 0x14/7`, `zoneenv2 0x15/0x22`.
The version halves correspond to the `version="0.14"`, `version="0.31"`, etc. attributes in the
XML `<table>` element.

Type codes (inferred from min/max + observed column sizes; consistent across all 20 schemas):
`0x01` u8, `0x02` u16, `0x03` i32, `0x04` i64, `0x06` bool (`y/n`), `0x07` `wchar_t*`,
`0x08` u8 enum, `0x0A` `wchar_t*[N]`, `0x0B` 16-byte fixed struct, `0x17` u8 enum (job/race).

### 3.4 Records (byte offsets from decoded ColumnDesc)

**AchievementRecord** (alias `achievement`, 19 columns; child none):
`+0x08` u16 `id` (min 1 max 0x11000, required), `+0x0A` u16 `step` (1..8, required),
`+0x0C` u8 `job` (required), `+0x10` `wchar_t* alias` (max len 0x70, required),
`+0x18` bool `deprecated`, `+0x19` bool `complete-from-client`,
`+0x20` `wchar_t* register-ref[5]`, `+0x48` u8 `register-type[5]`,
`+0x50` i32 `register-value[5]`, `+0x64` bool `progress-show`,
`+0x65` bool `progress-step-register-clear[5]`, `+0x70` `wchar_t* step-complete-reward-item[2]`,
`+0x80` i16 `step-complete-reward-item-count[2]`, `+0x88` i64 `step-complete-reward-game-cash`,
`+0x90` u8 `step-complete-reward-type`, `+0x98` `wchar_t* step-complete-reward-final-item[2]`,
`+0xA8` i16 `step-complete-reward-final-item-count[2]`, `+0xAC` i16 `current-step-score`,
`+0xAE` i16 `score-sum` (computed by `0xF550:0x637`). Also `+0x70/+0x88` used as reward flags
in `0xF550` (`reward_kind` at `+0x90`: 0 none, 1 item, 2 cash; assert `1 < count` at line 0x208).

**AchievementRegisterRecord** (alias `achievement-register`; 10 base columns + 56 subtype layouts):
base: `+0x08` u16 `id` (1..0x1100, required), `+0x0A` u8 `job` (required),
`+0x10` `wchar_t* alias` (required), `+0x18` u16 `version` (1..0x100),
`+0x1C` i32 `max-value`, `+0x20` bool `for-newbie-care`, `+0x21` bool `persistant`,
`+0x22` bool `increment-from-client`, `+0x23` bool `progress-show`,
`+0x28` `u64 achievement_key[8]` (filled by `0xF550` with `*(u64*)(achievement+8)`, not from XML),
`+0x68..` subtype-specific union. Subtype id is read from `record+2` (i16) and equals the child
index. The 56 subtype layouts (`type=` attribute) are:

| N | subtype / fields at `+0x68+` |
|---|---|
| 1 | `kill-boss-npc`: i64/u64 `boss-npc`; bool `first-attacker` +0x70, `last-attacker` +0x71, `team-broadcast` +0x73; i8 `max-level` +0x72, `party-member-min-count` +0x75, `party-member-max-count` +0x76; u8 `difficulty-type` +0x74, `party-same-job` +0x77; i16 `max-combat-sec` +0x78. |
| 2 | `kill-npc`: `wchar_t* npc[8]` +0x68, `wchar_t* faction` +0xA8. |
| 3 | `kill-pc`: `wchar_t* faction` +0x68, u8 `race` +0x70, u8 `target-job` +0x71, i8 `above-level` +0x72, i8 `below-level` +0x73, i32 `zone[4]` +0x74. **This is the "matching rule" record used by `0x18A60`.** |
| 4 | `equip-item-brand-n`: `item-brand[8]` +0x68, u8 `equip-type[8]` +0xA8, i8 `item-min-level[8]` +0xB0. |
| 5/6/7 | `equip-item-n` / `use-grocery` / `use-grocery-n`: `item[8]` +0x68. |
| 8 | `use-grocery-brand-n`: `item-brand[8]` +0x68. |
| 10 | `use-skill-to-npc`: i32 `skill-id[8]` +0x68, bool `skill-include-children[8]` +0x88, u8 `skill-variation-index` +0x90, i8 `skill-variation-min-level` +0x91, `npc[4]` +0x98, u8 `effect-attribute` +0xB8, bool `killed` +0xB9. |
| 11 | `defend-npc-skill`: `npc-skill` +0x68, i32 `skill-id[8]` +0x70, bool `skill-include-children[8]` +0x90, u8 `skill-variation-index` +0x98, i8 `skill-variation-min-level` +0x99, u8 `skill-defend-result` +0x9A. |
| 13 | `pc-dead`: bool `restoration` +0x68, `timeout` +0x69. |
| 14 | `use-gadget-to-npc`: `gadget` +0x68, `npc` +0x70. |
| 15 | `quest-complete`: `quest` +0x68. |
| 16 | `quest-complete-count`: u8 `reset-type` +0x68, `reset-by-acquire-time` +0x69. |
| 17 | `tendency-quest-complete-count`: 16-byte `required-attraction` +0x68, u8 `tendency-id` +0x78. |
| 18/19 | `duel-win-count` / `duel-grade`: u8 `duel-type` +0x68. |
| 20 | `manipulate-env`: `env2[8]` +0x68, u8 `env2-state[8]` +0xA8. |
| 21 | `exchange-faction-score-count`: `npc` +0x68, i8 `min-exchange-score` +0x70. |
| 22 | `teleport-count`: `teleport` +0x68. |
| 23/24 | `help-restoration` / `help-resurrect`: i32 `zone[4]` +0x68. |
| 25/26/27 | `get-contribution-count` / `get-contribution-score` / `give-faction-score-to-refiner`: `npc[8]` / `npc[8]` / `env2[8]` +0x68. |
| 30 | `growth-item`: `seed-item-brand` +0x68, `feed-item-brand` +0x70, i8 `seed-item-before-level` +0x78, `seed-item-growth-level` +0x79, `feed-item-level` +0x7A. |
| 31 | `attach-equip-gem-piece`: `primary-item-brand` +0x68, `secondary-item-brand` +0x70, i8 `primary-item-grade` +0x78, `secondary-item-grade` +0x79, bool `max-potential` +0x7A. |
| 32 | `decompose-item`: `item-brand` +0x68, i8 `item-grade` +0x70, `item-level` +0x71, u8 `equip-type` +0x72, bool `equip-gem-only` +0x73, i8 `weapon-gem-level` +0x74. |
| 33 | `decompose-item-n`: `item[8]` +0x68. |
| 34 | `decompose-item-equip-type-n`: `item-brand` +0x68, i8 `item-grade` +0x70, `item-level` +0x71, u8 `equip-type[8]` +0x72. |
| 35 | `decompose-item-weapon-gem-level-n`: `weapon-gem-brand` +0x68, i8 `weapon-gem-grade` +0x70, `weapon-gem-level[8]` +0x71. |
| 36 | `attach-gem-to-weapon`: `weapon-brand` +0x68, i8 `weapon-grade` +0x70, `weapon-gem-brand` +0x78, i8 `weapon-gem-grade` +0x80, `weapon-gem-level` +0x81. |
| 37 | `attach-gem-to-weapon-n`: `weapon-brand` +0x68, i8 `weapon-grade` +0x70, `weapon-gem[8]` +0x78. |
| 38–42 | `awakening-item`, `transform-item-brand`, `transform-item`, `zero-durability`, `repair-item`: brands/items and u8 `result` / grades. |
| 43–46 | `detach-post-attachment-*`: u8 `reason` +0x68, i32 `min-received-money` +0x6C, `item[8]` +0x68 etc. |
| 47–52 | `inventory-size`, `wardrobe-size`, `depot-size`, `pc-level`, `pc-mastery-level`, `client-only`: no subtype fields (size 0x68). |
| 53/54 | `party-battle-win-count` / `party-battle-challenge-count`: u8 `party-battle-type` +0x68 (must be nonzero — asserts at 0xFA40 lines 600 / 0x263). |
| 55 | `skill-training-subject-complete`: `wchar_t* skill-training-room-group` +0x68. |

**Other record layouts** (all offsets verified from the schema):
- `bossnpc`: `wchar_t* alias` +0x10 only.
- `effect`: i32 `id` +0x8 (required), `wchar_t* alias` +0x10; 0x468 child types (`type=` names such as `hp-damage`, `resurrection`, `Modify-Ability-N`), each 0x18 bytes.
- `faction`: u8 `id` +0x8, `alias` +0x10, bool `main-faction` (offset 0! UNVERIFIED semantics), u8 `category` +0x18.
- `fielditem`: i32 `id` +0x8, `alias` +0x10, `wchar_t* use-skill3[4]` +0x18.
- `filter`: i64 `id` +0x8, `alias` +0x10, 44 child types (`race`,`job`,…), each 0x18.
- `item`: i32 `id` +0x8, u8 `level` +0xC, `alias` +0x10, `brand` +0x18, u8 `equip-type` +0x20, u8 `item-grade` +0x21; children weapon/costume/grocery/gem/accessory/enchant (gem 0x58 with `weapon-gem-level` at +0x2A etc.).
- `item-brand`: i32 `id` +0x8, `alias` +0x10.
- `itemtransformrecipe`: `alias` +0x10 only.
- `npc`: `alias` +0x10, `boss-npc` +0x18, u8 `level` +0x20, u8 `mastery-level` +0x21, `faction` +0x28.
- `quest`: u16 `id` +0x8, `alias` +0x10, u8 `category` +0x18, u8 `reset-type` +0x19, u8 `reset-by-acquire-time` +0x1A; plus 22 further elements (`filter`, `mission`, `case`, `mission-step`, `acquisition`, …) with nested `ColumnSet`s.
- `skill3`: i32 `id` +0x8, i8 `variation-id` +0xC, `alias` +0x10; children active-skill/passive-skill/action (0x18).
- `skill-inheritance`: i32 `skill-id` +0x8, `parent-skill-id` +0x10.
- `skill-training-room-group`: i32 `id` +0x8, `wchar_t* subject-id[8]` +0x10, `wchar_t* achievement` +0x50.
- `skill-training-room-subject`: i32 `id` +0x8, children class-training/boss-training (0x10).
- `skillvariation3`: i32 `skill-id` +0x8, u8 `variation-id` +0xC, u8 `variation-level[10]` +0x10.
- `teleport`: u16 `id` +0x8, `alias` +0x10, u8 `required-pc-level` +0x18, `required-faction-level` +0x19.
- `tendency-field`: i32 `id` +0x8, `alias` +0x10.
- `zoneenv2`: `alias` +0x10, 14 child types (`chest`,`portal`,`gate`,…), each 0x18.

### 3.5 Matching rule (runtime)

`ProcessAchievementEvent_CheckMatchingRule` (`0x18A60`) iterates the array at
`DataManager+0x1CE0` (= subtype 3 `kill-pc`) with count at `+0x1E94`. Each element is an
`AchievementRegisterRecord*`; matching fields are exactly the `kill-pc` subtype fields:
`faction` +0x68 (0 = any; compared against event's i64 at +0x80), `target-job` +0x71,
`race` +0x70, `above-level` +0x72 (rule >= delta), `below-level` +0x73 (delta <= rule),
where `delta = (i8)event[0x81] - (i8)event[0x69]`; `zone[4]` +0x74..+0x83 compared against
event+0x88 (empty = any). On match it calls `0x15B20(pc, rule, 1)` (`Pc_IncrementRegister`).

## 4. Externally visible behaviour

### 4.1 Wildcard patterns (wide strings, RVA `0x7DFD0..0x7E418`)

`AchievementData*.xml` (`0x7DFD0`), `AchievementRegisterData*.xml` (`0x7E000`),
`BossNpcData*.xml` (`0x7E040`), `EffectData*.xml` (`0x7E068`), `FactionData*.xml` (`0x7E088`),
`FielditemData*.xml` (`0x7E0B0`), `FilterData*.xml` (`0x7E0D8`),
`WeaponData*.xml;CostumeData*.xml;GroceryData*.xml;GemData*.xml;AccessoryData*.xml;EnchantData*.xml;QuestItemData*.xml` (one semicolon-separated group, `0x7E100`),
`ItemBrandData*.xml` (`0x7E1F0`), `ItemTransformRecipeData*.xml` (`0x7E218`),
`NpcData*.xml` (`0x7E258`), `Skill3Data*.xml` (`0x7E278`),
`SkillInheritanceData*.xml` (`0x7E298`), `SkillVariation3Data*.xml` (`0x7E2D0`),
`SkillTrainingRoomGroupData*.xml` (`0x7E310`),
`SkillTrainingRoomSubjectData*.xml` (`0x7E350`), `TeleportData*.xml` (`0x7E398`),
`TendencyFieldData*.xml` (`0x7E3C0`), `ZoneEnv2Data*.xml` (`0x7E3F0`),
`QuestData*.xml` (`0x7E418`). Directory helpers: `"%s\\zone\\*"` (`0x7DFA0`) and
`"%s\\quest"` (`0x7DFB8`). The actual files on disk follow exactly this shape, e.g.
`AchievementData.xml` `<table release-module="ItemData" release-side="achievement" type="achievement" version="0.14">` with `<record alias=... current-step-score=... id=... job=... progress-show=... register-ref-1=... register-type-1=... register-value-1=... step=.../>`;
`AchievementRegisterData.xml` `version="0.31"` with `type="kill-npc"`, `npc-1=...`,
`persistant="y"`, `max-value=...`; the `-N` suffixes map positionally to array elements 0..N-1.

### 4.2 Log / assert lines emitted by this subsystem (`data\DataManager.cpp`, W strings)

`0x7DD90` `[datamanager], InitInstance, datareader version invalid, loaded:%s, required:%s` level 0 line 0x88;
`0x7DE30` `... datareader setup failed` line 0x90;
`0x7DEA0` `... datareader creation failed` line 0x99;
`0x7DF10` `... aliasmap & elreader creation failed` line 0xA5;
`0x7E440` `failed to load xml reader library., module:%s` line 0x13E;
`0x7E4A0` `failed to initialize xml reader, module:%s` line 0x148;
`0x7E4F8` `failed to setup elreader` line 0x14D;
`0x7E530` `failed to load alias` line 0x152;
`0x7E560` `failed to load table` line 0x157;
`0x7E590` `failed to construct data` line 0x161;
`0x7E5D0` `[datamanager], invalid reference, achievement-register null type, register:%s, achievement:%s` line 0x1BF;
`0x7E690` `== CRASH == ... not match job ...` line 0x1C6;
`0x7E7C0` `== CRASH == ... too many achievement register ...` line 0x1D8;
`0x7E870` `== CRASH == ... loadHiddenFieldFromAchievement, duplicate reward, achievement-id:%d, step:%d, job:%d, alias:%s` line 0x208;
`0x7E970` `[datamanager], cannot set increment-from-client; invalid subtype, alias:%s, id:%d, subtype:%d` line 0x236;
`0x7EA30` `[datamanager], cannot set persistant; invalid subtype, alias:%s, id:%d, subtype:%s` line 0x249;
`0x7EAE0` `== CRASH == [datamanager], party-battle-win-count, %s, invalid party-battle-type(none), check achievementregisterdata.xml` line 600;
`0x7EBE0` same for `party-battle-challenge-count` line 0x263;
`0x7ECE0` `register sub type SkillTrainingSubjectComplete referred one achievement, alias:%s, check achievementregisterdata.xml` line 0x278;
`0x7EE00` `achievementRegister(skill-training-subject-complete) must have skill-training-room-group!, alias:%s` line 0x281;
`0x7EF00` `... invalid skill-training-room-group!, alias:%s, group:%I64d` line 0x288.
All of these are level 0 (error) and use `Assert_FailW` for the `== CRASH ==` ones.

## 5. Algorithms

`DataManager::InitInstance` (`0xE770`): singleton guard → install 5 library pointers (`0xB6D98`
=GetInterfaceVersion, `0xB6DA0`=Setup thunk, `0xB6DA8`=Cleanup thunk, `0xB6DB0`=CreateDataReader,
`0xB6DB8`=DestroyDataReader) → `_wcsicmp(L"32", version)`; on mismatch log line 0x88 and fail →
`Setup(param_1, &log_vtable_0xB00D0, 0, 0)` (log callback logs `L"[datareader], %s"`) →
`CreateDataReader()` → `vt[0x10]` CreateAliasMap, `vt[0]` CreateElReader; either NULL → log 0xA5
and clean up → allocate 0x1F68 bytes via `0xB7428 vt[0x18]` (file `data\DataManager.cpp`, line
0xAD) → `0xEAA0(this, reader, aliasMap, elReader)`.

`DataManager::ctor` (`0xEAA0`): stores `+8/+0x10/+0x18`; zeroes 21 descriptors; builds the three
path strings; fills each `TableHandle` as described in §3.2 (note quest uses `+0xC74` as dir);
initializes `+0xE90` (node 0x28), `+0xEB0` (node 0x30), vectors at `+0xEC8/+0x15C8`; installs
`g_pDataManager = this` at `0xB77C8`; sets `tableCount=0x16`.

`LoadAllXml` (`0xF2F0`): `LoadLibraryW` → 3 exports → CreateXmlReader → `xml->vt[0](0,0,0)`
→ `elReader->vt[0](descriptor_array_0x7AA4F0, 0x16, 0, L"XmlReader_sv64.dll")` →
`reader->vt[0x30](reader, xml, elReader, &tables[0], 0x16, <aliasmap>, 1, 0)` →
`reader->vt[0x40](reader, xml, elReader, &tables[0], <aliasmap>)` → for each of 22 handles,
if `table == NULL` set to `DrNullDataTable` (vtable `0x7F098`) → `0xF550()` && `0xFA40(this)` →
`DestroyXmlReader`, `FreeLibrary`. This is where the DLL's `FindFirstFileW/FindNextFileW`
wildcard walk happens (inside the library/DLL, not in the exe).

`LinkAchievementsToRegisters` (`0xF550`): first pass over registers: if `register->hidden(+0x18)`
then for `step = register->step-1 … 1` mark chain records hidden via `+0x70` lookup with a packed
key built from (id u16, step i16, job u8). Second pass over achievements: resolve each of up to 5
`register-ref-N` through the register table (`+0xE0`, `vt[0x70]`); log `0x1BF` if subtype null;
assert job mismatch; store the raw qword `*(u64*)(achievement+8)` (packed id/step/job/alias-prefix)
in the first free slot of `register->achievement[8]` at `+0x28+8*i`, and OR the byte at
`achievement+0x64` into `register+0x23` (both are the `progress-show` column of their schemas);
assert if 8 slots are already used;
sum `register->score(+0xAC)` into `achievement->score_sum(+0xAE)`; set `reward_kind(+0x90)`
(2 if cash, else 1 if any item reward) and assert if both kinds present.

`ValidateRegistersAndBuildIndices` (`0xFA40`):
1. iterate registers: if subtype 0x34 (`client-only`) allow `increment-from-client`; otherwise if
   already set log 0x236 and clear. If subtype 0x13 or 0x2F..0x33 allow `persistant`; otherwise
   if set log 0x249 and clear. Subtypes 0x35/0x36 require nonzero `party-battle-type(+0x68)`;
   subtype 0x37 requires exactly one referenced achievement and a valid
   `skill-training-room-group(+0x68)`.
2. count records per subtype into `local[56]`, then allocate arrays via memory-manager `vt[0x20]`
   with size `count*8`, assigning pointer `+0x1CC8 + subtype*8` and resetting count
   `+0x1E88 + subtype*4`, then re-iterate and fill the arrays in record order.
3. For subtype 0x37 records, additionally set `skill-training-room-group->achievement(+0x50)` to
   the first referenced achievement.

## 6. Constants, enums, result codes, strings

* Required datareader interface version: `L"32"` (compared at `0xE817..0xE82A`, required string
  slot `0x74250`). XmlReader module name `L"XmlReader_sv64.dll"` (`0xF2F0`).
* XML type codes: see §3.3. Boolean tokens parsed by the library (`y/n`, `yes/no`, `true/false`).
* Subtype ids: 0..55 (`0x37` max); special values used by `0xFA40`: `0x13`, `0x2F..0x33`
  (persistent cleared), `0x34` (client-only), `0x35`/`0x36` (party-battle), `0x37`
  (skill-training-subject). `0x10190` switch cases: subtype-1 ∈ {0,1,5,6,9,10,0xD,0xE,0x13,
  0x18,0x19,0x1A,0x20,0x36}.
* Data file version strings seen on disk: `achievement 0.14`, `achievement-register 0.31`,
  `bossnpc 0.16`, `teleport 0.22`, `npc 0.232`, `skill3 3.232`, `quest 1.262`, `item-brand 0.3`,
  `filter 0.61`, `faction 0.19`, `fielditem 0.57`, `effect 0.237`, `zoneenv2 0.41`,
  `itemtransformrecipe 0.39`, `tendency-field 0.9` — each matches the u32 version in its schema.
* Table vtable slot `0x70` = `Record* FindByKey(uint64 key)` for loaded tables; for the
  `DrNullDataTable` singleton (vtable `0x7F098`) it is `sub_0E610` returning NULL/0.

## 7. Interfaces used from / provided to other subsystems

Datareader entry points bound in `0xE770` (RVAs are the actual `showfn.py` resolved targets):
| global slot | RVA | call |
|---|---|---|
| `0xB6D98` | `0x3CE80` | `GetInterfaceVersion()` → `const wchar_t*` (must be `L"32"`) |
| `0xB6DA0` | `0x3CE90` | `Setup(int, ILog*, void*, void*)` → bool; log vtable at `0xB00D0` |
| `0xB6DA8` | `0x3CEA0` | `Cleanup()` |
| `0xB6DB0` | `0x3CEB0` | `CreateDataReader()` → `IDataReader*` |
| `0xB6DB8` | `0x3CF00` | `DestroyDataReader(IDataReader**)` |

The daemon does **not** call the datareader core (`0x3A330..0x4F0A0`) directly: all calls go
through these 5 thunks and through the vtable of the objects they return. The small
`AutoKeyTable.cpp`/`AssociativeTable.cpp` COMDATs at `0x64A0..0x99A0` are compiled into the
daemon's own translation units and are helpers, not an alternative XML reader.

`IDataReader` vtable calls made by the daemon:
`+0x00` CreateElReader (`0xF2F0`), `+0x10` CreateAliasMap (`0xE770`), `+0x18` ReleaseAliasMap,
`+0x20` used in `0xEAA0` to seed table slots `+0x500` and `+0xE80`, `+0x30` LoadXml (`0xF2F0`),
`+0x40` FinalizeTables (`0xF2F0`). `IElReader::vt[0]` = Initialize (schema array `0x7AA4F0`,
count 0x16); `IAliasMap::vt[0x10]` = register alias. The reader's data pointers are wide strings.

Wildcard enumeration: performed inside `XmlReader_sv64.dll` (`FindFirstFileW`/`FindNextFileW`);
the daemon only loads/initializes the DLL (`0xF2F0`) — no directory API is imported by the exe.

**Table lookups performed by consumers** (47 sites; `table->vt[0x70](table,key)`, all from
decomp scan; key is the table's primary attribute cast to u64):
`0xA440` skill3, teleport, zoneenv2 (alias→record); `0x182E0` achievement (3×);
`0x10190` fielditem + skill-training-room-group; `0x15B20`, `0x160E0`, `0x16780` (3×),
`0x16960`, `0x169D0` achievement; `0x169D0` achievement-register; `0x18900` npc;
`0x18B70` item; `0x19040` item; `0x19B90` achievement-register; `0x19C70` achievement (3×);
`0x1A580`, `0x1A5D0` achievement-register (2× each); `0x1AE50` (5×), `0x1B030` (4×),
`0x1B1B0` (4×), `0x1B340` (2×), `0x1B6D0` (4×), `0x1BD00`, `0x1BDF0` item.
Additional non-`0x70` table calls: `0x1AC50` uses slot `0x60` on the achievement table.

`DataManager` itself uses the generic table/iterator API in `0xF550` and `0xFA40`:
`vt[0x88]` = `CreateIterator()`, `vt[0x90]` = `ReleaseIterator(iterator)` on the table;
iterator `vt[0]` = `Record* Get()`, `vt[8]` = `void Next()`, `vt[0x10]` = `bool IsValid()`
(the same layout as the ranking reconstruction's `AssociativeTable::Iterator`). Lookup by key is
`vt[0x70]`; `vt[0x18]`/`vt[0x8]` are used on the other tables in `0x10190`/`0x108F0`.

## 8. Differences from the ranking reconstruction

The ranking daemon has 4 table handles (one used), a 0x3B0-byte manager and its own
`DataManager::ctor/LoadXml/post-pass`; this build has **22 handles**, a ~0x1F78-byte manager,
22 wildcard groups, 56 per-subtype register index arrays, and a much larger set of schema
descriptors (20). The `IDataReader` vtable layout (slots 0/0x10/0x30/0x40) and the
`TableSchemaDesc`/`ColumnDesc` structure are the same, as is the `AssociativeTable::vt[0x70]`
lookup convention and the `DrNullDataTable` fallback. The ranking build's log macro carries a tag
and `__FUNCTION__`; this one bakes the tag into the string and passes only
`(level, file, line, fmt, ...)`.

## 9. Open questions / UNVERIFIED

* UNVERIFIED: exact meaning and type of the `&DAT_0x753AAC` field at `TableHandle+0x28`
  (image bytes `3D 3D 00 00 3D 3D 00 00`); no code reads it in the daemon.
* UNVERIFIED: precise template specializations of the small `AutoKeyTable.cpp` /
  `AssociativeTable.cpp` COMDATs at `0x64A0..0x99A0` (no RTTI).
* UNVERIFIED: whether `IDataReader::vt[0x20]` (stored at `+0x500`/`+0xE80` in `0xEAA0`) is
  `CreateBinaryDataFile` or a table factory in this build; its result is immediately overwritten
  by the loader for all populated tables.
* UNVERIFIED: behavior on gaps in the `-N` attribute sequence (the library's array reader likely
  leaves holes; not observed in the sample XML).
* UNVERIFIED: whether `faction` at register+0x68 is compared as a pointer or as a numeric key by
  `0x18A60` (the decompiler shows a sign-extended byte vs i64 compare; no live data observed).
* UNVERIFIED: how the daemon's `zone\*` pattern at `0x7DFA0` is consumed (no handle points at it).

## 10. Reconstruction checklist

1. Define `TableSchemaDesc`/`ElementDesc`/`ColumnSet`/`ColumnDesc` with the layouts in §3.3 and
   emit the 20 descriptors with the exact names/offsets/counts of §6/§3.4.
2. Implement `TableHandle[22]` at `DataManager+0x20` with the indices/wildcards of §3.2.
3. Implement the 5 datareader thunks and the `IDataReader` vtable calls of §7; the DLL's
   wildcard enumeration can be replaced by any recursive file glob matching the patterns.
4. Reproduce `0xF550` linkage invariants and `0xFA40` validation + 56 index arrays with the exact
   log/assert strings and line numbers of §4.2.
5. Provide `vt[0x70]` lookups (keyed by the `id`/`alias` column) for every table; provide a
   `DrNullDataTable` with `vt[0x70] = 0` for empty tables.
6. Emit the XML exactly as `<table type="..." version="..."><record .../></table>` with `-N`
   positional arrays; the quest table uses `<quest>`/`<case>`/`<mission-step>` elements.
