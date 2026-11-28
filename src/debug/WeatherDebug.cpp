#include "core/config/Registry.h"
#include "debug/DebugPanel.h"
#include "game/weather/TaskWeatherAndTime.h"
#include "game/weather/WeatherGlobals.h"
#include "game/weather/WeatherProfiles.h"
#include "game/weather/WeatherSettings.h"
#include "graphics/frame/FrameRenderer.h"
#include "third_party/imgui/imgui.h"

#include <cfloat>
#include <cmath>
#include <cstdio>
#include <string>

namespace {

// Полный круг цикла погоды - литерал автора
const double kWeatherTurn = 6.2831852;
// Цвета профиля хранятся как в загрузчике: целое * (ближайший double к 1/255)
const double kInv255 = 0.0039215686274509804;

struct ColorGroup {
    const char* mTitle;
    WeatherRgbTable* mTable;
    // Лампа солнца берёт узкое окно ключей по высоте солнца
    bool mNarrow;
    // Туман смешивает погоду по удвоенной доле плохой погоды
    bool mFog;
};

const ColorGroup kColorGroups[] = {
    {"Солнце (sunenv)", &gWeatherSunEnv, true, false},
    {"Луна (moon)", &gWeatherMoon, false, false},
    {"Эмбиент сцены (envamb)", &gWeatherEnvAmb, false, false},
    {"Эмбиент неба (skyamb)", &gWeatherSkyAmb, false, false},
    {"Лампа неба (sunsky)", &gWeatherSunSky, false, false},
    {"Лампа облаков (suncld)", &gWeatherSunCld, false, false},
    {"Туман (fog)", &gWeatherFog, false, true},
};

struct ScalarGroup {
    const char* mTitle;
    WeatherScalarTable* mTable;
    float mSpeed;
    const char* mFormat;
};

const ScalarGroup kScalarGroups[] = {
    {"Туман: ближняя граница (fogn)", &gWeatherFogNear, 1.0f, "%.2f"},
    {"Туман: дальняя граница (fogf)", &gWeatherFogFar, 1.0f, "%.2f"},
    {"Дальняя плоскость, доля fogf (frpl)", &gWeatherFrpl, 0.005f, "%.3f"},
};

struct FlagInfo {
    const char* mTitle;
    int32 mBit;
};

const FlagInfo kFlags[] = {
    {"Дождь (rain)", kWeatherFlagRain},
    {"Солнце (sun)", kWeatherFlagSun},
    {"Гроза (thund)", kWeatherFlagThund},
};

const char* const kPhaseTitles[] = {"Ночь", "Восход", "День", "Закат"};

int32 sProfile = 0;
bool sDirty    = false;
std::string sStatus;

double Clamp01(double v) {
    if (v > 1.0) {
        return 1.0;
    }
    return v >= 0.0 ? v : 0.0;
}

int32 ToByteValue(float channel) {
    return static_cast<int32>(std::lround(static_cast<double>(channel) * 255.0));
}

// Вес каждого профиля в смешивании окружения, по ветвям BlendWeatherColor
void GetProfileWeights(const TaskWeatherAndTime::ProfileBlend& blend, double* weights) {
    for (int32 i = 0; i < kWeatherProfileCount; ++i) {
        weights[i] = 0.0;
    }
    auto add = [&](int32 profile, double weight) {
        if (profile >= 0 && profile < kWeatherProfileCount) {
            weights[profile] += weight;
        }
    };
    auto addPair = [&](int32 current, int32 next, double scale) {
        const double t = blend.mProfileBlend;
        if (!(t >= 0.01)) {
            add(current, scale);
        } else if (!(t >= 0.99)) {
            add(current, scale * (1.0 - t));
            add(next, scale * t);
        } else {
            add(next, scale);
        }
    };
    const double cycle = blend.mCycleWeight;
    if (!(cycle >= 0.01)) {
        addPair(blend.mEnvProfile, blend.mEnvProfileNext, 1.0);
    } else if (!(cycle >= 0.99)) {
        addPair(blend.mEnvProfile, blend.mEnvProfileNext, 1.0 - cycle);
        addPair(blend.mCycleProfile, blend.mCycleProfileNext, cycle);
    } else {
        addPair(blend.mCycleProfile, blend.mCycleProfileNext, 1.0);
    }
}

// Вес цветовых слотов профиля по высоте солнца и погоде, по GetProfileColor
void GetColorSlotWeights(const TaskWeatherAndTime& weather, bool narrow, bool fog, double* weights) {
    const float sunHeight = static_cast<float>(weather.mSunHeightEnv);
    const float low       = narrow ? 0.0f : -0.2f;
    const float high      = narrow ? 0.05f : 0.2f;
    const double mid      = (static_cast<double>(low) + high) * 0.5f;
    double night          = 0.0;
    double twilight       = 0.0;
    double day            = 0.0;
    if (sunHeight > high) {
        day = 1.0;
    } else if (!(sunHeight >= low)) {
        night = 1.0;
    } else if (sunHeight > mid) {
        day      = (sunHeight - mid) / (high - mid);
        twilight = 1.0 - day;
    } else {
        night    = (mid - sunHeight) / (mid - low);
        twilight = 1.0 - night;
    }
    const double badWeather = fog ? std::fmin(weather.mBadWeather * 2.0, 1.0) : weather.mBadWeather;
    const double bad        = Clamp01(static_cast<float>(badWeather));
    const int32 dusk        = static_cast<float>(weather.mDayFraction) > 0.5 ? kWeatherBadSset : kWeatherBadSrise;
    for (int32 i = 0; i < kWeatherSlotCount; ++i) {
        weights[i] = 0.0;
    }
    weights[kWeatherBadNight] += bad * night;
    weights[dusk] += bad * twilight;
    weights[kWeatherBadDay] += bad * day;
    weights[kWeatherGoodNight] += (1.0 - bad) * night;
    weights[dusk + 4] += (1.0 - bad) * twilight;
    weights[kWeatherGoodDay] += (1.0 - bad) * day;
}

// Вес скалярных слотов по треугольнику доли суток, по GetProfileScalar
void GetScalarSlotWeights(const TaskWeatherAndTime& weather, double* weights) {
    const float dayFrac = static_cast<float>(weather.mDayFraction);
    double s            = static_cast<double>(dayFrac) + dayFrac;
    if (s > 1.0) {
        s = 2.0 - s;
    }
    const double bad                 = static_cast<float>(weather.mBadWeather);
    weights[kWeatherScalarBadNight]  = bad * (1.0 - s);
    weights[kWeatherScalarBadDay]    = bad * s;
    weights[kWeatherScalarGoodNight] = (1.0 - bad) * (1.0 - s);
    weights[kWeatherScalarGoodDay]   = (1.0 - bad) * s;
}

void HighlightCell(double weight) {
    if (weight > 0.001) {
        const float alpha = static_cast<float>(0.15 + 0.55 * weight);
        ImGui::TableSetBgColor(ImGuiTableBgTarget_CellBg, ImGui::GetColorU32(ImVec4(0.2f, 0.75f, 0.3f, alpha)));
    }
}

void WeightTooltip(double weight) {
    if (ImGui::IsItemHovered() && weight > 0.001) {
        ImGui::SetTooltip("Вес в смешивании: %.3f", weight);
    }
}

void DrawState(TaskWeatherAndTime& weather) {
    const double zero = 0.0;
    const double day  = 24.0;
    const double turn = kWeatherTurn;
    const float width = ImGui::GetFontSize() * 18.0f;

    ImGui::SetNextItemWidth(width);
    ImGui::SliderScalar("Время суток, ч", ImGuiDataType_Double, &weather.mDayTime, &zero, &day, "%.3f", ImGuiSliderFlags_AlwaysClamp);
    const int32 minutes = static_cast<int32>(weather.mDayTime * 60.0);
    ImGui::SameLine();
    ImGui::Text("%02d:%02d", minutes / 60 % 24, minutes % 60);

    bool stopped = (weather.mStateFlags & TaskWeatherAndTime::kStateClockStopped) != 0;
    if (ImGui::Checkbox("Часы стоят", &stopped)) {
        weather.mStateFlags ^= TaskWeatherAndTime::kStateClockStopped;
    }

    double speed          = weather.mTimeRate > 0.0 ? 24.0 / weather.mTimeRate : 1.0;
    const double minSpeed = 0.01;
    const double maxSpeed = 10000.0;
    ImGui::SetNextItemWidth(width);
    if (ImGui::SliderScalar("Скорость времени, раз", ImGuiDataType_Double, &speed, &minSpeed, &maxSpeed, "%.2f", ImGuiSliderFlags_Logarithmic | ImGuiSliderFlags_AlwaysClamp)) {
        weather.mTimeRate = 24.0 / speed;
    }
    ImGui::SameLine();
    ImGui::Text("сутки за %.2f ч", weather.mTimeRate);

    ImGui::Spacing();
    ImGui::SetNextItemWidth(width);
    ImGui::SliderScalar("Фаза цикла погоды", ImGuiDataType_Double, &weather.mWeatherAngle, &zero, &turn, "%.3f", ImGuiSliderFlags_AlwaysClamp);
    bool locked = weather.IsWeatherCycleLocked();
    if (ImGui::Checkbox("Остановить цикл погоды", &locked)) {
        weather.SetWeatherCycleLocked(locked);
    }
    const double minCycle = 0.01;
    const double maxCycle = 1000.0;
    ImGui::SetNextItemWidth(width);
    ImGui::SliderScalar("Длительность цикла погоды, ч", ImGuiDataType_Double, &weather.mWeatherRate, &minCycle, &maxCycle, "%.2f", ImGuiSliderFlags_Logarithmic | ImGuiSliderFlags_AlwaysClamp);
    ImGui::SetNextItemWidth(width);
    ImGui::SliderFloat("Цель погоды", &weather.mWeatherTarget, 0.0f, 1.0f, "%.3f", ImGuiSliderFlags_AlwaysClamp);

    bool manual = weather.GetCloudinessOverride() >= 0.0;
    if (ImGui::Checkbox("Облачность вручную", &manual)) {
        weather.SetCloudinessOverride(manual ? Clamp01(weather.mCloudiness) : -1.0);
    }
    if (manual) {
        double cloudiness = weather.GetCloudinessOverride();
        const double one  = 1.0;
        ImGui::SetNextItemWidth(width);
        if (ImGui::SliderScalar("Облачность", ImGuiDataType_Double, &cloudiness, &zero, &one, "%.3f", ImGuiSliderFlags_AlwaysClamp)) {
            weather.SetCloudinessOverride(Clamp01(cloudiness));
        }
    }

    ImGui::Spacing();
    const TaskWeatherAndTime::ProfileBlend blend = TaskWeatherAndTime::GetProfileBlend();
    if (ImGui::BeginTable("##weatherState", 2, ImGuiTableFlags_SizingFixedFit)) {
        auto row = [](const char* name, const char* format, auto... values) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(name);
            ImGui::TableNextColumn();
            ImGui::Text(format, values...);
        };
        row("Облачность", "%.3f", weather.mCloudiness);
        row("Плохая погода", "%.3f", weather.mBadWeather);
        row("Доля суток (0 = 02:00)", "%.4f", weather.mDayFraction);
        row("Высота солнца", "%.3f", weather.mSunHeight);
        row("Профиль цикла", "WEATHER%d -> WEATHER%d", blend.mCycleProfile + 1, blend.mCycleProfileNext + 1);
        row("Профиль местности", "WEATHER%d -> WEATHER%d", blend.mEnvProfile + 1, blend.mEnvProfileNext + 1);
        row("Вес следующего профиля", "%.3f", blend.mProfileBlend);
        row("Вес цикла против местности", "%.3f", blend.mCycleWeight);
        row("Ветер", "%.2f", weather.mWindStrength);
        ImGui::EndTable();
    }
}

bool DrawColorCell(float* color) {
    bool changed  = false;
    float edit[3] = {color[0], color[1], color[2]};
    if (ImGui::ColorEdit3("##pick", edit, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel | ImGuiColorEditFlags_Uint8)) {
        for (int32 i = 0; i < 3; ++i) {
            color[i] = static_cast<float>(ToByteValue(edit[i]) * kInv255);
        }
        changed = true;
    }
    ImGui::SameLine();
    int32 rgb[3] = {ToByteValue(color[0]), ToByteValue(color[1]), ToByteValue(color[2])};
    ImGui::SetNextItemWidth(-FLT_MIN);
    if (ImGui::DragInt3("##rgb", rgb, 0.5f, 0, 255)) {
        for (int32 i = 0; i < 3; ++i) {
            color[i] = static_cast<float>(rgb[i] * kInv255);
        }
        changed = true;
    }
    return changed;
}

void DrawColorGroup(const ColorGroup& group, const TaskWeatherAndTime& weather, double profileWeight) {
    double weights[kWeatherSlotCount];
    GetColorSlotWeights(weather, group.mNarrow, group.mFog, weights);
    if (!ImGui::BeginTable("##colors", 5, ImGuiTableFlags_Borders | ImGuiTableFlags_SizingStretchSame)) {
        return;
    }
    ImGui::TableSetupColumn("##quality", ImGuiTableColumnFlags_WidthFixed, ImGui::GetFontSize() * 5.0f);
    for (const char* phase : kPhaseTitles) {
        ImGui::TableSetupColumn(phase);
    }
    ImGui::TableHeadersRow();
    for (int32 quality = 0; quality < 2; ++quality) {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::TextUnformatted(quality == 0 ? "Плохая" : "Хорошая");
        for (int32 phase = 0; phase < 4; ++phase) {
            const int32 slot = quality * 4 + phase;
            ImGui::TableNextColumn();
            const double weight = profileWeight * weights[slot];
            HighlightCell(weight);
            ImGui::PushID(slot);
            sDirty |= DrawColorCell((*group.mTable)[sProfile][slot]);
            ImGui::PopID();
            WeightTooltip(weight);
        }
    }
    ImGui::EndTable();
}

void DrawScalarGroup(const ScalarGroup& group, const TaskWeatherAndTime& weather, double profileWeight) {
    double weights[kWeatherScalarSlotCount];
    GetScalarSlotWeights(weather, weights);
    if (!ImGui::BeginTable("##scalars", 3, ImGuiTableFlags_Borders | ImGuiTableFlags_SizingStretchSame)) {
        return;
    }
    ImGui::TableSetupColumn("##quality", ImGuiTableColumnFlags_WidthFixed, ImGui::GetFontSize() * 5.0f);
    ImGui::TableSetupColumn("Ночь");
    ImGui::TableSetupColumn("День");
    ImGui::TableHeadersRow();
    for (int32 quality = 0; quality < 2; ++quality) {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::TextUnformatted(quality == 0 ? "Плохая" : "Хорошая");
        for (int32 phase = 0; phase < 2; ++phase) {
            const int32 slot = quality * 2 + phase;
            ImGui::TableNextColumn();
            const double weight = profileWeight * weights[slot];
            HighlightCell(weight);
            ImGui::PushID(slot);
            ImGui::SetNextItemWidth(-FLT_MIN);
            sDirty |= ImGui::DragFloat("##value", &(*group.mTable)[sProfile][slot], group.mSpeed, 0.0f, 0.0f, group.mFormat);
            ImGui::PopID();
            WeightTooltip(weight);
        }
    }
    ImGui::EndTable();
}

// Deferred: профили - отличиями от weather.ini в config/dev/weather.json; forward - сам weather.ini
void DrawFiles(bool deferred) {
    const std::string target = deferred ? config::Registry::ContextOf(gWeatherDeferred).file : std::string(kWeatherIniFile);
    if (ImGui::Button("Сохранить")) {
        bool saved = false;
        if (deferred) {
            gWeatherDeferred.CaptureTables();
            saved = config::Registry::Save(&gWeatherDeferred);
        } else {
            saved = SaveWeatherProfiles(kWeatherIniFile, kWeatherIniFile);
        }
        sDirty  = !saved;
        sStatus = (saved ? "Сохранено в " : "Не удалось записать ") + target;
    }
    ImGui::SameLine();
    if (ImGui::Button("Отменить изменения")) {
        LoadWeatherProfiles(kWeatherIniFile);
        if (deferred) {
            config::Registry::Load(&gWeatherDeferred);
            gWeatherDeferred.ApplyToTables();
        }
        sDirty  = false;
        sStatus = "Перечитано из " + target;
    }
    ImGui::SameLine();
    ImGui::Text("Запись: %s", target.c_str());
    if (sDirty) {
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(1.0f, 0.75f, 0.3f, 1.0f), "есть несохранённые изменения");
    }
    if (!sStatus.empty()) {
        ImGui::TextDisabled("%s", sStatus.c_str());
    }
}

void DrawProfiles(const TaskWeatherAndTime& weather) {
    double profileWeights[kWeatherProfileCount];
    GetProfileWeights(TaskWeatherAndTime::GetProfileBlend(), profileWeights);

    DrawFiles(gFrameRenderer.IsDeferredLighting());
    ImGui::Spacing();
    for (int32 p = 0; p < kWeatherProfileCount; ++p) {
        char label[32];
        if (profileWeights[p] > 0.001) {
            snprintf(label, sizeof(label), "%d (%.2f)", p + 1, profileWeights[p]);
        } else {
            snprintf(label, sizeof(label), "%d", p + 1);
        }
        if (p > 0) {
            ImGui::SameLine();
        }
        ImGui::PushID(p);
        ImGui::RadioButton(label, &sProfile, p);
        ImGui::PopID();
    }
    ImGui::TextDisabled("В скобках - вес профиля в смешивании; подсвечены слоты, которые участвуют в нём сейчас");

    const double profileWeight = profileWeights[sProfile];
    char title[32];
    snprintf(title, sizeof(title), "Явления WEATHER%d", sProfile + 1);
    ImGui::SeparatorText(title);
    for (const FlagInfo& flag : kFlags) {
        sDirty |= ImGui::CheckboxFlags(flag.mTitle, &gWeatherFlags[sProfile], flag.mBit);
        ImGui::SameLine();
    }
    ImGui::NewLine();

    for (const ColorGroup& group : kColorGroups) {
        ImGui::PushID(&group);
        if (ImGui::CollapsingHeader(group.mTitle, ImGuiTreeNodeFlags_DefaultOpen)) {
            DrawColorGroup(group, weather, profileWeight);
        }
        ImGui::PopID();
    }
    for (const ScalarGroup& group : kScalarGroups) {
        ImGui::PushID(&group);
        if (ImGui::CollapsingHeader(group.mTitle, ImGuiTreeNodeFlags_DefaultOpen)) {
            DrawScalarGroup(group, weather, profileWeight);
        }
        ImGui::PopID();
    }
}

} // namespace

void DrawWeatherSection() {
    TaskWeatherAndTime* const weather = gWeatherTask;
    if (!weather) {
        ImGui::TextDisabled("Погода появляется в заезде");
        return;
    }
    if (ImGui::CollapsingHeader("Текущее состояние", ImGuiTreeNodeFlags_DefaultOpen)) {
        DrawState(*weather);
    }
    if (ImGui::CollapsingHeader("Профили погоды", ImGuiTreeNodeFlags_DefaultOpen)) {
        DrawProfiles(*weather);
    }
}
