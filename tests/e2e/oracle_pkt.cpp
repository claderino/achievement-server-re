// oracle_pkt.cpp - call the ORIGINAL Packet_DecomposeFields (RVA 0x26D20) in
// AchievementDaemon.oracle.dll on a crafted game-hello frame and print the fields.
#include <windows.h>
#include <cstdio>
#include <cstdarg>
#include <cstdint>

typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef u16 (*DecompFn)(const uint8_t* source, u32 available, const char* format, u64 fieldCount, void* args);

static u16 callDecomp(DecompFn f, const uint8_t* src, u32 avail, const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    u64 fc = ~(u64)0;
    u16 r = f(src, avail, fmt, fc, &ap);
    va_end(ap);
    return r;
}

static HMODULE g_base;
static LONG WINAPI OnCrash(EXCEPTION_POINTERS* ep) {
    printf("CRASH code=%lx at %p rip=%p rva=%llx\n", ep->ExceptionRecord->ExceptionCode,
           ep->ExceptionRecord->ExceptionAddress, ep->ContextRecord->Rip,
           (unsigned long long)(ep->ContextRecord->Rip - (uint64_t)g_base));
    fflush(stdout);
    return EXCEPTION_CONTINUE_SEARCH;
}

int main() {
    SetUnhandledExceptionFilter(OnCrash);
    HMODULE h = LoadLibraryExA("C:\\serverside_re\\achievement\\analysis\\AchievementDaemon.oracle.dll", NULL, 0);
    if (!h) { printf("LoadLibraryEx failed %lu\n", GetLastError()); return 1; }
    g_base = h;
    printf("oracle base %p\n", h); fflush(stdout);
    // original's Log singleton (RVA 0xB77D0) -> NULL so its LogWrite calls become no-ops
    *(void**)((char*)h + 0xB77D0) = NULL;
    auto fn = (DecompFn)((char*)h + 0x26D20);
    // frame payload after [u16 len]: cmd=1, ver=9, event=24, cluster=7801  (len=14 total)
    uint8_t buf[12] = { 1,0, 9,0,0,0, 24,0,0,0, 0xE1,0x1E };
    u16 cmd = 0, cl = 0;
    u32 ver = 0, ev = 0;
    void* argsArr[4] = { &cmd, &ver, &ev, &cl };   // MSVC x64: va_list is char*; a plain qword array works
    u16 r = fn(buf, 12, "hiih", ~(u64)0, argsArr);
    printf("original DecomposeFields(\"hiih\") -> %u  cmd=%u ver=%u ev=%u cluster=%u\n", r, cmd, ver, ev, cl);
    fflush(stdout);
    return 0;
}
