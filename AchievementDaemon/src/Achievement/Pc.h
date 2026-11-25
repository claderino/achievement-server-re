// Per-character achievement state (original: Pc.cpp / AchievementEvent.cpp). The public data
// members intentionally preserve the recovered 0x118-byte object layout.
#pragma once

#include "AchievementEvent.h"

#include <vector>

#pragma pack(push, 8)

namespace achievement {

// Minimal read-only views of DataManager records consumed by event handlers. Byte offsets are
// from REPORT_data.md; subtypeData begins at original record +0x68.
struct RegisterDef {
    u16 kind;                  // +0x00
    u16 subtype;               // +0x02
    u16 reserved04, reserved06;
    u16 id;                    // +0x08
    u8 padding0a[2];
    u8 job;                    // +0x0c
    u8 padding0d[3];
    const wchar_t* alias;      // +0x10
    u16 version;               // +0x18
    i32 maxValue;              // +0x1c
    u8 newbieCare;             // +0x20
    u8 persistent;             // +0x21
    u8 incrementFromClient;    // +0x22
    u8 clientVisible;          // +0x23
    u8 padding24[4];
    u64 linkedAchievement[8];  // +0x28
    u8 subtypeData[0x80];      // +0x68

    u8 Sub(u32 offset) const { return subtypeData[offset]; }
    i8 SubI8(u32 offset) const { return static_cast<i8>(subtypeData[offset]); }
    u16 SubU16(u32 offset) const {
        u16 value;
        std::memcpy(&value, subtypeData + offset, sizeof(value));
        return value;
    }
    i16 SubI16(u32 offset) const {
        i16 value;
        std::memcpy(&value, subtypeData + offset, sizeof(value));
        return value;
    }
    i32 SubI32(u32 offset) const {
        i32 value;
        std::memcpy(&value, subtypeData + offset, sizeof(value));
        return value;
    }
    u64 SubU64(u32 offset) const {
        u64 value;
        std::memcpy(&value, subtypeData + offset, sizeof(value));
        return value;
    }
    i64 SubI64(u32 offset) const {
        i64 value;
        std::memcpy(&value, subtypeData + offset, sizeof(value));
        return value;
    }
};
static_assert(offsetof(RegisterDef, id) == 0x08, "RegisterDef id offset");
static_assert(offsetof(RegisterDef, job) == 0x0C, "RegisterDef job offset");
static_assert(offsetof(RegisterDef, alias) == 0x10, "RegisterDef alias offset");
static_assert(offsetof(RegisterDef, linkedAchievement) == 0x28, "RegisterDef link offset");
static_assert(offsetof(RegisterDef, subtypeData) == 0x68, "RegisterDef variant offset");

struct AchievementDef {
    u16 kind;                  // +0x00
    u16 padding02;
    u16 id;                    // +0x08
    u16 step;                  // +0x0a
    u8 job;                    // +0x0c
    u8 padding0d[3];
    const wchar_t* alias;      // +0x10
    u8 deprecated;             // +0x18
    u8 completeFromClient;     // +0x19
    u8 padding1a[6];
    u64 registerRef[5];        // +0x20 (resolved numeric register keys)
    u8 condition[5];           // +0x48
    u8 padding4d[3];
    i32 conditionValue[5];     // +0x50
    u8 progressShow;           // +0x64
    u8 clearRegister[5];       // +0x65
    u8 padding6a[6];
    const wchar_t* rewardItem[2]; // +0x70
    i16 rewardItemCount[2];    // +0x80
    i64 rewardCash;            // +0x88
    u8 rewardType;             // +0x90
    u8 padding91[7];
    const wchar_t* finalItem[2];   // +0x98
    i16 finalItemCount[2];     // +0xa8
    i16 currentStepScore;      // +0xac
    i16 scoreSum;              // +0xae
};
static_assert(sizeof(AchievementDef) == 0xB0, "AchievementDef layout");

struct ItemDef {
    u16 kind;                  // +0x00
    u16 subtype;               // +0x02
    u16 padding04;
    i32 id;                    // +0x08
    u8 level;                  // +0x0c
    u8 padding0d[3];
    const wchar_t* alias;      // +0x10
    u64 brand;                 // +0x18
    u8 equipType;              // +0x20
    u8 grade;                  // +0x21
    u8 padding22[6];
    u8 gemKind;                // +0x28
    u8 padding29;
    u16 gemLevel;              // +0x2a
    u8 padding2c[0x58 - 0x2c];
};
static_assert(sizeof(ItemDef) == 0x58, "ItemDef layout");

struct NpcDef {
    u8 bytes0[0x10];
    const wchar_t* alias;      // +0x10
    u64 bossNpc;               // +0x18
    u8 level;                  // +0x20
    u8 masteryLevel;           // +0x21
    u8 padding22[6];
    u64 faction;               // +0x28
};
static_assert(sizeof(NpcDef) == 0x30, "NpcDef layout");

struct TendencyDef {
    u8 bytes0[8];
    i32 id;                    // +0x08
    u8 padding0c[4];
    const wchar_t* alias;      // +0x10
    u8 category;               // +0x18
    u8 padding19[7];
};
static_assert(sizeof(TendencyDef) == 0x20, "TendencyDef layout");

struct QuestDef {
    u8 bytes0[8];
    u16 id;                    // +0x08
    u8 padding0a[6];
    const wchar_t* alias;      // +0x10
    u8 category;               // +0x18
    u8 resetType;              // +0x19
    u8 resetByAcquireTime;     // +0x1a
    u8 padding1b[0x150 - 0x1b];
    TendencyDef* tendency;     // +0x150
};
static_assert(sizeof(QuestDef) == 0x158, "QuestDef layout");

struct RegisterEntry {
    RegisterDef* record;       // +0x00
    i64 value;                 // +0x08
    u16 id;                    // +0x10
    u16 version;               // +0x12
    u8 dirty;                  // +0x14: 0 clean, 1 insert, 2 update
    u8 clientVisible;          // +0x15
    u8 padding16[2];
};
static_assert(sizeof(RegisterEntry) == 0x18, "RegisterEntry layout");

struct CompletedEntry {
    AchievementDef* record;    // +0x00
    i64 completed;             // +0x08
    u16 id;                    // +0x10
    u16 step;                  // +0x12
    u8 dirty;                  // +0x14
    u8 padding15[3];
};
static_assert(sizeof(CompletedEntry) == 0x18, "CompletedEntry layout");

struct RewardEntry {
    AchievementDef* record;    // +0x00
    u64 escrowId;              // +0x08
    u16 id;                    // +0x10
    u16 rewardStep;            // +0x12
    u32 netError;              // +0x14
    u8 dirty;                  // +0x18
    u8 padding19[7];
};
static_assert(sizeof(RewardEntry) == 0x20, "RewardEntry layout");

// DataManager integration surface. Implementations belong to DataManager.cpp, not this module.
const AchievementDef* DM_FindAchievement(u16 id, u16 step, u8 job, bool allowJobZero = true);
const RegisterDef* DM_FindRegister(u16 id, u8 job = 0, bool allowJobZero = true);
const ItemDef* DM_FindItem(u64 key);
const NpcDef* DM_FindNpc(u64 key);
const QuestDef* DM_FindQuest(u16 id);
const RegisterDef* const* DM_Rules(u8 subtype, u32* count);

struct IndexedRule {
    RegisterDef* record;
    u32 index; // original map-node index, used for bit masks and env2-state arrays
};

enum RuleMapId {
    RuleMapBossNpc = 0,       // DataManager +0xEF0
    RuleMapKillNpc,          // +0xF10
    RuleMapUseGrocery,       // +0xF90
    RuleMapUseGroceryBit,    // +0xFB0
    RuleMapQuestComplete,    // +0x10B0
    RuleMapUseSkillToNpc,    // +0x1010
    RuleMapDefendNpcSkill,   // +0x1030
    RuleMapGadgetToNpc,      // +0x1090
    RuleMapManipulateEnv2,   // +0x1150
    RuleMapContributionCount,// +0x11F0
    RuleMapContributionScore,// +0x1210
    RuleMapFactionToRefiner, // +0x1230
    RuleMapDecomposeItem,    // +0x12F0
    RuleMapTrainingSubject,  // +0x15B0
};

const IndexedRule* DM_IndexedRules(RuleMapId mapId, u64 key, u32* count);
bool DM_SkillDerivedMatches(u64 skillKey, u16 registerId);

// AchievementDB integration surface (implemented in AchievementDB.cpp).
bool AchievementDB_LoadRegisters(i64 tid, i64 pcdbid, i64 pcid, const wchar_t* name,
                                 u8 job, i16 clusterId, std::vector<RegisterEntry>* output);
bool AchievementDB_LoadCompleted(i64 pcdbid, u8 job, std::vector<CompletedEntry>* completed,
                                 std::vector<RewardEntry>* rewards);
bool AchievementDB_InsertRegisters(i64 pcdbid, const std::vector<RegisterEntry*>& rows);
bool AchievementDB_UpdateRegisters(i64 pcdbid, const std::vector<RegisterEntry*>& rows);
bool AchievementDB_InsertCompleted(i64 pcdbid, const std::vector<CompletedEntry*>& rows);
bool AchievementDB_UpdateCompleted(i64 pcdbid, const std::vector<CompletedEntry*>& rows);
bool AchievementDB_UpdateTakeStepReward(i64 pcdbid, const std::vector<RewardEntry*>& rows);
bool AchievementDB_DeleteCompleted(i64 pcdbid, u16 achievementId);
bool AchievementDB_DeleteCompletedAll(i64 pcdbid);
bool AchievementDB_DeleteRegistersAll(i64 pcdbid);

// Game-channel integration surface (implemented by AchievementSessionHandler/Channel code).
bool AchievementGameChannel_SendFmt(u16 clusterId, const char* format, ...);
// Adapter for already-framed command-7 fragment bytes; the channel owner supplies the body.
bool AchievementGameChannel_SendRawPacket(u16 clusterId, const u8* bytes, size_t size);
extern bool gAchievementLogRegisterChange;

class Pc {
public:
    explicit Pc(void* owner);
    virtual ~Pc();

    void AddRef();
    void Release();
    virtual u64 GetPcDbId() const { return pcdbid; }
    virtual void OnTimer() {} // original Pc timer callback is a no-op

    bool Load(i64 tid, i64 pcdbid, i64 pcid, const wchar_t* name,
              u8 race, u8 sex, u8 job, i16 clusterId);
    void Relogin(i64 tid, i64 pcdbid, i64 pcid, const wchar_t* name,
                 u8 race, u8 sex, u8 job, i16 clusterId);

    void AddRegister(RegisterDef* record, i64 delta);
    void SetRegister(RegisterDef* record, i64 value);
    void OrRegister(RegisterDef* record, u64 bits);

    void CollectRegisterChanges(std::vector<RegisterEntry*>* inserts,
                                std::vector<RegisterEntry*>* updates);
    void CollectAchievementChanges(std::vector<CompletedEntry*>* inserts,
                                   std::vector<CompletedEntry*>* updates,
                                   std::vector<RewardEntry*>* rewards);

    // Original Pc::CheckCanCompleteStep / Pc::CheckTakeStepReward.
    i32 CheckTakeStepReward(AchievementDef* record, i16 step, u8 job);
    void CompleteAchievement(i64 now, AchievementDef* record);
    i32 RecordTakeStepReward(AchievementDef* record, i16 step, u64 escrowId,
                             u8 job, u32 netError);

    void SendFullState();
    void SendUpdates(const std::vector<RegisterEntry*>& registerInserts,
                     const std::vector<RegisterEntry*>& registerUpdates,
                     const std::vector<CompletedEntry*>& completedInserts,
                     const std::vector<CompletedEntry*>& completedUpdates,
                     const std::vector<RewardEntry*>& rewards);
    void SendCompleteTakeRewardFail(u16 achievementId, u16 rewardStep, u16 job,
                                    u64 escrowId, i32 reason);

    void DeleteAchievement(u16 achievementId);
    void DeleteAll();
    void SetSizes(u8 inventory, u8 depot, u8 wardrobe);
    void SetLevelMastery(u16 level, u16 mastery);
    void SetDuelGrades(u8 solo, u8 team);

    // Original offsets. Kept public for AchievementEventManager's sparse/dense maps.
    u32 tag;                   // +0x08
    i32 refCount;              // +0x0c
    u64 refHistory;            // +0x10
    u64 reserved18;            // +0x18
    void* eventManager;        // +0x20
    u64 reserved28;            // +0x28
    i32 timerIndex;            // +0x30 (-1 when not queued)
    u8 padding34[4];           // +0x34
    i64 tid;                   // +0x38
    i64 pcdbid;                // +0x40
    i64 pcid;                  // +0x48
    void* owner;               // +0x50
    u64 hint;                  // +0x58
    i32 denseIndex;            // +0x60
    u8 padding64[4];           // +0x64
    std::vector<RegisterEntry> registers;   // +0x68
    u64 padding80;                          // +0x80
    std::vector<CompletedEntry> completed;  // +0x88
    u64 paddinga0;                          // +0xa0
    std::vector<RewardEntry> rewards;       // +0xa8
    u64 paddingc0;                          // +0xc0
    i32 score;                 // +0xc8
    u16 clusterId;             // +0xcc
    u8 registersDirty;         // +0xce
    u8 completedDirty;         // +0xcf
    u8 rewardsDirty;           // +0xd0
    u8 paddingd1;
    wchar_t name[33];          // +0xd2
    u8 race;                   // +0x114
    u8 sex;                    // +0x115
    u8 job;                    // +0x116
    u8 padding117;
};
static_assert(sizeof(Pc) == 0x118, "Pc layout");

#pragma pack(pop)

} // namespace achievement
