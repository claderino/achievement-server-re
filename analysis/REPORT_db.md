# REPORT db (persistence / AchievementDB.cpp + Db.cpp)

## 1. Summary

The daemon has a two-layer persistence stack.

* **ODBC wrapper (`Db.cpp` 0x1FAC0..0x20720)** — a tiny connection pool (db id 1..40; only id **1** is initialized by the application), a singleton ODBC 3 environment, and a `DbTransaction` object that wraps one `SQLHSTMT`. Connection string comes from the plain-text `cert` file named by config key `cert` (live config: `D:\service\DBConfig\Achievementd.cfg`; contents are secret and are deliberately not quoted here).
* **Application DAO (`AchievementDB.cpp` 0x02D70..0x05F50)** — 10 stored-procedure wrappers. All calls use the ODBC escape `{? = CALL dbo.<proc>(?,?,...)}` with a **return-value parameter as `?` number 1**, followed by the procedure's own parameters in declaration order. Every proc's SQL `RETURN` is bound as `SQL_INTEGER`/`SQL_C_LONG` and **0 is the only success value**.
* Load path: `usp_LoadRegisters` then `usp_LoadCompleted`, once per Pc, on Pc creation/login (`sub_15850` called from `sub_183E0` 0x183E0..0x184F0). There is no paging and no "load everything" call; the procedures take only `@PcId`.
* Save path: five batched wrappers (insert/update registers, insert/update completed, update reward-step) called from the periodic flush `sub_07C60` with one transaction per Pc per category; single-row delete and the two `*_All` deletes are reachable from management debug commands (`sub_17D20`, `sub_17EF0`).
* Error logging uses log file name `AchievementDB.cpp` (application layer) and `source\Db.cpp` (framework layer, strings at 0x8F220/0x8F240), always level 0 (error) except one level-1 (debug) "reset achievement register" message.
* SQL errors are diagnosed with `SQLGetDiagRecW` and the message `"%s: [%d] %s, %s"` at `source\Db.cpp:0xba`. SQL Server-side errors are written into `ErrorLog` by the procedures themselves via `EXEC dbo.usp_LogError` (the exe never calls `usp_LogError`/`usp_PrintError`; `who.py str LogError` → 0 hits).

## 2. Functions

### 2.1 AchievementDB.cpp (all 13 functions listed by `who.py mod AchievementDB.cpp`)

| RVA | inferred C++ signature | purpose |
|---|---|---|
| 02D70 | `bool AchievementDB_LoadRegisters(uint64_t pcKey, uint64_t pcDbId, const char* file, int line, uint8_t job, uint16_t job2, std::vector<RegRecord>* out)` | `{? = CALL dbo.usp_LoadRegisters(?)}`; binds register-id/version/value, fetches all rows, validates version against data table, appends 24-byte records to `out`. |
| 034F0 | `bool AchievementDB_LoadCompleted(uint64_t pcDbId, uint8_t job, CompletedRec* begin32, CompletedRec* end32)` | `{? = CALL dbo.usp_LoadCompleted(?)}`; binds achievement-id/step/completed-timestamp/reward-step, converts `SQL_TIMESTAMP_STRUCT` to time_t, appends 24/32-byte records. |
| 03CD0 | `bool AchievementDB_InsertRegisters(uint64_t pcDbId, std::vector<Pc*>* v, void* unused3, void* unused4)` | `{? = CALL dbo.usp_InsertRegister(?,?,?,?)}`; executes once per pending Pc register insert. |
| 041F0 | `bool AchievementDB_UpdateRegisters(uint64_t pcDbId, std::vector<Pc*>* v, void*, void*)` | `{? = CALL dbo.usp_UpdateRegister(?,?,?,?)}`; updates dirty registers (flag 2). |
| 046F0 | `bool AchievementDB_InsertCompleted(uint64_t pcDbId, std::vector<Pc*>* v, void*, void*)` | `{? = CALL dbo.usp_InsertCompleted(?,?,?,?)}`; timestamp converted with `_localtime64_s`. |
| 04C60 | `bool AchievementDB_UpdateCompleted(uint64_t pcDbId, std::vector<Pc*>* v, void*, void*)` | `{? = CALL dbo.usp_UpdateCompleted(?,?,?,?)}`; same bindings, flag 2. |
| 051D0 | `bool AchievementDB_DeleteCompleted(uint64_t pcDbId, uint16_t achievementId, void*, void*)` | `{? = CALL dbo.usp_DeleteCompleted(?,?)}`; single achievement delete (debug command). |
| 054E0 | `bool AchievementDB_UpdateTakeStepReward(uint64_t pcDbId, std::vector<Pc*>* v, void*, void*)` | `{? = CALL dbo.usp_UpdateTakeStepReward(?,?,?)}`; batched reward-step update. |
| 05930 | `bool AchievementDB_DeleteRegisterAll(uint64_t pcDbId, void*, void*, void*)` | `{? = CALL dbo.usp_DeleteRegisterAll(?)}`. |
| 05BC0 | `bool AchievementDB_DeleteCompletedAll(uint64_t pcDbId, void*, void*, void*)` | `{? = CALL dbo.usp_DeleteCompletedAll(?)}`. |
| 05E50 | `void AchievementDB_PushRegRecord(std::vector<RegRecord24>* v, RegRecord24* rec)` | vector push_back of a 24-byte record; grows via `sub_05FD0`. |
| 05F10 | `void AchievementDB_FreeRecordBuffer(void** ptr)` | frees a vector buffer through memory-manager vtable slot `+0x38` (file `...\BloodLib\include\StlMemory.h`, line 0x40); zeroes the three fields. Compiler-generated COMDAT helper; no callers found. |
| 05F50 | `void AchievementDB_PushCompletedRecord(std::vector<Rec32>* v, Rec32* rec)` | vector push_back of a 32-byte record; grows via `sub_06090`. |

Notes on signatures: arguments 3 and 4 of the 02D70/034F0 wrappers are **ignored** by `Db::GetTransaction` (see 1FC40 — only `ecx` is read); the decompiler types them as `wchar_t*`/`int` but callers pass a pcdbid/vector/byte/ushort mix. The real contract is only the first two (and, for 02D70, arguments 5..7).

### 2.2 Db.cpp (all 16 functions listed by `who.py mod Db.cpp`)

| RVA | inferred C++ signature | purpose |
|---|---|---|
| 1FAC0 | `bool Db::Init(const wchar_t* connectionString)` | asserts connectionString != NULL and that the pool singleton is NULL; if no env → `DbEnv_Init`; allocates `DbManager` (0x38 bytes) and copies the connection string into a newly allocated `2*(wcslen+1)` byte wide buffer. |
| 1FC40 | `DbTransaction* Db::GetTransaction(int dbId)` (callers pass 4 args; only arg1 used) | validates `1 <= dbId <= 40`, locks pool, pops transaction from free list or allocates 0x28-byte one, ensures connect, returns NULL on failure. |
| 1FD80 | `void Db::ReleaseTransaction(DbTransaction* tx)` | locks pool; `SQLFreeStmt(SQL_CLOSE)`, conditional `SQL_UNBIND`/`SQL_RESET_PARAMS`, pushes tx back onto free list. |
| 1FE50 | `void Db::LogDiag(SQLSMALLINT handleType, SQLHANDLE handle, const wchar_t* prefix, va_list ap)` | formats prefix with `_vswprintf_c_l` into a 0x200-wchar buffer, then loops `SQLGetDiagRecW` (records 1..n) logging `"%s: [%d] %s, %s"` at level 0, `source\Db.cpp:0xba`; stops at SQL_NO_DATA(100) or SQL_INVALID_HANDLE(-1). |
| 1FFC0 | `void Db::LogEnvError(const wchar_t* fmt, ...)` | `LogDiag(SQL_HANDLE_ENV=1, g_henv, fmt, ap)`. |
| 20000 | `bool DbEnv_Init()` | `SQLAllocHandle(SQL_HANDLE_ENV=1, NULL, &g_henv)` then `SQLSetEnvAttr(g_henv, SQL_ATTR_ODBC_VERSION=200, 3, 0)`; on failure logs and `SQLFreeHandle(1, ...)`. |
| 200E0 | `bool DbTransaction::Prepare(const wchar_t* sql)` | requires stmt and `prepared == false`; `SQLPrepareW(stmt, sql, SQL_NTS=-3)`, sets flag +0x19. |
| 20190 | `bool DbTransaction::BindParam(int idx, int ioType, void* value, SQLLEN bufLen, SQLULEN colSize, SQLSMALLINT sqlType, SQLSMALLINT cType, SQLLEN* ind)` | requires stmt and prepared; forwards to `SQLBindParameter` (see §5.2 for exact argument order). |
| 202D0 | `bool DbTransaction::Execute()` | requires stmt and prepared; `SQLExecute()`; true on SQL_SUCCESS(0)/SQL_SUCCESS_WITH_INFO(1), else logs `"SQLExecute()"`. |
| 20350 | `int DbTransaction::Fetch()` | `SQLFetch()`; returns **1 for a row** (SQL_SUCCESS or SQL_SUCCESS_WITH_INFO), **0 for SQL_NO_DATA and other values**, **-1 for SQL_ERROR**; errors log `"SQLFetch()"`. |
| 203E0 | `bool DbConnection::EnsureConnected(DbTransaction* tx, DbManager* mgr, ...)` | if hdbc exists: `SQLGetConnectAttrW(hdbc, SQL_ATTR_AUTOCOMMIT=0x4b9, &v, 4, NULL)`; if rc != success or `v==1` → `Close`; then connect + initStatement if hdbc == 0. |
| 20490 | `bool DbConnection::Connect(DbTransaction* tx, SQLHENV env, const wchar_t* connStr, ...)` | requires env != 0 (else `"DbConnection::connect(%p), Environment is not initialized"` at line 0x1fc); `SQLAllocHandle(SQL_HANDLE_DBC=2, env, &tx->hdbc)`, then `SQLDriverConnectW(hdbc, NULL, connStr, SQL_NTS=-3, NULL, 0, NULL, SQL_DRIVER_NOPROMPT=0)`. |
| 205A0 | `void DbConnection::Close(DbTransaction* tx)` | if stmt: `SQLFreeStmt(SQL_CLOSE=0)`, conditional `SQL_UNBIND=2` / `SQL_RESET_PARAMS=3`, `SQLFreeHandle(SQL_HANDLE_STMT=3, stmt)`; if hdbc: `SQLDisconnect()`, `SQLFreeHandle(SQL_HANDLE_DBC=2, hdbc)`. |
| 20630 | `bool DbConnection::InitStatement(DbTransaction* tx, ...)` | requires hdbc; `SQLAllocHandle(SQL_HANDLE_STMT=3, hdbc, &tx->stmt)`; then `SQLSetStmtAttrW(stmt, 7, 0, 0)` and `SQLSetStmtAttrW(stmt, 0, 10, 0)`. |
| 206F0 | `void DbConnection::LogError(const wchar_t* fmt, ...)` | `LogDiag(SQL_HANDLE_DBC=2, tx->hdbc, fmt, ap)`. |
| 20720 | `void DbTransaction::LogError(const wchar_t* fmt, ...)` | `LogDiag(SQL_HANDLE_STMT=3, tx->stmt, fmt, ap)`. |

### 2.3 Cert-file reader (in scope because it feeds `Db::Init`)

`sub_01D00` (`AchievementDaemon::Initialize`, RVA 0x01D00..0x023F0) reads the `cert` config value at config-object `+0x20` (ASCII path), `fopen_s(&fp, path, "rb")`, `fread(buf, 1, 1000, fp)`, `fclose`, `MultiByteToWideChar(codepage, 0, buf, -1 /* or fread count, see §9 */, wbuf, 0x3ff)`, wipes the 0x400-byte ASCII buffer with `memset`, and calls `Db::Init(wbuf)` at 0x01F38. Failure → `LogWrite(0, "AchievementDaemon.cpp", 0xbf, L"[achievement-daemon], cannot execute, error:%d")`; `Db::Init` failure → line 0xd0 `"[achievement-daemon], failed to initialize db, dbId:%d"` with literal dbId 1.

## 3. Data structures

**DbManager** (global at `data_000B7818`, allocated 0x38 bytes at 0x1FB9A from memory-manager vtable `+0x18`, file `source\Db.cpp`, line 0x32):

```
+0x00  wchar_t* connectionString   // allocated 2*(wcslen+1) bytes at line 0x35, wcsncpy
+0x08  CRITICAL_SECTION cs         // InitializeCriticalSection at 0x1FBAA
+0x30  DbTransaction* freeListHead // singly linked via tx->+0x20
```

**Pool** `data_000B7810` = array of 41 `DbManager*`-like per-db-id records (`dbId` 1..40 accepted at 0x1FC59..0x1FC6C). Only index 1 is installed by `Db::Init`; running `GetTransaction(n>1)` logs `"Invalid DB ID, %d, %p"` at `source\Db.cpp:0x55`.

**DbTransaction** (0x28 bytes, allocated at 0x1FCDD):

```
+0x00  int      dbId
+0x08  SQLHDBC  hdbc
+0x10  SQLHSTMT stmt
+0x18  bool     colsBound   // set by successful SQLBindCol; cleared by SQLFreeStmt(SQL_UNBIND)
+0x19  bool     prepared    // set by Prepare; cleared by SQLFreeStmt(SQL_RESET_PARAMS)
+0x20  DbTransaction* next // free-list link
```

ODBC **environment handle** global `data_000B7988`.

**Result record layouts used by the load wrappers** (24-byte register record, 32-byte completed record) — `AchievementDB_PushRegRecord`/`PushCompletedRecord` copy 3 / 4 qwords respectively and advance the vector end pointer by 0x18 / 0x20. For completed rows the 32-byte record is built from: `[0]=achievement data object`, `[8]=time_t`, `[0x10]=uint32(achievementStep<<16 | achievementId)`, `[0x14]=flags`, `[0x18]=reward status/value` (compare `Pc.cpp.c` 0x781..0x784 and 0x853..0x857).

No vtables are defined in these two modules; `Db`/`DbTransaction` are plain C++ classes.

## 4. Externally visible behaviour

### 4.1 Exact SQL text and parameter lists (all strings are wide, RVA shown)

| Wrapper | call string (RVA) | ODBC params, in order | C type / SQL type | proc declaration | result columns |
|---|---|---|---|---|---|
| 02D70 | `{? = CALL dbo.usp_LoadRegisters(?)}` (0x75350) | 1 ret OUT; 2 `@PcId` | 1: `SQL_C_LONG` 4 / `SQL_INTEGER` 4; 2: `SQL_C_SBIGINT` -25 / `SQL_BIGINT` -5 | 1× BIGINT ✔ | 1 `RegisterId` SMALLINT→`SQL_C_SSHORT`(-15), bufLen 0; 2 `RegisterVersion` SMALLINT→-15, bufLen 0; 3 `RegisterValue` BIGINT→`SQL_C_SBIGINT`(-25), bufLen 0 |
| 034F0 | `{? = CALL dbo.usp_LoadCompleted(?)}` (0x75300) | 1 ret OUT; 2 `@PcId` | same as above | 1× BIGINT ✔ | 1 `AchievementId` -15 bufLen 0; 2 `AchievementStep` -15 bufLen 0; 3 `Completed` `SQL_C_TYPE_TIMESTAMP`(93=0x5d) bufLen 0x10; 4 `TakeStepReward` -15 bufLen 2 |
| 03CD0 | `{? = CALL dbo.usp_InsertRegister(?,?,?,?)}` (0x752A0) | 1 ret; 2 PcId; 3 RegisterId; 4 RegisterVersion; 5 RegisterValue | ret 4/4; PcId -25/-5; id -15/5; version -15/5; value -25/-5 | 4 params ✔ | none |
| 041F0 | `{? = CALL dbo.usp_UpdateRegister(?,?,?,?)}` (0x75240) | same as 03CD0 | same | 4 params ✔ | none |
| 046F0 | `{? = CALL dbo.usp_InsertCompleted(?,?,?,?)}` (0x751E0) | 1 ret; 2 PcId; 3 AchievementId; 4 AchievementStep; 5 Completed | ret 4/4; PcId -25/-5; id -15/5; step -15/5; Completed cType 93(0x5d), sqlType 11(0xb), colSize 0x10, bufLen 0x13 | 4 params ✔ | none |
| 04C60 | `{? = CALL dbo.usp_UpdateCompleted(?,?,?,?)}` (0x75180) | same as 046F0 | same | 4 params ✔ | none |
| 051D0 | `{? = CALL dbo.usp_DeleteCompleted(?,?)}` (0x75130) | 1 ret; 2 PcId; 3 AchievementId | ret 4/4; PcId -25/-5; id -15/5 | 2 params ✔ | none |
| 054E0 | `{? = CALL dbo.usp_UpdateTakeStepReward(?,?,?)}` (0x750D0) | 1 ret; 2 PcId; 3 AchievementId; 4 RewardStep | ret 4/4; PcId -25/-5; id -15/5; step -15/5 | 3 params ✔ | none |
| 05930 | `{? = CALL dbo.usp_DeleteRegisterAll(?)}` (0x75080) | 1 ret; 2 PcId | ret 4/4; PcId -25/-5 | 1 param ✔ | none |
| 05BC0 | `{? = CALL dbo.usp_DeleteCompletedAll(?)}` (0x75020) | 1 ret; 2 PcId | ret 4/4; PcId -25/-5 | 1 param ✔ | none |

`SQL_PARAM_OUTPUT` = 4 for the return parameter, `SQL_PARAM_INPUT` = 1 for all others (verified in assembly, e.g. 03E43/03E4A and 03EB3/03EBF in `db_03CD0.txt`).

**Mismatches against the captured procedure texts:** none in parameter count, order, or SQL/C types. The only structural difference to preserve is that the client call strings contain one extra leading `?` for the procedure's `RETURN` (the .sql files declare only the data parameters), and the daemon binds that extra parameter as `SQL_INTEGER`. All procedures `RETURN 0` on success and `1` (or `ERROR_STATE()` for user RAISERRORs) on failure; the daemon only tests `ret == 0` as success (e.g. 046F0 at 0x704C7/0x704E3). `usp_LogError` has an OUTPUT parameter `@ErrorLogID` but the procedures invoke it as `EXEC dbo.usp_LogError;` — the daemon never binds or reads it. UNVERIFIED: no daemon-side handling of `usp_LogError`'s `-1` return exists.

Procedures **present in the DB but never called by this exe**: `umsp_LoadCompleted`, `umsp_LoadRegisters`, `umsp_RetrieveCompletedByAchievementId`, `usp_LogError`, `usp_PrintError` (`who.py rstr "usp_|CALL"` returns only the 10 call strings above). The `umsp_*` variants differ from `usp_*` only by `WITH (READUNCOMMITTED)`.

### 4.2 Load / save timing

* **Load**: `sub_183E0` (ProcessAchievementEvent.cpp) creates a `Pc` for a login/load event and calls `sub_15850` at 0x183E9 with the event's pcdbid (+0x20), name (+0x28), job flags (+0x73/+0x74/+0x75) and `ushort` at +0x3a. `sub_15850` calls `sub_02D70` (registers) first, then `sub_034F0` (completed) at 0x1844B..0x18469, storing results into `Pc+0x68` (registers) and `Pc+0x88`/`Pc+0xa8` (completed/reward). Each call is for exactly one Pc; there is no loop over all Pcs and no paging parameter in either procedure. Failure → `[pc-load], pc load failed, pcdbid:0x%I64x, pcname:%s` at ProcessAchievementEvent.cpp:0xa7.
* **Save**: `sub_07C60` (AchievementEventManager.cpp, called by the periodic update at `sub_185C0` 0x185CB) drains five manager-owned vectors at manager+0x1a0/+0x1c0/+0x1e0/+0x200/+0x220 and calls, in order: 03CD0 (insert registers), 041F0 (update registers), 046F0 (insert completed), 04C60 (update completed), 054E0 (update take-step-reward) with the same pcdbid (`Pc+0x40`). Failure flags are stored at `Pc+0xce` (registers), `Pc+0xcf` (completed), `Pc+0xd0` (reward); when flag `param_3` is set it calls `sub_7176A0` to requeue failed records.
* **Deletes**: `sub_17D20` (management "delete one achievement") finds the achievement in the Pc's completed vector and calls `sub_051D0`; on success removes the 24-byte completed and 32-byte reward entries. `sub_17EF0` (management "delete all") calls `sub_05BC0` (CompletedAll) then `sub_05930` (RegisterAll) and clears the Pc's vectors/flags. No single `usp_DeleteRegister` exists or is called.

### 4.3 Log lines (verbatim format strings; file/line/level)

All application-layer lines use file `AchievementDB.cpp`, level 0 unless noted.

| RVA | line | format |
|---|---|---|
| 02D70 | 0x1c | `[achievement-db], get transaction failed, query:%s, pcdbid:0x%I64x` |
| 02D70 | 0x22 | `[achievement-db], failed to prepare sql, query:%s, pcdbid:0x%I64x` |
| 02D70 | 0x34 / 0x39 / 0x40 / 0x45 / 0x4a | `[achievement-db], bind failed(retValue/pcdbid/register-id/register-version/register-value), query:%s, db-error-code:%d, pcdbid:0x%I64x` (last two omit pcdbid) |
| 02D70 | 0x4f | `[achievement-db], execute transaction fail, query:%s, db-error-code:%d, pcdbid:0x%I64x` |
| 02D70 | 0x54 | `[achievement-db], db error, query:%s, db-error-code:%d, pcdbid:0x%I64x` |
| 02D70 | 0x6c | `[achievement-db], failed to fetch, query:%s, pcdbid:0x%I64x` |
| 02D70 | 0x80 | `[achievement-db], cannot load achievement record; no data record, query:%s, pcdbid:0x%I64x, pc-job:%d, register-id:%d, register-version:%d, register-value:%I64d` |
| 02D70 | 0x8c (**level 1**) | `[achievement-db], reset achievement register; invalid version, query:%s, pcdbid:0x%I64x, register-id:%d, old-register-version:%d, new-register-version:%d, old-register-value:%I64d` |
| 034F0 | 0xa6/0xac/0xc1/0xc6/0xcd/0xd2/0xd7/0xdc | get transaction / prepare / bind failed (retValue, pcdbid, achievement-id, achievement-step, completed-data, achievement-reward-step), same suffixes as 02D70 |
| 034F0 | 0xe1 / 0xe6 / 0xfc / 0x10e | execute transaction fail / db error / failed to fetch / `cannot load achievement record; no data record, query:%s, pcdbid:0x%I64x, achievement-id:%d, achievement-step:%d` |
| 03CD0 | 0x162/0x169/0x179/0x17e/0x183/0x188/0x18d/0x1ad/0x1b2 | get transaction / prepare / bind (retValue, pcdbid, id, version, value) / `execute transaction fail, query:%s, db-error-code:%d, pcdbid:0x%I64x, register-id:%d, register-version:%d, register-value:%I64d` / `db error, ...` same suffix |
| 041F0 | 0x1da/0x1e2/0x1f2/0x1f7/0x1fc/0x201/0x206/0x226/0x22b | same family for UpdateRegister |
| 046F0 | 0x253/0x25b/0x26d/0x272/0x277/0x27c/0x281/0x2a3/0x2a8 | same family for InsertCompleted (`..., achievement-id:%d, achievement-step:%d, completed:%I64d`) |
| 04C60 | 0x2d0/0x2d8/0x2ea/0x2ef/0x2f4/0x2f9/0x2fe/0x320/0x325 | same family for UpdateCompleted |
| 051D0 | 0x349/0x34f/0x35a/0x35f/0x364/0x369/0x36e | `get transaction failed, query:%s, pcdbid:0x%I64x, achievement-id:%d` / prepare / bind / execute / db error |
| 054E0 | 0x380/0x38a/0x399/0x39e/0x3a3/0x3a8/0x3bf/0x3c4 | UpdateTakeStepReward; execute/db-error suffix `..., achievement-id:%d, reward-step:%d` |
| 05930 | 0x3e8/0x3ee/0x3f9/0x3fe/0x403/0x408 | DeleteRegisterAll |
| 05BC0 | 0x416/0x41c/0x427/0x42c/0x431/0x436 | DeleteCompletedAll |

Framework (`source\Db.cpp`, level 0): `"[achievement-db], ..."` style not used; literal strings are `"== CRASH == ASSERT CRASH"` (1FAC0 lines 0x29/0x2a), `"Invalid DB ID, %d, %p"` (1FC40 line 0x55), `"%s: [%d] %s, %s"` (1FE50 line 0xba), `"SQLAllocHandle(SQL_HANDLE_ENV)"` (20000 line 0xcf), `"DbTransaction::Prepare(), Not initialized"` (0x147) / `"Already called"` (0x14b), `"DbTransaction::BindParam(), Not initialized"` (0x175) / `"Not prepared"` (0x179), `"DbTransaction::Execute(), Not initialized"` (0x19f), `"DbTransaction::Fetch(), Not initialized"` (0x1b1), `"DbConnection::connect(%p), Environment is not initialized"` (0x1fc), `"DbConnection::initStatement(), Connection is not initialized"` (0x226), `"DbTransaction::BindCol(), Not initialized"` (0x11e), `"SQLPrepare(%s)"`, `"SQLBindParameter(%d, %d, %d, %d, %d, %d, %p, %d, %p)"`, `"SQLExecute()"`, `"SQLFetch()"`, `"SQLBindCol(%d, %d, %d, %p, %p)"`, `"SQLAllocHandle(SQL_HANDLE_DBC, %p)"`, `"SQLDriverConnect()"`, `"SQLAllocHandle(SQL_HANDLE_STMT, %p)"`, `"SQLSetEnvAttr(SQL_ATTR_ODBC_VERSION, %d)"`.

## 5. Algorithms

### 5.1 Connection establishment (exact call order)

```
AchievementDaemon::Initialize (0x1D00):
  path = config->[0x20]                        // ASCII "cert" path
  fopen_s(&fp, path, "rb")                    // 0x1DD5
  n = fread(buf1000, 1, 1000, fp)             // 0x1DF9; failure => error 3 at line 0xbf
  fclose(fp)                                  // 0x1E0B
  MultiByteToWideChar(0 /*decomp: CP_ACP*/, 0, buf, -1 /*see §9*/, wbuf, 0x3ff)  // 0x1F17
  memset(ascii_buf, 0, 0x400)                 // 0x1F2C
  Db::Init(wbuf)                              // 0x1F38

Db::Init (0x1FAC0):
  assert(connStr && !g_dbManager)             // 0x29, 0x2a
  if (!g_henv) DbEnv_Init()                   // 0x1FB70
  g_dbManager = alloc(0x38, "source\\Db.cpp", 0x32)
  InitializeCriticalSection(&mgr->cs)         // +8
  mgr->connectionString = alloc(2*(wcslen(connStr)+1), ..., 0x35)
  wcsncpy(mgr->connectionString, connStr, wcslen(connStr)+1)

DbEnv_Init (0x20000):
  SQLAllocHandle(SQL_HANDLE_ENV=1, SQL_NULL_HANDLE, &g_henv)      // 0x2002F
  if rc not 0/1: LogWrite(0,"source\\Db.cpp",0xcf,"SQLAllocHandle(SQL_HANDLE_ENV)"); return false
  SQLSetEnvAttr(g_henv, SQL_ATTR_ODBC_VERSION=200, (SQLPOINTER)3, 0) // 0x20080
  if rc not 0/1: LogEnvError("SQLSetEnvAttr(SQL_ATTR_ODBC_VERSION, %d)",3); SQLFreeHandle(1,g_henv); return false
  return true

Db::GetTransaction(1) (0x1FC40):
  if dbId<1 || dbId>40 || pool[dbId]==NULL: log Invalid DB ID; return NULL
  EnterCriticalSection(&pool[dbId]->cs)
  tx = pool[dbId]->freeHead; pop (tx->+0x20 = next); LeaveCriticalSection
  if !tx: tx = alloc(0x28) {dbId=1, hdbc=0, stmt=0, flags=0}
  if !DbConnection::EnsureConnected(tx, pool[dbId]->connectionString): ReleaseTransaction(tx); return NULL
  return tx

DbConnection::EnsureConnected (0x203E0):
  if tx->hdbc:
     SQLGetConnectAttrW(hdbc, SQL_ATTR_AUTOCOMMIT=0x4b9, &v=0, 4, NULL)  // 0x2041A
     if rc!=0 || v==1: Close(tx)
  if tx->hdbc != 0: return true
  if !Connect(tx, g_henv, connStr): return false
  if !InitStatement(tx): Close(tx); return false
  return true

DbConnection::Connect (0x20490):
  if !env: LogWrite(0, "source\\Db.cpp", 0x1fc, "DbConnection::connect(%p), Environment is not initialized", 0); return false
  if tx->hdbc == 0:
     rc = SQLAllocHandle(SQL_HANDLE_DBC=2, env, &tx->hdbc)        // 0x204FE
     if rc not 0/1: LogEnvError("SQLAllocHandle(SQL_HANDLE_DBC, %p)", env); return false
     rc = SQLDriverConnectW(tx->hdbc, NULL, connStr, SQL_NTS=-3, NULL, 0, NULL, SQL_DRIVER_NOPROMPT=0) // 0x2054B
     if rc not 0/1: LogDbcError("SQLDriverConnect()"); SQLFreeHandle(2,tx->hdbc); tx->hdbc=0; return false
  return true

DbConnection::InitStatement (0x20630):
  if !tx->hdbc: log line 0x226; return false
  if !tx->stmt:
     rc = SQLAllocHandle(SQL_HANDLE_STMT=3, hdbc, &tx->stmt)      // 0x20675
     if rc not 0/1: LogDbcError("SQLAllocHandle(SQL_HANDLE_STMT, %p)", hdbc); return false
     SQLSetStmtAttrW(tx->stmt, 7 /*SQL_ATTR_CONCURRENCY*/, 0 /*SQL_CONCUR_READ_ONLY*/, 0) // 0x206BC
     SQLSetStmtAttrW(tx->stmt, 0 /*SQL_ATTR_QUERY_TIMEOUT*/, 10, 0)                        // 0x206CF
  return true
```

Because the binary contains **no** `SQLSetConnectAttr` import, autocommit stays at its SQL Server default (1), so `EnsureConnected` closes and reopens the connection at every new `GetTransaction` acquisition. Within one DAO call the same statement/connection is reused for all rows.

### 5.2 Bind/execute/fetch skeleton (applies to all 10 procedures)

```
tx = Db::GetTransaction(1)
SQLSetStmtAttrW(tx->stmt, 0, 0, 0)          // load wrappers only: clear the 10 s timeout (02DD9, 0356B)
tx->Prepare(callString)                     // SQLPrepareW(..., SQL_NTS=-3)
tx->BindParam(1, SQL_PARAM_OUTPUT, &ret, 0, 0, SQL_INTEGER(4), SQL_C_LONG(4), &ind)
tx->BindParam(2, SQL_PARAM_INPUT, &pcDbId, 0, 0, SQL_BIGINT(-5), SQL_C_SBIGINT(-25), &ind)
... further BindParam for data parameters ...
[load only] SQLBindCol(stmt, col, cType, &target, bufferLen, &indicator) x N
if (!tx->Execute()) { log "execute transaction fail"; goto release; }
if (ret != 0)       { log "db error"; goto release; }   // for save wrappers, per row
[load only] while ((rc = tx->Fetch()) == 1) { zero targets; convert; append records }
            if (rc == -1) log "failed to fetch"
[save only] per row: set ret=0, fill bound values, Execute(); on !Execute or ret!=0:
            log, set Pc status (1=insert failed, 2=update failed), swap-erase row from vector
SQLSetStmtAttrW(tx->stmt, 0, 0, 0)          // load wrappers on success
Db::ReleaseTransaction(tx)
return true iff no error was logged
```

`DbTransaction::BindParam` forwards (assembly 0x20190):

```
SQLBindParameter(tx->stmt, idx, ioType, cType, sqlType, colSize, 0, value, bufLen, indicator)
```
where the wrapper's call-site argument order is `(idx, ioType, value, bufLen, colSize, sqlType, cType, indicator)` (stack slots at call: +0x20 bufLen, +0x28 colSize, +0x30 sqlType, +0x38 cType, +0x40 indicator).

`DbTransaction::Fetch` decision table (0x20350):

| SQLFetch rc | returned | log |
|---|---|---|
| 0 SQL_SUCCESS | 1 | no |
| 1 SQL_SUCCESS_WITH_INFO | 1 | `"SQLFetch()"` |
| 100 SQL_NO_DATA (and any other) | 0 | no |
| -1 SQL_ERROR | -1 | `"SQLFetch()"` |

### 5.3 Load wrappers — row handling

* `sub_02D70`: for each row it clears `RegisterId`, `RegisterVersion`, `RegisterValue`; `Fetch()`; builds a lookup key `((uint32_t)job << 16) | registerId` (`CONCAT12(param_5, local_c8[0])` at 0x330...) and calls the data manager's lookup at vtable `+0x70` (data manager global `data_000B77C8`, table slot `+0xe0`). If not found retries with just `registerId`. If no definition → line 0x80 log, skip. If definition's version (`obj+0x18`) differs from DB version → level-1 line 0x8c log, sends `Session_SendFmt(session, "hsqqqhhhqq", 11, ...)` (0x325D60) and uses **version from data, value 0, status 2**. Otherwise appends a 24-byte record (DB value, definition id/version, flags) via `sub_05E50`.
* `sub_034F0`: for each row builds key `((uint32_t)job << 32) | ((uint16_t)step << 16) | achievementId`, retries without job; no definition → line 0x10e log. Converts `SQL_TIMESTAMP_STRUCT` (year,month,day,hour,min,sec) into `tm` (year−0x76c, month−1) and `_mktime64`; appends a 32-byte record via `sub_05F50` into `Pc+0x88`; when bound `TakeStepReward` (`local_100[0]`) > 0 it appends a second kind of record into `Pc+0xa8`.

### 5.4 Save wrappers — return-value handling

For all five batched save wrappers, after every `Execute()`:

* `retValue != 0` → log `db error` with the procedure's int return code (which may be the RAISERROR state), set the item's `+0x14` status to **1** (insert) or **2** (update), swap-erase it from the pending vector, continue with the next item.
* `Execute()` false → log `execute transaction fail` with `db-error-code` (the `SQLGetDiagRecW` native error), same status/erase.

`sub_054E0` uses status byte at `+0x18` of the 32-byte reward record; `sub_051D0` (single delete) returns false on any failure instead of erasing a vector element.

## 6. Constants, enums, result codes, strings

* dbId = **1** hard-coded in all 10 DAO wrappers (`mov ecx,1` before every call to `sub_1FC40`, e.g. 0x2DB2, 0x3544, 0x3DE? in `db_03CD0.txt`). Pool accepts 1..40 (`cmp eax,0x27` at 0x1FC5F).
* ODBC handle types: ENV=1, DBC=2, STMT=3. `SQL_ATTR_ODBC_VERSION=200`, `SQL_OV_ODBC3=3`. `SQL_ATTR_AUTOCOMMIT=0x4b9`. `SQL_NTS=-3`, `SQL_DRIVER_NOPROMPT=0`.
* `SQLSetStmtAttrW`: attribute **7** ← value 0 (interpreted `SQL_ATTR_CONCURRENCY` / `SQL_CONCUR_READ_ONLY`), attribute **0** ← value 10 in `InitStatement` (interpreted `SQL_ATTR_QUERY_TIMEOUT` = 10 s), attribute **0** ← 0 in load wrappers (disables timeout).
* Bind constants: `SQL_PARAM_INPUT=1`, `SQL_PARAM_OUTPUT=4`; `SQL_C_LONG=4`, `SQL_INTEGER=4`, `SQL_C_SBIGINT=-25`, `SQL_BIGINT=-5`, `SQL_C_SSHORT=-15`, `SQL_SMALLINT=5`, `SQL_C_TYPE_TIMESTAMP=93`, `SQL_TYPE_TIMESTAMP=11`, timestamp columnSize=16, bufferLen=19. `SQLFreeStmt`: `SQL_CLOSE=0`, `SQL_UNBIND=2`, `SQL_RESET_PARAMS=3`.
* `SQLGetDiagRecW` stop codes: SQL_NO_DATA=100 (0x64), SQL_INVALID_HANDLE=-1. Diagnostic buffer 0x200 wchar; prefix buffer 0x200 wchar; log at line 0xba.
* `cert` read: mode `"rb"`, 1000 bytes (`0x3e8`), wide buffer capacity `0x3ff`, max 41 db ids, pool struct 0x38, tx 0x28.
* Procedure return codes (from `db\procs\*.sql`): `0` success; `1` failure; `ERROR_STATE()` (the `@ERR_FAILURE=1` passed to `RAISERROR`) for caught user errors; `usp_LogError` returns `-1` on its own catch. The daemon does not distinguish 1 from the error state.
* Log tag strings: application tag baked into every format as `[achievement-db]`; framework file `source\Db.cpp` with no tag.

## 7. Interfaces used from / provided to other subsystems

* **From config**: `cert` path at daemon config object `+0x20` (ASCII path to plain-text ODBC connection string).
* **From event/load subsystem**: `sub_15850` (AchievementEvent.cpp) and its caller `sub_183E0` (ProcessAchievementEvent.cpp) supply pcdbid, job flags and output vectors.
* **To event manager / Pc**: `sub_07C60` consumes dirty-record vectors from manager offsets +0x1a0/+0x1c0/+0x1e0/+0x200/+0x220 and writes failure flags to Pc+0xce/+0xcf/+0xd0; `sub_17D20`/`sub_17EF0` expose single/all deletes to the management channel.
* **To data manager**: register/achievement definition lookup via `(*(code**)(*g_dataManager + 0x70))` (table at `data_000B77C8 + 0xe0` for registers, `+0x80` for completed); packet reply `sub_2A5D0(session, "hsqqqhhhqq", 11, ...)` on version mismatch.
* **Framework used**: memory manager vtable `+0x18` (alloc) and `+0x38` (free), `InitializeCriticalSection`/`EnterCriticalSection`/`LeaveCriticalSection`, `LogWrite` (sub_1CEE0), `RefCnt_Release` (sub_014C0) for the `plVar6` session reference in 02D70 (line 0x217 of `AchievementSessionHandler.cpp`).
* **ODBC imports used**: `SQLAllocHandle`, `SQLSetEnvAttr`, `SQLFreeHandle`, `SQLSetStmtAttrW`, `SQLPrepareW`, `SQLBindParameter`, `SQLExecute`, `SQLFetch`, `SQLBindCol`, `SQLDriverConnectW`, `SQLGetConnectAttrW`, `SQLDisconnect`, `SQLFreeStmt`, `SQLGetDiagRecW`. No `SQLEndTran`, `SQLSetConnectAttr`, `SQLTransact`, or `SQLRowCount` in this binary.

## 8. Differences from the ranking reconstruction

The shared framework is the same as `C:\serverside_re\ranking\RankingDaemon\src\BloodLib\Db.cpp` (similarity: 1FAC0 0.793, 20000 0.829, 203E0 0.776), with these confirmed differences:

* Ranking's `Db.h` documents `Db::CloseAll(unsigned dbId=0)` and `Db::TimestampToTime`/`TimeToTimestamp` helpers. **None exist in this build**: `who.py mod Db.cpp` has 16 functions and no close-all/time helpers; time conversion is inlined into the application DAOs (`tm` + `_mktime64` at 0x3B93 in 034F0, `_localtime64_s` at 0x704C0 in 046F0).
* Ranking's log macro passes a tag + `__FUNCTION__`; this build bakes `source\Db.cpp` / `AchievementDB.cpp` into the literal and uses different line numbers (see §4.3).
* In `Fetch()` the ranking source returns `1/0/-1` for `SQL_SUCCESS / SQL_NO_DATA / SQL_ERROR`. This build returns **1 also for SQL_SUCCESS_WITH_INFO** and **0 for any rc other than 0/1/-1** (assembly 0x20393..0x203C8) — functionally compatible but must be reproduced if binary fidelity matters.
* `SQLSetStmtAttrW(tx->stmt, 7, 0, 0)` (concurrency) is present here; the ranking `Db.cpp` reconstruction only documents `SQL_ATTR_ROW_ARRAY_SIZE`-style usage — verify before porting.
* `DbConnection::EnsureConnected` closes the connection when autocommit is enabled; because this build never calls `SQLSetConnectAttr`, that branch is always taken on a fresh acquisition (ranking may differ).
* Application DAO layer has no ranking counterpart (`who.py rank` reports none for all 10 procedures).

## 9. Open questions / UNVERIFIED

* **UNVERIFIED**: exact `CodePage` argument of `MultiByteToWideChar` in `sub_01D00`. The decompiler reports 0 (CP_ACP); the assembly loads `rcx` from `rbx` which earlier receives the result of an import call (annotated `_time64`) at 0x1DAA. Likewise, whether `cbMultiByte` is the `fread` count or `-1`: decompiler says `len`, assembly at 0x1F08 sets `r9d=-1`. Practically the cert file is ASCII and NUL-terminated by the prior zeroed stack, so both produce the same wide string.
* **UNVERIFIED**: interpretation of the numeric ODBC attributes 7 and 0 in `SQLSetStmtAttrW` (believed `SQL_ATTR_CONCURRENCY=0` and `SQL_ATTR_QUERY_TIMEOUT=10`, respectively); the constants are raw immediates in the binary.
* **UNVERIFIED**: exact field semantics of the 24-byte register record produced by `sub_05E50` beyond the values written at 0x330..0x3D0 of `sub_02D70` (DB value, definition id, definition version, status byte read from `obj+0x23/+0x20`). The 32-byte reward record layout is inferred from Pc.cpp 0x853..0x857.
* **UNVERIFIED**: meaning of the `job` byte passed as `param_5` to 02D70 / `param_2` to 034F0 and `job2` ushort at 01D00; it is used as a high byte/word in the data-manager lookup key only.
* **UNVERIFIED**: whether the `SQL_ATTR_AUTOCOMMIT` value returned by `SQLGetConnectAttrW` can ever be 0 in practice (no setter exists in this binary; SQL Server default is 1).
* **UNVERIFIED**: any runtime interaction with `umsp_*` procedures or `usp_RetrieveCompletedByAchievementId` — no string reference in the exe, but an external tool could call them.
* **UNVERIFIED**: the SQLSTATE/message argument order inside the `"%s: [%d] %s, %s"` log call (Ghidra shows the wchar diagnostic buffer at `rsp+0x470`, SQLSTATE at `rsp+0x48`, native code at `rsp+0x44`; reconstruction should keep the literal arguments: prefix, native error code, message, SQLSTATE — verify against a live log sample if available).
* **UNVERIFIED**: error propagation of `usp_LogError`'s `-1` return and `@ErrorLogID` output; never read by the daemon.
* No credentials are quoted anywhere in this report by design.

## 10. Reconstruction checklist

1. Implement `Db.h` exactly as §3/§5.1: `DbManager` 0x38, `DbTransaction` 0x28, pool of 41 slots, env singleton, critical sections around the free list only.
2. Read the `cert` file in binary mode, at most 1000 bytes, convert with `MultiByteToWideChar`, wipe the ASCII buffer, pass the wide connection string to `Db::Init`.
3. Call ODBC in the exact order: `SQLAllocHandle(ENV)` → `SQLSetEnvAttr(200,3,0)` → per acquisition `SQLAllocHandle(DBC)` → `SQLDriverConnectW(..., -3, NULL,0,NULL,0,SQL_DRIVER_NOPROMPT)` → `SQLAllocHandle(STMT)` → `SQLSetStmtAttrW(7,0,0)` → `SQLSetStmtAttrW(0,10,0)`.
4. `GetTransaction` must ignore all arguments except `dbId`, use dbId 1, pop/push under the critical section, and reset the statement with `SQLFreeStmt(0/2/3)` only when the corresponding flags are set.
5. For each of the 10 procedures: use the exact wide call string from §4.1, bind parameter 1 as `SQL_PARAM_OUTPUT SQL_INTEGER/SQL_C_LONG`, parameters 2..N+1 with the listed SQL/C types, bind result columns with the listed target types/buffer lengths, execute, check the int return for 0, and fetch rows until `Fetch() != 1`.
6. Reproduce the load ordering registers → completed and the version-mismatch packet `Session_SendFmt("hsqqqhhhqq", 11, ...)`.
7. Reproduce the five batched save wrappers and the status values 1 (insert failed) / 2 (update failed) plus swap-erase from the pending vectors; single/all deletes only from management commands.
8. Emit every log line with the literal format, level and line number from §4.3; no tag argument.
9. Do not implement `CloseAll`, `TimestampToTime`, `umsp_*` calls, or daemon-side `usp_LogError` calls — they are absent from this binary.
10. Apply `names_db.json` to the decompiler project for all 29 functions listed in §2.1/§2.2 (plus 0x01D00).
