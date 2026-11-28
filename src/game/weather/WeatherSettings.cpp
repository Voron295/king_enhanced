#include "game/weather/WeatherSettings.h"

#include <cmath>
#include <cstring>
#include <iterator>

namespace {

// Ближайший double к 1/255, как у загрузчика weather.ini
const double kInv255 = 0.0039215686274509804;

struct ColorGroup {
    WeatherRgbTable* mTable;
    WeatherColorSlots WeatherProfile::*mSlots;
};

const ColorGroup kColorGroups[] = {
    {&gWeatherFog, &WeatherProfile::fog},
    {&gWeatherSunEnv, &WeatherProfile::sunEnv},
    {&gWeatherSunSky, &WeatherProfile::sunSky},
    {&gWeatherSunCld, &WeatherProfile::sunCloud},
    {&gWeatherSkyAmb, &WeatherProfile::skyAmbient},
    {&gWeatherEnvAmb, &WeatherProfile::envAmbient},
    {&gWeatherMoon, &WeatherProfile::moon},
};

struct ScalarGroup {
    WeatherScalarTable* mTable;
    WeatherScalarSlots WeatherProfile::*mSlots;
};

const ScalarGroup kScalarGroups[] = {
    {&gWeatherFrpl, &WeatherProfile::farPlane},
    {&gWeatherFogNear, &WeatherProfile::fogNear},
    {&gWeatherFogFar, &WeatherProfile::fogFar},
};

// Слоты по порядку WeatherSlot и WeatherScalarSlot
WeatherColor* ColorSlot(WeatherColorSlots& slots, int32 slot) {
    WeatherColor* const all[kWeatherSlotCount] = {&slots.badNight, &slots.badSunrise, &slots.badDay, &slots.badSunset, &slots.goodNight, &slots.goodSunrise, &slots.goodDay, &slots.goodSunset};
    return all[slot];
}

float* ScalarSlot(WeatherScalarSlots& slots, int32 slot) {
    float* const all[kWeatherScalarSlotCount] = {&slots.badNight, &slots.badDay, &slots.goodNight, &slots.goodDay};
    return all[slot];
}

// Копия всех таблиц погоды: чтение ini не должно их трогать
struct TableSnapshot {
    WeatherRgbTable mColors[std::size(kColorGroups)];
    WeatherScalarTable mScalars[std::size(kScalarGroups)];
    int32 mFlags[kWeatherProfileCount];

    void Take() {
        for (size_t i = 0; i < std::size(kColorGroups); ++i) {
            memcpy(mColors[i], *kColorGroups[i].mTable, sizeof(WeatherRgbTable));
        }
        for (size_t i = 0; i < std::size(kScalarGroups); ++i) {
            memcpy(mScalars[i], *kScalarGroups[i].mTable, sizeof(WeatherScalarTable));
        }
        memcpy(mFlags, gWeatherFlags, sizeof(mFlags));
    }

    void Restore() const {
        for (size_t i = 0; i < std::size(kColorGroups); ++i) {
            memcpy(*kColorGroups[i].mTable, mColors[i], sizeof(WeatherRgbTable));
        }
        for (size_t i = 0; i < std::size(kScalarGroups); ++i) {
            memcpy(*kScalarGroups[i].mTable, mScalars[i], sizeof(WeatherScalarTable));
        }
        memcpy(gWeatherFlags, mFlags, sizeof(mFlags));
    }
};

} // namespace

void WeatherSettings::CaptureTables() {
    for (int32 p = 0; p < kWeatherProfileCount; ++p) {
        WeatherProfile& profile = profiles[static_cast<size_t>(p)];
        for (const ColorGroup& group : kColorGroups) {
            for (int32 slot = 0; slot < kWeatherSlotCount; ++slot) {
                const float* const color = (*group.mTable)[p][slot];
                WeatherColor& out        = *ColorSlot(profile.*group.mSlots, slot);
                for (int32 c = 0; c < 3; ++c) {
                    out[static_cast<size_t>(c)] = static_cast<int32>(std::lround(static_cast<double>(color[c]) * 255.0));
                }
            }
        }
        for (const ScalarGroup& group : kScalarGroups) {
            for (int32 slot = 0; slot < kWeatherScalarSlotCount; ++slot) {
                *ScalarSlot(profile.*group.mSlots, slot) = (*group.mTable)[p][slot];
            }
        }
        profile.rain    = (gWeatherFlags[p] & kWeatherFlagRain) != 0;
        profile.sun     = (gWeatherFlags[p] & kWeatherFlagSun) != 0;
        profile.thunder = (gWeatherFlags[p] & kWeatherFlagThund) != 0;
    }
}

void WeatherSettings::ApplyToTables() const {
    for (int32 p = 0; p < kWeatherProfileCount; ++p) {
        WeatherProfile profile = profiles[static_cast<size_t>(p)];
        for (const ColorGroup& group : kColorGroups) {
            for (int32 slot = 0; slot < kWeatherSlotCount; ++slot) {
                const WeatherColor& color = *ColorSlot(profile.*group.mSlots, slot);
                float* const out          = (*group.mTable)[p][slot];
                for (int32 c = 0; c < 3; ++c) {
                    out[c] = static_cast<float>(static_cast<double>(color[static_cast<size_t>(c)]) * kInv255);
                }
            }
        }
        for (const ScalarGroup& group : kScalarGroups) {
            for (int32 slot = 0; slot < kWeatherScalarSlotCount; ++slot) {
                (*group.mTable)[p][slot] = *ScalarSlot(profile.*group.mSlots, slot);
            }
        }
        gWeatherFlags[p] = (profile.rain ? kWeatherFlagRain : 0) | (profile.sun ? kWeatherFlagSun : 0) | (profile.thunder ? kWeatherFlagThund : 0);
    }
}

void ReadWeatherIniProfiles(const char* fileName, WeatherSettings& settings) {
    TableSnapshot snapshot;
    snapshot.Take();
    LoadWeatherProfiles(fileName);
    settings.CaptureTables();
    snapshot.Restore();
}

const WeatherSettings& GetWeatherIniProfiles() {
    static const WeatherSettings sProfiles = [] {
        WeatherSettings profiles;
        ReadWeatherIniProfiles(kWeatherIniFile, profiles);
        return profiles;
    }();
    return sProfiles;
}

WeatherSettings WeatherSettings::MakeBaseline() const {
    return GetWeatherIniProfiles();
}
