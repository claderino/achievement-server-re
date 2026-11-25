// Achievement - process entry, CLI, service and the Daemon subclass (original: AchievementDaemon.cpp,
// Daemon.cpp, DaemonConfig.cpp, UpdatePerfCounter.cpp and WinServiceConsole.cpp).
//
// The original Daemon vtable has 16 slots: dtor, GetServiceName/GetLogTag/GetName/GetDescription,
// GetTimerInterval/GetTimerMaxTime, PrintVersion, initLog, setStatus, initialize, initNetwork,
// onStart, shutdown, reload, cooldown. Slot +0x38 is PrintVersion here (not the worker count as in
// the ranking build).
#pragma once
#include "AchievementDB.h"      // LogLine
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>           // must precede windows.h (winsock.h clash)
#include <ws2tcpip.h>
#include <windows.h>
#include <wchar.h>

namespace achievement {

// ---- packed configuration (23 defs, 0x60 bytes, offsets verified from XmlConfigDef) ------------
#pragma pack(push, 4)
struct DaemonConfigData {
    const wchar_t* rootPath;                 // 0x00 root-path       (required)
    const wchar_t* configPath;               // 0x08 config-path     (required)
    const wchar_t* logPath;                  // 0x10 log-path        (required)
    const wchar_t* dataPath;                 // 0x18 data-path       (required)
    const char*    cert;                     // 0x20 cert             (required, ANSI path)
    uint64_t       alertSendAddress;         // 0x28 alert-send-address
    int32_t        logCodepage;              // 0x30 log-codepage  default 0
    int32_t        internalPort;             // 0x34 internal-port default 22200
    int32_t        managePort;               // 0x38 manage-port   default 32200
    int32_t        workerThread;             // 0x3c worker-thread default 0
    int32_t        dumpType;                 // 0x40 dump-type     default 2
    int32_t        checkPingTime;            // 0x44 check-ping-time default 30000
    uint8_t        pingEnable;               // 0x48 ping-enable   default yes
    uint8_t        disconnectWhenPingTimeout;// 0x49 default yes
    uint8_t        reserved4A[2];
    int32_t        eventThread;              // 0x4c event-thread  default 0
    int32_t        maxPcCount;               // 0x50 max-pc-count  default 400000
    int32_t        updateCycle;              // 0x54 update-cycle  default 3000
    uint8_t        logRegisterChange;        // 0x58 default no
    uint8_t        reserved59[3];
    int32_t        reserved5C;
};
#pragma pack(pop)
static_assert(sizeof(DaemonConfigData) == 0x60, "packed config must be 0x60 bytes");

class DaemonConfig {
public:
    DaemonConfig();
    ~DaemonConfig();
    bool Load(const wchar_t* pathOrDir);
    void PrintAll() const;
    const DaemonConfigData* Data() const { return &data_; }
    DaemonConfigData* Data() { return &data_; }
    const wchar_t* CertPathWide() const { return certWide_; }

private:
    DaemonConfig(const DaemonConfig&);
    DaemonConfig& operator=(const DaemonConfig&);
    DaemonConfigData data_;
    wchar_t* certWide_;
    wchar_t* pool_;
};

// ---- daemon base (16 virtuals in the original vtable order) ------------------------------------
class Daemon {
public:
    Daemon();
    virtual ~Daemon();

    virtual const wchar_t* GetServiceName() = 0;   // +0x08
    virtual const wchar_t* GetLogTag() = 0;        // +0x10
    virtual const wchar_t* GetName() = 0;          // +0x18
    virtual const wchar_t* GetDescription() = 0;   // +0x20
    virtual int GetTimerInterval();                // +0x28 = 1000 ms
    virtual int GetTimerMaxTime();                 // +0x30 = 20 s
    virtual void PrintVersion() = 0;               // +0x38
    virtual bool InitLog() = 0;                    // +0x40
    virtual bool SetStatus(int);                   // +0x48 default: no-op -> true
    virtual bool Initialize() = 0;                 // +0x50
    virtual bool InitNetwork() = 0;                // +0x58
    virtual bool OnStart() = 0;                    // +0x60
    virtual void Shutdown() = 0;                   // +0x68
    virtual bool Reload(const wchar_t*, int) = 0;  // +0x70
    virtual bool Cooldown();                       // +0x78 default: no-op -> true

    static Daemon* Instance() { return instance_; }
    const wchar_t* Version() const { return version_; }
    DaemonConfig* Config() const { return config_; }
    void SetConfig(DaemonConfig* c) { config_ = c; }
    const wchar_t* ConfigPath() const { return configPath_; }
    void SetConfigPath(const wchar_t* p);
    const wchar_t* ExeDirectory() const { return exeDir_; }
    HANDLE StopEvent() const { return stopEvent_; }
    void RequestStop() { if (stopEvent_) SetEvent(stopEvent_); }
    int State() const { return state_; }
    void SetState(int s) { state_ = s; }
    void ReadVersion();

    // Daemon.cpp life cycle (sub_21400 / sub_225D0).
    bool Run(int runMode);
    bool StartServiceMode();
    void TimerLoop();
    void SelectNetworkAddresses();

protected:
    static Daemon* instance_;
    wchar_t version_[32];
    wchar_t configPath_[0x208];
    wchar_t exeDir_[MAX_PATH];
    wchar_t publicAddress_[20];
    wchar_t internalAddress_[20];
    wchar_t hostname_[256];
    DaemonConfig* config_;
    HANDLE stopEvent_;
    int state_;
};

// ---- application daemon -----------------------------------------------------------------------
class AchievementDaemon : public Daemon {
public:
    AchievementDaemon();
    virtual ~AchievementDaemon();

    virtual const wchar_t* GetServiceName() override { return L"BnS AchievementDaemon"; }
    virtual const wchar_t* GetLogTag() override { return L"achievement-daemon"; }
    virtual const wchar_t* GetName() override { return L"Blade&Soul OuterWorld AchievementDaemon"; }
    virtual const wchar_t* GetDescription() override { return L"Blade&Soul OuterWorld AchievementDaemon"; }
    virtual void PrintVersion() override;
    virtual bool InitLog() override;
    virtual bool Initialize() override;
    virtual bool InitNetwork() override;
    virtual bool OnStart() override;
    virtual void Shutdown() override;
    virtual bool Reload(const wchar_t*, int) override;

private:
    void* logMedia_;
    void* achievementLog_;
    void* eventManager_;
    void* counterSet_;
    void* gameChannelManager_;
    void* manageChannelLock_;
};

// ---- CLI / process entry -----------------------------------------------------------------------
int DaemonMain(int argc, wchar_t** argv, wchar_t** envp);
void PrintUsage(const wchar_t* exe);
bool InstallService(const wchar_t* serviceName, const wchar_t* postfix, const wchar_t* confDir);
bool UninstallService(const wchar_t* serviceName, const wchar_t* postfix);

} // namespace achievement
