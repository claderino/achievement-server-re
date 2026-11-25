// Achievement event routing, worker dispatch and PC update wheel.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "AchievementEventManager.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <condition_variable>
#include <ctime>
#include <functional>
#include <limits>
#include <map>
#include <mutex>
#include <queue>
#include <thread>
#include <unordered_map>
#include <utility>
#include <vector>

#include <windows.h>

namespace achievement {
namespace {

using Clock = std::chrono::steady_clock;

constexpr u32 kWorkerTickMs = 100;
constexpr size_t kTimerBuckets = 6000;

struct TimerTicket {
    Pc* pc;
    u64 generation;
};

class PcUpdateQueue {
public:
    PcUpdateQueue() : current_(0), absoluteTick_(0) {}

    void Add(u32 delayMs, Pc* pc) {
        Remove(pc);
        const u64 generation = ++generations_[pc];
        const u64 slots = std::max<u32>(1, delayMs / kWorkerTickMs);
        if (slots < kTimerBuckets) {
            const size_t bucket = static_cast<size_t>((absoluteTick_ + slots) % kTimerBuckets);
            buckets_[bucket].push_back({pc, generation});
            pc->timerIndex = static_cast<i32>(bucket);
        } else {
            overflow_.push({absoluteTick_ + slots, pc, generation});
            pc->timerIndex = -2;
        }
    }

    void Remove(Pc* pc) {
        if (!pc || pc->timerIndex < 0) return;
        if (pc->timerIndex == -2) {
            pc->timerIndex = -1;
            generations_.erase(pc);
            return; // stale overflow tickets are ignored by Pop
        }
        const size_t bucket = static_cast<size_t>(pc->timerIndex);
        auto& tickets = buckets_[bucket];
        tickets.remove_if([&](const TimerTicket& ticket) { return ticket.pc == pc; });
        pc->timerIndex = -1;
        generations_.erase(pc);
    }

    std::vector<Pc*> Pop() {
        std::vector<Pc*> result;
        ++absoluteTick_;
        current_ = static_cast<size_t>(absoluteTick_ % kTimerBuckets);
        auto& tickets = buckets_[current_];
        for (const TimerTicket& ticket : tickets) {
            auto found = generations_.find(ticket.pc);
            if (ticket.pc && ticket.pc->timerIndex == static_cast<i32>(current_) &&
                found != generations_.end() && found->second == ticket.generation) {
                ticket.pc->timerIndex = -1;
                generations_.erase(ticket.pc);
                result.push_back(ticket.pc);
            }
        }
        tickets.clear();
        PromoteOverflow(result, absoluteTick_);
        return result;
    }

    void PromoteOverflow(std::vector<Pc*>& result, u64 absoluteTick) {
        while (!overflow_.empty() && overflow_.top().dueTick <= absoluteTick) {
            OverflowTicket ticket = overflow_.top();
            overflow_.pop();
            auto found = generations_.find(ticket.pc);
            if (ticket.pc && ticket.pc->timerIndex == -2 &&
                found != generations_.end() && found->second == ticket.generation) {
                ticket.pc->timerIndex = -1;
                generations_.erase(ticket.pc);
                result.push_back(ticket.pc);
            }
        }
    }

private:
    struct OverflowTicket {
        u64 dueTick;
        Pc* pc;
        u64 generation;
        bool operator>(const OverflowTicket& other) const { return dueTick > other.dueTick; }
    };
    std::array<std::list<TimerTicket>, kTimerBuckets> buckets_;
    std::priority_queue<OverflowTicket, std::vector<OverflowTicket>, std::greater<OverflowTicket>> overflow_;
    std::unordered_map<Pc*, u64> generations_;
    size_t current_;
    u64 absoluteTick_;
};

struct RoutingEntry {
    i64 pendingCount = 0;
    i32 workerId = -1;
};

} // namespace

struct AchievementEventManager::Impl {
    struct Worker {
        Worker(AchievementEventManager* managerPtr, i32 idValue, u32 capacity)
            : manager(managerPtr), id(idValue), sparse(capacity + 1, nullptr),
              updateQueue(), running(false), sparseCursor(0) {}

        AchievementEventManager* manager;
        i32 id;
        std::mutex mutex;
        std::condition_variable wake;
        bool running;
        std::thread thread;
        AchievementEventList pending;
        AchievementEventList processing;
        std::map<i64, Pc*> pcs;
        std::vector<Pc*> sparse;
        std::vector<Pc*> dense;
        u32 sparseCursor;
        PcUpdateQueue updateQueue;

        Pc* FindPc(i64 pcdbid, u64 hint) {
            const size_t index = static_cast<size_t>(hint >> 16);
            if (index != 0 && index < sparse.size() && sparse[index] &&
                sparse[index]->pcdbid == pcdbid) {
                return sparse[index];
            }
            auto found = pcs.find(pcdbid);
            return found == pcs.end() ? nullptr : found->second;
        }

        void ProcessEvents() {
            Worker* previousWorker = currentWorker;
            currentWorker = this;
            {
                std::lock_guard<std::mutex> lock(mutex);
                pending.SpliceTo(processing);
            }
            while (AchievementEvent* event = processing.PopFront()) {
                Pc* pc = nullptr;
                {
                    std::lock_guard<std::mutex> lock(mutex);
                    pc = FindPc(event->PcDbId(), static_cast<u64>(event->Hint()));
                }
                if (!pc) {
                    const EventDescriptor* descriptor = event->Descriptor();
                    if (descriptor && descriptor->category == 0) {
                        event->Process(manager, nullptr);
                    } else {
                        LogWrite(0, L"AchievementEventManager.cpp", 0x14F,
                            L"[event-thread], cannot process event; invalid pc or event id, pcdbid:0x%I64x, event-id:%d, hint:0x%I64x",
                            event->PcDbId(), static_cast<int>(event->EventId()), event->Hint());
                    }
                } else if (pc->tid == event->Tid() || event->EventId() == 1801) {
                    event->Process(manager, pc);
                } else {
                    LogWrite(0, L"AchievementEventManager.cpp", 0x143,
                        L"[event-thread], cannot process event; invalid tid, pcdbid:0x%I64x, event-id:%d, hint:0x%I64x, event-tid:%I64d, pc-tid:%I64d",
                        event->PcDbId(), static_cast<int>(event->EventId()), event->Hint(),
                        event->Tid(), pc->tid);
                }
                event->Release();
            }
            currentWorker = previousWorker;
        }

        void Run(u32 updateCycleMs) {
            currentWorker = this;
            while (running) {
                const auto deadline = Clock::now() + std::chrono::milliseconds(kWorkerTickMs);
                {
                    std::unique_lock<std::mutex> lock(mutex);
                    wake.wait_until(lock, deadline, [&] { return !running || !pending.Empty(); });
                }
                if (!running) break;
                ProcessEvents();
                std::vector<Pc*> expired = updateQueue.Pop();
                for (Pc* pc : expired) {
                    pc->OnTimer();
                    manager->FlushPc(pc, true);
                    updateQueue.Add(updateCycleMs, pc);
                }
                std::this_thread::sleep_until(deadline);
            }
            currentWorker = nullptr;
        }

        bool LoadPc(Pc* pc) {
            std::lock_guard<std::mutex> lock(mutex);
            auto old = pcs.find(pc->pcdbid);
            if (old != pcs.end()) {
                LogWrite(0, L"AchievementEventManager.cpp", 0xA4,
                    L"[event-thread], invalid pc found; remove old pc, old-pcdbid:0x%I64x, old-pcname:%s, pcdbid:0x%I64x, pcname:%s",
                    old->second->pcdbid, old->second->name, pc->pcdbid, pc->name);
                UnloadPcLocked(old->second);
            }
            if (sparse.size() <= 1) {
                LogWrite(0, L"AchievementEventManager.cpp", 0xBF,
                    L"[event-thread], cannot make pc id; sparse index full, pcdbid:0x%I64x, pcname:%s, pc-map:%d, density:%d",
                    pc->pcdbid, pc->name, static_cast<int>(pcs.size()), static_cast<int>(dense.size()));
                return false;
            }
            size_t slot = 0;
            for (size_t attempt = 0; attempt < sparse.size(); ++attempt) {
                sparseCursor = (sparseCursor + 1) % static_cast<u32>(sparse.size());
                if (sparseCursor == 0) sparseCursor = 1;
                if (!sparse[sparseCursor]) {
                    slot = sparseCursor;
                    break;
                }
            }
            if (slot == 0) {
                LogWrite(0, L"AchievementEventManager.cpp", 0xBF,
                    L"[event-thread], cannot make pc id; sparse index full, pcdbid:0x%I64x, pcname:%s, pc-map:%d, density:%d",
                    pc->pcdbid, pc->name, static_cast<int>(pcs.size()), static_cast<int>(dense.size()));
                return false;
            }
            pcs[pc->pcdbid] = pc;
            sparse[slot] = pc;
            pc->hint = (static_cast<u64>(slot) << 16) | static_cast<u16>(id);
            pc->denseIndex = static_cast<i32>(dense.size());
            dense.push_back(pc);
            updateQueue.Add(3000, pc); // replaced by configured cycle immediately after Start
            LogWrite(1, L"AchievementEventManager.cpp", 0xCE,
                L"[pc], pc load success, tid:%I64d, pcdbid:0x%I64x, pcname:%s, cluster-id:%d, hint:0x%I64x",
                pc->tid, pc->pcdbid, pc->name, static_cast<int>(pc->clusterId), pc->hint);
            return true;
        }

        void UnloadPcLocked(Pc* pc) {
            pcs.erase(pc->pcdbid);
            const size_t sparseIndex = static_cast<size_t>(pc->hint >> 16);
            if (sparseIndex < sparse.size() && sparse[sparseIndex] == pc) sparse[sparseIndex] = nullptr;
            if (pc->denseIndex >= 0 && static_cast<size_t>(pc->denseIndex) < dense.size() &&
                dense[static_cast<size_t>(pc->denseIndex)] == pc) {
                Pc* moved = dense.back();
                dense[static_cast<size_t>(pc->denseIndex)] = moved;
                moved->denseIndex = pc->denseIndex;
                dense.pop_back();
            }
            implManagerUnregister(pc);
            updateQueue.Remove(pc);
            LogWrite(1, L"AchievementEventManager.cpp", 0x10A,
                L"[pc], pc unload success, tid:%I64d, pcdbid:0x%I64x, pcname:%s, cluster-id:%d, hint:0x%I64x",
                pc->tid, pc->pcdbid, pc->name, static_cast<int>(pc->clusterId), pc->hint);
            pc->Release();
        }

        void UnloadPc(Pc* pc) {
            std::lock_guard<std::mutex> lock(mutex);
            UnloadPcLocked(pc);
        }

        void FlushPc(Pc* pc, bool sendUpdate) {
            std::vector<RegisterEntry*> registerInserts, registerUpdates;
            std::vector<CompletedEntry*> completedInserts, completedUpdates;
            std::vector<RewardEntry*> rewardUpdates;
            pc->CollectRegisterChanges(&registerInserts, &registerUpdates);
            pc->CollectAchievementChanges(&completedInserts, &completedUpdates, &rewardUpdates);
            const bool okRegisterInserts = AchievementDB_InsertRegisters(pc->pcdbid, registerInserts);
            const bool okRegisterUpdates = AchievementDB_UpdateRegisters(pc->pcdbid, registerUpdates);
            const bool okCompletedInserts = AchievementDB_InsertCompleted(pc->pcdbid, completedInserts);
            const bool okCompletedUpdates = AchievementDB_UpdateCompleted(pc->pcdbid, completedUpdates);
            const bool okRewards = AchievementDB_UpdateTakeStepReward(pc->pcdbid, rewardUpdates);
            pc->registersDirty = !okRegisterInserts || !okRegisterUpdates;
            pc->completedDirty = !okCompletedInserts || !okCompletedUpdates;
            pc->rewardsDirty = !okRewards;
            if (sendUpdate) {
                pc->SendUpdates(registerInserts, registerUpdates,
                                completedInserts, completedUpdates, rewardUpdates);
            }
        }

        std::function<void(Pc*)> implManagerUnregister;
    };

    std::mutex mutex;
    std::map<i64, RoutingEntry> routes;
    std::vector<std::unique_ptr<Worker>> workers;
    std::vector<u64> workerCounts;
    u32 updateCycleMs = 3000;
    thread_local static Worker* currentWorker;
};

thread_local AchievementEventManager::Impl::Worker* AchievementEventManager::Impl::currentWorker = nullptr;

AchievementEventManager* g_daemonEventManager = nullptr;

AchievementEventManager::AchievementEventManager() : impl_(new Impl()) {}
AchievementEventManager::~AchievementEventManager() { Stop(); }

bool AchievementEventManager_PostEvent(AchievementEventManager* manager, AchievementEvent* event) {
    return manager && manager->PostEvent(event);
}

bool AchievementEventManager_ContainsPc(AchievementEventManager* manager, u64 pcdbid) {
    return manager && manager->ContainsPc(static_cast<i64>(pcdbid));
}

void AchievementEventManager_QueueClusterDisconnect(AchievementEventManager* manager, u16 clusterId) {
    if (manager) manager->QueueClusterDisconnect(static_cast<i16>(clusterId));
}

void AchievementEventManager_QueueUnloadAll(AchievementEventManager* manager) {
    if (manager) manager->QueueUnloadAll();
}

bool AchievementEventManager::Start(int threadCount, u32 maxPcCount, u32 updateCycleMs) {
    Stop();
    if (threadCount <= 0) {
        SYSTEM_INFO info{};
        GetSystemInfo(&info);
        threadCount = static_cast<int>(info.dwNumberOfProcessors * 2);
    }
    if (threadCount <= 0) return false;
    impl_->updateCycleMs = updateCycleMs;
    impl_->workerCounts.assign(static_cast<size_t>(threadCount), 0);
    const u32 perThreadCapacity = ((maxPcCount / static_cast<u32>(threadCount) + 999) / 1000) * 1000;
    for (int i = 0; i < threadCount; ++i) {
        auto worker = std::make_unique<Impl::Worker>(this, i, perThreadCapacity);
        worker->implManagerUnregister = [this](Pc* pc) { UnregisterPc(pc); };
        worker->running = true;
        worker->thread = std::thread([workerPtr = worker.get(), updateCycleMs] {
            workerPtr->Run(updateCycleMs);
        });
        impl_->workers.push_back(std::move(worker));
    }
    return true;
}

void AchievementEventManager::Stop() {
    for (auto& worker : impl_->workers) {
        {
            std::lock_guard<std::mutex> lock(worker->mutex);
            worker->running = false;
        }
        worker->wake.notify_all();
    }
    for (auto& worker : impl_->workers) {
        if (worker->thread.joinable()) worker->thread.join();
        worker->ProcessEvents();
        std::vector<Pc*> pcs = worker->dense;
        for (Pc* pc : pcs) {
            worker->FlushPc(pc, false);
            worker->UnloadPc(pc);
        }
    }
    impl_->workers.clear();
    std::lock_guard<std::mutex> lock(impl_->mutex);
    impl_->routes.clear();
    std::fill(impl_->workerCounts.begin(), impl_->workerCounts.end(), 0);
}

bool AchievementEventManager::PostEvent(AchievementEvent* event) {
    if (!event) return false;
    i32 workerId = -1;
    {
        std::lock_guard<std::mutex> lock(impl_->mutex);
        auto found = impl_->routes.find(event->PcDbId());
        if (found != impl_->routes.end()) {
            workerId = found->second.workerId;
            if (event->EventId() == 1801) ++found->second.pendingCount;
        } else if ((event->EventId() == 1801 || event->EventId() == 1805 ||
                    event->EventId() == 1806) && !impl_->workers.empty()) {
            u64 best = std::numeric_limits<u64>::max();
            for (size_t i = 0; i < impl_->workerCounts.size(); ++i) {
                if (impl_->workerCounts[i] < best) {
                    best = impl_->workerCounts[i];
                    workerId = static_cast<i32>(i);
                }
            }
            ++impl_->workerCounts[static_cast<size_t>(workerId)];
            impl_->routes[event->PcDbId()] = {1, workerId};
        }
    }
    if (workerId < 0 || static_cast<size_t>(workerId) >= impl_->workers.size()) {
        LogWrite(0, L"AchievementEventManager.cpp", 0x267,
            L"[event-manager], cannot post event; pc not found, pcdbid:0x%I64x, cluster-id:%d, event-id:%d, event-name:%s, found:%s",
            event->PcDbId(), static_cast<int>(event->ClusterId()), static_cast<int>(event->EventId()),
            event->Descriptor() ? event->Descriptor()->name : L"", L"false");
        return false;
    }
    Impl::Worker* worker = impl_->workers[static_cast<size_t>(workerId)].get();
    {
        std::lock_guard<std::mutex> lock(worker->mutex);
        worker->pending.PushBack(event);
    }
    worker->wake.notify_one();
    return true;
}

bool AchievementEventManager::ContainsPc(i64 pcdbid) {
    std::lock_guard<std::mutex> lock(impl_->mutex);
    return impl_->routes.find(pcdbid) != impl_->routes.end();
}

Pc* AchievementEventManager::FindPc(i64 pcdbid, u64 hint) {
    i32 workerId = -1;
    {
        std::lock_guard<std::mutex> lock(impl_->mutex);
        auto found = impl_->routes.find(pcdbid);
        if (found != impl_->routes.end()) workerId = found->second.workerId;
    }
    if (workerId < 0 || static_cast<size_t>(workerId) >= impl_->workers.size()) return nullptr;
    Impl::Worker* worker = impl_->workers[static_cast<size_t>(workerId)].get();
    std::lock_guard<std::mutex> lock(worker->mutex);
    return worker->FindPc(pcdbid, hint);
}

bool AchievementEventManager::QueueClusterDisconnect(i16 clusterId) {
    for (size_t i = 0; i < impl_->workers.size(); ++i) {
        AchievementEvent* event = CreateAchievementEvent(1804);
        if (!event) return false;
        event->SetTime(_time64(nullptr));
        event->SetClusterId(clusterId);
        event->WriteField<u16>(0x68, 0);
        event->WriteField<u16>(0x6A, static_cast<u16>(i));
        Impl::Worker* worker = impl_->workers[i].get();
        {
            std::lock_guard<std::mutex> lock(worker->mutex);
            worker->pending.PushBack(event);
        }
        worker->wake.notify_one();
        event->Release();
    }
    return true;
}

bool AchievementEventManager::QueueUnloadAll() {
    for (size_t i = 0; i < impl_->workers.size(); ++i) {
        AchievementEvent* event = CreateAchievementEvent(1804);
        if (!event) return false;
        event->SetTime(_time64(nullptr));
        event->WriteField<u16>(0x68, 1);
        event->WriteField<u16>(0x6A, static_cast<u16>(i));
        Impl::Worker* worker = impl_->workers[i].get();
        {
            std::lock_guard<std::mutex> lock(worker->mutex);
            worker->pending.PushBack(event);
        }
        worker->wake.notify_one();
        event->Release();
    }
    return true;
}

bool AchievementEventManager::LoadPc(Pc* pc) {
    Impl::Worker* worker = Impl::currentWorker;
    if (!worker && pc) {
        const i32 id = static_cast<i32>(pc->hint & 0xFFFF);
        if (id >= 0 && static_cast<size_t>(id) < impl_->workers.size()) worker = impl_->workers[static_cast<size_t>(id)].get();
    }
    if (!worker && !impl_->workers.empty()) {
        size_t best = 0;
        for (size_t i = 1; i < impl_->workerCounts.size(); ++i) {
            if (impl_->workerCounts[i] < impl_->workerCounts[best]) best = i;
        }
        worker = impl_->workers[best].get();
    }
    if (!worker) return false;
    const bool loaded = worker->LoadPc(pc);
    if (loaded) {
        std::lock_guard<std::mutex> lock(worker->mutex);
        worker->updateQueue.Remove(pc);
        worker->updateQueue.Add(impl_->updateCycleMs, pc);
    }
    return loaded;
}

void AchievementEventManager::FlushPc(Pc* pc, bool sendUpdate) {
    if (Impl::currentWorker) Impl::currentWorker->FlushPc(pc, sendUpdate);
}

void AchievementEventManager::UnloadPc(Pc* pc) {
    if (Impl::currentWorker) Impl::currentWorker->UnloadPc(pc);
}

void AchievementEventManager::UnloadCluster(i16 clusterId) {
    if (!Impl::currentWorker) return;
    Impl::Worker* worker = Impl::currentWorker;
    std::vector<Pc*> victims;
    {
        std::lock_guard<std::mutex> lock(worker->mutex);
        for (Pc* pc : worker->dense) if (pc->clusterId == clusterId) victims.push_back(pc);
    }
    for (Pc* pc : victims) {
        worker->FlushPc(pc, false);
        worker->UnloadPc(pc);
    }
}

void AchievementEventManager::UnloadAll() {
    if (!Impl::currentWorker) return;
    Impl::Worker* worker = Impl::currentWorker;
    std::vector<Pc*> victims;
    {
        std::lock_guard<std::mutex> lock(worker->mutex);
        victims = worker->dense;
    }
    for (Pc* pc : victims) {
        worker->FlushPc(pc, false);
        worker->UnloadPc(pc);
    }
}

u32 AchievementEventManager::WorkerCount() const {
    return static_cast<u32>(impl_->workers.size());
}

void AchievementEventManager::UnregisterPc(Pc* pc) {
    if (!pc) return;
    std::lock_guard<std::mutex> lock(impl_->mutex);
    auto found = impl_->routes.find(pc->pcdbid);
    if (found == impl_->routes.end()) {
        LogWrite(0, L"AchievementEventManager.cpp", 0x296,
            L"== CRASH == [event-manager], unload failed; cannot erase pc in pcdbid map, pcdbid:0x%I64x, ref-count:%d",
            pc->pcdbid, -1);
        return;
    }
    const i32 workerId = found->second.workerId;
    --found->second.pendingCount;
    if (found->second.pendingCount < 1) {
        if (workerId >= 0 && static_cast<size_t>(workerId) < impl_->workerCounts.size()) {
            --impl_->workerCounts[static_cast<size_t>(workerId)];
        }
        impl_->routes.erase(found);
    }
}

} // namespace achievement
