# IMPL datareader (AchievementDaemon reimplementation)

Status: **IMPLEMENTED / compile-checked** (2026-11-24). Every claim below about the original
binary that is not already in `REPORT_datareader.md` / `REPORT_data.md` is marked UNVERIFIED.

## Scope

Minimal, buildable C++17 reimplementation of the statically linked `datareader` library for the
AchievementDaemon reconstruction. Files live only in
`C:\serverside_re\achievement\AchievementDaemon\src\DataReader\`:
`DataReader.h/.cpp`, `ElReader.h/.cpp`, `AssociativeTable.h/.cpp`,
`AutoKeyTable.h/.cpp`, `QuestTable.h/.cpp`, `Schemas.h/.cpp`, `BinaryDataFile.h/.cpp` (unused stub).

The DLL `XmlReader_sv64.dll` still owns wildcard enumeration (`FindFirstFileW`) and XML parsing;
this library receives already-parsed XML DOMs (`blood::IXmlDoc` / `IXmlElement`) and only converts
them to packed records. It optionally falls back to the DLL's `IXmlFileIO` if a table handle has no
DOM vector (kept for compatibility with the original two-phase load; UNVERIFIED whether the
reconstructed daemon uses that path).

## Design decisions

### 1. Namespace and ABI surface

* Everything is in namespace `achievement::datareader`; short alias `namespace dr = ...` is provided
  for callers that prefer it. The ranking reconstruction used `ranking::datareader`; keeping the
  same nesting shape makes a port of `DataManager` mechanical.
* `IDataReader` is a plain C++ class whose first member is `void** vt` — an explicit slot array
  mirroring the original vtable byte offsets (`+0x00` CreateElReader, `+0x10` CreateAliasMap,
  `+0x20` CreateQuestTable, `+0x30` LoadXml, `+0x38` LoadTables, `+0x40` FinalizeTables, ...).
  Typed C++ methods call through those slots, so both `reader->LoadXml(...)` and
  `reader->vt[0x30/8](reader, ...)` work. The same trick is used for `DrTable` (`vt[0x70/8]` =
  FindByKey, `vt[0x88/8]` = CreateIterator, `vt[0x90/8]` = ReleaseIterator), `IElReader` and
  `IAliasMap`. No C++ virtual functions are used in these classes, so the explicit slot array is
  the first member and its offsets match the original.
* Five C exports with C linkage reproduce the original entry points: `DataReader_GetInterfaceVersion`
  (`L"32"`), `DataReader_Setup`, `DataReader_Cleanup`, `DataReader_CreateDataReader`,
  `DataReader_DestroyDataReader`. Factory helpers `DataReader_CreateElReader`,
  `DataReader_CreateAliasMap`, `DataReader_CreateQuestTable` are also exported.
* `TableHandle` is a 0x60-byte POD with the same leading fields as the original
  (`table`, `schema`, `directory`, `pattern`, flags, helper, table-level columns, DOM pointer,
  DOM count/capacity, finalize flag). The daemon allocates `TableHandle[22]` at `DataManager+0x20`.

### 2. Schema descriptor format (clean C++ equivalent, not binary-identical)

`Schemas.h` declares:

```cpp
struct EnumEntry { uint32_t id; const wchar_t* name; };            // 0x10-byte aux entries
struct ColumnDesc {
    const wchar_t* name;                // base attribute name (e.g. "register-ref")
    const EnumEntry* aux;               // indexed names / enum vocabulary (0x10-byte entries)
    uint8_t  type, required, count, minCount;
    int64_t  minValue, maxValue;
    const wchar_t* defaultValue;
    uint16_t offset, elementSize;       // byte offset in record, size of one element
};
struct ChildDesc { const wchar_t* name; const ColumnDesc* columns;
                   uint16_t columnCount, recordSize; };            // variant by XML type=
struct ColumnSet { const ColumnDesc* columns; const ChildDesc* children;
                   uint16_t columnCount, childCount, dataSize, keyOffset; };
struct ElementDesc { const wchar_t* name; uint8_t kind; const ColumnSet* set; };
struct TableSchemaDesc {
    const wchar_t* alias; uint32_t typeId, version;
    const ElementDesc* elements; uint8_t elementCount;
    uint16_t recordSize; uint32_t flags;
};
```

The original's field order is different (`ElementDesc` has its `ColumnSet*` at +0x10 and the
private `dataSize`/`keyOffset` live in `ColumnSet+0x1C/+0x1E`); the C++ structs keep the same
*semantics* and the generated initializers come from the image, not from guesses.

`Schemas.cpp` is generated from `data_schemas_full.txt` + the PE image (see
`dr_generate_schemas.py` in `analysis/`): all 20 active descriptors are emitted with their element
names, column names, types, counts, ranges, byte offsets and variant (child) tables. The 56
achievement-register variants and the 24 quest element kinds are included. `kSchemas[22]` has the
same indices as `0xAA4F0`: 0 and 4 are null (unused handles).

Key offsets: the generated descriptors keep the image's `ColumnSet+0x1E` (achievement/register
`8`, quest `8`, most other record elements `8`, metadata elements `0`). `DrTable::LoadXml`
indexes every record under **two** u64 values: the u64 at `+keyOffset` and the u64 at the first
wide-string column offset (usually `+0x10`, the alias pointer). For achievement-register the two
are swapped so the alias pointer becomes the primary key. This is required because
`DataManager+0xF6E5` passes `*(wchar_t**)(achievement+0x20+i*8)` — the raw register-ref string
pointer — to the register table's `vt[0x70]`. UNVERIFIED: the original's exact mechanism for
this (the dump shows `keyOffset=8` for the register element; the secondary-prefix flag at table
`+0x11` may shift the key to `+0x10`).

Generated content (2,219 lines): 20 `TableSchemaDesc` objects, all element/column/child/variant
entries, 0x10-byte aux name arrays (`{u32 hash, wchar_t* name}`) and enum vocabulary arrays from
`ColumnDesc+0x38/+0x40` (e.g. `job-none`, Korean job names; `none`, `above`, `below`, `bits-on`).
`kSchemas[22]` matches the handle indices verified from `DataManager_Ctor` at `0xEAA0`:
1 achievement, 2 register, 3 bossnpc, **4 unused**, 5 effect, 6 faction, 7 fielditem, 8 filter,
9 item (`0x63690`), 10 item-brand (`0x63820`), 11 itemtransformrecipe, 12 npc, 13 quest,
14 skill3, 15 skill-inheritance, 16 skill-training-room-group, 17 skill-training-room-subject,
18 skillvariation3, 19 teleport, 20 tendency-field, 21 zoneenv2. (The older `REPORT_data.md`
§3.2 table swaps handles 9/10 and omits handle 5; the image and `REPORT_datareader.md` §3.1
agree on the mapping above.)

### 3. Record layout

Typed records with verified offsets live in `AssociativeTable.h`:
`AchievementRecord` (0x2AF8), `AchievementRegisterRecord` (0x44C), `QuestRecord` (0x7D00).
All other tables use raw `unsigned char[recordSize]` buffers described by their schema; generic
accessors read at `ColumnDesc.offset`. The first 6 bytes of every record are the private header
(`+0` element kind = 1 for `<record>`, `+2` int16 variant index or -1, `+4` uint16 record data size).
Bytes 6..7 pad to pointer alignment. Register subtype is readable at `+2` as the daemon expects.

Owned strings are `wchar_t*` allocated with `new wchar_t[]` and freed on table destruction.
`ElReader::PackStrings` / `UnpackStrings` implement the original's contiguous-string-block
serialization but tables keep records unpacked (simpler and observably equivalent for the daemon).

### 4. Conversion rules

`ConvertType` codes are the ones decoded from the image (`REPORT_data.md` §3.3): `1` u8,
`2` u16, `3` i32, `4` i64, `5` float, `6` bool (`y/n`, `yes/no`, `true/false`), `7` owned wide
string (max length from `ColumnDesc.maxValue`), `8`/`0x17` u8 enum, `9` u16 enum, `0x0A` array of
owned strings (indexed attribute names from the aux table, `-N` suffix), `0x0B` 16-byte fixed
struct, `0x1B` (27) `major.minor`, plus `0x0D`-`0x1E` structured converters treated as opaque
byte copies when their layout is not needed by the daemon. All numeric parsers check signed
i64 min/max before narrowing; required columns fail the load on absence/conversion error;
optional columns use the compiled default, stop at `minCount`, or leave zero. Element and
attribute names are matched case-insensitively (`_wcsicmp`).

### 5. Alias map

Case-insensitive map keyed by `"<schema alias>:<alias>"`, uppercased with `towupper`, at most 199
wchar_t. First insertion wins (duplicates do not replace). `Commit()` builds a sorted vector for
binary search; `LoadXml(..., finish=true)` commits after all tables. `Find()` works before and
after commit. `RemoveKeys()` and `LoadBinary()` are stubs returning false/no-op (unused here).

### 6. Tables

* `AssociativeTable` — flat `{uint64 key, void* record}` pairs + `std::unordered_map<uint64,size_t>`
  index; first duplicate wins, later duplicate records are discarded (their strings are freed).
  Iterators: `void* Get()`, `void Next()`, `bool IsValid()`; created/released via slots 0x88/0x90.
* `AutoKeyTable` — sequential keys 1..N in a pointer vector; `FindByKey(index)` returns the record
  or null; iterators skip null slots.
* `QuestTable` — `DrTable` subclass with 0x7D00 records and id/alias indexes; nested quest
  elements are stored as raw child records keyed by element kind (a reduced implementation:
  the daemon only needs top-level quest lookups; nested vocabulary is parsed into owned raw
  buffers but no semantic accessors are provided). UNVERIFIED: whether any consumer dereferences
  nested quest pointers.
* `DrNullDataTable` — singleton returned for empty handles; `FindByKey` and iterator slots return
  null/zero.
* `BinaryDataFile` — unused stub; magic `TADBOSLB`, version 5, 0x77-byte header and 11-byte
  frames are declared but `LoadMemory`/`LoadFile` return false (no binary cache files exist).

## Externs needed from other modules

* `blood::IXmlDoc`, `IXmlElement`, `IXmlReader`, `IXmlFileIO` from `../BloodLib/XmlReader.h`
  (frozen ranking ABI). The header is included through `__has_include` with a minimal fallback,
  so individual files compile even before the BloodLib port exists.
* Logging: `achievement::LogWrite(level, file, line, fmt, ...)` is **not** called by datareader
  itself; diagnostics go through an `IDataLog` callback vtable supplied by `Setup` (the daemon's
  `DataLogger<Data>`, format `L"[datareader], %s"`). If no logger is installed, messages are dropped.
* `heap 0/1` allocator callbacks are accepted by `Setup` but the reimplementation uses the CRT
  allocator (`new`/`malloc`); observable only through diagnostics. UNVERIFIED whether any test
  inspects allocation ownership.

## Differences from the ranking DataReader

1. Ranking's minimal library has one hard-coded `RewardGroupRecord` and reads attributes by name;
   this one is schema-driven with 20 descriptors and 22 table handles.
2. Ranking's `AssociativeTable` is "later wins"; here duplicate keys are first-wins (verified at
   original `0x4C150`).
3. Ranking's manager slot `+0x20` was `BinaryDataFile`; here it creates a `QuestTable`.
4. Ranking's `DataReaderLog` called `blood::LogWrite` with tag/function arguments; this build's
   logger takes `(level,file,line,fmt,...)`, tag baked into the format.
5. Records here are packed blocks with private 6-byte headers and typed offsets; ranking used heap
   objects with plain fields.

## Compile status

All seven `.cpp` units compile clean with MSVC 14.44 `cl /std:c++17 /O2 /MT x64` (using
`analysis/cl.ps1 -c`) both with the real `../BloodLib/XmlReader.h` and with the standalone
fallback (`-D DATAREADER_STANDALONE_XML`). No binaries were linked or run.

## Integration note (important, unresolved)

The concurrently written `src/Achievement/DataManager.h/.cpp` does **not** include this library:
it declares its own `achievement::TableHandle`, `achievement::DataTable` and
`achievement::AchievementRecord` and a private `DataReaderShim` that implements the five exports
independently. The two type sets are in different namespaces, so the project still builds, but my
reader is currently dead code. Wiring it in requires replacing that shim with the C exports here
and feeding parsed DOMs into `TableHandle.docs` before calling `LoadXml`/`FinalizeTables`.

Key-encoding mismatch to resolve at that point: `DataManager.h`'s `MakeAchievementKey(id,step,job)`
uses `job<<48 | step<<32 | id`, whereas the original's packed key read from record bytes is
`job<<32 | step<<16 | id`. My tables index the packed-byte form (plus the alias-pointer form).
`MakeRegisterKey(id,subtype)` likewise differs from the alias-pointer key used by the daemon at
`0xF6E5`. A small adapter in `DataManager` (or an extra index entry) is needed.

## Open questions / UNVERIFIED

* Exact `ColumnSet+0x1E` key offset per table and the role of table flag `+0x11`; dual indexing is
  a compatibility measure (see above).
* Complete semantics of the 0x0B fixed structs and structured converters 0x0C..0x1E; text is
  copied verbatim into the 16-byte field for 0x0B, other structured ids are parsed as integers.
* Nested quest record accessors: the daemon may need fields beyond the 5 base columns. Nested
  `<filter>/<case>/<mission-step>/...` elements are skipped by the shared table loader.
* Whether `FinalizeTables` must release caller-supplied DOMs (original does; here only internally
  loaded DOMs are released to avoid double-free if the caller owns them).
* Static `enumNames` for Korean job names are emitted as `\uXXXX` wide literals; the compiler
  handles them, but a UTF-16 build without `/utf-8` still needs the source in UTF-8 (it is ASCII).
* `BinaryDataFile` is intentionally a rejecting stub; no sample cache exists to validate against.

## Update log

* 2026-11-24 — initial design written before implementation.
* 2026-11-24 — schemas generated from the image; all units compile; integration gap and key
  mismatch recorded above.
