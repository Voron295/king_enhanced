#include "platform/Platform.h"

// clang-format off
// DbgHelp.h берёт типы из Windows.h
#include <Windows.h>
#include <DbgHelp.h>
// clang-format on

#include <atomic>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <intrin.h>
#include <iterator>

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

// Код исключения дампа, записанного без исключения
constexpr DWORD kNoExceptionCode = 0xE0000001;
// Запас стека, чтобы фильтр сработал при переполнении
constexpr ULONG kCrashStackReserve = 64 * 1024;
// Упавший поток может держать блокировку кучи: тогда отчёт не запишется никогда
constexpr DWORD kCrashReportTimeoutMs = 30 * 1000;

using WriteDumpFn = decltype(&MiniDumpWriteDump);

void (*sCrashHandler)(const char* what)       = nullptr;
LPTOP_LEVEL_EXCEPTION_FILTER sPrevCrashFilter = nullptr;
WriteDumpFn sWriteDump                        = nullptr;

std::atomic<DWORD> sCrashedThread = 0;
std::atomic<bool> sErrorBoxOpen   = false;
DWORD sHandlerThread              = 0;
EXCEPTION_POINTERS* sCrashInfo    = nullptr;

// "Exception 0xC0000005 at king.exe+0x12345" либо "abort"
void DescribeCrash(const EXCEPTION_RECORD& record, char* out, size_t size) {
    if (record.ExceptionCode == kNoExceptionCode) {
        std::snprintf(out, size, "abort");
        return;
    }
    char path[MAX_PATH] = "?";
    HMODULE module      = nullptr;
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, static_cast<LPCSTR>(record.ExceptionAddress), &module)) {
        GetModuleFileNameA(module, path, MAX_PATH);
    }
    const char* const slash = std::strrchr(path, '\\');
    const auto offset       = reinterpret_cast<uintptr_t>(record.ExceptionAddress) - reinterpret_cast<uintptr_t>(module);
    std::snprintf(out, size, "Exception 0x%08lX at %s+0x%llX", record.ExceptionCode, slash ? slash + 1 : path, static_cast<unsigned long long>(offset));
}

DWORD WINAPI CrashThread(void*) {
    sHandlerThread = GetCurrentThreadId();
    static char what[MAX_PATH + 64];
    DescribeCrash(*sCrashInfo->ExceptionRecord, what, sizeof(what));
    sCrashHandler(what);
    return 0;
}

// Свой поток: у упавшего может не остаться стека, а окно на нём разбирало бы сообщения окна игры
void RunCrashHandler(EXCEPTION_POINTERS* info) {
    const DWORD self = GetCurrentThreadId();
    DWORD crashed    = 0;
    if (!sCrashedThread.compare_exchange_strong(crashed, self)) {
        // Необработанное исключение C++ приходит второй раз как abort
        if (crashed == self) {
            return;
        }
        if (self == sHandlerThread) {
            TerminateProcess(GetCurrentProcess(), 1);
        }
        Sleep(INFINITE);
    }
    sCrashInfo = info;
    if (HANDLE const thread = CreateThread(nullptr, 0, CrashThread, nullptr, 0, nullptr)) {
        if (WaitForSingleObject(thread, kCrashReportTimeoutMs) == WAIT_TIMEOUT && sErrorBoxOpen) {
            WaitForSingleObject(thread, INFINITE);
        }
        CloseHandle(thread);
    }
}

LONG WINAPI CrashFilter(EXCEPTION_POINTERS* info) {
    RunCrashHandler(info);
    return sPrevCrashFilter ? sPrevCrashFilter(info) : EXCEPTION_CONTINUE_SEARCH;
}

void AbortSignal(int sig) {
    // CRT снимает обработчик перед вызовом, а abort возможен и в другом потоке
    std::signal(sig, AbortSignal);
    CONTEXT context;
    RtlCaptureContext(&context);
    EXCEPTION_RECORD record {};
    record.ExceptionCode    = kNoExceptionCode;
    record.ExceptionAddress = _ReturnAddress();
    EXCEPTION_POINTERS info {&record, &context};
    RunCrashHandler(&info);
    std::signal(sig, SIG_DFL);
    std::raise(sig);
}

// Без обработчика CRT завершает процесс в обход фильтра исключений
void InvalidParameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, uintptr_t) {
    std::abort();
}

struct ErrorBox {
    wchar_t title[128];
    wchar_t text[4096];
};

DWORD WINAPI ErrorBoxThread(void* param) {
    const ErrorBox& box = *static_cast<const ErrorBox*>(param);
    ClipCursor(nullptr);
    MessageBoxW(nullptr, box.text, box.title, MB_OK | MB_ICONERROR | MB_TOPMOST | MB_SETFOREGROUND);
    return 0;
}

} // namespace

void SetCrashHandler(void (*handler)(const char* what)) {
    sCrashHandler = handler;
    // Из системной папки: рядом с игрой может лежать старая dbghelp.dll
    if (HMODULE const module = LoadLibraryExW(L"dbghelp.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32)) {
        sWriteDump = reinterpret_cast<WriteDumpFn>(reinterpret_cast<void*>(GetProcAddress(module, "MiniDumpWriteDump")));
    }
    ULONG reserve = kCrashStackReserve;
    SetThreadStackGuarantee(&reserve);
    sPrevCrashFilter = SetUnhandledExceptionFilter(CrashFilter);
    std::signal(SIGABRT, AbortSignal);
    _set_invalid_parameter_handler(InvalidParameter);
}

bool WriteCrashDump(const char* path) {
    if (!sWriteDump) {
        return false;
    }
    CONTEXT context;
    RtlCaptureContext(&context);
    EXCEPTION_RECORD record {};
    record.ExceptionCode    = kNoExceptionCode;
    record.ExceptionAddress = _ReturnAddress();
    EXCEPTION_POINTERS here {&record, &context};

    MINIDUMP_EXCEPTION_INFORMATION exception {};
    exception.ThreadId          = sCrashInfo ? sCrashedThread.load() : GetCurrentThreadId();
    exception.ExceptionPointers = sCrashInfo ? sCrashInfo : &here;

    HANDLE const file = CreateFileA(path, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return false;
    }
    // Карта памяти процесса нужна для ошибок нехватки памяти
    const auto type = static_cast<MINIDUMP_TYPE>(MiniDumpWithIndirectlyReferencedMemory | MiniDumpWithThreadInfo | MiniDumpWithUnloadedModules | MiniDumpWithFullMemoryInfo);
    const bool ok   = sWriteDump(GetCurrentProcess(), GetCurrentProcessId(), file, type, &exception, nullptr, nullptr) != FALSE;
    CloseHandle(file);
    return ok;
}

// Окно в своём потоке: на потоке игры оно разбирало бы сообщения её окна
void ShowErrorBox(const char* title, const char* text) {
    static ErrorBox box;
    MultiByteToWideChar(CP_UTF8, 0, title, -1, box.title, static_cast<int>(std::size(box.title)));
    MultiByteToWideChar(CP_UTF8, 0, text, -1, box.text, static_cast<int>(std::size(box.text)));
    sErrorBoxOpen = true;
    if (HANDLE const thread = CreateThread(nullptr, 0, ErrorBoxThread, &box, 0, nullptr)) {
        WaitForSingleObject(thread, INFINITE);
        CloseHandle(thread);
    }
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
