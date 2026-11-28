#pragma once
#include "core/common.h"

#include <condition_variable>
#include <mutex>
#include <thread>
#include <vector>

namespace rhi {

class CommandPlayer;
class Device;

// Поток, исполняющий команды на бэкенде. Работу отдаёт один поток (записывающий),
// исполняется она в порядке отдачи. Каждая отдача получает следующий номер:
// работа с номером N и всё до неё исполнены, когда WaitFor(N) вернулся
class RenderThread {
public:
    using Work = void (*)(void* context);

    RenderThread()                               = default;
    RenderThread(const RenderThread&)            = delete;
    RenderThread& operator=(const RenderThread&) = delete;
    ~RenderThread();

    // Контекст бэкенда становится текущим в новом потоке; вызывающий должен его
    // отпустить до вызова
    void Start(CommandPlayer* player, Device* backend);
    // Исполняет отданное, отпускает контекст бэкенда и завершает поток
    void Stop();
    // Контекст бэкенда стал текущим в потоке; верно после исполнения первой работы
    bool HasContext() const { return mHasContext; }
    bool IsCurrentThread() const { return std::this_thread::get_id() == mThread.get_id(); }
    // Ожидание потока рендера из него самого: ошибка в журнал (один раз), работа
    // исполняется на месте
    void ReportReentry(const char* what);

    // Участок буфера команд; память участка живёт до его исполнения
    void SubmitCommands(const uint8* begin, const uint8* end);
    // Номер последней отданной работы
    uint64 GetSubmitted() const { return mSubmitted; }
    // Ожидание исполнения работы с номером number; what - что ждём, для журнала
    // долгого ожидания. Время ожидания в тиках platform::PerfCounter, при
    // выключенном gFrameTiming - 0
    uint64 WaitFor(uint64 number, const char* what);
    // Исполнить work после всего отданного и дождаться; время ожидания как у WaitFor
    uint64 RunSync(Work work, void* context);

private:
    struct Item {
        const uint8* mBegin {};
        const uint8* mEnd {};
        Work mWork {};
        void* mContext {};
    };

    void Submit(const Item& item);
    void Run();
    void Execute(const Item& item);

    CommandPlayer* mPlayer {};
    Device* mBackend {};
    std::thread mThread;
    // Номер mSubmitted пишет только отдающий поток
    uint64 mSubmitted {};
    // Пишет поток рендера до первой работы
    bool mHasContext {};
    bool mReentryReported {};

    std::mutex mMutex;
    std::condition_variable mWorkReady;
    std::condition_variable mWorkDone;
    // Под mMutex
    std::vector<Item> mQueue;
    uint64 mCompleted {};
    bool mRenderWaiting {};
    uint32 mSubmittersWaiting {};
    bool mQuit {};
};

} // namespace rhi
