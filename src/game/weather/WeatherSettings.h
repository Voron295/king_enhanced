#pragma once
#include "core/config/Section.h"
#include "game/weather/WeatherProfiles.h"

#include <array>

// Цвет слота профиля: R G B, как в weather.ini (0..255)
using WeatherColor = std::array<int32, 3>;

// Восемь цветовых слотов: качество погоды x фаза суток
struct WeatherColorSlots : config::Section<WeatherColorSlots> {
    CONFIG_FIELD(WeatherColor, badNight, {})
    CONFIG_FIELD(WeatherColor, badSunrise, {})
    CONFIG_FIELD(WeatherColor, badDay, {})
    CONFIG_FIELD(WeatherColor, badSunset, {})
    CONFIG_FIELD(WeatherColor, goodNight, {})
    CONFIG_FIELD(WeatherColor, goodSunrise, {})
    CONFIG_FIELD(WeatherColor, goodDay, {})
    CONFIG_FIELD(WeatherColor, goodSunset, {})
};

// Четыре скалярных слота: качество погоды x ночь или день
struct WeatherScalarSlots : config::Section<WeatherScalarSlots> {
    CONFIG_FIELD(float, badNight, {})
    CONFIG_FIELD(float, badDay, {})
    CONFIG_FIELD(float, goodNight, {})
    CONFIG_FIELD(float, goodDay, {})
};

// Профиль [WEATHERn] weather.ini: явления, семь цветовых групп и три скалярных
struct WeatherProfile : config::Section<WeatherProfile> {
    CONFIG_FIELD(bool, rain, true)
    CONFIG_FIELD(bool, sun, true)
    CONFIG_FIELD(bool, thunder, true)
    CONFIG_FIELD(WeatherColorSlots, fog, {})
    CONFIG_FIELD(WeatherColorSlots, sunEnv, {})
    CONFIG_FIELD(WeatherColorSlots, sunSky, {})
    CONFIG_FIELD(WeatherColorSlots, sunCloud, {})
    CONFIG_FIELD(WeatherColorSlots, skyAmbient, {})
    CONFIG_FIELD(WeatherColorSlots, envAmbient, {})
    CONFIG_FIELD(WeatherColorSlots, moon, {})
    // Дальняя плоскость - доля дальней границы тумана
    CONFIG_FIELD(WeatherScalarSlots, farPlane, {})
    CONFIG_FIELD(WeatherScalarSlots, fogNear, {})
    CONFIG_FIELD(WeatherScalarSlots, fogFar, {})
};

// Профили погоды отложенного освещения: файл config/dev/weather.json. Отсчёт - профили
// weather.ini: в файле только отличия от них
struct WeatherSettings : config::Section<WeatherSettings> {
    using Profiles = std::array<WeatherProfile, kWeatherProfileCount>;

    CONFIG_FIELD(Profiles, profiles, {})

    WeatherSettings MakeBaseline() const;
    // Таблицы погоды (gWeather*) в профили и обратно
    void CaptureTables();
    void ApplyToTables() const;
};

inline WeatherSettings gWeatherDeferred;

// Профили weather.ini; таблицы погоды при этом не меняются
const WeatherSettings& GetWeatherIniProfiles();
// Профили файла ini в settings, таблицы погоды не меняются
void ReadWeatherIniProfiles(const char* fileName, WeatherSettings& settings);
