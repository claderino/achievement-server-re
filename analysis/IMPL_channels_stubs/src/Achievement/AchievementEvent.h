// AchievementEvent - common achievement-event object (original: AchievementEvent.cpp,
// ParseAchievementEvent.cpp). The reconstructed object keeps the original 0x68-byte prefix so
// descriptor offsets and the intrusive event-list node at +0x58 remain binary-compatible.
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace achievement {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i8 = std::int8_t;
using i16 = std::int16_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

class AchievementEventManager;
struct Pc;

enum EventFieldType : i32 {
    EventFieldU8 = 0,
    EventFieldU16 = 1,
    EventFieldU32 = 2,
    EventFieldU64 = 3,
    EventFieldO16 = 4,
    EventFieldString = 5,
};

// Original descriptor entry: 32 bytes at 0xBCD60 + 40*eventId + fieldIndex*32.
struct EventField {
    const wchar_t* name;       // +0x00
    i32 type;                  // +0x08
    i32 aliasCode;             // +0x0c ("A"; metadata only)
    i32 objectOffset;          // +0x10
    i32 lengthOffset;          // +0x14 (strings only)
    i32 wireSize;              // +0x18
    i32 tableCode;             // +0x1c ("B"; metadata only)
};
static_assert(sizeof(EventField) == 0x20, "EventField layout");

// Original 40-byte event descriptor. category is +0x22; the worker permits a null Pc only
// when category == 0 (login/system events).
struct EventDescriptor {
    const EventField* fields;  // +0x00
    const EventField** aux;    // +0x08 (unused by the parser)
    i32 fieldCount;            // +0x10
    i32 reserved14;            // +0x14
    const wchar_t* name;       // +0x18
    u16 id;                    // +0x20
    u8 category;               // +0x22
    u8 flags;                  // +0x23 (2 in the original)
    i32 reserved24;            // +0x24
};
static_assert(sizeof(EventDescriptor) == 0x28, "EventDescriptor layout");

class AchievementEvent {
public:
    explicit AchievementEvent(u16 eventId);
    virtual ~AchievementEvent();

    AchievementEvent(const AchievementEvent&) = delete;
    AchievementEvent& operator=(const AchievementEvent&) = delete;

    void AddRef();
    void Release();
    i32 RefCount() const { return refCount_; }

    u16 EventId() const { return eventId_; }
    i16 ClusterId() const { return clusterId_; }
    const EventDescriptor* Descriptor() const { return descriptor_; }

    i64 Time() const { return time_; }
    i64 Tid() const { return tid_; }
    i64 PcDbId() const { return pcdbid_; }
    i64 Hint() const { return hint_; }

    void SetTime(i64 value) { time_ = value; }
    void SetTid(i64 value) { tid_ = value; }
    void SetPcDbId(i64 value) { pcdbid_ = value; }
    void SetHint(i64 value) { hint_ = value; }
    void SetClusterId(i16 value) { clusterId_ = value; }

    // Field accessors use memcpy because descriptor destinations include deliberately packed
    // offsets (for example the boss-NPC party records).
    template <typename T>
    T ReadField(size_t offset) const {
        T value{};
        std::memcpy(&value, reinterpret_cast<const u8*>(this) + offset, sizeof(T));
        return value;
    }
    template <typename T>
    void WriteField(size_t offset, const T& value) {
        std::memcpy(reinterpret_cast<u8*>(this) + offset, &value, sizeof(T));
    }

    virtual void Process(AchievementEventManager* manager, Pc* pc) = 0;

private:
    friend class AchievementEventList;

    // +0x00 is the compiler vptr. These members reproduce the original prefix exactly.
    u32 tag_;                  // +0x08
    i32 refCount_;             // +0x0c
    u64 refHistory_;           // +0x10
    i64 time_;                 // +0x18
    i64 tid_;                  // +0x20
    i64 pcdbid_;               // +0x28
    i64 hint_;                 // +0x30
    u16 eventId_;              // +0x38
    i16 clusterId_;            // +0x3a
    u16 padding3c_;            // +0x3c
    const EventDescriptor* descriptor_; // +0x40
    AchievementEvent* node0Next_;       // +0x48
    AchievementEvent* node0Prev_;       // +0x50
    AchievementEvent* node1Next_;       // +0x58
    AchievementEvent* node1Prev_;       // +0x60
};
static_assert(sizeof(AchievementEvent) == 0x68, "AchievementEvent base layout");

const EventDescriptor* GetEventDescriptor(u16 eventId);
AchievementEvent* CreateAchievementEvent(u16 eventId);
void ProcessAchievementEvent_Dispatch(AchievementEvent* event,
                                      AchievementEventManager* manager,
                                      Pc* pc);

// Extern integration point (implemented by the daemon/BloodLib logging subsystem).
void LogWrite(int level, const wchar_t* file, int line, const wchar_t* fmt, ...);

} // namespace achievement
