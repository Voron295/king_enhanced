#pragma once
#include "core/common.h"

#include <atomic>
#include <condition_variable>
#include <deque>
#include <functional>
#include <mutex>
#include <thread>
#include <vector>

class JobPool;

// Задания, окончания которых ждут вместе. Деструктор ждёт их: данные, на которые ссылаются
// задания, объявляются раньше группы. Ждать группу из её же задания нельзя
class JobGroup {
public:
    JobGroup()                           = default;
    JobGroup(const JobGroup&)            = delete;
    JobGroup& operator=(const JobGroup&) = delete;
    ~JobGroup() { Wait(); }

    // Невыполненных заданий нет, их записи видны вызывающему
    bool IsDone() const { return mPending.load(std::memory_order_acquire) == 0; }
    // Ждущий сам исполняет задания группы, которые никто не начал. Чужие не берёт:
    // долгое чужое задание задержало бы его
    void Wait();

private:
    friend class JobPool;

    // Меняется под мьютексом пула: после нуля группа может быть уничтожена
    std::atomic<uint32> mPending {};
};

// Рабочие потоки для заданий, результат которых нужен позже. Отправлять и ждать можно из
// любого потока, в том числе из задания. Порядок исполнения не определён
class JobPool {
public:
    using Job = std::function<void()>;

    JobPool()                          = default;
    JobPool(const JobPool&)            = delete;
    JobPool& operator=(const JobPool&) = delete;
    ~JobPool() { Stop(); }

    void Start(uint32 workers);
    // Дожидается всех отправленных заданий, в том числе ещё не начатых
    void Stop();

    // Если рабочих потоков нет, задание исполняется сразу, внутри вызова
    void Run(JobGroup& group, Job job);

    // Вызывающий код идёт внутри задания, на рабочем или на ждущем потоке
    static bool IsInJob();

private:
    friend class JobGroup;

    struct Item {
        JobGroup* mGroup {};
        Job mJob;
    };

    void Work();
    void Wait(JobGroup& group);
    // Мьютекс снят на время задания
    void Execute(std::unique_lock<std::mutex>& lock, Item item);

    std::vector<std::thread> mThreads;
    std::mutex mMutex;
    std::condition_variable mWorkReady;
    std::condition_variable mGroupDone;
    // Под mMutex
    std::deque<Item> mQueue;
    bool mQuit {};
};

extern JobPool gJobs;
