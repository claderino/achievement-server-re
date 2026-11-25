// Intrusive reference-counted FIFO used by the event log and worker queues.
#pragma once

#include "AchievementEvent.h"

namespace achievement {

class AchievementEventList {
public:
    AchievementEventList();
    ~AchievementEventList();

    // Original list configuration for achievement events: node index 1, byte offset 0x58.
    void Configure(i32 nodeIndex, i64 nodeOffset);
    void PushBack(AchievementEvent* item);
    AchievementEvent* PopFront();
    void SpliceTo(AchievementEventList& destination);
    void Clear();

    bool Empty() const { return head_ == nullptr; }
    u32 Count() const { return count_; }
    AchievementEvent* Head() const { return head_; }

private:
    AchievementEvent* Node(AchievementEvent* item) const;
    AchievementEvent** NextPtr(AchievementEvent* item) const;
    AchievementEvent** PrevPtr(AchievementEvent* item) const;

    AchievementEvent* head_; // +0x00
    AchievementEvent* tail_; // +0x08
    u32 count_;              // +0x10
    i32 nodeIndex_;          // +0x14
    i64 nodeOffset_;         // +0x18
};
static_assert(sizeof(AchievementEventList) == 0x20, "AchievementEventList layout");

} // namespace achievement
