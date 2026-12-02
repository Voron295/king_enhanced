#pragma once
#include "core/common.h"

struct Enclosure;
class Vector3;

// Журнал звука прогона - файл sound.log в папке прогона, в harness.log не попадает.
// Время - игровое (mTimePassed), секунды. Строки:
//   f <t> - начало кадра, за ней по строке на каждый слот gResSounds с голосом:
//   v <слот> <имя> <файл> <громкость L> <громкость R> <частота, Гц>
//   start <t> <слот> <имя> <файл> <длина образца, с> - новый голос
//   cut <t> <слот> <имя> <файл> <прозвучало, с> <длина образца, с> - голос снят, пока играет
//   note <t> <текст> - строка из кода игры
// Журнал места слушателя - space.log, строка на кадр:
//   s <t> <проба 1/0> pos <x> <y> <z> cover <крыша> h <высота> left <левые> right <правые> wall <стены, м>
//   raw <тоннель>/<полуоткрыто> mix <тоннель>/<полуоткрыто> - проба и сглаженные доли отражений
namespace harness {

// Раз в кадр, до снятия устаревших голосов
void LogSoundFrame();
void LogSoundStart(int32 slot);
void LogSoundCut(int32 slot);
void LogSoundNote(const char* format, ...);
// Раз в кадр игры, после пересчёта долей отражений
void LogSoundSpace(bool sampled, const Vector3& pos, const Enclosure& raw, float tunnel, float open);

} // namespace harness
