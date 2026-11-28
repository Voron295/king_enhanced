#pragma once
#include "core/common.h"

#include <atomic>
#include <thread>

// Поток с виртуальным Run, vtable 0x652DE8. Единственный наследник - MIDI-плеер.
// Деструктор поднимает флаг остановки и ждёт завершения потока: Run обязан опрашивать IsStopRequested
class WorkerThread {
public:
    // 0x603CF0
    WorkerThread();
    // 0x603D60
    virtual ~WorkerThread();
    virtual int Run() = 0;

    // 0x603D30 - запустить поток
    void Start();
    // 0x603D50 - дождаться конца потока; без запущенного потока сразу возврат
    void Wait();

protected:
    bool IsStopRequested() const { return (mFlags & kStopRequested) != 0; }

private:
    enum : uint32 {
        kStopRequested = 0x1,
        kFinished      = 0x2, // поток отработал
    };

    // 0x603CC0 - тело потока
    void ThreadMain();

    int32 mExitCode = 0; // результат Run
    std::atomic<uint32> mFlags {};
    std::thread mThread;
};
