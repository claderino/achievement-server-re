// AchievementManageChannel - the single management session and its manager.
// Original: AchievementSessionHandler.cpp sub_0AC00/sub_0AC10/sub_0D110..sub_0D310.
//
// Externs used from other files (declarations live in their own headers):
//   blood::Channel::Bind / Detach / GetSession   - BloodLib/Channel.h
//   blood::Session_SendPacket / Session_SendFmt  - BloodLib/BloodLib.h
//   blood::RefCnt_AddRef / RefCnt_Release        - BloodLib/BloodLib.h
//   blood::Session::id                           - BloodLib/Session.h
#pragma once

#include "../BloodLib/BloodLib.h"
#include "../BloodLib/Channel.h"

namespace achievement {

using blood::u8;
using blood::u16;
using blood::u32;
using blood::u64;
using blood::i8;
using blood::i16;
using blood::i32;
using blood::i64;

// sub_0AC10 / vtable 0x7B2D8, sizeof 0x30.
class AchievementManageChannel : public blood::Channel {
public:
    AchievementManageChannel();

    // vtable slot 7 (sub_0AC00): logged by the dispatcher as the channel value.
    u64 GetChannelValue() override { return sessionId; }

    u64 sessionId;            // +0x28
};

// sub_0D110..sub_0D310, allocated size 0x30.  Only one manager is retained.
class ManageChannelMgr {
public:
    ManageChannelMgr();
    ~ManageChannelMgr();

    ManageChannelMgr(const ManageChannelMgr&) = delete;
    ManageChannelMgr& operator=(const ManageChannelMgr&) = delete;

    void removeAll();                                // sub_0D110
    void set(AchievementManageChannel* channel);     // sub_0D1A0
    void removeIf(AchievementManageChannel* channel);// sub_0D270
    bool sendFmt(const char* fmt, ...);              // sub_0D310

    CRITICAL_SECTION lock;                           // +0x00
    AchievementManageChannel* current;               // +0x28

private:
    static void CloseManager(AchievementManageChannel* channel);
};

ManageChannelMgr* TheManageChannelMgr();

// sub_0AC00
u64 AchievementManageChannel_GetSessionId(AchievementManageChannel* channel);

} // namespace achievement
