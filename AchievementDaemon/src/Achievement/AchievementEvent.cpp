// Common achievement-event lifetime and string ownership (original: AchievementEvent.cpp).
#include "AchievementEvent.h"

#include <windows.h>

namespace achievement {

AchievementEvent::AchievementEvent(u16 eventId)
    : tag_(10),
      refCount_(1),
      refHistory_(0),
      time_(0),
      tid_(0),
      pcdbid_(0),
      hint_(0),
      eventId_(eventId),
      clusterId_(0),
      padding3c_(0),
      descriptor_(GetEventDescriptor(eventId)),
      node0Next_(nullptr),
      node0Prev_(nullptr),
      node1Next_(nullptr),
      node1Prev_(nullptr) {}

AchievementEvent::~AchievementEvent() {
    // PcLogin/PcLogout are the only network event classes with owned string fields. The generic
    // descriptor walk also keeps internally-created events symmetric.
    if (descriptor_) {
        for (i32 i = 0; i < descriptor_->fieldCount; ++i) {
            const EventField& field = descriptor_->fields[i];
            if (field.type == EventFieldString) {
                wchar_t* value = nullptr;
                std::memcpy(&value, reinterpret_cast<const u8*>(this) + field.objectOffset,
                            sizeof(value));
                delete[] value;
            }
        }
    }
}

void AchievementEvent::AddRef() {
    InterlockedIncrement(reinterpret_cast<volatile long*>(&refCount_));
}

void AchievementEvent::Release() {
    if (InterlockedDecrement(reinterpret_cast<volatile long*>(&refCount_)) == 0) {
        delete this;
    }
}

} // namespace achievement
