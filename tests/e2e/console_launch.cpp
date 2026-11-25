// console_launch.cpp - test launcher: allocates a console for this process, then starts the
// daemon as a child that inherits it, so the daemon's GetConsoleWindow() check passes and
// --text console mode works under a console-less harness.
// Usage: console_launch.exe <daemon.exe> [daemon args...]
#include <windows.h>
#include <cstdio>
#include <string>

int wmain(int argc, wchar_t** argv) {
    if (argc < 2) { fwprintf(stderr, L"usage: console_launch <exe> [args...]\n"); return 2; }
    AllocConsole();
    std::wstring cmd;
    for (int i = 1; i < argc; ++i) {
        cmd += L'"';
        cmd += argv[i];
        cmd += L'"';
        cmd += L' ';
    }
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(NULL, cmd.data(), NULL, NULL, TRUE, 0, NULL, NULL, &si, &pi)) {
        fwprintf(stderr, L"CreateProcess failed %lu\n", GetLastError());
        return 3;
    }
    fwprintf(stderr, L"child pid %lu\n", pi.dwProcessId);
    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD code = 0;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    return (int)code;
}
