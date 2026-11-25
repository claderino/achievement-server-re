// Achievement - static XML data (original: DataManager.cpp + the statically linked "datareader"
// library). The manager owns 22 TableHandles (stride 0x60) and loads 21 wildcard groups from the
// data directory through XmlReader_sv64.dll. Packed records keep the original byte offsets so the
// event code can read them exactly as the original did (FindByKey = table vtable slot +0x70).
#pragma once
#include <cstdint>
#include <cstddef>
#include <vector>
#include <map>
#include <wchar.h>

namespace achievement {

// Record keys used by the event code. The original builds them from the packed id/step/job bytes;
// these helpers give the same three fields a stable u64 representation for the reconstructed tables.
inline uint64_t MakeAchievementKey(uint16_t id, uint16_t step, uint8_t job) {
    return ((uint64_t)job << 48) | ((uint64_t)step << 32) | (uint64_t)id;
}
inline uint64_t MakeRegisterKey(uint16_t id, uint16_t subtype) {
    return ((uint64_t)subtype << 32) | (uint64_t)id;
}
inline uint64_t AliasKey(const wchar_t* alias) { return (uint64_t)(uintptr_t)alias; }

// ---- achievement record (table "achievement"; byte layout matches Pc.h's AchievementDef) ------
struct AchievementRecord {
    uint16_t kind;                      // +0x00 element id / key prefix
    uint16_t reserved02, reserved04, reserved06;
    uint16_t id;                        // +0x08 id (1..0x11000)
    uint16_t step;                      // +0x0A step (1..8)
    uint8_t  job;                       // +0x0C job (enum)
    uint8_t  reserved0D[3];
    const wchar_t* alias;               // +0x10
    uint8_t  deprecated;                // +0x18
    uint8_t  completeFromClient;        // +0x19
    uint8_t  reserved1A[6];
    uint64_t registerRef[5];            // +0x20 register-ref-1..5 (resolved numeric keys)
    uint8_t  registerType[5];           // +0x48 register-type-1..5
    uint8_t  reserved4D[3];
    int32_t  registerValue[5];          // +0x50 register-value-1..5
    uint8_t  progressShow;              // +0x64
    uint8_t  clearRegister[5];          // +0x65 progress-step-register-clear-1..5
    uint8_t  reserved6A[6];
    const wchar_t* rewardItem[2];       // +0x70 step-complete-reward-item-1..2
    int16_t  rewardItemCount[2];        // +0x80
    int64_t  rewardCash;                // +0x88 step-complete-reward-game-cash
    uint8_t  rewardType;                // +0x90 (also hidden reward kind filled by the data manager)
    uint8_t  reserved91[7];
    const wchar_t* finalRewardItem[2];  // +0x98 step-complete-reward-final-item-1..2
    int16_t  finalRewardCount[2];       // +0xA8
    int16_t  currentStepScore;          // +0xAC
    int16_t  scoreSum;                  // +0xAE computed by LinkAchievementsToRegisters
};
static_assert(sizeof(AchievementRecord) == 0xB0, "achievement record size");
static_assert(offsetof(AchievementRecord, registerRef) == 0x20, "register-ref offset");
static_assert(offsetof(AchievementRecord, scoreSum) == 0xAE, "score-sum offset");

// ---- achievement-register record (byte layout matches Pc.h's RegisterDef) ---------------------
struct AchievementRegisterRecord {
    uint16_t kind;                      // +0x00 element id
    uint16_t subtype;                   // +0x02 selected by the XML "type" attribute (0..55)
    uint16_t reserved04, reserved06;
    uint16_t id;                        // +0x08 id (1..0x1100)
    uint8_t  reserved0A[2];
    uint8_t  job;                       // +0x0C
    uint8_t  reserved0D[3];
    const wchar_t* alias;               // +0x10
    uint16_t version;                   // +0x18 (1..100)
    uint16_t reserved1A;
    int32_t  maxValue;                  // +0x1C
    uint8_t  forNewbieCare;             // +0x20
    uint8_t  persistant;                // +0x21 (spelling from the XML)
    uint8_t  incrementFromClient;       // +0x22
    uint8_t  progressShow;              // +0x23 (OR'ed with referring achievements)
    uint8_t  reserved24[4];
    uint64_t achievement[8];            // +0x28 back-pointers filled by LinkAchievementsToRegisters
    uint8_t  variant[0x80];             // +0x68 subtype payload
};
static_assert(offsetof(AchievementRegisterRecord, achievement) == 0x28, "back-pointer offset");
static_assert(offsetof(AchievementRegisterRecord, variant) == 0x68, "variant payload offset");

// kill-pc matching-rule payload (subtype 3, offsets relative to record start).
#pragma pack(push, 1)
struct KillPcRule {
    const wchar_t* faction;             // +0x68 (0/empty = any); occupies +0x68..+0x6F
    uint8_t  race;                      // +0x70 target race
    uint8_t  targetJob;                 // +0x71 target job
    int8_t   aboveLevel;                // +0x72 rule >= level delta
    int8_t   belowLevel;                // +0x73 level delta <= rule
    int32_t  zone[4];                   // +0x74..+0x83 (empty = any)
};
#pragma pack(pop)
static_assert(sizeof(KillPcRule) == 0x1C, "kill-pc rule payload size");

// ---- table handle (0x60 bytes, DataManager+0x20, 22 entries) -----------------------------------
struct TableHandle {
    void*         table;                // +0x00 concrete table (DrNullDataTable for empty handles)
    const void*   schema;               // +0x08 static TableSchemaDesc pointer
    const wchar_t* directory;           // +0x10
    const wchar_t* pattern;             // +0x18 (may be a ';'-separated group)
    uint8_t       flags;                // +0x20
    uint8_t       reserved21[7];
    const void*   helper;               // +0x28 default/separator descriptor
    uint8_t       reserved30[0x30];
};
static_assert(sizeof(TableHandle) == 0x60, "table handle stride");

// ---- keyed table with the original vtable slot 0x70 (FindByKey) -------------------------------
class DataTable {
public:
    DataTable() {}
    ~DataTable() {}
    // slot +0x70 of the original table interface.
    void* FindByKey(uint64_t key) const {
        std::map<uint64_t, void*>::const_iterator it = entries_.find(key);
        return it == entries_.end() ? NULL : it->second;
    }
    void Insert(uint64_t key, void* record) { entries_[key] = record; }
    size_t Size() const { return entries_.size(); }
    void Clear() { entries_.clear(); }
    // slot +0x88 / +0x90: simple iterator over the map's values.
    std::vector<void*> Records() const {
        std::vector<void*> v; v.reserve(entries_.size());
        for (std::map<uint64_t, void*>::const_iterator it = entries_.begin();
             it != entries_.end(); ++it) v.push_back(it->second);
        return v;
    }
private:
    std::map<uint64_t, void*> entries_;
};

// ---- manager ----------------------------------------------------------------------------------
class DataManager {
public:
    struct Impl;                 // public so the loader helpers of DataManager.cpp can use it

    // DataManager::InitInstance (sub_0E770). `version` is the framework timer interval (1000).
    // Returns the process-wide singleton; installs it at the original global slot.
    static DataManager* InitInstance(int version, const wchar_t* dataPath);
    static DataManager* Instance();

    // sub_0F2F0: XmlReader_sv64.dll + 22 table handles, then the two post passes.
    bool LoadAllXml();
    // sub_0F550 / sub_0FA40: link achievements to registers, validate and index by subtype.
    bool LinkAchievementsToRegisters();
    bool ValidateRegistersAndBuildIndices();

    // Table handles (indices per REPORT_data.md §3.2; 1-based, 0 and 4 unused).
    enum TableIndex {
        kAchievement = 1, kRegister = 2, kBossNpc = 3, kEffect = 5, kFaction = 6,
        kFieldItem = 7, kFilter = 8, kItemBrand = 9, kItem = 10, kItemTransformRecipe = 11,
        kNpc = 12, kQuest = 13, kSkill3 = 14, kSkillInheritance = 15,
        kSkillTrainingRoomGroup = 16, kSkillTrainingRoomSubject = 17, kSkillVariation3 = 18,
        kTeleport = 19, kTendencyField = 20, kZoneEnv2 = 21, kTableCount = 22
    };

    DataTable* Table(int index) const;
    const TableHandle& Handle(int index) const;
    Impl* Internal() const { return impl_; }   // used by the Pc.h DM_* integration surface

    // The lookups used by the event code (direct table->vt[0x70](table,key) calls in the image).
    const AchievementRecord* FindAchievement(uint16_t id, uint16_t step, uint8_t job) const;
    const AchievementRecord* FindAchievementByKey(uint64_t key) const;
    const AchievementRegisterRecord* FindRegister(uint16_t id, uint8_t job) const;
    const AchievementRegisterRecord* FindRegisterByAlias(const wchar_t* alias) const;
    const AchievementRegisterRecord* FindRegisterByKey(uint64_t key) const;
    const void* Find(int tableIndex, uint64_t key) const;

    // 56 arrays at +0x1CC8[N] / counts at +0x1E88[N]; matching rules are subtype 3 (kill-pc).
    const AchievementRegisterRecord* const* RegistersBySubtype(int subtype, int* count) const;

    // Maps filled by BuildRegisterIndex (subtype → alias → record).
    const AchievementRegisterRecord* IndexLookup(int subtype, const wchar_t* alias) const;

    size_t LoadedTableCount() const;

private:
    DataManager();
    DataManager(const DataManager&);
    DataManager& operator=(const DataManager&);
    Impl* impl_;
};

// Free-function aliases for modules that do not include the class definition.
DataManager* DataManager_Instance();
bool DataManager_LoadAllXml();
const AchievementRecord* DataManager_FindAchievement(uint16_t id, uint16_t step, uint8_t job);
const AchievementRegisterRecord* DataManager_FindRegister(uint16_t id, uint8_t job);
const AchievementRegisterRecord* DataManager_FindRegisterByAlias(const wchar_t* alias);
const AchievementRegisterRecord* const* DataManager_MatchingRules(int* count);

} // namespace achievement
