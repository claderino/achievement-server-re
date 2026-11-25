// AchievementGameChannel implementation.  See AchievementGameChannel.h for the extern list.
// Original line numbers are preserved in every LogWrite call.
//
// Externs from other translation units (declarations documented here, definitions are NOT in
// this file):
//   namespace achievement { extern struct AchievementConfigData* g_achievementConfig; }
//       - the packed 0x60-byte config at daemon+0x728 (AchievementDaemon.cpp)
//   void AchievementEventManager_QueueClusterDisconnect(void* mgr, u16 clusterId);
//       - event manager (sub_086F0), used by the session-close handler in this file's sibling
//   XmlReader_sv64.dll interface version "13": GetInterfaceVersion/CreateXmlReader/
//       DestroyXmlReader - BloodLib/XmlReader.h.  The simple XML shape used here
//       (cluster-list/cluster ip cluster-id) is parsed directly so this file has no link
//       dependency on the DLL; the observable file format is identical.
#include "AchievementGameChannel.h"

#include "../BloodLib/Session.h"

#include <algorithm>
#include <cstdlib>
#include <cwchar>
#include <cstdio>
#include <string>

#include <shlwapi.h>
#pragma comment(lib, "shlwapi.lib")

#ifndef SOURCE_FILE
#define SOURCE_FILE(name) static const wchar_t* const kSourceFile = L##name
#endif

namespace achievement {

// ---- config layout (offsets verified by REPORT_daemon.md 3.3) -------------------------------
struct AchievementConfigData {
    const wchar_t* rootPath;              // +0x00
    const wchar_t* configPath;            // +0x08
    const wchar_t* logPath;               // +0x10
    const wchar_t* dataPath;              // +0x18
    const char* cert;                     // +0x20
    u64 alertSendAddress;                 // +0x28
    int logCodepage;                      // +0x30
    int internalPort;                     // +0x34
    int managePort;                       // +0x38
    int workerThread;                     // +0x3c
    int dumpType;                         // +0x40
    int checkPingTime;                    // +0x44
    u8 pingEnable;                        // +0x48
    u8 disconnectWhenPingTimeout;         // +0x49
    u8 pad4A[2];
    int eventThread;                      // +0x4c
    int maxPcCount;                       // +0x50
    int updateCycle;                      // +0x54
    u8 logRegisterChange;                 // +0x58
};
extern AchievementConfigData* g_achievementConfig;

// Default IP list written when achievementd-iplist.xml is missing (sub_0B930).
const wchar_t* const kDefaultIpListXml =
    L"<?xml version='1.0' encoding='UTF-8'?>\n"
    L"<cluster-list>\n"
    L"\t<cluster ip='70.1.2.117' cluster-id='1'/>\n"
    L"\t<cluster ip='70.1.2.117' cluster-id='10001'/>\n"
    L"</cluster-list>\n";

namespace {

GameChannelMgr* g_gameChannelMgr = nullptr;

bool ReplaceFileIfMissing(const wchar_t* path, const wchar_t* text) {
    HANDLE h = CreateFileW(path, GENERIC_WRITE, FILE_SHARE_READ, nullptr,
                           CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    int chars = static_cast<int>(wcslen(text));
    int bytes = WideCharToMultiByte(CP_UTF8, 0, text, chars, nullptr, 0, nullptr, nullptr);
    std::string utf8;
    if (bytes > 0) {
        utf8.resize(static_cast<size_t>(bytes));
        WideCharToMultiByte(CP_UTF8, 0, text, chars, &utf8[0], bytes, nullptr, nullptr);
    }
    DWORD written = 0;
    if (!utf8.empty()) WriteFile(h, utf8.data(), static_cast<DWORD>(utf8.size()), &written, nullptr);
    CloseHandle(h);
    return true;
}

// Reads the whole file as bytes; accepts either quote character and any attribute order.
std::string ReadWholeFile(const wchar_t* path) {
    HANDLE h = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                          OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return std::string();
    LARGE_INTEGER size{};
    if (!GetFileSizeEx(h, &size) || size.QuadPart <= 0 || size.QuadPart > (1 << 20)) {
        CloseHandle(h);
        return std::string();
    }
    std::string text(static_cast<size_t>(size.QuadPart), '\0');
    DWORD got = 0;
    BOOL ok = ReadFile(h, &text[0], static_cast<DWORD>(text.size()), &got, nullptr);
    CloseHandle(h);
    if (!ok) return std::string();
    text.resize(got);
    return text;
}

void SkipSpace(const std::string& s, size_t& pos) {
    while (pos < s.size() && static_cast<unsigned char>(s[pos]) <= ' ') ++pos;
}

// Returns the value of attribute `name` of the element starting at `pos`, or an empty string.
// `pos` is left just after the closing quote.
std::string ReadAttribute(const std::string& s, size_t& pos, const char* name) {
    size_t p = pos;
    while (p < s.size()) {
        SkipSpace(s, p);
        if (p >= s.size() || s[p] == '>' || s[p] == '/') break;
        size_t start = p;
        while (p < s.size() && s[p] != '=' && s[p] != '>' && s[p] != '/' &&
               static_cast<unsigned char>(s[p]) > ' ') ++p;
        std::string attr(s, start, p - start);
        SkipSpace(s, p);
        if (p >= s.size() || s[p] != '=') continue;
        ++p;
        SkipSpace(s, p);
        if (p >= s.size() || (s[p] != '\'' && s[p] != '"')) break;
        char quote = s[p++];
        size_t vstart = p;
        while (p < s.size() && s[p] != quote) ++p;
        std::string value(s, vstart, p - start - (vstart - start));
        if (p < s.size()) ++p;
        pos = p;
        if (attr == name) return value;
    }
    return std::string();
}

} // namespace

// sub_0B260
AchievementGameChannel::AchievementGameChannel() : clusterId(0), lastPingTick(0) {
    *reinterpret_cast<void**>(this) = nullptr; // vptr is installed by the compiler
}

// sub_0B290
GameChannelMgr::GameChannelMgr() {
    InitializeCriticalSection(&lock);
    allowed_.reserve(8);
}

// sub_0B320
GameChannelMgr::~GameChannelMgr() {
    finalize();
    DeleteCriticalSection(&lock);
}

// sub_0B370
void GameChannelMgr::finalize() {
    EnterCriticalSection(&lock);
    std::map<u16, AchievementGameChannel*> copy(channels_);
    channels_.clear();
    LeaveCriticalSection(&lock);
    for (auto& kv : copy) {
        AchievementGameChannel* ch = kv.second;
        if (!ch) continue;
        ch->Detach(nullptr, false);
        blood::RefCnt_Release(ch, L"AchievementSessionHandler.cpp", 0x1c4);
    }
}

// sub_0B930
void GameChannelMgr::writeDefaultIpList(const wchar_t* rootPath) {
    wchar_t path[MAX_PATH]{};
    PathCombineW(path, rootPath ? rootPath : L"", L"achievementd-iplist.xml");
    ReplaceFileIfMissing(path, kDefaultIpListXml);
}

// sub_0B410
bool GameChannelMgr::loadIpList(const wchar_t* rootPath) {
    // The original obtains IXmlReader through XmlReader_sv64.dll and requires interface
    // version "13" (logs at source lines 207/214/219/226/232/239).  We reproduce the same
    // configuration file shape with an equivalent direct parser; the DLL externs are:
    //   bool XmlReader_Open(XmlReaderApi*);
    //   bool XmlReader_CheckVersion(const XmlReaderApi&, const wchar_t** current);
    //   IXmlReader* XmlReader_Create(const XmlReaderApi&);
    //   void XmlReader_Destroy(const XmlReaderApi&, IXmlReader*);
    // sub_0B410 logs "[daemon-list], %s missing." (line 207) when XmlReader_sv64.dll
    // cannot be loaded, and lines 214/219/226/232/239 for version/init/root failures.
    // The daemon calls sub_0B930 to create the default file, not this loader.
    if (!rootPath || !*rootPath) return false;
    wchar_t path[MAX_PATH]{};
    PathCombineW(path, rootPath, L"achievementd-iplist.xml");
    std::string xml = ReadWholeFile(path);
    if (xml.empty()) return false;
    std::vector<AllowedCluster> loaded;
    size_t pos = 0;
    for (;;) {
        size_t open = xml.find('<', pos);
        if (open == std::string::npos) break;
        size_t close = xml.find('>', open);
        if (close == std::string::npos) break;
        std::string tag(xml, open + 1, close - open - 1);
        size_t t = 0;
        SkipSpace(tag, t);
        if (tag.compare(t, 7, "cluster") == 0 && (t + 7 >= tag.size() ||
            static_cast<unsigned char>(tag[t + 7]) <= ' ' || tag[t + 7] == '/')) {
            pos = t + 7;
            std::string ip = ReadAttribute(tag, pos, "ip");
            std::string id = ReadAttribute(tag, pos, "cluster-id");
            if (!ip.empty() && !id.empty()) {
                AllowedCluster rec{};
                in_addr addr{};
                addr.s_addr = inet_addr(ip.c_str());
                rec.ip = addr.s_addr;
                rec.clusterId = static_cast<u16>(_wtoi(std::wstring(id.begin(), id.end()).c_str()));
                rec.reserved = 0;
                loaded.push_back(rec);
            }
        }
        pos = close + 1;
    }
    if (loaded.empty()) {
        blood::LogWrite(0, L"AchievementSessionHandler.cpp", 239,
                        L"[daemon-list], no root in document");
        return false;
    }
    std::sort(loaded.begin(), loaded.end(), [](const AllowedCluster& a, const AllowedCluster& b) {
        if (a.ip != b.ip) return a.ip < b.ip;
        return a.clusterId < b.clusterId;
    });
    EnterCriticalSection(&lock);
    allowed_.swap(loaded);
    LeaveCriticalSection(&lock);
    dump();
    return true;
}

// sub_0B9C0
void GameChannelMgr::dump() const {
    for (const AllowedCluster& rec : allowed_) {
        blood::LogWrite(1, L"AchievementSessionHandler.cpp", 323,
                        L"[daemon-list], dump, cluster-id:%d, ip:%s",
                        static_cast<int>(rec.clusterId), blood::IpToWideString(rec.ip));
    }
}

// sub_0BAD0
void GameChannelMgr::shutdown() {
    EnterCriticalSection(&lock);
    std::map<u16, AchievementGameChannel*> copy(channels_);
    channels_.clear();
    LeaveCriticalSection(&lock);
    for (auto& kv : copy) {
        AchievementGameChannel* ch = kv.second;
        if (!ch) continue;
        ch->Detach(nullptr, false);
        blood::RefCnt_Release(ch, L"AchievementSessionHandler.cpp", 0x1c4);
    }
}

bool GameChannelMgr::isAllowed(u32 remoteIpNetworkOrder, u16 clusterId) const {
    EnterCriticalSection(&const_cast<GameChannelMgr*>(this)->lock);
    bool found = false;
    for (const AllowedCluster& rec : allowed_) {
        if (rec.ip == remoteIpNetworkOrder && rec.clusterId == clusterId) {
            found = true;
            break;
        }
    }
    LeaveCriticalSection(&const_cast<GameChannelMgr*>(this)->lock);
    return found;
}

// sub_0BC00
bool GameChannelMgr::addOrReplace(AchievementGameChannel* channel) {
    if (!channel) return false;
    EnterCriticalSection(&lock);
    auto it = channels_.find(channel->clusterId);
    if (it != channels_.end()) {
        AchievementGameChannel* old = it->second;
        it->second = channel;
        // sub_0BC00 AddRefs the replacement only; on a fresh insert the map takes the
        // creator's existing reference (no AddRef).
        blood::RefCnt_AddRef(channel, L"AchievementSessionHandler.cpp", 0x171);
        LeaveCriticalSection(&lock);
        if (old) {
            old->Detach(nullptr, false);
            blood::RefCnt_Release(old, L"AchievementSessionHandler.cpp", 0x17d);
        }
        return true;
    }
    channels_.insert(std::make_pair(channel->clusterId, channel));
    LeaveCriticalSection(&lock);
    return true;
}

// sub_0BCF0
bool GameChannelMgr::remove(AchievementGameChannel* channel) {
    if (!channel) return false;
    EnterCriticalSection(&lock);
    auto it = channels_.find(channel->clusterId);
    bool erased = false;
    if (it != channels_.end() && it->second == channel) {
        channels_.erase(it);
        blood::RefCnt_Release(channel, L"AchievementSessionHandler.cpp", 399);
        erased = true;
    }
    LeaveCriticalSection(&lock);
    return erased;
}

// sub_0C0B0
AchievementGameChannel* GameChannelMgr::find(u16 clusterId) {
    EnterCriticalSection(&lock);
    auto it = channels_.find(clusterId);
    AchievementGameChannel* ch = (it == channels_.end()) ? nullptr : it->second;
    if (ch) blood::RefCnt_AddRef(ch, L"AchievementSessionHandler.cpp", 0x20b);
    LeaveCriticalSection(&lock);
    return ch;
}

int GameChannelMgr::activeCount() const {
    EnterCriticalSection(&const_cast<GameChannelMgr*>(this)->lock);
    int n = static_cast<int>(channels_.size());
    LeaveCriticalSection(&const_cast<GameChannelMgr*>(this)->lock);
    return n;
}

// sub_0BDB0
void GameChannelMgr::checkPingTimeout(int timeoutMs) {
    const u64 now = blood::DaemonMillis();
    std::vector<AchievementGameChannel*> timedOut;
    EnterCriticalSection(&lock);
    for (auto it = channels_.begin(); it != channels_.end() && timedOut.size() < 100;) {
        AchievementGameChannel* ch = it->second;
        if (ch && timeoutMs < static_cast<int>(now - ch->lastPingTick)) {
            timedOut.push_back(ch);
            blood::RefCnt_AddRef(ch, L"AchievementSessionHandler.cpp", 0x1b3);
            it = channels_.erase(it);
        } else {
            ++it;
        }
    }
    LeaveCriticalSection(&lock);

    for (AchievementGameChannel* ch : timedOut) {
        blood::Session* session = ch->GetSession();
        if (session) {
            const u64 diff = now - ch->lastPingTick;
            blood::LogWrite(0, L"AchievementSessionHandler.cpp", 441,
                L"[achievement-game], ping timeout, session-id:0x%I64x, cluster-id:%d, "
                L"last-received:%I64d, current:%I64d, diff:%I64d",
                session->id, static_cast<int>(ch->clusterId), ch->lastPingTick, now, diff);
            if (g_achievementConfig && g_achievementConfig->disconnectWhenPingTimeout) {
                blood::LogWrite(0, L"AchievementSessionHandler.cpp", 446,
                    L"[achievement-game], disconnect by ping, session-id:0x%I64x, cluster-id:%d, "
                    L"last-received:%I64d, current:%I64d, diff:%I64d",
                    session->id, static_cast<int>(ch->clusterId), ch->lastPingTick, now, diff);
                EnterCriticalSection(&session->lock);
                bool closed = session->Close(true);
                LeaveCriticalSection(&session->lock);
                if (closed) session->RemoveFromPort();
            }
            blood::RefCnt_Release(session, L"BloodLib/include/Channel.h", 0x34);
        }
        blood::RefCnt_Release(ch, L"AchievementSessionHandler.cpp", 0x1c4);
    }
}

// sub_0BFF0
bool AchievementGameChannel_SendFmt(u16 clusterId, const char* fmt, ...) {
    GameChannelMgr* mgr = TheGameChannelMgr();
    AchievementGameChannel* ch = mgr ? mgr->find(clusterId) : nullptr;
    if (!ch) {
        blood::LogWrite(0, L"AchievementSessionHandler.cpp", 484,
                        L"[achievement-game], channel get failed, cluster-id:%d",
                        static_cast<int>(clusterId));
        return false;
    }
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
    blood::RefCnt_Release(ch, L"AchievementSessionHandler.cpp", 493);
    return sent;
}

u16 AchievementGameChannel_GetClusterId(AchievementGameChannel* channel) {
    return channel ? channel->clusterId : 0;
}

// sub_0B930, called by AchievementDaemon_Initialize when the IP list is absent.
void GameChannelMgr_CreateDefaultIpListXml(const wchar_t* rootPath) {
    GameChannelMgr* mgr = TheGameChannelMgr();
    mgr->writeDefaultIpList(rootPath);
}

GameChannelMgr* TheGameChannelMgr() {
    if (!g_gameChannelMgr) g_gameChannelMgr = new GameChannelMgr();
    return g_gameChannelMgr;
}

} // namespace achievement
