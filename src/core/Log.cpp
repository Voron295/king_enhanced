#include "Log.h"

#include "GameApp.h"
#include "core/CrashReport.h"
#include "core/JobPool.h"
#include "game/tasks/viewer/Viewer.h" // DumpVehicleStatesLog
#include "io/FilePath.h"
#include "io/GameFile.h"
#include "platform/Platform.h"
#include "ui/Locale.h" // GetLocaleString

#include <chrono>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_set>

// 0x71FC40 - буфер сообщения фатальной ошибки; длинный текст обрезается
static char gDebugBuf[0x400] = {};

// 0x720088 - FILE* отладочного файла предупреждений
static FILE* gDebugFile = nullptr;

// 0x5D2DE0 - фатальная ошибка: локализованный заголовок (строка 0) и две части сообщения, дальше
// выход через ExitGameWithDebug. Пустой второй аргумент печатается как "(null)"
void LogError(const char* a1, const char* a2) {
    snprintf(gDebugBuf, sizeof(gDebugBuf), "\n%s\n(%s%s)\n", GetLocaleString(kStrInternalError), a1 ? a1 : "(null)", a2 ? a2 : "(null)");
    ExitGameWithDebug(gDebugBuf);
}

// 0x720048 / 0x71F840 - строка времени и итоговое сообщение фатального выхода.
static char gExitTimeText[0x40] = {};
static char gExitMessage[0x400] = {};

// 0x5D2E60 - сообщение "версия (время) info" в warn-файл, звено цепочки аварийной очистки,
// затем _exit(0)
void ExitGameWithDebug(const char* info) {
    const std::string text       = FilePath::GameToUtf8(info);
    const bool first             = crash_report::Capture(text.c_str());
    const platform::LocalTime st = platform::GetLocalTime();
    sprintf(gExitTimeText, "%02d-%02d-%02d %02d:%02d", st.day, st.month, st.year % 100, st.hour, st.minute);
    snprintf(gExitMessage, sizeof(gExitMessage), "\n\n\t %s (%s) %s", gGameVersion, gExitTimeText, info);
    WriteDebugWarning(gExitMessage, 0);
    LogCrash(text.c_str());
    // Очистка сносит то, что читают задания. Изнутри задания дождаться остальных нельзя:
    // процесс завершается без очистки. Повторная ошибка случилась во время очистки
    if (first && !JobPool::IsInJob()) {
        gJobs.Stop();
        gExitCleanupCallback();
    }
    FlushDebugLog();
    crash_report::Show();
    std::_Exit(0);
}

// 0x5D2B10 - предупреждение в отладочный файл: открыть на дозапись, одна строка, закрыть.
// Файл называется "w": имя совпадает с гейтом входа, и гейт всегда истинен
void WriteDebugWarning(const char* msg, int value) {
    gDebugFile = FilePath::OpenFile("w", "a");
    if (!gDebugFile) {
        return;
    }
    fprintf(gDebugFile, "warning : %s %x\n", msg, value);
    fclose(gDebugFile);
}

// 0x4E25F6. Возврат - результат fclose (подходит под gLogFunc).
int WriteLogString(const char* str) {
    FILE* const file = FilePath::OpenFile("warn.log", "a");
    if (!file) {
        return EOF;
    }
    const int32 len = static_cast<int32>(strlen(str));
    if (len < 0 || len > 10000) {
        char note[0x68];
        sprintf(note, "\nerrlog string parameter has inconvinient size-%d(%x), but its first 50 butes are\n", len, len);
        fwrite(note, static_cast<uint32>(strlen(note)), 1, file);
        fwrite(str, 50, 1, file);
    } else {
        fwrite(str, static_cast<uint32>(strlen(str)), 1, file);
    }
    return fclose(file);
}

// 0x696E7C - строка времени заголовка; 0x696D40 - текущий буфер сообщения
// (свой 0x100 байт по 0x696D44 либо куча при длинном тексте).
static char gLogErrorTime[100]     = {};
static char* gLogErrorText         = nullptr;
static char gLogErrorStatic[0x100] = {};
// 0x672D10 - указатель на строку "\nVAS's_sources_last_save=DDMMYYYY-HHMMSS";
// 0x697480 - её значение после '=' (15 символов + NUL).
static const char* gSourcesStamp  = "\nVAS's_sources_last_save=14082001-164421                                            .\n"; // 0x672D10
static char gSourcesStampDate[72] = {};

// 0x4E26AC
void WriteLogError(const char* str) {
    GetTime(gLogErrorTime);
    const int32 size = static_cast<int32>(strlen(gLogErrorTime)) + static_cast<int32>(strlen(str)) + 0xA1;
    if (size > 0xFF) {
        gLogErrorText = new char[size];
    } else {
        gLogErrorText = gLogErrorStatic;
    }
    int32 i = 0;
    while (i < 50 && gSourcesStamp[i] != '=') {
        ++i;
    }
    strncpy(gSourcesStampDate, gSourcesStamp + i + 1, 15);
    gSourcesStampDate[15] = '\0';
    sprintf(gLogErrorText, "\n\nFATAL dynamic error on %s (of %s)\n%s\n", gLogErrorTime, gSourcesStampDate, str);
    WriteLogString(gLogErrorText);
    DumpVehicleStatesLog();
    if (size > 0xFF) {
        strncpy(gLogErrorStatic, gLogErrorText, 0xFF);
        gLogErrorStatic[0xFF] = '\0';
        delete[] gLogErrorText; // указатель остаётся висячим
    }
    LogError("\nFATAL dynamic error.\n", str);
}

// 0x68A848 - severity последнего ассерта aims.
static int32 gAimsLastSeverity = 0;

// 0x4010C0 - текст ассерта в свежем буфере кучи
static char* FormatAimsMessage(int code, int severity, const char* file, const char* id, int line, const char* msg, const char* msg2, const char* text) {
    int32 size = 0x400;
    if (msg) {
        size += static_cast<int32>(strlen(msg));
    }
    if (msg2) {
        size += static_cast<int32>(strlen(msg2));
    }
    if (text) {
        size += static_cast<int32>(strlen(text));
    }
    char* const buffer           = new char[size];
    const platform::LocalTime st = platform::GetLocalTime();
    char timeText[0x80];
    sprintf(timeText, "%d-%d-%d %d:%d:%d", st.year, st.month, st.day, st.hour, st.minute, st.second);
    const uint32 lastError = platform::LastSystemError();
    sprintf(buffer, "[%d %d] %s %s\n%s:%d/%d/%X\n%s %s %s", severity, code, timeText, id, file, line, code, lastError, msg, msg2, text);
    return buffer;
}

// 0x401010
int PrintAimsLog(int code, int severity, const char* file, const char* id, int line, const char* msg, const char* msg2, const char* text) {
    gAimsLastSeverity  = severity;
    char* const buffer = FormatAimsMessage(code, severity, file, id, line, msg, msg2, text);
    // Файл может не открыться (только чтение, занят): сообщение всё равно уходит дальше
    if (FILE* const log = FilePath::OpenFile("aimsg.log", "at")) {
        fputs(buffer, log);
        fputs("\n", log);
        fclose(log);
    }
    if (severity >= kAimsSeverityWarning) {
        WriteDebugWarning(buffer, 0);
    } else if (severity > kAimsSeverityError) {
        ExitGameWithDebug(buffer);
    } else {
        LogError(buffer, nullptr);
    }
    delete[] buffer;
    return 0;
}

void AimsFatal(int code, int severity, const char* file, const char* id, int line, const char* msg, const char* msg2, const char* text) {
    PrintAimsLog(code, severity, file, id, line, msg, msg2, text);
    FlushDebugLog();
    std::abort();
}

// Глобалы warn/debug-логов игры
static FILE* gWarnLogFile       = nullptr; // 0x6975C8 - warnLogFile
static int gWarnLogFlag         = 0;       // флаг warn-лога
static FILE* gDebugLogFiles[10] = {};
static int gDebugLogFlag        = 0;       // флаг debug-логов
static int gWarnLogPerWrite     = 0;       // режим "открыть/записать/закрыть"

// 0x4E9D84 - открыть warn-лог (append), если ещё не открыт.
void OpenWarnLog() {
    gWarnLogFlag = 1;
    if (!gWarnLogFile) {
        gWarnLogFile = FilePath::OpenFile("warn.log", "at");
    }
}

// 0x4E9DC7 - взвести флаг debug-логов (сами файлы открываются лениво писателями).
void EnableDebugLogs() {
    gDebugLogFlag = 1;
}

// 0x4E9E30 - закрыть warn-лог
int CloseWarnLogFile() {
    int result   = 0;
    gWarnLogFlag = 0;
    if (gWarnLogFile) {
        result = fclose(gWarnLogFile);
    }
    gWarnLogFile = nullptr;
    return result;
}

// 0x4E9DD6 - закрыть 10 debug-логов.
int CloseDebugLogFiles() {
    int result    = 0;
    gDebugLogFlag = 0;
    for (int i = 0; i < 10; ++i) {
        if (gDebugLogFiles[i]) {
            fclose(gDebugLogFiles[i]);
        }
        gDebugLogFiles[i] = nullptr;
        result            = i + 1;
    }
    return result;
}

// 0x4E9E60 - сбросить буфер warn-лога на диск
void FlushWarnLog() {
    if (gWarnLogFlag && gWarnLogFile) {
        fflush(gWarnLogFile);
    }
}

// 0x4EA31E - строка в warn-лог форматом "\n%s"
void WriteWarnLog(const char* str) {
    if (gWarnLogPerWrite) {
        OpenWarnLog();
    }
    if (gWarnLogFlag && gWarnLogFile) {
        fprintf(gWarnLogFile, "\n%s", str);
        if (gWarnLogPerWrite) {
            CloseWarnLogFile();
        }
    }
}

// 0x4EA36B - то же без ведущего перевода строки, форматом "%s"
void WriteWarnLogRaw(const char* str) {
    if (gWarnLogPerWrite) {
        OpenWarnLog();
    }
    if (gWarnLogFlag && gWarnLogFile) {
        fprintf(gWarnLogFile, "%s", str);
        if (gWarnLogPerWrite) {
            CloseWarnLogFile();
        }
    }
}

LogCallback gLogFunc = nullptr; // 0x6F4BCC

// 0x576CE0 - строка в лог через колбэк gLogFunc (ставит StartGame при prn_joy = on)
void WriteLogLine(const char* str) {
    if (gLogFunc) {
        gLogFunc(str);
    }
}

// 0x4E4508 - строка локального времени для заголовков логов.
int GetTime(char* dest) {
    const platform::LocalTime st = platform::GetLocalTime();
    char mon[12]; // при month вне 1..12 остаётся неинициализированной
    switch (st.month) {
        case 1:
            strcpy(mon, "Jan");
            break;
        case 2:
            strcpy(mon, "Feb");
            break;
        case 3:
            strcpy(mon, "Mar");
            break;
        case 4:
            strcpy(mon, "Apr");
            break;
        case 5:
            strcpy(mon, "May");
            break;
        case 6:
            strcpy(mon, "Jun");
            break;
        case 7:
            strcpy(mon, "Jul");
            break;
        case 8:
            strcpy(mon, "Aug");
            break;
        case 9:
            strcpy(mon, "Sep");
            break;
        case 10:
            strcpy(mon, "Oct");
            break;
        case 11:
            strcpy(mon, "Nov");
            break;
        case 12:
            strcpy(mon, "Dec");
            break;
        default:
            break;
    }
    return sprintf(dest, "%02d-%s-%02d %02d:%02d:%02d", st.day, mon, st.year, st.hour, st.minute, st.second);
}

namespace {

// king_debug.log открыт всё время работы и сбрасывается на диск не реже раза в
// секунду, раз в кадр, при выходе и при падении
constexpr size_t kDebugLogBufferSize = 64 * 1024;
constexpr auto kDebugLogFlushPeriod  = std::chrono::seconds(1);

std::mutex sDebugLogMutex;
FILE* sDebugLogFile = nullptr;
std::chrono::steady_clock::time_point sDebugLogFlushTime;

// Строка с переводом строки в buf; возврат - длина с переводом строки, -1 при ошибке формата
int FormatDebugLine(char (&buf)[512], const char* fmt, va_list args) {
    int len = vsnprintf(buf, sizeof(buf) - 2, fmt, args);
    if (len < 0) {
        return -1;
    }
    // Длинное сообщение обрезано: vsnprintf возвращает полную длину
    if (len > static_cast<int>(sizeof(buf)) - 3) {
        len = static_cast<int>(sizeof(buf)) - 3;
    }
    buf[len]     = '\n';
    buf[len + 1] = '\0';
    return len + 1;
}

// Вызывается под sDebugLogMutex
void WriteDebugLine(const char* buf, int len) {
    platform::DebugOutput(buf);

    if (!sDebugLogFile) {
        sDebugLogFile = FilePath::OpenFile("king_debug.log", "ab");
        if (!sDebugLogFile) {
            return;
        }
        setvbuf(sDebugLogFile, nullptr, _IOFBF, kDebugLogBufferSize);
        sDebugLogFlushTime = std::chrono::steady_clock::now();
    }
    fwrite(buf, 1, static_cast<size_t>(len), sDebugLogFile);
    // Часы игры не трогаем: в харнессе их чтение из потока рендера попадает в журнал
    const auto now = std::chrono::steady_clock::now();
    if (now - sDebugLogFlushTime >= kDebugLogFlushPeriod) {
        fflush(sDebugLogFile);
        sDebugLogFlushTime = now;
    }
}

} // namespace

// Падение могло случиться в потоке, который держит замок журнала: ждать его нельзя
void LogCrash(const char* what) {
    for (int32 attempt = 0; attempt < 100; ++attempt) {
        if (sDebugLogMutex.try_lock()) {
            if (sDebugLogFile) {
                fprintf(sDebugLogFile, "fatal: %s\n", what);
                fflush(sDebugLogFile);
            }
            sDebugLogMutex.unlock();
            return;
        }
        std::this_thread::yield();
    }
}

void DebugLog(const char* fmt, ...) {
    char buf[512];
    va_list args;
    va_start(args, fmt);
    const int len = FormatDebugLine(buf, fmt, args);
    va_end(args);
    if (len < 0) {
        return;
    }
    // Пишут и главный поток, и поток рендера
    const std::lock_guard<std::mutex> lock(sDebugLogMutex);
    WriteDebugLine(buf, len);
}

void DebugLogOnce(const char* fmt, ...) {
    char buf[512];
    va_list args;
    va_start(args, fmt);
    const int len = FormatDebugLine(buf, fmt, args);
    va_end(args);
    if (len < 0) {
        return;
    }
    static std::unordered_set<std::string> sWritten;
    const std::lock_guard<std::mutex> lock(sDebugLogMutex);
    if (!sWritten.emplace(buf, static_cast<size_t>(len)).second) {
        return;
    }
    WriteDebugLine(buf, len);
}

void FlushDebugLog() {
    const std::lock_guard<std::mutex> lock(sDebugLogMutex);
    if (sDebugLogFile) {
        fflush(sDebugLogFile);
        sDebugLogFlushTime = std::chrono::steady_clock::now();
    }
}
