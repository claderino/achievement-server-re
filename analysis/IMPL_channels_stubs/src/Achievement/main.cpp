// Achievement daemon process entry. The original real main is sub_01810 in AchievementDaemon.cpp;
// it stack-allocates the daemon, selects the run mode / console and calls DaemonMain (sub_209B0).
// --version is checked before everything else; service mode skips the remaining CLI parse when no
// console window exists.
#include "AchievementDaemon.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

namespace achievement {

namespace {
AchievementDaemon* g_serviceDaemon = NULL;
SERVICE_STATUS_HANDLE g_serviceStatus = NULL;
SERVICE_STATUS g_status;
const wchar_t* g_pendingConfigPath = NULL;

void ReportServiceStatus(DWORD currentState, DWORD exitCode, DWORD waitHint) {
    if (!g_serviceStatus) return;
    g_status.dwCurrentState = currentState;
    if (exitCode != NO_ERROR) g_status.dwWin32ExitCode = exitCode;
    g_status.dwWaitHint = waitHint;
    SetServiceStatus(g_serviceStatus, &g_status);
}

void WINAPI ServiceHandler(DWORD control) {
    if (control == SERVICE_CONTROL_STOP || control == SERVICE_CONTROL_SHUTDOWN) {
        ReportServiceStatus(SERVICE_STOP_PENDING, NO_ERROR, 3000);
        if (g_serviceDaemon) g_serviceDaemon->RequestStop();
    }
}

void WINAPI ServiceMain(DWORD argc, wchar_t** argv) {
    (void)argc;
    // ServiceMain re-parses the service command line for --conf (original sub_2D8C0).
    wchar_t* commandLine = GetCommandLineW();
    wchar_t* conf = wcsstr(commandLine, L"--conf=");
    if (conf) g_serviceDaemon->SetConfigPath(conf + 7);
    g_serviceStatus = RegisterServiceCtrlHandlerW(g_serviceDaemon->GetServiceName(), ServiceHandler);
    memset(&g_status, 0, sizeof(g_status));
    g_status.dwServiceType = SERVICE_WIN32_OWN_PROCESS;
    ReportServiceStatus(SERVICE_START_PENDING, NO_ERROR, 3000);
    ReportServiceStatus(SERVICE_RUNNING, NO_ERROR, 0);
    g_serviceDaemon->Run(0);
    ReportServiceStatus(SERVICE_STOPPED, NO_ERROR, 0);
}

bool RunAsService(AchievementDaemon* daemon) {
    g_serviceDaemon = daemon;
    SERVICE_TABLE_ENTRYW table[2];
    table[0].lpServiceName = (wchar_t*)daemon->GetServiceName();
    table[0].lpServiceProc = ServiceMain;
    table[1].lpServiceName = NULL;
    table[1].lpServiceProc = NULL;
    if (!StartServiceCtrlDispatcherW(table)) {
        LogLine(0, L"src\\Daemon.cpp", 0x1ab,
                L"[%s], service control dispatcher faild, daemon: %s, code: %s",
                daemon->GetLogTag(), daemon->GetName(), L"StartServiceCtrlDispatcherW");
        return false;
    }
    return true;
}
} // anonymous namespace

int DaemonMain(int argc, wchar_t** argv, wchar_t** envp) {
    (void)envp;

    // --version is checked FIRST, across all arguments (case-insensitive), then exit(0).
    for (int i = 1; i < argc; ++i) {
        if (_wcsicmp(argv[i], L"--version") == 0) {
            AchievementDaemon probe;
            wprintf(L"%s\n", probe.GetDescription());
            wprintf(L"%s %s %s / PlatformBinary server %s\n", probe.GetName(), L"service",
                    probe.Version(), L"0.0.210.359");
            probe.PrintVersion();
            return 0;
        }
    }

    // No console window => run mode 0 (service) and no further CLI parsing.
    int runMode = GetConsoleWindow() ? 2 : 0;
    const wchar_t* postfix = NULL;
    const wchar_t* confDir = NULL;
    if (runMode != 0) {
        for (int i = 1; i < argc; ++i) {
            const wchar_t* arg = argv[i];
            if (_wcsicmp(arg, L"--help") == 0) { PrintUsage(argv[0]); return 1; }
            if (_wcsicmp(arg, L"--text") == 0) { runMode = 1; continue; }
            if (_wcsicmp(arg, L"--window") == 0) { runMode = 2; continue; }
            if (_wcsicmp(arg, L"--install") == 0) {
                postfix = (i + 1 < argc) ? argv[i + 1] : NULL;
                confDir = (i + 2 < argc) ? argv[i + 2] : NULL;
                InstallService(L"BnS AchievementDaemon", postfix, confDir);
                return 0;
            }
            if (_wcsicmp(arg, L"--uninstall") == 0) {
                postfix = (i + 1 < argc) ? argv[i + 1] : NULL;
                UninstallService(L"BnS AchievementDaemon", postfix);
                return 0;
            }
            if (_wcsnicmp(arg, L"--conf", 6) == 0 && wcslen(arg) > 7) {
                // --conf=<dir>: the original stores arg + (2 + 6*2) bytes == arg + 7 wchars.
                runMode = runMode; // keep the selected console mode
                g_pendingConfigPath = arg + 7;
                continue;
            }
            // "--window-exitcmd" is listed in usage but has no parser case in the original.
            PrintUsage(argv[0]);
            return 1;
        }
    }

    AchievementDaemon daemon;                  // stack object in the original (about 0x7b0 bytes)
    if (g_pendingConfigPath) daemon.SetConfigPath(g_pendingConfigPath);
    if (runMode == 0) {
        RunAsService(&daemon);
        return 0;
    }
    daemon.Run(runMode);
    return 0;
}

} // namespace achievement

int wmain(int argc, wchar_t** argv, wchar_t** envp) {
    return achievement::DaemonMain(argc, argv, envp);
}
