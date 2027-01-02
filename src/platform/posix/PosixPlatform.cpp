#ifndef _WIN32

#include "platform/Platform.h"

#include <SDL3/SDL_platform.h>
#include <cerrno>
#include <climits>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <pthread.h>
#include <sys/time.h>
#include <unistd.h>

#ifdef __APPLE__
#include <mach-o/dyld.h>
#include <pthread/qos.h>
#else
#include <sys/resource.h>
#ifdef __ANDROID__
#include <android/log.h>
#endif
#include <sys/syscall.h>
#endif

namespace platform {

const char* ExecutablePath() {
    static char path[PATH_MAX];
    if (!path[0]) {
#if defined(__ANDROID__) || defined(SDL_PLATFORM_IOS)
        // Исполняемый файл процесса лежит не с данными (app_process Android,
        // пакет приложения iOS); игра берёт из пути только каталог, а данные
        // лежат в текущем
        if (!getcwd(path, sizeof(path) - 4)) {
            path[0] = 0;
        }
        strcat(path, "/king");
#elif defined(__APPLE__)
        uint32_t size = sizeof(path);
        char raw[PATH_MAX];
        if (_NSGetExecutablePath(raw, &size) != 0 || !realpath(raw, path)) {
            path[0] = 0;
        }
#else
        const ssize_t length          = readlink("/proc/self/exe", path, sizeof(path) - 1);
        path[length > 0 ? length : 0] = 0;
#endif
    }
    return path;
}

uint32 ProcessId() {
    return static_cast<uint32>(getpid());
}

uint32 LastSystemError() {
    return static_cast<uint32>(errno);
}

// Второй экземпляр и на Windows не блокируется: именованный объект не нужен
void AnnounceRunningInstance(const char*) {}

void DebugOutput(const char* text) {
#ifdef __ANDROID__
    __android_log_write(ANDROID_LOG_INFO, "king", text);
#else
    fputs(text, stderr);
#endif
}

namespace {

void (*sCrashHandler)(const char* what) = nullptr;

void CrashSignal(int sig) {
    char what[32];
    snprintf(what, sizeof(what), "signal %d", sig);
    sCrashHandler(what);
    std::signal(sig, SIG_DFL);
    std::raise(sig);
}

} // namespace

void SetCrashHandler(void (*handler)(const char* what)) {
    sCrashHandler = handler;
    for (const int sig : {SIGSEGV, SIGBUS, SIGILL, SIGFPE, SIGABRT}) {
        std::signal(sig, CrashSignal);
    }
}

void CurrentDirectory(char* out, uint32 size) {
    if (size == 0) {
        return;
    }
    if (!getcwd(out, size)) {
        out[0] = 0;
    }
}

LocalTime GetLocalTime() {
    timeval now;
    gettimeofday(&now, nullptr);
    const time_t seconds = now.tv_sec;
    tm local;
    localtime_r(&seconds, &local);
    LocalTime result;
    result.year         = static_cast<uint16>(local.tm_year + 1900);
    result.month        = static_cast<uint16>(local.tm_mon + 1);
    result.day          = static_cast<uint16>(local.tm_mday);
    result.hour         = static_cast<uint16>(local.tm_hour);
    result.minute       = static_cast<uint16>(local.tm_min);
    result.second       = static_cast<uint16>(local.tm_sec);
    result.milliseconds = static_cast<uint16>(now.tv_usec / 1000);
    return result;
}

uint32 CurrentThreadId() {
#ifdef __APPLE__
    uint64_t id = 0;
    pthread_threadid_np(nullptr, &id);
    return static_cast<uint32>(id);
#else
    return static_cast<uint32>(syscall(SYS_gettid));
#endif
}

// Обычный приоритет - середина диапазона политики, повышенный - выше неё
// на четверть диапазона (у SCHED_OTHER в Linux диапазон пуст)
bool SetThreadPriority(std::thread& thread, ThreadPriority priority) {
    const pthread_t handle = thread.native_handle();
    int policy             = 0;
    sched_param param {};
    int error = pthread_getschedparam(handle, &policy, &param);
    if (error == 0) {
        const int low        = sched_get_priority_min(policy);
        const int high       = sched_get_priority_max(policy);
        const int normal     = (low + high) / 2;
        param.sched_priority = priority == ThreadPriority::High ? high : (priority == ThreadPriority::AboveNormal ? normal + (high - normal) / 2 : normal);
        error                = pthread_setschedparam(handle, policy, &param);
    }
    errno = error;
    return error == 0;
}

#ifdef __APPLE__

// Приоритет потока в macOS задаётся классом обслуживания
bool SetCurrentThreadPriority(ThreadPriority priority) {
    qos_class_t qos = QOS_CLASS_DEFAULT;
    if (priority == ThreadPriority::AboveNormal) {
        qos = QOS_CLASS_USER_INITIATED;
    } else if (priority == ThreadPriority::High) {
        qos = QOS_CLASS_USER_INTERACTIVE;
    }
    const int error = pthread_set_qos_class_self_np(qos, 0);
    errno           = error;
    return error == 0;
}

void SetCurrentThreadName(const char* name) {
    pthread_setname_np(name);
}

#else

// В Linux и Android nice относится к потоку; значения - THREAD_PRIORITY_DISPLAY
// и THREAD_PRIORITY_URGENT_DISPLAY Android
bool SetCurrentThreadPriority(ThreadPriority priority) {
    int nice = 0;
    if (priority == ThreadPriority::AboveNormal) {
        nice = -4;
    } else if (priority == ThreadPriority::High) {
        nice = -8;
    }
    return setpriority(PRIO_PROCESS, static_cast<id_t>(syscall(SYS_gettid)), nice) == 0;
}

void SetCurrentThreadName(const char* name) {
    char shortName[16];
    snprintf(shortName, sizeof(shortName), "%s", name);
    pthread_setname_np(pthread_self(), shortName);
}

#endif

} // namespace platform

#endif
