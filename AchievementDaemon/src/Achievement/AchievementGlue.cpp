// AchievementGlue.cpp - cross-module integration glue written during the integration pass.
// Bridges the application's free-function extern surface (declared in the app headers) to the
// BloodLib implementations, and defines the daemon-owned globals.
#include "AchievementEvent.h"
#include "AchievementGameChannel.h"
#include "Pc.h"

#include "../BloodLib/BloodLib.h"
#include "../BloodLib/Daemon.h"
#include "../BloodLib/Timer.h"
#include "../BloodLib/Packet.h"
#include "../BloodLib/Session.h"
#include "../BloodLib/Channel.h"

#include <cstdarg>
#include <cstring>

namespace achievement {

// Set by Daemon::Run while the console is open (text or window); console output is
// mirrored here so the window shows the same lines as the log file.
blood::Console* g_daemonConsole = nullptr;

// The application code logs through achievement::LogWrite(level, file, line, fmt, ...)
// (original sub_1CEE0 in this build: no tag / __FUNCTION__ arguments, the tag is baked into
// every format string). Forward to the BloodLib implementation.
void LogWrite(int level, const wchar_t* file, int line, const wchar_t* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    blood::LogWriteV(level, file, line, fmt, ap);
    va_end(ap);
    // Console mirroring lives in blood::WriteFormattedV so LogLine and LogWrite
    // both reach the window; do not duplicate it here.
}

// Free-function shim over blood::TimerQueue::Add (used by AchievementSessionHandler.cpp).
void TimerQueue_Add(void* queue, int delayMs, void* timer) {
    if (queue && timer)
        static_cast<blood::TimerQueue*>(queue)->Add(static_cast<blood::u32>(delayMs),
                                                     static_cast<blood::Timer*>(timer));
}

// Daemon-owned globals (assigned in AchievementDaemon::Initialize).
void* g_daemonTimerQueue = nullptr;
bool gAchievementLogRegisterChange = false;

// sub_0BFF0-style raw frame send: `bytes` is a complete wire frame ([u16 len][u16 cmd]...).
// The frame's own length word occupies the buffer's size word, so copy the frame over
// &buffer->size and queue the buffer directly.
bool AchievementGameChannel_SendRawPacket(u16 clusterId, const u8* bytes, size_t size) {
    if (!bytes || size < 4 || size > static_cast<size_t>(blood::kMaxPacketSize))
        return false;
    GameChannelMgr* mgr = TheGameChannelMgr();
    if (!mgr) return false;
    AchievementGameChannel* channel = mgr->find(clusterId);   // AddRef'd
    if (!channel) return false;
    bool ok = false;
    blood::Session* session = channel->GetSession();          // AddRef'd while bound
    if (session) {
        blood::PacketBuffer* buffer = blood::PacketBuffer::Acquire();
        if (buffer) {
            buffer->size = static_cast<blood::u16>(size);
            memcpy(&buffer->size + 1, bytes + 2, size - 2);    // fields follow the size word
            buffer->next = nullptr;
            blood::Packet packet;
            blood::Packet_Init(&packet);
            packet.current = packet.first = packet.last = buffer;
            blood::Session::SendPacketPtr(session, &packet);  // takes the buffer reference
            ok = true;
            if (!ok)
                buffer->Release(L"AchievementGlue.cpp", __LINE__);
        }
        blood::RefCnt_Release(session, L"AchievementGlue.cpp", __LINE__);
    }
    blood::RefCnt_Release(channel, L"AchievementGlue.cpp", __LINE__);
    return ok;
}

} // namespace achievement
