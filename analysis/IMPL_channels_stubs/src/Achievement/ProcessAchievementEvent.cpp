// Non-item achievement event handlers. Rule offsets are the original DataManager record
// offsets; Sub*(x) addresses RegisterDef +0x68+x.
#include "ProcessAchievementEvent.h"

#include "AchievementEventManager.h"
#include "AchievementEvents.h"
#include "Pc.h"

#include <algorithm>
#include <cstring>
#include <ctime>
#include <new>

namespace achievement {
namespace {

template <typename T>
T Field(const AchievementEvent* event, size_t offset) {
    return event->ReadField<T>(offset);
}

const wchar_t* StringField(const AchievementEvent* event, size_t offset) {
    return Field<const wchar_t*>(event, offset);
}

template <typename Fn>
void ForEachRule(u8 subtype, Fn&& callback) {
    u32 count = 0;
    const RegisterDef* const* rules = DM_Rules(subtype, &count);
    if (!rules) return;
    for (u32 i = 0; i < count; ++i) callback(rules[i]);
}

template <typename Fn>
void ForEachRuleUntil(u8 subtype, Fn&& callback) {
    u32 count = 0;
    const RegisterDef* const* rules = DM_Rules(subtype, &count);
    if (!rules) return;
    for (u32 i = 0; i < count; ++i) {
        if (callback(rules[i])) break;
    }
}

template <typename Fn>
void ForEachIndexed(RuleMapId mapId, u64 key, Fn&& callback) {
    u32 count = 0;
    const IndexedRule* rules = DM_IndexedRules(mapId, key, &count);
    if (!rules) return;
    for (u32 i = 0; i < count; ++i) callback(rules[i]);
}

bool DeliveryReasonMatches(u8 ruleReason, u8 eventReason) {
    return ruleReason == 0 || ruleReason == eventReason ||
           (ruleReason == 10 && (eventReason == 6 || eventReason == 7));
}

bool ZoneListMatches(const RegisterDef* rule, u32 zone) {
    if (rule->SubI32(0) == 0) return true;
    for (u32 i = 0; i < 4; ++i) {
        if (rule->SubI32(i * 4) == static_cast<i32>(zone)) return true;
    }
    return false;
}

void ProcessKillBossNpc(const AchievementEvent* event, Pc* pc) {
    ForEachIndexed(RuleMapBossNpc, Field<u64>(event, 0x68), [&](const IndexedRule& indexed) {
        const RegisterDef* rule = indexed.record;
        if (!rule) return;
        if (rule->Sub(0x08) && event->PcDbId() != Field<i64>(event, 0x70)) return;
        if (rule->Sub(0x09) && event->PcDbId() != Field<i64>(event, 0x78)) return;
        if (rule->SubI8(0x0A) >= 1 && Field<u8>(event, 0x80) > rule->SubI8(0x0A)) return;
        if (rule->Sub(0x0C) && rule->Sub(0x0C) != Field<u8>(event, 0x81)) return;
        const u8 partyCount = Field<u8>(event, 0x82);
        if (rule->Sub(0x0D) && rule->Sub(0x0D) > partyCount) return;
        if (rule->Sub(0x0E) && partyCount > rule->Sub(0x0E)) return;
        if (rule->SubI16(0x10) != 0 && Field<u64>(event, 0xE8) > static_cast<u64>(rule->SubI16(0x10))) return;
        if (rule->Sub(0x0F)) {
            if (partyCount < 2) return;
            const u64 memberIds[] = {
                Field<u64>(event, 0x88), Field<u64>(event, 0x98), Field<u64>(event, 0xA8),
                Field<u64>(event, 0xB8), Field<u64>(event, 0xC8), Field<u64>(event, 0xD8)
            };
            const u8 memberJobs[] = {
                Field<u8>(event, 0x91), Field<u8>(event, 0xA1), Field<u8>(event, 0xB1),
                Field<u8>(event, 0xC1), Field<u8>(event, 0xD1), Field<u8>(event, 0xE1)
            };
            u8 firstJob = 0;
            bool found = false;
            for (u32 i = 0; i < 6; ++i) {
                if (!memberIds[i]) continue;
                if (!found) {
                    firstJob = memberJobs[i];
                    found = true;
                } else if (memberJobs[i] != firstJob) {
                    return;
                }
            }
        }
        pc->AddRegister(const_cast<RegisterDef*>(rule), 1);
    });
}

void ProcessKillNpc(const AchievementEvent* event, Pc* pc) {
    const NpcDef* npc = DM_FindNpc(Field<u64>(event, 0x68));
    if (!npc) return;
    ForEachIndexed(RuleMapKillNpc, Field<u64>(event, 0x68), [&](const IndexedRule& indexed) {
        const RegisterDef* rule = indexed.record;
        if (!rule) return;
        const u64 faction = rule->SubU64(0x40);
        if (faction == 0 || faction == npc->faction) pc->AddRegister(const_cast<RegisterDef*>(rule), 1);
    });
}

void ProcessKillPc(const AchievementEvent* event, Pc* pc) {
    const i32 levelDelta = static_cast<i32>(static_cast<i8>(Field<u8>(event, 0x81))) -
                           static_cast<i32>(static_cast<i8>(Field<u8>(event, 0x69)));
    ForEachRule(3, [&](const RegisterDef* rule) {
        const u64 faction = rule->SubU64(0);
        if (faction && static_cast<i64>(faction) != static_cast<i8>(Field<u8>(event, 0x80))) return;
        if (rule->Sub(0x09) && rule->Sub(0x09) != Field<u8>(event, 0x82)) return;
        if (rule->Sub(0x08) && rule->Sub(0x08) != Field<u8>(event, 0x83)) return;
        if (rule->SubI8(0x0A) && levelDelta < rule->SubI8(0x0A)) return;
        if (rule->SubI8(0x0B) && levelDelta > rule->SubI8(0x0B)) return;
        if (!ZoneListMatches(rule, Field<u32>(event, 0x88))) return;
        pc->AddRegister(const_cast<RegisterDef*>(rule), 1);
    });
}

void ProcessEquipItem(const AchievementEvent* event, Pc* pc) {
    const size_t slotOffsets[] = {
        0x68,0x70,0x78,0x80,0x88,0x90,0x98,0xA0,0xA8,0xB0,0xB8,0xC0,0xC8,0xD0,0xD8,0xE0,0xE8,0xF0,
        0x158,0x160,0x168,0x170,0x178,0x180
    };
    std::vector<const ItemDef*> items;
    for (size_t offset : slotOffsets) {
        const u64 key = Field<u64>(event, offset);
        items.push_back(key ? DM_FindItem(key) : nullptr);
    }
    ForEachRule(4, [&](const RegisterDef* rule) {
        u64 mask = 0;
        for (u32 slot = 0; slot < 8; ++slot) {
            const u64 brand = rule->SubU64(slot * 8);
            if (!brand) continue;
            for (const ItemDef* item : items) {
                if (item && brand == item->brand &&
                    (!rule->Sub(0x40 + slot) || rule->Sub(0x40 + slot) == item->equipType) &&
                    rule->SubI8(0x48 + slot) <= static_cast<i8>(item->level)) {
                    mask |= u64{1} << slot;
                    break;
                }
            }
        }
        if (mask) pc->OrRegister(const_cast<RegisterDef*>(rule), mask);
    });
    ForEachRule(5, [&](const RegisterDef* rule) {
        u64 mask = 0;
        for (u32 slot = 0; slot < 8; ++slot) {
            const u64 itemId = rule->SubU64(slot * 8);
            if (!itemId) continue;
            for (const ItemDef* item : items) {
                if (item && itemId == static_cast<u64>(item->id)) {
                    mask |= u64{1} << slot;
                    break;
                }
            }
        }
        if (mask) pc->OrRegister(const_cast<RegisterDef*>(rule), mask);
    });
}

void ProcessUseGrocery(const AchievementEvent* event, Pc* pc) {
    const u64 key = Field<u64>(event, 0x68);
    ForEachIndexed(RuleMapUseGrocery, key, [&](const IndexedRule& indexed) {
        if (indexed.record) pc->AddRegister(indexed.record, 1);
    });
    ForEachIndexed(RuleMapUseGroceryBit, key, [&](const IndexedRule& indexed) {
        if (indexed.record) pc->OrRegister(indexed.record, u64{1} << (indexed.index & 63));
    });
    const ItemDef* item = DM_FindItem(key);
    if (!item) return;
    ForEachRule(8, [&](const RegisterDef* rule) {
        for (u32 slot = 0; slot < 8; ++slot) {
            if (rule->SubU64(slot * 8) != 0 && rule->SubU64(slot * 8) == item->brand) {
                pc->OrRegister(const_cast<RegisterDef*>(rule), u64{1} << slot);
                break;
            }
        }
    });
}

void ProcessQuestComplete(const AchievementEvent* event, Pc* pc) {
    const u16 questId = Field<u16>(event, 0x68);
    ForEachIndexed(RuleMapQuestComplete, questId, [&](const IndexedRule& indexed) {
        const RegisterDef* rule = indexed.record;
        if (rule && (rule->SubU64(0) == 0 || rule->SubU64(0) == questId)) {
            pc->AddRegister(const_cast<RegisterDef*>(rule), 1);
        }
    });
    const QuestDef* quest = DM_FindQuest(questId);
    if (!quest) return;
    ForEachRule(16, [&](const RegisterDef* rule) {
        if ((!rule->Sub(0) || rule->Sub(0) == quest->resetType) &&
            (!rule->Sub(1) || rule->Sub(1) == quest->resetByAcquireTime)) {
            pc->AddRegister(const_cast<RegisterDef*>(rule), 1);
        }
    });
    if ((quest->category == 5 || quest->category == 6) && quest->tendency) {
        ForEachRule(17, [&](const RegisterDef* rule) {
            if (rule->SubU64(0x08) != 0 && rule->SubU64(0x08) == reinterpret_cast<u64>(quest->tendency->alias) &&
                rule->Sub(0x10) == quest->tendency->category) {
                pc->AddRegister(const_cast<RegisterDef*>(rule), 1);
            }
        });
    }
}

void ProcessUseSkillToNpc(const AchievementEvent* event, Pc* pc) {
    const u64 skillKey = Field<u64>(event, 0x68);
    const u64 targetNpc = Field<u64>(event, 0x70);
    ForEachIndexed(RuleMapUseSkillToNpc, skillKey, [&](const IndexedRule& indexed) {
        const RegisterDef* rule = indexed.record;
        if (!rule) return;
        if (rule->SubU64(0x08) && rule->SubU64(0x08) != targetNpc) return;
        bool targetFound = false;
        for (u32 i = 0; i < 4; ++i) {
            if (rule->SubU64(0x30 + i * 8) == targetNpc) {
                targetFound = true;
                break;
            }
        }
        if (!targetFound) return;
        if (rule->Sub(0x51) && !Field<u8>(event, 0x89)) return;
        const u8 effect = rule->Sub(0x50);
        if (effect) {
            u64 bits;
            if (effect < 'A') bits = Field<u64>(event, 0x78);
            else if (effect <= 0x80) bits = Field<u64>(event, 0x80);
            else return;
            const u32 bit = effect <= 0x80 ? (effect < 'A' ? effect - '1' : effect - 'A') : 0;
            if (!(bits & (u64{1} << (bit & 63)))) return;
        }
        pc->AddRegister(const_cast<RegisterDef*>(rule), 1);
    });
    ForEachIndexed(RuleMapGadgetToNpc, targetNpc, [&](const IndexedRule& indexed) {
        const RegisterDef* rule = indexed.record;
        if (rule && (rule->SubU64(0x08) == 0 || rule->SubU64(0x08) == targetNpc)) {
            pc->AddRegister(const_cast<RegisterDef*>(rule), 1);
        }
    });
}

void ProcessDefendNpcSkill(const AchievementEvent* event, Pc* pc) {
    const size_t keyOffsets[] = {0x80,0x88,0x90,0x98,0xA0,0xA8,0xB0,0xB8,0xC0,0xC8};
    std::vector<u64> skills;
    for (size_t offset : keyOffsets) {
        const u64 key = Field<u64>(event, offset);
        if (key) skills.push_back(key);
    }
    ForEachIndexed(RuleMapDefendNpcSkill, Field<u64>(event, 0x70), [&](const IndexedRule& indexed) {
        const RegisterDef* rule = indexed.record;
        if (!rule || rule->Sub(0x32) != Field<u8>(event, 0x78)) return;
        for (u64 skill : skills) {
            if (DM_SkillDerivedMatches(skill, rule->id)) {
                pc->AddRegister(const_cast<RegisterDef*>(rule), 1);
                break;
            }
        }
    });
}

void ProcessIncrementFromClient(const AchievementEvent* event, Pc* pc) {
    const u16 id = Field<u16>(event, 0x68);
    const i16 value = Field<i16>(event, 0x6A);
    const RegisterDef* rule = DM_FindRegister(id);
    if (!rule) {
        LogWrite(0, L"ProcessAchievementEvent.cpp", 0x30D,
            L"[achievement-event], invalid register id, pcdbid:0x%I64x, cluster-id:%d, register-id:%d, register-value:%d",
            event->PcDbId(), static_cast<int>(event->ClusterId()), static_cast<int>(id), static_cast<int>(value));
        return;
    }
    if (!rule->incrementFromClient) {
        LogWrite(0, L"ProcessAchievementEvent.cpp", 0x313,
            L"[achievement-event], cannot increment from client, pcdbid:0x%I64x, cluster-id:%d, register-id:%d, register-value:%d",
            event->PcDbId(), static_cast<int>(event->ClusterId()), static_cast<int>(id), static_cast<int>(value));
        return;
    }
    pc->AddRegister(const_cast<RegisterDef*>(rule), value);
}

void ProcessCompleteFromClient(const AchievementEvent* event, Pc* pc) {
    const u16 id = Field<u16>(event, 0x68);
    const u16 step = Field<u16>(event, 0x6A);
    const AchievementDef* definition = DM_FindAchievement(id, step, pc->job, true);
    if (!definition) {
        LogWrite(0, L"ProcessAchievementEvent.cpp", 0x325,
            L"[achievement-event], invalid achievement id / step, pcdbid:0x%I64x, cluster-id:%d, achievement-id:%d, achievement-step:%d",
            event->PcDbId(), static_cast<int>(event->ClusterId()), static_cast<int>(id), static_cast<int>(step));
        return;
    }
    if (!definition->completeFromClient) {
        LogWrite(0, L"ProcessAchievementEvent.cpp", 0x32C,
            L"[achievement-event], cannot complete from client, pcdbid:0x%I64x, cluster-id:%d, achievement-id:%d, achievement-step:%d",
            event->PcDbId(), static_cast<int>(event->ClusterId()), static_cast<int>(id), static_cast<int>(step));
        return;
    }
    pc->CompleteAchievement(_time64(nullptr), const_cast<AchievementDef*>(definition));
}

void ProcessDetachPostAttachment(const AchievementEvent* event, Pc* pc) {
    std::vector<u64> keys;
    std::vector<u32> counts;
    const size_t keyOffsets[] = {0x68,0x70,0x78,0x80,0x88,0x90,0x98,0xA0,0xA8,0xB0};
    const size_t countOffsets[] = {0xB8,0xBC,0xC0,0xC4,0xC8,0xCC,0xD0,0xD4,0xD8,0xDC};
    for (u32 i = 0; i < 10; ++i) {
        const u64 key = Field<u64>(event, keyOffsets[i]);
        if (key) {
            keys.push_back(key);
            counts.push_back(Field<u32>(event, countOffsets[i]));
        }
    }
    const u8 reason = Field<u8>(event, 0xE0);
    if (reason > 9) {
        LogWrite(0, L"ProcessAchievementEvent.cpp", 0x3CF,
            L"[achievement-event], unknown delivery reason, pcdbid:0x%I64x, cluster-id:%d, reason:%d",
            pc->pcdbid, static_cast<int>(pc->clusterId), static_cast<int>(reason));
        return;
    }
    const u64 money = Field<u64>(event, 0xE8);
    ForEachRule(43, [&](const RegisterDef* rule) {
        if (DeliveryReasonMatches(rule->Sub(0), reason) &&
            (rule->SubI32(4) == 0 || static_cast<i64>(money) >= rule->SubI32(4))) {
            pc->AddRegister(const_cast<RegisterDef*>(rule), 1);
        }
    });
    if (money > 0) {
        ForEachRule(44, [&](const RegisterDef* rule) {
            if (DeliveryReasonMatches(rule->Sub(0), reason)) {
                pc->AddRegister(const_cast<RegisterDef*>(rule), static_cast<i64>(money));
            }
        });
    }
    if (!keys.empty()) {
        ForEachRule(45, [&](const RegisterDef* rule) {
            if (!DeliveryReasonMatches(rule->Sub(8), reason)) return;
            i64 total = 0;
            for (size_t i = 0; i < keys.size(); ++i) {
                if (keys[i] == rule->SubU64(0)) total += counts[i];
            }
            if (total > 0) pc->AddRegister(const_cast<RegisterDef*>(rule), total);
        });
        ForEachRule(46, [&](const RegisterDef* rule) {
            if (!DeliveryReasonMatches(rule->Sub(0x28), reason)) return;
            u64 mask = 0;
            for (u32 slot = 0; slot < 8; ++slot) {
                const u64 wanted = rule->SubU64(slot * 8);
                if (!wanted) continue;
                for (size_t i = 0; i < keys.size(); ++i) {
                    if (wanted == keys[i] && counts[i] > 0) {
                        mask |= u64{1} << slot;
                        break;
                    }
                }
            }
            if (mask) pc->OrRegister(const_cast<RegisterDef*>(rule), mask);
        });
    }
}

void ProcessHelp(const AchievementEvent* event, Pc* pc, u8 subtype) {
    if (event->PcDbId() == Field<i64>(event, 0x68)) return;
    ForEachRule(subtype, [&](const RegisterDef* rule) {
        if (ZoneListMatches(rule, Field<u32>(event, 0x70))) {
            pc->AddRegister(const_cast<RegisterDef*>(rule), 1);
        }
    });
}

void ProcessContribution(const AchievementEvent* event, Pc* pc) {
    const u64 npc = Field<u64>(event, 0x68);
    ForEachIndexed(RuleMapContributionCount, npc, [&](const IndexedRule& indexed) {
        if (indexed.record && indexed.record->SubU64(indexed.index * 8) == npc) {
            pc->AddRegister(indexed.record, 1);
        }
    });
    ForEachIndexed(RuleMapContributionScore, npc, [&](const IndexedRule& indexed) {
        if (indexed.record && indexed.record->SubU64(indexed.index * 8) == npc) {
            pc->AddRegister(indexed.record, static_cast<i64>(Field<u64>(event, 0x70)));
        }
    });
}

void ProcessPartyBattle(const AchievementEvent* event, Pc* pc) {
    const u8 type = Field<u8>(event, 0x68);
    const u8 result = Field<u8>(event, 0x69);
    if (result == 1) {
        ForEachRuleUntil(53, [&](const RegisterDef* rule) {
            const u8 ruleType = rule->Sub(0);
            if ((ruleType == 1 && type == 1) || (ruleType == 2 && type == 2)) {
                pc->AddRegister(const_cast<RegisterDef*>(rule), 1);
                return true;
            }
            return false;
        });
    }
    if (result >= 1 && result <= 3) {
        ForEachRuleUntil(54, [&](const RegisterDef* rule) {
            const u8 ruleType = rule->Sub(0);
            if ((ruleType == 1 && type == 1) || (ruleType == 2 && type == 2)) {
                pc->AddRegister(const_cast<RegisterDef*>(rule), 1);
                return true;
            }
            return false;
        });
    }
}

void ProcessCompleteTakeReward(const AchievementEvent* event, Pc* pc) {
    if (!pc) return;
    const u16 id = Field<u16>(event, 0x70);
    const u16 step = Field<u16>(event, 0x72);
    const u16 job = Field<u16>(event, 0x74);
    const u64 escrowId = Field<u64>(event, 0x68);
    const u32 netError = Field<u32>(event, 0x78);
    const AchievementDef* definition = DM_FindAchievement(id, step, static_cast<u8>(job), true);
    i32 reason = 6;
    if (definition) {
        reason = pc->RecordTakeStepReward(const_cast<AchievementDef*>(definition),
                                          static_cast<i16>(step), escrowId,
                                          static_cast<u8>(job), netError);
    }
    if (reason != 0) pc->SendCompleteTakeRewardFail(id, step, job, escrowId, reason);
}

void ProcessLogin(const AchievementEvent* event, AchievementEventManager* manager, Pc* pc) {
    const wchar_t* pcName = StringField(event, 0x88);
    if (!pc) {
        pc = new (std::nothrow) Pc(manager);
        if (!pc) {
            LogWrite(0, L"ProcessAchievementEvent.cpp", 0xA1,
                L"[pc-load], pc create failed; memory allocation failed, pcdbid:0x%I64x, pcname:%s",
                event->PcDbId(), pcName ? pcName : L"");
            return;
        }
        if (!pc->Load(event->Tid(), event->PcDbId(), Field<i64>(event, 0x78), pcName,
                      Field<u8>(event, 0x73), Field<u8>(event, 0x74), Field<u8>(event, 0x75),
                      event->ClusterId())) {
            LogWrite(0, L"ProcessAchievementEvent.cpp", 0xA7,
                L"[pc-load], pc load failed, pcdbid:0x%I64x, pcname:%s",
                event->PcDbId(), pcName ? pcName : L"");
            pc->Release();
            return;
        }
        // Original caller deliberately ignores the boolean return from LoadPc.
        manager->LoadPc(pc);
    } else {
        pc->Relogin(event->Tid(), event->PcDbId(), Field<i64>(event, 0x78), pcName,
                    Field<u8>(event, 0x73), Field<u8>(event, 0x74), Field<u8>(event, 0x75),
                    event->ClusterId());
    }
    // The original sends the loaded snapshot before applying login-supplied derived registers.
    pc->SendFullState();
    pc->SetLevelMastery(Field<u16>(event, 0x6A), Field<u16>(event, 0x6C));
    pc->SetSizes(Field<u8>(event, 0x70), Field<u8>(event, 0x71), Field<u8>(event, 0x72));
    pc->SetDuelGrades(Field<u8>(event, 0x80), Field<u8>(event, 0x81));
}

} // namespace

void ProcessAchievementEvent_Dispatch(AchievementEvent* event,
                                      AchievementEventManager* manager,
                                      Pc* pc) {
    if (!event) return;
    switch (event->EventId()) {
    case 1001: ProcessKillBossNpc(event, pc); break;
    case 1002: ProcessKillNpc(event, pc); break;
    case 1003: ProcessKillPc(event, pc); break;
    case 1004: ProcessEquipItem(event, pc); break;
    case 1005: ProcessUseGrocery(event, pc); break;
    case 1006:
        if (pc) pc->SetSizes(Field<u8>(event, 0x68), Field<u8>(event, 0x69), Field<u8>(event, 0x6A));
        break;
    case 1007:
    case 1008:
    case 1010:
        break;
    case 1009: ProcessQuestComplete(event, pc); break;
    case 1011: ProcessUseSkillToNpc(event, pc); break;
    case 1012: ProcessDefendNpcSkill(event, pc); break;
    case 1013: if (pc) ProcessIncrementFromClient(event, pc); break;
    case 1014: if (pc) ProcessCompleteFromClient(event, pc); break;
    case 1015:
        if (pc) pc->SetLevelMastery(Field<u16>(event, 0x6A), Field<u16>(event, 0x6C));
        break;
    case 1016:
        if (pc) ForEachRule(12, [&](const RegisterDef* rule) { pc->AddRegister(const_cast<RegisterDef*>(rule), 1); });
        break;
    case 1017:
        if (pc) ForEachRule(13, [&](const RegisterDef* rule) {
            if ((!rule->Sub(0) || Field<u8>(event, 0x69)) &&
                (!rule->Sub(1) || Field<u8>(event, 0x68))) {
                pc->AddRegister(const_cast<RegisterDef*>(rule), 1);
            }
        });
        break;
    case 1019:
        if (pc) ForEachRule(21, [&](const RegisterDef* rule) {
            if ((rule->SubU64(0) == 0 || rule->SubU64(0) == Field<u64>(event, 0x68)) &&
                rule->SubI8(8) <= static_cast<i32>(Field<u32>(event, 0x70))) {
                pc->AddRegister(const_cast<RegisterDef*>(rule), 1);
            }
        });
        break;
    case 1020: if (pc) ProcessDetachPostAttachment(event, pc); break;
    case 1021:
        if (pc) ForEachRule(22, [&](const RegisterDef* rule) {
            if (rule->SubU64(0) == 0 || rule->SubU64(0) == Field<u64>(event, 0x68)) {
                pc->AddRegister(const_cast<RegisterDef*>(rule), 1);
            }
        });
        break;
    case 1022:
        if (pc) ForEachIndexed(RuleMapManipulateEnv2, Field<u64>(event, 0x68), [&](const IndexedRule& indexed) {
            if (indexed.record) {
                const u8 state = indexed.record->Sub(0x40 + indexed.index);
                if (state == 0 || state == Field<u8>(event, 0x70)) pc->AddRegister(indexed.record, 1);
            }
        });
        break;
    case 1023:
        if (pc) {
            if (Field<u8>(event, 0x69) == 1) {
                ForEachRule(18, [&](const RegisterDef* rule) {
                    const u8 type = rule->Sub(0);
                    const u8 eventType = Field<u8>(event, 0x68);
                    if (type == 0 || (type == 1 && eventType != 2) || (type == 2 && eventType != 1)) {
                        pc->AddRegister(const_cast<RegisterDef*>(rule), 1);
                    }
                });
            }
            pc->SetDuelGrades(Field<u8>(event, 0x6A), Field<u8>(event, 0x6B));
        }
        break;
    case 1024: if (pc) ProcessHelp(event, pc, 23); break;
    case 1025: if (pc) ProcessHelp(event, pc, 24); break;
    case 1026: if (pc) ProcessContribution(event, pc); break;
    case 1027:
        if (pc) ForEachIndexed(RuleMapFactionToRefiner, Field<u64>(event, 0x68), [&](const IndexedRule& indexed) {
            if (indexed.record && indexed.record->SubU64(indexed.index * 8) == Field<u64>(event, 0x68)) {
                pc->AddRegister(indexed.record, static_cast<i64>(Field<u64>(event, 0x70)));
            }
        });
        break;
    case 1028: if (pc) ProcessPartyBattle(event, pc); break;
    case 1029:
        if (pc) ForEachRule(28, [&](const RegisterDef* rule) {
            pc->SetRegister(const_cast<RegisterDef*>(rule), Field<i32>(event, 0x68));
        });
        break;
    case 1030:
        if (pc) ForEachRule(29, [&](const RegisterDef* rule) {
            pc->AddRegister(const_cast<RegisterDef*>(rule), Field<i32>(event, 0x68));
        });
        break;
    case 1031:
        if (pc) ForEachIndexed(RuleMapTrainingSubject, Field<u32>(event, 0x68), [&](const IndexedRule& indexed) {
            if (indexed.record) pc->OrRegister(indexed.record, u64{1} << (indexed.index & 63));
        });
        break;
    case 1100: case 1101: case 1102: case 1103:
    case 1104: case 1105: case 1106: case 1107:
        if (pc) ProcessAchievementItemEvent_Dispatch(event, pc);
        break;
    case 1108: if (pc) ProcessCompleteTakeReward(event, pc); break;
    case 1801: ProcessLogin(event, manager, pc); break;
    case 1802:
        if (pc && pc->tid == event->Tid()) {
            manager->FlushPc(pc, false);
            manager->UnloadPc(pc);
        }
        break;
    case 1803:
    case 1805:
    case 1806:
    case 1807:
        break;
    case 1804:
        if (Field<u16>(event, 0x68) == 0) manager->UnloadCluster(event->ClusterId());
        else manager->UnloadAll();
        break;
    case 1901:
        if (pc) {
            const RegisterDef* rule = DM_FindRegister(Field<u16>(event, 0x68));
            if (rule) pc->AddRegister(const_cast<RegisterDef*>(rule), Field<i64>(event, 0x70));
        }
        break;
    case 1902:
        if (pc) {
            const RegisterDef* rule = DM_FindRegister(Field<u16>(event, 0x68));
            if (rule) pc->SetRegister(const_cast<RegisterDef*>(rule), Field<i64>(event, 0x70));
        }
        break;
    case 1903: if (pc) pc->DeleteAchievement(Field<u16>(event, 0x68)); break;
    case 1904: if (pc) pc->DeleteAll(); break;
    default: break;
    }
}

} // namespace achievement
