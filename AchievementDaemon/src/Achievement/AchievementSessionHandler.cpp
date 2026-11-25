// AchievementSessionHandler implementation.
// Original file name and line numbers are preserved in every diagnostic; the original's log
// macro carries no tag/function arguments (the tag is part of the format string).
//
// Externs needed from other translation units (implemented elsewhere; NOT defined here):
//   namespace achievement {
//     class AchievementEventManager;
//     extern AchievementEventManager* g_daemonEventManager;   // daemon+0x740
//     void AchievementEventManager_PostEvent(AchievementEventManager*, AchievementEvent*);
//     bool AchievementEventManager_ContainsPc(AchievementEventManager*, u64 pcdbid);
//     void AchievementEventManager_QueueClusterDisconnect(AchievementEventManager*, u16);
//     void AchievementEventManager_QueueUnloadAll(AchievementEventManager*);
//     extern void* g_daemonTimerQueue;                        // daemon+0x718
//     void TimerQueue_Add(void*, int delayMs, void* timer);
//   }
#include "AchievementSessionHandler.h"
#include "AchievementEvents.h"
#include "ParseAchievementEvent.h"

#include "../BloodLib/Network.h"
#include "../BloodLib/Session.h"
#include "../BloodLib/Thread.h"

#include <cstring>
#include <ctime>

namespace achievement {

class AchievementEventManager;
extern AchievementEventManager* g_daemonEventManager;
extern void* g_daemonTimerQueue;
bool AchievementEventManager_PostEvent(AchievementEventManager* manager, AchievementEvent* event);
bool AchievementEventManager_ContainsPc(AchievementEventManager* manager, u64 pcdbid);
void AchievementEventManager_QueueClusterDisconnect(AchievementEventManager* manager, u16 clusterId);
void AchievementEventManager_QueueUnloadAll(AchievementEventManager* manager);
void TimerQueue_Add(void* queue, int delayMs, void* timer);

namespace {

const int kGameHelloPacketVersion = 9;
const int kGameHelloEventVersion = 24;
const int kManageHelloVersion = 4;
const int kMaxGameCommand = 11;
const int kMaxManageCommand = 7;

// Uses the event prefix from ParseAchievementEvent.h/WIRE_PROTOCOL.md.
const u8* PacketRaw(const blood::Packet* packet) {
    if (!packet || !packet->current) return nullptr;
    // PacketBuffer+0x20 is the u16 wire size; +0x22 is the first field.
    return reinterpret_cast<const u8*>(packet->current) + 0x20;
}

struct WireReader {
    const u8* p;
    size_t len;
    size_t off;

    WireReader(const u8* raw, size_t total) : p(raw), len(total), off(2) {}

    template <typename T>
    bool Read(T& out) {
        if (!p || off + sizeof(T) > len) return false;
        memcpy(&out, p + off, sizeof(T));
        off += sizeof(T);
        return true;
    }
    bool ReadU16(u16& out) { return Read(out); }
    bool ReadU64(u64& out) { return Read(out); }
};

void PostAndLog(AchievementEvent* event) {
    if (!event) return;
    if (g_daemonEventManager) AchievementEventManager_PostEvent(g_daemonEventManager, event);
    if (g_daemonLog) AchievementLog_PostEvent(g_daemonLog, event);
    event->Release();
}

// Local equivalent of blood::Session_SendFmt: the framework's variadic template cannot use
// va_start in MSVC; this forwards the same va_list to Session_SendPacket (sub_2A5D0).
void SendFmt(blood::Session* session, const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    blood::Session_SendPacket(session, fmt, &ap);
    va_end(ap);
}

bool IsBound(blood::Session* session) {
    return session && session->channel && !session->unbound;
}

void RefreshPingTick(blood::Session* session) {
    if (!IsBound(session)) return;
    blood::Channel* ch = session->GetChannel();
    if (!ch) return;
    AchievementGameChannel* game = static_cast<AchievementGameChannel*>(ch);
    game->lastPingTick = blood::DaemonMillis();
    blood::RefCnt_Release(ch, L"source\\Session.cpp", 0x40f);
}

void SendHelloFailure(blood::Session* session, u16 reason) {
    SendFmt(session, "hh", 3, reason);
}

} // namespace

// Game table RVA 0xAEB60; manage table RVA 0xAEB20.
// RVA 0xAEB60 (game) / 0xAEB20 (manage): the original table has four-byte gaps, so
// ping=4, event=6, batch=7 and manage ping=4, pc-login check=6 (verified against the
// original binary's handler pointers and live command replies).
GamePacketHandler g_gameHandlers[12] = {
    nullptr, &HandleGameHello, nullptr, nullptr,
    &HandleGamePing, nullptr, &HandleGameEvent, &HandleGameClientRequests,
    nullptr, nullptr, nullptr, nullptr
};
GamePacketHandler g_manageHandlers[8] = {
    nullptr, &HandleManageHello, nullptr, nullptr,
    &HandleManagePing, nullptr, &HandleManageCheckPcLogin, nullptr
};

// ---------------------------------------------------------------------------------------------
// Game port
// ---------------------------------------------------------------------------------------------

// sub_0AE30
bool AchievementGameSessionHandler::OnAccept(blood::Session* session) {
    blood::LogWrite(1, L"AchievementSessionHandler.cpp", 86,
                    L"[achievement-game], session accepted, session-id:0x%I64x",
                    session ? session->id : 0);
    return true;
}

// sub_0AE80
bool AchievementGameSessionHandler::OnConnect(blood::Session* session) {
    blood::LogWrite(0, L"AchievementSessionHandler.cpp", 93,
        L"== CRASH == [achievement-game], cannot connect session, session-id:0x%I64x",
        session ? session->id : 0);
    blood::Assert_FailW(L"AchievementSessionHandler.cpp", 93,
        L"== CRASH == [achievement-game], cannot connect session, session-id:0x%I64x",
        session ? session->id : 0);
    return true;
}

// sub_0AEE0
void AchievementGameSessionHandler::OnClose(blood::Session* session, bool) {
    blood::LogWrite(1, L"AchievementSessionHandler.cpp", 99,
                    L"[achievement-game], session closeed, session-id:0x%I64x",
                    session ? session->id : 0);
    if (!session || !IsBound(session)) return;

    blood::Channel* ch = session->GetChannel();
    if (!ch) return;
    AchievementGameChannel* game = static_cast<AchievementGameChannel*>(ch);
    GameChannelMgr* mgr = TheGameChannelMgr();
    u16 clusterId = game->clusterId;
    mgr->remove(game);
    if (g_daemonEventManager) AchievementEventManager_QueueClusterDisconnect(g_daemonEventManager, clusterId);
    game->Detach(session, false);   // clears both back-pointers; may release the channel - do not touch it after

    if (mgr->activeCount() == 0) {
        blood::LogWrite(1, L"AchievementSessionHandler.cpp", 113,
                        L"[achievementd], flush started");
        blood::Network::Instance()->StopPort(1);
        AchievementdFlushTimer* timer = new AchievementdFlushTimer();
        if (g_daemonTimerQueue) TimerQueue_Add(g_daemonTimerQueue, 5000, timer);
    }
}

// sub_0B0C0
bool AchievementGameSessionHandler::PacketHandler(blood::Session* session, blood::Packet* packet) {
    const int size = blood::Packet_GetSize(packet);
    if (static_cast<u16>(size - 2) < 2) {
        blood::LogWrite(0, L"AchievementSessionHandler.cpp", 130,
            L"[achievement-game], invalid packet size, session:0x%I64x, size:%d",
            session ? session->id : 0, size);
        return true;
    }
    const u16 cmd = blood::Packet_GetCommand(packet);
    if (cmd < 1 || cmd > kMaxGameCommand || !g_gameHandlers[cmd]) {
        blood::LogWrite(0, L"AchievementSessionHandler.cpp", 137,
            L"[achievement-game], invalid command, session:0x%I64x, command:%d",
            session ? session->id : 0, static_cast<int>(cmd));
        return true;
    }
    if (cmd == 1) {
        if (!g_gameHandlers[cmd](session, packet)) {
            blood::LogWrite(0, L"AchievementSessionHandler.cpp", 146,
                L"[achievement-game], packet process failed, session:0x%I64x, command:%d",
                session ? session->id : 0, static_cast<int>(cmd));
        }
        return true;
    }
    if (!IsBound(session)) {
        blood::LogWrite(0, L"AchievementSessionHandler.cpp", 164,
            L"[achievement-game], invalid packet; not authorized, session:0x%I64x, command:%d",
            session ? session->id : 0, static_cast<int>(cmd));
        return true;
    }
    blood::Channel* ch = session->GetChannel();
    if (!ch) return true;
    if (!g_gameHandlers[cmd](session, packet)) {
        blood::LogWrite(0, L"AchievementSessionHandler.cpp", 156,
            L"[achievement-game], packet process failed, session:0x%I64x, command:%d",
            session ? session->id : 0, static_cast<int>(cmd));
    }
    blood::RefCnt_Release(ch, L"source\\Session.cpp", 0x40f);
    return true;
}

// sub_0C160
bool HandleGameHello(blood::Session* session, blood::Packet* packet) {
    u16 cmd = 0, clusterId = 0;
    u32 version = 0, eventVersion = 0;
    if (!blood::Packet_Decompose(packet, "hiih", &cmd, &version, &eventVersion, &clusterId)) {
        blood::LogWrite(0, L"AchievementSessionHandler.cpp", 550,
            L"[achievement-game], hello failed; decompose failed, session:0x%I64x",
            session ? session->id : 0);
        SendHelloFailure(session, 2);
        return true;
    }
    if (version != kGameHelloPacketVersion || eventVersion != kGameHelloEventVersion) {
        blood::LogWrite(0, L"AchievementSessionHandler.cpp", 559,
            L"[achievement-game], hello failed; invalid version, session:0x%I64x, "
            L"received-version:%d, received-event:%d, current-version:%d, current-event:%d",
            session ? session->id : 0, version, eventVersion,
            kGameHelloPacketVersion, kGameHelloEventVersion);
        SendHelloFailure(session, 3);
        return true;
    }

    const u32 remoteIp = session && session->connection ? session->connection->address.s_addr : 0;
    GameChannelMgr* mgr = TheGameChannelMgr();
    if (!mgr->isAllowed(remoteIp, clusterId)) {
        blood::LogWrite(0, L"AchievementSessionHandler.cpp", 567,
            L"[achievement-game], hello failed; not allowed ip, session:0x%I64x, ip:%s",
            session ? session->id : 0, blood::IpToWideString(remoteIp));
        SendHelloFailure(session, 4);
        return true;
    }

    AchievementGameChannel* channel = new AchievementGameChannel();
    if (!channel) {
        blood::LogWrite(0, L"AchievementSessionHandler.cpp", 576,
            L"[achievement-game], hello failed; cannot create channel, session:0x%I64x",
            session ? session->id : 0);
        SendHelloFailure(session, 2);
        return true;
    }
    channel->clusterId = clusterId;
    channel->lastPingTick = blood::DaemonMillis();
    channel->Bind(session);
    if (!mgr->addOrReplace(channel)) {
        blood::LogWrite(0, L"AchievementSessionHandler.cpp", 586,
            L"[achievement-game], hello failed; cannot create channel, session:0x%I64x",
            session ? session->id : 0);
        SendHelloFailure(session, 2);
        blood::RefCnt_Release(channel, L"AchievementSessionHandler.cpp", 0x24c);
        return true;
    }

    AchievementClusterConnectedEvent* connected = new AchievementClusterConnectedEvent();
    if (connected) {
        connected->SetTime(static_cast<i64>(_time64(nullptr)));
        connected->SetClusterId(static_cast<i16>(clusterId));
        if (g_daemonLog) AchievementLog_PostEvent(g_daemonLog, connected);
        connected->Release();
    }
    blood::LogWrite(1, L"AchievementSessionHandler.cpp", 600,
                    L"[achievement-game], hello success, session:0x%I64x, cluster-id:%d",
                    session ? session->id : 0, static_cast<int>(clusterId));
    SendFmt(session, "hh", 2, clusterId);
    return true;
}

// sub_0C590
bool HandleGamePing(blood::Session* session, blood::Packet* packet) {
    u16 cmd = 0, clusterId = 0;
    u64 count = 0;
    if (!blood::Packet_Decompose(packet, "hqh", &cmd, &count, &clusterId)) {
        blood::LogWrite(0, L"AchievementSessionHandler.cpp", 614,
                        L"[achievement-game], ping failed; decompose failed");
        return true;
    }
    SendFmt(session, "hqh", 5, count, clusterId);
    RefreshPingTick(session);
    blood::LogWrite(1, L"AchievementSessionHandler.cpp", 627,
                    L"[achievement-game], ping received, cluster-id:%d, count:%I64d",
                    static_cast<int>(clusterId), count);
    return true;
}

// sub_0CD70
bool HandleGameEvent(blood::Session* session, blood::Packet* packet) {
    (void)session;
    const u8* raw = PacketRaw(packet);
    if (!raw) return true;
    AchievementEvent* event = ParseAchievementEvent_CreateFromPacket(raw,
        static_cast<size_t>(blood::Packet_GetSize(packet)));
    if (!event) return true;
    PostAndLog(event);
    return true;
}

// sub_0C6C0
bool HandleGameClientRequests(blood::Session* session, blood::Packet* packet) {
    (void)session;
    const u8* raw = PacketRaw(packet);
    const size_t total = static_cast<size_t>(blood::Packet_GetSize(packet));
    WireReader reader(raw, total);
    u16 cmd = 0, clusterId = 0;
    u64 time = 0, tid = 0, pcdbid = 0, hint = 0;
    if (!reader.ReadU16(cmd) || !reader.ReadU64(time) || !reader.ReadU64(tid) ||
        !reader.ReadU64(pcdbid) || !reader.ReadU64(hint) || !reader.ReadU16(clusterId)) {
        blood::LogWrite(0, L"AchievementSessionHandler.cpp", 654,
            L"[achievement], increment register from client event; decompose failed, pcdbid:0x%I64x",
            pcdbid);
        return true;
    }

    u16 incrementCount = 0;
    if (!reader.ReadU16(incrementCount)) return true;
    for (u16 i = 0; i < incrementCount; ++i) {
        u16 registerId = 0, registerValue = 0;
        if (!reader.ReadU16(registerId) || !reader.ReadU16(registerValue)) {
            blood::LogWrite(0, L"AchievementSessionHandler.cpp", 654,
                L"[achievement], increment register from client event; decompose failed, pcdbid:0x%I64x",
                pcdbid);
            return true;
        }
        AchievementIncrementRegisterFromClientEvent* event =
            new AchievementIncrementRegisterFromClientEvent();
        if (!event) {
            blood::LogWrite(0, L"AchievementSessionHandler.cpp", 663,
                L"[achievement], increment register from client event; create failed, "
                L"pcdbid:0x%I64x, cluster-id:%d, register-id:%d, register-value:%d",
                pcdbid, static_cast<int>(clusterId), registerId, registerValue);
            continue;
        }
        event->SetTime(static_cast<i64>(time));
        event->SetTid(static_cast<i64>(tid));
        event->SetPcDbId(static_cast<i64>(pcdbid));
        event->SetHint(static_cast<i64>(hint));
        event->SetClusterId(static_cast<i16>(clusterId));
        event->WriteField<i16>(0x68, static_cast<i16>(registerValue));
        event->WriteField<i16>(0x6a, static_cast<i16>(registerId));
        PostAndLog(event);
    }

    u16 completionCount = 0;
    if (!reader.ReadU16(completionCount)) return true;
    for (u16 i = 0; i < completionCount; ++i) {
        u16 achievementId = 0, step = 0;
        if (!reader.ReadU16(achievementId) || !reader.ReadU16(step)) {
            blood::LogWrite(0, L"AchievementSessionHandler.cpp", 682,
                L"[achievement], complete achievement from client; decompose failed, pcdbid:0x%I64x",
                pcdbid);
            return true;
        }
        AchievementCompleteRequestFromClientEvent* event =
            new AchievementCompleteRequestFromClientEvent();
        if (!event) {
            blood::LogWrite(0, L"AchievementSessionHandler.cpp", 691,
                L"[achievement], complete achievement from client event; create failed, "
                L"pcdbid:0x%I64x, cluster-id:%d, achievement-id:%d, achievement-step:%d",
                pcdbid, static_cast<int>(clusterId), achievementId, step);
            continue;
        }
        event->SetTime(static_cast<i64>(time));
        event->SetTid(static_cast<i64>(tid));
        event->SetPcDbId(static_cast<i64>(pcdbid));
        event->SetHint(static_cast<i64>(hint));
        event->SetClusterId(static_cast<i16>(clusterId));
        event->WriteField<i16>(0x68, static_cast<i16>(step));
        event->WriteField<i16>(0x6a, static_cast<i16>(achievementId));
        PostAndLog(event);
    }
    return true;
}

// ---------------------------------------------------------------------------------------------
// Management port
// ---------------------------------------------------------------------------------------------

// sub_0CE20
bool AchievementManageSessionHandler::OnAccept(blood::Session* session) {
    blood::LogWrite(1, L"AchievementSessionHandler.cpp", 723,
                    L"[achievement-manage], session accepted, session-id:0x%I64x",
                    session ? session->id : 0);
    return true;
}

// sub_0CE60
bool AchievementManageSessionHandler::OnConnect(blood::Session* session) {
    blood::LogWrite(0, L"AchievementSessionHandler.cpp", 729,
        L"== CRASH == [achievement-manage], cannot connect session, session-id:0x%I64x",
        session ? session->id : 0);
    blood::Assert_FailW(L"AchievementSessionHandler.cpp", 729,
        L"== CRASH == [achievement-manage], cannot connect session, session-id:0x%I64x",
        session ? session->id : 0);
    return true;
}

// sub_0CEC0
void AchievementManageSessionHandler::OnClose(blood::Session* session, bool) {
    blood::LogWrite(1, L"AchievementSessionHandler.cpp", 735,
                    L"[achievement-manage], session closeed, session-id:0x%I64x",
                    session ? session->id : 0);
    if (!IsBound(session)) return;
    blood::Channel* ch = session->GetChannel();
    if (!ch) return;
    TheManageChannelMgr()->removeIf(static_cast<AchievementManageChannel*>(ch));
    ch->Detach(nullptr, false);
    blood::RefCnt_Release(ch, L"source\\Session.cpp", 0x40f);
}

// sub_0CF70
bool AchievementManageSessionHandler::PacketHandler(blood::Session* session, blood::Packet* packet) {
    const int size = blood::Packet_GetSize(packet);
    if (static_cast<u16>(size - 2) < 2) {
        blood::LogWrite(0, L"AchievementSessionHandler.cpp", 754,
            L"[achievement-manage], invalid packet size, session:0x%I64x, size:%d",
            session ? session->id : 0, size);
        return true;
    }
    const u16 cmd = blood::Packet_GetCommand(packet);
    if (cmd < 1 || cmd > kMaxManageCommand || !g_manageHandlers[cmd]) {
        blood::LogWrite(0, L"AchievementSessionHandler.cpp", 761,
            L"[achievement-manage], invalid command, session:0x%I64x, command:%d",
            session ? session->id : 0, static_cast<int>(cmd));
        return true;
    }
    if (cmd == 1) {
        if (!g_manageHandlers[cmd](session, packet)) {
            // The tag typo is present in the original binary.
            blood::LogWrite(0, L"AchievementSessionHandler.cpp", 770,
                L"[achievement-game], packet process failed, session:0x%I64x, command:%d",
                session ? session->id : 0, static_cast<int>(cmd));
        }
        return true;
    }
    if (!IsBound(session)) {
        blood::LogWrite(0, L"AchievementSessionHandler.cpp", 788,
            L"[achievement-manage], invalid packet; not authorized, session:0x%I64x, command:%d",
            session ? session->id : 0, static_cast<int>(cmd));
        return true;
    }
    blood::Channel* ch = session->GetChannel();
    if (!ch) return true;
    if (!g_manageHandlers[cmd](session, packet)) {
        blood::LogWrite(0, L"AchievementSessionHandler.cpp", 780,
            L"[achievement-manage], packet process failed, session:0x%I64x, command:%d",
            session ? session->id : 0, static_cast<int>(cmd));
    }
    blood::RefCnt_Release(ch, L"source\\Session.cpp", 0x40f);
    return true;
}

// sub_0D3E0
bool HandleManageHello(blood::Session* session, blood::Packet* packet) {
    u16 cmd = 0;
    u32 version = 0;
    if (!blood::Packet_Decompose(packet, "hi", &cmd, &version)) {
        blood::LogWrite(0, L"AchievementSessionHandler.cpp", 920,
            L"[achievement-manage], hello failed; decompose failed, session:0x%I64x",
            session ? session->id : 0);
        SendHelloFailure(session, 2);
        return true;
    }
    if (version != kManageHelloVersion) {
        blood::LogWrite(0, L"AchievementSessionHandler.cpp", 928,
            L"[achievement-manage], hello failed, invalid version, session:0x%I64x, "
            L"received-version:%d, current-version:%d",
            session ? session->id : 0, version, kManageHelloVersion);
        SendHelloFailure(session, 3);
        return true;
    }
    AchievementManageChannel* channel = new AchievementManageChannel();
    if (!channel) {
        blood::LogWrite(0, L"AchievementSessionHandler.cpp", 937,
            L"[achievement-manage], hello failed, cannot create channel, session:0x%I64x",
            session ? session->id : 0);
        SendHelloFailure(session, 2);
        return true;
    }
    channel->sessionId = session ? session->id : 0;
    channel->Bind(session);
    TheManageChannelMgr()->set(channel);
    blood::LogWrite(1, L"AchievementSessionHandler.cpp", 947,
                    L"[achievement-manage], hello success, session:0x%I64x",
                    session ? session->id : 0);
    SendFmt(session, "h", 2);
    return true;
}

// sub_0D5C0
bool HandleManagePing(blood::Session* session, blood::Packet* packet) {
    u16 cmd = 0;
    u64 field1 = 0, field2 = 0;
    if (!blood::Packet_Decompose(packet, "hqq", &cmd, &field1, &field2)) {
        blood::LogWrite(0, L"AchievementSessionHandler.cpp", 961,
            L"[achievement-manage], ping failed; decompose failed, session:0x%I64x",
            session ? session->id : 0);
        return true;
    }
    SendFmt(session, "hqq", 5, field1, field2);
    return true;
}

// sub_0D650
bool HandleManageCheckPcLogin(blood::Session* session, blood::Packet* packet) {
    u16 cmd = 0;
    u64 pcdbid = 0, tid = 0;
    if (!blood::Packet_Decompose(packet, "hqq", &cmd, &pcdbid, &tid)) {
        blood::LogWrite(0, L"AchievementSessionHandler.cpp", 978,
            L"[achievement-manage], check failed; decompose failed, session:0x%I64x",
            session ? session->id : 0);
        return true;
    }
    bool loaded = g_daemonEventManager &&
                  AchievementEventManager_ContainsPc(g_daemonEventManager, pcdbid);
    TheManageChannelMgr()->sendFmt("hqqc", 7, pcdbid, tid, loaded ? 1 : 0);

    AchievementPcIsLoginedEvent* event = new AchievementPcIsLoginedEvent();
    if (event) {
        event->SetTime(static_cast<i64>(_time64(nullptr)));
        event->SetPcDbId(static_cast<i64>(pcdbid));
        event->WriteField<u8>(0x68, 0);
        if (g_daemonLog) AchievementLog_PostEvent(g_daemonLog, event);
        event->Release();
    }
    blood::LogWrite(1, L"AchievementSessionHandler.cpp", 993,
        L"[achievement-manage], pc login check, session:0x%I64x, pcdbid:0x%I64x, tid:%I64d, result:%d",
        session ? session->id : 0, pcdbid, tid, loaded ? 1 : 0);
    return true;
}

// ---------------------------------------------------------------------------------------------
// sub_0AC50: delayed flush after the last game channel closes.
// ---------------------------------------------------------------------------------------------
void AchievementdFlushTimer::OnTimer() {
    accumulatedMs += 5000;
    GameChannelMgr* mgr = TheGameChannelMgr();
    int remaining = mgr ? mgr->activeCount() : 0;
    bool timeover = accumulatedMs > 300000;
    if (remaining < 1 || timeover) {
        blood::LogWrite(1, L"AchievementSessionHandler.cpp", 71,
                        L"[achievementd], flush completed, timeover:%s",
                        timeover ? L"true" : L"false");
        blood::Network::Instance()->StartPort(1);
        return;
    }
    if (g_daemonEventManager) AchievementEventManager_QueueUnloadAll(g_daemonEventManager);
    blood::LogWrite(1, L"AchievementSessionHandler.cpp", 77,
                    L"[achievementd], flushing now, remain:%d", remaining);
    if (g_daemonTimerQueue) TimerQueue_Add(g_daemonTimerQueue, 5000, this);
}

} // namespace achievement

