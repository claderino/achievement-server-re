// Achievement - persistence layer. Original source: AchievementDB.cpp (application DAO) and
// source\Db.cpp (shared ODBC wrapper). All log strings, line numbers and SQL text are verbatim.
#include "AchievementDB.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>           // must precede windows.h (winsock.h clash)
#include <ws2tcpip.h>
#include "../BloodLib/BloodLib.h"
#include <windows.h>
#include <sql.h>
#include <sqlext.h>

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

namespace achievement {

// Integration structs declared by Pc.h for the event manager (mirrored here so this translation
// unit does not include Pc.h). The data manager supplies the definition lookup helpers.
struct RegisterDef;
struct AchievementDef;
#pragma pack(push, 8)
struct RegisterEntry {
    RegisterDef* record;    // +0x00
    int64_t  value;         // +0x08
    uint16_t id;            // +0x10
    uint16_t version;       // +0x12
    uint8_t  dirty;         // +0x14
    uint8_t  clientVisible; // +0x15
    uint8_t  padding16[2];
};
struct CompletedEntry {
    AchievementDef* record; // +0x00
    int64_t  completed;     // +0x08
    uint16_t id;            // +0x10
    uint16_t step;          // +0x12
    uint8_t  dirty;         // +0x14
    uint8_t  padding15[3];
};
struct RewardEntry {
    AchievementDef* record; // +0x00
    uint64_t escrowId;      // +0x08
    uint16_t id;            // +0x10
    uint16_t rewardStep;    // +0x12
    uint32_t netError;      // +0x14
    uint8_t  dirty;         // +0x18
    uint8_t  padding19[7];
};
#pragma pack(pop)
const RegisterDef* DM_FindRegister(uint16_t id, uint8_t job = 0, bool allowJobZero = true);
const AchievementDef* DM_FindAchievement(uint16_t id, uint16_t step, uint8_t job,
                                         bool allowJobZero = true);

// -------------------------------------------------------------------------------------------------
// Logging shim. The framework's LogWrite(level, file, line, fmt, ...) can be substituted here.
// The original file name and source line are passed by every call site.
// -------------------------------------------------------------------------------------------------
void LogLine(int level, const wchar_t* file, int line, const wchar_t* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    blood::LogWriteV(level, file, line, fmt, ap);   // routes into the real BloodLib log
    va_end(ap);
}

namespace {

const wchar_t* const kAppFile = L"AchievementDB.cpp";
const wchar_t* const kDbFile  = L"source\\Db.cpp";

// ---- private copy of source\Db.cpp (0x38-byte manager, 41 ids, 0x28-byte transactions) ---------
struct DbTransaction {
    int         dbId;        // +0x00
    SQLHDBC     hdbc;        // +0x08
    SQLHSTMT    stmt;        // +0x10
    bool        colsBound;   // +0x18
    bool        prepared;    // +0x19
    DbTransaction* next;     // +0x20
};

struct DbManager {
    wchar_t*          connectionString; // +0x00
    CRITICAL_SECTION  cs;               // +0x08
    DbTransaction*    freeHead;         // +0x30
};

DbManager*    g_manager = NULL;         // original data_000B7818
SQLHENV       g_env     = SQL_NULL_HENV;// original data_000B7988
DbManager*    g_pool[41] = { NULL };    // original data_000B7810

bool RcOk(SQLRETURN rc) { return rc == SQL_SUCCESS || rc == SQL_SUCCESS_WITH_INFO; }

void LogDiag(SQLSMALLINT handleType, SQLHANDLE handle, const wchar_t* fmt, va_list ap,
             int line = 0xba) {
    wchar_t prefix[0x200];
    _vsnwprintf_s(prefix, 0x200, _countof(prefix), fmt, ap);
    wchar_t message[0x200];
    wchar_t sqlState[16];
    for (SQLSMALLINT record = 1; ; ++record) {
        SQLSMALLINT textLen = 0;
        SQLRETURN rc = SQLGetDiagRecW(handleType, handle, record, sqlState, NULL, message,
                                      (SQLSMALLINT)_countof(message), &textLen);
        if (rc == SQL_NO_DATA || rc == SQL_INVALID_HANDLE) break;
        if (!RcOk(rc)) break;
        SQLINTEGER native = 0;
        SQLGetDiagFieldW(handleType, handle, record, SQL_DIAG_NATIVE, &native,
                         (SQLSMALLINT)sizeof(native), NULL);
        LogLine(0, kDbFile, line, L"%s: [%d] %s, %s", prefix, (int)native, message, sqlState);
    }
}

void LogEnvError(const wchar_t* fmt, ...) {
    va_list ap; va_start(ap, fmt); LogDiag(SQL_HANDLE_ENV, g_env, fmt, ap); va_end(ap);
}
void LogDbcError(DbTransaction* tx, const wchar_t* fmt, ...) {
    va_list ap; va_start(ap, fmt); LogDiag(SQL_HANDLE_DBC, tx ? tx->hdbc : SQL_NULL_HDBC, fmt, ap); va_end(ap);
}
void LogStmtError(DbTransaction* tx, const wchar_t* fmt, ...) {
    va_list ap; va_start(ap, fmt); LogDiag(SQL_HANDLE_STMT, tx ? tx->stmt : SQL_NULL_HSTMT, fmt, ap); va_end(ap);
}

bool DbEnvInit() {
    SQLRETURN rc = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &g_env);
    if (!RcOk(rc)) {
        LogLine(0, kDbFile, 0xcf, L"SQLAllocHandle(SQL_HANDLE_ENV)");
        return false;
    }
    rc = SQLSetEnvAttr(g_env, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);
    if (!RcOk(rc)) {
        LogEnvError(L"SQLSetEnvAttr(SQL_ATTR_ODBC_VERSION, %d)", SQL_OV_ODBC3);
        SQLFreeHandle(SQL_HANDLE_ENV, g_env);
        g_env = SQL_NULL_HENV;
        return false;
    }
    return true;
}

bool AchievementDB_InitImpl(const wchar_t* connectionString) {
    if (!connectionString || g_manager) return false;
    if (!g_env && !DbEnvInit()) return false;

    DbManager* mgr = new DbManager();
    memset(mgr, 0, sizeof(*mgr));
    InitializeCriticalSection(&mgr->cs);
    size_t chars = wcslen(connectionString) + 1;
    mgr->connectionString = new wchar_t[chars];
    wcsncpy_s(mgr->connectionString, chars, connectionString, chars);
    g_manager = mgr;
    g_pool[1] = mgr;                 // only db id 1 is installed by the application
    return true;
}

void CloseConnection(DbTransaction* tx) {
    if (tx->stmt) {
        SQLFreeStmt(tx->stmt, SQL_CLOSE);
        if (tx->colsBound) SQLFreeStmt(tx->stmt, SQL_UNBIND);
        if (tx->prepared)  SQLFreeStmt(tx->stmt, SQL_RESET_PARAMS);
        SQLFreeHandle(SQL_HANDLE_STMT, tx->stmt);
        tx->stmt = SQL_NULL_HSTMT;
    }
    if (tx->hdbc) {
        SQLDisconnect(tx->hdbc);
        SQLFreeHandle(SQL_HANDLE_DBC, tx->hdbc);
        tx->hdbc = SQL_NULL_HDBC;
    }
}

bool Connect(DbTransaction* tx) {
    if (!g_env) {
        LogLine(0, kDbFile, 0x1fc,
                L"DbConnection::connect(%p), Environment is not initialized", tx);
        return false;
    }
    if (!tx->hdbc) {
        SQLRETURN rc = SQLAllocHandle(SQL_HANDLE_DBC, g_env, &tx->hdbc);
        if (!RcOk(rc)) {
            LogEnvError(L"SQLAllocHandle(SQL_HANDLE_DBC, %p)", (void*)g_env);
            return false;
        }
        rc = SQLDriverConnectW(tx->hdbc, NULL, g_manager->connectionString, SQL_NTS,
                               NULL, 0, NULL, SQL_DRIVER_NOPROMPT);
        if (!RcOk(rc)) {
            LogDbcError(tx, L"SQLDriverConnect()");
            SQLFreeHandle(SQL_HANDLE_DBC, tx->hdbc);
            tx->hdbc = SQL_NULL_HDBC;
            return false;
        }
    }
    return true;
}

bool InitStatement(DbTransaction* tx) {
    if (!tx->hdbc) {
        LogLine(0, kDbFile, 0x226, L"DbConnection::initStatement(), Connection is not initialized");
        return false;
    }
    if (!tx->stmt) {
        SQLRETURN rc = SQLAllocHandle(SQL_HANDLE_STMT, tx->hdbc, &tx->stmt);
        if (!RcOk(rc)) {
            LogDbcError(tx, L"SQLAllocHandle(SQL_HANDLE_STMT, %p)", (void*)tx->hdbc);
            return false;
        }
        // raw immediates from the image: 7 <- 0 (concurrency), 0 <- 10 (query timeout, seconds)
        SQLSetStmtAttrW(tx->stmt, (SQLINTEGER)7, (SQLPOINTER)0, 0);
        SQLSetStmtAttrW(tx->stmt, (SQLINTEGER)0, (SQLPOINTER)10, 0);
    }
    return true;
}

bool EnsureConnected(DbTransaction* tx) {
    if (tx->hdbc) {
        SQLUINTEGER autoCommit = 0;
        SQLRETURN rc = SQLGetConnectAttrW(tx->hdbc, SQL_ATTR_AUTOCOMMIT, &autoCommit,
                                          (SQLINTEGER)sizeof(autoCommit), NULL);
        // no SQLSetConnectAttr exists in the image, so a fresh connection always has autocommit=1
        if (!RcOk(rc) || autoCommit == SQL_AUTOCOMMIT_ON) CloseConnection(tx);
    }
    if (tx->hdbc) return true;
    if (!Connect(tx)) return false;
    if (!InitStatement(tx)) { CloseConnection(tx); return false; }
    return true;
}

void ReleaseTransaction(DbTransaction* tx) {
    if (!tx) return;
    DbManager* mgr = g_pool[tx->dbId >= 1 && tx->dbId <= 40 ? tx->dbId : 1];
    if (mgr) EnterCriticalSection(&mgr->cs);
    SQLFreeStmt(tx->stmt, SQL_CLOSE);
    if (tx->colsBound) { SQLFreeStmt(tx->stmt, SQL_UNBIND); tx->colsBound = false; }
    if (tx->prepared)  { SQLFreeStmt(tx->stmt, SQL_RESET_PARAMS); tx->prepared = false; }
    if (mgr) {
        tx->next = mgr->freeHead;
        mgr->freeHead = tx;
        LeaveCriticalSection(&mgr->cs);
    } else {
        delete tx;
    }
}

DbTransaction* GetTransaction(int dbId) {
    if (dbId < 1 || dbId > 40 || !g_pool[dbId]) {
        LogLine(0, kDbFile, 0x55, L"Invalid DB ID, %d, %p", dbId, (void*)g_pool[dbId]);
        return NULL;
    }
    DbManager* mgr = g_pool[dbId];
    EnterCriticalSection(&mgr->cs);
    DbTransaction* tx = mgr->freeHead;
    if (tx) mgr->freeHead = tx->next;
    LeaveCriticalSection(&mgr->cs);
    if (!tx) {
        tx = new DbTransaction();
        memset(tx, 0, sizeof(*tx));
        tx->dbId = 1;
    }
    if (!EnsureConnected(tx)) { ReleaseTransaction(tx); return NULL; }
    return tx;
}

bool Prepare(DbTransaction* tx, const wchar_t* sql) {
    if (!tx || !tx->stmt) {
        LogLine(0, kDbFile, 0x147, L"DbTransaction::Prepare(), Not initialized");
        return false;
    }
    if (tx->prepared) {
        LogLine(0, kDbFile, 0x14b, L"DbTransaction::Prepare(), Already called");
        return false;
    }
    SQLRETURN rc = SQLPrepareW(tx->stmt, (SQLWCHAR*)sql, SQL_NTS);
    if (!RcOk(rc)) { LogStmtError(tx, L"SQLPrepare(%s)", sql); return false; }
    tx->prepared = true;
    return true;
}

bool BindParam(DbTransaction* tx, SQLUSMALLINT idx, SQLSMALLINT ioType, void* value,
               SQLLEN bufLen, SQLULEN colSize, SQLSMALLINT sqlType, SQLSMALLINT cType,
               SQLLEN* indicator) {
    if (!tx || !tx->stmt) {
        LogLine(0, kDbFile, 0x175, L"DbTransaction::BindParam(), Not initialized");
        return false;
    }
    if (!tx->prepared) {
        LogLine(0, kDbFile, 0x179, L"DbTransaction::BindParam(), Not prepared");
        return false;
    }
    SQLRETURN rc = SQLBindParameter(tx->stmt, idx, ioType, cType, sqlType, colSize, 0,
                                   (SQLPOINTER)value, bufLen, indicator);
    if (!RcOk(rc)) {
        LogStmtError(tx, L"SQLBindParameter(%d, %d, %d, %d, %d, %d, %p, %d, %p)",
                     (int)idx, (int)ioType, (int)cType, (int)sqlType, (int)colSize, 0,
                     value, (int)bufLen, (void*)indicator);
        return false;
    }
    return true;
}

bool BindCol(DbTransaction* tx, SQLUSMALLINT col, SQLSMALLINT cType, void* buffer,
             SQLLEN bufLen, SQLLEN* indicator) {
    if (!tx || !tx->stmt) {
        LogLine(0, kDbFile, 0x11e, L"DbTransaction::BindCol(), Not initialized");
        return false;
    }
    SQLRETURN rc = SQLBindCol(tx->stmt, col, cType, (SQLPOINTER)buffer, bufLen, indicator);
    if (!RcOk(rc)) {
        LogStmtError(tx, L"SQLBindCol(%d, %d, %d, %p, %p)",
                     (int)col, (int)cType, (int)bufLen, buffer, (void*)indicator);
        return false;
    }
    tx->colsBound = true;
    return true;
}

bool Execute(DbTransaction* tx) {
    if (!tx || !tx->stmt) {
        LogLine(0, kDbFile, 0x19f, L"DbTransaction::Execute(), Not initialized");
        return false;
    }
    SQLRETURN rc = SQLExecute(tx->stmt);
    if (!RcOk(rc)) { LogStmtError(tx, L"SQLExecute()"); return false; }
    return true;
}

int Fetch(DbTransaction* tx) {
    if (!tx || !tx->stmt) {
        LogLine(0, kDbFile, 0x1b1, L"DbTransaction::Fetch(), Not initialized");
        return -1;
    }
    SQLRETURN rc = SQLFetch(tx->stmt);
    if (rc == SQL_SUCCESS) return 1;
    if (rc == SQL_SUCCESS_WITH_INFO) { LogStmtError(tx, L"SQLFetch()"); return 1; }
    if (rc == SQL_ERROR) { LogStmtError(tx, L"SQLFetch()"); return -1; }
    return 0;
}

// ---- common parameter specification ----------------------------------------------------------
struct Param {
    SQLUSMALLINT index;
    SQLSMALLINT  ioType;
    void*        value;
    SQLLEN       bufLen;
    SQLULEN      colSize;
    SQLSMALLINT  sqlType;
    SQLSMALLINT  cType;
    SQLLEN       indicator;
    int          line;
    const wchar_t* fmt;      // exact log format for a failed bind
    bool         withPcId;
};

#define PARAM(idx, io, val, len, size, sqltype, ctype, line, fmt, withPc) \
    { (SQLUSMALLINT)(idx), (SQLSMALLINT)(io), (void*)(val), (SQLLEN)(len), (SQLULEN)(size), \
      (SQLSMALLINT)(sqltype), (SQLSMALLINT)(ctype), 0, (line), (fmt), (withPc) }

const wchar_t* const kBindRet  = L"[achievement-db], bind failed(retValue), query:%s, db-error-code:%d, pcdbid:0x%I64x";
const wchar_t* const kBindPc   = L"[achievement-db], bind failed(pcdbid), query:%s, db-error-code:%d, pcdbid:0x%I64x";
const wchar_t* const kBindId   = L"[achievement-db], bind failed(register-id), query:%s, db-error-code:%d";
const wchar_t* const kBindVer  = L"[achievement-db], bind failed(register-version), query:%s, db-error-code:%d";
const wchar_t* const kBindVal  = L"[achievement-db], bind failed(register-value), query:%s, db-error-code:%d";
const wchar_t* const kBindAid  = L"[achievement-db], bind failed(achievement-id), query:%s, db-error-code:%d";
const wchar_t* const kBindStep = L"[achievement-db], bind failed(achievement-step), query:%s, db-error-code:%d";
const wchar_t* const kBindTime = L"[achievement-db], bind failed(completed-data), query:%s, db-error-code:%d";
const wchar_t* const kBindRew  = L"[achievement-db], bind failed(achievement-reward-step), query:%s, db-error-code:%d";

bool PrepareAndBind(DbTransaction* tx, const wchar_t* sql, uint64_t pcId, int prepareLine,
                    const wchar_t* prepareFmt, Param* params, int count) {
    if (!Prepare(tx, sql)) {
        LogLine(0, kAppFile, prepareLine, prepareFmt, sql, (unsigned long long)pcId);
        return false;
    }
    for (int i = 0; i < count; ++i) {
        Param& p = params[i];
        if (!BindParam(tx, p.index, p.ioType, p.value, p.bufLen, p.colSize,
                       p.sqlType, p.cType, &p.indicator)) {
            if (p.withPcId)
                LogLine(0, kAppFile, p.line, p.fmt, sql, 0, (unsigned long long)pcId);
            else
                LogLine(0, kAppFile, p.line, p.fmt, sql, 0);
            return false;
        }
    }
    return true;
}

const wchar_t* const kNoTx = L"[achievement-db], get transaction failed, query:%s, pcdbid:0x%I64x";
const wchar_t* const kPrep = L"[achievement-db], failed to prepare sql, query:%s, pcdbid:0x%I64x";
const wchar_t* const kExecFail = L"[achievement-db], execute transaction fail, query:%s, db-error-code:%d, pcdbid:0x%I64x";
const wchar_t* const kDbError = L"[achievement-db], db error, query:%s, db-error-code:%d, pcdbid:0x%I64x";
const wchar_t* const kFetchFail = L"[achievement-db], failed to fetch, query:%s, pcdbid:0x%I64x";

void ClearTimeout(DbTransaction* tx) { SQLSetStmtAttrW(tx->stmt, (SQLINTEGER)0, (SQLPOINTER)0, 0); }

DbTimestamp TimeToTimestamp(time_t t) {
    DbTimestamp ts;
    memset(&ts, 0, sizeof(ts));
    struct tm local;
    memset(&local, 0, sizeof(local));
    _localtime64_s(&local, &t);
    ts.year = (int16_t)(local.tm_year + 1900);
    ts.month = (uint16_t)(local.tm_mon + 1);
    ts.day = (uint16_t)local.tm_mday;
    ts.hour = (uint16_t)local.tm_hour;
    ts.minute = (uint16_t)local.tm_min;
    ts.second = (uint16_t)local.tm_sec;
    return ts;
}

time_t TimestampToTime(const DbTimestamp& ts) {
    struct tm t;
    memset(&t, 0, sizeof(t));
    t.tm_year = ts.year - 1900;
    t.tm_mon  = (int)ts.month - 1;
    t.tm_mday = ts.day;
    t.tm_hour = ts.hour;
    t.tm_min  = ts.minute;
    t.tm_sec  = ts.second;
    return _mktime64(&t);
}

} // anonymous namespace

// =================================================================================================
// usp_LoadRegisters  (original sub_02D70, call string RVA 0x75350)
// =================================================================================================
bool AchievementDB_LoadRegisters(uint64_t pcDbId, uint8_t job, uint16_t job2,
                                 std::vector<RegRecord>& out) {
    (void)job2;
    static const wchar_t* kSql = L"{? = CALL dbo.usp_LoadRegisters(?)}";
    DbTransaction* tx = GetTransaction(kAchievementDbId);
    if (!tx) { LogLine(0, kAppFile, 0x1c, kNoTx, kSql, (unsigned long long)pcDbId); return false; }
    ClearTimeout(tx);

    SQLINTEGER ret = 0;
    int64_t pcIdValue = (int64_t)pcDbId;
    SQLSMALLINT regId = 0, regVersion = 0;
    int64_t regValue = 0;
    Param params[] = {
        PARAM(1, SQL_PARAM_OUTPUT, &ret, 0, 0, SQL_INTEGER, SQL_C_LONG, 0x34, kBindRet, true),
        PARAM(2, SQL_PARAM_INPUT,  &pcIdValue, 0, 0, SQL_BIGINT, SQL_C_SBIGINT, 0x39, kBindPc, true),
    };
    if (!PrepareAndBind(tx, kSql, pcDbId, 0x22, kPrep, params, 2)) {
        ReleaseTransaction(tx); return false;
    }
    if (!BindCol(tx, 1, SQL_C_SSHORT, &regId, 0, NULL) ||
        !BindCol(tx, 2, SQL_C_SSHORT, &regVersion, 0, NULL) ||
        !BindCol(tx, 3, SQL_C_SBIGINT, &regValue, 0, NULL)) {
        ReleaseTransaction(tx); return false;
    }
    if (!Execute(tx)) {
        LogLine(0, kAppFile, 0x4f, kExecFail, kSql, 0, (unsigned long long)pcDbId);
        ReleaseTransaction(tx); return false;
    }
    if (ret != 0) {
        LogLine(0, kAppFile, 0x54, kDbError, kSql, (int)ret, (unsigned long long)pcDbId);
        ReleaseTransaction(tx); return false;
    }

    int rc = 0;
    while (true) {
        regId = 0; regVersion = 0; regValue = 0;
        rc = Fetch(tx);
        if (rc != 1) break;
        uint32_t key = ((uint32_t)job << 16) | (uint16_t)regId;
        (void)key; // resolved against the data manager by the event-side load caller
        RegRecord rec;
        memset(&rec, 0, sizeof(rec));
        rec.pcId = (int64_t)pcDbId;
        rec.value = regValue;
        rec.id = regId;
        rec.version = regVersion;
        rec.flags = 0;
        out.push_back(rec);
    }
    if (rc == -1) LogLine(0, kAppFile, 0x6c, kFetchFail, kSql, (unsigned long long)pcDbId);
    ClearTimeout(tx);
    ReleaseTransaction(tx);
    return true;
}

// =================================================================================================
// usp_LoadCompleted  (original sub_034F0, call string RVA 0x75300)
// =================================================================================================
bool AchievementDB_LoadCompleted(uint64_t pcDbId, uint8_t job,
                                 std::vector<CompletedRecord>& completed,
                                 std::vector<CompletedRecord>& rewards) {
    (void)job;
    static const wchar_t* kSql = L"{? = CALL dbo.usp_LoadCompleted(?)}";
    DbTransaction* tx = GetTransaction(kAchievementDbId);
    if (!tx) { LogLine(0, kAppFile, 0xa6, kNoTx, kSql, (unsigned long long)pcDbId); return false; }
    ClearTimeout(tx);

    SQLINTEGER ret = 0;
    int64_t pcIdValue = (int64_t)pcDbId;
    SQLSMALLINT achievementId = 0, step = 0, takeStepReward = 0;
    DbTimestamp stamp; memset(&stamp, 0, sizeof(stamp));
    Param params[] = {
        PARAM(1, SQL_PARAM_OUTPUT, &ret, 0, 0, SQL_INTEGER, SQL_C_LONG, 0xa6 + 6, kBindRet, true),
        PARAM(2, SQL_PARAM_INPUT,  &pcIdValue, 0, 0, SQL_BIGINT, SQL_C_SBIGINT, 0xac, kBindPc, true),
    };
    if (!PrepareAndBind(tx, kSql, pcDbId, 0xac, kPrep, params, 2)) {
        ReleaseTransaction(tx); return false;
    }
    if (!BindCol(tx, 1, SQL_C_SSHORT, &achievementId, 0, NULL) ||
        !BindCol(tx, 2, SQL_C_SSHORT, &step, 0, NULL) ||
        !BindCol(tx, 3, SQL_C_TYPE_TIMESTAMP, &stamp, 0x10, NULL) ||
        !BindCol(tx, 4, SQL_C_SSHORT, &takeStepReward, 2, NULL)) {
        ReleaseTransaction(tx); return false;
    }
    if (!Execute(tx)) {
        LogLine(0, kAppFile, 0xe1, kExecFail, kSql, 0, (unsigned long long)pcDbId);
        ReleaseTransaction(tx); return false;
    }
    if (ret != 0) {
        LogLine(0, kAppFile, 0xe6, kDbError, kSql, (int)ret, (unsigned long long)pcDbId);
        ReleaseTransaction(tx); return false;
    }

    int rc = 0;
    while ((rc = Fetch(tx)) == 1) {
        time_t when = TimestampToTime(stamp);
        CompletedRecord rec;
        memset(&rec, 0, sizeof(rec));
        rec.achievement = NULL;
        rec.completed = (int64_t)when;
        rec.key = ((uint32_t)(uint16_t)step << 16) | (uint16_t)achievementId;
        rec.flags = 0;
        rec.reward = 0;
        completed.push_back(rec);
        if (takeStepReward > 0) {
            CompletedRecord reward = rec;
            reward.reward = takeStepReward;
            rewards.push_back(reward);
        }
    }
    if (rc == -1) LogLine(0, kAppFile, 0xfc, kFetchFail, kSql, (unsigned long long)pcDbId);
    ClearTimeout(tx);
    ReleaseTransaction(tx);
    return true;
}

// ---- one-parameter-per-row helpers for the save wrappers --------------------------------------
static bool BeginSave(DbTransaction*& tx, const wchar_t* sql, uint64_t pcId, int getTxLine,
                      int prepareLine, SQLINTEGER& ret, int64_t& pcIdValue,
                      SQLSMALLINT& a, SQLSMALLINT& b, int64_t& c, int lineRet, int linePc,
                      int lineA, int lineB, int lineC,
                      const wchar_t* fmtA, const wchar_t* fmtB, const wchar_t* fmtC) {
    tx = GetTransaction(kAchievementDbId);
    if (!tx) { LogLine(0, kAppFile, getTxLine, kNoTx, sql, (unsigned long long)pcId); return false; }
    Param p[] = {
        PARAM(1, SQL_PARAM_OUTPUT, &ret, 0, 0, SQL_INTEGER, SQL_C_LONG, lineRet, kBindRet, true),
        PARAM(2, SQL_PARAM_INPUT,  &pcIdValue, 0, 0, SQL_BIGINT, SQL_C_SBIGINT, linePc, kBindPc, true),
        PARAM(3, SQL_PARAM_INPUT,  &a, 0, 0, SQL_SMALLINT, SQL_C_SSHORT, lineA, fmtA, false),
        PARAM(4, SQL_PARAM_INPUT,  &b, 0, 0, SQL_SMALLINT, SQL_C_SSHORT, lineB, fmtB, false),
        PARAM(5, SQL_PARAM_INPUT,  &c, 0, 0, SQL_BIGINT, SQL_C_SBIGINT, lineC, fmtC, false),
    };
    return PrepareAndBind(tx, sql, pcId, prepareLine, kPrep, p, 5);
}

// =================================================================================================
// usp_InsertRegister / usp_UpdateRegister  (sub_03CD0 / sub_041F0)
// =================================================================================================
static bool SaveRegisters(uint64_t pcDbId, const std::vector<RegisterRow>& rows,
                          const wchar_t* sql, int getTxLine, int prepareLine,
                          const int* bindLines, int execLine, int dbErrLine) {
    if (rows.empty()) return true;
    DbTransaction* tx = NULL;
    SQLINTEGER ret = 0; int64_t pcIdValue = (int64_t)pcDbId;
    SQLSMALLINT id = 0, version = 0;
    int64_t value = 0;
    if (!BeginSave(tx, sql, pcDbId, getTxLine, prepareLine, ret, pcIdValue, id, version, value,
                   bindLines[0], bindLines[1], bindLines[2], bindLines[3], bindLines[4],
                   kBindId, kBindVer, kBindVal)) {
        if (tx) ReleaseTransaction(tx);
        return false;
    }
    bool ok = true;
    for (size_t i = 0; i < rows.size(); ++i) {
        ret = 0;
        id = (SQLSMALLINT)rows[i].id;
        version = (SQLSMALLINT)rows[i].version;
        value = (SQLINTEGER)rows[i].value;
        if (!Execute(tx)) {
            LogLine(0, kAppFile, execLine,
                    L"[achievement-db], execute transaction fail, query:%s, db-error-code:%d, pcdbid:0x%I64x, register-id:%d, register-version:%d, register-value:%I64d",
                    sql, 0, (unsigned long long)pcDbId, (int)id, (int)version, (int64_t)value);
            ok = false; continue;
        }
        if (ret != 0) {
            LogLine(0, kAppFile, dbErrLine,
                    L"[achievement-db], db error, query:%s, db-error-code:%d, pcdbid:0x%I64x, register-id:%d, register-version:%d, register-value:%I64d",
                    sql, (int)ret, (unsigned long long)pcDbId, (int)id, (int)version, (int64_t)value);
            ok = false; continue;
        }
    }
    ReleaseTransaction(tx);
    return ok;
}

bool AchievementDB_InsertRegisters(uint64_t pcDbId, const std::vector<RegisterRow>& rows) {
    static const wchar_t* kSql = L"{? = CALL dbo.usp_InsertRegister(?,?,?,?)}";
    const int lines[5] = { 0x179, 0x17e, 0x183, 0x188, 0x18d };
    return SaveRegisters(pcDbId, rows, kSql, 0x162, 0x169, lines, 0x1ad, 0x1b2);
}

bool AchievementDB_UpdateRegisters(uint64_t pcDbId, const std::vector<RegisterRow>& rows) {
    static const wchar_t* kSql = L"{? = CALL dbo.usp_UpdateRegister(?,?,?,?)}";
    const int lines[5] = { 0x1f2, 0x1f7, 0x1fc, 0x201, 0x206 };
    return SaveRegisters(pcDbId, rows, kSql, 0x1da, 0x1e2, lines, 0x226, 0x22b);
}

// =================================================================================================
// usp_InsertCompleted / usp_UpdateCompleted  (sub_046F0 / sub_04C60)
// =================================================================================================
static bool SaveCompleted(uint64_t pcDbId, const std::vector<CompletedRow>& rows,
                          const wchar_t* sql, int getTxLine, int prepareLine,
                          const int* bindLines, int execLine, int dbErrLine) {
    if (rows.empty()) return true;
    DbTransaction* tx = NULL;
    SQLINTEGER ret = 0; int64_t pcIdValue = (int64_t)pcDbId;
    SQLSMALLINT id = 0, step = 0;
    DbTimestamp stamp; memset(&stamp, 0, sizeof(stamp));
    Param p[] = {
        PARAM(1, SQL_PARAM_OUTPUT, &ret, 0, 0, SQL_INTEGER, SQL_C_LONG, bindLines[0], kBindRet, true),
        PARAM(2, SQL_PARAM_INPUT,  &pcIdValue, 0, 0, SQL_BIGINT, SQL_C_SBIGINT, bindLines[1], kBindPc, true),
        PARAM(3, SQL_PARAM_INPUT,  &id, 0, 0, SQL_SMALLINT, SQL_C_SSHORT, bindLines[2], kBindAid, false),
        PARAM(4, SQL_PARAM_INPUT,  &step, 0, 0, SQL_SMALLINT, SQL_C_SSHORT, bindLines[3], kBindStep, false),
        PARAM(5, SQL_PARAM_INPUT,  &stamp, 0x13, 0x10, SQL_TYPE_TIMESTAMP, SQL_C_TYPE_TIMESTAMP,
              bindLines[4], kBindTime, false),
    };
    tx = GetTransaction(kAchievementDbId);
    if (!tx) { LogLine(0, kAppFile, getTxLine, kNoTx, sql, (unsigned long long)pcDbId); return false; }
    if (!PrepareAndBind(tx, sql, pcDbId, prepareLine, kPrep, p, 5)) {
        ReleaseTransaction(tx); return false;
    }
    bool ok = true;
    for (size_t i = 0; i < rows.size(); ++i) {
        ret = 0;
        id = (SQLSMALLINT)rows[i].achievementId;
        step = (SQLSMALLINT)rows[i].step;
        stamp = TimeToTimestamp((time_t)rows[i].completed);
        if (!Execute(tx)) {
            LogLine(0, kAppFile, execLine,
                    L"[achievement-db], execute transaction fail, query:%s, db-error-code:%d, pcdbid:0x%I64x, register-id:%d, register-version:%d, register-value:%I64d",
                    sql, 0, (unsigned long long)pcDbId, (int)id, (int)step, (int64_t)rows[i].completed);
            ok = false; continue;
        }
        if (ret != 0) {
            LogLine(0, kAppFile, dbErrLine,
                    L"[achievement-db], db error, query:%s, db-error-code:%d, pcdbid:0x%I64x, register-id:%d, register-version:%d, register-value:%I64d",
                    sql, (int)ret, (unsigned long long)pcDbId, (int)id, (int)step, (int64_t)rows[i].completed);
            ok = false; continue;
        }
    }
    ReleaseTransaction(tx);
    return ok;
}

bool AchievementDB_InsertCompleted(uint64_t pcDbId, const std::vector<CompletedRow>& rows) {
    static const wchar_t* kSql = L"{? = CALL dbo.usp_InsertCompleted(?,?,?,?)}";
    const int lines[5] = { 0x26d, 0x272, 0x277, 0x27c, 0x281 };
    return SaveCompleted(pcDbId, rows, kSql, 0x253, 0x25b, lines, 0x2a3, 0x2a8);
}

bool AchievementDB_UpdateCompleted(uint64_t pcDbId, const std::vector<CompletedRow>& rows) {
    static const wchar_t* kSql = L"{? = CALL dbo.usp_UpdateCompleted(?,?,?,?)}";
    const int lines[5] = { 0x2ea, 0x2ef, 0x2f4, 0x2f9, 0x2fe };
    return SaveCompleted(pcDbId, rows, kSql, 0x2d0, 0x2d8, lines, 0x320, 0x325);
}

// =================================================================================================
// usp_UpdateTakeStepReward  (sub_054E0, call string RVA 0x750D0)
// =================================================================================================
bool AchievementDB_UpdateTakeStepReward(uint64_t pcDbId, uint16_t achievementId,
                                        int16_t rewardStep, int* failedStatus) {
    static const wchar_t* kSql = L"{? = CALL dbo.usp_UpdateTakeStepReward(?,?,?)}";
    DbTransaction* tx = GetTransaction(kAchievementDbId);
    if (!tx) { LogLine(0, kAppFile, 0x380, kNoTx, kSql, (unsigned long long)pcDbId); return false; }
    SQLINTEGER ret = 0; int64_t pcIdValue = (int64_t)pcDbId;
    SQLSMALLINT id = (SQLSMALLINT)achievementId, step = (SQLSMALLINT)rewardStep;
    Param p[] = {
        PARAM(1, SQL_PARAM_OUTPUT, &ret, 0, 0, SQL_INTEGER, SQL_C_LONG, 0x399, kBindRet, true),
        PARAM(2, SQL_PARAM_INPUT,  &pcIdValue, 0, 0, SQL_BIGINT, SQL_C_SBIGINT, 0x39e, kBindPc, true),
        PARAM(3, SQL_PARAM_INPUT,  &id, 0, 0, SQL_SMALLINT, SQL_C_SSHORT, 0x3a3, kBindAid, false),
        PARAM(4, SQL_PARAM_INPUT,  &step, 0, 0, SQL_SMALLINT, SQL_C_SSHORT, 0x3a8, kBindStep, false),
    };
    if (!PrepareAndBind(tx, kSql, pcDbId, 0x38a, kPrep, p, 4)) {
        ReleaseTransaction(tx); return false;
    }
    ret = 0;
    bool ok = true;
    if (!Execute(tx)) {
        LogLine(0, kAppFile, 0x3bf,
                L"[achievement-db], execute transaction fail, query:%s, db-error-code:%d, pcdbid:0x%I64x, achievement-id:%d, reward-step:%d",
                kSql, 0, (unsigned long long)pcDbId, (int)id, (int)step);
        ok = false;
    } else if (ret != 0) {
        LogLine(0, kAppFile, 0x3c4,
                L"[achievement-db], db error, query:%s, db-error-code:%d, pcdbid:0x%I64x, achievement-id:%d, reward-step:%d",
                kSql, (int)ret, (unsigned long long)pcDbId, (int)id, (int)step);
        ok = false;
    }
    if (!ok && failedStatus) *failedStatus = 2;
    ReleaseTransaction(tx);
    return ok;
}

// =================================================================================================
// usp_DeleteCompleted  (sub_051D0, call string RVA 0x75130)
// =================================================================================================
bool AchievementDB_DeleteCompleted(uint64_t pcDbId, uint16_t achievementId) {
    static const wchar_t* kSql = L"{? = CALL dbo.usp_DeleteCompleted(?,?)}";
    DbTransaction* tx = GetTransaction(kAchievementDbId);
    if (!tx) {
        LogLine(0, kAppFile, 0x349,
                L"[achievement-db], get transaction failed, query:%s, pcdbid:0x%I64x, achievement-id:%d",
                kSql, (unsigned long long)pcDbId, (int)achievementId);
        return false;
    }
    SQLINTEGER ret = 0; int64_t pcIdValue = (int64_t)pcDbId;
    SQLSMALLINT id = (SQLSMALLINT)achievementId;
    Param p[] = {
        PARAM(1, SQL_PARAM_OUTPUT, &ret, 0, 0, SQL_INTEGER, SQL_C_LONG, 0x35a, kBindRet, true),
        PARAM(2, SQL_PARAM_INPUT,  &pcIdValue, 0, 0, SQL_BIGINT, SQL_C_SBIGINT, 0x35f, kBindPc, true),
        PARAM(3, SQL_PARAM_INPUT,  &id, 0, 0, SQL_SMALLINT, SQL_C_SSHORT, 0x364, kBindAid, false),
    };
    if (!PrepareAndBind(tx, kSql, pcDbId, 0x34f, kPrep, p, 3)) {
        ReleaseTransaction(tx); return false;
    }
    ret = 0;
    bool ok = true;
    if (!Execute(tx)) {
        LogLine(0, kAppFile, 0x369, kExecFail, kSql, 0, (unsigned long long)pcDbId);
        ok = false;
    } else if (ret != 0) {
        LogLine(0, kAppFile, 0x36e, kDbError, kSql, (int)ret, (unsigned long long)pcDbId);
        ok = false;
    }
    ReleaseTransaction(tx);
    return ok;
}

// =================================================================================================
// usp_DeleteRegisterAll / usp_DeleteCompletedAll  (sub_05930 / sub_05BC0)
// =================================================================================================
static bool DeleteAll(uint64_t pcDbId, const wchar_t* sql, int getTxLine, int prepareLine,
                      int bindRetLine, int bindPcLine, int execLine, int dbErrLine) {
    DbTransaction* tx = GetTransaction(kAchievementDbId);
    if (!tx) { LogLine(0, kAppFile, getTxLine, kNoTx, sql, (unsigned long long)pcDbId); return false; }
    SQLINTEGER ret = 0; int64_t pcIdValue = (int64_t)pcDbId;
    Param p[] = {
        PARAM(1, SQL_PARAM_OUTPUT, &ret, 0, 0, SQL_INTEGER, SQL_C_LONG, bindRetLine, kBindRet, true),
        PARAM(2, SQL_PARAM_INPUT,  &pcIdValue, 0, 0, SQL_BIGINT, SQL_C_SBIGINT, bindPcLine, kBindPc, true),
    };
    if (!PrepareAndBind(tx, sql, pcDbId, prepareLine, kPrep, p, 2)) {
        ReleaseTransaction(tx); return false;
    }
    ret = 0;
    bool ok = true;
    if (!Execute(tx)) {
        LogLine(0, kAppFile, execLine, kExecFail, sql, 0, (unsigned long long)pcDbId);
        ok = false;
    } else if (ret != 0) {
        LogLine(0, kAppFile, dbErrLine, kDbError, sql, (int)ret, (unsigned long long)pcDbId);
        ok = false;
    }
    ReleaseTransaction(tx);
    return ok;
}

bool AchievementDB_DeleteRegisterAll(uint64_t pcDbId) {
    static const wchar_t* kSql = L"{? = CALL dbo.usp_DeleteRegisterAll(?)}";
    return DeleteAll(pcDbId, kSql, 0x3e8, 0x3ee, 0x3f9, 0x3fe, 0x403, 0x408);
}

bool AchievementDB_DeleteCompletedAll(uint64_t pcDbId) {
    static const wchar_t* kSql = L"{? = CALL dbo.usp_DeleteCompletedAll(?)}";
    return DeleteAll(pcDbId, kSql, 0x416, 0x41c, 0x427, 0x42c, 0x431, 0x436);
}

bool AchievementDB_Init(const wchar_t* connectionString) {
    return AchievementDB_InitImpl(connectionString);
}

// =================================================================================================
// Overloads used by Pc.cpp / AchievementEventManager.cpp (their declarations are in Pc.h).
// =================================================================================================
bool AchievementDB_LoadRegisters(int64_t tid, int64_t pcdbid, int64_t pcid,
                                 const wchar_t* name, uint8_t job, int16_t clusterId,
                                 std::vector<RegisterEntry>* output) {
    (void)tid; (void)pcid; (void)name; (void)clusterId;
    if (!output) return false;
    std::vector<RegRecord> records;
    if (!AchievementDB_LoadRegisters((uint64_t)pcdbid, job, (uint16_t)clusterId, records))
        return false;
    for (size_t i = 0; i < records.size(); ++i) {
        RegisterEntry entry;
        memset(&entry, 0, sizeof(entry));
        entry.record = const_cast<RegisterDef*>(DM_FindRegister((uint16_t)records[i].id, job));
        entry.value = records[i].value;
        entry.id = (uint16_t)records[i].id;
        entry.version = (uint16_t)records[i].version;
        entry.dirty = records[i].flags == 2 ? 2 : 0;
        entry.clientVisible = entry.record ? 1 : 0;
        output->push_back(entry);
    }
    return true;
}

bool AchievementDB_LoadCompleted(int64_t pcdbid, uint8_t job,
                                 std::vector<CompletedEntry>* completed,
                                 std::vector<RewardEntry>* rewards) {
    if (!completed) return false;
    std::vector<CompletedRecord> done, rewardRows;
    if (!AchievementDB_LoadCompleted((uint64_t)pcdbid, job, done, rewardRows)) return false;
    for (size_t i = 0; i < done.size(); ++i) {
        CompletedEntry entry;
        memset(&entry, 0, sizeof(entry));
        uint16_t id = (uint16_t)(done[i].key & 0xFFFF);
        uint16_t step = (uint16_t)((done[i].key >> 16) & 0xFFFF);
        entry.record = const_cast<AchievementDef*>(DM_FindAchievement(id, step, job, true));
        entry.completed = done[i].completed;
        entry.id = id;
        entry.step = step;
        entry.dirty = 0;
        completed->push_back(entry);
    }
    if (rewards) {
        for (size_t i = 0; i < rewardRows.size(); ++i) {
            RewardEntry entry;
            memset(&entry, 0, sizeof(entry));
            uint16_t id = (uint16_t)(rewardRows[i].key & 0xFFFF);
            uint16_t step = (uint16_t)((rewardRows[i].key >> 16) & 0xFFFF);
            entry.record = const_cast<AchievementDef*>(DM_FindAchievement(id, step, job, true));
            entry.id = id;
            entry.rewardStep = (uint16_t)rewardRows[i].reward;
            entry.dirty = 0;
            rewards->push_back(entry);
        }
    }
    return true;
}

static std::vector<RegisterRow> ToRegisterRows(const std::vector<RegisterEntry*>& rows) {
    std::vector<RegisterRow> out;
    out.reserve(rows.size());
    for (size_t i = 0; i < rows.size(); ++i) {
        if (!rows[i]) continue;
        RegisterRow row;
        row.pcId = 0;     // the caller's vector is keyed by the PcId passed to the wrapper
        row.id = rows[i]->id;
        row.version = rows[i]->version;
        row.value = rows[i]->value;
        out.push_back(row);
    }
    return out;
}

bool AchievementDB_InsertRegisters(int64_t pcdbid, const std::vector<RegisterEntry*>& rows) {
    return AchievementDB_InsertRegisters((uint64_t)pcdbid, ToRegisterRows(rows));
}
bool AchievementDB_UpdateRegisters(int64_t pcdbid, const std::vector<RegisterEntry*>& rows) {
    return AchievementDB_UpdateRegisters((uint64_t)pcdbid, ToRegisterRows(rows));
}

static std::vector<CompletedRow> ToCompletedRows(const std::vector<CompletedEntry*>& rows) {
    std::vector<CompletedRow> out;
    out.reserve(rows.size());
    for (size_t i = 0; i < rows.size(); ++i) {
        if (!rows[i]) continue;
        CompletedRow row;
        row.pcId = 0;
        row.achievementId = rows[i]->id;
        row.step = rows[i]->step;
        row.completed = rows[i]->completed;
        out.push_back(row);
    }
    return out;
}

bool AchievementDB_InsertCompleted(int64_t pcdbid, const std::vector<CompletedEntry*>& rows) {
    return AchievementDB_InsertCompleted((uint64_t)pcdbid, ToCompletedRows(rows));
}
bool AchievementDB_UpdateCompleted(int64_t pcdbid, const std::vector<CompletedEntry*>& rows) {
    return AchievementDB_UpdateCompleted((uint64_t)pcdbid, ToCompletedRows(rows));
}

bool AchievementDB_UpdateTakeStepReward(int64_t pcdbid, const std::vector<RewardEntry*>& rows) {
    bool ok = true;
    for (size_t i = 0; i < rows.size(); ++i) {
        if (!rows[i]) continue;
        int status = 0;
        if (!AchievementDB_UpdateTakeStepReward((uint64_t)pcdbid, rows[i]->id,
                                               (int16_t)rows[i]->rewardStep, &status)) {
            rows[i]->dirty = (uint8_t)(status ? status : 2);
            ok = false;
        }
    }
    return ok;
}

bool AchievementDB_DeleteCompleted(int64_t pcdbid, uint16_t achievementId) {
    return AchievementDB_DeleteCompleted((uint64_t)pcdbid, achievementId);
}
bool AchievementDB_DeleteCompletedAll(int64_t pcdbid) {
    return AchievementDB_DeleteCompletedAll((uint64_t)pcdbid);
}
bool AchievementDB_DeleteRegistersAll(int64_t pcdbid) {
    return AchievementDB_DeleteRegisterAll((uint64_t)pcdbid);
}

} // namespace achievement
