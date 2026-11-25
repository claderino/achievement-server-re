// AchievementLog implementation.  See AchievementLog.h for the extern list.
// Original line numbers are preserved in the two write-failure log records (346, 354).
#include "AchievementLog.h"

#include <cstdio>
#include <cwchar>
#include <ctime>
#include <cstring>

#include <shlwapi.h>
#pragma comment(lib, "shlwapi.lib")

namespace achievement {

namespace {
const size_t kMaxLineChars = 4000;
const size_t kMaxBufferBytes = 4 * 1024 * 1024;

void AppendFormat(std::wstring& out, const wchar_t* fmt, ...) {
    wchar_t tmp[512];
    va_list ap;
    va_start(ap, fmt);
    _vsnwprintf_s(tmp, 512, fmt, ap);
    va_end(ap);
    out.append(tmp);
}
} // namespace

AchievementLog::AchievementLog()
    : wakeEvent_(nullptr), sequence_(0), codepage_(0), running_(false), threads_(nullptr) {
    memset(&lastFlushTime_, 0, sizeof(lastFlushTime_));
    memset(&startTime_, 0, sizeof(startTime_));
    directory_[0] = L'\0';
    fileName_[0] = L'\0';
    InitializeCriticalSection(&listLock_);
    bytes_.reserve(64 * 1024);
}

AchievementLog::~AchievementLog() {
    Stop();
    if (wakeEvent_) { CloseHandle(wakeEvent_); wakeEvent_ = nullptr; }
    DeleteCriticalSection(&listLock_);
}

bool AchievementLog::Start(u32 codepage, const wchar_t* logPath, blood::ThreadManager* threads,
                           const SYSTEMTIME& startTime) {
    codepage_ = codepage;
    threads_ = threads;
    startTime_ = startTime;
    lastFlushTime_ = startTime;
    PathCombineW(directory_, logPath ? logPath : L"", L"event");
    PathAddBackslashW(directory_);
    CreateDirectories(directory_);
    wakeEvent_ = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!wakeEvent_) return false;
    MakeFileName(startTime_);
    running_ = true;
    return threads_ ? threads_->Start(this) : false;
}

void AchievementLog::Stop() {
    if (!running_) return;
    running_ = false;
    if (wakeEvent_) SetEvent(wakeEvent_);
    if (threads_) threads_->Stop(this, 5000, true, true);
}

void AchievementLog::CreateDirectories(const wchar_t* path) {
    std::wstring full(path ? path : L"");
    for (size_t i = 3; i < full.size(); ++i) {
        if (full[i] == L'\\' || full[i] == L'/') {
            std::wstring part(full.substr(0, i));
            if (!part.empty()) CreateDirectoryW(part.c_str(), nullptr);
        }
    }
    CreateDirectoryW(full.c_str(), nullptr);
}

void AchievementLog::MakeFileName(const SYSTEMTIME& now) {
    _snwprintf_s(fileName_, MAX_PATH, _TRUNCATE,
        L"%sachievement-event(%04d%02d%02d-%02d%02d%02d,%05d)%04d%02d%02d-%02d.log",
        directory_, startTime_.wYear, startTime_.wMonth, startTime_.wDay,
        startTime_.wHour, startTime_.wMinute, startTime_.wSecond,
        static_cast<int>(GetCurrentProcessId()),
        now.wYear, now.wMonth, now.wDay, now.wHour);
}

void AchievementLog::PostEvent(AchievementEvent* event) {
    if (!event || !running_) return;
    event->AddRef();
    EnterCriticalSection(&listLock_);
    pending_.push_back(event);
    LeaveCriticalSection(&listLock_);
    if (wakeEvent_) SetEvent(wakeEvent_);
}

void AchievementLog::Flush() {
    if (bytes_.empty()) return;
    SYSTEMTIME now{};
    GetLocalTime(&now);
    if (now.wYear != lastFlushTime_.wYear || now.wMonth != lastFlushTime_.wMonth ||
        now.wDay != lastFlushTime_.wDay || now.wHour != lastFlushTime_.wHour) {
        MakeFileName(now);
        lastFlushTime_ = now;
    }
    HANDLE file = CreateFileW(fileName_, GENERIC_WRITE, FILE_SHARE_READ, nullptr,
                              OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        CreateDirectories(directory_);
        file = CreateFileW(fileName_, GENERIC_WRITE, FILE_SHARE_READ, nullptr,
                           OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (file == INVALID_HANDLE_VALUE) return;
    }
    LARGE_INTEGER zero{};
    SetFilePointerEx(file, zero, nullptr, FILE_END);
    DWORD written = 0;
    BOOL ok = WriteFile(file, bytes_.data(), static_cast<DWORD>(bytes_.size()), &written, nullptr);
    CloseHandle(file);
    if (ok) {
        bytes_.clear();
        lastFlushTime_ = now;
    }
}

void AchievementLog::AppendLine(const wchar_t* line) {
    int needed = WideCharToMultiByte(codepage_, 0, line, -1, nullptr, 0, nullptr, nullptr);
    if (needed <= 1) return;
    if (bytes_.size() + static_cast<size_t>(needed) > kMaxBufferBytes) Flush();
    size_t old = bytes_.size();
    bytes_.resize(old + static_cast<size_t>(needed - 1));
    WideCharToMultiByte(codepage_, 0, line, static_cast<int>(wcslen(line)),
                        &bytes_[old], static_cast<int>(needed - 1), nullptr, nullptr);
}

void AchievementLog::WriteEvents(const SYSTEMTIME& now, std::vector<AchievementEvent*>& events) {
    for (AchievementEvent* event : events) {
        if (!event) continue;
        line_.clear();
        line_.reserve(kMaxLineChars);
        ++sequence_;

        wchar_t wall[128]{};
        _snwprintf_s(wall, 128, _TRUNCATE, L"%04d/%02d/%02d-%02d:%02d:%02d.%03d%s%s",
                     now.wYear, now.wMonth, now.wDay, now.wHour, now.wMinute, now.wSecond,
                     now.wMilliseconds, L"", L"");
        __time64_t t = static_cast<__time64_t>(event->Time());
        tm local{};
        _localtime64_s(&local, &t);
        wchar_t eventTime[128]{};
        _snwprintf_s(eventTime, 128, _TRUNCATE, L"%04d/%02d/%02d-%02d:%02d:%02d%s%s",
                     local.tm_year + 1900, local.tm_mon + 1, local.tm_mday,
                     local.tm_hour, local.tm_min, local.tm_sec, L"", L"");

        // The original writes a fixed-width CSV: 7 header fields (tid BEFORE pcdbid)
        // followed by 60 descriptor slots, most of them empty.
        AppendFormat(line_, L"%I64d,%s,%d,%I64d,%I64d,%d,%s", sequence_, wall,
                     static_cast<int>(event->EventId()), event->Tid(), event->PcDbId(),
                     static_cast<int>(event->ClusterId()), eventTime);

        bool complete = true;
        std::wstring slots[60];
        const EventDescriptor* desc = event->Descriptor();
        if (desc && desc->fields && desc->fieldCount > 0 && desc->fieldCount < 4096) {
            const u8* base = reinterpret_cast<const u8*>(event);
            for (int i = 0; i < desc->fieldCount; ++i) {
                const EventField& f = desc->fields[i];
                if (f.objectOffset < 0 || f.objectOffset > 0x1000) { complete = false; break; }
                const u8* p = base + f.objectOffset;
                // Descriptor aliasCode is the CSV slot for numeric fields. The original's
                // string fields use a byte-offset encoding (40 -> slot 30).
                int slot = f.aliasCode;
                if (f.type == EventFieldString && slot >= 10) slot -= 10;
                wchar_t value[256] = L"";
                switch (f.type) {
                case EventFieldU8:
                    _snwprintf_s(value, 256, L"%d", static_cast<int>(*reinterpret_cast<const i8*>(p)));
                    break;
                case EventFieldU16:
                    _snwprintf_s(value, 256, L"%d", static_cast<int>(*reinterpret_cast<const i16*>(p)));
                    break;
                case EventFieldU32:
                    _snwprintf_s(value, 256, L"%d", *reinterpret_cast<const i32*>(p));
                    break;
                case EventFieldU64:
                    _snwprintf_s(value, 256, L"%I64d", *reinterpret_cast<const i64*>(p));
                    break;
                case EventFieldO16: {
                    struct Guid { u32 d1; u16 d2, d3; u8 d4[8]; } g{};
                    memcpy(&g, p, sizeof(g));
                    _snwprintf_s(value, 256,
                        L"%08X-%04X-%04X-%02X%02X-%02X%02X-%02X%02X%02X%02X",
                        g.d1, g.d2, g.d3, g.d4[0], g.d4[1], g.d4[2], g.d4[3],
                        g.d4[4], g.d4[5], g.d4[6], g.d4[7]);
                    break;
                }
                case EventFieldString: {
                    const wchar_t* ss = *reinterpret_cast<wchar_t* const*>(p);
                    i16 n = 0;
                    if (f.lengthOffset >= 0 && f.lengthOffset < 0x1000)
                        n = *reinterpret_cast<const i16*>(base + f.lengthOffset);
                    if (ss && n > 0 && n < 128) wcsncpy_s(value, 256, ss, static_cast<size_t>(n));
                    break;
                }
                default:
                    complete = false;
                    break;
                }
                if (!complete) break;
                if (slot >= 0 && slot < 60) slots[slot] = value;
            }
        }
        if (complete) {
            for (const std::wstring& sv : slots) { line_.push_back(L','); line_ += sv; }
        }
        line_ += L"\r\n";
        if (!complete || line_.size() >= kMaxLineChars) {
            blood::LogWrite(0, L"AchievementLog.cpp", 346,
                L"[achievement-log], write to line failed; invalid length, event-id:%d",
                static_cast<int>(event->EventId()));
            continue;
        }
        const size_t before = bytes_.size();
        AppendLine(line_.c_str());
        if (bytes_.size() == before) {
            Flush();
            AppendLine(line_.c_str());
            if (bytes_.size() == before) {
                blood::LogWrite(0, L"AchievementLog.cpp", 354,
                    L"[achievement-log], write to buffer failed; invalid length, event-id:%d",
                    static_cast<int>(event->EventId()));
            }
        }
    }
    for (AchievementEvent* event : events) {
        if (event) event->Release();
    }
    events.clear();
}

bool AchievementLog::Run() {
    while (running_) {
        if (wakeEvent_) WaitForSingleObject(wakeEvent_, 1000);
        if (wakeEvent_) ResetEvent(wakeEvent_);
        SYSTEMTIME now{};
        GetLocalTime(&now);
        std::vector<AchievementEvent*> batch;
        EnterCriticalSection(&listLock_);
        batch.swap(pending_);
        LeaveCriticalSection(&listLock_);
        if (!batch.empty()) WriteEvents(now, batch);
        Flush();
    }
    // Final drain, matching the original's shutdown path.
    std::vector<AchievementEvent*> batch;
    EnterCriticalSection(&listLock_);
    batch.swap(pending_);
    LeaveCriticalSection(&listLock_);
    if (!batch.empty()) {
        SYSTEMTIME now{};
        GetLocalTime(&now);
        WriteEvents(now, batch);
    }
    Flush();
    return true;
}

void AchievementLog_PostEvent(AchievementLog* log, AchievementEvent* event) {
    if (log) log->PostEvent(event);
}

AchievementLog* g_daemonLog = nullptr;

} // namespace achievement
