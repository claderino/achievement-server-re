// Descriptor-driven command-5 achievement-event parser (original: ParseAchievementEvent.cpp,
// sub_127F0/sub_14400). One packet contains exactly one event.
#pragma once

#include "AchievementEvent.h"
#include "AchievementEvents.h"

namespace achievement {

// `packet` includes the normal [u16 length][u16 command] frame header. Returns a new reference
// on success; the caller owns it and must Release it.
AchievementEvent* ParseAchievementEvent_CreateFromPacket(const u8* packet, size_t packetSize);

// Original sub_14400. Initialization is idempotent; the parser also calls it lazily.
void ParseAchievementEvent_InitDescriptors();

// Original sub_065F0: allocate (2*n+1) wchar_t slots and escape ','->'#', '#'->'##'.
wchar_t* AchievementEvent_DecodeString(const wchar_t* source, i32 count, u16* outLength);

} // namespace achievement
