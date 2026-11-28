#include "debug/DebugPanel.h"
#include "debug/DebugUi.h"
#include "game/world/EnvProbeLights.h"
#include "game/world/EnvProbeViews.h"
#include "graphics/FrameProfiler.h"
#include "graphics/frame/DeferredRenderer.h"
#include "graphics/frame/EnvProbe.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/frame/Puddles.h"
#include "graphics/frame/ReflectionSettings.h"
#include "third_party/imgui/imgui.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iterator>

namespace {

// Ширина ползунка в высотах шрифта
constexpr float kSliderWidth = 16.0f;
// Каркас посредника и сфера-маркер точки съёмки куба чтения (голубые), маркер
// круга в работе (оранжевый) и радиус маркера, м (ABGR)
constexpr uint32 kProxyColor   = 0xFFFFC040;
constexpr uint32 kPendingColor = 0xFF40C0FF;
constexpr float kMarkerRadius  = 0.5f;
// Огни последней грани в мире (жёлтые, ABGR)
constexpr uint32 kLightColor = 0xFF40FFFF;
// Стороны куба на выбор
constexpr uint32 kProbeSizes[] = {64, 128, 256, 512};

bool sShowProxy  = false;
bool sShowMarker = false;
bool sShowLights = false;

// Уровень мипа куба по шероховатости GGX и по степени блика - формулы шейдера
float EnvMipLevelForRoughness(float roughness, float maxMip) {
    return std::sqrt(std::clamp(roughness, 0.0f, 1.0f)) * maxMip;
}

float EnvMipLevelForPower(float power, float maxMip) {
    return EnvMipLevelForRoughness(std::sqrt(2.0f / (std::max(power, 0.0f) + 2.0f)), maxMip);
}

void DrawBox(const Vector3& low, const Vector3& high, uint32 color) {
    const Vector3 corners[8] = {
        {low.x, low.y, low.z},
        {high.x, low.y, low.z},
        {high.x, high.y, low.z},
        {low.x, high.y, low.z},
        {low.x, low.y, high.z},
        {high.x, low.y, high.z},
        {high.x, high.y, high.z},
        {low.x, high.y, high.z},
    };
    for (uint32 i = 0; i < 4; ++i) {
        const uint32 next = (i + 1) % 4;
        DebugDrawLine(corners[i], corners[next], color);
        DebugDrawLine(corners[i + 4], corners[next + 4], color);
        DebugDrawLine(corners[i], corners[i + 4], color);
    }
}

void DrawQualityButtons(ReflectionSettings& s) {
    static const char* const kLabels[] = {"Низкое", "Среднее", "Высокое", "Ультра"};
    static const char* const kHints[]  = {
        "Куб 64, грань за 2 кадра, дальность 150 м, без префильтра, без SSR, без огней в кубе",
        "Куб 128, грань за кадр, дальность 250 м, префильтр 16 выборок, SSR 16 шагов без воды, резкий проход SSR в половинном разрешении, 16 огней на грань",
        "Умолчания: куб 128, грань за кадр, дальность 300 м, префильтр 32 выборки, SSR 24 шага без воды, 32 огня на грань",
        "Куб 256, две грани за кадр, дальность 400 м, префильтр 64 выборки, SSR 40 шагов с водой, 64 огня на грань",
    };
    static_assert(std::size(kLabels) == static_cast<size_t>(ReflectionUserSettings::Quality::Count));
    ImGui::Text("Качество:");
    for (size_t i = 0; i < std::size(kLabels); ++i) {
        const auto quality     = static_cast<ReflectionUserSettings::Quality>(i);
        const char* const name = ReflectionUserSettings::QualityName(quality);
        ImGui::SameLine();
        if (ImGui::Button(kLabels[i])) {
            gReflectionUserSettings.ApplyQuality(quality);
            s.SelectPreset();
        }
        ImGui::SetItemTooltip("%s\n(settings.json: graphics.reflections.quality=%s; отличия от набора - dev/reflections.json: presets.%s)", kHints[i], name, name);
    }
}

void DrawProbeSettings(ReflectionSettings& s) {
    ImGui::SeparatorText("Проба");
    DrawQualityButtons(s);
    ImGui::Text("Сторона куба:");
    for (uint32 size : kProbeSizes) {
        ImGui::SameLine();
        char label[16];
        snprintf(label, sizeof(label), "%u", size);
        if (ImGui::RadioButton(label, s.probeSize == size)) {
            s.probeSize = size;
        }
    }
    ImGui::SetItemTooltip("Сторона грани куба HDR в пикселях; смена - куб заново\n(dev/reflections.json: presets.<набор>.probeSize)");
    s.DrawField(s.probeFaces);
    s.DrawField(s.probeFar);
    s.DrawField(s.probeDetail);
    bool rooms = s.traverse == ReflectionSettings::Traverse::Rooms;
    if (ImGui::Checkbox("Обход по комнатам модулей", &rooms)) {
        s.traverse = rooms ? ReflectionSettings::Traverse::Rooms : ReflectionSettings::Traverse::Portals;
    }
    ImGui::SetItemTooltip("Все комнаты загруженных модулей в пирамиде грани, как у теней; выключено - от комнаты камеры по порталам, как главный вид\n(dev/reflections.json: traverse=rooms)");
    s.DrawField(s.probeSea);
    ImGui::SameLine();
    s.DrawField(s.probeGrass);
    ImGui::SameLine();
    s.DrawField(s.probeTrees);
    ImGui::SameLine();
    s.DrawField(s.probeSelf);
    s.DrawField(s.probeOnPlayer);
    ImGui::SameLine();
    s.DrawField(s.probePlayerRange);
    ImGui::Checkbox("Заморозить пробу", &s.frozen);
    ImGui::SetItemTooltip("Куб не обновляется: при езде видно, как отражение держится коррекцией параллакса");
    s.DrawField(s.prefilter);
    ImGui::SameLine();
    s.DrawField(s.filterSamples);
}

void DrawReflectionSettings(ReflectionSettings& s) {
    ImGui::SeparatorText("Посредник параллакса");
    static const char* const kProxyLabels[] = {"Нет", "Бокс", "Сфера", "Глубина куба"};
    static_assert(std::size(kProxyLabels) == static_cast<size_t>(ReflectionSettings::Proxy::Count));
    for (size_t i = 0; i < std::size(kProxyLabels); ++i) {
        if (i > 0) {
            ImGui::SameLine();
        }
        if (ImGui::RadioButton(kProxyLabels[i], s.proxy == static_cast<ReflectionSettings::Proxy>(i))) {
            s.proxy = static_cast<ReflectionSettings::Proxy>(i);
        }
    }
    ImGui::SetItemTooltip("Куб выбирается по точке, где отражённый луч выходит из бокса или сферы вокруг точки съёмки (глубина куба - где он уходит за поверхность, видимую из точки съёмки: расстояние до неё в альфе куба); действует со следующего круга граней\n(dev/reflections.json: proxy)");
    s.DrawField(s.proxySize);
    s.DrawField(s.proxyHeight);
    s.DrawField(s.farStart);
    ImGui::Checkbox("Бокс-посредник в мире", &sShowProxy);
    ImGui::SameLine();
    ImGui::Checkbox("Шар в мире", &sShowMarker);
    ImGui::SetItemTooltip("Сфера в точке съёмки куба чтения (голубая, как бокс) и круга в работе (оранжевая)");

    ImGui::SeparatorText("Краска машин");
    s.DrawField(s.paint);
    s.DrawField(s.paintF0);
    s.DrawField(s.paintRoughness);

    ImGui::SeparatorText("Мокрый асфальт");
    s.DrawField(s.wet);
    s.DrawField(s.wetGain);
    s.DrawField(s.wetF0);
    s.DrawField(s.wetPower);
    s.DrawField(s.wetSpecGain);

    ImGui::SeparatorText("Лужи");
    s.DrawField(s.puddles);
    ImGui::SameLine();
    const uint32 maskTile = 1u << static_cast<uint32>(rhi::GBufferView::PuddleMask);
    if (ImGui::SmallButton("Плитка маски")) {
        gGBufferViewMask ^= maskTile;
    }
    ImGui::SetItemTooltip("Просмотр G-буфера: маска луж у мокрого (тёмный - асфальт, голубой - середина лужи)");
    ImGui::Text("Мокрость %.2f, дождь %.2f", gPuddles.GetWetness(), gPuddles.GetRain());
    ImGui::SetItemTooltip("Мокрость тянется к силе дождя погоды (со сдвигом назад по циклу погоды), высыхает за время высыхания; дождь - сила ряби");
    s.DrawField(s.puddleAmount);
    s.DrawField(s.puddleScale);
    s.DrawField(s.puddleDarken);
    s.DrawField(s.puddleRipple);
    s.DrawField(s.puddleDry);
    s.DrawField(s.wetRoughness);
    s.DrawField(s.wetStretch);
    ImGui::Checkbox("Принудительная мокрость", &s.puddleForce);
    ImGui::SetItemTooltip("Отладка: мокрость луж и сила ряби - значение ползунка вместо погоды (вес отражения асфальта по-прежнему от погоды)");
    ImGui::SameLine();
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * kSliderWidth * 0.5f);
    ImGui::SliderFloat("##wetness", &s.puddleForceWetness, 0.0f, 1.0f, "%.2f", ImGuiSliderFlags_AlwaysClamp);

    ImGui::SeparatorText("Вода");
    s.DrawField(s.water);
    ImGui::SameLine();
    ImGui::Checkbox("Только отражение", &s.waterOnly);
    ImGui::SetItemTooltip("Отладка: вес слоя отражения воды 1 без Френеля - видно, что и куда отражает вода");
    s.DrawField(s.waterBump);
    s.DrawField(s.waterFresnel);
    s.DrawField(s.waterF0);
    s.DrawField(s.waterPower);
}

void DrawProbeLightSettings(ReflectionSettings& s) {
    ImGui::SeparatorText("Огни в кубе");
    s.DrawField(s.probeLights);
    ImGui::SameLine();
    s.DrawField(s.probeLamps);
    ImGui::SameLine();
    ImGui::Checkbox("Огни в мире", &sShowLights);
    ImGui::SetItemTooltip("Сферы огней последней снятой грани (жёлтые, радиус - размер огня)");
    s.DrawField(s.probeLightGain);
    s.DrawField(s.probeLightSize);
    s.DrawField(s.probeLightMax);
    ImGui::Text("Источников: свечений %u, ламп %u, огней машин %u; на последней грани %u", gEnvProbeLights.GetGlowCount(), gEnvProbeLights.GetLampCount(), gEnvProbeLights.GetVehicleLightCount(), static_cast<uint32>(gEnvProbeLights.GetLastLights().size()));
    ImGui::SetItemTooltip("Свечения и лампы обхода - последней снятой грани, лампы главного вида и машины - кадра; пятен на гранях - lights в строке env");
    if (sShowLights) {
        for (const EnvProbeLight& light : gEnvProbeLights.GetLastLights()) {
            DebugDrawSphere(light.mPosition, light.mRadius, kLightColor);
        }
    }
}

void DrawScreenReflectionSettings(ReflectionSettings& s) {
    ImGui::SeparatorText("Отражения по экрану (SSR)");
    gReflectionUserSettings.DrawField(gReflectionUserSettings.ssr);
    ImGui::SameLine();
    s.DrawField(s.ssrPaint);
    ImGui::SameLine();
    s.DrawField(s.ssrWater);
    ImGui::SameLine();
    ImGui::Checkbox("Только SSR", &s.ssrOnly);
    ImGui::SetItemTooltip("Отладка: отражение без куба - где SSR не попал, отражения нет");
    s.DrawField(s.ssrSteps);
    s.DrawField(s.ssrThickness);
    s.DrawField(s.ssrMaxDistance);
    s.DrawField(s.ssrRoughness);
    s.DrawField(s.ssrEdge);
    s.DrawField(s.ssrBlur);
    s.DrawField(s.ssrBlurMax);
    s.DrawField(s.ssrHalfRes);
    const uint32 tile = 1u << static_cast<uint32>(rhi::GBufferView::ScreenReflection);
    if (ImGui::Button("Плитка уверенности SSR")) {
        gGBufferViewMask ^= tile;
    }
    ImGui::SetItemTooltip("Просмотр G-буфера: у пикселей с отражением промах резкого луча SSR - тёмно-красный, уверенность от оранжевого к зелёному");
    ImGui::SameLine();
    const uint32 blurTile = 1u << static_cast<uint32>(rhi::GBufferView::ScreenReflectionBlur);
    if (ImGui::Button("Плитка размытого SSR")) {
        gGBufferViewMask ^= blurTile;
    }
    ImGui::SetItemTooltip("Просмотр G-буфера: отражение по экрану, которое берёт проход отражений (у шероховатого - размытое), поверх тёмно-красного по уверенности");
}

void DrawStatus() {
    const ReflectionSettings& s = gReflectionSettings;
    ImGui::SeparatorText("Состояние");
    if (!gEnvProbe.IsAvailable()) {
        ImGui::TextDisabled("Программы пробы не созданы: отражений нет");
        return;
    }
    const EnvProbeCapture& read = gEnvProbe.GetCapture();
    if (gEnvProbe.IsReady()) {
        ImGui::Text("Куб %u, мипов %u; съёмка (%.1f, %.1f, %.1f), кадров с обмена %u", gEnvProbe.GetSize(), gEnvProbe.GetMaxMip() + 1, read.mPosition.x, read.mPosition.y, read.mPosition.z, gEnvProbeViews.GetAge());
        ImGui::Text("Бокс (%.1f, %.1f, %.1f) - (%.1f, %.1f, %.1f)", read.mBoxMin.x, read.mBoxMin.y, read.mBoxMin.z, read.mBoxMax.x, read.mBoxMax.y, read.mBoxMax.z);
        const EnvProbeCapture& farCapture = gEnvProbe.GetFarCapture();
        if (gEnvProbe.IsFarReady()) {
            ImGui::Text("Дальний куб: от %.0f м, съёмка (%.1f, %.1f, %.1f)", farCapture.mFarStart, farCapture.mPosition.x, farCapture.mPosition.y, farCapture.mPosition.z);
        } else {
            ImGui::TextDisabled("Дальнего куба нет: промах берёт куб по самому лучу");
        }
    } else {
        ImGui::TextDisabled("Куба нет");
    }
    ImGui::Text("Грань в работе %u, сбросов %u; последняя грань: отрисовок %u, комнат %u", gEnvProbeViews.GetNextFace(), gEnvProbeViews.GetResets(), gEnvProbeViews.GetLastDraws(), gEnvProbeViews.GetLastRooms());
    ImGui::SetItemTooltip("Комнаты считаются только при обходе по комнатам модулей");
    const char* const stats = gFrameProfiler.GetLine(FrameProfiler::kEnvLine);
    if (stats[0] != '\0') {
        ImGui::TextUnformatted(stats);
    } else {
        ImGui::TextDisabled("Грани, отрисовки и время - в строке env статистики рендера");
    }
    const float maxMip = static_cast<float>(gEnvProbe.GetMaxMip());
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * kSliderWidth);
    ImGui::SliderFloat("Мип плиток куба и шара", &gEnvDebugMip, 0.0f, maxMip, "%.1f", ImGuiSliderFlags_AlwaysClamp);
    ImGui::SetItemTooltip("Уровень мипа плиток \"Куб окружения\" и \"Зеркальный шар\" просмотра G-буфера (раздел \"Рендер\"): 0 - зеркало, последний - шероховатость 1; на шаре видно размытие и швы граней");
    const float paintMip = EnvMipLevelForRoughness(s.paintRoughness, maxMip);
    const float wetMip   = EnvMipLevelForPower(s.wetPower, maxMip);
    const float waterMip = EnvMipLevelForPower(s.waterPower, maxMip);
    ImGui::Text("Мип: краска %.2f, мокрое %.2f, вода %.2f", paintMip, wetMip, waterMip);
    ImGui::SetItemTooltip("Уровни, которые берут отражения (краска - по шероховатости лака, мокрое - без луж); кнопки ставят этот уровень на плитки");
    if (ImGui::SmallButton("Краска")) {
        gEnvDebugMip = paintMip;
    }
    ImGui::SameLine();
    if (ImGui::SmallButton("Мокрое")) {
        gEnvDebugMip = wetMip;
    }
    ImGui::SameLine();
    if (ImGui::SmallButton("Вода")) {
        gEnvDebugMip = waterMip;
    }
    const uint32 tiles = (1u << static_cast<uint32>(rhi::GBufferView::EnvCube)) | (1u << static_cast<uint32>(rhi::GBufferView::MirrorBall)) | (1u << static_cast<uint32>(rhi::GBufferView::ReflectionWeight));
    if (ImGui::Button("Плитки куба, шара и веса")) {
        gGBufferViewMask = (gGBufferViewMask & tiles) == tiles ? gGBufferViewMask & ~tiles : gGBufferViewMask | tiles;
    }
    ImGui::SetItemTooltip("Просмотр G-буфера: развёртка куба крестом, зеркальный шар перед камерой, вес отражения пикселя");
    ImGui::SameLine();
    const uint32 farTile = 1u << static_cast<uint32>(rhi::GBufferView::EnvFarCube);
    if (ImGui::Button("Плитка дальнего куба")) {
        gGBufferViewMask ^= farTile;
    }
    ImGui::SetItemTooltip("Просмотр G-буфера: развёртка дальнего куба крестом (мип - тот же, что у плиток куба и шара); ближних предметов в ней быть не должно, небо и линия леса - целые, на рёбрах граней - без ступеней");

    if (sShowProxy && read.mValid && read.mProxy == rhi::kEnvProxyBox) {
        DrawBox(read.mBoxMin, read.mBoxMax, kProxyColor);
    }
    if (sShowProxy && read.mValid && read.mProxy == rhi::kEnvProxySphere) {
        DebugDrawSphere(read.mPosition, read.mRadius, kProxyColor);
    }
    if (sShowMarker && read.mValid) {
        DebugDrawSphere(read.mPosition, kMarkerRadius, kProxyColor);
    }
    const EnvProbeCapture& pending = gEnvProbeViews.GetPending();
    if (sShowMarker && gEnvProbeViews.GetNextFace() != 0) {
        DebugDrawSphere(pending.mPosition, kMarkerRadius, kPendingColor);
    }
}

} // namespace

void DrawReflectionSection() {
    if (!gFrameRenderer.IsDeferredLighting()) {
        ImGui::TextDisabled("Отражения окружения - только в режиме deferred");
        return;
    }
    ReflectionSettings& s = gReflectionSettings;
    gReflectionUserSettings.DrawField(gReflectionUserSettings.enabled);
    DrawStatus();
    DrawProbeSettings(s);
    DrawReflectionSettings(s);
    DrawProbeLightSettings(s);
    DrawScreenReflectionSettings(s);
    s.Sanitize();
    s.DrawButtons(gReflectionUserSettings);
    ImGui::TextDisabled("Без сохранения значения действуют до выхода");
}
