# REPORT datareader

All addresses are RVAs in `AchievementDaemon.unpacked.exe` unless explicitly marked `DLL:`.

## 1. Summary

1. The daemon statically links the `datareader` library, interface version `L"32"`. The five C entry points are `0x3CE80..0x3CF00`; `0x3CE80` is **not crypto**, it only returns `L"32"` (`0x3CE80: lea rax,[rip+...]; ret`). It was misattributed because the ranking binary places the same getter at the end of `Crypto.cpp` (`python who.py rank 3CE80` -> ranking `0x49630`, similarity 1.000).
2. The daemon makes no direct `call` into the library range. `DataManager::InitInstance` stores the five entry addresses in globals `0xB6D98..0xB6DB8` and calls them indirectly (`0x0E770`). The XML/table work is then done through COM-style vtables.
3. `DataManager` owns 22 table handles of 0x60 bytes at `+0x20..+0x800`; table count 22 is at `+0x860` (`0x0EAA0`). Handle 0 is unused. The important tables are achievement (handle 1, `+0x80`), achievement-register (handle 2, `+0xE0`), and quest (handle 13, `+0x500`).
4. Loading is two-phase. `IDataReader::LoadXml` (`0x3D100`) first calls `LoadTables` (`0x3D7C0`), which enumerates files through `XmlReader_sv64.dll`, reads each file into a DOM, and stores DOM pointers in the handle. `FinalizeTables` (`0x3DCA0` -> `0x3D6F0`) then asks the concrete table object to parse the DOMs into packed records and releases the DOMs.
5. XML parsing is schema-driven, not name-driven application code. Static `TableSchemaDesc`/`ElementDesc`/`ColumnDesc` objects at `0xAA4F0` and `0x60BC0..0x6BE10` define element names, attribute names, types, array counts, ranges, and record offsets. `ElReader` (`0x42D20`, `0x42250`, `0x425C0`, `0x431D0`) performs the conversion.
6. The alias map is a case-insensitive wide-string -> 64-bit-value map. `alias` attributes are registered under `"<schema-alias>:<alias-value>"` by `0x42D50`; the map is committed after loading by `0x3D100` -> alias-map slot `+0x28` (`0x461A0` -> `0x45B90`). The daemon itself does not query the alias map after load; it resolves register references with `AssociativeTable::FindByKey` using the reference string as a 64-bit key (`0x0F550`).
7. `AssociativeTable` is the keyed table used by achievement/register and most data tables. `AutoKeyTable` is the sequential-key sibling. Both expose the same 19-slot table interface (`0x53630`, `0x537B0`), including `FindByKey` at `+0x70`, `FindByAlias` at `+0x68`, iterator creation at `+0x88`, and iterator release at `+0x90`.
8. `BinaryDataFile` is a separate optional binary table cache format with magic bytes `TADBOSLB`, version byte 5, and a 0x77-byte header (`0x4A530`, `0x4A960`). No daemon code calls its manager slots, and no `.bin`/`.dat` files exist in the live data tree, so it is not on the achievement load path.
9. `QuestTableImpl` is a specialized `DrTable` subclass created directly by manager slot `+0x20` (`0x3D060` -> `0x4A510`). It parses the nested quest vocabulary (`quest`, `filter`, `case`, `mission-step`, `mission`, rewards, next-quest, etc.) into a 0x7D00-byte record plus owned nested allocations (`0x62C90`, `0x48940`, `0x49090`, `0x499C0`, `0x4A390`).
10. Crypto is not wholly dead: `Network::Initialize` (`0x24400`) calls `Crypto_Init` (`0x322C0`) once and discards its result. The licence verifier (`0x316D0`) has no callers, and no packet path installs a crypto encoder. The only apparent datareader -> crypto edge is unreachable helper `0x3A330` -> AES block routine `0x39C40`; `0x3A330` has no callers or vtable references.

## 2. Functions

### 2.1 C exports and manager interface

| RVA | Inferred signature | Purpose |
|---|---|---|
| `0x3CE80` | `const wchar_t* DataReader_GetInterfaceVersion()` | returns `L"32"`. |
| `0x3CE90` | `bool DataReader_Setup(int, ILog*, void*, void*)` | thunk to `0x3DC10`. |
| `0x3CEA0` | `void DataReader_Cleanup()` | thunk to `0x3CF90` -> `0x3DCF0`. |
| `0x3CEB0` | `IDataReader* DataReader_Create()` | allocates 8 bytes, ctor `0x3D5D0`, vtable `0x528C0`. |
| `0x3CF00` | `void DataReader_Destroy(IDataReader**)` | dtor `0x3DE00`, heap-0 free, nulls pointer. |
| `0x3CFC0` | `IElReader* CreateElReader()` | allocates 0x28, ctor `0x3EF70`, vtable `0x52D90`. |
| `0x3D010` | `IAliasMap* CreateAliasMap()` | allocates 0x48, ctor `0x46660`, vtable `0x53310`. |
| `0x3D060` | `QuestTable* CreateQuestTable()` | allocates 0x28, ctor `0x4A510`, vtable `0x53410`; used for the quest handle. |
| `0x3D0B0` | `void DestroyQuestTable(QuestTable**)` | virtual dtor + heap-0 free. |
| `0x3D100` | `bool IDataReader::LoadXml(IXmlReader*, IElReader*, TableHandle*, int, IAliasMap*, bool)` | manager slot `+0x30`; load DOMs, read table-level columns, optionally commit aliases. |
| `0x3D7C0` | `bool LoadTables(IXmlReader*, TableHandle*, int, IAliasMap*, bool)` | manager slot `+0x38`; file enumeration and DOM read. |
| `0x3DCA0` | `bool FinalizeTables(...)` | manager slot `+0x40`; wrapper around `0x3D6F0`. |
| `0x3D6F0` | `bool FinalizeTablesImpl(...)` | calls each table's slot `+0x18`, then releases DOM vectors. |
| `0x3D2E0` | `bool LoadBinaryPairA(...)` | manager slot `+0x48`; two binary files via `0x4AF90`. |
| `0x3D3A0` | `bool LoadBinaryPairB(...)` | manager slot `+0x50`; two binary files via `0x4B1A0`. |
| `0x3D460` | `void LoadBinaryForward(...)` | manager slot `+0x58`; thunk to `0x4ADE0`. |
| `0x3DC10` | `bool SetupImpl(int, ILog*, Heap*, Heap*)` | stores globals, lazily creates two private heaps. |
| `0x3DD50` | `Heap* HeapConstructor(Heap*)` | `HeapCreate(0,0,0)`. |
| `0x3DD10` | `void HeapDestructor(Heap*)` | `HeapDestroy`. |
| `0x3DDD0` | `IAllocator* GetAllocator(unsigned index)` | index 0/1 only; lazily returns heap 0. |

### 2.2 ElReader and conversion

| RVA | Inferred signature / purpose |
|---|---|
| `0x42D20` | `bool IElReader::Initialize(const TableSchemaDesc**, short, void*, bool)`; stores schema array/count/default/flag and calls `0x42A50`. |
| `0x42A50` | `bool BuildRuntimeSchema(IElReader*)`; initializes default record buffers and default values for every schema/column. |
| `0x43490` | `char FindElement(IXmlReader*, TableSchemaDesc*, IAliasMap*, RecordHeader*)`; case-insensitive element lookup plus alias handling. |
| `0x43550` | `char GetColumnType(...)`; element/variant lookup and type-column parsing. |
| `0x435F0` | `char ReadRecord(IXmlReader*, TableSchemaDesc*, RecordHeader*, size_t, IAliasMap*, void*)`; capacity must be >=6, initializes header, reads base and variant columns. |
| `0x43710` | `char ReadRecordWithDefault(...)`; uses a compiled default record when available, otherwise forwards to slot `+0x18`. |
| `0x42FA0` | `bool GetElementInfo(...)`; writes private 6-byte record header and resolves variant from the `type` attribute. |
| `0x42D50` | `bool HandleAlias(...)`; finds the `alias` column, reads it, formats `"%s:%s"`, calls alias-map slot `+0x10`. |
| `0x425C0` | `bool ReadColumnRequired(...)`; indexed/scalar XML attribute lookup, default/min-count/required rules, conversion. |
| `0x42770` | `bool ReadColumnOptional(...)`; same, with string-like defaults permitted. |
| `0x42250` | `bool ConvertValue(...)`; type-id dispatch, raw ids 1..30. |
| `0x3E620` | `bool ParseBool(wchar_t*)`; y/yes/t/true ->1, n/no/f/false ->0. |
| `0x3ECE0` | `bool ParseVersion(wchar_t*, short[2])`; `major.minor`, decimal shorts. |
| `0x3E710` | `void TrimWide(dst, cap, src)`; trims `iswspace`. |
| `0x3E810` | `bool LooksNumeric(wchar_t*)`; digits and at most one dot. |
| `0x3E890` | `wchar_t* SplitFirst(wchar_t*, wchar_t, short*, short)`; bounded split used by version parsing. |
| `0x3E930`, `0x3E9B0`, `0x3EA20`, `0x3EA80`, `0x3EB20`, `0x3EBD0`, `0x3EC70` | case-insensitive element/column/enum name lookup helpers. |
| `0x3FEC0`, `0x3FF70`, `0x40020`, `0x400D0`, `0x40180` | signed/unsigned integer and float parsers with range checks. |
| `0x40240`, `0x403B0`, `0x40520`, `0x40690`, `0x40840`, `0x40A40`, `0x40B00`, `0x40BA0`, `0x40C00`, `0x40DE0`, `0x411D0`, `0x41350`, `0x41410`, `0x42130` | remaining typed converters (enums, strings, structured values, date/time). |
| `0x3DE10` | `int ElementSize(RecordHeader*, TableSchemaDesc*)`; sums owned string bytes and special array payloads. |
| `0x3EF90` | `bool PackStrings(record, schema, buffer, cursor, copyFlag)`; copies owned strings into a contiguous byte block and frees originals. |
| `0x3F4F0` | `void UnpackStrings(record, schema)`; allocates/copies strings out of a packed block. |
| `0x3E0E0` | `void ClearOwnedStrings(record, schema)`; heap-1 frees and nulls string pointers. |
| `0x3E3E0` | `bool RelocateStrings(record, schema, delta)`; adjusts string pointers after buffer movement. |
| `0x3F8B0`, `0x41610`, `0x41740`, `0x418A0`, `0x41A40`, `0x41CA0` | record serialization / XML diagnostic helpers; not used by the daemon's normal load path. |

### 2.3 Alias map

| RVA | Inferred signature / purpose |
|---|---|
| `0x46660` | `IAliasMap* AliasMapConstructor(IAliasMap*)`; vtable `0x53310`. |
| `0x45FB0` | `bool Add(wchar_t* key, uint64 value)`; uppercases up to 199 wchar_t, inserts into RB-tree; returns whether inserted. |
| `0x44C20` | `bool Find(wchar_t* key, uint64* value)`; binary search when committed, RB-tree lookup otherwise. |
| `0x461A0` | `void Commit()`; thunk to `0x45B90`. |
| `0x45B90` | `void CommitImpl()`; clears old sorted vector, walks tree in order, builds sorted 0x30-byte entries, sets committed flag. |
| `0x45B30` | `void Clear()`; frees vector/tree/binary cache. |
| `0x466A0` | `void RemoveKeys(wchar_t* colonList, char flag)`; parses `:`-separated keys and erases matching prefixes. |
| `0x461B0` | `bool LoadBinary(void*, size_t, size_t, char replace)`; reads serialized alias entries `[u64 value][u8 chars][UTF-16LE key]`. |
| `0x43EF0`, `0x44000` | binary alias-table deserialize/serialize. |
| `0x439C0` | sorted binary-table lookup. |

### 2.4 Concrete tables

| RVA | Inferred signature / purpose |
|---|---|
| `0x4CF70` | `AssociativeTable* AssociativeTableConstructor()`; 0x70 bytes, vtable `0x53630`. |
| `0x4B3D0` | `bool PrepareRecords(...)`; counts records/string bytes and allocates a contiguous record block. |
| `0x4C150` | `bool LoadXml(...)`; parses records, extracts opaque u64 key, inserts into index, handles duplicates. |
| `0x4B6B0` | `Record* FindByKey(uint64 key)`; table slot `+0x70`, forwards to index slot `+0x18`. |
| `0x4E5F0` | `Record* FindByAlias(wchar_t* alias, IAliasMap*)`; formats `"%s:%s"`, alias-map Find, then virtual FindByKey. |
| `0x4B810`, `0x4B6C0`, `0x4B770` | CreateIterator, FindIteratorByRecord, ReleaseIterator. |
| `0x4B2E0`, `0x4B320`, `0x4B360` | iterator Get/Next/IsValid; 0x18-byte iterator over 16-byte `{key,record}` pairs. |
| `0x4C390` | `bool LoadBinary(...)`; restores record/key/string blocks and rebuilds index. |
| `0x4D7F0` | `AutoKeyTable* AutoKeyTableConstructor()`; 0x58 bytes, vtable `0x537B0`. |
| `0x4DE40`, `0x4DFB0` | AutoKey PrepareRecords / LoadXml; assigns sequential u64 keys starting at 1. |
| `0x4D4F0` | `Record* FindByKey(uint64 key)`; direct indexed array lookup. |
| `0x4D680`, `0x4D510`, `0x4D630` | AutoKey iterator creation/release. |
| `0x4D1D0`, `0x4D200`, `0x4D220` | AutoKey iterator Get/Next/IsValid. |
| `0x4E1F0` | AutoKey binary restore. |
| `0x4E450` | serialize pointer array using an internal MD5 implementation (`0x4E710`, `0x4EF70`, `0x4EFA0`, `0x4F0A0`). |

### 2.5 Quest and binary cache

| RVA | Inferred signature / purpose |
|---|---|
| `0x4A510` | `QuestTable* QuestTableConstructor()`; vtable `0x53410`. |
| `0x4A390` | `bool QuestTable_LoadXml(...)`; allocates id/alias index arrays and parses every `<quest>`. |
| `0x48940` | `bool Quest_LoadRecord(...)`; top-level quest record parser. |
| `0x49090`, `0x499C0` | nested quest element parsers. |
| `0x477B0`, `0x47A20`, `0x47C90`, `0x47F70`, `0x48290`, `0x484A0` | filter-set/reaction-set/case/mission-step/next-quest/destination readers. |
| `0x470B0`, `0x47680` | quest record/table destructors. |
| `0x4A530` | `bool BinaryDataFile_LoadMemory(header*, size, ...)`; parses `TADBOSLB` v5 buffer. |
| `0x4A960` | `bool BinaryDataFile_LoadFile(HANDLE, size, ...)`; streaming ReadFile equivalent. |
| `0x4AF90`, `0x4B1A0` | open/read whole binary file, then call the memory parser. |

### 2.6 Application-side template instances

The functions attributed to `AutoKeyTable.cpp`/`AssociativeTable.cpp` below RVA `0x10000` are STL/container template instances compiled into application translation units, not extra datareader entry points: `0x064A0` copies 24-byte triples, `0x064F0` copies 32-byte quads, `0x090C0` resizes a pointer vector, `0x09150` clears it, `0x091B0` erases an RB-tree range, `0x09290` destroys an RB-tree, `0x09570` rotates left, `0x095D0` inserts with a hint, `0x097E0` performs lower-bound insertion, and `0x09910`/`0x099A0` construct 0x30-byte tree nodes. They are named in `names_datareader.json` but do not change the library API.

## 3. Data structures

### 3.1 `DataManager` and `TableHandle`

`DataManager` is allocated with size `0x1F68` (`0x0E770`, allocation at `0x0EAA0`). Relevant fields:

| Offset | Type | Meaning |
|---|---|---|
| `+0x08` | `IDataReader*` | manager object. |
| `+0x10` | `IAliasMap*` | alias map. |
| `+0x18` | `IElReader*` | element reader. |
| `+0x20` | `TableHandle[22]` | 22 × 0x60 bytes. |
| `+0x860` | `int` | table count = 22. |
| `+0x864` | `wchar_t[0x104]` | data path. |
| `+0xA6C` | `wchar_t[0x104]` | `<data>\zone\*`. |
| `+0xC74` | `wchar_t[0x104]` | `<data>\quest`. |

`TableHandle` (0x60 bytes), from `0x0EAA0` and `0x3D7C0`:

| Offset | Type | Meaning |
|---|---|---|
| `+0x00` | `ITable*` | concrete table; null-table singleton `0xB00D8` if no file/table. |
| `+0x08` | `const TableSchemaDesc*` | static schema descriptor. |
| `+0x10` | `const wchar_t*` | directory/path. |
| `+0x18` | `const wchar_t*` | wildcard pattern (may contain `;`). |
| `+0x20` | `u8` | file-IO flags passed to `IXmlFileIO::Init`. |
| `+0x28` | `void*` | default/static helper object (`0x53AAC` for most handles). |
| `+0x30` | `void*` | table-level columns (zero in the daemon's descriptors). |
| `+0x38` | `IXmlDoc**` | loaded DOM vector. |
| `+0x40` | `int` | DOM count. |
| `+0x48` | `int` | DOM capacity. |
| `+0x58` | `u8` | finalization flag. |

Actual handles (`0x0EAA0`):

| Index | Offset | Schema RVA | Alias/type | Pattern |
|---:|---:|---:|---|---|
| 0 | `+0x20` | zero | unused | zero |
| 1 | `+0x80` | `0x6BE10` | `achievement` | `AchievementData*.xml` |
| 2 | `+0xE0` | `0x6B6A0` | `achievement-register` | `AchievementRegisterData*.xml` |
| 3 | `+0x140` | `0x68350` | `bossnpc` | `BossNpcData*.xml` |
| 4 | `+0x1A0` | zero | unused | zero |
| 5 | `+0x200` | `0x67F70` | `effect` | `EffectData*.xml` |
| 6 | `+0x260` | `0x64360` | `faction` | `FactionData*.xml` |
| 7 | `+0x2C0` | `0x64120` | `fielditem` | `FielditemData*.xml` |
| 8 | `+0x320` | `0x63F30` | `filter` | `FilterData*.xml` |
| 9 | `+0x380` | `0x63690` | `item` | `WeaponData*.xml;CostumeData*.xml;GroceryData*.xml;GemData*.xml;AccessoryData*.xml;EnchantData*.xml;QuestItemData*.xml` |
| 10 | `+0x3E0` | `0x63820` | `item-brand` | `ItemBrandData*.xml` |
| 11 | `+0x440` | `0x63070` | `item-transform-recipe` | `ItemTransformRecipeData*.xml` |
| 12 | `+0x4A0` | `0x62F30` | `npc` | `NpcData*.xml` |
| 13 | `+0x500` | `0x62C90` | `quest` | `QuestData*.xml`, directory `<data>\quest` |
| 14 | `+0x560` | `0x618D0` | `skill3` | `Skill3Data*.xml` |
| 15 | `+0x5C0` | `0x61680` | `skill-inheritance` | `SkillInheritanceData*.xml` |
| 16 | `+0x620` | `0x614F0` | `skill-training-room-group` | `SkillTrainingRoomGroupData*.xml` |
| 17 | `+0x680` | `0x61300` | `skill-training-room-subject` | `SkillTrainingRoomSubjectData*.xml` |
| 18 | `+0x6E0` | `0x61180` | `skill-variation3` | `SkillVariation3Data*.xml` |
| 19 | `+0x740` | `0x60F90` | `teleport` | `TeleportData*.xml` |
| 20 | `+0x7A0` | `0x60D50` | `tendency-field` | `TendencyFieldData*.xml` |
| 21 | `+0x800` | `0x60BC0` | `zone-env2` | `ZoneEnv2Data*.xml` |

Handle indices match the 22-entry schema pointer array at `0xAA4F0` exactly: entry 0 is null, entry 4 (`0x68210`) is an unused effect descriptor, and the other entries are the active descriptors above. Handles 0 and 4 remain empty and receive the null table. The seven-pattern item group is handle 9; item-brand is handle 10; quest is handle 13 (`DataManager+0x500`).

### 3.2 Static schema objects

`ElReader::Initialize` receives the 22-pointer array at `0xAA4F0` (`0x0F2F0`). Entry 0 is null, entry 4 is the unused effect descriptor `0x68210`, and entries 1..3 and 5..21 are the active descriptors above.

Verified `TableSchemaDesc` fields used by code:

| Offset | Meaning |
|---|---|
| `+0x00` | `wchar_t*` schema alias (`achievement`, `achievement-register`, `quest`, ...). |
| `+0x08` | `int32` schema/type id (achievement 1, register 2, quest 0x1000D). |
| `+0x0C` | `int32` data version minor (achievement 0x14, register 0x1F, quest 0x100). |
| `+0x10` | `ElementDesc*` array. |
| `+0x18` | `u8` element count. |
| `+0x20` | `u16` packed record block size (achievement `0x2AF8`, register `0x44C`, quest `0x7D00`). |
| `+0x28` | flags; low byte chooses AutoKeyTable when nonzero, AssociativeTable when zero (`0x3D7C0`). |

`ElementDesc` is 0x38 bytes: `+0` name pointer, `+8` element kind/flags, `+0x10` `ColumnSet*`. A `ColumnSet` has `+0` column array, `+8` child-element descriptor array, `+0x10` default record buffer, `+0x18` column count, `+0x1A` child count, and private size/key fields at `+0x1C/+0x1E` consumed by `0x42FA0`, `0x42D50`, and `0x4C150`.

`ColumnDesc` is 0x58 bytes:

| Offset | Meaning |
|---|---|
| `+0x00` | `wchar_t*` base attribute name. |
| `+0x08` | scalar `{u32 id,wchar_t* name}` or array of 0x10-byte `{u32 id,wchar_t* indexedName}` entries. |
| `+0x10` | `u8` conversion type id. |
| `+0x11` | `u8` required flag. |
| `+0x12` | `u8` element count. |
| `+0x13` | `u8` minimum count. |
| `+0x20/+0x28` | signed 64-bit min/max. |
| `+0x48` | `u16` byte offset in record. |
| `+0x4A` | `u16` element byte size. |

### 3.3 Achievement record (`0x2AF8` bytes)

Columns are at `0x6B6F0..0x6BD70`; application-visible offsets are verified by `DataManager` (`0x0F550`) and event processing.

| Offset | Type | XML attribute(s) |
|---:|---|---|
| `+0x08` | `u16` | `id`, required 1..11000 |
| `+0x0A` | `u16` | `step`, required 1..8 |
| `+0x0C` | `u8` | `job`, required enum |
| `+0x10` | `wchar_t*` | `alias`, optional, max 112 wchar_t |
| `+0x18` | `bool` | `deprecated` |
| `+0x19` | `bool` | `complete-from-client` |
| `+0x20` | `wchar_t*[5]` | `register-ref-1..5` |
| `+0x48` | `u8[5]` | `register-type-1..5` enum |
| `+0x50` | `i32[5]` | `register-value-1..5` |
| `+0x64` | `bool` | `progress-show` |
| `+0x65` | `bool[5]` | `progress-step-register-clear-1..5` |
| `+0x70` | `wchar_t*[2]` | `step-complete-reward-item-1..2` |
| `+0x80` | `u16[2]` | matching item counts |
| `+0x88` | `i64` | `step-complete-reward-game-cash` |
| `+0x90` | `u8` | `step-complete-reward-type` enum; later reused by DataManager as hidden-reward kind |
| `+0x98` | `wchar_t*[2]` | `step-complete-reward-final-item-1..2` |
| `+0xA8` | `u16[2]` | matching final-item counts |
| `+0xAC` | `i16` | `current-step-score` |
| `+0xAE` | `i16` | `score-sum`, filled by DataManager |

Bytes `0..5` are a private record header written by `0x42FA0`: element id, variant index (`0xFFFF` for non-variant records), and a size field. The exact finalization of that size field is not needed by application code; the packed block size comes from the schema descriptor.

### 3.4 Achievement-register record (`0x44C` bytes)

Base columns are at `0x683A0..0x68710`; the `type` attribute selects one of 56 variant layouts at `0x6AF10..0x6B610`.

| Offset | Type | XML attribute(s) |
|---:|---|---|
| `+0x08` | `u16` | `id`, required 1..1100 |
| `+0x0A` | `u8` | `job`, required enum |
| `+0x10` | `wchar_t*` | `alias`, optional, max 112 |
| `+0x18` | `u16` | `version`, optional 1..100 |
| `+0x1C` | `i32` | `max-value` |
| `+0x20` | `bool` | `for-newbie-care` |
| `+0x21` | `bool` | `persistant` (spelling in XML/schema) |
| `+0x22` | `bool` | `increment-from-client` |
| `+0x23` | `bool` | `progress-show`; ORed with referring achievements' progress-show by `0x0F550` |
| `+0x28` | `Achievement*[8]` | runtime back-pointers, not XML |
| `+0x68` | variant payload | selected by `type` |
| `+0xAC` | `i16` | variant score summed into achievement `score-sum` by `0x0F550` |

The 56 variant names, in enum order, are:

`null`, `kill-boss-npc`, `kill-npc`, `kill-pc`, `equip-item-brand-n`, `equip-item-n`, `use-grocery`, `use-grocery-n`, `use-grocery-brand-n`, `time`, `use-skill-to-npc`, `defend-npc-skill`, `pc-exhaustion`, `pc-dead`, `use-gadget-to-npc`, `quest-complete`, `quest-complete-count`, `tendency-quest-complete-count`, `duel-win-count`, `duel-grade`, `manipulate-env`, `exchange-faction-score-count`, `teleport-count`, `help-restoration`, `help-resurrect`, `get-contribution-count`, `get-contribution-score`, `give-faction-score-to-refiner`, `duel-bot-challenge-finished-floor`, `accumulate-field-play-point`, `growth-item`, `attach-equip-gem-piece`, `decompose-item`, `decompose-item-n`, `decompose-item-equip-type-n`, `decompose-item-weapon-gem-level-n`, `attach-gem-to-weapon`, `attach-gem-to-weapon-n`, `awakening-item`, `transform-item-brand`, `transform-item`, `zero-durability`, `repair-item`, `detach-post-attachment-count`, `detach-post-attachment-money`, `detach-post-attachment-item`, `detach-post-attachment-item-n`, `inventory-size`, `wardrobe-size`, `depot-size`, `pc-level`, `pc-mastery-level`, `client-only`, `party-battle-win-count`, `party-battle-challenge-count`, `skill-training-subject-complete` (`0x6AF10..0x6B610`).

### 3.5 Quest record

Quest schema `0x62C90` has 24 element kinds and a `0x7D00` packed record. Base `<quest>` columns (`0x61920`) are `id` (`+8`, u16 1..32000), `alias` (`+0x10`), `category` (`+0x18`), `reset-type` (`+0x19`), and `reset-by-acquire-time` (`+0x1A`). Nested element names include `filter`, `filter-set`, `reaction-set`, `acquisition-loss`, `acquisition`, `mission-step`, `case`, `tutorial-case`, `completion-loss`, `giveup-loss`, `basic-reward`, `fixed-reward`, `optional-reward`, `mission`, `mission-step-success`, `mission-step-fail`, `completion`, `next-quest`, `transit`, `destination`, `complete`, and `not-acquire` (`0x62750..0x62C58`).

### 3.6 Vtables

`IDataReader`, vtable `0x528C0`:

| Slot | Function |
|---:|---|
| `+0x00` | `0x3CFC0` CreateElReader |
| `+0x08` | `0x3D5E0` DestroyElReader |
| `+0x10` | `0x3D010` CreateAliasMap |
| `+0x18` | `0x3D630` DestroyAliasMap |
| `+0x20` | `0x3D060` CreateQuestTable |
| `+0x28` | `0x3D0B0` DestroyQuestTable |
| `+0x30` | `0x3D100` LoadXml |
| `+0x38` | `0x3D7C0` LoadTables |
| `+0x40` | `0x3DCA0` FinalizeTables |
| `+0x48` | `0x3D2E0` LoadBinaryPairA |
| `+0x50` | `0x3D3A0` LoadBinaryPairB |
| `+0x58` | `0x3D460` LoadBinaryForward |
| `+0x60` | `0x47770` return 0 |

`IElReader`, vtable `0x52D90`: `+0x00 Initialize`, `+0x08 FindElement`, `+0x10 GetColumnType`, `+0x18 ReadRecord`, `+0x20 ReadRecordWithDefault`, `+0x28 ElementSize`, `+0x30 PackStrings`, `+0x38 ClearOwnedStrings`, `+0x40 UnpackStrings`, `+0x48 RelocateStrings`.

`IAliasMap`, vtable `0x53310`: `+0x00 dtor`, `+0x08 Find`, `+0x10 Add`, `+0x18 Clear`, `+0x20 RemoveKeys`, `+0x28 Commit`, `+0x30 LoadBinary`, `+0x38 return 0`, `+0x40 pointer-validity test`, `+0x48 deleting dtor`.

`AssociativeTable`, vtable `0x53630`; `AutoKeyTable`, vtable `0x537B0`. Shared meaningful slots: `+0x18 LoadXml`, `+0x20 LoadBinary`, `+0x28 GetInfo`, `+0x60 SetKeyName`, `+0x68 FindByAlias`, `+0x70 FindByKey`, `+0x78 SetOwnStrings/flag`, `+0x88 CreateIterator`, `+0x90 ReleaseIterator`.

`DrTable` RTTI vtable `0x7F028`; `DrNullDataTable` vtable `0x7F098`. The null table returns zero from lookup/iterator slots and is installed for empty handles at `0x0F2F0` -> `0xB00D8`.

`DataLogger<Data> : DrLog`, vtable `0x7F138`, slot 0 `0x0E6F0`; it maps library levels 0/1/2 to daemon log levels 2/1/0 and emits `L"[datareader], %s"` through `0x0E640`.

### 3.7 Concrete table object layouts

`AssociativeTable` (0x70 bytes, ctor `0x4CF70`):

| Offset | Meaning |
|---:|---|
| `+0x00` | vtable `0x53630` |
| `+0x08` | key-name/opaque prefix pointer passed to slot `+0x60` |
| `+0x10` | own-strings flag |
| `+0x11` | secondary flag (adds an 8-byte prefix per packed record) |
| `+0x18` | key index object, vtable `0x535B0` |
| `+0x20/+0x28` | index state/root |
| `+0x30/+0x38` | auxiliary key buffer/count |
| `+0x40` | serialize-keys flag |
| `+0x48` | flat array of 16-byte `{u64 key, Record* record}` pairs |
| `+0x50` | pair count |
| `+0x58/+0x68` | packed record block / byte count |
| `+0x60/+0x6C` | packed string block / byte count |

`AutoKeyTable` (0x58 bytes, ctor `0x4D7F0`):

| Offset | Meaning |
|---:|---|
| `+0x00` | vtable `0x537B0` |
| `+0x08` | key-name/opaque prefix pointer |
| `+0x10/+0x11` | own-strings/secondary flags |
| `+0x18/+0x20/+0x28` | record pointer vector begin/end/capacity |
| `+0x38` | record slot capacity |
| `+0x40/+0x50` | packed record block / byte count |
| `+0x48/+0x54` | packed string block / byte count |

Associative iterator (0x18 bytes, vtable `0x53510`): `+0x08` pairs pointer, `+0x10` current u32 index, `+0x14` pair count. AutoKey iterator (0x20 bytes, vtable `0x536F0`): `+0x08` pointer to the table's pointer-vector, `+0x10` current index, `+0x14` end index, `+0x18` capacity.

## 4. Externally visible behaviour

### 4.1 Startup and diagnostics

`DataManager::InitInstance` (`0x0E770`) requires `L"32"`, calls Setup with the daemon's `DataLogger<Data>` vtable `0xB00D0`, creates the manager/alias map/ElReader, and allocates `DataManager` (`0x1F68` bytes).

Verbatim daemon diagnostics:

| File/line | Level | Format |
|---|---:|---|
| `data\DataManager.cpp:0x88` | 0 | `[datamanager], InitInstance, datareader version invalid, loaded:%s, required:%s` |
| `data\DataManager.cpp:0x90` | 0 | `[datamanager], InitInstance, datareader setup failed` |
| `data\DataManager.cpp:0x99` | 0 | `[datamanager], InitInstance, datareader creation failed` |
| `data\DataManager.cpp:0xA5` | 0 | `[datamanager], InitInstance, aliasmap & elreader creation failed` |
| `data\DataManager.cpp:0x13E` | 0 | `failed to load xml reader library., module:%s` |
| `data\DataManager.cpp:0x148` | 0 | `failed to initialize xml reader, module:%s` |
| `data\DataManager.cpp:0x14D` | 0 | `failed to setup elreader` |
| `data\DataManager.cpp:0x152` | 0 | `failed to load alias` |
| `data\DataManager.cpp:0x157` | 0 | `failed to load table` |
| `data\DataManager.cpp:0x161` | 0 | `failed to construct data` |

Library log wrapper: `L"[datareader], %s"` (`0x7DD30`), formatted into 0x400 wchar_t by `0x0E640`.

### 4.2 XML input

The accepted table shape is:

```xml
<table release-module="..." release-side="..." type="..." version="...">
  <record ...attributes.../>
</table>
```

For register data, each `<record type="kill-npc" ...>` selects a variant column set. For quest data, the root children are `<quest ...>` with nested elements.

Verified rules:

* Element and attribute name lookup is case-insensitive (`_wcsicmp` in `0x3E930`, `0x3E9B0`, `0x42D50`; XmlReader's own attribute getter is also case-insensitive).
* `type` on `<table>` is **not** used to choose a schema in this build. The `TableHandle` already contains the schema pointer, and the table-level `ColumnSet` has zero columns (`0x6B6D0`, `0x68380`, `0x61900`). Therefore `<table version=...>`, `release-module`, and `release-side` are ignored for the daemon's loaded tables. This differs from the ranking reconstruction.
* `type` on a register `<record>` is used by `0x42FA0`/`0x430D0` to select one of the 56 variants.
* Indexed attributes are explicit names from the static array, e.g. `register-ref-1..5` at `0xAEC20..0xAEC68`; they are not generated by string concatenation at runtime.
* There are no `<column>` or `<key>` XML elements in this format. Columns are attributes described by `ColumnDesc`; the table key is an opaque u64 read from the record at the private `ColumnSet+0x1E` offset (`0x4C150`). The handle's schema and flag byte choose AssociativeTable vs AutoKeyTable (`0x3D7C0`).
* Required numeric columns fail the load on absence/conversion/range error. Optional columns leave zero/null, use the compiled default, or stop at `mincount` (`0x425C0`, `0x42770`).
* Strings are copied to owned NUL-terminated UTF-16LE buffers; numeric min/max checks are signed 64-bit before narrowing (`0x42250` and per-type parsers).

Live examples confirm the format: `AchievementData.xml` starts with `<table ... type="achievement" version="0.14">` and records carrying `alias`, `id`, `step`, `job`, `register-ref-N`, `register-type-N`, `register-value-N`; `AchievementRegisterData.xml` uses `type="achievement-register" version="0.31"` and record `type="kill-npc"` etc.

### 4.3 Wildcard enumeration

The exe imports no `FindFirstFileW`. `LoadTables` (`0x3D7C0`) obtains `IXmlFileIO*` from `IXmlReader::GetFileIO` (slot `+0x20`), calls file-IO slot 0 with `(directory, wildcard, flags)`, loops on `GetFileSize` (`+0x10`), `Read` (`+0x08`), `GetCurrentFileName` (`+0x18`), and `OpenNext` (`+0x20`), then `Close` (`+0x28`). The DOM is produced by `IXmlReader::ReadMemory` (slot `+0x38`).

The copied `XmlReader_sv64.dll` imports `FindFirstFileW`, `FindNextFileW`, and `FindClose`; its default file-IO implementation owns enumeration. The DLL is byte-identical to the reconstructed ranking DLL, whose enumerator is at `DLL:0x8DB0`. The exact multi-file ordering is the Win32 enumeration order; no sorting is performed by datareader.

### 4.4 Alias semantics

* An `alias` column is a wide string of at most 112 wchar_t (`ColumnDesc` max `0x70`).
* `0x42D50` searches the current element's columns for the literal `alias`, reads it, formats `L"%s:%s"` with the schema alias, and calls `IAliasMap::Add` (`+0x10`, `0x45FB0`).
* Keys are uppercased with `towupper`, truncated to 199 wchar_t, and compared case-insensitively. Values are opaque 64-bit quantities.
* Duplicate insertion does not replace an existing value (`0x45FB0` -> RB-tree insert; returns insertion flag).
* Commit (`0x45B90`) builds a sorted vector for binary search. The daemon requests commit by passing `finish=true` to `LoadXml` (`0x0F2F0`).
* The daemon does not use `FindByAlias` after load. Its cross-table linking uses the raw `register-ref-N` string as the u64 key to `FindByKey` (`0x0F550`).

Achievement conditions are five parallel slots. The indexed names are `register-ref-5..1` at `0x7B8C0..0x7B940`, `register-type-5..1` at `0x7B960..0x7B9E0`, `register-value-5..1` at `0x7BA00..0x7BAA0`, and `progress-step-register-clear-5..1` at `0x7BAC8..0x7BBC8`. The condition-type enum names are `bits-on` (`0x7B7A8`), `below` (`0x7B7B8`), and `above` (`0x7B7C8`); the compiled default is `none` (`0x54588`). Each slot is interpreted as `(register alias, comparison type, signed 32-bit value)` plus an optional clear-on-progress flag.

### 4.5 Memory ownership

* Two private heaps are created by `Setup` (`0x3DC10`, `0x3DD50`). Heap 0 owns objects, record blocks, index nodes, and pointer arrays; heap 1 owns wide strings, scratch file buffers, and temporary vectors (`0x3D7C0`, `0x3EF90`, `0x4B3D0`).
* `DataReader` objects are destroyed through their manager slots; the forbidden global `operator delete` is not used.
* `AssociativeTable` owns its contiguous record block and index. Duplicate keys: the first record remains in the index; later duplicates are skipped (`0x4C150`, duplicate path `0x4C2C5..0x4C2E4`). This corrects the ranking minimal implementation's "later wins" comment. Exact cleanup timing for duplicate records' temporary strings is `UNVERIFIED`.
* DOMs are owned by XmlReader and released after finalization (`0x3D4B0`).
* `QuestTable` recursively frees nested arrays/case/reward structures (`0x470B0`).

### 4.6 `BinaryDataFile` format

`0x4A530` and `0x4A960` verify:

* Header size: `0x77` bytes.
* Magic at `+0x00`: `0x424C534F42444154`, bytes `TADBOSLB`.
* Version byte at `+0x08`: `5`.
* Header fields at `+0x20..+0x76` include an optional alias blob size/count, record-block size/count, key-block size/count, string-block size/count, and record/key counts. The exact semantic names of all header words are `UNVERIFIED` because no sample file is present.
* After the optional alias blob, each table section starts with an 11-byte frame: `u8 tableKind` (1 = AutoKeyTable, 2 = AssociativeTable), `u16 schemaTypeLow`, `u16 schemaTypeHigh`, `u16 schemaVersion`, `u32 payloadSize`, followed by `payloadSize` bytes (`0x4A530:0x4A142..0x4A225`). The three u16 fields are compared with `TableSchemaDesc+0x08/+0x0A/+0x0C`.
* Payloads are restored through table slot `+0x20` (`0x4C390` / `0x4E1F0`). Those formats contain record count, record-block size, key/string-block sizes, raw record bytes, raw key bytes, and raw string bytes; pointer relocation is done by `ElReader::RelocateStrings`.
* No achievement daemon code calls manager slots `+0x48/+0x50/+0x58`; therefore this cache is unused here.

### 4.7 QuestTable additions

QuestTable uses the same `DrTable` interface but stores records in 0x7D00-byte blocks and maintains id/alias lookup arrays (`0x4A390`). It materializes nested XML into owned structures for filters/reactions, acquisition/completion losses, mission steps/cases, basic/fixed/optional rewards, next quests, transit/destination, and completion/not-acquire actions (`0x48940`, `0x49090`, `0x499C0`). It adds no wire protocol and is only consumed by the achievement event logic through quest lookups.

### 4.8 Crypto reachability

* Reachable: `Network::Initialize` (`0x24400`) calls `Crypto_Init` (`0x322C0`) when global `0xB7AD0 <= 0`; it sets that global to 4000 and ignores the return value. `Crypto_Init` increments refcount `0xB7B08`, seeds `srand`, selects AES implementation, and initializes a thread-local CTR RNG (`0x322C0`).
* Dead: licence verifier `0x316D0` has zero callers; RSA/OAEP verify `0x31BE0` is called only by that dead verifier; `NIC_GetInstance` `0x31F50` is called only by dead `0x31540`.
* No packet encryption is enabled: `Session` construction zeroes the optional encoder pointers at `+0x108` and `+0x120` (`0x28F00`), and no other session-code write installs a non-null encoder. The only crypto-looking packet log is the unchanged optional encryptor failure path at `0x271A0`.
* Datareader has no reachable crypto dependency. The direct edge `0x3A330 -> 0x39C40` is from an unreferenced helper (zero callers, no RTTI/vtable slot).

## 5. Algorithms

### 5.1 Library setup (`0x0E770`, `0x3DC10`, `0x3DD50`)

```cpp
if (g_dataManager) return g_dataManager;
bind GetVersion/Setup/Cleanup/Create/Destroy at 0xB6D98..0xB6DB8;
if (_wcsicmp(L"32", GetVersion()) != 0) { log line 0x88; return null; }
if (!Setup(appVersion, &DataLogger_vtable_0xB00D0, 0, 0)) { log 0x90; return null; }
reader = CreateDataReader();
if (!reader) { log 0x99; Cleanup(); return null; }
aliasMap = reader->vt[0x10]();
elReader = reader->vt[0x00]();
if (!aliasMap || !elReader) { log 0xA5; destroy both; Cleanup(); return null; }
dm = allocate(0x1F68);
return DataManager_ctor(dm, reader, aliasMap, elReader);   // 0x0EAA0
```

`SetupImpl` stores the app version and log pointer, creates two `HeapCreate(0,0,0)` allocators if none were supplied, and installs them through `SetHeap(0/1)` (`0x3DC10`, `0x3DCF0`). `Cleanup` clears the log pointer and destroys both heaps.

### 5.2 Data loading (`0x0F2F0`, `0x3D100`, `0x3D7C0`, `0x3DCA0`)

```cpp
h = LoadLibraryW(L"XmlReader_sv64.dll");
resolve GetInterfaceVersion/CreateXmlReader/DestroyXmlReader;
xml = CreateXmlReader();
if (!xml->vt[0](xml,0,0,0)) fail line 0x148;
if (!elReader->vt[0](elReader, schemas_0xAA4F0, 22, 0, 1)) fail line 0x14D;

if (!reader->vt[0x30](reader, xml, elReader, dm->tables, 22, aliasMap, true, 0))
    fail line 0x152;
if (!reader->vt[0x40](reader, xml, elReader, dm->tables, 22, aliasMap))
    fail line 0x157;

for each handle: if handle.object == null -> null-table singleton 0xB00D8;
ok = LinkAchievementsAndRegisters(dm);       // 0x0F550
ok &= BuildDerivedIndexes(dm);              // 0x0FA40
DestroyXmlReader(xml); FreeLibrary(h);
```

`LoadXml`:

```cpp
if (!tables) return false;
if (!this->vt[0x38](xml, elReader, tables, count)) return false;
for each handle with table-level columns:
    for each column: ReadAttribute(xml, column->Name(), &versionColumn_0x52C10, ...);
    columns->vt[0x10](...);
if (finish) aliasMap->vt[0x28]();             // Commit
return true;
```

For this daemon the loaded schemas' table-level column counts are zero, so the version loop does no work.

`LoadTables`:

```cpp
scratch = heap1_alloc(0x1000);
for each handle:
    if (!handle.schema || handle.flag) continue;
    release old DOM vector;
    if (!handle.table) {
        if (handle.schema->flags.byte0 == 0) allocate 0x70, AssociativeTable_ctor;
        else allocate 0x58, AutoKeyTable_ctor;
        table->vt[0x60](table, handle.schema); // SetKeyName
        table->vt[0x78](table, finish);
    }
    // The quest handle is the exception: DataManager_ctor pre-creates QuestTable
    // through manager slot +0x20 and stores it at DataManager+0x500.
    doms = heap1_alloc(0x40); clear;
    fileIO = xml->vt[0x20]();
    rc = fileIO->vt[0](fileIO, handle.path, handle.pattern, handle.flags);
    if (rc == 0) {
        do {
            size = fileIO->vt[0x10]();
            grow scratch by powers of two until capacity >= size;
            if (fileIO->vt[0x08](fileIO, scratch, &capacity) != 0) break;
            grow dom vector by powers of two;
            name = fileIO->vt[0x18]();
            doc = xml->vt[0x38](xml, scratch, capacity, name);
            if (doc) doms[count++] = doc;
        } while (fileIO->vt[0x20]() == 0);
        fileIO->vt[0x28]();
    }
    handle.doms = doms; handle.domCount = count;
free scratch;
```

`FinalizeTablesImpl` iterates handles with a schema/table/DOM vector and calls `table->vt[0x18](table, xml, elReader, handle, aliasMap)`, then releases the DOM vector (`0x3D6F0`).

### 5.3 XML -> record (`0x435F0`, `0x42FA0`, `0x431D0`, `0x425C0`, `0x42250`)

```cpp
ReadRecord(xml, schema, record, capacity, aliasMap, context):
    if (!schema || capacity < 6) return -1;
    record[0..5] = 0;
    elem = FindElement(xml, schema, aliasMap, record); // 0x43490
    if (elem < 0) return -1;
    GetElementInfo(xml, elemDesc, record);             // 0x42FA0
    if (capacity < record.size) return -1;
    memset(record+6, 0, record.size-6);
    ReadColumns(xml, elemDesc, record, aliasMap, context); // 0x431D0
    if (record.variant != 0xFFFF)
        ReadColumns(xml, variantDesc, record, aliasMap, context);
    return elem;
```

`GetElementInfo` writes the private header and, if the element has variants, reads the `type` attribute and matches it case-insensitively against the variant-name array (`0x42FA0`, `0x430D0`).

`ReadColumnRequired`:

```cpp
for i in 0..column.count-1:
    if column.type == 0x1A: value = column.name; // text/value column
    else if count == 1: value = xml->GetAttribute(column.id, column.name);
    else value = xml->GetAttribute(column.indexed[i].id, column.indexed[i].name);
    if column.flags.stop: break;
    if value == null:
        if column.required: return false;
        if i < column.minCount: break;
        value = column.defaultValue;
    if value != null:
        if !ConvertValue(type, record+offset+i*size, value, column, ...):
            if column.required: return false;
            if i < column.minCount: break;
```

`ConvertValue` dispatches on `type-1`; numeric parsers enforce the signed 64-bit min/max before writing the narrower destination (`0x42250`).

### 5.4 Alias registration (`0x42D50`, `0x45FB0`, `0x45B90`)

```cpp
HandleAlias(xml, schema, element, aliasMap, record):
    find column named L"alias";
    if absent or disabled: return true;
    if schema uses a precomputed alias value: value = record[keyOffset];
    else:
        read all required columns into a 0x1000-byte scratch record;
        value = scratch[keyOffset];
    read L"alias" into local wide string;
    if empty: return aliasColumn.optional;
    key = Format(L"%s:%s", schema->alias, value);
    return aliasMap->vt[0x10](aliasMap, key, value) != 0;
```

`AliasMap_Add` uppercases at most 199 wchar_t, creates an RB-tree node containing the wide key and u64 value, and returns true only if inserted. `Commit` linearizes the tree into a sorted vector and switches lookup to binary search.

### 5.5 AssociativeTable load/lookup (`0x4B3D0`, `0x4C150`, `0x4B6B0`)

```cpp
PrepareRecords:
    clear old index/record/string blocks;
    for each DOM, each child element:
        elem = elReader->FindElement(xml, handle.schema, ..., &header);
        if elem >= 0: totalBytes += header.size; if ownStrings totalBytes += 8;
    index.reserve(recordCount);
    if totalBytes > 0: records = heap0_alloc(totalBytes); zero;

LoadXml:
    cursor = records;
    for each DOM, each child element:
        if !elReader->ReadRecord(xml, schema, cursor, remaining, aliasMap, 0): continue;
        key = *(u64*)(cursor + columnSet.keyOffset);
        if handle.filter && !handle.filter(cursor): continue;
        existing = index.Find(key);
        if existing: advance cursor by record.size; continue; // first wins
        index.Insert(key, cursor);
        if !existing && table.ownStrings: elReader->ClearOwnedStrings(cursor, schema);
        advance cursor by record.size;
    Finalize();
```

`FindByKey` is an opaque u64 lookup. The achievement/register code builds keys directly from record bytes:

* achievement previous-step key: `u16 id` at `+8`, `u16 step` at `+0xA`, `u8 job` at `+0xC` (`0x0F550`).
* register reference key: the `wchar_t*` value from `register-ref-N` is passed directly as the u64 key (`0x0F6D0..0x0F6E8`). Thus the register table is keyed by alias-string pointer identity/value, not by a hash computed in the daemon.

### 5.6 DataManager cross-linking (`0x0F550`)

```cpp
for each achievement record:
    if deprecated:
        for step = currentStep-1 down to 1:
            prev = achievementTable.FindByKey({id, step, job});
            if prev: prev.deprecated = true;

for each non-deprecated achievement:
    for i in 0..4:
        reg = registerTable.FindByKey(achievement.registerRef[i]);
        if !reg: break;
        if reg.type == 0: log "achievement-register null type" line 0x1BF;
        if reg.job != achievement.job: assert line 0x1C6;
        first null slot in reg.achievement[0..7] = achievement;
        reg.progressShow |= achievement.progressShow;
    sum = 0;
    for step = currentStep down to 1:
        rec = achievementTable.FindByKey({id, step, job});
        if rec && !rec.deprecated: sum += rec.currentStepScore;
    achievement.scoreSum = sum;
    derive hidden reward kind at +0x90 from final-item/step-reward fields;
```

### 5.7 AutoKeyTable (`0x4DE40`, `0x4DFB0`, `0x4D4F0`)

AutoKeyTable performs the same two-pass sizing/parse, but initializes each record header to `{0xFF,0xFFFF,6}`, assigns keys starting at 1, and stores records in a pointer array. `FindByKey(index)` returns `records[index]` when `index < capacity`, else null. Iterators skip null slots.

### 5.8 Binary cache (`0x4A530`, `0x4A960`)

```cpp
if size < 0x77 || magic != TADBOSLB || version != 5: return false;
offset = 0x77;
if optional alias blob present:
    aliasMap.Validate/Prepare();
    offset += aliasBlobSize;
for each table section:
    require 11 bytes;
    kind=u8; typeLow=u16; typeHigh=u16; schemaVersion=u16; payloadSize=u32;
    find TableHandle whose schema matches typeLow/typeHigh/schemaVersion;
    allocate AutoKeyTable(kind=1) or AssociativeTable(kind=2);
    table.SetKeyName(handle.schema);
    table.LoadBinary(payload bytes);
    handle.table = table;
    offset += 11 + payloadSize;
return true;
```

### 5.9 Quest parsing (`0x4A390`, `0x48940`, `0x49090`, `0x499C0`)

QuestTable allocates two pointer arrays sized by the schema record size, then for each `<quest>` child calls the recursive parser. The parser reads base attributes, walks child elements, dispatches by element/variant name, allocates owned nested structures, and stores the finished 0x7D00-byte record in the id/alias indexes.

### 5.10 Crypto initialization (`0x24400`, `0x322C0`)

```cpp
if global_0xB7AD0 > 0: log "Crypt Module initialized failed(%d)", 4; return false;
global_0xB7AD0 = 4000;
Crypto_Init();                 // return ignored
return true;
```

`Crypto_Init` is idempotent via refcount `0xB7B08`; on first call it seeds `srand`, selects AES implementation, initializes a thread-local CTR/AES RNG, and seeds it. No licence check or packet encoder installation follows.

## 6. Constants, enums, result codes, strings

### 6.1 Conversion type ids

Raw `ColumnDesc+0x10` values verified from `0x42250`:

| Raw id | Converter / meaning |
|---:|---|
| 1 | signed 8-bit (`0x3FEC0`) |
| 2, 21, 22 | unsigned 16-bit (`0x3FF70`) |
| 3 | signed 32-bit (`0x40020`) |
| 4 | signed 64-bit (`0x400D0`) |
| 5 | float (`0x40180`) |
| 6 | bool (`0x3E620`) |
| 7 | owned wide string (`0x40BA0`) |
| 8, 23 | 8-bit enum name (`0x3EA80`) |
| 9 | 16-bit enum name (`0x3EB20`) |
| 10 | structured/string-array value (`0x3F980`) |
| 11 | structured converter (`0x40C00`) |
| 12 | nested enum/column lookup (`0x3EC70`) |
| 13 | unsigned 16-bit alternate (`0x3FF70`) |
| 14..20 | typed numeric/enum/structured converters (`0x40240..0x40B00`) |
| 21 | 16-bit enum, no optional out (`0x3EBD0`) |
| 22 | structured converter (`0x40DE0`) |
| 23 | 8-bit enum name (`0x3EA80`) |
| 24 | 16-bit enum name (`0x3EBD0`) |
| 25 | structured converter (`0x40DE0`) |
| 26 | structured converter (`0x42130`) |
| 27 | `major.minor` version -> two int16 (`0x3ECE0`) |
| 28 | structured converter (`0x411D0`) |
| 29 | 32-bit time (`0x41350`) |
| 30 | 64-bit time (`0x41410`) |

### 6.2 Important literals

| RVA | Literal |
|---:|---|
| `0x74250` | `L"32"` datareader interface version |
| `0x7DD30` | `L"[datareader], %s"` |
| `0x7B878` | `L"alias"` |
| `0x7B888` | `L"record"` |
| `0x7B898` | `L"table"` |
| `0x7B8A8` | `L"achievement"` |
| `0x7D0C8` | `L"achievement-register"` |
| `0x52AF8` | `L"type"` |
| `0x52C10` | `L"version"` column descriptor |
| `0x74C80` | `L"lib datareader %s.0"` |
| `0x52880` | ASCII `TADBOSLB0` (magic plus v5 marker in code) |
| `0xA4120` | global default binary header `TADBOSLB` |

Wildcard patterns are listed verbatim in §3.1 and originate at `0x7DFD0..0x7E418`.

### 6.3 Result conventions

* Boolean APIs return a 1-byte bool in AL; nonzero = success.
* Element/column lookup returns a signed 8-bit index or `-1` (`0xFF`).
* Pointer lookup returns null on failure.
* Numeric conversion failure is caused by missing required value, nonnumeric text, or signed min/max violation.
* Alias `Add` returns whether a new key was inserted; duplicate keys retain the first value.
* Binary cache rejects short buffers, wrong magic, wrong version, truncated frames, and schema/job/step mismatch.

## 7. Interfaces used from / provided to other subsystems

### Provided to the daemon

* Five C entry points `0x3CE80..0x3CF00`, bound at `0xB6D98..0xB6DB8` (`0x0E770`).
* `IDataReader` vtable `0x528C0`; the daemon uses CreateElReader, CreateAliasMap, LoadXml, and FinalizeTables.
* `IElReader` vtable `0x52D90`; used indirectly by table objects.
* `IAliasMap` vtable `0x53310`; Add is called by ElReader, Commit by LoadXml.
* Concrete table vtable `0x53630` / `0x537B0`; the daemon uses `FindByKey` (`+0x70`), CreateIterator (`+0x88`), and ReleaseIterator (`+0x90`).
* `DrNullDataTable` singleton vtable `0x7F098` at `0xB00D8`.

### Used from XmlReader_sv64.dll

`DataManager::LoadData` dynamically loads `XmlReader_sv64.dll` and resolves `GetInterfaceVersion`, `CreateXmlReader`, and `DestroyXmlReader` (`0x0F2F0`). Datareader uses reader slots `+0x00 Init`, `+0x20 GetFileIO`, `+0x38 ReadMemory`; file-IO slots `+0x00 Init`, `+0x08 Read`, `+0x10 GetFileSize`, `+0x18 GetCurrentFileName`, `+0x20 OpenNext`, `+0x28 Close`. Element/attribute access uses the DOM element vtable documented in the XmlReader report.

### Used from the daemon

* Logging through `DataLogger<Data>` (`0x7F138` -> `0x0E6F0` -> `0x0E640`).
* Allocation through the two private heaps; no network or database access occurs in datareader.
* `DataManager` post-load code consumes packed achievement/register/quest records directly by offset.

### Crypto boundary

Only `Network::Initialize` reaches crypto initialization. Datareader's public call graph does not require any crypto implementation; `0x3A330 -> 0x39C40` is dead.

## 8. Differences from the ranking reconstruction

1. **Scale/schema set:** ranking loads one reward-group table with four descriptors; this daemon has 22 handles and 21 active schemas, including achievement, achievement-register, and quest (`0x0EAA0`, `0xAA4F0`).
2. **Table-level version:** ranking's report assumed a `version` column and an unresolved comparison. In this build the loaded table elements have zero columns (`0x6B6D0`, `0x68380`, `0x61900`), so `<table version>` is ignored. Record-level `version` in achievement-register is real (`0x684A8`).
3. **Record layouts:** ranking's `0x158` reward-group record is irrelevant here. Achievement is `0x2AF8`, register `0x44C`, quest `0x7D00`.
4. **Duplicate keys:** the ranking minimal `AssociativeTable.cpp` says "later wins". This binary's `0x4C150` keeps the first indexed record and skips later duplicates.
5. **Alias use:** ranking used the alias map during load only. This daemon also has a `FindByAlias` table slot (`0x4E5F0`), but application code uses raw u64 keys instead.
6. **Quest/binary cache:** both are fully linked here; ranking's reward-group path did not exercise them. In this build manager slot `+0x20` creates a `QuestTable` (`0x3D060` -> `0x4A510`), whereas the ranking build used that slot for `BinaryDataFile`.
7. **Logging ABI:** this build's `LogWrite` has no tag/function arguments; the tag is baked into the format. `DataLogger` still emits `L"[datareader], %s"` (`0x0E640`).
8. **Crypto:** as in ranking, startup calls `Crypto_Init` and ignores the result, but current globals/RVAs are `0xB7AD0`/`0xB7B08` and `0x322C0`.
9. **Wildcard enumeration:** unchanged; it is inside the byte-identical `XmlReader_sv64.dll`, not the exe.
10. **Function addresses:** all shared functions are shifted; use `names_datareader.json` and `python who.py rank <rva>` rather than copying ranking RVAs.

## 9. Open questions / UNVERIFIED

1. `UNVERIFIED: exact semantics of ColumnSet private fields +0x1C/+0x1E and final record-header size finalization.` The code consumes them in `0x42FA0`, `0x42D50`, and `0x4C150`, but the dumped achievement metadata makes the alias/key staging ambiguous. Application-visible column offsets and packed block sizes are verified.
2. `UNVERIFIED: exact names/meaning of every word in the 0x77-byte BinaryDataFile header.` Magic, version, frame layout, and payload entry points are verified; no sample cache exists.
3. `UNVERIFIED: complete nested field layout of all 56 achievement-register variants and all quest substructures.` Names, variant selection, base offsets, and destructor ownership are verified; only the achievement/register base and quest element vocabulary are fully enumerated here.
4. `UNVERIFIED: deterministic ordering across multiple matching XML files.` Win32 enumeration order is used; no sort is present. Duplicate-key behavior is verified as first-wins.
5. `UNVERIFIED: identity/purpose of unreferenced helper 0x3A330.` It transforms 16-byte word arrays through the AES block routine at `0x39C40`, but has no callers.
6. `UNVERIFIED: whether the unused effect schema 0x68210 differs semantically from the active effect schema 0x67F70.` No handle references `0x68210`.
7. `UNVERIFIED: exact alias value chosen when a schema uses the scratch-record key offset rather than a precomputed value.` The final key format and map behavior are verified; the private offset metadata is not fully resolved.

## 10. Reconstruction checklist

1. Implement the five exports with version `L"32"` and the `IDataReader` slot order at `0x528C0`.
2. Reproduce `DataManager`'s 22 × 0x60 handle array, with handles 0 and 4 unused, achievement at `+0x80`, register at `+0xE0`, and quest at `+0x500`.
3. Implement case-insensitive XML element/attribute lookup and the `ColumnDesc` conversion rules, including required/min-count/default/range behavior.
4. Implement achievement and register base records with the exact offsets in §3.3/§3.4; implement register `type` variants at least for all values present in live XML.
5. Implement alias registration as `"<schema>:<alias>"` with case-insensitive, first-value-wins semantics and a commit phase.
6. Implement `AssociativeTable` with opaque u64 keys, first-wins duplicate handling, flat `{key,record}` iteration, and null-table fallback.
7. Implement `AutoKeyTable` with sequential keys starting at 1 and null-skipping iterators.
8. Use `XmlReader_sv64.dll` (or an equivalent DOM + wildcard enumerator) for file discovery and XML parsing; do not add FindFirstFile to the exe.
9. Preserve packed record sizes and string ownership: heap 0 for objects/record blocks, heap 1 for strings/scratch; release DOMs after finalization.
10. Implement the `0x0F550` achievement/register linking and score-sum pass exactly, including deprecated propagation and the eight-back-pointer limit.
11. Implement QuestTable's nested vocabulary and recursive ownership if quest lookups are needed; otherwise retain a compatible empty/null quest table and document the reduced scope.
12. Do not implement BinaryDataFile unless binary cache loading is required; if implemented, preserve `TADBOSLB`, version 5, 0x77-byte header, and 11-byte section frames.
13. Call `Crypto_Init` once from network startup for behavioral compatibility, but do not add licence checks or packet encryption.
14. Emit the exact `[datareader]` and `[datamanager]` diagnostics with the file/line values in §4.1.
