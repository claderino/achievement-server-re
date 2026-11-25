// Descriptor-driven achievement event parser and event factory.
#include "ParseAchievementEvent.h"

#include "AchievementEvents.h"

#include <algorithm>
#include <array>
#include <cstdarg>
#include <deque>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <vector>

namespace achievement {
namespace {

u16 Read16(const u8* p) {
    return static_cast<u16>(p[0]) | (static_cast<u16>(p[1]) << 8);
}
u32 Read32(const u8* p) {
    return static_cast<u32>(p[0]) |
           (static_cast<u32>(p[1]) << 8) |
           (static_cast<u32>(p[2]) << 16) |
           (static_cast<u32>(p[3]) << 24);
}
u64 Read64(const u8* p) {
    return static_cast<u64>(Read32(p)) | (static_cast<u64>(Read32(p + 4)) << 32);
}

std::wstring Widen(const std::string& text) {
    std::wstring result;
    result.reserve(text.size());
    for (unsigned char ch : text) result.push_back(static_cast<wchar_t>(ch));
    return result;
}

std::vector<std::string> Split(const std::string& text, char delimiter) {
    std::vector<std::string> result;
    std::stringstream stream(text);
    std::string part;
    while (std::getline(stream, part, delimiter)) result.push_back(part);
    return result;
}

i32 AlignOffset(i32 offset, i32 alignment) {
    return (offset + alignment - 1) & ~(alignment - 1);
}

i32 WireSizeForType(i32 type) {
    switch (type) {
    case EventFieldU8: return 1;
    case EventFieldU16: return 2;
    case EventFieldU32: return 4;
    case EventFieldU64: return 8;
    case EventFieldO16: return 16;
    case EventFieldString: return 2; // count only; body checked separately
    default: return 0;
    }
}

// Compact transcription of sub_14400. Field entries are name:type:A:B; object offsets are
// reconstructed with the same natural alignment used by the original descriptor arrays.
const char* const kDescriptorSchema = R"SCHEMA(
1001|EVENT_KILLBOSSNPC|1|npc:3:40:12;pc_first_attacker_dbid:3:0:0;pc_last_attacker_dbid:3:1:0;level:0:2:0;party_type:0:3:0;party_member_count:0:4:0;pc1_pcdbid:3:5:0;pc1_level:0:6:0;pc1_job:0:7:0;pc2_pcdbid:3:8:0;pc2_level:0:9:0;pc2_job:0:10:0;pc3_pcdbid:3:11:0;pc3_level:0:12:0;pc3_job:0:13:0;pc4_pcdbid:3:14:0;pc4_level:0:15:0;pc4_job:0:16:0;pc5_pcdbid:3:17:0;pc5_level:0:18:0;pc5_job:0:19:0;pc6_pcdbid:3:20:0;pc6_level:0:21:0;pc6_job:0:22:0;npc_combat_sec:3:23:0;
1002|EVENT_KILLNPC|1|npc:3:40:12;
1003|EVENT_KILLPC|1|activate_faction:0:0:0;level:0:1:0;skill:3:2:0;killed_pcdbid:3:3:0;killed_activate_faction:0:4:0;killed_level:0:5:0;killed_job:0:6:0;killed_race:0:7:0;killed_sex:0:8:0;zone:2:9:0;
1004|EVENT_EQUIPITEM|1|hand:3:0:0;body:3:1:0;ear:3:2:0;eye:3:3:0;head:3:4:0;finger:3:5:0;neck:3:6:0;gem1:3:7:0;gem2:3:8:0;gem3:3:9:0;gem4:3:10:0;gem5:3:11:0;gem6:3:12:0;gem7:3:13:0;gem8:3:14:0;wrist:3:15:0;waist:3:16:0;body_attach:3:17:0;summoned_body:3:18:0;summoned_head:3:19:0;summoned_attach:3:20:0;soul:3:21:0;preset_gem1:3:22:0;preset_gem2:3:23:0;preset_gem3:3:24:0;preset_gem4:3:25:0;preset_gem5:3:26:0;preset_gem6:3:27:0;preset_gem7:3:28:0;preset_gem8:3:29:0;soul_2:3:30:0;gloves:3:31:0;pet_1:3:32:0;pet_2:3:33:0;rune_1:3:34:0;rune_2:3:35:0;
1005|EVENT_USEGROCERY|1|item:3:0:10;
1006|EVENT_EXPANDINVENTORY|1|inventory:0:0:0;depot:0:1:0;wardrobe:0:2:0;
1007|EVENT_QUESTACQUIRE|1|quest:1:40:13;
1008|EVENT_QUESTPROGRESS|1|quest:1:40:13;mission_step:1:0:0;
1009|EVENT_QUESTCOMPLETE|1|quest:1:40:13;
1010|EVENT_QUESTDISPOSE|1|quest:1:40:13;
1011|EVENT_USESKILLTONPC|1|skill_key:3:40:14;target_npc:3:41:12;effect_attribute1:3:0:0;effect_attribute2:3:1:0;is_critical:0:2:0;is_dead:0:3:0;
1012|EVENT_DEFENDNPCSKILL|1|caster_npc:3:40:12;npc_skill:3:41:14;skill_result:0:0:0;skill_key_01:3:50:14;skill_key_02:3:51:14;skill_key_03:3:52:14;skill_key_04:3:53:14;skill_key_05:3:54:14;skill_key_06:3:55:14;skill_key_07:3:56:14;skill_key_08:3:57:14;skill_key_09:3:58:14;skill_key_10:3:59:14;
1013|EVENT_INCREMENTREGISTERFROMCLIENT|1|register_id:1:0:0;register_value:1:1:0;
1014|EVENT_COMPLETEREQUESTFROMCLIENT|1|achievement_id:1:0:0;achievement_step:1:1:0;
1015|EVENT_PCLEVELUP|1|faction:0:0:0;faction2:0:1:0;level:1:2:0;mastery_level:1:3:0;
1016|EVENT_PCEXHAUSTION|1|dummy:0:0:0;
1017|EVENT_PCDEAD|1|timeout:0:0:0;restoration:0:1:0;
1019|EVENT_EXCHANGEFACTIONSCORE|1|npc_key:3:40:12;faction_score:2:0:0;old_faction_reputation:2:1:0;new_faction_reputation:2:2:0;old_faction_level:2:3:0;new_faction_level:2:4:0;
1020|EVENT_DETACHPOSTATTACHMENT|1|item_key_01:3:40:10;item_key_02:3:41:10;item_key_03:3:42:10;item_key_04:3:43:10;item_key_05:3:44:10;item_key_06:3:45:10;item_key_07:3:46:10;item_key_08:3:47:10;item_key_09:3:48:10;item_key_10:3:49:10;item_count_01:2:0:0;item_count_02:2:1:0;item_count_03:2:2:0;item_count_04:2:3:0;item_count_05:2:4:0;item_count_06:2:5:0;item_count_07:2:6:0;item_count_08:2:7:0;item_count_09:2:8:0;item_count_10:2:9:0;delivery_reason:0:20:0;money:3:21:0;hint1:3:22:0;
1021|EVENT_TELEPORT|1|teleport:3:40:19;
1022|EVENT_MANIPULATEENV2|1|env2_key:3:40:21;env2_state:0:0:0;
1023|EVENT_DUELRESULT|1|duel_type:0:0:0;duel_result:0:1:0;duel_solo_grade:0:2:0;duel_team_grade:0:3:0;
1024|EVENT_HELPRESTORATION|1|target_pcdbid:3:0:0;zone:2:1:0;
1025|EVENT_HELPRESURRECT|1|target_pcdbid:3:0:0;zone:2:1:0;
1026|EVENT_GETCONTRIBUTIONSCORE|1|npc_key:3:0:12;contribution_score:3:1:0;
1027|EVENT_GIVEFACTIONSCORETOREFINER|1|env2:3:0:21;faction_score:3:1:0;
1028|EVENT_PARTYBATTLERESULT|1|party_battle_type:0:0:0;party_battle_result:0:1:0;
1029|EVENT_DUELBOTCHALLENGEATTRACTIONRESULT|1|finished_floor:2:0:0;
1030|EVENT_GETFIELDPLAYPOINT|1|field_play_point:2:0:0;
1031|EVENT_SKILLTRANINGSUBJECTCOMPLETE|1|skill_training_room_subject_id:2:0:0;
1100|EVENT_GROWTHITEM|1|seed_item_before_key:3:40:10;seed_item_after_key:3:41:10;feed_item_key:3:42:10;bm_item_key:3:43:10;exp:2:0:0;money:3:1:0;
1101|EVENT_AWAKENINGITEM|1|seed_item_before_key:3:40:10;seed_item_after_key:3:41:10;feed_item_key:3:42:10;bm_item_key:3:43:10;result:0:0:0;money:3:1:0;
1102|EVENT_ATTACHEQUIPGEMPIECE|1|primary_item_key:3:40:10;secondary_item_key:3:41:10;item_ability:0:0:0;revealed_value:1:1:0;potential_value:1:2:0;
1103|EVENT_DECOMPOSEITEM|1|result_01:3:40:10;result_02:3:41:10;result_03:3:42:10;result_04:3:43:10;result_05:3:44:10;result_06:3:45:10;result_07:3:46:10;result_08:3:47:10;result_09:3:48:10;result_10:3:49:10;result_count_01:1:0:0;result_count_02:1:1:0;result_count_03:1:2:0;result_count_04:1:3:0;result_count_05:1:4:0;result_count_06:1:5:0;result_count_07:1:6:0;result_count_08:1:7:0;result_count_09:1:8:0;result_count_10:1:9:0;decompose_item_key:3:59:10;
1104|EVENT_ATTACHGEMTOWEAPON|1|weapon_item_key:3:40:10;gem_item_key:3:41:10;
1105|EVENT_TRANSFORMITEM|1|result_01:3:40:10;result_02:3:41:10;result_03:3:42:10;result_04:3:43:10;result_05:3:44:10;result_06:3:45:10;result_07:3:46:10;result_08:3:47:10;result_09:3:48:10;result_10:3:49:10;result_count_01:1:0:0;result_count_02:1:1:0;result_count_03:1:2:0;result_count_04:1:3:0;result_count_05:1:4:0;result_count_06:1:5:0;result_count_07:1:6:0;result_count_08:1:7:0;result_count_09:1:8:0;result_count_10:1:9:0;recipe_key:3:50:11;transform_result:0:10:0;
1106|EVENT_ZERODURABILITY|1|item_key:3:40:10;
1107|EVENT_REPAIRITEM|1|item_key:3:40:10;old_durability:1:0:0;new_durability:1:1:0;
1108|EVENT_COMPLETETAKEREWARD|1|escrow_id:3:0:0;id:1:1:0;step:1:2:0;job:1:3:0;net_error:2:4:0;
1801|EVENT_PCLOGIN|0|worldId:1:0:0;level:1:1:0;mastery_level:1:2:0;faction:0:3:0;faction2:0:4:0;inventory:0:5:0;depot:0:6:0;wardrobe:0:7:0;race:0:8:0;sex:0:9:0;job:0:10:0;pcid:3:11:0;duel_solo_grade:0:12:0;duel_team_grade:0:13:0;pcname:5:40:0;
1802|EVENT_PCLOGOUT|0|worldId:1:0:0;pcname:5:40:0;
1803|EVENT_CLUSTERCONNECTED|0|dummy:1:0:0;
1804|EVENT_CLUSTERDISCONNECTED|0|disconnected_all:1:0:0;thread_id:1:1:0;
1805|EVENT_DAEMONSTART|0|dummy:1:0:0;
1806|EVENT_DAEMONSTOP|0|dummy:1:0:0;
1807|EVENT_PCISLOGINED|0|logined:1:0:0;
1901|EVENT_DEBUGCOMMANDADDREGISTER|1|register_id:1:0:0;register_value:3:1:0;
1902|EVENT_DEBUGCOMMANDSETREGISTER|1|register_id:1:0:0;register_value:3:1:0;
1903|EVENT_DEBUGCOMMANDDELETEACHIEVEMENT|1|achievement_id:1:0:0;
1904|EVENT_DEBUGCOMMANDDELETEALL|1|dummy:1:0:0;
)SCHEMA";

struct DescriptorStorage {
    std::array<EventDescriptor, 0x771> descriptors{};
    std::array<std::vector<EventField>, 0x771> fields;
    std::deque<std::wstring> wideNames;
    std::once_flag once;
};

DescriptorStorage& Storage() {
    static DescriptorStorage storage;
    return storage;
}

void InitializeDescriptors() {
    DescriptorStorage& storage = Storage();
    std::istringstream lines(kDescriptorSchema);
    std::string line;
    while (std::getline(lines, line)) {
        if (line.empty()) continue;
        std::vector<std::string> header = Split(line, '|');
        if (header.size() != 4) continue;
        u16 id = static_cast<u16>(std::stoul(header[0]));
        if (id >= storage.descriptors.size()) continue;
        EventDescriptor& descriptor = storage.descriptors[id];
        descriptor.name = nullptr;
        storage.wideNames.push_back(Widen(header[1]));
        descriptor.name = storage.wideNames.back().c_str();
        descriptor.id = id;
        descriptor.category = static_cast<u8>(std::stoul(header[2]));
        descriptor.flags = 2;
        descriptor.reserved14 = 0;
        descriptor.reserved24 = 0;

        i32 objectOffset = 0x68;
        for (const std::string& item : Split(header[3], ';')) {
            if (item.empty()) continue;
            std::vector<std::string> parts = Split(item, ':');
            if (parts.size() != 4) continue;
            i32 type = std::stoi(parts[1]);
            i32 wireSize = WireSizeForType(type);
            if (wireSize == 0) continue;
            i32 alignment = (type == EventFieldU64 || type == EventFieldO16 || type == EventFieldString) ? 8
                            : (type == EventFieldU32 ? 4 : (type == EventFieldU16 ? 2 : 1));
            objectOffset = AlignOffset(objectOffset, alignment);
            storage.wideNames.push_back(Widen(parts[0]));
            EventField field{};
            field.name = storage.wideNames.back().c_str();
            field.type = type;
            field.aliasCode = std::stoi(parts[2]);
            field.objectOffset = objectOffset;
            field.lengthOffset = (type == EventFieldString) ? objectOffset + 8 : objectOffset;
            field.wireSize = wireSize;
            field.tableCode = std::stoi(parts[3]);
            storage.fields[id].push_back(field);
            objectOffset += (type == EventFieldString) ? 8 : wireSize;
        }
        descriptor.fields = storage.fields[id].data();
        descriptor.aux = nullptr;
        descriptor.fieldCount = static_cast<i32>(storage.fields[id].size());
    }
}

using EventFactory = AchievementEvent* (*)();

template <typename Event>
AchievementEvent* MakeEvent() {
    return new Event();
}

struct EventMeta {
    EventFactory factory = nullptr;
    bool networkCreatable = false;
};

std::array<EventMeta, 0x771>& Meta() {
    static std::array<EventMeta, 0x771> meta{};
    return meta;
}

void InitializeMeta() {
    EventMeta* meta = Meta().data();
#define META(Class, Network) meta[Class::kEventId] = {&MakeEvent<Class>, Network}
    META(AchievementKillBossNpcEvent, true);
    META(AchievementKillNpcEvent, true);
    META(AchievementKillPcEvent, true);
    META(AchievementEquipItemEvent, true);
    META(AchievementUseGroceryEvent, true);
    META(AchievementExpandInventoryEvent, true);
    META(AchievementQuestAcquireEvent, true);
    META(AchievementQuestProgressEvent, true);
    META(AchievementQuestCompleteEvent, true);
    META(AchievementQuestDisposeEvent, true);
    META(AchievementUseSkillToNpcEvent, true);
    META(AchievementDefendNpcSkillEvent, true);
    META(AchievementIncrementRegisterFromClientEvent, false);
    META(AchievementCompleteRequestFromClientEvent, false);
    META(AchievementPcLevelUpEvent, true);
    META(AchievementPcExhaustionEvent, true);
    META(AchievementPcDeadEvent, true);
    META(AchievementExchangeFactionScoreEvent, true);
    META(AchievementDetachPostAttachmentEvent, true);
    META(AchievementTeleportEvent, true);
    META(AchievementManipulateEnv2Event, true);
    META(AchievementDuelResultEvent, true);
    META(AchievementHelpRestorationEvent, true);
    META(AchievementHelpResurrectEvent, true);
    META(AchievementGetContributionScoreEvent, true);
    META(AchievementGiveFactionScoreToRefinerEvent, true);
    META(AchievementPartyBattleResultEvent, true);
    META(AchievementDuelBotChallengeAttractionResultEvent, true);
    META(AchievementGetFieldPlayPointEvent, true);
    META(AchievementSkillTraningSubjectCompleteEvent, true);
    META(AchievementGrowthItemEvent, true);
    META(AchievementAwakeningItemEvent, true);
    META(AchievementAttachEquipGemPieceEvent, true);
    META(AchievementDecomposeItemEvent, true);
    META(AchievementAttachGemToWeaponEvent, true);
    META(AchievementTransformItemEvent, true);
    META(AchievementZeroDurabilityEvent, true);
    META(AchievementRepairItemEvent, true);
    META(AchievementCompleteTakeRewardEvent, true);
    META(AchievementPcLoginEvent, true);
    META(AchievementPcLogoutEvent, true);
    META(AchievementClusterConnectedEvent, false);
    META(AchievementClusterDisconnectedEvent, false);
    META(AchievementDaemonStartEvent, false);
    META(AchievementDaemonStopEvent, false);
    META(AchievementPcIsLoginedEvent, false);
    META(AchievementDebugCommandAddRegisterEvent, true);
    META(AchievementDebugCommandSetRegisterEvent, true);
    META(AchievementDebugCommandDeleteAchievementEvent, true);
    META(AchievementDebugCommandDeleteAllEvent, true);
#undef META
}

void EnsureDescriptors() {
    DescriptorStorage& storage = Storage();
    std::call_once(storage.once, InitializeDescriptors);
    static std::once_flag metaOnce;
    std::call_once(metaOnce, InitializeMeta);
}

void LogCreateFailure(int line, const wchar_t* reason, u16 id, i64 pcdbid, i64 time) {
    LogWrite(0, L"ParseAchievementEvent.cpp", line, reason,
             static_cast<int>(id), pcdbid, time);
}

} // namespace

void ParseAchievementEvent_InitDescriptors() {
    EnsureDescriptors();
}

const EventDescriptor* GetEventDescriptor(u16 eventId) {
    EnsureDescriptors();
    if (eventId >= Storage().descriptors.size()) return nullptr;
    const EventDescriptor& descriptor = Storage().descriptors[eventId];
    return descriptor.name ? &descriptor : nullptr;
}

AchievementEvent* CreateAchievementEvent(u16 eventId) {
    EnsureDescriptors();
    if (eventId >= Meta().size() || !Meta()[eventId].factory) return nullptr;
    return Meta()[eventId].factory();
}

wchar_t* AchievementEvent_DecodeString(const wchar_t* source, i32 count, u16* outLength) {
    if (!outLength) return nullptr;
    *outLength = 0;
    if (count < 0 || (!source && count != 0)) return nullptr;
    const size_t capacity = static_cast<size_t>(count) * 2 + 1;
    wchar_t* destination = new wchar_t[capacity];
    size_t written = 0;
    for (i32 i = 0; i < count; ++i) {
        wchar_t ch = source[i];
        if (ch == L',') {
            destination[written++] = L'#';
        } else if (ch == L'#') {
            destination[written++] = L'#';
            destination[written++] = L'#';
        } else {
            destination[written++] = ch;
        }
    }
    destination[written] = L'\0';
    *outLength = static_cast<u16>(written);
    return destination;
}

AchievementEvent* ParseAchievementEvent_CreateFromPacket(const u8* packet, size_t packetSize) {
    if (!packet || packetSize < 0x28) {
        LogWrite(0, L"ParseAchievementEvent.cpp", 0x1E,
                 L"[achievement-parse], packet decompose failed");
        return nullptr;
    }
    const u16 declaredLength = Read16(packet);
    if (declaredLength < 0x28 || declaredLength > packetSize) {
        LogWrite(0, L"ParseAchievementEvent.cpp", 0x1E,
                 L"[achievement-parse], packet decompose failed");
        return nullptr;
    }

    const u8* cursor = packet + 0x04;
    const u8* const end = packet + declaredLength;
    const i64 time = static_cast<i64>(Read64(cursor));
    const i64 tid = static_cast<i64>(Read64(cursor + 0x08));
    const i64 pcdbid = static_cast<i64>(Read64(cursor + 0x10));
    const i64 hint = static_cast<i64>(Read64(cursor + 0x18));
    const u16 eventId = Read16(cursor + 0x20);
    const i16 clusterId = static_cast<i16>(Read16(cursor + 0x22));
    cursor += 0x24;

    const EventDescriptor* descriptor = GetEventDescriptor(eventId);
    if (!descriptor || eventId >= Meta().size() || !Meta()[eventId].networkCreatable) {
        LogCreateFailure(0x2D,
            L"[achievement-parse], create event failed; invalid event id, event-id:%d, pcdbid:%I64x, time:%I64d",
            eventId, pcdbid, time);
        return nullptr;
    }

    AchievementEvent* event = CreateAchievementEvent(eventId);
    if (!event) {
        LogCreateFailure(0x63,
            L"[achievement-parse], create event failed; invalid event id, event-id:%d, pcdbid:%I64x, time:%I64d",
            eventId, pcdbid, time);
        return nullptr;
    }
    event->SetTime(time);
    event->SetTid(tid);
    event->SetPcDbId(pcdbid);
    event->SetHint(hint);
    event->SetClusterId(clusterId);

    for (i32 i = 0; i < descriptor->fieldCount; ++i) {
        const EventField& field = descriptor->fields[i];
        if (static_cast<size_t>(end - cursor) < static_cast<size_t>(field.wireSize)) {
            event->Release();
            LogCreateFailure(0x78,
                L"[achievement-parse], create event failed; decompose failed, event-id:%d, pcdbid:%I64x, time:%I64d",
                eventId, pcdbid, time);
            return nullptr;
        }
        switch (field.type) {
        case EventFieldU8:
            event->WriteField<u8>(static_cast<size_t>(field.objectOffset), *cursor);
            cursor += 1;
            break;
        case EventFieldU16:
            event->WriteField<u16>(static_cast<size_t>(field.objectOffset), Read16(cursor));
            cursor += 2;
            break;
        case EventFieldU32:
            event->WriteField<u32>(static_cast<size_t>(field.objectOffset), Read32(cursor));
            cursor += 4;
            break;
        case EventFieldU64:
            event->WriteField<u64>(static_cast<size_t>(field.objectOffset), Read64(cursor));
            cursor += 8;
            break;
        case EventFieldO16:
            std::memcpy(reinterpret_cast<u8*>(event) + field.objectOffset, cursor, 16);
            cursor += 16;
            break;
        case EventFieldString: {
            const i32 count = static_cast<i16>(Read16(cursor));
            cursor += 2;
            if (count < 0 || static_cast<size_t>(end - cursor) < static_cast<size_t>(count) * 2) {
                event->Release();
                LogCreateFailure(0x89,
                    L"[achievement-parse], create event failed; decompose string failed, event-id:%d, pcdbid:%I64x, time:%I64d",
                    eventId, pcdbid, time);
                return nullptr;
            }
            u16 length = 0;
            wchar_t* value = AchievementEvent_DecodeString(
                reinterpret_cast<const wchar_t*>(cursor), count, &length);
            if (!value) {
                event->Release();
                LogCreateFailure(0x8F,
                    L"[achievement-parse], create event failed; string allocation failed, event-id:%d, pcdbid:%I64x, time:%I64d",
                    eventId, pcdbid, time);
                return nullptr;
            }
            event->WriteField<wchar_t*>(static_cast<size_t>(field.objectOffset), value);
            event->WriteField<u16>(static_cast<size_t>(field.lengthOffset), length);
            cursor += static_cast<size_t>(count) * 2;
            break;
        }
        default:
            event->Release();
            LogCreateFailure(0x78,
                L"[achievement-parse], create event failed; decompose failed, event-id:%d, pcdbid:%I64x, time:%I64d",
                eventId, pcdbid, time);
            return nullptr;
        }
    }
    return event;
}

} // namespace achievement
