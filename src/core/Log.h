#pragma once
#include "core/common.h"

[[noreturn]] void LogError(const char* a1, const char* a2 = nullptr);
[[noreturn]] void ExitGameWithDebug(const char* info);
// 0x5D2B10 - предупреждение в debug-лог; value - число к сообщению, например тик кадра
void WriteDebugWarning(const char* msg, int value);
// 0x4E26AC - фатальная ошибка: заголовок со временем и штампом исходников в
// warn.log, дамп состояний машин, затем LogError (выход из игры)
[[noreturn]] void WriteLogError(const char* str);
// 0x4E25F6 - дописать строку в warn.log (открыть/записать/закрыть); строка
// длиннее 10000 заменяется пометкой и первыми 50 байтами
int WriteLogString(const char* str);
// Пороги severity PrintAimsLog
enum : int32 {
    kAimsSeverityError   = 1,   // не выше - LogError
    kAimsSeverityWarning = 200, // не ниже - WriteDebugWarning; между ними - выход из игры
};
// 0x401010 - ассерт-лог aims-подсистемы: строка в aimsg.log, затем по severity (kAimsSeverity*):
// WriteDebugWarning, ExitGameWithDebug либо LogError. Возврат не используется
int PrintAimsLog(int code, int severity, const char* file, const char* id, int line, const char* msg, const char* msg2, const char* text);
// Фатальный ассерт aims: PrintAimsLog с severity < 200, игра завершается
[[noreturn]] void AimsFatal(int code, int severity, const char* file, const char* id, int line, const char* msg, const char* msg2, const char* text);

// 0x4E9D84 - открыть warn-лог ("warn.log", append) и взвести флаг
void OpenWarnLog();
// 0x4E9DC7 - взвести флаг debug-логов
void EnableDebugLogs();
// 0x4E9E30 - закрыть warn-лог. Возврат - результат fclose, без открытого файла 0
int CloseWarnLogFile();
// 0x4E9DD6 - закрыть все 10 debug-логов. Возврат - их число (10)
int CloseDebugLogFiles();
// 0x4E9E60 - сбросить буфер warn-лога на диск. Гейт - те же gWarnLogFlag/gWarnLogFile, что
// у WriteWarnLog. Зовёт хвост Viewer::OnCamera
void FlushWarnLog();
// 0x4E4508 - строка локального времени "DD-Mon-YYYY HH:MM:SS" в dest. Возврат - длина
int GetTime(char* dest);
// 0x4EA31E - записать строку в warn-лог форматом "\n%s"; при взведённом gWarnLogPerWrite лог
// открывается перед записью и закрывается после
void WriteWarnLog(const char* str);
// 0x4EA36B - то же самое, но форматом "%s" (без ведущего перевода строки).
void WriteWarnLogRaw(const char* str);
typedef int (*LogCallback)(const char* str);
// 0x6F4BCC - приёмник WriteLogLine
extern LogCallback gLogFunc;
// 0x576CE0 - строка в лог через колбэк gLogFunc, если установлен.
void WriteLogLine(const char* str);

// Отладочный лог: пишет в OutputDebugString и king_debug.log рядом с игрой
void DebugLog(const char* fmt, ...);
// То же, но одинаковая строка пишется один раз за запуск
void DebugLogOnce(const char* fmt, ...);
// Записать падение или фатальную ошибку в king_debug.log и сбросить его на диск
void LogCrash(const char* what);
// Сбросить накопленное в king_debug.log на диск
void FlushDebugLog();

// 0x60AA40 - ассерт-репортер: code == 0 - ничего, иначе
// "Error = <имя HRESULT>" и отформатированный текст уходят в KingLogPrintf(kKingLogError)
typedef void (*KingReportErrorFn)(int32 code, const char* fmt, ...);
void KingReportError(int32 code, const char* fmt, ...);

// Уровни KingLogPrintf
enum : int32 {
    kKingLogError   = 2, // LogError
    kKingLogWarning = 4, // WriteDebugWarning (как и любой уровень, кроме kKingLogError)
};
// 0x60A9D0 - нижний логгер: форматирует в буфер 256 байт, при kKingLogError отдаёт в LogError,
// иначе в WriteDebugWarning. Вызыватели передают сюда готовую строку в роли format-строки:
// безвредно, пока в подставляемых именах модулей нет '%'
typedef void (*KingLogPrintfFn)(int32 level, const char* fmt, ...);
void KingLogPrintf(int32 level, const char* fmt, ...);
