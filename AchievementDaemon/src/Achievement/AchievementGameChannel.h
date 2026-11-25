// AchievementGameChannel - game-side channel object and its manager.
// Original: AchievementSessionHandler.cpp, sub_0B260..sub_0C0B0, sub_0BDB0.
//
// The channel is what a game server (a "cluster") becomes after a successful
// command-1 hello on the internal port.  One channel per cluster id; a second
// hello for the same cluster id replaces (and closes) the first one.
//
// Externs used from other files (declarations live in their own headers):
//   blood::DaemonMillis()                         - BloodLib/BloodLib.h
//   blood::RefCnt_AddRef / RefCnt_Release         - BloodLib/BloodLib.h
//   blood::Session_SendPacket / Session_SendFmt   - BloodLib/BloodLib.h
//   blood::Channel::Bind / Detach / GetSession    - BloodLib/Channel.h
//   blood::Session::Close / RemoveFromPort / id / connection->address / channel / unbound
//                                                 - BloodLib/Session.h
//   XmlReader_sv64.dll interface version "13"    - BloodLib/XmlReader.h (optional)
//   g_daemon->config.checkPingTime / disconnectWhenPingTimeout / rootPath
//                                                 - AchievementDaemon.cpp (commented extern below)
#pragma once

#include "../BloodLib/BloodLib.h"
#include "../BloodLib/Channel.h"

#include <map>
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

class AchievementGameChannel;

// One 8-byte allowed-ip record: {u32 ipv4 network order, u16 cluster id, u16 pad},
// kept sorted by the packed 6-byte key exactly like the original std::vector.
struct AllowedCluster {
    u32 ip;
    u16 clusterId;
    u16 reserved;
};

// sub_0B260 / vtable 0x7B288, sizeof 0x38.
class AchievementGameChannel : public blood::Channel {
public:
    AchievementGameChannel();

    // vtable slot 7 (sub_0ABF0): the value logged by the dispatcher = cluster id.
    u64 GetChannelValue() override { return clusterId; }

    u16 clusterId;          // +0x28
    u64 lastPingTick;       // +0x30, DaemonMillis() of the last accepted ping/hello
};

// sub_0B290, allocated size 0x68.
class GameChannelMgr {
public:
    GameChannelMgr();
    ~GameChannelMgr();

    GameChannelMgr(const GameChannelMgr&) = delete;
    GameChannelMgr& operator=(const GameChannelMgr&) = delete;

    void finalize();                                             // sub_0B370
    bool loadIpList(const wchar_t* rootPath);                    // sub_0B410
    void dump() const;                                           // sub_0B9C0
    void shutdown();                                             // sub_0BAD0

    bool isAllowed(u32 remoteIpNetworkOrder, u16 clusterId) const;
    bool addOrReplace(AchievementGameChannel* channel);          // sub_0BC00
    bool remove(AchievementGameChannel* channel);                // sub_0BCF0
    void checkPingTimeout(int timeoutMs);                        // sub_0BDB0
    AchievementGameChannel* find(u16 clusterId);                 // sub_0C0B0, AddRef'd

    int activeCount() const;                                     // map size at +0x38
    void writeDefaultIpList(const wchar_t* rootPath);            // sub_0B930
    CRITICAL_SECTION lock;                                       // +0x00
    std::map<u16, AchievementGameChannel*> channels_;             // +0x30 sentinel replaced by std::map
    std::vector<AllowedCluster> allowed_;                        // +0x40..+0x58

};

// The daemon owns the single instance; exported so handlers can reach it.
GameChannelMgr* TheGameChannelMgr();

// sub_0BFF0: find a cluster channel and send a formatted reply.  `fmt` starts with
// the command field, e.g. Session_SendFmt(session, "hh", 2, clusterId).
bool AchievementGameChannel_SendFmt(u16 clusterId, const char* fmt, ...);

// sub_0ABF0: channel vtable slot 7 - returns the bound cluster id.
u16 AchievementGameChannel_GetClusterId(AchievementGameChannel* channel);

// sub_0B930: writes the built-in two-cluster default XML under rootPath.
void GameChannelMgr_CreateDefaultIpListXml(const wchar_t* rootPath);

// The daemon's default IP-list content (two clusters), written on first start if absent.
extern const wchar_t* const kDefaultIpListXml;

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

} // namespace achievement
