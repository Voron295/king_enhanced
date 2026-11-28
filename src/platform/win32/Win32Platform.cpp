#include "platform/Platform.h"

#include <Windows.h>
#include <csignal>

// Системные окна (сообщения SDL) в оформлении темы Windows
#pragma comment(linker, "/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

namespace platform {

void PrepareProcess() {
    SetErrorMode(SetErrorMode(0) | SEM_FAILCRITICALERRORS | SEM_NOOPENFILEERRORBOX);
    // Размеры мониторов и окна - в настоящих пикселях при любом масштабе Windows
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
}

const char* ExecutablePath() {
    static char path[MAX_PATH];
    if (!path[0]) {
        GetModuleFileNameA(nullptr, path, MAX_PATH);
    }
    return path;
}

uint32 ProcessId() {
    return static_cast<uint32>(GetCurrentProcessId());
}

uint32 LastSystemError() {
    return static_cast<uint32>(GetLastError());
}

void AnnounceRunningInstance(const char* name) {
    // Хэндл намеренно не закрывается: мьютекс живёт до конца процесса
    CreateMutexA(nullptr, TRUE, name);
}

void DebugOutput(const char* text) {
    OutputDebugStringA(text);
}

namespace {

void (*sCrashHandler)()                       = nullptr;
LPTOP_LEVEL_EXCEPTION_FILTER sPrevCrashFilter = nullptr;

LONG WINAPI CrashFilter(EXCEPTION_POINTERS* info) {
    sCrashHandler();
    return sPrevCrashFilter ? sPrevCrashFilter(info) : EXCEPTION_CONTINUE_SEARCH;
}

void AbortSignal(int sig) {
    sCrashHandler();
    std::signal(sig, SIG_DFL);
    std::raise(sig);
}

} // namespace

void SetCrashHandler(void (*handler)()) {
    sCrashHandler    = handler;
    sPrevCrashFilter = SetUnhandledExceptionFilter(CrashFilter);
    std::signal(SIGABRT, AbortSignal);
}

void CurrentDirectory(char* out, uint32 size) {
    if (size == 0) {
        return;
    }
    const DWORD length = GetCurrentDirectoryA(size, out);
    if (length == 0 || length >= size) {
        out[0] = 0;
    }
}

LocalTime GetLocalTime() {
    SYSTEMTIME st;
    ::GetLocalTime(&st);
    return LocalTime {st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds};
}

uint32 CurrentThreadId() {
    return static_cast<uint32>(GetCurrentThreadId());
}

namespace {

int ToWin32Priority(ThreadPriority priority) {
    switch (priority) {
        case ThreadPriority::Normal:
            return THREAD_PRIORITY_NORMAL;
        case ThreadPriority::AboveNormal:
            return THREAD_PRIORITY_ABOVE_NORMAL;
        case ThreadPriority::High:
            return THREAD_PRIORITY_HIGHEST;
    }
    return THREAD_PRIORITY_NORMAL;
}

} // namespace

bool SetThreadPriority(std::thread& thread, ThreadPriority priority) {
    SetLastError(0);
    return ::SetThreadPriority(static_cast<HANDLE>(thread.native_handle()), ToWin32Priority(priority)) != FALSE;
}

bool SetCurrentThreadPriority(ThreadPriority priority) {
    SetLastError(0);
    return ::SetThreadPriority(GetCurrentThread(), ToWin32Priority(priority)) != FALSE;
}

void SetCurrentThreadName(const char* name) {
    wchar_t wide[64];
    if (MultiByteToWideChar(CP_UTF8, 0, name, -1, wide, static_cast<int>(sizeof(wide) / sizeof(wide[0]))) != 0) {
        SetThreadDescription(GetCurrentThread(), wide);
    }
}

} // namespace platform
