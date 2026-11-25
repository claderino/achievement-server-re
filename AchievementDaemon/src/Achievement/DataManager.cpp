// Achievement - static XML data (original: data\DataManager.cpp, sub_0E770 / sub_0EAA0 /
// sub_0F2F0 / sub_0F550 / sub_0FA40).
//
// The original binds five datareader C entry points (interface version L"32") and loads 22 table
// handles through XmlReader_sv64.dll. This reconstruction keeps the same handle table, wildcard
// patterns, packed record offsets, post-passes, log strings and line numbers; the wildcard walk and
// attribute decoding are done locally against the byte-identical XmlReader DLL's COM interface.
#include "DataManager.h"
#include "AchievementDB.h"     // achievement::LogLine

#include <windows.h>
#include <string>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

namespace achievement {

// Integration types declared by Pc.h for the event handlers (defined here to avoid pulling Pc.h
// into this translation unit; the byte layouts are mirrored by Dm*/Achievement*Record above).
struct RegisterDef;
struct AchievementDef;
struct ItemDef;
struct NpcDef;
struct QuestDef;
struct IndexedRule { RegisterDef* record; uint32_t index; };
enum RuleMapId {
    RuleMapBossNpc = 0, RuleMapKillNpc, RuleMapUseGrocery, RuleMapUseGroceryBit,
    RuleMapQuestComplete, RuleMapUseSkillToNpc, RuleMapDefendNpcSkill, RuleMapGadgetToNpc,
    RuleMapManipulateEnv2, RuleMapContributionCount, RuleMapContributionScore,
    RuleMapFactionToRefiner, RuleMapDecomposeItem, RuleMapTrainingSubject
};

namespace {

const wchar_t* const kFile = L"data\\DataManager.cpp";

// ---- locally declared XmlReader_sv64.dll COM interfaces (slot order is the binary ABI) --------
class IXmlElement {
public:
    virtual int GetChildCount() = 0;                              // +0x00
    virtual IXmlElement* GetFirstChildElement() = 0;              // +0x08
    virtual IXmlElement* GetNextSiblingElement() = 0;             // +0x10
    virtual const wchar_t* GetName() = 0;                         // +0x18
    virtual int GetLine() = 0;                                    // +0x20
    virtual int GetAttributeCount() = 0;                          // +0x28
    virtual const wchar_t* GetAttributeName(int) = 0;             // +0x30
    virtual IXmlElement* GetChildAt(int) = 0;                     // +0x38
    virtual const wchar_t* GetAttribute(const wchar_t*) = 0;      // +0x40
    virtual int GetAttributeIndex(const wchar_t*) = 0;            // +0x48
    virtual const wchar_t* GetAttributeValue(int) = 0;            // +0x50
    virtual void* GetNode() = 0;                                  // +0x58
    virtual void* GetNode2() = 0;                                 // +0x60
    virtual int GetReserved70() = 0;                              // +0x70
};

class IXmlDoc {
public:
    virtual bool IsValid() = 0;                                   // +0x00
    virtual void* GetInternal() = 0;                              // +0x08
    virtual IXmlElement* GetRootElement() = 0;                    // +0x10
    virtual size_t GetSerializedSize() = 0;                       // +0x18
    virtual bool Serialize(void*, size_t) = 0;                    // +0x20
    virtual bool Deserialize(const void*, size_t) = 0;            // +0x28
    virtual void Destroy() = 0;                                   // +0x30
    virtual void Delete() = 0;                                    // +0x38
};

class IXmlReader {
public:
    virtual bool Init(void*, void*, char) = 0;                    // +0x00
    virtual void* SetErrorSink(void*) = 0;                        // +0x08
    virtual void* GetErrorSink() = 0;                             // +0x10
    virtual void Close(bool) = 0;                                 // +0x18
    virtual void* GetFileIO() = 0;                                // +0x20
    virtual bool ParseWithBuilder(const wchar_t*, void*) = 0;     // +0x28
    virtual IXmlDoc* ReadFile(const wchar_t*) = 0;                // +0x30
    virtual IXmlDoc* ReadMemory(const void*, size_t, const wchar_t*) = 0; // +0x38
    virtual void DestroyDoc(IXmlDoc*) = 0;                        // +0x40
    virtual IXmlDoc* NewDoc() = 0;                                // +0x48
    virtual bool CheckHeader(void*) = 0;                          // +0x50
    virtual bool CheckHeaderSized(void*, size_t) = 0;             // +0x58
};

struct XmlApi {
    HMODULE module;
    const wchar_t* (*GetInterfaceVersion)();
    IXmlReader* (*CreateXmlReader)();
    void (*DestroyXmlReader)(IXmlReader*);
};

bool XmlOpen(XmlApi& api) {
    memset(&api, 0, sizeof(api));
    api.module = LoadLibraryW(L"XmlReader_sv64.dll");
    if (!api.module) return false;
    api.GetInterfaceVersion =
        (const wchar_t* (*)())GetProcAddress(api.module, "GetInterfaceVersion");
    api.CreateXmlReader =
        (IXmlReader* (*)())GetProcAddress(api.module, "CreateXmlReader");
    api.DestroyXmlReader =
        (void (*)(IXmlReader*))GetProcAddress(api.module, "DestroyXmlReader");
    if (!api.GetInterfaceVersion || !api.CreateXmlReader || !api.DestroyXmlReader) {
        FreeLibrary(api.module); api.module = NULL; return false;
    }
    return true;
}

// ---- the five datareader entry points (original 0x3CE80..0x3CF00; version L"32") -------------
struct DataReaderShim {
    static const wchar_t* GetInterfaceVersion() { return L"32"; }
    static bool Setup(int, void*, void*, void*) { return true; }
    static void Cleanup() {}
    static void* CreateDataReader() { static int reader; return &reader; }
    static void DestroyDataReader(void**) {}
};

// ---- attribute helpers ------------------------------------------------------------------------
const wchar_t* Attr(IXmlElement* e, const wchar_t* name) {
    if (!e) return NULL;
    const wchar_t* v = e->GetAttribute(name);
    if (v) return v;
    int n = e->GetAttributeCount();
    for (int i = 0; i < n; ++i) {
        const wchar_t* a = e->GetAttributeName(i);
        if (a && _wcsicmp(a, name) == 0) return e->GetAttributeValue(i);
    }
    return NULL;
}
bool AttrBool(IXmlElement* e, const wchar_t* name) {
    const wchar_t* v = Attr(e, name);
    if (!v) return false;
    return _wcsicmp(v, L"y") == 0 || _wcsicmp(v, L"yes") == 0 ||
           _wcsicmp(v, L"t") == 0 || _wcsicmp(v, L"true") == 0 ||
           wcscmp(v, L"1") == 0;
}
int64_t AttrInt(IXmlElement* e, const wchar_t* name) {
    const wchar_t* v = Attr(e, name);
    return v ? _wcstoi64(v, NULL, 10) : 0;
}
wchar_t* OwnString(const wchar_t* v) {
    if (!v || !*v) return NULL;
    size_t n = wcslen(v) + 1;
    wchar_t* s = new wchar_t[n];
    wcsncpy_s(s, n, v, n);
    return s;
}

const wchar_t* const kAchievementPattern  = L"AchievementData*.xml";
const wchar_t* const kRegisterPattern     = L"AchievementRegisterData*.xml";
const wchar_t* const kBossNpcPattern      = L"BossNpcData*.xml";
const wchar_t* const kEffectPattern       = L"EffectData*.xml";
const wchar_t* const kFactionPattern      = L"FactionData*.xml";
const wchar_t* const kFieldItemPattern    = L"FielditemData*.xml";
const wchar_t* const kFilterPattern       = L"FilterData*.xml";
const wchar_t* const kItemPatterns        = L"WeaponData*.xml;CostumeData*.xml;GroceryData*.xml;GemData*.xml;AccessoryData*.xml;EnchantData*.xml;QuestItemData*.xml";
const wchar_t* const kItemBrandPattern    = L"ItemBrandData*.xml";
const wchar_t* const kItemTransformPattern= L"ItemTransformRecipeData*.xml";
const wchar_t* const kNpcPattern          = L"NpcData*.xml";
const wchar_t* const kSkill3Pattern       = L"Skill3Data*.xml";
const wchar_t* const kSkillInheritPattern = L"SkillInheritanceData*.xml";
const wchar_t* const kSkillVariationPattern = L"SkillVariation3Data*.xml";
const wchar_t* const kSkillGroupPattern   = L"SkillTrainingRoomGroupData*.xml";
const wchar_t* const kSkillSubjectPattern = L"SkillTrainingRoomSubjectData*.xml";
const wchar_t* const kTeleportPattern     = L"TeleportData*.xml";
const wchar_t* const kTendencyPattern     = L"TendencyFieldData*.xml";
const wchar_t* const kZoneEnvPattern      = L"ZoneEnv2Data*.xml";
const wchar_t* const kQuestPattern        = L"QuestData*.xml";

const wchar_t* const kSubtypeNames[56] = {
    L"null", L"kill-boss-npc", L"kill-npc", L"kill-pc", L"equip-item-brand-n",
    L"equip-item-n", L"use-grocery", L"use-grocery-n", L"use-grocery-brand-n", L"time",
    L"use-skill-to-npc", L"defend-npc-skill", L"pc-exhaustion", L"pc-dead",
    L"use-gadget-to-npc", L"quest-complete", L"quest-complete-count",
    L"tendency-quest-complete-count", L"duel-win-count", L"duel-grade", L"manipulate-env",
    L"exchange-faction-score-count", L"teleport-count", L"help-restoration", L"help-resurrect",
    L"get-contribution-count", L"get-contribution-score", L"give-faction-score-to-refiner",
    L"duel-bot-challenge-finished-floor", L"accumulate-field-play-point", L"growth-item",
    L"attach-equip-gem-piece", L"decompose-item", L"decompose-item-n",
    L"decompose-item-equip-type-n", L"decompose-item-weapon-gem-level-n",
    L"attach-gem-to-weapon", L"attach-gem-to-weapon-n", L"awakening-item",
    L"transform-item-brand", L"transform-item", L"zero-durability", L"repair-item",
    L"detach-post-attachment-count", L"detach-post-attachment-money",
    L"detach-post-attachment-item", L"detach-post-attachment-item-n", L"inventory-size",
    L"wardrobe-size", L"depot-size", L"pc-level", L"pc-mastery-level", L"client-only",
    L"party-battle-win-count", L"party-battle-challenge-count", L"skill-training-subject-complete"
};

// Record layouts consumed by Pc.h / the event handlers.
#pragma pack(push, 8)
struct DmItem {
    uint16_t kind, subtype, padding04;
    int32_t id;                       // +0x08
    uint8_t level;                    // +0x0C
    uint8_t padding0D[3];
    const wchar_t* alias;             // +0x10
    uint64_t brand;                   // +0x18
    uint8_t equipType, grade;         // +0x20, +0x21
    uint8_t padding22[6];
    uint8_t gemKind;                  // +0x28
    uint8_t padding29;
    uint16_t gemLevel;                // +0x2A
    uint8_t padding2C[0x2C];
};
struct DmNpc {
    uint8_t bytes0[0x10];
    const wchar_t* alias;             // +0x10
    uint64_t bossNpc;                 // +0x18
    uint8_t level, masteryLevel;      // +0x20, +0x21
    uint8_t padding22[6];
    uint64_t faction;                 // +0x28
};
struct DmTendency {
    uint8_t bytes0[8];
    int32_t id;                       // +0x08
    uint8_t padding0C[4];
    const wchar_t* alias;             // +0x10
    uint8_t category;                 // +0x18
    uint8_t padding19[7];
};
struct DmQuest {
    uint8_t bytes0[8];
    uint16_t id;                      // +0x08
    uint8_t padding0A[6];
    const wchar_t* alias;             // +0x10
    uint8_t category, resetType, resetByAcquireTime; // +0x18..+0x1A
    uint8_t padding1B[0x150 - 0x1B];
    DmTendency* tendency;             // +0x150
};
#pragma pack(pop)

int SubtypeFromName(const wchar_t* name) {
    if (!name) return 0;
    for (int i = 0; i < 56; ++i)
        if (_wcsicmp(name, kSubtypeNames[i]) == 0) return i;
    return 0;
}

// ---- helper: format one path ------------------------------------------------------------------
void FormatPath(wchar_t* dst, size_t cap, const wchar_t* fmt, const wchar_t* root) {
    _snwprintf_s(dst, cap, _TRUNCATE, fmt, root);
}

} // anonymous namespace

// =================================================================================================
// DataManager::Impl (0x1F68 bytes in the original)
// =================================================================================================
// Runtime mirror of Pc.h's IndexedRule (kept as void* so this file does not include Pc.h).
struct IndexedRuleData { void* record; uint32_t index; };

struct DataManager::Impl {
    void* reader;
    void* aliasMap;
    void* elReader;
    TableHandle handles[DataManager::kTableCount];
    DataTable tables[DataManager::kTableCount];
    wchar_t dataRoot[0x104];
    wchar_t zonePattern[0x104];
    wchar_t questDir[0x104];
    std::vector<AchievementRecord*> achievements;
    std::vector<AchievementRegisterRecord*> registers;
    const AchievementRegisterRecord** bySubtype[56];
    int subtypeCount[56];
    std::map<uint64_t, const AchievementRegisterRecord*> indices[56];
    std::map<std::wstring, AchievementRegisterRecord*> aliasIndex;
    std::vector<void*> items, npcs, quests, tendencies;
    std::vector<std::pair<uint64_t, uint64_t> > skillParents; // skill-id -> parent-skill-id
    std::map<uint64_t, std::vector<IndexedRuleData> > indexedRules[14];
    std::vector<IndexedRule> indexedResult;
    size_t loadedTables;

    Impl() : reader(NULL), aliasMap(NULL), elReader(NULL), loadedTables(0) {
        memset(handles, 0, sizeof(handles));
        memset(dataRoot, 0, sizeof(dataRoot));
        memset(zonePattern, 0, sizeof(zonePattern));
        memset(questDir, 0, sizeof(questDir));
        memset(bySubtype, 0, sizeof(bySubtype));
        memset(subtypeCount, 0, sizeof(subtypeCount));
    }
};

namespace {
DataManager* g_dataManager = NULL;

void FillTableHandles(DataManager::Impl* impl) {
    TableHandle* h = impl->handles;
    // index 0 and 4 are unused (no descriptor); all others are filled as in sub_0EAA0.
    struct Entry { int index; const wchar_t* pattern; const wchar_t* dir; const void* schema; };
    const Entry entries[] = {
        { 1, kAchievementPattern,   impl->dataRoot,  L"achievement" },
        { 2, kRegisterPattern,      impl->dataRoot,  L"achievement-register" },
        { 3, kBossNpcPattern,       impl->dataRoot,  L"bossnpc" },
        { 5, kEffectPattern,        impl->dataRoot,  L"effect" },
        { 6, kFactionPattern,       impl->dataRoot,  L"faction" },
        { 7, kFieldItemPattern,     impl->dataRoot,  L"fielditem" },
        { 8, kFilterPattern,        impl->dataRoot,  L"filter" },
        { 9, kItemBrandPattern,     impl->dataRoot,  L"item-brand" },
        {10, kItemPatterns,         impl->dataRoot,  L"item" },
        {11, kItemTransformPattern, impl->dataRoot,  L"itemtransformrecipe" },
        {12, kNpcPattern,           impl->dataRoot,  L"npc" },
        {13, kQuestPattern,         impl->questDir,  L"quest" },
        {14, kSkill3Pattern,        impl->dataRoot,  L"skill3" },
        {15, kSkillInheritPattern,  impl->dataRoot,  L"skill-inheritance" },
        {16, kSkillGroupPattern,    impl->dataRoot,  L"skill-training-room-group" },
        {17, kSkillSubjectPattern,  impl->dataRoot,  L"skill-training-room-subject" },
        {18, kSkillVariationPattern,impl->dataRoot,  L"skillvariation3" },
        {19, kTeleportPattern,      impl->dataRoot,  L"teleport" },
        {20, kTendencyPattern,      impl->dataRoot,  L"tendency-field" },
        {21, kZoneEnvPattern,       impl->dataRoot,  L"zoneenv2" },
    };
    for (size_t i = 0; i < _countof(entries); ++i) {
        TableHandle& t = h[entries[i].index];
        t.table = NULL;
        t.schema = entries[i].schema;   // static TableSchemaDesc pointer in the original
        t.directory = entries[i].dir;
        t.pattern = entries[i].pattern;
        t.flags = 0;
        t.helper = NULL;
    }
}

void LoadOneTable(DataManager::Impl* impl, IXmlReader* reader, int tableIndex) {
    TableHandle& handle = impl->handles[tableIndex];
    if (!handle.schema || !handle.pattern) return;   // handles 0 and 4

    // A ';'-separated pattern group (item) is enumerated one sub-pattern at a time.
    const wchar_t* pattern = handle.pattern;
    for (;;) {
        const wchar_t* semi = wcschr(pattern, L';');
        size_t len = semi ? (size_t)(semi - pattern) : wcslen(pattern);
        wchar_t one[512];
        if (len >= _countof(one)) len = _countof(one) - 1;
        wcsncpy_s(one, _countof(one), pattern, len);
        one[len] = 0;

        wchar_t wildcard[MAX_PATH];
        _snwprintf_s(wildcard, _countof(wildcard), _TRUNCATE, L"%s\\%s", handle.directory, one);
        WIN32_FIND_DATAW findData;
        HANDLE find = FindFirstFileW(wildcard, &findData);
        if (find != INVALID_HANDLE_VALUE) {
            do {
                if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
                wchar_t path[MAX_PATH];
                _snwprintf_s(path, _countof(path), _TRUNCATE, L"%s\\%s",
                             handle.directory, findData.cFileName);
                IXmlDoc* doc = reader->ReadFile(path);
                if (!doc || !doc->IsValid()) {
                    if (doc) reader->DestroyDoc(doc);
                    continue;
                }
                IXmlElement* root = doc->GetRootElement();
                if (root) {
                    for (IXmlElement* e = root->GetFirstChildElement(); e;
                         e = e->GetNextSiblingElement()) {
                        // Achievements and registers are the only tables the daemon consumes.
                        if (tableIndex == DataManager::kAchievement) {
                            AchievementRecord* rec = new AchievementRecord();
                            memset(rec, 0, sizeof(*rec));
                            rec->id = (uint16_t)AttrInt(e, L"id");
                            rec->step = (uint16_t)AttrInt(e, L"step");
                            rec->job = (uint8_t)AttrInt(e, L"job");
                            rec->alias = OwnString(Attr(e, L"alias"));
                            rec->deprecated = AttrBool(e, L"deprecated");
                            rec->completeFromClient = AttrBool(e, L"complete-from-client");
                            for (int i = 0; i < 5; ++i) {
                                wchar_t name[64];
                                _snwprintf_s(name, _countof(name), _TRUNCATE,
                                             L"register-ref-%d", i + 1);
                                const wchar_t* refAlias = Attr(e, name);
                                rec->registerRef[i] = refAlias ? AliasKey(refAlias) : 0;
                            }
                            for (int i = 0; i < 5; ++i) {
                                wchar_t name[64];
                                _snwprintf_s(name, _countof(name), _TRUNCATE,
                                             L"register-type-%d", i + 1);
                                rec->registerType[i] = (uint8_t)AttrInt(e, name);
                                _snwprintf_s(name, _countof(name), _TRUNCATE,
                                             L"register-value-%d", i + 1);
                                rec->registerValue[i] = (int32_t)AttrInt(e, name);
                            }
                            rec->progressShow = AttrBool(e, L"progress-show");
                            rec->rewardCash = AttrInt(e, L"step-complete-reward-game-cash");
                            rec->rewardType = (uint8_t)AttrInt(e, L"step-complete-reward-type");
                            rec->currentStepScore = (int16_t)AttrInt(e, L"current-step-score");
                            uint64_t key = MakeAchievementKey(rec->id, rec->step, rec->job);
                            impl->achievements.push_back(rec);
                            impl->tables[tableIndex].Insert(key, rec);
                            if (rec->alias) impl->tables[tableIndex].Insert(AliasKey(rec->alias), rec);
                        } else if (tableIndex == DataManager::kRegister) {
                            AchievementRegisterRecord* rec = new AchievementRegisterRecord();
                            memset(rec, 0, sizeof(*rec));
                            rec->id = (uint16_t)AttrInt(e, L"id");
                            rec->job = (uint8_t)AttrInt(e, L"job");
                            rec->subtype = (uint16_t)SubtypeFromName(Attr(e, L"type"));
                            rec->alias = OwnString(Attr(e, L"alias"));
                            rec->version = (uint16_t)AttrInt(e, L"version");
                            rec->maxValue = (int32_t)AttrInt(e, L"max-value");
                            rec->forNewbieCare = AttrBool(e, L"for-newbie-care");
                            rec->persistant = AttrBool(e, L"persistant");
                            rec->incrementFromClient = AttrBool(e, L"increment-from-client");
                            rec->progressShow = AttrBool(e, L"progress-show");
                            // The original's schema reader fills variant[0] with the
                            // party-battle-type enum for subtypes 0x35/0x36; without it the
                            // validation at 0xFA40 logs a bogus "invalid party-battle-type".
                            if (rec->subtype == 0x35 || rec->subtype == 0x36) {
                                const wchar_t* battle = Attr(e, L"party-battle-type");
                                int32_t code = 0;
                                if (battle) {
                                    if (_wcsicmp(battle, L"occupation-war") == 0) code = 1;
                                    else if (_wcsicmp(battle, L"capture-the-flag") == 0) code = 2;
                                    else code = 3;
                                }
                                memcpy(rec->variant, &code, sizeof(code));
                            }
                            // subtype 3 (kill-pc) matching rule, offsets from REPORT_data.md 3.4
                            if (rec->subtype == 3) {
                                KillPcRule* rule = reinterpret_cast<KillPcRule*>(rec->variant);
                                rule->faction = OwnString(Attr(e, L"faction"));
                                rule->race = (uint8_t)AttrInt(e, L"race");
                                rule->targetJob = (uint8_t)AttrInt(e, L"target-job");
                                rule->aboveLevel = (int8_t)AttrInt(e, L"above-level");
                                rule->belowLevel = (int8_t)AttrInt(e, L"below-level");
                                for (int i = 0; i < 4; ++i) {
                                    wchar_t name[64];
                                    _snwprintf_s(name, _countof(name), _TRUNCATE, L"zone-%d", i + 1);
                                    rule->zone[i] = (int32_t)AttrInt(e, name);
                                }
                            }
                            uint64_t key = MakeRegisterKey(rec->id, rec->subtype);
                            const wchar_t* aliasText = Attr(e, L"alias");
                            if (aliasText) impl->aliasIndex[aliasText] = rec;
                            impl->registers.push_back(rec);
                            impl->tables[tableIndex].Insert(key, rec);
                            if (rec->alias) impl->tables[tableIndex].Insert(AliasKey(rec->alias), rec);
                        } else if (tableIndex == DataManager::kItem) {
                            DmItem* item = new DmItem();
                            memset(item, 0, sizeof(*item));
                            item->id = (int32_t)AttrInt(e, L"id");
                            item->level = (uint8_t)AttrInt(e, L"level");
                            item->alias = OwnString(Attr(e, L"alias"));
                            item->brand = AliasKey(Attr(e, L"brand"));
                            item->equipType = (uint8_t)AttrInt(e, L"equip-type");
                            item->grade = (uint8_t)AttrInt(e, L"item-grade");
                            item->gemKind = (uint8_t)AttrInt(e, L"weapon-gem-kind");
                            item->gemLevel = (uint16_t)AttrInt(e, L"weapon-gem-level");
                            impl->items.push_back(item);
                            impl->tables[tableIndex].Insert((uint64_t)(uint64_t)item->id, item);
                            if (item->alias) impl->tables[tableIndex].Insert(AliasKey(item->alias), item);
                        } else if (tableIndex == DataManager::kNpc) {
                            DmNpc* npc = new DmNpc();
                            memset(npc, 0, sizeof(*npc));
                            npc->alias = OwnString(Attr(e, L"alias"));
                            npc->bossNpc = AliasKey(Attr(e, L"boss-npc"));
                            npc->level = (uint8_t)AttrInt(e, L"level");
                            npc->masteryLevel = (uint8_t)AttrInt(e, L"mastery-level");
                            npc->faction = AliasKey(Attr(e, L"faction"));
                            impl->npcs.push_back(npc);
                            if (npc->alias) impl->tables[tableIndex].Insert(AliasKey(npc->alias), npc);
                        } else if (tableIndex == DataManager::kQuest) {
                            DmQuest* quest = new DmQuest();
                            memset(quest, 0, sizeof(*quest));
                            quest->id = (uint16_t)AttrInt(e, L"id");
                            quest->alias = OwnString(Attr(e, L"alias"));
                            quest->category = (uint8_t)AttrInt(e, L"category");
                            quest->resetType = (uint8_t)AttrInt(e, L"reset-type");
                            quest->resetByAcquireTime = (uint8_t)AttrInt(e, L"reset-by-acquire-time");
                            impl->quests.push_back(quest);
                            impl->tables[tableIndex].Insert(quest->id, quest);
                            if (quest->alias) impl->tables[tableIndex].Insert(AliasKey(quest->alias), quest);
                        } else if (tableIndex == DataManager::kTendencyField) {
                            DmTendency* tendency = new DmTendency();
                            memset(tendency, 0, sizeof(*tendency));
                            tendency->id = (int32_t)AttrInt(e, L"id");
                            tendency->alias = OwnString(Attr(e, L"alias"));
                            tendency->category = (uint8_t)AttrInt(e, L"category");
                            impl->tendencies.push_back(tendency);
                            impl->tables[tableIndex].Insert((uint64_t)tendency->id, tendency);
                            if (tendency->alias) impl->tables[tableIndex].Insert(AliasKey(tendency->alias), tendency);
                        } else if (tableIndex == DataManager::kSkillInheritance) {
                            uint64_t skill = (uint64_t)AttrInt(e, L"skill-id");
                            uint64_t parent = (uint64_t)AttrInt(e, L"parent-skill-id");
                            impl->skillParents.push_back(std::make_pair(skill, parent));
                        } else {
                            // Other tables keep an opaque record; their keys are the id / alias
                            // attributes (the original reads the key from a private record header).
                            const wchar_t* idText = Attr(e, L"id");
                            const wchar_t* alias = Attr(e, L"alias");
                            void* rec = (void*)(uintptr_t)(idText ? _wcstoi64(idText, NULL, 10) :
                                                          (alias ? (int64_t)(uintptr_t)alias : 0));
                            if (rec) impl->tables[tableIndex].Insert((uint64_t)(uintptr_t)rec, rec);
                        }
                    }
                }
                reader->DestroyDoc(doc);
            } while (FindNextFileW(find, &findData));
            FindClose(find);
        }
        if (!semi) break;
        pattern = semi + 1;
    }
    if (impl->tables[tableIndex].Size()) ++impl->loadedTables;
}

} // anonymous namespace

// =================================================================================================
// DataManager
// =================================================================================================
DataManager::DataManager() : impl_(new Impl()) {}

DataManager* DataManager::Instance() { return g_dataManager; }

DataManager* DataManager::InitInstance(int version, const wchar_t* dataPath) {
    if (g_dataManager) return g_dataManager;

    // Five entry points bound into global slots 0xB6D98..0xB6DB8 in the original.
    const wchar_t* loaded = DataReaderShim::GetInterfaceVersion();
    if (_wcsicmp(L"32", loaded) != 0) {
        LogLine(0, kFile, 0x88,
                L"[datamanager], InitInstance, datareader version invalid, loaded:%s, required:%s",
                loaded, L"32");
        return NULL;
    }
    (void)version;
    if (!DataReaderShim::Setup(0, NULL, NULL, NULL)) {
        LogLine(0, kFile, 0x90, L"[datamanager], InitInstance, datareader setup failed");
        return NULL;
    }
    void* reader = DataReaderShim::CreateDataReader();
    if (!reader) {
        LogLine(0, kFile, 0x99, L"[datamanager], InitInstance, datareader creation failed");
        DataReaderShim::Cleanup();
        return NULL;
    }
    void* aliasMap = reader;   // vt[0x10] CreateAliasMap; the shim returns the same owner
    void* elReader = reader;   // vt[0x00] CreateElReader
    if (!aliasMap || !elReader) {
        LogLine(0, kFile, 0xA5,
                L"[datamanager], InitInstance, aliasmap & elreader creation failed");
        DataReaderShim::Cleanup();
        return NULL;
    }

    DataManager* dm = new DataManager();     // original allocates 0x1F68 bytes at line 0xAD
    dm->impl_->reader = reader;
    dm->impl_->aliasMap = aliasMap;
    dm->impl_->elReader = elReader;
    FormatPath(dm->impl_->dataRoot, 0x104, L"%s", dataPath ? dataPath : L"");
    FormatPath(dm->impl_->zonePattern, 0x104, L"%s\\zone\\*", dataPath ? dataPath : L"");
    FormatPath(dm->impl_->questDir, 0x104, L"%s\\quest", dataPath ? dataPath : L"");
    FillTableHandles(dm->impl_);
    g_dataManager = dm;
    return dm;
}

bool DataManager::LoadAllXml() {
    XmlApi api;
    if (!XmlOpen(api)) {
        LogLine(0, kFile, 0x13E, L"failed to load xml reader library., module:%s",
                L"XmlReader_sv64.dll");
        return false;
    }
    IXmlReader* xml = api.CreateXmlReader();
    if (!xml || !xml->Init(NULL, NULL, 0)) {
        LogLine(0, kFile, 0x148, L"failed to initialize xml reader, module:%s",
                L"XmlReader_sv64.dll");
        if (xml) api.DestroyXmlReader(xml);
        FreeLibrary(api.module);
        return false;
    }

    // ElReader::Initialize(schema array, 22, 0, L"XmlReader_sv64.dll") - schema check is local now.
    int expected = 0;
    for (int i = 0; i < kTableCount; ++i)
        if (impl_->handles[i].schema) ++expected;
    if (expected != 20) {   // 22 handles, indices 0 and 4 unused (REPORT_data.md)
        LogLine(0, kFile, 0x14D, L"failed to setup elreader");
        api.DestroyXmlReader(xml); FreeLibrary(api.module);
        return false;
    }
    for (int i = 0; i < kTableCount; ++i)
        LoadOneTable(impl_, xml, i);
    if (impl_->achievements.empty() && impl_->registers.empty()) {
        LogLine(0, kFile, 0x152, L"failed to load alias");
        api.DestroyXmlReader(xml); FreeLibrary(api.module);
        return false;
    }

    if (!LinkAchievementsToRegisters() || !ValidateRegistersAndBuildIndices()) {
        LogLine(0, kFile, 0x161, L"failed to construct data");
        api.DestroyXmlReader(xml); FreeLibrary(api.module);
        return false;
    }
    api.DestroyXmlReader(xml);
    FreeLibrary(api.module);
    return true;
}

bool DataManager::LinkAchievementsToRegisters() {
    // sub_0F550: resolve up to five register references per achievement, fill the 8 back-pointers
    // and sum current-step-score over the achievement's steps.
    for (size_t i = 0; i < impl_->achievements.size(); ++i) {
        AchievementRecord* a = impl_->achievements[i];
        int16_t sum = 0;
        for (int step = a->step; step >= 1; --step) {
            const AchievementRecord* prev = FindAchievement(a->id, (uint16_t)step, a->job);
            if (prev && !prev->deprecated) sum += prev->currentStepScore;
        }
        a->scoreSum = sum;
        for (int r = 0; r < 5; ++r) {
            if (!a->registerRef[r]) break;
            AchievementRegisterRecord* reg =
                const_cast<AchievementRegisterRecord*>(
                    FindRegisterByKey(a->registerRef[r]));   // registerRef[] stores the AliasKey, not a pointer
            if (!reg) continue;
            if (reg->subtype == 0) {
                LogLine(0, kFile, 0x1BF,
                        L"[datamanager], invalid reference, achievement-register null type, register:%s, achievement:%s",
                        reg->alias ? reg->alias : L"", a->alias ? a->alias : L"");
                continue;
            }
            if (reg->job != a->job) {
                LogLine(0, kFile, 0x1C6,
                        L"== CRASH == [datamanager], invalid reference, achievement-register not match job, register:%s, achievement:%s",
                        reg->alias ? reg->alias : L"", a->alias ? a->alias : L"");
            }
            int slot = 0;
            while (slot < 8 && reg->achievement[slot]) ++slot;
            if (slot == 8) {
                LogLine(0, kFile, 0x1D8,
                        L"== CRASH == [datamanager], too many achievement register, register:%s",
                        reg->alias ? reg->alias : L"");
                continue;
            }
            reg->achievement[slot] = (uint64_t)(uintptr_t)a;
            reg->progressShow = reg->progressShow || a->progressShow;
        }
        if (a->rewardCash != 0) a->rewardType = 2;
        else if (a->rewardItem[0] || a->rewardItem[1] ||
                 a->finalRewardItem[0] || a->finalRewardItem[1]) a->rewardType = 1;
    }
    return true;
}

bool DataManager::ValidateRegistersAndBuildIndices() {
    // sub_0FA40: subtype invariants, then 56 arrays at +0x1CC8 / counts at +0x1E88.
    for (size_t i = 0; i < impl_->registers.size(); ++i) {
        AchievementRegisterRecord* r = impl_->registers[i];
        if (r->subtype == 0x34) {
            r->incrementFromClient = true;
        } else if (r->incrementFromClient) {
            LogLine(0, kFile, 0x236,
                    L"[datamanager], cannot set increment-from-client; invalid subtype, alias:%s, id:%d, subtype:%d",
                    r->alias ? r->alias : L"", (int)r->id, (int)r->subtype);
            r->incrementFromClient = false;
        }
        // sub_0FA40 line 0x249: persistant is cleared (not allowed) for subtype 0x13 and 0x2F..0x33
        if ((r->subtype == 0x13 || (r->subtype >= 0x2F && r->subtype <= 0x33)) && r->persistant) {
            LogLine(0, kFile, 0x249,
                    L"[datamanager], cannot set persistant; invalid subtype, alias:%s, id:%d, subtype:%s",
                    r->alias ? r->alias : L"", (int)r->id, kSubtypeNames[r->subtype]);
            r->persistant = false;
        }
        if (r->subtype == 0x35 || r->subtype == 0x36) {
            const int32_t* partyBattleType = reinterpret_cast<const int32_t*>(r->variant);
            if (*partyBattleType == 0) {
                LogLine(0, kFile, 600,
                        L"== CRASH == [datamanager], party-battle-win-count, %s, invalid party-battle-type(none), check achievementregisterdata.xml",
                        r->alias ? r->alias : L"");
            }
        }
    }
    memset(impl_->bySubtype, 0, sizeof(impl_->bySubtype));
    memset(impl_->subtypeCount, 0, sizeof(impl_->subtypeCount));
    for (size_t i = 0; i < impl_->registers.size(); ++i) {
        AchievementRegisterRecord* r = impl_->registers[i];
        int s = r->subtype;
        if (s < 0 || s >= 56) continue;
        ++impl_->subtypeCount[s];
        if (r->alias) impl_->indices[s][AliasKey(r->alias)] = r;
        impl_->indices[s][MakeRegisterKey(r->id, r->subtype)] = r;
    }
    for (int s = 0; s < 56; ++s) {
        impl_->bySubtype[s] = new const AchievementRegisterRecord*[impl_->subtypeCount[s] ? impl_->subtypeCount[s] : 1];
        int n = 0;
        for (size_t i = 0; i < impl_->registers.size(); ++i)
            if (impl_->registers[i]->subtype == s) impl_->bySubtype[s][n++] = impl_->registers[i];
    }

    // Indexed rule maps (DataManager+0xEF0..+0x15B0 in the original). Each subtype contributes the
    // eight alias/number slots of its variant payload to one map.
    for (int m = 0; m < 14; ++m) impl_->indexedRules[m].clear();
    for (size_t i = 0; i < impl_->registers.size(); ++i) {
        AchievementRegisterRecord* r = impl_->registers[i];
        int map = -1;
        switch (r->subtype) {
        case 1:  map = RuleMapBossNpc; break;
        case 2:  map = RuleMapKillNpc; break;
        case 6: case 7: map = RuleMapUseGrocery; break;
        case 8:  map = RuleMapUseGroceryBit; break;
        case 15: case 16: map = RuleMapQuestComplete; break;
        case 10: map = RuleMapUseSkillToNpc; break;
        case 11: map = RuleMapDefendNpcSkill; break;
        case 14: map = RuleMapGadgetToNpc; break;
        case 20: map = RuleMapManipulateEnv2; break;
        case 25: map = RuleMapContributionCount; break;
        case 26: map = RuleMapContributionScore; break;
        case 27: map = RuleMapFactionToRefiner; break;
        case 32: case 33: case 34: case 35: map = RuleMapDecomposeItem; break;
        case 55: map = RuleMapTrainingSubject; break;
        default: break;
        }
        if (map < 0) continue;
        const wchar_t** aliases = reinterpret_cast<const wchar_t**>(r->variant);
        for (int slot = 0; slot < 8; ++slot) {
            const wchar_t* a = aliases[slot];
            uint64_t key = a ? AliasKey(a) : 0;
            if (!key) {
                uint64_t numeric = 0;
                memcpy(&numeric, r->variant + slot * 8, 8);
                key = numeric;
            }
            if (key) impl_->indexedRules[map][key].push_back(IndexedRuleData{ r, (uint32_t)slot });
        }
    }
    return true;
}

DataTable* DataManager::Table(int index) const {
    if (index < 0 || index >= kTableCount) return NULL;
    return const_cast<DataTable*>(&impl_->tables[index]);
}

const TableHandle& DataManager::Handle(int index) const { return impl_->handles[index]; }

const AchievementRecord* DataManager::FindAchievement(uint16_t id, uint16_t step, uint8_t job) const {
    return FindAchievementByKey(MakeAchievementKey(id, step, job));
}
const AchievementRecord* DataManager::FindAchievementByKey(uint64_t key) const {
    return static_cast<const AchievementRecord*>(impl_->tables[kAchievement].FindByKey(key));
}
const AchievementRegisterRecord* DataManager::FindRegister(uint16_t id, uint8_t job) const {
    (void)job;
    return FindRegisterByKey(MakeRegisterKey(id, 3));
}
const AchievementRegisterRecord* DataManager::FindRegisterByAlias(const wchar_t* alias) const {
    if (!alias) return NULL;
    std::map<std::wstring, AchievementRegisterRecord*>::const_iterator it =
        impl_->aliasIndex.find(alias);
    if (it != impl_->aliasIndex.end()) return it->second;
    return static_cast<const AchievementRegisterRecord*>(
        impl_->tables[kRegister].FindByKey(AliasKey(alias)));
}
const AchievementRegisterRecord* DataManager::FindRegisterByKey(uint64_t key) const {
    return static_cast<const AchievementRegisterRecord*>(impl_->tables[kRegister].FindByKey(key));
}
const void* DataManager::Find(int tableIndex, uint64_t key) const {
    DataTable* t = Table(tableIndex);
    return t ? t->FindByKey(key) : NULL;
}
const AchievementRegisterRecord* const* DataManager::RegistersBySubtype(int subtype, int* count) const {
    if (subtype < 0 || subtype >= 56) { if (count) *count = 0; return NULL; }
    if (count) *count = impl_->subtypeCount[subtype];
    return impl_->bySubtype[subtype];
}
const AchievementRegisterRecord* DataManager::IndexLookup(int subtype, const wchar_t* alias) const {
    if (subtype < 0 || subtype >= 56 || !alias) return NULL;
    std::map<uint64_t, const AchievementRegisterRecord*>::const_iterator it =
        impl_->indices[subtype].find(AliasKey(alias));
    return it == impl_->indices[subtype].end() ? NULL : it->second;
}
size_t DataManager::LoadedTableCount() const { return impl_->loadedTables; }

// ---- free aliases -----------------------------------------------------------------------------
DataManager* DataManager_Instance() { return DataManager::Instance(); }
bool DataManager_LoadAllXml() {
    DataManager* dm = DataManager::Instance();
    return dm ? dm->LoadAllXml() : false;
}
const AchievementRecord* DataManager_FindAchievement(uint16_t id, uint16_t step, uint8_t job) {
    DataManager* dm = DataManager::Instance();
    return dm ? dm->FindAchievement(id, step, job) : NULL;
}
const AchievementRegisterRecord* DataManager_FindRegister(uint16_t id, uint8_t job) {
    DataManager* dm = DataManager::Instance();
    return dm ? dm->FindRegister(id, job) : NULL;
}
const AchievementRegisterRecord* DataManager_FindRegisterByAlias(const wchar_t* alias) {
    DataManager* dm = DataManager::Instance();
    return dm ? dm->FindRegisterByAlias(alias) : NULL;
}
const AchievementRegisterRecord* const* DataManager_MatchingRules(int* count) {
    DataManager* dm = DataManager::Instance();
    return dm ? dm->RegistersBySubtype(3, count) : NULL;
}

// ---- integration surface declared in Pc.h (implemented here, not in the events module) --------
const AchievementDef* DM_FindAchievement(uint16_t id, uint16_t step, uint8_t job, bool allowJobZero) {
    DataManager* dm = DataManager::Instance();
    if (!dm) return NULL;
    const AchievementRecord* rec = dm->FindAchievement(id, step, job);
    if (!rec && allowJobZero && job != 0) rec = dm->FindAchievement(id, step, 0);
    return reinterpret_cast<const AchievementDef*>(rec);
}

const RegisterDef* DM_FindRegister(uint16_t id, uint8_t job, bool allowJobZero) {
    DataManager* dm = DataManager::Instance();
    if (!dm) return NULL;
    const AchievementRegisterRecord* found = NULL;
    const AchievementRegisterRecord* const* rules =
        dm->RegistersBySubtype(3, NULL);   // forces no particular subtype
    (void)rules;
    for (int s = 0; s < 56 && !found; ++s) {
        int count = 0;
        const AchievementRegisterRecord* const* array = dm->RegistersBySubtype(s, &count);
        for (int i = 0; i < count; ++i) {
            if (array[i]->id != id) continue;
            if (array[i]->job == job) { found = array[i]; break; }
            if (!found) found = array[i];
        }
    }
    if (!found && !allowJobZero) return NULL;
    return reinterpret_cast<const RegisterDef*>(found);
}

const ItemDef* DM_FindItem(uint64_t key) {
    DataManager* dm = DataManager::Instance();
    if (!dm) return NULL;
    return reinterpret_cast<const ItemDef*>(dm->Find(DataManager::kItem, key));
}

const NpcDef* DM_FindNpc(uint64_t key) {
    DataManager* dm = DataManager::Instance();
    if (!dm) return NULL;
    return reinterpret_cast<const NpcDef*>(dm->Find(DataManager::kNpc, key));
}

const QuestDef* DM_FindQuest(uint16_t id) {
    DataManager* dm = DataManager::Instance();
    if (!dm) return NULL;
    return reinterpret_cast<const QuestDef*>(dm->Find(DataManager::kQuest, id));
}

const RegisterDef* const* DM_Rules(uint8_t subtype, uint32_t* count) {
    DataManager* dm = DataManager::Instance();
    int n = 0;
    const AchievementRegisterRecord* const* array =
        dm ? dm->RegistersBySubtype(subtype, &n) : NULL;
    if (count) *count = (uint32_t)(array ? n : 0);
    return reinterpret_cast<const RegisterDef* const*>(array);
}

const IndexedRule* DM_IndexedRules(RuleMapId mapId, uint64_t key, uint32_t* count) {
    DataManager* dm = DataManager::Instance();
    if (!dm || mapId < 0 || mapId > RuleMapTrainingSubject) {
        if (count) *count = 0;
        return NULL;
    }
    std::map<uint64_t, std::vector<IndexedRuleData> >::const_iterator it =
        dm->Internal()->indexedRules[mapId].find(key);
    dm->Internal()->indexedResult.clear();
    if (it != dm->Internal()->indexedRules[mapId].end()) {
        for (size_t i = 0; i < it->second.size(); ++i) {
            IndexedRule rule;
            rule.record = reinterpret_cast<RegisterDef*>(it->second[i].record);
            rule.index = it->second[i].index;
            dm->Internal()->indexedResult.push_back(rule);
        }
    }
    if (count) *count = (uint32_t)dm->Internal()->indexedResult.size();
    return dm->Internal()->indexedResult.empty() ? NULL : &dm->Internal()->indexedResult[0];
}

bool DM_SkillDerivedMatches(uint64_t skillKey, uint16_t registerId) {
    DataManager* dm = DataManager::Instance();
    if (!dm) return false;
    const std::vector<std::pair<uint64_t, uint64_t> >& parents = dm->Internal()->skillParents;
    for (size_t i = 0; i < parents.size(); ++i)
        if (parents[i].first == skillKey && parents[i].second == registerId) return true;
    return false;
}

} // namespace achievement
