// AchievementManageChannel implementation.
// Original line numbers are preserved in every LogWrite call.
#include "AchievementManageChannel.h"

#include "../BloodLib/Session.h"

namespace achievement {

namespace {
ManageChannelMgr* g_manageChannelMgr = nullptr;
} // namespace

// sub_0AC10
AchievementManageChannel::AchievementManageChannel() : sessionId(0) {}

ManageChannelMgr::ManageChannelMgr() : current(nullptr) {
    InitializeCriticalSection(&lock);
}

ManageChannelMgr::~ManageChannelMgr() {
    removeAll();
    DeleteCriticalSection(&lock);
}

void ManageChannelMgr::CloseManager(AchievementManageChannel* channel) {
    if (!channel) return;
    blood::LogWrite(1, L"AchievementSessionHandler.cpp", 817,
                    L"[achievement-manage], remove from manager, session-id:0x%I64x",
                    channel->GetChannelValue());
    channel->Detach(nullptr, false);
    blood::RefCnt_Release(channel, L"AchievementSessionHandler.cpp", 0x333);
}

// sub_0D110
void ManageChannelMgr::removeAll() {
    EnterCriticalSection(&lock);
    AchievementManageChannel* old = current;
    current = nullptr;
    LeaveCriticalSection(&lock);
    CloseManager(old);
}

// sub_0D1A0
void ManageChannelMgr::set(AchievementManageChannel* channel) {
    if (!channel) return;
    EnterCriticalSection(&lock);
    AchievementManageChannel* old = current;
    blood::RefCnt_AddRef(channel, L"AchievementSessionHandler.cpp", 0x33d);
    current = channel;
    blood::LogWrite(1, L"AchievementSessionHandler.cpp", 831,
                    L"[achievement-manage], add to manager, session-id:0x%I64x",
                    channel->GetChannelValue());
    LeaveCriticalSection(&lock);
    if (old) {
        blood::LogWrite(1, L"AchievementSessionHandler.cpp", 837,
                        L"[achievement-manage], remove from manager, session-id:0x%I64x",
                        old->GetChannelValue());
        old->Detach(nullptr, false);
        blood::RefCnt_Release(old, L"AchievementSessionHandler.cpp", 0x347);
    }
}

// sub_0D270
void ManageChannelMgr::removeIf(AchievementManageChannel* channel) {
    EnterCriticalSection(&lock);
    AchievementManageChannel* old = (current == channel) ? channel : nullptr;
    if (old) current = nullptr;
    LeaveCriticalSection(&lock);
    if (old) {
        blood::LogWrite(1, L"AchievementSessionHandler.cpp", 858,
                        L"[achievement-manage], remove from manager, session-id:0x%I64x",
                        old->GetChannelValue());
        old->Detach(nullptr, false);
        blood::RefCnt_Release(old, L"AchievementSessionHandler.cpp", 0x35c);
    }
}

// sub_0D310
bool ManageChannelMgr::sendFmt(const char* fmt, ...) {
    EnterCriticalSection(&lock);
    AchievementManageChannel* ch = current;
    if (ch) blood::RefCnt_AddRef(ch, L"AchievementSessionHandler.cpp", 0x367);
    LeaveCriticalSection(&lock);
    if (!ch) return false;

    bool sent = false;
    blood::Session* session = ch->GetSession();
    if (session) {
        va_list ap;
        va_start(ap, fmt);
        blood::Session_SendPacket(session, fmt, &ap);
        va_end(ap);
        blood::RefCnt_Release(session, L"BloodLib/include/Channel.h", 0x34);
        sent = true;
    }
    blood::RefCnt_Release(ch, L"AchievementSessionHandler.cpp", 0x372);
    return sent;
}

u64 AchievementManageChannel_GetSessionId(AchievementManageChannel* channel) {
    return channel ? channel->sessionId : 0;
}

ManageChannelMgr* TheManageChannelMgr() {
    if (!g_manageChannelMgr) g_manageChannelMgr = new ManageChannelMgr();
    return g_manageChannelMgr;
}

} // namespace achievement
