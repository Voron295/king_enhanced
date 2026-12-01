#pragma once
#include "core/common.h"
#include "platform/Platform.h"

#include <string>

// Точки вызова тестового харнесса из кода игры (сборка с KING_TEST_HARNESS).
// Прогон идёт, только если заданы переменные окружения KING_HARNESS_SCRIPT и
// KING_HARNESS_OUT; без них каждая точка ничего не меняет
namespace harness {

bool IsActive();

// Часы прогона: время идёт только от кадра к кадру
uint64 PerfCounter();
uint64 PerfFrequency();
uint32 CoarseTicksMs();
platform::ClockTrack SetClockTrack(platform::ClockTrack track);
platform::ClockTrack CurrentClockTrack();

// Кадр собран и сейчас уйдёт в окно
void OnPresent();

// Перед проходом расчёта: tick - номер прохода планировщика, fixed - проход
// фиксированного шага. false - проход откладывается до следующего кадра (сценарию
// пора подать ввод); без фиксированного шага ответ не читается
bool OnSimPass(uint32 tick, bool fixed);
// Кадр игры с фиксированным шагом (с проходами или без)
void OnFixedStepFrame();
// Кадр с фиксированным шагом нарисован: alpha - доля шага, на которую мир отстаёт от последнего прохода
void OnDrawnFrame(double alpha);

// Слой imgui рисуется в кадр игры до снимка, а не в окно (KING_HARNESS_UI)
bool DrawsUiInFrame();

// Первое за кадр открытие цели сцены очищает цвет значением rgba
void OnFreshTargetClear(float* rgba);

// Очистка цвета игрой; kind - путь очистки для журнала
void OnColorClear(const char* kind, int32 left, int32 top, int32 right, int32 bottom, uint32 color);

// Перенос курсора игрой (координаты окна SDL). true - событие движения положил
// харнесс, настоящий курсор не трогается
bool OnWarpMouse(float x, float y);

// Путь ini: truck.ini прогона берётся из KING_HARNESS_INI, папка игры не меняется
const char* MapConfigFile(const char* fileName);
// Каталог настроек JSON: в прогоне - KING_HARNESS_CONFIG, без него - папка прогона
// (KING_HARNESS_OUT)/config, папка игры не меняется
std::string MapConfigDirectory(const char* directory);

// Файл без каталога, который игра пишет в рабочий каталог (журналы): в прогоне - в
// папке прогона, чтобы одновременные прогоны не делили каталог игры
std::string MapOutputFile(const char* fileName);

// Имя записи для воспроизведения вместо выбранной в меню
const char* OverrideReplayName(const char* name);

} // namespace harness
