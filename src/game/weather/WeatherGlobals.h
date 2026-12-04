#pragma once
#include "game/weather/TaskWeatherAndTime.h"
#include "math/EngineAxes.h"
#include "math/Vector3.h"

#include <cmath>
#include <stddef.h>

class GameModule;
class Material;

// Общие глобалы погодного кластера (дождь и снег).

// 0x7025D8 - задача погоды и времени суток
inline TaskWeatherAndTime* gWeatherTask = nullptr;

// 0x6F33CC - второй глобал с указателем на задачу погоды; гейт пыли читает его, а Update
// частицы - gWeatherTask. Что это всегда один объект, не установлено.
inline TaskWeatherAndTime* gTaskWeather = nullptr;

// 0x7025DC - гасит TheGame::OnModuleLoaded, увеличивающего кода нет; читает
// TaskWeatherAndTime (гейт < 30)
inline int32 gDword7025DC = 0;

// --- Стартовые параметры времени суток и погоды (ini-группа "EFFECTS") ---
// Пишет их TheGame::PreLoadGame и LoadSavedGameState, читает SpawnWeatherAndSceneTasks:
// четвёрку {timeStart, weatherStart, timeRate, weatherRate} она отдаёт в SetTimeAndWeather, а
// gWeatherTarget кладёт в gTaskWeather->mWeatherTarget. Пары timestart/timetemp и wstart/wtemp -
// "старт" и "темп" (скорость хода).
inline double gTimeStart = 0.0; // 0x6F3308
// ini EFFECTS/wstart читается сюда и тут же затирается вычислением gWeatherTarget * 0.25
inline double gWeatherStart = 0.0; // 0x6F3310
// = ползунок погоды меню * 0.01
inline double gWeatherTarget = 0.0; // 0x6F3318
// ini EFFECTS/timetemp читается сюда и тут же затирается вычислением daySize * 0.01 * 0.5 + 0.02
inline double gTimeRate = 0.01; // 0x6F3320
// ini EFFECTS/wtemp - не затирается
inline double gWeatherRate = 0.01; // 0x6F3328

// Флаги "камера в высотном коридоре осадков": их взводят обработчики TaskSnow и TaskRain, а читает кластер
// TaskDrops. Коридоры разные: у снега 470..580, у дождя 0..475
inline int32 gSnowAltitudeOk = 1; // 0x6716FC
inline int32 gRainAltitudeOk = 1; // 0x6716F8

// 0x4CCBD0 - яркость дневного освещения для покраски, одинарной точности.
inline float GetDaylightBrightness() {
    return gWeatherTask->mDayBrightness * 0.75f;
}
