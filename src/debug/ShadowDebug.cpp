#include "debug/DebugPanel.h"
#include "debug/DebugUi.h"
#include "game/world/CascadeShadows.h"
#include "game/world/ShadowViews.h"
#include "graphics/FrameProfiler.h"
#include "graphics/frame/DeferredRenderer.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/frame/ShadowMaps.h"
#include "math/Angles.h"
#include "third_party/imgui/imgui.h"

#include <algorithm>
#include <cstdio>
#include <iterator>

namespace {

// Ширина ползунка в высотах шрифта
constexpr float kSliderWidth = 16.0f;
// Цвета пирамид (ABGR): фары игрока левая и правая, лучи чужих машин, прожекторы;
// гаснущий источник - вполовину яркости
constexpr uint32 kPlayerColors[ShadowViews::kPlayerBeams] = {0xFFFFFF40, 0xFFFF40FF};
constexpr uint32 kBeamColor                               = 0xFF40C0FF;
constexpr uint32 kLampColor                               = 0xFF40FF80;
constexpr uint32 kFadingMask                              = 0xFF7F7F7F;
// Рамки каскадов по номеру: красная, зелёная, синяя, жёлтая (как "Цвет каскадов")
constexpr uint32 kCascadeColors[CascadeShadows::kMaxCascades] = {0xFF5959FF, 0xFF59FF59, 0xFFFF8059, 0xFF4DFFFF};

bool sShowFrusta   = true;
bool sShowCascades = false;

bool SliderFloat(const char* label, float* value, float min, float max, const char* format, const char* hint, ImGuiSliderFlags flags = 0) {
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * kSliderWidth);
    const bool changed = ImGui::SliderFloat(label, value, min, max, format, flags | ImGuiSliderFlags_AlwaysClamp);
    ImGui::SetItemTooltip("%s", hint);
    return changed;
}

// Пирамида карты: рамки на ближней и дальней плоскостях и рёбра между ними
void DrawFrustum(const ShadowFrustum& f, uint32 color, const char* label) {
    const Matrix& c = f.mCamera;
    Vector3 corners[2][4];
    const float depths[2] = {f.mNear, f.mFar};
    for (uint32 d = 0; d < 2; ++d) {
        const Vector3 center = c.pos + c.front * depths[d];
        const Vector3 right  = c.right * (f.mTanX * depths[d]);
        const Vector3 up     = c.up * (f.mTanY * depths[d]);
        corners[d][0]        = center - right - up;
        corners[d][1]        = center + right - up;
        corners[d][2]        = center + right + up;
        corners[d][3]        = center - right + up;
    }
    for (uint32 i = 0; i < 4; ++i) {
        const uint32 next = (i + 1) % 4;
        DebugDrawLine(corners[0][i], corners[0][next], color);
        DebugDrawLine(corners[1][i], corners[1][next], color);
        DebugDrawLine(corners[0][i], corners[1][i], color);
    }
    DebugDrawText(c.pos + c.front * (f.mFar * 0.25f), color, label);
}

const char* KindName(ShadowSourceKind kind) {
    switch (kind) {
        case ShadowSourceKind::PlayerBeam:
            return "игрок";
        case ShadowSourceKind::Beam:
            return "фара";
        case ShadowSourceKind::Lamp:
            return "прожектор";
    }
    return "";
}

uint32 FrustumColor(const ShadowSource& source) {
    uint32 color = kLampColor;
    if (source.mKind == ShadowSourceKind::PlayerBeam) {
        color = kPlayerColors[source.mSlot % ShadowViews::kPlayerBeams];
    } else if (source.mKind == ShadowSourceKind::Beam) {
        color = kBeamColor;
    }
    return source.mHeld ? color : color & kFadingMask;
}

// Участок источника в атласе: ячейка "строка.столбец", у полосы - верхняя или нижняя
void DescribeCell(const ShadowSource& source, char* out, size_t size) {
    if (source.mKind == ShadowSourceKind::PlayerBeam) {
        std::snprintf(out, size, "0.%u-%u", source.mSlot * 2u, source.mSlot * 2u + 1u);
        return;
    }
    if (source.mStrip < 0) {
        std::snprintf(out, size, "-");
        return;
    }
    const int32 cell = source.mStrip / 2;
    const int32 row  = 1 + cell / static_cast<int32>(ShadowMaps::kGridCells);
    const int32 col  = cell % static_cast<int32>(ShadowMaps::kGridCells);
    if (source.mKind == ShadowSourceKind::Lamp) {
        std::snprintf(out, size, "%d.%d", row, col);
    } else {
        std::snprintf(out, size, "%d.%d %s", row, col, source.mStrip % 2 == 0 ? "верх" : "низ");
    }
}

struct FilterChoice {
    const char* mName;
    const char* mHint;
};

// По порядку ShadowFilter
constexpr FilterChoice kFilterChoices[] = {
    {"1 выборка", "Одно аппаратное сравнение 2x2: самое дешёвое, ступеньки края в тексель"},
    {"4 сеткой", "4 выборки квадратом с разносом из ползунка: край сглажен, на расстоянии видна ступенька"},
    {"9 сеткой", "9 выборок сеткой 3x3 с разносом из ползунка: мягче, дороже вдвое"},
    {"PCF 3x3", "4 выборки, треугольное ядро 3x3 текселя: плавный край без ступенек при той же цене, что 4 сеткой"},
    {"PCF 5x5", "9 выборок, треугольное ядро 5x5: мягкий край, цена как у 9 сеткой"},
    {"PCF 7x7", "16 выборок, треугольное ядро 7x7: самый мягкий из PCF, вчетверо дороже 4 сеткой"},
    {"Диск", "N выборок по спирали в круге радиуса из ползунка, повёрнутой по шуму пикселя: вместо ступенек мелкое зерно; цена - число выборок"},
};
static_assert(std::size(kFilterChoices) == static_cast<size_t>(ShadowFilter::Count));

// Выбор фильтра края; key - ключ раздела shadows
bool FilterCombo(const char* label, ShadowFilter& filter, const char* key) {
    bool changed = false;
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * kSliderWidth);
    if (ImGui::BeginCombo(label, kFilterChoices[static_cast<size_t>(filter)].mName)) {
        for (size_t i = 0; i < std::size(kFilterChoices); ++i) {
            const ShadowFilter value = static_cast<ShadowFilter>(i);
            if (ImGui::Selectable(kFilterChoices[i].mName, value == filter)) {
                filter  = value;
                changed = true;
            }
            ImGui::SetItemTooltip("%s\n(dev/shadows.json: %s=%s)", kFilterChoices[i].mHint, key, ShadowSettings::FilterName(value));
        }
        ImGui::EndCombo();
    }
    ImGui::SetItemTooltip("Фильтр края тени: %s\n(dev/shadows.json: %s)", kFilterChoices[static_cast<size_t>(filter)].mHint, key);
    return changed;
}

// Ползунок разноса сетки или радиуса диска; у PCF и одной выборки не действует
bool FilterRadius(ShadowSettings& s, float& radius, ShadowFilter filter) {
    const bool used = filter == ShadowFilter::Grid4 || filter == ShadowFilter::Grid9 || filter == ShadowFilter::Disk;
    ImGui::BeginDisabled(!used);
    const bool changed = s.DrawField(radius);
    ImGui::EndDisabled();
    return changed;
}

// Рамка каскада в мире: куб вокруг сферы среза (часть орто-вида за досягаемостью отбрасывающих)
void DrawCascadeBox(const ShadowCascade& cascade, uint32 color, const char* label) {
    const Matrix& c       = cascade.mCamera;
    const float depths[2] = {cascade.mFar - 2.0f * cascade.mRadius, cascade.mFar};
    Vector3 corners[2][4];
    for (uint32 d = 0; d < 2; ++d) {
        const Vector3 center = c.pos + c.front * depths[d];
        const Vector3 right  = c.right * cascade.mHalfSize;
        const Vector3 up     = c.up * cascade.mHalfSize;
        corners[d][0]        = center - right - up;
        corners[d][1]        = center + right - up;
        corners[d][2]        = center + right + up;
        corners[d][3]        = center - right + up;
    }
    for (uint32 i = 0; i < 4; ++i) {
        const uint32 next = (i + 1) % 4;
        DebugDrawLine(corners[0][i], corners[0][next], color);
        DebugDrawLine(corners[1][i], corners[1][next], color);
        DebugDrawLine(corners[0][i], corners[1][i], color);
    }
    DebugDrawText(cascade.mCenter, color, label);
}

void DrawCascadeTable() {
    const CascadeShadows& cs = gCascadeShadows;
    if (cs.GetSourceName()[0] == '\0') {
        ImGui::TextDisabled("Нет направленного источника");
        return;
    }
    ImGui::Text("Источник: %s (%s), яркость %.3f, высота %.1f гр, азимут %.0f гр", cs.GetSourceName(), cs.IsMoon() ? "луна" : "солнце", cs.GetBrightness(), cs.GetElevation(), cs.GetAzimuth());
    ImGui::Text("Сила тени %.2f (смена источника %.2f), дальность %.0f м, каскадов в кадре %u", cs.GetStrength(), cs.GetFade(), cs.GetDistance(), cs.GetCascadeCount());
    const char* centerName = "-";
    switch (cs.GetCenterSource()) {
        case CascadeShadows::CenterSource::Player:
            centerName = "машина игрока";
            break;
        case CascadeShadows::CenterSource::Camera:
            centerName = "камера";
            break;
        case CascadeShadows::CenterSource::CameraSlices:
            centerName = "срезы пирамиды камеры";
            break;
        case CascadeShadows::CenterSource::None:
            break;
    }
    if (cs.GetPlayerDistance() >= 0.0f) {
        ImGui::Text("Центр: %s (переход %.2f), камера от машины %.1f м", centerName, cs.GetCenterBlend(), cs.GetPlayerDistance());
    } else {
        ImGui::Text("Центр: %s (переход %.2f), машины игрока нет", centerName, cs.GetCenterBlend());
    }
    constexpr ImGuiTableFlags flags = ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingFixedFit;
    if (cs.GetCascadeCount() > 0 && ImGui::BeginTable("##cascades", 6, flags)) {
        const float em = ImGui::GetFontSize();
        ImGui::TableSetupColumn("N", ImGuiTableColumnFlags_WidthFixed, em * 1.5f);
        ImGui::TableSetupColumn(cs.UsesSpheres() ? "От центра, м" : "Глубина, м", ImGuiTableColumnFlags_WidthFixed, em * 6.0f);
        ImGui::TableSetupColumn("Радиус, м", ImGuiTableColumnFlags_WidthFixed, em * 4.0f);
        ImGui::TableSetupColumn("Тексель, см", ImGuiTableColumnFlags_WidthFixed, em * 4.5f);
        ImGui::TableSetupColumn("Карте, кадров", ImGuiTableColumnFlags_WidthFixed, em * 5.0f);
        ImGui::TableSetupColumn("Комнат, отрисовок", ImGuiTableColumnFlags_WidthFixed, em * 6.5f);
        ImGui::TableHeadersRow();
        for (uint32 i = 0; i < cs.GetCascadeCount(); ++i) {
            const ShadowCascade& cascade = cs.GetCascade(i);
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Text("%u", i);
            ImGui::TableNextColumn();
            ImGui::Text("%.1f..%.0f", cascade.mStart, cascade.mMap.mSplit);
            ImGui::TableNextColumn();
            ImGui::Text("%.1f", cascade.mRadius);
            ImGui::TableNextColumn();
            ImGui::Text("%.1f", cascade.mMap.mTexel * 100.0f);
            ImGui::TableNextColumn();
            ImGui::Text("%u%s", cascade.mAge, cascade.mDrawn ? " (новая)" : "");
            ImGui::TableNextColumn();
            if (cascade.mDrawn) {
                ImGui::Text("%u/%u, %u", cascade.mRooms, cascade.mRoomsTotal, cascade.mDraws);
            } else {
                ImGui::TextDisabled("-");
            }
        }
        ImGui::EndTable();
    }
    ImGui::TextDisabled(cs.UsesSpheres() ? "От центра - кольцо расстояний до центра сферы, где действует каскад; карта - кадров с отрисовки" : "Глубина - срез по глубине вида главной камеры; карта - кадров с отрисовки");
    if (sShowCascades) {
        for (uint32 i = 0; i < cs.GetCascadeCount(); ++i) {
            char label[24];
            std::snprintf(label, sizeof(label), "каскад %u", i);
            const ShadowCascade& cascade = cs.GetCascade(i);
            DrawCascadeBox(cascade, kCascadeColors[i], label);
            if (cs.UsesSpheres()) {
                const double* c = cascade.mMap.mCenter;
                DebugDrawSphere(Vector3 {static_cast<float>(c[0]), static_cast<float>(c[1]), static_cast<float>(c[2])}, cascade.mMap.mSplit, kCascadeColors[i]);
            }
        }
    }
}

bool DrawCascadeSettings(ShadowSettings& s) {
    ImGui::SeparatorText("Каскады солнца и луны");
    bool changed = s.DrawField(s.cascadeCount);
    int32 size   = s.cascadeSize >= 4096 ? 2 : (s.cascadeSize >= 2048 ? 1 : 0);
    ImGui::Text("Слой:");
    ImGui::SameLine();
    changed |= ImGui::RadioButton("1024##cascade", &size, 0);
    ImGui::SameLine();
    changed |= ImGui::RadioButton("2048##cascade", &size, 1);
    ImGui::SameLine();
    changed |= ImGui::RadioButton("4096##cascade", &size, 2);
    ImGui::SetItemTooltip("Сторона слоя каскада D32F\n(dev/shadows.json: presets.<набор>.cascadeSize)");
    s.cascadeSize = size == 2 ? 4096 : (size == 1 ? 2048 : 1024);
    int32 center  = s.cascadeCenter == ShadowSettings::CascadeCenter::Camera ? 1 : 0;
    ImGui::Text("Центр:");
    ImGui::SameLine();
    changed |= ImGui::RadioButton("Машина игрока##cascadecenter", &center, 0);
    ImGui::SetItemTooltip("Каскады - сферы вокруг машины игрока радиусом своей границы, не зависят от поворота камеры; каскад точки - по расстоянию до центра. Без машины или при камере дальше предела - вокруг камеры\n(dev/shadows.json: cascadeCenter=player)");
    ImGui::SameLine();
    changed |= ImGui::RadioButton("Камера##cascadecenter", &center, 1);
    ImGui::SetItemTooltip("Каскады - сферы вокруг срезов пирамиды главной камеры по глубине вида; каскад точки - по глубине вида\n(dev/shadows.json: cascadeCenter=camera)");
    s.cascadeCenter = center == 1 ? ShadowSettings::CascadeCenter::Camera : ShadowSettings::CascadeCenter::Player;
    if (center == 0) {
        changed |= s.DrawField(s.cascadePlayerRange);
    }
    changed |= s.DrawField(s.cascadeDistance);
    changed |= s.DrawField(s.cascadeFogLimit);
    changed |= s.DrawField(s.cascadeManualSplits);
    const uint32 splits = s.cascadeCount > 0 ? s.cascadeCount - 1 : 0;
    if (s.cascadeManualSplits) {
        for (uint32 i = 0; i < splits; ++i) {
            const bool manual = i < s.cascadeSplitCount;
            char label[48];
            std::snprintf(label, sizeof(label), manual ? "Граница %u, м" : "Граница %u, м (авто)", i + 1);
            if (SliderFloat(label, &s.cascadeSplits[i], ShadowSettings::kMinSplitGap, ShadowSettings::kMaxSplit, "%.1f", "Дальняя граница каскада: радиус сферы вокруг машины (камеры) или глубина вида главной камеры - по выбору центра. Сдвиг ползунка границы \"авто\" делает её и все прежние ручными\n(dev/shadows.json: cascadeSplits)", ImGuiSliderFlags_Logarithmic)) {
                s.cascadeSplitCount = std::max(s.cascadeSplitCount, i + 1);
                changed             = true;
            }
        }
    }
    if (!s.cascadeManualSplits || s.cascadeSplitCount < splits) {
        changed |= s.DrawField(s.cascadeLambda);
    }
    changed |= s.DrawField(s.cascadeBlend);
    changed |= s.DrawField(s.cascadeCasterReach);
    changed |= s.DrawField(s.cascadeDepthBias);
    changed |= s.DrawField(s.cascadeSlopeBias);
    changed |= s.DrawField(s.cascadeNormalBias);
    changed |= FilterCombo("Фильтр солнца", s.cascadeFilter, "cascadeFilter");
    changed |= FilterRadius(s, s.cascadePcfRadius, s.cascadeFilter);
    changed |= s.DrawField(s.moonShadows);
    changed |= FilterCombo("Фильтр луны", s.moonFilter, "moonFilter");
    changed |= FilterRadius(s, s.moonPcfRadius, s.moonFilter);
    changed |= s.DrawField(s.cascadeKernelMeters);
    changed |= s.DrawField(s.terrainShadows);
    changed |= s.DrawField(s.cascadeStagger);
    changed |= s.DrawField(s.sunMinBrightness);
    changed |= s.DrawField(s.sunFullBrightness);
    changed |= s.DrawField(s.horizonFadeHigh);
    changed |= s.DrawField(s.horizonFadeLow);
    changed |= s.DrawField(s.cascadeAngleStep);
    changed |= s.DrawField(s.cascadeFadeTime);

    bool colors = gCascadeShadows.HasDebugColors();
    if (ImGui::Checkbox("Цвет каскадов", &colors)) {
        gCascadeShadows.SetDebugColors(colors);
    }
    ImGui::SetItemTooltip("Прямой свет источника окрашен по номеру каскада: красный, зелёный, синий, жёлтый");
    ImGui::SameLine();
    bool frozen = gCascadeShadows.IsFrozen();
    if (ImGui::Checkbox("Заморозить каскады", &frozen)) {
        gCascadeShadows.SetFrozen(frozen);
    }
    ImGui::SetItemTooltip("Каскады не перерисовываются: камера летает, карты стоят - видно покрытие");
    ImGui::Checkbox("Рамки каскадов в мире", &sShowCascades);
    ImGui::SetItemTooltip("Куб вокруг сферы рамки каждого каскада, при центре на машине или камере - ещё и сфера выбора каскада; цвета - как у \"Цвет каскадов\"");
    ImGui::SameLine();
    const uint32 cascadeBit = 1u << static_cast<uint32>(rhi::GBufferView::ShadowCascades);
    bool cascadeView        = (gGBufferViewMask & cascadeBit) != 0;
    if (ImGui::Checkbox("Каскады в просмотре G-буфера", &cascadeView)) {
        gGBufferViewMask = cascadeView ? gGBufferViewMask | cascadeBit : gGBufferViewMask & ~cascadeBit;
    }
    ImGui::SetItemTooltip("Плитка \"Каскады теней\" просмотра G-буфера");
    DrawCascadeTable();
    return changed;
}

void DrawSourceTable() {
    ImGui::SeparatorText("Теневые источники");
    uint32 active = 0;
    uint32 held   = 0;
    uint32 drawn  = 0;
    uint32 reused = 0;
    uint32 draws  = 0;
    for (uint32 i = 0; i < ShadowViews::kMaxSources; ++i) {
        const ShadowSource& source = gShadowViews.GetSource(i);
        if (!source.mActive) {
            continue;
        }
        ++active;
        held += source.mHeld ? 1 : 0;
        drawn += source.mDrawn ? 1 : 0;
        reused += source.mView >= 0 && !source.mDrawn ? 1 : 0;
        draws += source.mDraws;
    }
    uint32 strips = 0;
    for (uint32 mask = gShadowMaps.GetSharedMask(); mask != 0; mask &= mask - 1) {
        ++strips;
    }
    ImGui::Text("источников %u (держат место %u), карт нарисовано %u, с прошлых кадров %u, отрисовок %u", active, held, drawn, reused, draws);
    ImGui::Text("видов атласа %u из %u, полос общих ячеек занято %u из %u", gShadowMaps.GetViewCount(), rhi::kShadowMaxViews, strips, ShadowMaps::kStrips);
    if (active == 0) {
        ImGui::TextDisabled("Нет теневых источников");
    } else {
        constexpr ImGuiTableFlags flags = ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingFixedFit;
        if (ImGui::BeginTable("##shadowsources", 8, flags)) {
            const float em = ImGui::GetFontSize();
            ImGui::TableSetupColumn("Источник", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableSetupColumn("Вид", ImGuiTableColumnFlags_WidthFixed, em * 6.0f);
            ImGui::TableSetupColumn("Вклад", ImGuiTableColumnFlags_WidthFixed, em * 4.0f);
            ImGui::TableSetupColumn("Ячейка", ImGuiTableColumnFlags_WidthFixed, em * 4.0f);
            ImGui::TableSetupColumn("Место, с", ImGuiTableColumnFlags_WidthFixed, em * 3.5f);
            ImGui::TableSetupColumn("Карте, кадров", ImGuiTableColumnFlags_WidthFixed, em * 5.0f);
            ImGui::TableSetupColumn("Сила", ImGuiTableColumnFlags_WidthFixed, em * 3.0f);
            ImGui::TableSetupColumn("Комнат, отрисовок", ImGuiTableColumnFlags_WidthFixed, em * 6.5f);
            ImGui::TableHeadersRow();
            for (uint32 i = 0; i < ShadowViews::kMaxSources; ++i) {
                const ShadowSource& source = gShadowViews.GetSource(i);
                if (!source.mActive) {
                    continue;
                }
                char cell[24];
                DescribeCell(source, cell, sizeof(cell));
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::TextUnformatted(source.mName);
                if (ImGui::IsItemHovered() && source.mMapValid) {
                    const ShadowFrustum& f = source.mFrustum;
                    ImGui::SetTooltip("углы %.1f x %.1f гр, плоскости %.2f..%.0f м, номер вида %d", 2.0f * atanf(f.mTanX) * kRadToDeg, 2.0f * atanf(f.mTanY) * kRadToDeg, f.mNear, f.mFar, source.mView);
                }
                ImGui::TableNextColumn();
                ImGui::Text("%s%s", KindName(source.mKind), source.mHeld ? "" : ", гаснет");
                ImGui::TableNextColumn();
                ImGui::Text("%.3g", source.mContribution);
                ImGui::TableNextColumn();
                ImGui::TextUnformatted(cell);
                ImGui::TableNextColumn();
                ImGui::Text("%.1f", source.mHeldTime);
                ImGui::TableNextColumn();
                if (source.mMapValid) {
                    ImGui::Text("%u%s", source.mMapAge, source.mDrawn ? " (новая)" : "");
                } else {
                    ImGui::TextDisabled("нет");
                }
                ImGui::TableNextColumn();
                ImGui::Text("%.2f", source.mStrength);
                ImGui::TableNextColumn();
                if (source.mDrawn) {
                    ImGui::Text("%u/%u, %u", source.mRooms, source.mRoomsTotal, source.mDraws);
                } else {
                    ImGui::TextDisabled("-");
                }
            }
            ImGui::EndTable();
        }
    }
    ImGui::TextDisabled("Вклад - яркость x (дальность / расстояние до камеры)^2 x доля экрана; карта - кадров с отрисовки");
    if (sShowFrusta) {
        for (uint32 i = 0; i < ShadowViews::kMaxSources; ++i) {
            const ShadowSource& source = gShadowViews.GetSource(i);
            if (source.mActive && source.mMapValid) {
                DrawFrustum(source.mFrustum, FrustumColor(source), source.mName);
            }
        }
    }
    const char* const stats = gFrameProfiler.GetLine(FrameProfiler::kShadowLine);
    if (stats[0] != '\0') {
        ImGui::TextUnformatted(stats);
    } else {
        ImGui::TextDisabled("Время и отрисовки видов - в строке shadows статистики рендера");
    }
}

// Уровни качества: атлас, теневые источники, тени чужих фар, каскады, фильтры
bool DrawQualityButtons(ShadowSettings& s) {
    static const char* const kLabels[] = {"Низкое", "Среднее", "Высокое", "Ультра"};
    static const char* const kHints[]  = {
        "Атлас 2048, 2 теневых источника, без чужих фар; 2 каскада 1024 на 200 м; PCF 3x3 (луна 5x5)",
        "Атлас 2048, 4 теневых источника; 3 каскада 2048 на 300 м; PCF 5x5 (луна 7x7)",
        "Умолчания: атлас 4096, 6 теневых источников; 3 каскада 2048 на 500 м; PCF 5x5 (луна 7x7)",
        "Атлас 4096, 8 теневых источников; 4 каскада 4096 на 800 м, все каждый кадр; PCF 7x7",
    };
    static_assert(std::size(kLabels) == static_cast<size_t>(ShadowUserSettings::Quality::Count));
    bool changed = false;
    ImGui::Text("Качество:");
    for (size_t i = 0; i < std::size(kLabels); ++i) {
        const auto quality     = static_cast<ShadowUserSettings::Quality>(i);
        const char* const name = ShadowUserSettings::QualityName(quality);
        ImGui::SameLine();
        if (ImGui::Button(kLabels[i])) {
            gShadowUserSettings.quality = quality;
            s.SelectPreset();
            changed = true;
        }
        ImGui::SetItemTooltip("%s\n(settings.json: graphics.shadows.quality=%s; отличия от набора - dev/shadows.json: presets.%s)", kHints[i], name, name);
    }
    return changed;
}

// Пятна-тени оригинала и затенение отражения неба на воде
bool DrawBlobSettings(ShadowSettings& s) {
    ImGui::SeparatorText("Пятна-тени оригинала");
    bool changed = false;
    int32 mode   = static_cast<int32>(s.blobShadows);
    changed |= ImGui::RadioButton("Авто", &mode, static_cast<int32>(ShadowSettings::BlobShadows::Auto));
    ImGui::SetItemTooltip("При тени солнца от каскадов пятна под деревьями гаснут, пятна под машинами бледнеют; ночью, в пасмурно и без каскадов - как в оригинале\n(dev/shadows.json: blobShadows=auto)");
    ImGui::SameLine();
    changed |= ImGui::RadioButton("Как в оригинале", &mode, static_cast<int32>(ShadowSettings::BlobShadows::On));
    ImGui::SetItemTooltip("Пятна под машинами и деревьями - как в оригинале\n(dev/shadows.json: blobShadows=on)");
    ImGui::SameLine();
    changed |= ImGui::RadioButton("Без пятен", &mode, static_cast<int32>(ShadowSettings::BlobShadows::Off));
    ImGui::SetItemTooltip("Пятна не рисуются; пробы опор под ними идут как прежде\n(dev/shadows.json: blobShadows=off)");
    s.blobShadows = static_cast<ShadowSettings::BlobShadows>(mode);
    changed |= s.DrawField(s.blobVehicleAlpha);
    const float weight = gCascadeShadows.GetBlobWeight();
    float vehicle      = s.blobShadows == ShadowSettings::BlobShadows::On ? 1.0f : 0.0f;
    float tree         = vehicle;
    if (s.blobShadows == ShadowSettings::BlobShadows::Auto) {
        vehicle = 1.0f + (s.blobVehicleAlpha - 1.0f) * weight;
        tree    = 1.0f - weight;
    }
    ImGui::Text("Доля тени солнца для пятен: %.2f (машина x%.2f, дерево x%.2f)", weight, vehicle, tree);
    ImGui::SetItemTooltip("0 - каскадов солнца нет или тень слабая (сила до 0.3, луна), 1 - сила от 0.7");
    changed |= s.DrawField(s.waterSkyShadow);
    return changed;
}

} // namespace

void DrawShadowSection() {
    if (!gFrameRenderer.IsDeferredLighting()) {
        ImGui::TextDisabled("Тени - только в режиме deferred");
        return;
    }
    ShadowSettings& s = gShadowSettings;
    bool changed      = false;
    changed |= gShadowUserSettings.DrawField(gShadowUserSettings.enabled);
    changed |= s.DrawField(s.playerHeadlights);
    changed |= s.DrawField(s.remoteShadows);
    changed |= s.DrawField(s.spotShadows);
    int32 atlas = s.atlasSize >= 4096 ? 1 : 0;
    ImGui::Text("Атлас:");
    ImGui::SameLine();
    changed |= ImGui::RadioButton("2048", &atlas, 0);
    ImGui::SameLine();
    changed |= ImGui::RadioButton("4096", &atlas, 1);
    ImGui::SetItemTooltip("Сторона атласа карт D32F: карта фары игрока - половина ширины и четверть высоты\n(dev/shadows.json: presets.<набор>.atlasSize)");
    s.atlasSize = atlas != 0 ? 4096 : 2048;
    changed |= DrawQualityButtons(s);
    changed |= s.DrawField(s.twoSided);
    changed |= s.DrawField(s.treesMainView);

    ImGui::SeparatorText("Смещения");
    changed |= s.DrawField(s.depthBias);
    changed |= s.DrawField(s.slopeBias);
    changed |= s.DrawField(s.normalBias);
    changed |= s.DrawField(s.nearPlane);
    changed |= s.DrawField(s.spotNearPlane);

    ImGui::SeparatorText("Мягкость");
    changed |= FilterCombo("Фильтр фар", s.filter, "filter");
    changed |= FilterRadius(s, s.pcfRadius, s.filter);
    changed |= s.DrawField(s.diskSamples);
    changed |= s.DrawField(s.kernelNormalBias);
    changed |= s.DrawField(s.fadeTime);

    changed |= DrawBlobSettings(s);

    ImGui::SeparatorText("Показ");
    ImGui::Checkbox("Пирамиды теневых камер в мире", &sShowFrusta);
    ImGui::SetItemTooltip("Голубая и лиловая - фары игрока, оранжевая - фары чужих машин, зелёная - прожекторы; тусклая - источник гаснет");
    const uint32 atlasBit = 1u << static_cast<uint32>(rhi::GBufferView::ShadowAtlas);
    bool atlasView        = (gGBufferViewMask & atlasBit) != 0;
    if (ImGui::Checkbox("Атлас в просмотре G-буфера", &atlasView)) {
        gGBufferViewMask = atlasView ? gGBufferViewMask | atlasBit : gGBufferViewMask & ~atlasBit;
    }
    ImGui::SetItemTooltip("Плитка \"Атлас теней\" просмотра G-буфера (раздел \"Рендер\")");
    changed |= DrawCascadeSettings(s);
    changed |= s.DrawButtons(gShadowUserSettings);
    ImGui::SameLine();
    ImGui::TextDisabled("Без сохранения значения действуют до выхода");
    if (changed) {
        s.Sanitize();
    }
    DrawSourceTable();
}
