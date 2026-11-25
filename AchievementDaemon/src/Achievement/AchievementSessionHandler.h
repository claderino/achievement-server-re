// AchievementSessionHandler - the two per-port dispatchers and their wire handlers.
// Original: AchievementSessionHandler.cpp (sub_0AC50..sub_0D650) and PacketUtil.cpp
// (sub_0C6C0 command 6, sub_0CD70 command 5).
//
// Externs used from other files (declarations live in their own headers; none of those files
// is created or modified here):
//   blood::SessionHandler / blood::Session / blood::Packet / blood::Packet_Decompose
//       - BloodLib/Channel.h, Session.h, Packet.h
//   blood::Session_SendFmt / Session_SendPacket / RefCnt_AddRef / RefCnt_Release /
//       LogWrite / Assert_FailW / Assert_FailA / DaemonMillis / IpToWideString
//       - BloodLib/BloodLib.h
//   blood::Network::Instance()->StopPort / StartPort - BloodLib/Network.h
//   blood::TimerQueue - BloodLib/Timer.h
//   achievement::AchievementEvent / concrete events / ParseAchievementEvent_CreateFromPacket
//       - AchievementEvent.h, AchievementEvents.h, ParseAchievementEvent.h
//   achievement::AchievementEventManager_PostEvent / ContainsPc / QueueClusterDisconnect /
//       QueueUnloadAll - AchievementEventManager.cpp
//   achievement::AchievementLog_PostEvent - AchievementLog.h (this directory)
//   achievement::g_daemonEventManager / g_daemonLog - AchievementDaemon.cpp
#pragma once

#include "../BloodLib/BloodLib.h"
#include "../BloodLib/Channel.h"
#include "../BloodLib/Packet.h"
#include "../BloodLib/Timer.h"

#include "AchievementEvent.h"
#include "AchievementGameChannel.h"
#include "AchievementManageChannel.h"
#include "AchievementLog.h"

namespace achievement {

using blood::u8;
using blood::u16;
using blood::u32;
using blood::u64;
using blood::i8;
using blood::i16;
using blood::i32;
using blood::i64;

// ---- request handlers (static pointer tables in the original) --------------------------------
// Game table 0xAEB60: {1, 3, 5, 6}; manage table 0xAEB20: {1, 3, 5}.
bool HandleGameHello(blood::Session* session, blood::Packet* packet);       // sub_0C160
bool HandleGamePing(blood::Session* session, blood::Packet* packet);        // sub_0C590
bool HandleGameEvent(blood::Session* session, blood::Packet* packet);       // sub_0CD70
bool HandleGameClientRequests(blood::Session* session, blood::Packet* packet); // sub_0C6C0
bool HandleManageHello(blood::Session* session, blood::Packet* packet);     // sub_0D3E0
bool HandleManagePing(blood::Session* session, blood::Packet* packet);      // sub_0D5C0
bool HandleManageCheckPcLogin(blood::Session* session, blood::Packet* packet); // sub_0D650

// ---- port dispatchers ------------------------------------------------------------------------
class AchievementGameSessionHandler : public blood::SessionHandler {
public:
    bool OnAccept(blood::Session* session) override;                       // sub_0AE30
    bool OnConnect(blood::Session* session) override;                      // sub_0AE80
    void OnClose(blood::Session* session, bool closeAll = false) override; // sub_0AEE0
    bool PacketHandler(blood::Session* session, blood::Packet* packet) override; // sub_0B0C0
};

class AchievementManageSessionHandler : public blood::SessionHandler {
public:
    bool OnAccept(blood::Session* session) override;                       // sub_0CE20
    bool OnConnect(blood::Session* session) override;                      // sub_0CE60
    void OnClose(blood::Session* session, bool closeAll = false) override; // sub_0CEC0
    bool PacketHandler(blood::Session* session, blood::Packet* packet) override; // sub_0CF70
};

// sub_0AC50: five-second delayed flush; after 300000 ms accumulated wait the daemon is stopped.
class AchievementdFlushTimer : public blood::Timer {
public:
    AchievementdFlushTimer() : accumulatedMs(0) {}
    void OnTimer() override;
    u32 accumulatedMs;   // +0x1c past the Timer base
};

// Packet table entry points used by the framework port objects.
typedef bool (*GamePacketHandler)(blood::Session*, blood::Packet*);
extern GamePacketHandler g_gameHandlers[12];     // RVA 0xAEB60
extern GamePacketHandler g_manageHandlers[8];    // RVA 0xAEB20

} // namespace achievement
