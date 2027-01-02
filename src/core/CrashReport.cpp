#include "core/CrashReport.h"

#include "core/Log.h"
#include "core/Version.h"
#include "platform/Platform.h"

#include <atomic>
#include <cstdio>

#ifdef KING_TEST_HARNESS
#include "test/harness/HarnessHooks.h"
#endif

namespace crash_report {

namespace {

constexpr const char* kDumpPath  = "king_crash.dmp";
constexpr const char* kIssuesUrl = "https://github.com/Voron295/king_enhanced/issues";

// Куча при падении может быть повреждена: отчёт обходится своими буферами
std::atomic_flag sCaptured;
std::atomic_flag sShown;
char sText[1024]  = {};
bool sDumpWritten = false;

void OnCrash(const char* what) {
    LogCrash(what);
#ifdef _WIN32
    Capture(what);
    Show();
#endif
}

} // namespace

void Install() {
    platform::SetCrashHandler(OnCrash);
}

bool Capture(const char* text) {
    if (sCaptured.test_and_set()) {
        return false;
    }
    std::snprintf(sText, sizeof(sText), "%s", text);
    sDumpWritten = platform::WriteCrashDump(kDumpPath);
    return true;
}

void Show() {
#ifdef KING_TEST_HARNESS
    if (harness::IsActive()) {
        return;
    }
#endif
    if (sShown.test_and_set()) {
        for (;;) {
            platform::SleepMs(1000);
        }
    }
    static char title[64];
    static char message[2048];
    std::snprintf(title, sizeof(title), "%s %s", kProductName, kGameVersion);
    std::snprintf(message,
        sizeof(message),
        "В игре произошла ошибка, и она будет закрыта.\n\n%s\n\nЕсли ошибка повторяется, сообщите о ней и приложите %s из папки игры:\n%s",
        sText,
        sDumpWritten ? "файлы king_crash.dmp и king_debug.log" : "файл king_debug.log",
        kIssuesUrl);
    platform::ShowErrorBox(title, message);
}

} // namespace crash_report
