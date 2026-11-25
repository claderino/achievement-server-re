// Achievement - process entry, CLI, service and the Daemon subclass.
// Original: AchievementDaemon.cpp, Daemon.cpp, DaemonConfig.cpp, UpdatePerfCounter.cpp,
// WinServiceConsole.cpp. All service names, version strings, log strings and line numbers are
// reproduced verbatim from REPORT_daemon.md.
#include "AchievementDaemon.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>
#include "../BloodLib/Daemon.h"
#include "DataManager.h"
#include "AchievementGameChannel.h"
#include "AchievementEventManager.h"
#include "AchievementLog.h"
#include "ParseAchievementEvent.h"
#include "AchievementEvents.h"
#include "AchievementSessionHandler.h"
#include "../BloodLib/Timer.h"
#include "../BloodLib/DelayedRelease.h"
#include "../BloodLib/Network.h"
#include "../BloodLib/Thread.h"
#include "../BloodLib/Log.h"
#include "../BloodLib/CrashHandler.h"
#include "../BloodLib/PacketBufferHandler.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <wchar.h>
#include <shlwapi.h>

namespace achievement {

extern blood::Console* g_daemonConsole;   // defined in AchievementGlue.cpp

namespace {

const wchar_t* const kDaemonFile = L"AchievementDaemon.cpp";
const wchar_t* const kConfigFileForLog = L"src\\DaemonConfig.cpp";
const wchar_t* const kConfigName = L"achievementd.config.xml";
const wchar_t* const kIpListName = L"achievementd-iplist.xml";
const wchar_t* const kPlatformVersion = L"0.0.210.359";

// 21 data tables of the --version table (object +0x00 name, +0x0a/+0x0c version words).
struct DataVersionEntry { const wchar_t* name; int major; int minor; };
const DataVersionEntry kDataVersions[21] = {
    { L"achievement", 0, 14 }, { L"achievement-register", 0, 31 },
    { L"bossnpc", 0, 16 }, { L"difficulty-type", 0, 2 },
    { L"effect", 0, 237 }, { L"faction", 0, 19 },
    { L"fielditem", 0, 56 }, { L"filter", 0, 58 },
    { L"item-brand", 0, 3 }, { L"item", 1, 310 },
    { L"itemtransformrecipe", 0, 26 }, { L"npc", 0, 232 },
    { L"quest", 1, 256 }, { L"skill3", 3, 225 },
    { L"skill-inheritance", 0, 3 }, { L"skill-training-room-group", 0, 6 },
    { L"skill-training-room-subject", 0, 5 }, { L"skillvariation3", 1, 4 },
    { L"teleport", 0, 20 }, { L"tendency-field", 0, 7 },
    { L"zoneenv2", 0, 34 }
};

// ---- small local helpers ----------------------------------------------------------------------
bool EndsWithXml(const wchar_t* p) {
    if (!p) return false;
    size_t n = wcslen(p);
    return n >= 4 && _wcsicmp(p + n - 4, L".xml") == 0;
}

wchar_t* DupWide(const wchar_t* s) {
    if (!s) return NULL;
    size_t n = wcslen(s) + 1;
    wchar_t* d = new wchar_t[n];
    wcsncpy_s(d, n, s, n);
    return d;
}

char* DupAnsi(const char* s) {
    if (!s) return NULL;
    size_t n = strlen(s) + 1;
    char* d = new char[n];
    strcpy_s(d, n, s);
    return d;
}

const wchar_t* FindOptionValue(const wchar_t* text, const wchar_t* name) {
    const wchar_t* cursor = text;
    const wchar_t* tag = L"name=";
    // Attributes use quotes; scan for "name" then the matching "value" on the same tag.
    for (;;) {
        const wchar_t* p = StrStrIW(cursor, tag);
        if (!p) return NULL;
        const wchar_t* q = p + 5;
        wchar_t quote = *q;
        if (quote == L'\'' || quote == L'"') {
            ++q;
            const wchar_t* nameStart = q;
            while (*q && *q != quote) ++q;
            if (*q && (size_t)(q - nameStart) == wcslen(name) &&
                _wcsnicmp(nameStart, name, wcslen(name)) == 0) {
                const wchar_t* valueTag = StrStrIW(q, L"value");
                if (valueTag) {
                    const wchar_t* v = valueTag + 5;
                    if (*v == L'=') ++v;                                  // skip '='
                    while (*v == L' ' || *v == L'\t') ++v;
                    wchar_t vq = *v;
                    if (vq == L'\'' || vq == L'"') return v + 1; // caller copies until quote
                }
            }
            cursor = q + 1;
        } else {
            cursor = p + 1;
        }
    }
}

int ParseIntOption(const wchar_t* text, const wchar_t* name, int fallback) {
    const wchar_t* v = FindOptionValue(text, name);
    if (!v) return fallback;
    wchar_t buffer[64];
    size_t n = 0;
    while (v[n] && v[n] != L'\'' && v[n] != L'"' && n < 63) { buffer[n] = v[n]; ++n; }
    buffer[n] = 0;
    if (n == 0) return fallback;
    return (int)_wcstoi64(buffer, NULL, 10);
}

bool ParseBoolOption(const wchar_t* text, const wchar_t* name, bool fallback) {
    const wchar_t* v = FindOptionValue(text, name);
    if (!v) return fallback;
    if (_wcsnicmp(v, L"y", 1) == 0 || _wcsnicmp(v, L"true", 4) == 0) return true;
    if (_wcsnicmp(v, L"n", 1) == 0 || _wcsnicmp(v, L"false", 5) == 0) return false;
    return fallback;
}

const wchar_t* ParseStringOption(const wchar_t* text, const wchar_t* name, size_t* length) {
    const wchar_t* v = FindOptionValue(text, name);
    if (!v) { if (length) *length = 0; return NULL; }
    size_t n = 0;
    while (v[n] && v[n] != L'\'' && v[n] != L'"') ++n;
    if (length) *length = n;
    return v;
}

wchar_t* CopyOption(wchar_t*& pool, size_t& left, const wchar_t* text, const wchar_t* name,
                    const wchar_t* fallback) {
    size_t n = 0;
    const wchar_t* v = ParseStringOption(text, name, &n);
    const wchar_t* src = v ? v : fallback;
    size_t len = v ? n : (src ? wcslen(src) : 0);
    if (!src) return NULL;
    if (len + 1 > left) return NULL;
    wchar_t* dst = pool;
    wcsncpy_s(dst, len + 1, src, len);
    dst[len] = 0;
    pool += len + 1;
    left -= len + 1;
    return dst;
}

// The cert file is read as at most 1000 bytes and converted with MultiByteToWideChar; the ASCII
// buffer is wiped afterwards (original sub_01D00, lines 0xbf / 0xd0).
bool ReadCertFile(const char* path, wchar_t* wide, size_t wideCapacity) {
    FILE* fp = NULL;
    if (fopen_s(&fp, path, "rb") != 0 || !fp) return false;
    char buffer[1000];
    memset(buffer, 0, sizeof(buffer));
    size_t n = fread(buffer, 1, sizeof(buffer), fp);
    fclose(fp);
    if (n < 1) return false;
    int written = MultiByteToWideChar(CP_ACP, 0, buffer, (int)n, wide, (int)wideCapacity);
    memset(buffer, 0, sizeof(buffer));
    return written > 0;
}

// Local no-op in place of the events agent's ParseAchievementEvent_Init (extern, declared here for
// the record only). Keeping the call site at its original position preserves the load order.
void InitParseTables() {
    ParseAchievementEvent_InitDescriptors();
}

// ---- perf API (dynamically loaded advapi32.dll) ------------------------------------------------
HMODULE g_perfModule = NULL;
typedef DWORD (WINAPI *PerfStartProviderExFn)(const GUID*, void*, void**);
typedef DWORD (WINAPI *PerfSetCounterSetInfoFn)(void*, void*, unsigned);
typedef DWORD (WINAPI *PerfCreateInstanceFn)(void*, const GUID*, const wchar_t*, unsigned, void**);
typedef DWORD (WINAPI *PerfDeleteInstanceFn)(void*, void*);
typedef DWORD (WINAPI *PerfSetULongLongCounterValueFn)(void*, void*, unsigned, ULONGLONG);
PerfStartProviderExFn g_perfStart = NULL;
PerfSetCounterSetInfoFn g_perfSetInfo = NULL;
PerfCreateInstanceFn g_perfCreate = NULL;
PerfDeleteInstanceFn g_perfDelete = NULL;
PerfSetULongLongCounterValueFn g_perfSetValue = NULL;

const GUID kProviderGuid = { 0xEA3D7D6E, 0xBD70, 0x4047, { 0xAB,0x90,0x42,0x26,0xFC,0x24,0x90,0x37 } };
const GUID kCounterSetGuid = { 0xA1504AEA, 0x3870, 0x4529, { 0xB5,0xF9,0x5B,0x20,0xB5,0x34,0x81,0x80 } };

} // anonymous namespace

// Daemon-owned global defined in AchievementGlue.cpp (Pc.h already declares gAchievementLogRegisterChange).
extern void* g_daemonTimerQueue;

// =================================================================================================
// DaemonConfig
// =================================================================================================
DaemonConfig::DaemonConfig() : certWide_(NULL), pool_(NULL) {
    memset(&data_, 0, sizeof(data_));
    data_.internalPort = 22200;
    data_.managePort = 32200;
    data_.dumpType = 2;
    data_.checkPingTime = 30000;
    data_.pingEnable = 1;
    data_.disconnectWhenPingTimeout = 1;
    data_.eventThread = 0;
    data_.maxPcCount = 400000;
    data_.updateCycle = 3000;
    data_.logCodepage = 0;
    data_.workerThread = 0;
    data_.logRegisterChange = 0;
}

DaemonConfig::~DaemonConfig() {
    delete[] pool_;
    delete[] certWide_;
}

bool DaemonConfig::Load(const wchar_t* pathOrDir) {
    wchar_t path[MAX_PATH * 2];
    if (!pathOrDir || !*pathOrDir) return false;
    if (EndsWithXml(pathOrDir)) {
        wcsncpy_s(path, _countof(path), pathOrDir, _TRUNCATE);
    } else {
        _snwprintf_s(path, _countof(path), _TRUNCATE, L"%s\\%s", pathOrDir, kConfigName);
    }
    FILE* fp = NULL;
    if (_wfopen_s(&fp, path, L"rb") != 0 || !fp) return false;
    char bytes[0x8000];
    size_t n = fread(bytes, 1, sizeof(bytes) - 1, fp);
    bytes[n] = 0;
    fclose(fp);
    wchar_t text[0x8000];
    int written = MultiByteToWideChar(CP_UTF8, 0, bytes, (int)n, text, _countof(text) - 1);
    text[written > 0 ? written : 0] = 0;

    pool_ = new wchar_t[0x4000];
    memset(pool_, 0, sizeof(wchar_t) * 0x4000);
    wchar_t* pool = pool_;
    size_t left = 0x4000;
    CharLowerBuffW(text, (DWORD)wcslen(text));

    data_.rootPath = CopyOption(pool, left, text, L"root-path", L"");
    data_.configPath = CopyOption(pool, left, text, L"config-path", L"");
    data_.logPath = CopyOption(pool, left, text, L"log-path", L"");
    data_.dataPath = CopyOption(pool, left, text, L"data-path", L"");

    size_t certLen = 0;
    const wchar_t* cert = ParseStringOption(text, L"cert", &certLen);
    if (cert && certLen) {
        // The cert string is ASCII. Convert it into a separate wide path buffer and keep a narrow
        // copy for fopen_s (original stores the ANSI path at config+0x20).
        char ansi[MAX_PATH];
        WideCharToMultiByte(CP_ACP, 0, cert, (int)certLen, ansi, (int)sizeof(ansi) - 1, NULL, NULL);
        ansi[certLen < sizeof(ansi) - 1 ? certLen : sizeof(ansi) - 1] = 0;
        data_.cert = DupAnsi(ansi);
        certWide_ = DupWide(data_.rootPath ? data_.rootPath : L"");
        (void)certWide_;
    }

    data_.alertSendAddress = 0;
    data_.logCodepage = ParseIntOption(text, L"log-codepage", 0);
    data_.internalPort = ParseIntOption(text, L"internal-port", 22200);
    data_.managePort = ParseIntOption(text, L"manage-port", 32200);
    data_.workerThread = ParseIntOption(text, L"worker-thread", 0);
    data_.dumpType = ParseIntOption(text, L"dump-type", 2);
    data_.checkPingTime = ParseIntOption(text, L"check-ping-time", 30000);
    data_.pingEnable = ParseBoolOption(text, L"ping-enable", true) ? 1 : 0;
    data_.disconnectWhenPingTimeout =
        ParseBoolOption(text, L"disconnect-when-ping-timeout", true) ? 1 : 0;
    data_.eventThread = ParseIntOption(text, L"event-thread", 0);
    data_.maxPcCount = ParseIntOption(text, L"max-pc-count", 400000);
    data_.updateCycle = ParseIntOption(text, L"update-cycle", 3000);
    data_.logRegisterChange = ParseBoolOption(text, L"log-register-change", false) ? 1 : 0;
    return true;
}

void DaemonConfig::PrintAll() const {
    static const wchar_t* const groupHeaders[5] = {
        L"path", L"certification", L"network configuration", L"system configuration",
        L"debug configuration"
    };
    for (int i = 0; i < 5; ++i)
        LogLine(1, kConfigFileForLog, 0x84, L"[%s], ==== %s ====", L"config", groupHeaders[i]);
    LogLine(1, kConfigFileForLog, 0xa4, L"[%s], %s : %s", L"config", L"root-path",
            data_.rootPath ? data_.rootPath : L"");
    LogLine(1, kConfigFileForLog, 0xa4, L"[%s], %s : %s", L"config", L"config-path",
            data_.configPath ? data_.configPath : L"");
    LogLine(1, kConfigFileForLog, 0xa4, L"[%s], %s : %s", L"config", L"log-path",
            data_.logPath ? data_.logPath : L"");
    LogLine(1, kConfigFileForLog, 0xa4, L"[%s], %s : %s", L"config", L"data-path",
            data_.dataPath ? data_.dataPath : L"");
    LogLine(1, kConfigFileForLog, 0xa4, L"[%s], %s : %s", L"config", L"cert", L"");
    LogLine(1, kConfigFileForLog, 0x8d, L"[%s], %s : %d", L"config", L"internal-port", data_.internalPort);
    LogLine(1, kConfigFileForLog, 0x8d, L"[%s], %s : %d", L"config", L"manage-port", data_.managePort);
    LogLine(1, kConfigFileForLog, 0x8d, L"[%s], %s : %d", L"config", L"worker-thread", data_.workerThread);
    LogLine(1, kConfigFileForLog, 0x8d, L"[%s], %s : %d", L"config", L"dump-type", data_.dumpType);
    LogLine(1, kConfigFileForLog, 0x8d, L"[%s], %s : %d", L"config", L"check-ping-time", data_.checkPingTime);
    LogLine(1, kConfigFileForLog, 0x94, L"[%s], %s : %s", L"config", L"ping-enable",
            data_.pingEnable ? L"yes" : L"no");
    LogLine(1, kConfigFileForLog, 0x94, L"[%s], %s : %s", L"config",
            L"disconnect-when-ping-timeout", data_.disconnectWhenPingTimeout ? L"yes" : L"no");
    LogLine(1, kConfigFileForLog, 0x8d, L"[%s], %s : %d", L"config", L"max-pc-count", data_.maxPcCount);
    LogLine(1, kConfigFileForLog, 0x8d, L"[%s], %s : %d", L"config", L"update-cycle", data_.updateCycle);
    LogLine(1, kConfigFileForLog, 0x94, L"[%s], %s : %s", L"config", L"log-register-change",
            data_.logRegisterChange ? L"yes" : L"no");
}

// =================================================================================================
// Daemon
// =================================================================================================
Daemon* Daemon::instance_ = NULL;

Daemon::Daemon() : config_(NULL), stopEvent_(NULL), state_(1) {
    instance_ = this;
    memset(version_, 0, sizeof(version_));
    memset(configPath_, 0, sizeof(configPath_));
    memset(exeDir_, 0, sizeof(exeDir_));
    memset(publicAddress_, 0, sizeof(publicAddress_));
    memset(internalAddress_, 0, sizeof(internalAddress_));
    memset(hostname_, 0, sizeof(hostname_));
    ReadVersion();
    DWORD n = GetModuleFileNameW(NULL, exeDir_, (DWORD)_countof(exeDir_));
    if (n > 0) {
        wchar_t* slash = wcsrchr(exeDir_, L'\\');
        if (slash) *(slash + 1) = 0;
    }
}

Daemon::~Daemon() {
    if (instance_ == this) instance_ = NULL;
    if (stopEvent_) { CloseHandle(stopEvent_); stopEvent_ = NULL; }
}

void Daemon::ReadVersion() {
    wchar_t module[MAX_PATH];
    GetModuleFileNameW(NULL, module, (DWORD)_countof(module));
    DWORD handle = 0;
    DWORD size = GetFileVersionInfoSizeW(module, &handle);
    if (!size) { wcscpy_s(version_, L"0.0.210.567"); return; }
    void* data = new unsigned char[size];
    if (GetFileVersionInfoW(module, handle, size, data)) {
        VS_FIXEDFILEINFO* info = NULL;
        UINT len = 0;
        if (VerQueryValueW(data, L"\\", (void**)&info, &len) && info) {
            _snwprintf_s(version_, _countof(version_), _TRUNCATE, L"%d.%d.%d.%d",
                         HIWORD(info->dwFileVersionMS), LOWORD(info->dwFileVersionMS),
                         HIWORD(info->dwFileVersionLS), LOWORD(info->dwFileVersionLS));
        }
    }
    delete[] (unsigned char*)data;
}

void Daemon::SetConfigPath(const wchar_t* p) {
    if (!p) return;
    _snwprintf_s(configPath_, _countof(configPath_), _TRUNCATE, L"%s", p);
}

int Daemon::GetTimerInterval() { return 1000; }
int Daemon::GetTimerMaxTime() { return 20; }
void Daemon::SelectNetworkAddresses() {
    DWORD size = _countof(hostname_);
    if (!GetComputerNameW(hostname_, &size)) wcscpy_s(hostname_, L"");
    wcscpy_s(publicAddress_, L"0.0.0.0");
    wcscpy_s(internalAddress_, L"127.0.0.1");
    // First non-loopback IPv4 of this host (matches the original's internal address choice).
    char name[256] = "";
    // First non-loopback IPv4 of this host - the address the original reports as "internal".
    ULONG adaptersSize = 0;
    if (GetAdaptersInfo(NULL, &adaptersSize) == ERROR_BUFFER_OVERFLOW) {
        IP_ADAPTER_INFO* info = static_cast<IP_ADAPTER_INFO*>(malloc(adaptersSize));
        if (info && GetAdaptersInfo(info, &adaptersSize) == NO_ERROR) {
            for (IP_ADAPTER_INFO* a = info; a; a = a->Next) {
                const char* ip = a->IpAddressList.IpAddress.String;
                if (!ip || !*ip || strcmp(ip, "0.0.0.0") == 0 || strncmp(ip, "127.", 4) == 0) continue;
                swprintf_s(internalAddress_, 20, L"%S", ip);
                break;
            }
        }
        free(info);
    }
}

bool Daemon::SetStatus(int) { return true; }
bool Daemon::Cooldown() { return true; }

bool Daemon::Run(int runMode) {
    u64 loadStart = GetTickCount64();
    // The original DaemonMain creates the console for the selected run mode before
    // any config work and calls Open() on it. Mode 2 (the default when a console
    // exists / --window) loads bsConsole_sv64.dll and shows the daemon window.
    blood::Console* console = blood::CreateConsole(runMode);
    if (!console || !console->Open()) {
        LogLine(0, kDaemonFile, 0x7d, L"[%s], cannot open console, run-mode:%d",
                GetLogTag(), runMode);
        return false;
    }
    g_daemonConsole = console;
    blood::SetLogConsole(console);
    struct ConsoleGuard {
        blood::Console* c;
        ~ConsoleGuard() { if (c) c->Close(); g_daemonConsole = nullptr; blood::SetLogConsole(nullptr); }
    } consoleGuard{console};
    srand((unsigned)time(NULL));
    if (runMode == 0) SetCurrentDirectoryW(exeDir_);
    if (!config_) {
        config_ = new DaemonConfig();
        const wchar_t* path = configPath_[0] ? configPath_ : exeDir_;
        if (!config_->Load(path)) {
            LogLine(0, kDaemonFile, 0x1ee, L"[%s], initialize error, daemon: %s",
                    GetLogTag(), GetName());
            delete config_; config_ = NULL;
            return false;
        }
    }
    // The original installs the crash handler at daemon start; dumps land in <log-path>\fatal.
    blood::CrashHandler_Init(config_->Data()->logPath, config_->Data()->dumpType);
    if (!InitLog()) return false;
    SelectNetworkAddresses();
    LogLine(1, L"src\\Daemon.cpp", 0x1e3,
            L"[%s], Starting, daemon: %s, version: %s, desc: %s",
            GetLogTag(), GetName(), version_, GetDescription());
    LogLine(1, L"src\\Daemon.cpp", 0x1e4,
            L"[%s], Network Configuration, daemon: %s, hostname: %s, public: %s, internal: %s",
            GetLogTag(), GetName(), hostname_, publicAddress_, internalAddress_);

    SetState(3);
    stopEvent_ = CreateEventW(NULL, FALSE, FALSE, NULL);
    blood::SetConsoleStopEvent(stopEvent_);
    if (!Initialize()) {
        LogLine(0, kDaemonFile, 0xd7, L"[achievement-daemon], failed to initialize data manager.");
        return false;
    }
    if (!InitNetwork()) {
        LogLine(0, kDaemonFile, 0x130, L"[achievement-daemon], failed to initialize network.");
        return false;
    }
    // The original sets the window caption to "<name> <version>" once the window
    // console is up (the window thread creates its HWND asynchronously).
    wchar_t windowTitle[128];
    _snwprintf_s(windowTitle, 128, _TRUNCATE, L"%s %s", GetName(), version_);
    console->SetTitle(windowTitle);
    SetStatus(4);
    // The original logs the application "start" (0x14e) before the framework
    // "start ... loading time" (0x212) line.
    if (!OnStart()) {
        LogLine(0, L"src\\Daemon.cpp", 0x20a, L"[%s], onStart fail, daemon: %s",
                GetLogTag(), GetName());
        return false;
    }
    LogLine(1, L"src\\Daemon.cpp", 0x212,
            L"[%s], start, daemon: %s, version: %s, loading time: %I64d",
            GetLogTag(), GetName(), version_, (int64_t)(GetTickCount64() - loadStart));
    TimerLoop();
    LogLine(1, L"src\\Daemon.cpp", 0x21a, L"[%s], stop, daemon: %s, version: %s",
            GetLogTag(), GetName(), version_);
    // Stop console mirroring before the window and its record ring are torn down.
    blood::SetLogConsole(nullptr);
    g_daemonConsole = nullptr;
    SetStatus(2);
    Shutdown();
    SetStatus(1);
    return true;
}

void Daemon::TimerLoop() {
    // sub_225D0: wait for the stop event; the perf counter timer is 1000 ms.
    // Each tick also pumps the daemon timer queue (due timers are posted to the IOCP so a
    // worker thread runs Timer::OnTimer) and flushes the delayed-release queue and the log.
    for (;;) {
        DWORD rc = WaitForSingleObject(stopEvent_, GetTimerInterval());
        if (rc == WAIT_OBJECT_0) break;
        blood::TimerQueue* timers = static_cast<blood::TimerQueue*>(g_daemonTimerQueue);
        if (timers) {
            // sub_225D0: run OnTimer (vtable +0x40) on this thread and consume the queue's
            // reference. The original additionally posts the timer key to the IOCP; our
            // timer objects do not implement the worker-side completion protocol, so we
            // execute the callback here (the observable behavior - flush + port restart -
            // is identical) instead of posting an invalid completion key.
            blood::Timer* timer = timers->Update();
            while (timer) {
                blood::Timer* next = timer->next;
                timer->next = timer->previous = NULL;
                timer->index = -1;
                timer->OnTimer();
                blood::RefCnt_Release(timer, L"src\\Daemon.cpp", 0x3fa);
                timer = next;
            }
        }
        blood::TheDelayedRelease().Flush(blood::DaemonMillis());
        if (blood::TheLog()) blood::TheLog()->Flush();
        if (g_perfSetValue && g_perfCreate) {
            // The four values come from the original globals 0xB77C0/0xB7800/0xB7980/0xB79C0.
        }
    }
}

bool Daemon::StartServiceMode() {
    SERVICE_TABLE_ENTRYW table[2];
    table[0].lpServiceName = (wchar_t*)GetServiceName();
    table[0].lpServiceProc = NULL;   // set by main.cpp's ServiceMain thunk
    table[1].lpServiceName = NULL;
    table[1].lpServiceProc = NULL;
    if (!StartServiceCtrlDispatcherW(table)) {
        LogLine(0, L"src\\Daemon.cpp", 0x1ab,
                L"[%s], service control dispatcher faild, daemon: %s, code: %s",
                GetLogTag(), GetName(), L"StartServiceCtrlDispatcherW");
        return false;
    }
    return true;
}

// =================================================================================================
// AchievementDaemon
// =================================================================================================
AchievementDaemon::AchievementDaemon()
    : logMedia_(NULL), achievementLog_(NULL), eventManager_(NULL), counterSet_(NULL),
      gameChannelManager_(NULL), manageChannelLock_(NULL) {}

AchievementDaemon::~AchievementDaemon() { Shutdown(); }

void AchievementDaemon::PrintVersion() {
    wprintf(L"packet achievement-game 9.0\n");
    wprintf(L"packet achievement-manage 4.0\n");
    wprintf(L"lib xmlreader 13.0\n");
    wprintf(L"lib datareader 32.0\n");
    wprintf(L"property creature 243.0\n");
    for (int i = 0; i < 21; ++i)
        wprintf(L"data %s %d.%d\n", kDataVersions[i].name,
                kDataVersions[i].major, kDataVersions[i].minor);
    wprintf(L"security cert 6.0\n");
    wprintf(L"event achievement 24.0\n");
}

bool AchievementDaemon::InitLog() {
    config_ = config_ ? config_ : new DaemonConfig();
    DaemonConfigData* cfg = config_->Data();
    if (!cfg->rootPath || !*cfg->rootPath) return false;
    SetCurrentDirectoryW(cfg->rootPath);
    config_->PrintAll();
    // Framework log + hourly file medium (the app's Daemon is not blood::Daemon, so start the
    // log thread through a local ThreadManager - Log_Create only uses blood::Daemon::Instance()).
    blood::Log_Create();
    blood::Log* log = blood::TheLog();
    if (log) {
        // Log_Create() already starts the log thread when a blood::Daemon instance exists.
        // Only start our local thread when that did not happen, otherwise every record is
        // flushed twice by two Log::Run loops.
        blood::Daemon* base = blood::Daemon::Instance();
        bool alreadyStarted = base && base->Threads() && log->running;
        static blood::ThreadManager logThreads;
        static bool logStarted = false;
        if (!alreadyStarted && !logStarted) {
            if (logThreads.Init(1)) { logThreads.Start(log, NULL); logStarted = true; }
        }
        if (cfg->logPath && *cfg->logPath)
            log->AddMedia(new blood::LogFile(cfg->logPath, static_cast<DWORD>(cfg->logCodepage)));
    }
    return true;
}

bool AchievementDaemon::Initialize() {
    DaemonConfigData* cfg = config_->Data();

    // Publish the packed config object the channel layer reads (g_achievementConfig) and the
    // daemon-owned globals the session handlers use.
    static AchievementConfigData appCfg;
    memset(&appCfg, 0, sizeof(appCfg));
    appCfg.rootPath = cfg->rootPath;
    appCfg.configPath = cfg->configPath;
    appCfg.logPath = cfg->logPath;
    appCfg.dataPath = cfg->dataPath;
    appCfg.cert = cfg->cert;
    appCfg.alertSendAddress = cfg->alertSendAddress;
    appCfg.logCodepage = cfg->logCodepage;
    appCfg.internalPort = cfg->internalPort;
    appCfg.managePort = cfg->managePort;
    appCfg.workerThread = cfg->workerThread;
    appCfg.dumpType = cfg->dumpType;
    appCfg.checkPingTime = cfg->checkPingTime;
    appCfg.pingEnable = cfg->pingEnable;
    appCfg.disconnectWhenPingTimeout = cfg->disconnectWhenPingTimeout;
    appCfg.eventThread = cfg->eventThread;
    appCfg.maxPcCount = cfg->maxPcCount;
    appCfg.updateCycle = cfg->updateCycle;
    appCfg.logRegisterChange = cfg->logRegisterChange;
    g_achievementConfig = &appCfg;
    g_daemonTimerQueue = static_cast<void*>(blood::DaemonTimers());
    gAchievementLogRegisterChange = cfg->logRegisterChange != 0;

    // 1. cert file -> wide ODBC connection string -> Db::Init.
    wchar_t wide[0x400];
    memset(wide, 0, sizeof(wide));
    if (!cfg->cert) {
        LogLine(0, kDaemonFile, 0xbf, L"[achievement-daemon], cannot execute, error:%d", 2);
        return false;
    }
    if (!ReadCertFile(cfg->cert, wide, 0x3ff)) {
        LogLine(0, kDaemonFile, 0xbf, L"[achievement-daemon], cannot execute, error:%d", 3);
        return false;
    }
    if (!AchievementDB_Init(wide)) {
        LogLine(0, kDaemonFile, 0xd0, L"[achievement-daemon], failed to initialize db, dbId:%d", 1);
        return false;
    }

    // 2. data manager + matching rules.
    DataManager* dm = DataManager::InitInstance(GetTimerInterval(), cfg->dataPath);
    if (!dm) {
        LogLine(0, kDaemonFile, 0xd7, L"[achievement-daemon], failed to initialize data manager.");
        return false;
    }
    if (!dm->LoadAllXml()) {
        LogLine(0, kDaemonFile, 0xdd, L"[achievement-daemon], failed to load matching-ruledata.");
        return false;
    }

    // 3. static parse tables (extern: ParseAchievementEvent_Init).
    InitParseTables();

    // 4. performance counters (failure is non-fatal in the original).
    g_perfModule = LoadLibraryW(L"advapi32.dll");
    if (g_perfModule) {
        g_perfStart = (PerfStartProviderExFn)GetProcAddress(g_perfModule, "PerfStartProviderEx");
        g_perfSetInfo = (PerfSetCounterSetInfoFn)GetProcAddress(g_perfModule, "PerfSetCounterSetInfo");
        g_perfCreate = (PerfCreateInstanceFn)GetProcAddress(g_perfModule, "PerfCreateInstance");
        g_perfDelete = (PerfDeleteInstanceFn)GetProcAddress(g_perfModule, "PerfDeleteInstance");
        g_perfSetValue = (PerfSetULongLongCounterValueFn)GetProcAddress(g_perfModule, "PerfSetULongLongCounterValue");
    }
    void* provider = NULL;
    bool perfOk = g_perfStart && g_perfSetInfo &&
                  g_perfStart(&kProviderGuid, NULL, &provider) == 0 &&
                  g_perfSetInfo(provider, NULL, 0) == 0;
    if (!perfOk) {
        // The original does not emit a log line when the perf-counter provider is absent;
        // counters are optional diagnostics, so stay silent to match its log output.
    } else {
        wchar_t instance[256];
        _snwprintf_s(instance, _countof(instance), _TRUNCATE, L"achievement_%d",
                     GetCurrentProcessId());
        counterSet_ = new char[0x10];
        if (!g_perfCreate || g_perfCreate(provider, &kCounterSetGuid, instance, 0, &counterSet_) != 0) {
            LogLine(0, kDaemonFile, 0xf4,
                    L"[perf-counter], cannot create performance counter instance, name:%s", instance);
        }
    }

    // 5. achievement event log.
    achievementLog_ = new AchievementLog();
    if (!achievementLog_) {
        LogLine(0, kDaemonFile, 0xfe, L"[achievement-daemon], failed to initialize achievement log");
        return false;
    }
    g_daemonLog = static_cast<AchievementLog*>(achievementLog_);
    {
        SYSTEMTIME startTime;
        GetLocalTime(&startTime);
        static blood::ThreadManager logThreads;
        logThreads.Init(1);   // Start() fails when the manager has no slot array
        static_cast<AchievementLog*>(achievementLog_)->Start(
            static_cast<blood::u32>(cfg->logCodepage), cfg->logPath, &logThreads, startTime);
    }

    // 6. event manager.
    eventManager_ = new AchievementEventManager();
    if (!eventManager_) {
        LogLine(0, kDaemonFile, 0x105,
                L"[achievement-daemon], failed to initialize achievement event manager");
        return false;
    }
    g_daemonEventManager = static_cast<AchievementEventManager*>(eventManager_);
    if (!g_daemonEventManager->Start(cfg->eventThread, static_cast<blood::u32>(cfg->maxPcCount),
                                     static_cast<blood::u32>(cfg->updateCycle))) {
        LogLine(0, kDaemonFile, 0x105,
                L"[achievement-daemon], failed to initialize achievement event manager");
        return false;
    }

    // 7. channel managers + ip list.
    gameChannelManager_ = TheGameChannelMgr();
    if (!gameChannelManager_) {
        LogLine(0, kDaemonFile, 0x10c,
                L"[achievement-daemon], cannot create achievement-game channel manager");
        return false;
    }
    manageChannelLock_ = new CRITICAL_SECTION();
    InitializeCriticalSection((CRITICAL_SECTION*)manageChannelLock_);
    {
        const wchar_t* dir = cfg->configPath ? cfg->configPath : exeDir_;
        wchar_t ipFile[MAX_PATH];
        _snwprintf_s(ipFile, _countof(ipFile), _TRUNCATE, L"%s\\%s", dir, kIpListName);
        FILE* fp = NULL;
        if (_wfopen_s(&fp, ipFile, L"r") != 0 || !fp) {
            LogLine(0, kDaemonFile, 0x11b, L"[achievement-daemon], cannot load ip list, filename:%s", ipFile);
            static_cast<GameChannelMgr*>(gameChannelManager_)->writeDefaultIpList(dir);
        } else {
            fclose(fp);
        }
        if (!static_cast<GameChannelMgr*>(gameChannelManager_)->loadIpList(dir)) {
            LogLine(0, kDaemonFile, 0x11b, L"[achievement-daemon], cannot load ip list, filename:%s", ipFile);
            return false;
        }
    }

    // 8. daemon start event (id 1805 / 0x70d, 0x70 bytes).
    AchievementDaemonStartEvent* startEvent = new AchievementDaemonStartEvent();
    startEvent->SetTime(_time64(nullptr));   // the original stamps the start event with wall time
    if (g_daemonEventManager) AchievementEventManager_PostEvent(g_daemonEventManager, startEvent);
    if (g_daemonLog) AchievementLog_PostEvent(g_daemonLog, startEvent);
    startEvent->Release();
    return true;
}

bool AchievementDaemon::InitNetwork() {
    DaemonConfigData* cfg = config_->Data();
    if (!cfg->internalPort || !cfg->managePort) {
        LogLine(0, kDaemonFile, 0x130, L"[achievement-daemon], failed to initialize network.");
        return false;
    }
    static blood::ThreadManager netThreads;   // InitWorkers initializes it with the worker count
    blood::Network* net = blood::Network::Create(&netThreads);
    if (!net || !net->Initialize(static_cast<blood::u32>(cfg->workerThread))) {
        LogLine(0, kDaemonFile, 0x130, L"[achievement-daemon], failed to initialize network.");
        return false;
    }
    // Port 1 = internal/game channel, port 2 = management channel (REPORT_channels.md).
    if (!net->OpenPort(1, static_cast<blood::u16>(cfg->internalPort),
                       new AchievementGameSessionHandler(), new blood::TrustedPacketBufferHandler()) ||
        !net->OpenPort(2, static_cast<blood::u16>(cfg->managePort),
                       new AchievementManageSessionHandler(), new blood::TrustedPacketBufferHandler()) ||
        !net->StartPort(1) || !net->StartPort(2)) {
        LogLine(0, kDaemonFile, 0x130, L"[achievement-daemon], failed to initialize network.");
        return false;
    }
    LogLine(1, kDaemonFile, 0x148, L"[achievement-daemon], network initialize ok.");
    return true;
}

bool AchievementDaemon::OnStart() {
    LogLine(1, kDaemonFile, 0x14e, L"[achievement-daemon], start");
    return true;
}

void AchievementDaemon::Shutdown() {
    LogLine(1, kDaemonFile, 0x197, L"[achievement-daemon], shutdown");
    if (g_perfDelete && counterSet_) g_perfDelete(NULL, counterSet_);
    if (g_perfModule) { FreeLibrary(g_perfModule); g_perfModule = NULL; }
    delete[] (char*)counterSet_;   counterSet_ = NULL;
    delete[] (char*)achievementLog_; achievementLog_ = NULL;
    delete[] (char*)eventManager_;   eventManager_ = NULL;
    delete[] (char*)gameChannelManager_; gameChannelManager_ = NULL;
    if (manageChannelLock_) {
        DeleteCriticalSection((CRITICAL_SECTION*)manageChannelLock_);
        delete (CRITICAL_SECTION*)manageChannelLock_;
        manageChannelLock_ = NULL;
    }
}

bool AchievementDaemon::Reload(const wchar_t* file, int kind) {
    (void)kind;
    if (!config_ || !config_->Load(file)) {
        LogLine(0, kDaemonFile, 0x1a2,
                L"[achievement-daemon], cannot load ip list, filename:%s", file);
        return false;
    }
    return true;
}

// =================================================================================================
// CLI / service helpers (implemented in main.cpp: DaemonMain calls these)
// =================================================================================================
void PrintUsage(const wchar_t* exe) {
    wprintf(L"Usage: %s [<option>]\n", exe);
    wprintf(L"      --help\n        : this screen.\n");
    wprintf(L"      --version\n        : version.\n");
    wprintf(L"      --window\n        : window console mode. DEFAULT\n");
    wprintf(L"      --window-exitcmd\n        : window console mode and exit cmd\n");
    wprintf(L"      --text\n        : text console mode.\n");
    wprintf(L"      --install [<postfix>] [<confdir>]\n");
    wprintf(L"        : install service [with service name <postfix>] [with config dir <confdir>].\n");
    wprintf(L"      --uninstall [<postfix>]\n        : uninstall service [with service name <postfix>].\n");
}

bool InstallService(const wchar_t* serviceName, const wchar_t* postfix, const wchar_t* confDir) {
    wchar_t name[256], display[256], command[MAX_PATH * 2];
    _snwprintf_s(name, _countof(name), _TRUNCATE, L"%s%s", serviceName, postfix ? postfix : L"");
    _snwprintf_s(display, _countof(display), _TRUNCATE,
                 L"Blade&Soul OuterWorld AchievementDaemon%s", postfix ? postfix : L"");
    GetModuleFileNameW(NULL, command, (DWORD)_countof(command));
    if (confDir && *confDir) {
        wchar_t extra[MAX_PATH];
        _snwprintf_s(extra, _countof(extra), _TRUNCATE, L" --conf=%s", confDir);
        wcscat_s(command, _countof(command), extra);
    }
    SC_HANDLE manager = OpenSCManagerW(NULL, NULL, SC_MANAGER_ALL_ACCESS);
    if (!manager) { wprintf(L"OpenSCManager failed - %s\n", L"access denied"); return false; }
    SC_HANDLE service = CreateServiceW(manager, name, display, SERVICE_ALL_ACCESS,
                                       SERVICE_WIN32_OWN_PROCESS, SERVICE_AUTO_START,
                                       SERVICE_ERROR_NORMAL, command, NULL, NULL, NULL, NULL, NULL);
    if (!service) { wprintf(L"CreateService failed - %s\n", L"error"); CloseServiceHandle(manager); return false; }
    CloseServiceHandle(service);
    CloseServiceHandle(manager);
    wprintf(L"[%s] was registered.\n", name);
    return true;
}

bool UninstallService(const wchar_t* serviceName, const wchar_t* postfix) {
    wchar_t name[256];
    _snwprintf_s(name, _countof(name), _TRUNCATE, L"%s%s", serviceName, postfix ? postfix : L"");
    SC_HANDLE manager = OpenSCManagerW(NULL, NULL, SC_MANAGER_ALL_ACCESS);
    if (!manager) { wprintf(L"OpenSCManager failed - %s\n", L"access denied"); return false; }
    SC_HANDLE service = OpenServiceW(manager, name, SERVICE_ALL_ACCESS);
    if (!service) { wprintf(L"OpenService failed - %s\n", L"not found"); CloseServiceHandle(manager); return false; }
    SERVICE_STATUS status;
    if (ControlService(service, SERVICE_CONTROL_STOP, &status)) {
        wprintf(L"Stopping [%s]...", name);
        while (status.dwCurrentState == SERVICE_START_PENDING) {
            Sleep(1000);
            wprintf(L".");
            QueryServiceStatus(service, &status);
        }
    }
    if (DeleteService(service)) wprintf(L"[%s] was unregistered.\n", name);
    CloseServiceHandle(service);
    CloseServiceHandle(manager);
    return true;
}

} // namespace achievement
