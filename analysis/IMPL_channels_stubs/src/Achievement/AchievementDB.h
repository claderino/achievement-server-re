// Achievement - persistence layer (original: AchievementDB.cpp + the shared ODBC wrapper Db.cpp).
//
// The daemon talks to SQL Server 2022 Express "AchievementDB" exclusively through ten stored
// procedures. Every call uses the ODBC escape
//
//     {? = CALL dbo.usp_<name>(?,?,...)}
//
// with a leading OUTPUT parameter for the procedure's RETURN value (SQL_INTEGER / SQL_C_LONG);
// 0 is the only success code. The next parameter is always the 64-bit PcId (SQL_BIGINT /
// SQL_C_SBIGINT), followed by the procedure's own parameters in declaration order.
//
// The private ODBC pool lives inside AchievementDB.cpp (it reproduces source\Db.cpp exactly:
// 41 ids, DbManager 0x38 bytes, DbTransaction 0x28 bytes, one ODBC 3 environment). It is private
// so that no file owned by the framework agent (src\BloodLib\Db.*) is duplicated here.
//
// Log lines use the original file name "AchievementDB.cpp" (application layer) / "source\\Db.cpp"
// (framework layer), the original line numbers and no tag/function arguments.
#pragma once
#include <cstdint>
#include <cstddef>
#include <vector>
#include <wchar.h>

namespace achievement {

// Minimal logging shim: keeps the original file/line in every call. The framework's
// blood::LogWrite(level, file, line, fmt, ...) may replace its body without touching call sites.
void LogLine(int level, const wchar_t* file, int line, const wchar_t* fmt, ...);

// Database id hard-coded in all ten wrappers (original: mov ecx,1 before every Db::GetTransaction).
const int kAchievementDbId = 1;

// Filled by AchievementDaemon::initialize from the "cert" config option. The cert file is a plain
// text ODBC connection string; its contents are deliberately not stored in this source tree.
bool AchievementDB_Init(const wchar_t* connectionString);

// 24-byte register record produced by usp_LoadRegisters (original sub_05E50 pushes 3 qwords).
// The packed layout is kept so event code can read it by raw offsets if needed.
struct RegRecord {
    int64_t  pcId;            // +0x00 PcId from the database
    int64_t  value;           // +0x08 register value
    int16_t  id;              // +0x10 register definition id
    int16_t  version;         // +0x12 register definition version
    int16_t  flags;           // +0x14 status (0 normal, 2 version reset)
    int16_t  reserved;        // +0x16 padding to 24 bytes
};
static_assert(sizeof(RegRecord) == 24, "register record must stay 24 bytes");

// 32-byte completed record (original sub_05F50 pushes 4 qwords).
struct CompletedRecord {
    void*    achievement;     // +0x00 achievement data object
    int64_t  completed;       // +0x08 time_t converted from SQL_TIMESTAMP_STRUCT
    uint32_t key;             // +0x10 (step << 16) | achievementId
    uint32_t flags;           // +0x14 flags
    int64_t  reward;          // +0x18 reward status / value
};
static_assert(sizeof(CompletedRecord) == 32, "completed record must stay 32 bytes");

// Layout-compatible with SQL_TIMESTAMP_STRUCT; kept here so callers do not need <sql.h>.
struct DbTimestamp {
    int16_t  year;
    uint16_t month;
    uint16_t day;
    uint16_t hour;
    uint16_t minute;
    uint16_t second;
    uint32_t fraction;
};

// ---- load path: usp_LoadRegisters, then usp_LoadCompleted (sub_15850) -------------------------
bool AchievementDB_LoadRegisters(uint64_t pcDbId, uint8_t job, uint16_t job2,
                                 std::vector<RegRecord>& out);
bool AchievementDB_LoadCompleted(uint64_t pcDbId, uint8_t job,
                                 std::vector<CompletedRecord>& completed,
                                 std::vector<CompletedRecord>& rewards);

// ---- save path: five batched wrappers, executed one row at a time in one transaction ----------
struct RegisterRow {
    uint64_t pcId;
    int16_t  id;
    int16_t  version;
    int64_t  value;
};
struct CompletedRow {
    uint64_t pcId;
    int16_t  achievementId;
    int16_t  step;
    int64_t  completed;       // local time_t; converted to DbTimestamp by the wrapper
};

bool AchievementDB_InsertRegisters(uint64_t pcDbId, const std::vector<RegisterRow>& rows);
bool AchievementDB_UpdateRegisters(uint64_t pcDbId, const std::vector<RegisterRow>& rows);
bool AchievementDB_InsertCompleted(uint64_t pcDbId, const std::vector<CompletedRow>& rows);
bool AchievementDB_UpdateCompleted(uint64_t pcDbId, const std::vector<CompletedRow>& rows);
bool AchievementDB_UpdateTakeStepReward(uint64_t pcDbId, uint16_t achievementId, int16_t rewardStep,
                                        int* failedStatus);

// ---- management debug commands ----------------------------------------------------------------
bool AchievementDB_DeleteCompleted(uint64_t pcDbId, uint16_t achievementId);
bool AchievementDB_DeleteRegisterAll(uint64_t pcDbId);
bool AchievementDB_DeleteCompletedAll(uint64_t pcDbId);

} // namespace achievement
