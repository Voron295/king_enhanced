#pragma once
#include "core/common.h"

// Таблицы восьми погодных профилей - секции [WEATHER1]..[WEATHER8] файла ".\weather.ini".

// Профилей ровно восемь.
const int32 kWeatherProfileCount = 8;

// Слот внутри профиля = "качество погоды" x "фаза суток", в порядке ключей ini.
enum WeatherSlot {
    kWeatherBadNight  = 0,
    kWeatherBadSrise  = 1,
    kWeatherBadDay    = 2,
    kWeatherBadSset   = 3,
    kWeatherGoodNight = 4,
    kWeatherGoodSrise = 5,
    kWeatherGoodDay   = 6,
    kWeatherGoodSset  = 7,
};
const int32 kWeatherSlotCount = 8;

// У скалярных групп (frpl/fogn/fogf) фаз всего две - ночь и день, поэтому слотов четыре
enum WeatherScalarSlot {
    kWeatherScalarBadNight  = 0,
    kWeatherScalarBadDay    = 1,
    kWeatherScalarGoodNight = 2,
    kWeatherScalarGoodDay   = 3,
};
const int32 kWeatherScalarSlotCount = 4;

// [профиль][слот][RGB]; RGB уже поделён на 255 при загрузке
typedef float WeatherRgbTable[kWeatherProfileCount][kWeatherSlotCount][3];
// [профиль][слот]
typedef float WeatherScalarTable[kWeatherProfileCount][kWeatherScalarSlotCount];

// --- Цветовые группы ---
inline WeatherRgbTable gWeatherFog    = {}; // 0x6FB414
inline WeatherRgbTable gWeatherSunEnv = {}; // 0x701FC0
inline WeatherRgbTable gWeatherSunSky = {}; // 0x6F9CE0
inline WeatherRgbTable gWeatherSunCld = {}; // 0x701CC0
inline WeatherRgbTable gWeatherSkyAmb = {}; // 0x7022C0
inline WeatherRgbTable gWeatherEnvAmb = {}; // 0x6FA470
inline WeatherRgbTable gWeatherMoon   = {}; // 0x6FA170

// --- Скалярные группы ---

// ini "frpl_*", умолчание 1.0 у всех четырёх слотов
inline WeatherScalarTable gWeatherFrpl = {}; // 0x6FD77C
// ini "fogn_*" - ближняя граница тумана (умолчания 20/50/500/800)
inline WeatherScalarTable gWeatherFogNear = {};
// ini "fogf_*" - дальняя граница тумана (умолчания 100/250/800/1300)
inline WeatherScalarTable gWeatherFogFar = {}; // 0x6FC9D8

// Битовая маска разрешённых явлений профиля: 1 - "rain", 2 - "sun" (не "snow"), 4 - "thund".
const int32 kWeatherFlagRain  = 1;
const int32 kWeatherFlagSun   = 2;
const int32 kWeatherFlagThund = 4;
inline int32 gWeatherFlags[8] = {}; // 0x6FCA58

// 0x5A7AD0 - перечитать все восемь профилей из ini. Возврат - число разобранных профилей (8).
int32 LoadWeatherProfiles(const char* fileName);

// Профили оригинала; в deferred поверх них - профили gWeatherDeferred
inline constexpr const char* kWeatherIniFile = ".\\weather.ini";
// Восемь профилей в fileName. Основа записи - сам fileName, а если его нет -
// templateFile; переписываются только значения, которые по смыслу разошлись с
// основой, недостающие ключи дописываются в свою секцию
bool SaveWeatherProfiles(const char* fileName, const char* templateFile);
