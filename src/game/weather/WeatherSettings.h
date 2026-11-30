#pragma once
#include "core/config/Section.h"
#include "game/weather/WeatherProfiles.h"

#include <array>

// Цвет слота профиля: R G B, как в weather.ini (0..255)
using WeatherColor = std::array<int32, 3>;

// Восемь цветовых слотов: качество погоды x фаза суток
struct WeatherColorSlots : config::Section<WeatherColorSlots> {
    CONFIG_FIELD(WeatherColor, badNight, {}, {.label = "Плохая погода, ночь"})
    CONFIG_FIELD(WeatherColor, badSunrise, {}, {.label = "Плохая погода, восход"})
    CONFIG_FIELD(WeatherColor, badDay, {}, {.label = "Плохая погода, день"})
    CONFIG_FIELD(WeatherColor, badSunset, {}, {.label = "Плохая погода, закат"})
    CONFIG_FIELD(WeatherColor, goodNight, {}, {.label = "Хорошая погода, ночь"})
    CONFIG_FIELD(WeatherColor, goodSunrise, {}, {.label = "Хорошая погода, восход"})
    CONFIG_FIELD(WeatherColor, goodDay, {}, {.label = "Хорошая погода, день"})
    CONFIG_FIELD(WeatherColor, goodSunset, {}, {.label = "Хорошая погода, закат"})
};

// Четыре скалярных слота: качество погоды x ночь или день
struct WeatherScalarSlots : config::Section<WeatherScalarSlots> {
    CONFIG_FIELD(float, badNight, {}, {.label = "Плохая погода, ночь"})
    CONFIG_FIELD(float, badDay, {}, {.label = "Плохая погода, день"})
    CONFIG_FIELD(float, goodNight, {}, {.label = "Хорошая погода, ночь"})
    CONFIG_FIELD(float, goodDay, {}, {.label = "Хорошая погода, день"})
};

// Профиль [WEATHERn] weather.ini: явления, семь цветовых групп и три скалярных
struct WeatherProfile : config::Section<WeatherProfile> {
    CONFIG_FIELD(bool, rain, true, {.label = "Дождь"})
    CONFIG_FIELD(bool, sun, true, {.label = "Солнце на небе"})
    CONFIG_FIELD(bool, thunder, true, {.label = "Гроза"})
    CONFIG_FIELD(WeatherColorSlots, fog, {}, {.label = "Туман"})
    CONFIG_FIELD(WeatherColorSlots, sunEnv, {}, {.label = "Свет солнца"})
    CONFIG_FIELD(WeatherColorSlots, sunSky, {}, {.label = "Лампа неба"})
    CONFIG_FIELD(WeatherColorSlots, sunCloud, {}, {.label = "Лампа облаков"})
    CONFIG_FIELD(WeatherColorSlots, skyAmbient, {}, {.label = "Эмбиент неба"})
    CONFIG_FIELD(WeatherColorSlots, envAmbient, {}, {.label = "Эмбиент сцены"})
    CONFIG_FIELD(WeatherColorSlots, moon, {}, {.label = "Луна"})
    CONFIG_FIELD(WeatherScalarSlots, farPlane, {}, {.label = "Дальняя плоскость", .tooltip = "Доля дальней границы тумана"})
    CONFIG_FIELD(WeatherScalarSlots, fogNear, {}, {.label = "Ближняя граница тумана"})
    CONFIG_FIELD(WeatherScalarSlots, fogFar, {}, {.label = "Дальняя граница тумана"})
};

// Профили погоды отложенного освещения: файл config/dev/weather.json. Отсчёт - профили
// weather.ini: в файле только отличия от них
struct WeatherSettings : config::Section<WeatherSettings> {
    using Profiles = std::array<WeatherProfile, kWeatherProfileCount>;

    CONFIG_FIELD(Profiles, profiles, {}, {.label = "Профили"})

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
