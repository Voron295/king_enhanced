#include "core/WorkerThread.h"

// 0x603CF0
WorkerThread::WorkerThread() = default;

// 0x603D60
WorkerThread::~WorkerThread() {
    mFlags |= kStopRequested;
    Wait();
}

// 0x603CC0
void WorkerThread::ThreadMain() {
    if (!(mFlags & kStopRequested)) {
        mExitCode = Run();
    }
    mFlags |= kFinished;
}

// 0x603D30
void WorkerThread::Start() {
    mThread = std::thread(&WorkerThread::ThreadMain, this);
}

// 0x603D50
void WorkerThread::Wait() {
    if (mThread.joinable()) {
        mThread.join();
    }
}
