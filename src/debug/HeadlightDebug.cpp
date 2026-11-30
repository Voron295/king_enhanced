#include "core/config/Registry.h"
#include "debug/DebugPanel.h"
#include "debug/DebugUi.h"
#include "debug/HeadlightPreview.h"
#include "debug/LightCapture.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "graphics/frame/DeferredRenderer.h"
#include "graphics/frame/HeadlightSettings.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"
#include "third_party/imgui/imgui.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>

namespace {

// Ширина ползунка в высотах шрифта
constexpr float kSliderWidth = 16.0f;
// Машины в списке выбора: сколько ближайших и до какого расстояния, м
constexpr int32 kCandidateCount  = 8;
constexpr float kCandidateRange  = 300.0f;
constexpr float kVehicleCenterUp = 1.0f;
// Ползунок цветовой температуры и шаг подбора температуры по цвету, K
constexpr float kMinKelvin        = 1500.0f;
constexpr float kMaxKelvin        = 9000.0f;
constexpr float kKelvinSearchStep = 50.0f;

enum class PreviewTarget : uint8 {
    None,
    ScreenCenter,
    Fixed,
};

bool sShowPreview            = true;
bool sShowSpot               = true;
int32 sPreviewMode           = static_cast<int32>(BeamPreviewMode::Current);
PreviewTarget sTarget        = PreviewTarget::ScreenCenter;
const Vehicle* sFixedVehicle = nullptr;

// Цвет абсолютно чёрного тела (приближение Таннера Хелланда), наибольший канал 1
void KelvinToColor(float kelvin, float* color) {
    const float t = kelvin / 100.0f;
    float r       = 255.0f;
    float g       = 0.0f;
    float b       = 255.0f;
    if (t <= 66.0f) {
        g = 99.4708025861f * std::log(t) - 161.1195681661f;
        b = t <= 19.0f ? 0.0f : 138.5177312231f * std::log(t - 10.0f) - 305.0447927307f;
    } else {
        r = 329.698727446f * std::pow(t - 60.0f, -0.1332047592f);
        g = 288.1221695283f * std::pow(t - 60.0f, -0.0755148492f);
    }
    const float rgb[3] = {std::clamp(r, 0.0f, 255.0f), std::clamp(g, 0.0f, 255.0f), std::clamp(b, 0.0f, 255.0f)};
    const float peak   = std::max(rgb[0], std::max(rgb[1], rgb[2]));
    for (int32 i = 0; i < 3; ++i) {
        color[i] = peak > 0.0f ? rgb[i] / peak : 1.0f;
    }
}

// Температура, чей цвет ближе всего к color: начальное положение ползунка
float ColorToKelvin(const float* color) {
    float best      = kMinKelvin;
    float bestError = 0.0f;
    for (float kelvin = kMinKelvin; kelvin <= kMaxKelvin; kelvin += kKelvinSearchStep) {
        float candidate[3];
        KelvinToColor(kelvin, candidate);
        float error = 0.0f;
        for (int32 i = 0; i < 3; ++i) {
            error += (candidate[i] - color[i]) * (candidate[i] - color[i]);
        }
        if (kelvin == kMinKelvin || error < bestError) {
            best      = kelvin;
            bestError = error;
        }
    }
    return best;
}

// Цвет - полем схемы, температура подбирает его
template <class Settings>
bool ColorAndTemperature(Settings& settings, float* kelvin) {
    bool changed = settings.DrawField(settings.color);
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * kSliderWidth);
    if (ImGui::SliderFloat("Цветовая температура, K", kelvin, kMinKelvin, kMaxKelvin, "%.0f")) {
        KelvinToColor(*kelvin, settings.color.data());
        changed = true;
    }
    ImGui::SetItemTooltip("Ставит цвет по температуре: галоген ~3200 K, ксенон ~4300 K, светодиоды 5000-6500 K");
    return changed;
}

template <class Beam>
bool DrawBeam(Beam& b, float* kelvin) {
    bool c = b.DrawField(b.brightness);
    c |= ColorAndTemperature(b, kelvin);
    c |= b.DrawField(b.range);
    c |= b.DrawField(b.falloff);
    c |= b.DrawField(b.aim);
    c |= b.DrawField(b.hotWidth);
    c |= b.DrawField(b.hotStrength);
    c |= b.DrawField(b.width);
    c |= b.DrawField(b.height);
    c |= b.DrawField(b.tilt);
    c |= b.DrawField(b.start);
    return c;
}

bool DrawPoint(const char* id, LightPointOffset& p) {
    ImGui::PushID(id);
    bool c = p.DrawField(p.along);
    c |= p.DrawField(p.up);
    c |= p.DrawField(p.outward);
    ImGui::PopID();
    return c;
}

bool DrawLowBeam(LowBeamSettings& b, float* kelvin) {
    ImGui::PushID("low");
    bool c = DrawBeam(b, kelvin);
    c |= b.DrawField(b.cutTop);
    if (b.cutTop) {
        c |= b.DrawField(b.cutHeight);
        c |= b.DrawField(b.rightStep);
    }
    ImGui::PopID();
    return c;
}

bool DrawTail(const char* id, TailLightSettings& t, float* kelvin) {
    ImGui::PushID(id);
    bool c = t.DrawField(t.brightness);
    c |= ColorAndTemperature(t, kelvin);
    c |= t.DrawField(t.range);
    ImGui::PopID();
    return c;
}

bool IsListed(const Vehicle* vehicle) {
    for (ListItem* link = gVehicleListHead; link; link = link->mNext) {
        if (VehicleFromLink(link) == vehicle) {
            return true;
        }
    }
    return false;
}

Vehicle* PlayerVehicle() {
    return gViewerInstance ? gViewerInstance->mAttachedVehicle : nullptr;
}

Vector3 VehicleCenter(Vehicle* vehicle) {
    return vehicle->GetTask()->mPosMatrixA.pos + gWorldUp * kVehicleCenterUp;
}

// Машина ближе всех к середине кадра по углу от оси взгляда
Vehicle* ScreenCenterVehicle() {
    Matrix viewProj;
    if (!DebugGetCamera(viewProj)) {
        return nullptr;
    }
    Vehicle* const player = PlayerVehicle();
    Vehicle* best         = nullptr;
    float bestScore       = 0.0f;
    for (ListItem* link = gVehicleListHead; link; link = link->mNext) {
        Vehicle* const vehicle = VehicleFromLink(link);
        if (vehicle == player) {
            continue;
        }
        const Vector3 view = viewProj.TransformPoint(VehicleCenter(vehicle));
        if (view.y < 1.0f || view.y > kCandidateRange) {
            continue;
        }
        const float x     = view.x / view.y;
        const float z     = view.z / view.y;
        const float score = x * x + z * z;
        if (std::fabs(x) <= 1.0f && std::fabs(z) <= 1.0f && (!best || score < bestScore)) {
            best      = vehicle;
            bestScore = score;
        }
    }
    return best;
}

struct Candidate {
    Vehicle* mVehicle;
    float mDistance;
};

int32 NearestVehicles(Candidate* out) {
    Vehicle* const player = PlayerVehicle();
    int32 count           = 0;
    for (ListItem* link = gVehicleListHead; link; link = link->mNext) {
        Vehicle* const vehicle = VehicleFromLink(link);
        const float distance   = static_cast<float>((vehicle->GetTask()->mPosMatrixA.pos - gCameraPos).Length());
        if (vehicle == player || distance > kCandidateRange) {
            continue;
        }
        int32 slot = count < kCandidateCount ? count++ : kCandidateCount;
        while (slot > 0 && out[slot - 1].mDistance > distance) {
            if (slot < kCandidateCount) {
                out[slot] = out[slot - 1];
            }
            --slot;
        }
        if (slot < kCandidateCount) {
            out[slot] = {vehicle, distance};
        }
    }
    return count;
}

void DrawTargetChoice() {
    if (sTarget == PreviewTarget::Fixed && !IsListed(sFixedVehicle)) {
        sTarget       = PreviewTarget::ScreenCenter;
        sFixedVehicle = nullptr;
    }
    char preview[160] = "нет";
    if (sTarget == PreviewTarget::ScreenCenter) {
        std::snprintf(preview, sizeof(preview), "ближайшая к центру экрана");
    } else if (sTarget == PreviewTarget::Fixed) {
        DescribeVehicle(sFixedVehicle, preview, sizeof(preview));
    }
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * kSliderWidth);
    if (ImGui::BeginCombo("Вторая машина", preview)) {
        if (ImGui::Selectable("нет", sTarget == PreviewTarget::None)) {
            sTarget = PreviewTarget::None;
        }
        if (ImGui::Selectable("ближайшая к центру экрана", sTarget == PreviewTarget::ScreenCenter)) {
            sTarget = PreviewTarget::ScreenCenter;
        }
        Candidate candidates[kCandidateCount];
        const int32 count = NearestVehicles(candidates);
        char name[160];
        char item[200];
        for (int32 i = 0; i < count; ++i) {
            DescribeVehicle(candidates[i].mVehicle, name, sizeof(name));
            std::snprintf(item, sizeof(item), "%s, %.0f м##%d", name, candidates[i].mDistance, i);
            const bool selected = sTarget == PreviewTarget::Fixed && sFixedVehicle == candidates[i].mVehicle;
            if (ImGui::Selectable(item, selected)) {
                sTarget       = PreviewTarget::Fixed;
                sFixedVehicle = candidates[i].mVehicle;
            }
        }
        ImGui::EndCombo();
    }
    ImGui::SetItemTooltip("Кроме машины игрока лучи показываются у этой машины; список - ближайшие к камере");
}

Vehicle* SecondVehicle() {
    switch (sTarget) {
        case PreviewTarget::ScreenCenter:
            return ScreenCenterVehicle();
        case PreviewTarget::Fixed:
            for (ListItem* link = gVehicleListHead; link; link = link->mNext) {
                if (VehicleFromLink(link) == sFixedVehicle) {
                    return VehicleFromLink(link);
                }
            }
            return nullptr;
        default:
            return nullptr;
    }
}

void DrawPreviewOptions() {
    ImGui::SeparatorText("Лучи в мире");
    ImGui::Checkbox("Показывать", &sShowPreview);
    ImGui::SetItemTooltip("Каркас луча каждой фары (края, где свет гаснет, сечения на 10/20/30 м, срез ближнего, бирюзовое сечение - начало света), стоп-сигналы и задний ход - сферы дальности. "
                          "Лиловый крестик - точка, из которой выходит свет");
    if (!sShowPreview) {
        return;
    }
    ImGui::SameLine();
    ImGui::Checkbox("Пятно на земле", &sShowSpot);
    ImGui::SetItemTooltip("Контуры освещённости земли обеими фарами: зелёный - 50%% от наибольшей, красный - 10%%. Земля - пробы сцены, сетка обновляется за несколько кадров");
    ImGui::TextUnformatted("Режим:");
    ImGui::SameLine();
    ImGui::RadioButton("текущий", &sPreviewMode, static_cast<int32>(BeamPreviewMode::Current));
    ImGui::SameLine();
    ImGui::RadioButton("ближний", &sPreviewMode, static_cast<int32>(BeamPreviewMode::Low));
    ImGui::SameLine();
    ImGui::RadioButton("дальний", &sPreviewMode, static_cast<int32>(BeamPreviewMode::High));
    DrawTargetChoice();
}

void DrawPreview() {
    if (!sShowPreview) {
        return;
    }
    const BeamPreviewMode mode = static_cast<BeamPreviewMode>(sPreviewMode);
    Vehicle* const player      = PlayerVehicle();
    Vehicle* const second      = SecondVehicle();
    gHeadlightPreview.Draw(player, 0, mode, sShowSpot);
    if (second != player) {
        gHeadlightPreview.Draw(second, 1, mode, sShowSpot);
    }
}

} // namespace

void DrawHeadlightSection() {
    HeadlightSettings& s     = gHeadlightSettings;
    static float sKelvin[4]  = {};
    static bool sKelvinReady = false;
    static std::string sStatus;
    bool changed = false;
    // Ползунки температуры - по текущим цветам: при первом показе, после сброса и загрузки
    const auto syncKelvin = [&s] {
        sKelvin[0]   = ColorToKelvin(s.lowBeam.color.data());
        sKelvin[1]   = ColorToKelvin(s.highBeam.color.data());
        sKelvin[2]   = ColorToKelvin(s.stop.color.data());
        sKelvin[3]   = ColorToKelvin(s.reverse.color.data());
        sKelvinReady = true;
    };
    if (!sKelvinReady) {
        syncKelvin();
    }

    ImGui::Checkbox("Фары лучами", &gDeferredHeadlightCones);
    ImGui::SetItemTooltip("Лучи от фар машин, стоп-сигналы и задний ход (deferred); выключено - прожекторы над пятном, как в forward\n(dev/render.json: headlightCones; панель в файл не пишет)");
    changed |= s.DrawField(s.gain);
    changed |= s.DrawField(s.maxDistance);

    const std::string file = config::Registry::ContextOf(s).file;
    if (ImGui::Button("Сбросить к умолчанию")) {
        s.ResetToDefaults();
        sStatus = "Умолчания";
        syncKelvin();
    }
    ImGui::SameLine();
    if (ImGui::Button("Сохранить")) {
        sStatus = config::Registry::Save(&s) ? "Сохранено в " + file : "Не удалось записать " + file;
    }
    ImGui::SetItemTooltip("Отличия от умолчаний - в %s", file.c_str());
    ImGui::SameLine();
    if (ImGui::Button("Загрузить")) {
        config::Registry::Load(&s);
        sStatus = "Загружено из " + file;
        syncKelvin();
    }
    if (!sStatus.empty()) {
        ImGui::SameLine();
        ImGui::TextDisabled("%s", sStatus.c_str());
    }
    ImGui::TextDisabled("%s читается при старте; без сохранения значения действуют до выхода", file.c_str());

    DrawPreviewOptions();

    if (ImGui::CollapsingHeader("Ближний свет", ImGuiTreeNodeFlags_DefaultOpen)) {
        changed |= DrawLowBeam(s.lowBeam, &sKelvin[0]);
    }
    if (ImGui::CollapsingHeader("Дальний свет")) {
        ImGui::PushID("high");
        changed |= DrawBeam(s.highBeam, &sKelvin[1]);
        ImGui::PopID();
    }
    if (ImGui::CollapsingHeader("Точка фары")) {
        ImGui::TextDisabled("Откуда выходит луч ближнего и дальнего: сдвиг от точки фары в техданных в осях машины");
        changed |= DrawPoint("headpoint", s.headlightPoint);
    }
    if (ImGui::CollapsingHeader("Стоп-сигналы")) {
        changed |= DrawTail("stop", s.stop, &sKelvin[2]);
    }
    if (ImGui::CollapsingHeader("Задний ход")) {
        changed |= DrawTail("reverse", s.reverse, &sKelvin[3]);
    }
    if (ImGui::CollapsingHeader("Точка задних фонарей")) {
        ImGui::TextDisabled("Откуда светят стоп-сигналы и задний ход: сдвиг от точки фонаря в техданных в осях машины");
        changed |= DrawPoint("tailpoint", s.tailLightPoint);
    }
    if (changed) {
        s.Sanitize();
    }
    DrawPreview();
}
