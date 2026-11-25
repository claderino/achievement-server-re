// AchievementLog - asynchronous raw-event audit log.
// Original: AchievementLog.cpp / StringBuilder.cpp, sub_09AA0..sub_0A440.
//
// This is NOT the diagnostic log (that is blood::LogWrite).  Every event that the game
// handler posts to the event manager is also copied here; one file per process start/hour:
//   <log-path>\event\achievement-event(<start>,<pid>)<yyyymmdd>-<hh>.log
// Each line:
//   sequence,wallclock-with-ms,event-id,pcdbid,tid,cluster-id,event-time,<field>...
// followed by CRLF, converted with the configured codepage and appended to the current file.
//
// Externs used from other files (declarations live in their own headers):
//   blood::ThreadObject / blood::ThreadManager    - BloodLib/Thread.h
//   blood::LogWrite                               - BloodLib/BloodLib.h
//   achievement::AchievementEvent / EventField    - AchievementEvent.h
//   g_daemonConfig->logPath / logCodepage         - AchievementDaemon.cpp
#pragma once

#include "../BloodLib/BloodLib.h"
#include "../BloodLib/Thread.h"

#include "AchievementEvent.h"

#include <string>
#include <vector>

namespace achievement {

using blood::u8;
using blood::u16;
using blood::u32;
using blood::u64;
using blood::i8;
using blood::i16;
using blood::i32;
using blood::i64;

class AchievementLog : public blood::ThreadObject {
public:
    AchievementLog();
    ~AchievementLog() override;

    const wchar_t* Name() const override { return L"AchievementLog"; }
    bool Run() override;                       // sub_0A100
    void Stop() override;                      // sub_0D70 equivalent

    bool Start(u32 codepage, const wchar_t* logPath, blood::ThreadManager* threads,
               const SYSTEMTIME& startTime);   // sub_09CD0
    void PostEvent(AchievementEvent* event);   // sub_09E10
    void Flush();                              // sub_0A2A0 (current hour)
    void WriteEvents(const SYSTEMTIME& now, std::vector<AchievementEvent*>& events); // sub_0A440

    bool IsRunning() const { return running_; }

private:
    void CreateDirectories(const wchar_t* path); // sub_09E70
    void MakeFileName(const SYSTEMTIME& now);    // sub_0A000
    void AppendLine(const wchar_t* line);

    CRITICAL_SECTION listLock_;                  // +0x30
    std::vector<AchievementEvent*> pending_;     // +0x58
    HANDLE wakeEvent_;                           // +0x78
    SYSTEMTIME lastFlushTime_;                   // +0x80
    i64 sequence_;                               // +0x90
    u32 codepage_;                               // +0xA0
    wchar_t directory_[MAX_PATH];                // +0xD8
    wchar_t fileName_[MAX_PATH];                 // +0x2E0
    SYSTEMTIME startTime_;                       // daemon start time for the file name
    std::wstring line_;                          // current 4000-wchar line builder
    std::string bytes_;                          // 4 MiB byte builder (flush buffer)
    bool running_;
    blood::ThreadManager* threads_;
};

// Original sub_09E10: appends one reference to the audit list and signals the worker.
void AchievementLog_PostEvent(AchievementLog* log, AchievementEvent* event);

// The daemon's single instance (AchievementDaemon.cpp, daemon+0x730).
extern AchievementLog* g_daemonLog;

} // namespace achievement
