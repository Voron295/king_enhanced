#pragma once
#include "core/common.h"

// Журнал звука прогона - файл sound.log в папке прогона, в harness.log не попадает.
// Время - игровое (mTimePassed), секунды. Строки:
//   f <t> - начало кадра, за ней по строке на каждый слот gResSounds с голосом:
//   v <слот> <имя> <файл> <громкость L> <громкость R> <частота, Гц>
//   start <t> <слот> <имя> <файл> <длина образца, с> - новый голос
//   cut <t> <слот> <имя> <файл> <прозвучало, с> <длина образца, с> - голос снят, пока играет
//   note <t> <текст> - строка из кода игры
namespace harness {

// Раз в кадр, до снятия устаревших голосов
void LogSoundFrame();
void LogSoundStart(int32 slot);
void LogSoundCut(int32 slot);
void LogSoundNote(const char* format, ...);

} // namespace harness
