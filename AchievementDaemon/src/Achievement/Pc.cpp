// Per-character state, achievement completion, step rewards, persistence collection and game
// notifications. Original source: Pc.cpp plus the Pc helpers in AchievementSessionHandler.cpp.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "Pc.h"

#include <algorithm>
#include <cstdarg>
#include <cstring>
#include <ctime>
#include <limits>
#include <utility>

#include <windows.h>

namespace achievement {
namespace {

void CopyPcName(wchar_t* destination, const wchar_t* source) {
    if (source) swprintf_s(destination, 33, L"%s", source);
    else destination[0] = L'\0';
}

RegisterEntry* FindRegister(Pc* pc, u16 id) {
    for (RegisterEntry& entry : pc->registers) {
        if (entry.id == id) return &entry;
    }
    return nullptr;
}

CompletedEntry* FindCompleted(Pc* pc, u16 id) {
    for (CompletedEntry& entry : pc->completed) {
        if (entry.id == id) return &entry;
    }
    return nullptr;
}

RewardEntry* FindReward(Pc* pc, u16 id) {
    for (RewardEntry& entry : pc->rewards) {
        if (entry.id == id) return &entry;
    }
    return nullptr;
}

i64 RegisterValue(const Pc* pc, u64 key) {
    const u16 id = static_cast<u16>(key & 0xFFFF);
    for (const RegisterEntry& entry : pc->registers) {
        if (entry.id == id) return entry.value;
    }
    return 0;
}

void RecomputeScore(Pc* pc) {
    i32 score = 0;
    for (const CompletedEntry& entry : pc->completed) {
        if (entry.record) score += entry.record->scoreSum;
    }
    pc->score = score;
}

struct PacketWriter {
    std::vector<u8> bytes;

    void U16(u16 value) {
        bytes.push_back(static_cast<u8>(value));
        bytes.push_back(static_cast<u8>(value >> 8));
    }
    void U32(u32 value) {
        for (int i = 0; i < 4; ++i) bytes.push_back(static_cast<u8>(value >> (8 * i)));
    }
    void U64(u64 value) {
        for (int i = 0; i < 8; ++i) bytes.push_back(static_cast<u8>(value >> (8 * i)));
    }
    void I32(i32 value) { U32(static_cast<u32>(value)); }
    size_t CountSlot() {
        size_t offset = bytes.size();
        U16(0);
        return offset;
    }
    void SetCount(size_t offset, size_t count) {
        const u16 value = static_cast<u16>(std::min<size_t>(count, 0xFFFF));
        bytes[offset] = static_cast<u8>(value);
        bytes[offset + 1] = static_cast<u8>(value >> 8);
    }
};

bool SendCommand7(Pc* pc, u8 updateKind,
                  const std::vector<RegisterEntry*>& registerInserts,
                  const std::vector<RegisterEntry*>& registerUpdates,
                  const std::vector<CompletedEntry*>& completedInserts,
                  const std::vector<CompletedEntry*>& completedUpdates,
                  const std::vector<RewardEntry*>& rewards) {
    PacketWriter body;
    body.U64(static_cast<u64>(pc->tid));
    body.U64(static_cast<u64>(pc->pcdbid));
    body.U64(pc->hint);
    body.I32(pc->score);
    body.U16(pc->clusterId);
    body.bytes.push_back(updateKind);

    size_t registerCountSlot = body.CountSlot();
    size_t registerCount = 0;
    auto appendRegister = [&](const RegisterEntry* entry) {
        if (!entry || !entry->clientVisible) return;
        body.U16(entry->id);
        body.U64(static_cast<u64>(entry->value));
        ++registerCount;
    };
    if (updateKind == 0) {
        for (const RegisterEntry& entry : pc->registers) appendRegister(&entry);
    } else {
        for (RegisterEntry* entry : registerInserts) appendRegister(entry);
        for (RegisterEntry* entry : registerUpdates) appendRegister(entry);
    }
    body.SetCount(registerCountSlot, registerCount);

    size_t completedCountSlot = body.CountSlot();
    size_t completedCount = 0;
    auto appendCompleted = [&](const CompletedEntry* entry) {
        if (!entry) return;
        body.U16(entry->id);
        body.U16(entry->step);
        body.U64(static_cast<u64>(entry->completed));
        ++completedCount;
    };
    if (updateKind == 0) {
        for (const CompletedEntry& entry : pc->completed) appendCompleted(&entry);
    } else {
        for (CompletedEntry* entry : completedInserts) appendCompleted(entry);
        for (CompletedEntry* entry : completedUpdates) appendCompleted(entry);
    }
    body.SetCount(completedCountSlot, completedCount);

    size_t rewardCountSlot = body.CountSlot();
    size_t rewardCount = 0;
    for (RewardEntry* entry : rewards) {
        if (!entry) continue;
        body.U16(entry->id);
        body.U16(entry->rewardStep);
        body.U32(entry->netError);
        body.U64(entry->escrowId);
        ++rewardCount;
        // Original clears the transient escrow/error fields as each reward is composed.
        entry->escrowId = 0;
        entry->netError = 0;
    }
    body.SetCount(rewardCountSlot, rewardCount);

    constexpr size_t kFrameHeader = 8;
    constexpr size_t kMaxFrame = 4000;
    const size_t payloadCapacity = kMaxFrame - kFrameHeader;
    for (size_t offset = 0; offset < body.bytes.size(); offset += payloadCapacity) {
        const size_t chunk = std::min(payloadCapacity, body.bytes.size() - offset);
        std::vector<u8> frame(kFrameHeader + chunk);
        const u16 frameLength = static_cast<u16>(frame.size());
        frame[0] = static_cast<u8>(frameLength);
        frame[1] = static_cast<u8>(frameLength >> 8);
        frame[2] = 7;
        frame[3] = 0;
        const u32 fragmentMeta = offset == 0 ? static_cast<u32>(body.bytes.size()) : 0;
        for (int i = 0; i < 4; ++i) frame[4 + i] = static_cast<u8>(fragmentMeta >> (8 * i));
        std::memcpy(frame.data() + kFrameHeader, body.bytes.data() + offset, chunk);
        if (!AchievementGameChannel_SendRawPacket(pc->clusterId,
                                                  frame.data(), frame.size())) {
            LogWrite(0, L"AchievementSessionHandler.cpp", 0x1F6,
                     L"[achievement-game], channel get failed, cluster-id:%d",
                     static_cast<int>(pc->clusterId));
            return false;
        }
    }
    return true;
}

} // namespace

Pc::Pc(void* ownerPtr)
    : tag(10),
      refCount(1),
      refHistory(0),
      reserved18(0),
      eventManager(nullptr),
      reserved28(0),
      timerIndex(-1),
      tid(0),
      pcdbid(0),
      pcid(0),
      owner(ownerPtr),
      hint(0),
      denseIndex(0),
      padding80(0),
      paddinga0(0),
      paddingc0(0),
      score(0),
      clusterId(0xFFFF),
      registersDirty(0),
      completedDirty(0),
      rewardsDirty(0),
      race(0),
      sex(0),
      job(0) {
    std::memset(padding34, 0, sizeof(padding34));
    std::memset(padding64, 0, sizeof(padding64));
    paddingd1 = 0;
    name[0] = L'\0';
    padding117 = 0;
}

Pc::~Pc() = default;

void Pc::AddRef() {
    InterlockedIncrement(reinterpret_cast<volatile long*>(&refCount));
}

void Pc::Release() {
    if (InterlockedDecrement(reinterpret_cast<volatile long*>(&refCount)) == 0) delete this;
}

bool Pc::Load(i64 newTid, i64 newPcDbId, i64 newPcId, const wchar_t* newName,
              u8 newRace, u8 newSex, u8 newJob, i16 newClusterId) {
    tid = newTid;
    pcdbid = newPcDbId;
    pcid = newPcId;
    clusterId = newClusterId;
    CopyPcName(name, newName);
    race = newRace;
    sex = newSex;
    job = newJob;
    score = 0;
    if (!AchievementDB_LoadRegisters(tid, pcdbid, pcid, newName, job, clusterId, &registers)) {
        return false;
    }
    if (!AchievementDB_LoadCompleted(pcdbid, job, &completed, &rewards)) return false;
    RecomputeScore(this);
    return true;
}

void Pc::Relogin(i64 newTid, i64 newPcDbId, i64 newPcId, const wchar_t* newName,
                 u8 newRace, u8 newSex, u8 newJob, i16 newClusterId) {
    LogWrite(1, L"Pc.cpp", 0x60,
        L"[pc], relogin, old-pcname:%s, old-pcdbid:0x%I64x, old-pcid:0x%I64x, old-cluster-id:%d, old-tid:0x%I64x, new-pcname:%s, new-pcdbid:0x%I64x, new-pcid:0x%I64x, new-cluster-id:%d, new-tid:0x%I64x",
        name, pcdbid, pcid, static_cast<int>(clusterId), tid,
        newName ? newName : L"", newPcDbId, newPcId, static_cast<int>(newClusterId), newTid);
    clusterId = newClusterId;
    tid = newTid;
    pcdbid = newPcDbId;
    pcid = newPcId;
    CopyPcName(name, newName);
    race = newRace;
    sex = newSex;
    job = newJob;
    RecomputeScore(this);
}

void Pc::AddRegister(RegisterDef* record, i64 delta) {
    if (!record) return;
    RegisterEntry* entry = FindRegister(this, record->id);
    if (!entry) {
        if (record->maxValue != 0 && record->maxValue < delta) delta = record->maxValue;
        if (delta < 0) delta = 0;
        const bool persistent = record->persistent != 0 || record->clientVisible != 0;
        RegisterEntry inserted{};
        inserted.record = record;
        inserted.value = delta;
        inserted.id = record->id;
        inserted.version = record->version;
        inserted.dirty = persistent ? 1 : 0;
        inserted.clientVisible = record->clientVisible ? 1 : (record->newbieCare == 1 ? 1 : 0);
        registers.push_back(inserted);
        if (persistent) {
            registersDirty = 1;
            if (gAchievementLogRegisterChange) {
                LogWrite(1, L"Pc.cpp", 0xB4,
                    L"[pc], register add(add), pcdbid:0x%I64x, pcname:%s, register-id:%d, alias:%s, new:%I64d",
                    pcdbid, name, static_cast<int>(record->id), record->alias, delta);
            }
        } else if (gAchievementLogRegisterChange) {
            LogWrite(1, L"Pc.cpp", 0xBE,
                L"[pc], register add(add), pcdbid:0x%I64x, pcname:%s, register-id:%d, alias:%s, new:%I64d",
                pcdbid, name, static_cast<int>(record->id), record->alias, delta);
        }
    } else {
        const i64 oldValue = entry->value;
        entry->value += delta;
        if (record->maxValue != 0 && entry->value >= record->maxValue) entry->value = record->maxValue;
        if (entry->value < 0) entry->value = 0;
        if (oldValue != entry->value && entry->dirty != 1 &&
            (record->persistent != 0 || record->clientVisible != 0)) {
            entry->dirty = 2;
            registersDirty = 1;
            if (gAchievementLogRegisterChange) {
                LogWrite(1, L"Pc.cpp", 0x9B,
                    L"[pc], register update(add), pcdbid:0x%I64x, pcname:%s, register-id:%d, alias:%s, old:%I64d, new:%I64d",
                    pcdbid, name, static_cast<int>(record->id), record->alias, oldValue, entry->value);
            }
        }
    }
    const i64 now = _time64(nullptr);
    for (int i = 0; i < 8 && record->linkedAchievement[i] != 0; ++i) {
        const u64 key = record->linkedAchievement[i];
        AchievementDef* definition = const_cast<AchievementDef*>(DM_FindAchievement(
            static_cast<u16>(key), static_cast<u16>(key >> 16),
            static_cast<u8>(key >> 32), false));
        CompleteAchievement(now, definition);
    }
}

void Pc::SetRegister(RegisterDef* record, i64 value) {
    if (!record) return;
    RegisterEntry* entry = FindRegister(this, record->id);
    if (!entry) {
        const bool persistent = record->persistent != 0 || record->clientVisible != 0;
        RegisterEntry inserted{};
        inserted.record = record;
        inserted.value = value;
        inserted.id = record->id;
        inserted.version = record->version;
        inserted.dirty = persistent ? 1 : 0;
        inserted.clientVisible = record->clientVisible ? 1 : (record->newbieCare == 1 ? 1 : 0);
        registers.push_back(inserted);
        if (persistent) {
            registersDirty = 1;
            if (gAchievementLogRegisterChange) {
                LogWrite(1, L"Pc.cpp", 0xF3,
                    L"[pc], register add(set), pcdbid:0x%I64x, pcname:%s, register-id:%d, alias:%s, new:%I64d",
                    pcdbid, name, static_cast<int>(record->id), record->alias, value);
            }
        } else if (gAchievementLogRegisterChange) {
            LogWrite(1, L"Pc.cpp", 0xFD,
                L"[pc], register add(set), pcdbid:0x%I64x, pcname:%s, register-id:%d, alias:%s, new:%I64d",
                pcdbid, name, static_cast<int>(record->id), record->alias, value);
        }
    } else {
        const i64 oldValue = entry->value;
        entry->value = value;
        if (oldValue != value && entry->dirty != 1 &&
            (record->persistent != 0 || record->clientVisible != 0)) {
            entry->dirty = 2;
            registersDirty = 1;
            if (gAchievementLogRegisterChange) {
                LogWrite(1, L"Pc.cpp", 0xE7,
                    L"[pc], register update(set), pcdbid:0x%I64x, pcname:%s, register-id:%d, alias:%s, old:%I64d, new:%I64d",
                    pcdbid, name, static_cast<int>(record->id), record->alias, oldValue, value);
            }
        }
    }
    const i64 now = _time64(nullptr);
    for (int i = 0; i < 8 && record->linkedAchievement[i] != 0; ++i) {
        const u64 key = record->linkedAchievement[i];
        AchievementDef* definition = const_cast<AchievementDef*>(DM_FindAchievement(
            static_cast<u16>(key), static_cast<u16>(key >> 16),
            static_cast<u8>(key >> 32), false));
        CompleteAchievement(now, definition);
    }
}

void Pc::OrRegister(RegisterDef* record, u64 bits) {
    if (!record) return;
    RegisterEntry* entry = FindRegister(this, record->id);
    if (!entry) {
        const bool persistent = record->persistent != 0 || record->clientVisible != 0;
        RegisterEntry inserted{};
        inserted.record = record;
        inserted.value = static_cast<i64>(bits);
        inserted.id = record->id;
        inserted.version = record->version;
        inserted.dirty = persistent ? 1 : 0;
        inserted.clientVisible = record->clientVisible ? 1 : (record->newbieCare == 1 ? 1 : 0);
        registers.push_back(inserted);
        if (persistent) {
            registersDirty = 1;
            if (gAchievementLogRegisterChange) {
                LogWrite(1, L"Pc.cpp", 0x122,
                    L"[pc], register add(bitwise or), pcdbid:0x%I64x, pcname:%s, register-id:%d, alias:%s, new:0x%I64x",
                    pcdbid, name, static_cast<int>(record->id), record->alias, bits);
            }
        } else if (gAchievementLogRegisterChange) {
            LogWrite(1, L"Pc.cpp", 0x12C,
                L"[pc], register add(bitwise or), pcdbid:0x%I64x, pcname:%s, register-id:%d, alias:%s, new:0x%I64x",
                pcdbid, name, static_cast<int>(record->id), record->alias, bits);
        }
    } else {
        const u64 oldValue = static_cast<u64>(entry->value);
        entry->value = static_cast<i64>(oldValue | bits);
        if (oldValue != static_cast<u64>(entry->value) && entry->dirty != 1 &&
            (record->persistent != 0 || record->clientVisible != 0)) {
            entry->dirty = 2;
            registersDirty = 1;
            if (gAchievementLogRegisterChange) {
                LogWrite(1, L"Pc.cpp", 0x117,
                    L"[pc], register update(bitwise or), pcdbid:0x%I64x, pcname:%s, register-id:%d, alias:%s, old:0x%I64x, new:0x%I64x",
                    pcdbid, name, static_cast<int>(record->id), record->alias,
                    oldValue, static_cast<u64>(entry->value));
            }
        }
    }
    const i64 now = _time64(nullptr);
    for (int i = 0; i < 8 && record->linkedAchievement[i] != 0; ++i) {
        const u64 key = record->linkedAchievement[i];
        AchievementDef* definition = const_cast<AchievementDef*>(DM_FindAchievement(
            static_cast<u16>(key), static_cast<u16>(key >> 16),
            static_cast<u8>(key >> 32), false));
        CompleteAchievement(now, definition);
    }
}

void Pc::CollectRegisterChanges(std::vector<RegisterEntry*>* inserts,
                                std::vector<RegisterEntry*>* updates) {
    if (!registersDirty) return;
    for (RegisterEntry& entry : registers) {
        if (entry.dirty == 1) inserts->push_back(&entry);
        else if (entry.dirty == 2) updates->push_back(&entry);
        entry.dirty = 0;
    }
    registersDirty = 0;
}

void Pc::CollectAchievementChanges(std::vector<CompletedEntry*>* inserts,
                                   std::vector<CompletedEntry*>* updates,
                                   std::vector<RewardEntry*>* rewardsOut) {
    if (!completedDirty && !rewardsDirty) return;
    for (CompletedEntry& entry : completed) {
        if (entry.dirty == 1) inserts->push_back(&entry);
        else if (entry.dirty == 2) updates->push_back(&entry);
        entry.dirty = 0;
    }
    for (RewardEntry& entry : rewards) {
        if (entry.dirty == 2) {
            rewardsOut->push_back(&entry);
            entry.dirty = 0;
        }
    }
    completedDirty = 0;
    rewardsDirty = 0;
}

i32 Pc::CheckTakeStepReward(AchievementDef* record, i16 step, u8 rewardJob) {
    if (!record) return 5;
    i16 completedStep = 0;
    for (const CompletedEntry& entry : completed) {
        if (entry.id == record->id) {
            completedStep = entry.step;
            break;
        }
    }
    i16 rewardStep = -1;
    for (const RewardEntry& entry : rewards) {
        if (entry.id == record->id) {
            rewardStep = entry.rewardStep;
            break;
        }
    }
    if (completedStep == 0 && rewardStep == -1) {
        LogWrite(0, L"Pc.cpp", 0x1CD, L"[pc], 0 == nowCompleteStep && -1 == nowRewardStep");
        return 5;
    }
    if (record->deprecated) return 7;
    if (!record->completeFromClient && record->registerRef[0] != 0) {
        if (step <= completedStep) {
            if (step <= rewardStep) return 8;
            if (step < 2) return 0;
            i32 previous = step - 1;
            while (true) {
                if (previous <= rewardStep) return 0;
                if (previous < 1) return 0;
                const AchievementDef* previousRecord = DM_FindAchievement(
                    record->id, static_cast<u16>(previous), rewardJob, true);
                if (!previousRecord) {
                    LogWrite(0, L"Pc.cpp", 0x1F8,
                        L"[pc], false == prevRecord.IsValid(), id:%d, step:%d, job:%d(%d)",
                        static_cast<int>(record->id), previous, 0, static_cast<int>(rewardJob));
                    return 5;
                }
                if (previousRecord->rewardType == 0) return 0;
                --previous;
            }
        }
        return 9;
    }
    LogWrite(0, L"Pc.cpp", 0x1D8,
             L"[pc], true == record->complete_from_client || 0 == record->register_ref[0]");
    return 5;
}

void Pc::CompleteAchievement(i64 now, AchievementDef* record) {
    if (!record || record->deprecated) return;
    CompletedEntry* existing = FindCompleted(this, record->id);
    if (existing && record->step <= existing->step) return;

    bool valid = true;
    if (!record->completeFromClient && record->registerRef[0] != 0) {
        for (int i = 0; i < 5 && record->registerRef[i] != 0; ++i) {
            const i64 value = RegisterValue(this, record->registerRef[i]);
            switch (record->condition[i]) {
            case 1:
                if (value < record->conditionValue[i]) valid = false;
                break;
            case 2:
                if (record->conditionValue[i] < value) valid = false;
                break;
            case 3: {
                const u64 mask = (u64{1} << (static_cast<u32>(record->conditionValue[i]) & 63)) - 1;
                if ((mask & static_cast<u64>(value)) != mask) valid = false;
                break;
            }
            default:
                valid = false;
                break;
            }
            if (!valid) break;
        }
    }
    if (!valid) return;

    const i32 oldScore = score;
    const i16 oldStep = existing ? existing->step : 0;
    if (!existing) {
        CompletedEntry entry{};
        entry.record = record;
        entry.completed = now;
        entry.id = record->id;
        entry.step = record->step;
        entry.dirty = 1;
        completed.push_back(entry);
        score += record->scoreSum;
        LogWrite(1, L"Pc.cpp", 0x26E,
            L"[pc], completed add, pcdbid:0x%I64x, pcname:%s, achievement-id:%d, achievement-step:%d, alias:%s, score-old:%d, score-new:%d",
            pcdbid, name, static_cast<int>(record->id), static_cast<int>(record->step),
            record->alias, oldScore, score);
    } else {
        const wchar_t* oldAlias = existing->record ? existing->record->alias : L"";
        score -= existing->record ? existing->record->scoreSum : 0;
        if (existing->dirty != 1) existing->dirty = 2;
        existing->record = record;
        existing->completed = now;
        existing->id = record->id;
        existing->step = record->step;
        score += record->scoreSum;
        LogWrite(1, L"Pc.cpp", 0x27E,
            L"[pc], completed step update, pcdbid:0x%I64x, pcname:%s, achievement-id:%d, achievement-step-old:%d, achievement-step-new:%d, old-alias:%s, new-alias:%s, score-old:%d, score-new:%d",
            pcdbid, name, static_cast<int>(record->id), static_cast<int>(oldStep),
            static_cast<int>(record->step), oldAlias, record->alias, oldScore, score);
    }

    for (int i = 0; i < 5 && record->registerRef[i] != 0; ++i) {
        if (!record->clearRegister[i]) continue;
        RegisterDef* definition = const_cast<RegisterDef*>(DM_FindRegister(
            static_cast<u16>(record->registerRef[i]), 0, true));
        if (definition) SetRegister(definition, 0);
    }
    completedDirty = 1;

    const AchievementDef* next = DM_FindAchievement(
        record->id, static_cast<u16>(record->step + 1), record->job, false);
    AchievementGameChannel_SendFmt(clusterId,
        "hsqqqhhhc", 10, name, pcid, pcdbid, static_cast<int>(record->id),
        static_cast<int>(oldStep), static_cast<int>(record->step), next ? 1 : 0);
}

i32 Pc::RecordTakeStepReward(AchievementDef* record, i16 step, u64 escrowId,
                             u8 job, u32 netError) {
    const i32 result = CheckTakeStepReward(record, step, job);
    if (result != 0) return result;
    RewardEntry* entry = FindReward(this, record->id);
    if (entry) {
        entry->dirty = 2;
        entry->rewardStep = step;
        entry->escrowId = escrowId;
        entry->netError = netError;
    } else {
        RewardEntry inserted{};
        inserted.record = record;
        inserted.escrowId = escrowId;
        inserted.id = record->id;
        inserted.rewardStep = step;
        inserted.netError = netError;
        inserted.dirty = 2;
        rewards.push_back(inserted);
    }
    rewardsDirty = 1;
    return 0;
}

void Pc::SendFullState() {
    std::vector<RewardEntry*> rewardPointers;
    rewardPointers.reserve(rewards.size());
    for (RewardEntry& entry : rewards) rewardPointers.push_back(&entry);
    SendCommand7(this, 0, {}, {}, {}, {}, rewardPointers);
}

void Pc::SendUpdates(const std::vector<RegisterEntry*>& registerInserts,
                     const std::vector<RegisterEntry*>& registerUpdates,
                     const std::vector<CompletedEntry*>& completedInserts,
                     const std::vector<CompletedEntry*>& completedUpdates,
                     const std::vector<RewardEntry*>& rewardsOut) {
    if (registerInserts.empty() && registerUpdates.empty() &&
        completedInserts.empty() && completedUpdates.empty() && rewardsOut.empty()) {
        return;
    }
    SendCommand7(this, 1, registerInserts, registerUpdates,
                 completedInserts, completedUpdates, rewardsOut);
}

void Pc::SendCompleteTakeRewardFail(u16 achievementId, u16 rewardStep, u16 job,
                                    u64 escrowId, i32 reason) {
    AchievementGameChannel_SendFmt(clusterId,
        "hEqqhhh", 9, reason, escrowId, pcdbid,
        static_cast<int>(achievementId), static_cast<int>(rewardStep), static_cast<int>(job));
    LogWrite(0, L"Pc.cpp", 0x2CE,
        L"[pc], SendCompleteTakeRewardFail, pcName:%s, pcId:0x%I64x, pcDbId:0x%I64x, achievementId:%d, rewardStep:%d, job:%d, escrowId:0x%I64x, reason:%d, ",
        name, pcid, pcdbid, static_cast<int>(achievementId), static_cast<int>(rewardStep),
        static_cast<int>(job), escrowId, reason);
}

void Pc::DeleteAchievement(u16 achievementId) {
    CompletedEntry* completedEntry = FindCompleted(this, achievementId);
    if (!completedEntry) return;
    if (AchievementDB_DeleteCompleted(pcdbid, achievementId)) {
        completed.erase(std::remove_if(completed.begin(), completed.end(),
            [&](const CompletedEntry& entry) { return entry.id == achievementId; }), completed.end());
        rewards.erase(std::remove_if(rewards.begin(), rewards.end(),
            [&](const RewardEntry& entry) { return entry.id == achievementId; }), rewards.end());
        RecomputeScore(this);
    }
    SendFullState();
}

void Pc::DeleteAll() {
    if (AchievementDB_DeleteCompletedAll(pcdbid)) {
        completed.clear();
        rewards.clear();
        completedDirty = 0;
        rewardsDirty = 0;
        score = 0;
    }
    if (AchievementDB_DeleteRegistersAll(pcdbid)) {
        registers.clear();
        registersDirty = 0;
    }
    SendFullState();
}

void Pc::SetSizes(u8 inventory, u8 depot, u8 wardrobe) {
    u32 count = 0;
    const RegisterDef* const* rules = DM_Rules(47, &count);
    for (u32 i = 0; i < count; ++i) SetRegister(const_cast<RegisterDef*>(rules[i]), inventory);
    rules = DM_Rules(49, &count);
    for (u32 i = 0; i < count; ++i) SetRegister(const_cast<RegisterDef*>(rules[i]), depot);
    rules = DM_Rules(48, &count);
    for (u32 i = 0; i < count; ++i) SetRegister(const_cast<RegisterDef*>(rules[i]), wardrobe);
}

void Pc::SetLevelMastery(u16 level, u16 mastery) {
    u32 count = 0;
    const RegisterDef* const* rules = DM_Rules(50, &count);
    for (u32 i = 0; i < count; ++i) SetRegister(const_cast<RegisterDef*>(rules[i]), level);
    rules = DM_Rules(51, &count);
    for (u32 i = 0; i < count; ++i) SetRegister(const_cast<RegisterDef*>(rules[i]), mastery);
}

void Pc::SetDuelGrades(u8 solo, u8 team) {
    u32 count = 0;
    const RegisterDef* const* rules = DM_Rules(19, &count);
    for (u32 i = 0; i < count; ++i) {
        const RegisterDef* rule = rules[i];
        const u8 selector = rule->Sub(0);
        if (selector == 0) SetRegister(const_cast<RegisterDef*>(rule), std::max(solo, team));
        else if (selector == 1) SetRegister(const_cast<RegisterDef*>(rule), solo);
        else if (selector == 2) SetRegister(const_cast<RegisterDef*>(rule), team);
    }
}

} // namespace achievement
