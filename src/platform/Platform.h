#pragma once

#include "core/IntTypes.h"

#include <thread>
#include <vector>

// Точка входа игры. main зовёт её после PrepareProcess; commandLine -
// аргументы без имени exe через пробел. Возврат - код выхода процесса.
int GameMain(const char* commandLine);

namespace platform {

// --- процесс ---

// Настройки процесса до создания первого окна
void PrepareProcess();
// Каталог данных игры становится текущим; зовётся до чтения truck.ini
// конструктором gGameApp
void EnterDataDirectory();
// Полный путь исполняемого файла
const char* ExecutablePath();
uint32 ProcessId();
// Код последней ошибки ОС (GetLastError / errno)
uint32 LastSystemError();
// Модальное окно с текстом и кнопкой OK, без владельца. На Windows - из любого потока,
// на остальных - только из главного, из других не показывается
void ShowErrorBox(const char* title, const char* text);
// Именованный объект "игра запущена" до конца процесса; второй экземпляр не
// блокируется
void AnnounceRunningInstance(const char* name);
// Строка в отладочный вывод (отладчик / stderr)
void DebugOutput(const char* text);
// handler зовётся один раз при падении процесса (необработанное исключение, abort) с описанием
// места, дальше падение идёт обычным путём. На Windows - в своём потоке, поэтому может
// показывать окна; на остальных - в обработчике сигнала
void SetCrashHandler(void (*handler)(const char* what));
// Минидамп процесса: упавший поток, а вне падения - текущий. false - не записан или ОС
// этого не умеет
bool WriteCrashDump(const char* path);
// Текущий каталог процесса в out (с нулём); не влез или ошибка - пустая строка
void CurrentDirectory(char* out, uint32 size);

struct LocalTime {
    uint16 year;
    uint16 month;
    uint16 day;
    uint16 hour;
    uint16 minute;
    uint16 second;
    uint16 milliseconds;
};
LocalTime GetLocalTime();

// --- время ---

// Монотонный счётчик высокого разрешения и его частота в тиках за секунду
uint64 PerfCounter();
uint64 PerfFrequency();
// Миллисекунды с шагом 1 мс и произвольным началом отсчёта, переполняются
// через 49.7 суток; на них держатся бюджеты ROAM воды и террейна
uint32 CoarseTicksMs();
void SleepMs(uint32 ms);

// Дорожка, по которой текущий поток читает часы. В игре дорожки показывают
// одно время; в тестовом харнессе чтения дорожки рендера не сдвигают время логики
enum class ClockTrack : uint8 {
    Logic,
    Render,
};
inline constexpr uint32 kClockTrackCount = 2;
// Возврат - прежняя дорожка
ClockTrack SetClockTrack(ClockTrack track);
ClockTrack CurrentClockTrack();

// --- потоки ---

uint32 CurrentThreadId();

enum class ThreadPriority : uint8 {
    Normal,
    AboveNormal,
    // Поток, от которого зависит вывод кадра
    High,
};
// Приоритет чужого потока; false - ОС отказала (код в LastSystemError)
bool SetThreadPriority(std::thread& thread, ThreadPriority priority);
// Приоритет текущего потока; false - ОС отказала (код в LastSystemError)
bool SetCurrentThreadPriority(ThreadPriority priority);
// Имя текущего потока для отладчика и профилировщика; в Linux и Android
// обрезается до 15 байт
void SetCurrentThreadName(const char* name);

// --- изображения ---

// Картинка BGRX (байт X не пишется) в файл PNG в памяти; false - не закодировалась
bool EncodePngBgrx(const void* pixels, uint32 width, uint32 height, uint32 pitch, std::vector<uint8>& out);
// PNG в памяти в RGBA8, строки сверху вниз без пропусков; false - не разобран
bool DecodePng(const void* data, size_t size, std::vector<uint8>& pixels, uint32& width, uint32& height);

// --- динамические библиотеки ---

// nullptr - библиотека не загрузилась
void* LoadDynamicLibrary(const char* name);
void* FindLibrarySymbol(void* library, const char* name);
void FreeDynamicLibrary(void* library);

} // namespace platform
