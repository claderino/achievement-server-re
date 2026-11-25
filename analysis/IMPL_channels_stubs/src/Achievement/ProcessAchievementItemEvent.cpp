// Item-related achievement event handlers (original: ProcessAchievementItemEvent.cpp).
#include "ProcessAchievementEvent.h"

#include "AchievementEvents.h"
#include "Pc.h"

#include <vector>

namespace achievement {
namespace {

template <typename T>
T Field(const AchievementEvent* event, size_t offset) {
    return event->ReadField<T>(offset);
}

template <typename Fn>
void ForEachRule(u8 subtype, Fn&& callback) {
    u32 count = 0;
    const RegisterDef* const* rules = DM_Rules(subtype, &count);
    if (!rules) return;
    for (u32 i = 0; i < count; ++i) callback(rules[i]);
}

template <typename Fn>
void ForEachIndexed(RuleMapId mapId, u64 key, Fn&& callback) {
    u32 count = 0;
    const IndexedRule* rules = DM_IndexedRules(mapId, key, &count);
    if (!rules) return;
    for (u32 i = 0; i < count; ++i) callback(rules[i]);
}

void LogInvalidItem(int line, const wchar_t* message, const Pc* pc, u64 key) {
    LogWrite(0, L"ProcessAchievementItemEvent.cpp", line, message,
             pc->pcdbid, static_cast<int>(pc->clusterId), key);
}

void ProcessGrowthItem(const AchievementEvent* event, Pc* pc) {
    const ItemDef* before = DM_FindItem(Field<u64>(event, 0x68));
    if (!before) {
        LogInvalidItem(0x19,
            L"[achievement-event], AchievementGrowthItemEvent; invalid seed item before key, pcdbid:0x%I64x, cluster-id:%d, seed-item-before-key:0x%I64x",
            pc, Field<u64>(event, 0x68));
        return;
    }
    const ItemDef* after = DM_FindItem(Field<u64>(event, 0x70));
    if (!after) {
        LogInvalidItem(0x20,
            L"[achievement-event], AchievementGrowthItemEvent; invalid seed item after key, pcdbid:0x%I64x, cluster-id:%d, seed-item-after-key:0x%I64x",
            pc, Field<u64>(event, 0x70));
        return;
    }
    const ItemDef* feed = DM_FindItem(Field<u64>(event, 0x78));
    if (!feed) {
        LogInvalidItem(0x27,
            L"[achievement-event], AchievementGrowthItemEvent; invalid feed item key, pcdbid:0x%I64x, cluster-id:%d, feed-item-key:0x%I64x",
            pc, Field<u64>(event, 0x78));
        return;
    }
    ForEachRule(30, [&](const RegisterDef* rule) {
        if (rule->SubU64(0) && rule->SubU64(0) != after->brand) return;
        if (rule->SubU64(8) && rule->SubU64(8) != feed->brand) return;
        if (rule->SubI8(0x10) && rule->SubI8(0x10) != static_cast<i8>(before->level)) return;
        if (rule->SubI8(0x11) &&
            !(rule->SubI8(0x11) == static_cast<i8>(after->level) &&
              static_cast<i8>(before->level) < static_cast<i8>(after->level))) return;
        if (rule->SubI8(0x12) && rule->SubI8(0x12) != static_cast<i8>(feed->level)) return;
        pc->AddRegister(const_cast<RegisterDef*>(rule), 1);
    });
}

void ProcessAwakeningItem(const AchievementEvent* event, Pc* pc) {
    const ItemDef* before = DM_FindItem(Field<u64>(event, 0x68));
    if (!before) {
        LogInvalidItem(0x5D,
            L"[achievement-event], AchievementAwakeningItemEvent; invalid seed item before key, pcdbid:0x%I64x, cluster-id:%d, seed-item-before-key:0x%I64x",
            pc, Field<u64>(event, 0x68));
        return;
    }
    const ItemDef* after = DM_FindItem(Field<u64>(event, 0x70));
    if (!after) {
        LogInvalidItem(0x64,
            L"[achievement-event], AchievementAwakeningItemEvent; invalid seed item after key, pcdbid:0x%I64x, cluster-id:%d, seed-item-after-key:0x%I64x",
            pc, Field<u64>(event, 0x70));
        return;
    }
    (void)before;
    ForEachRule(38, [&](const RegisterDef* rule) {
        if (rule->SubU64(0) && rule->SubU64(0) != after->brand) return;
        if (rule->Sub(8) && rule->Sub(8) != after->equipType) return;
        if (rule->Sub(9) == 1 && Field<u8>(event, 0x88) == 0) return;
        if (rule->Sub(9) == 2 && Field<u8>(event, 0x88) != 0) return;
        pc->AddRegister(const_cast<RegisterDef*>(rule), 1);
    });
}

void ProcessAttachEquipGemPiece(const AchievementEvent* event, Pc* pc) {
    const ItemDef* primary = DM_FindItem(Field<u64>(event, 0x68));
    if (!primary) {
        LogInvalidItem(0x8C,
            L"[achievement-event], AchievementAttachEquipGemPieceEvent; invalid primary item key, pcdbid:0x%I64x, cluster-id:%d, primary-item-key:0x%I64x",
            pc, Field<u64>(event, 0x68));
        return;
    }
    const ItemDef* secondary = DM_FindItem(Field<u64>(event, 0x70));
    if (!secondary) {
        LogInvalidItem(0x93,
            L"[achievement-event], AchievementAttachEquipGemPieceEvent; invalid secondary item key, pcdbid:0x%I64x, cluster-id:%d, secondary-item-key:0x%I64x",
            pc, Field<u64>(event, 0x70));
        return;
    }
    ForEachRule(31, [&](const RegisterDef* rule) {
        if (rule->SubU64(0) && rule->SubU64(0) != primary->brand) return;
        if (rule->SubU64(8) && rule->SubU64(8) != secondary->brand) return;
        if (rule->SubI8(0x10) && rule->SubI8(0x10) != static_cast<i8>(primary->grade)) return;
        if (rule->SubI8(0x11) && rule->SubI8(0x11) != static_cast<i8>(secondary->grade)) return;
        if (rule->Sub(0x12) && Field<u16>(event, 0x7A) != Field<u16>(event, 0x7C)) return;
        pc->AddRegister(const_cast<RegisterDef*>(rule), 1);
    });
}

void ProcessDecomposeItem(const AchievementEvent* event, Pc* pc) {
    const u64 key = Field<u64>(event, 0xD0);
    const ItemDef* item = DM_FindItem(key);
    if (!item) {
        LogInvalidItem(0xC5,
            L"[achievement-event], AchievementDecomposeItemEvent; invalid decompose item key, pcdbid:0x%I64x, cluster-id:%d, decompose-item-key:0x%I64x",
            pc, key);
        return;
    }
    const bool weaponGem = item->subtype == 3 && item->gemKind == 1;
    const bool accessoryGem = item->subtype == 3 && item->gemKind == 2;
    ForEachRule(32, [&](const RegisterDef* rule) {
        if (rule->SubU64(0) && rule->SubU64(0) != item->brand) return;
        if (rule->SubI8(8) && rule->SubI8(8) != static_cast<i8>(item->grade)) return;
        if (rule->SubI8(9) && rule->SubI8(9) != static_cast<i8>(item->level)) return;
        if (rule->Sub(0x0A) && rule->Sub(0x0A) != item->equipType) return;
        if (rule->Sub(0x0B) && !accessoryGem) return;
        if (rule->SubI8(0x0C) && (!weaponGem || rule->SubI8(0x0C) != static_cast<i8>(item->gemLevel))) return;
        pc->AddRegister(const_cast<RegisterDef*>(rule), 1);
    });
    ForEachIndexed(RuleMapDecomposeItem, key, [&](const IndexedRule& indexed) {
        if (indexed.record) pc->OrRegister(indexed.record, u64{1} << (indexed.index & 63));
    });
    ForEachRule(34, [&](const RegisterDef* rule) {
        if (rule->SubU64(0) && rule->SubU64(0) != item->brand) return;
        if (rule->SubI8(8) && rule->SubI8(8) != static_cast<i8>(item->grade)) return;
        if (rule->SubI8(9) && rule->SubI8(9) != static_cast<i8>(item->level)) return;
        for (u32 slot = 0; slot < 8; ++slot) {
            if (rule->Sub(0x0A + slot) && rule->Sub(0x0A + slot) == item->equipType) {
                pc->OrRegister(const_cast<RegisterDef*>(rule), u64{1} << slot);
                break;
            }
        }
    });
    if (weaponGem) {
        ForEachRule(35, [&](const RegisterDef* rule) {
            if (rule->SubU64(0) && rule->SubU64(0) != item->brand) return;
            if (rule->SubI8(8) && rule->SubI8(8) != static_cast<i8>(item->grade)) return;
            for (u32 slot = 0; slot < 8; ++slot) {
                if (rule->SubI8(9 + slot) && rule->SubI8(9 + slot) == static_cast<i8>(item->gemLevel)) {
                    pc->OrRegister(const_cast<RegisterDef*>(rule), u64{1} << slot);
                    break;
                }
            }
        });
    }
}

void ProcessAttachGemToWeapon(const AchievementEvent* event, Pc* pc) {
    const u64 weaponKey = Field<u64>(event, 0x68);
    const u64 gemKey = Field<u64>(event, 0x70);
    const ItemDef* weapon = DM_FindItem(weaponKey);
    if (!weapon) {
        LogInvalidItem(0x161,
            L"[achievement-event], AchievementAttachGemToWeaponEvent; invalid weapon item key, pcdbid:0x%I64x, cluster-id:%d, weapon-item-key:0x%I64x",
            pc, weaponKey);
        return;
    }
    const ItemDef* gem = DM_FindItem(gemKey);
    if (!gem) {
        LogInvalidItem(0x168,
            L"[achievement-event], AchievementAttachGemToWeaponEvent; invalid gem item key (invalid key), pcdbid:0x%I64x, cluster-id:%d, gem-item-key:0x%I64x",
            pc, gemKey);
        return;
    }
    if (gem->subtype != 3 || gem->gemKind != 1) {
        LogInvalidItem(0x174,
            L"[achievement-event], AchievementAttachGemToWeaponEvent; invalid gem item key (not weapon gem), pcdbid:0x%I64x, cluster-id:%d, gem-item-key:0x%I64x",
            pc, gemKey);
        return;
    }
    ForEachRule(36, [&](const RegisterDef* rule) {
        if (rule->SubU64(0) && rule->SubU64(0) != weapon->brand) return;
        if (rule->SubI8(8) && rule->SubI8(8) != static_cast<i8>(weapon->grade)) return;
        if (rule->SubI64(0x10) && rule->SubI64(0x10) != static_cast<i8>(gem->grade)) return;
        if (rule->SubI8(0x18) && rule->SubI8(0x18) != static_cast<i8>(gem->grade)) return;
        if (rule->SubI8(0x19) && rule->SubI8(0x19) != static_cast<i8>(gem->gemLevel)) return;
        pc->AddRegister(const_cast<RegisterDef*>(rule), 1);
    });
    ForEachRule(37, [&](const RegisterDef* rule) {
        if (rule->SubU64(0) && rule->SubU64(0) != weapon->brand) return;
        if (rule->SubI8(8) && rule->SubI8(8) != static_cast<i8>(weapon->grade)) return;
        for (u32 slot = 0; slot < 8; ++slot) {
            if (rule->SubU64(0x10 + slot * 8) && rule->SubU64(0x10 + slot * 8) == static_cast<u64>(gem->id)) {
                pc->OrRegister(const_cast<RegisterDef*>(rule), u64{1} << slot);
                break;
            }
        }
    });
}

void ProcessTransformItem(const AchievementEvent* event, Pc* pc) {
    const size_t keyOffsets[] = {0x68,0x70,0x78,0x80,0x88,0x90,0x98,0xA0,0xA8,0xB0};
    std::vector<const ItemDef*> items;
    for (size_t offset : keyOffsets) {
        const u64 key = Field<u64>(event, offset);
        if (key) {
            const ItemDef* item = DM_FindItem(key);
            if (item) items.push_back(item);
        }
    }
    if (items.empty()) {
        LogInvalidItem(0x1D4,
            L"[achievement-event], AchievementTransformItemEvent; invalid transformed item key, pcdbid:0x%I64x, cluster-id:%d, result-01:0x%I64x",
            pc, Field<u64>(event, 0x68));
        return;
    }
    const u8 result = Field<u8>(event, 0xD8);
    if (result < 1 || result > 4) {
        LogWrite(0, L"ProcessAchievementItemEvent.cpp", 0x1E0,
            L"[achievement-event], AchievementTransformItemEvent; invalid transform result, pcdbid:0x%I64x, cluster-id:%d, result:%d",
            pc->pcdbid, static_cast<int>(pc->clusterId), static_cast<int>(result));
        return;
    }
    ForEachRule(39, [&](const RegisterDef* rule) {
        if (rule->Sub(0x0A) && rule->Sub(0x0A) != result) return;
        for (const ItemDef* item : items) {
            if ((!rule->SubU64(0) || rule->SubU64(0) == item->brand) &&
                (!rule->Sub(8) || rule->Sub(8) == item->equipType) &&
                (!rule->Sub(9) || rule->Sub(9) == item->level)) {
                pc->AddRegister(const_cast<RegisterDef*>(rule), 1);
                break;
            }
        }
    });
    ForEachRule(40, [&](const RegisterDef* rule) {
        if (rule->Sub(8) && rule->Sub(8) != result) return;
        for (const ItemDef* item : items) {
            if (rule->SubU64(0) == 0 || rule->SubU64(0) == static_cast<u64>(item->id)) {
                pc->AddRegister(const_cast<RegisterDef*>(rule), 1);
                break;
            }
        }
    });
}

void ProcessDurabilityItem(const AchievementEvent* event, Pc* pc, u8 subtype, int line,
                           const wchar_t* message) {
    const u64 key = Field<u64>(event, 0x68);
    const ItemDef* item = DM_FindItem(key);
    if (!item) {
        LogInvalidItem(line, message, pc, key);
        return;
    }
    ForEachRule(subtype, [&](const RegisterDef* rule) {
        if ((rule->SubU64(0) == 0 || rule->SubU64(0) == item->brand) &&
            (rule->Sub(8) == 0 || rule->Sub(8) == item->equipType)) {
            pc->AddRegister(const_cast<RegisterDef*>(rule), 1);
        }
    });
}

} // namespace

void ProcessAchievementItemEvent_Dispatch(AchievementEvent* event, Pc* pc) {
    if (!event || !pc) return;
    switch (event->EventId()) {
    case 1100: ProcessGrowthItem(event, pc); break;
    case 1101: ProcessAwakeningItem(event, pc); break;
    case 1102: ProcessAttachEquipGemPiece(event, pc); break;
    case 1103: ProcessDecomposeItem(event, pc); break;
    case 1104: ProcessAttachGemToWeapon(event, pc); break;
    case 1105: ProcessTransformItem(event, pc); break;
    case 1106:
        ProcessDurabilityItem(event, pc, 41, 0x23C,
            L"[achievement-event], AchievementZeroDurabilityEvent; invalid item key, pcdbid:0x%I64x, cluster-id:%d, item-key:0x%I64x");
        break;
    case 1107:
        ProcessDurabilityItem(event, pc, 42, 0x25C,
            L"[achievement-event], AchievementRepairItemEvent; invalid item key, pcdbid:0x%I64x, cluster-id:%d, item-key:0x%I64x");
        break;
    default: break;
    }
}

} // namespace achievement
