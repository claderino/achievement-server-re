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
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

namespace achievement {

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
                                rec->registerRef[i] = OwnString(Attr(e, name));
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
                            rec->key = MakeAchievementKey(rec->id, rec->step, rec->job);
                            impl->achievements.push_back(rec);
                            impl->tables[tableIndex].Insert(rec->key, rec);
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
                            rec->key = MakeRegisterKey(rec->id, rec->subtype);
                            impl->registers.push_back(rec);
                            impl->tables[tableIndex].Insert(rec->key, rec);
                            if (rec->alias) impl->tables[tableIndex].Insert(AliasKey(rec->alias), rec);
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
    if (expected != 21) {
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
                const_cast<AchievementRegisterRecord*>(FindRegisterByAlias(a->registerRef[r]));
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
            reg->achievement[slot] = a;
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
        if (r->subtype != 0x34 && r->incrementFromClient) {
            LogLine(0, kFile, 0x236,
                    L"[datamanager], cannot set increment-from-client; invalid subtype, alias:%s, id:%d, subtype:%d",
                    r->alias ? r->alias : L"", (int)r->id, (int)r->subtype);
            r->incrementFromClient = false;
        }
        if (!(r->subtype == 0x13 || (r->subtype >= 0x2F && r->subtype <= 0x33)) && r->persistant) {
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

} // namespace achievement
