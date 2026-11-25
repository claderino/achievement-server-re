// Achievement event routing and worker pool (original: AchievementEventManager.cpp).
#pragma once

#include "AchievementEventList.h"
#include "Pc.h"

#include <memory>

namespace achievement {

class AchievementEventManager {
public:
    AchievementEventManager();
    ~AchievementEventManager();

    bool Start(int threadCount, u32 maxPcCount, u32 updateCycleMs = 3000);
    void Stop();

    bool PostEvent(AchievementEvent* event); // PushBack AddRefs; caller keeps its reference
    bool ContainsPc(i64 pcdbid);
    Pc* FindPc(i64 pcdbid, u64 hint);

    bool QueueClusterDisconnect(i16 clusterId);
    bool QueueUnloadAll();

    // Called by event handlers on the worker that is currently dispatching the event.
    bool LoadPc(Pc* pc);
    void FlushPc(Pc* pc, bool sendUpdate);
    void UnloadPc(Pc* pc);
    void UnloadCluster(i16 clusterId);
    void UnloadAll();

    u32 WorkerCount() const;

private:
    void UnregisterPc(Pc* pc);
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

// Free-function compatibility surface used by AchievementSessionHandler.cpp.
extern AchievementEventManager* g_daemonEventManager;
bool AchievementEventManager_PostEvent(AchievementEventManager* manager, AchievementEvent* event);
bool AchievementEventManager_ContainsPc(AchievementEventManager* manager, u64 pcdbid);
void AchievementEventManager_QueueClusterDisconnect(AchievementEventManager* manager, u16 clusterId);
void AchievementEventManager_QueueUnloadAll(AchievementEventManager* manager);

} // namespace achievement
