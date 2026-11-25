#include "AchievementEventList.h"

namespace achievement {

AchievementEventList::AchievementEventList()
    : head_(nullptr), tail_(nullptr), count_(0), nodeIndex_(1), nodeOffset_(0x58) {}

AchievementEventList::~AchievementEventList() { Clear(); }

void AchievementEventList::Configure(i32 nodeIndex, i64 nodeOffset) {
    nodeIndex_ = nodeIndex;
    nodeOffset_ = nodeOffset;
}

AchievementEvent* AchievementEventList::Node(AchievementEvent* item) const {
    return reinterpret_cast<AchievementEvent*>(reinterpret_cast<u8*>(item) + nodeOffset_);
}

AchievementEvent** AchievementEventList::NextPtr(AchievementEvent* item) const {
    return reinterpret_cast<AchievementEvent**>(Node(item));
}

AchievementEvent** AchievementEventList::PrevPtr(AchievementEvent* item) const {
    return reinterpret_cast<AchievementEvent**>(reinterpret_cast<u8*>(Node(item)) + sizeof(void*));
}

void AchievementEventList::PushBack(AchievementEvent* item) {
    if (!item) {
        LogWrite(0, L"AchievementEventList.cpp", 0x1B,
                 L"== CRASH == [achievement-event-list], cannot pushback item node; item is NULL");
        return;
    }
    if (*NextPtr(item) || *PrevPtr(item)) {
        LogWrite(0, L"AchievementEventList.cpp", 0x22,
                 L"== CRASH == [achievement-event-list], cannot pushback item node; invalid item node");
        return;
    }
    item->AddRef();
    *NextPtr(item) = tail_;
    *PrevPtr(item) = nullptr;
    if (tail_) *PrevPtr(tail_) = Node(item);
    else head_ = Node(item);
    tail_ = Node(item);
    ++count_;
}

AchievementEvent* AchievementEventList::PopFront() {
    if (!head_) return nullptr;
    AchievementEvent* node = head_;
    AchievementEvent* item = reinterpret_cast<AchievementEvent*>(
        reinterpret_cast<u8*>(node) - nodeOffset_);
    head_ = *NextPtr(item);
    if (head_) *PrevPtr(head_) = nullptr;
    else tail_ = nullptr;
    *NextPtr(item) = nullptr;
    *PrevPtr(item) = nullptr;
    --count_;
    return item; // ownership of the list's reference transfers to the caller
}

void AchievementEventList::SpliceTo(AchievementEventList& destination) {
    if (!head_) return;
    if (!destination.head_) {
        destination.head_ = head_;
        destination.tail_ = tail_;
    } else {
        AchievementEvent* firstItem = reinterpret_cast<AchievementEvent*>(
            reinterpret_cast<u8*>(head_) - nodeOffset_);
        AchievementEvent* lastItem = reinterpret_cast<AchievementEvent*>(
            reinterpret_cast<u8*>(destination.tail_) - destination.nodeOffset_);
        *PrevPtr(firstItem) = destination.tail_;
        *PrevPtr(lastItem) = head_;
        destination.tail_ = tail_;
    }
    destination.count_ += count_;
    head_ = nullptr;
    tail_ = nullptr;
    count_ = 0;
}

void AchievementEventList::Clear() {
    while (AchievementEvent* item = PopFront()) item->Release();
}

} // namespace achievement
