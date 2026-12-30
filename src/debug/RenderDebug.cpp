#include "core/DisplaySettings.h"
#include "debug/DebugPanel.h"
#include "game/tasks/wipers/GlassDropSettings.h"
#include "graphics/DisplayState.h"
#include "graphics/FrameProfiler.h"
#include "graphics/frame/DeferredRenderer.h"
#include "graphics/frame/FrameRenderer.h"
#include "third_party/imgui/imgui.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace {

struct GBufferViewInfo {
    const char* mName;
    // Пояснение в подсказке и под подписью плитки; nullptr - нет
    const char* mHint;
};

const GBufferViewInfo kGBufferViews[] = {
    {"Альбедо", "Цвет для прямого света (RGB)"},
    {"Сила блика", "Яркость блика материала, оттенки серого"},
    {"Нормали", "Пространство вида, цвет n * 0.5 + 0.5: x вправо, y вверх, z от камеры"},
    {"Степень блика", "log2(степень) / 8: чёрный 1, белый 256; у мокрого при лужах - маска луж"},
    {"Флаги", "Небо голубой, неосвещаемое серый, освещаемое зелёный, с бликом жёлтый, листва бирюзовый, мокрое синий"},
    {"Цвет тумана", nullptr},
    {"Доля без тумана", "Белый - тумана нет"},
    {"Глубина", "Корень доли дальней границы: чёрный у камеры, белый на дальней плоскости"},
    {"Набор ламп", "Наборы ламп поддерева разными цветами; серый - пустой набор, чёрный - неосвещаемое и небо"},
    {"Свет HDR", "Цель света с экспозицией и тонмаппингом, без 2D"},
    {"Пересвет", "Наибольший канал после экспозиции: до 1 серый, до 2 жёлтый, до 4 оранжевый, до 8 красный, выше фиолетовый"},
    {"Источников в кластере", "Число источников в списке кластера пикселя: чёрный 0, от синего через зелёный к красному (32), фиолетовый - список полон"},
    {"Атлас теней", "Сетка 4 x 4 ячейки; в ячейке карты кадра - расстояние от ближней до дальней плоскости (чёрный у фары), пусто - тёмно-красный"},
    {"Каскады теней", "Слои каскадов солнца/луны 2 x 2: глубина вида от источника (чёрный - ближе к источнику), пусто - тёмно-красный"},
    {"Куб окружения", "Крест граней: в среднем ряду мир -X, +Y (вперёд), +X, -Y; над +Y - небо, под ним - земля. Мип - раздел \"Отражения\""},
    {"Зеркальный шар", "Шар перед камерой отражает куб: что справа от камеры - на правом крае шара, позади камеры - в середине"},
    {"Вес отражения", "Доля куба в свете пикселя без тумана (корень): мокрое синим, краска оранжевым"},
    {"Уверенность SSR", "Резкий луч отражения по экрану у пикселей с отражением: промах - тёмно-красный, уверенность от оранжевого к зелёному, нет копии кадра - серый"},
    {"Маска луж", "У мокрого: асфальт тёмный, середина лужи голубая; луж нет - серый"},
    {"Размытое SSR", "Отражение по экрану в проходе отражений (у шероховатого - размытое) поверх тёмно-красного по уверенности; нет копии кадра - серый"},
    {"Дальний куб", "Крест граней дальнего куба, как у куба окружения: того, что ближе начала дальнего слоя (farstart), в нём нет - на его месте окружающая даль; дальнего куба нет - серый"},
};

static_assert(ARRAY_SIZE(kGBufferViews) == rhi::kGBufferViewCount);

void DrawGBufferViewSelection() {
    ImGui::SeparatorText("Просмотр G-буфера");
    for (uint32 i = 0; i < rhi::kGBufferViewCount; ++i) {
        bool selected = ((gGBufferViewMask >> i) & 1u) != 0;
        if (i % 3 != 0) {
            ImGui::SameLine(ImGui::GetFontSize() * 10.0f * static_cast<float>(i % 3));
        }
        if (ImGui::Checkbox(kGBufferViews[i].mName, &selected)) {
            gGBufferViewMask = selected ? gGBufferViewMask | (1u << i) : gGBufferViewMask & ~(1u << i);
        }
        if (kGBufferViews[i].mHint) {
            ImGui::SetItemTooltip("%s", kGBufferViews[i].mHint);
        }
    }
    if (ImGui::Button("Снять все")) {
        gGBufferViewMask = 0;
    }
    ImGui::SameLine();
    ImGui::TextDisabled("Один буфер - на весь кадр, несколько - плитками");
}

// Кривая приведения для серого - то же, что CompressHighlights в DeferredLighting.slang
float CompressPeak(float peak) {
    if (peak <= gTonemapStart) {
        return peak;
    }
    const float range = 1.0f - gTonemapStart;
    return 1.0f - range * range / std::max(peak - gTonemapStart + range, 0.000001f);
}

ImVec4 ResolveColor(const ImVec4& color, float brightness) {
    const float scale = brightness * gDeferredExposure;
    const float peak  = std::max({color.x, color.y, color.z}) * scale;
    const float out   = CompressPeak(peak);
    const float ratio = peak > 0.0f ? out / peak * scale : 0.0f;
    const float white = 1.0f - 1.0f / (gTonemapDesaturation * (peak - out) + 1.0f);
    const auto encode = [&](float c) {
        const float linear = c * ratio + (out - c * ratio) * white;
        return linear <= 0.0031308f ? linear * 12.92f : 1.055f * std::pow(linear, 1.0f / 2.4f) - 0.055f;
    };
    return ImVec4(encode(color.x), encode(color.y), encode(color.z), 1.0f);
}

// График: яркость света в сцене (HDR) по горизонтали, на экране (LDR) по вертикали, обе
// линейные. Под ним те же яркости цветом: белый, красный и цвет фары
void DrawTonemapCurve() {
    static float sMaxInput = 4.0f;
    constexpr int32 kSteps = 128;
    const float font       = ImGui::GetFontSize();
    ImGui::SetNextItemWidth(font * 16.0f);
    ImGui::SliderFloat("Шкала графика", &sMaxInput, 1.0f, 20.0f, "до %.0f", ImGuiSliderFlags_AlwaysClamp);

    const ImVec4 strips[] = {{1.0f, 1.0f, 1.0f, 1.0f}, {1.0f, 0.03f, 0.02f, 1.0f}, {1.0f, 0.93f, 0.82f, 1.0f}};
    const float strip     = font * 0.9f;
    const ImVec2 plot(font * 26.0f, font * 12.0f);
    const float labels  = font * 2.5f;
    const ImVec2 cursor = ImGui::GetCursorScreenPos();
    const ImVec2 origin(cursor.x + labels, cursor.y + font * 0.5f);
    ImGui::InvisibleButton("##tonemapCurve", ImVec2(labels + plot.x + font, plot.y + font * 2.0f + strip * IM_ARRAYSIZE(strips)));
    ImDrawList* const draw = ImGui::GetWindowDrawList();
    const ImU32 grid       = ImGui::GetColorU32(ImGuiCol_Border);
    const ImU32 text       = ImGui::GetColorU32(ImGuiCol_TextDisabled);
    const ImU32 accent     = IM_COL32(255, 200, 64, 255);
    const ImU32 straight   = IM_COL32(128, 128, 128, 160);
    const auto toX         = [&](float value) { return origin.x + plot.x * value / sMaxInput; };
    const auto toY         = [&](float value) { return origin.y + plot.y * (1.0f - value); };

    draw->AddRectFilled(origin, ImVec2(origin.x + plot.x, origin.y + plot.y), ImGui::GetColorU32(ImGuiCol_FrameBg));
    char label[32];
    for (int32 i = 0; i <= 4; ++i) {
        const float value = 0.25f * static_cast<float>(i);
        draw->AddLine(ImVec2(origin.x, toY(value)), ImVec2(origin.x + plot.x, toY(value)), grid);
        std::snprintf(label, sizeof(label), "%.2f", value);
        draw->AddText(ImVec2(cursor.x, toY(value) - font * 0.5f), text, label);
    }
    const float step = sMaxInput > 10.0f ? 5.0f : sMaxInput > 5.0f ? 2.0f
                                              : sMaxInput > 2.0f   ? 1.0f
                                                                   : 0.5f;
    for (float value = 0.0f; value <= sMaxInput + 0.001f; value += step) {
        draw->AddLine(ImVec2(toX(value), origin.y), ImVec2(toX(value), origin.y + plot.y), grid);
        std::snprintf(label, sizeof(label), "%.4g", value);
        draw->AddText(ImVec2(toX(value) - ImGui::CalcTextSize(label).x * 0.5f, origin.y + plot.y + font * 0.1f), text, label);
    }

    // Без сжатия: прямая до 1, дальше срез
    const float clip = std::min(1.0f / gDeferredExposure, sMaxInput);
    draw->AddLine(ImVec2(toX(0.0f), toY(0.0f)), ImVec2(toX(clip), toY(clip * gDeferredExposure)), straight);
    draw->AddLine(ImVec2(toX(clip), toY(clip * gDeferredExposure)), ImVec2(toX(sMaxInput), toY(std::min(sMaxInput * gDeferredExposure, 1.0f))), straight);
    ImVec2 points[kSteps + 1];
    for (int32 i = 0; i <= kSteps; ++i) {
        const float value = sMaxInput * static_cast<float>(i) / kSteps;
        points[i]         = ImVec2(toX(value), toY(CompressPeak(value * gDeferredExposure)));
    }
    draw->AddPolyline(points, kSteps + 1, accent, 0, 2.0f);
    const float start = gTonemapStart / gDeferredExposure;
    if (start <= sMaxInput) {
        draw->AddCircleFilled(ImVec2(toX(start), toY(gTonemapStart)), font * 0.25f, accent);
    }

    const float stripsTop = origin.y + plot.y + font * 1.3f;
    for (int32 row = 0; row < IM_ARRAYSIZE(strips); ++row) {
        const float top = stripsTop + strip * static_cast<float>(row);
        for (int32 i = 0; i < kSteps; ++i) {
            const float value = sMaxInput * (static_cast<float>(i) + 0.5f) / kSteps;
            const ImVec2 from(origin.x + plot.x * static_cast<float>(i) / kSteps, top);
            const ImVec2 to(origin.x + plot.x * static_cast<float>(i + 1) / kSteps, top + strip);
            draw->AddRectFilled(from, to, ImGui::ColorConvertFloat4ToU32(ResolveColor(strips[row], value)));
        }
    }

    if (ImGui::IsItemHovered()) {
        const float value = std::clamp((ImGui::GetMousePos().x - origin.x) / plot.x, 0.0f, 1.0f) * sMaxInput;
        const float out   = CompressPeak(value * gDeferredExposure);
        draw->AddLine(ImVec2(toX(value), origin.y), ImVec2(toX(value), stripsTop + strip * IM_ARRAYSIZE(strips)), text);
        draw->AddCircleFilled(ImVec2(toX(value), toY(out)), font * 0.25f, IM_COL32_WHITE);
        ImGui::SetTooltip("HDR %.2f -> LDR %.3f (%.0f из 255)", value, out, ResolveColor(strips[0], value).x * 255.0f);
    }
}

} // namespace

void DrawGBufferViewLabels(ImFont* font) {
    const uint32 mask = gFrameRenderer.GetGBufferViewDrawn();
    if (mask == 0 || gDWidth <= 0 || gDHeight <= 0) {
        return;
    }
    const GBufferViewLayout layout = DeferredRenderer::LayoutDebugView(mask);
    const ImVec2 scale             = ImGui::GetIO().DisplayFramebufferScale;
    const float toUiX              = scale.x > 0.0f ? 1.0f / scale.x : 1.0f;
    const float toUiY              = scale.y > 0.0f ? 1.0f / scale.y : 1.0f;
    if (font) {
        ImGui::PushFont(font);
    }
    ImDrawList* const list = ImGui::GetBackgroundDrawList();
    for (uint32 i = 0; i < layout.mCount; ++i) {
        const GBufferViewInfo& info = kGBufferViews[static_cast<uint32>(layout.mViews[i])];
        const float left            = layout.mX + layout.mTile * static_cast<float>(i % layout.mColumns);
        const float top             = layout.mY + layout.mTile * static_cast<float>(i / layout.mColumns);
        const ImVec2 corner((static_cast<float>(gFrameViewX) + left * static_cast<float>(gFrameViewWidth)) * toUiX + 6.0f, (static_cast<float>(gFrameViewY) + top * static_cast<float>(gFrameViewHeight)) * toUiY + 4.0f);
        const float wrap  = layout.mTile * static_cast<float>(gFrameViewWidth) * toUiX - 12.0f;
        const ImVec2 size = ImGui::CalcTextSize(info.mName);
        list->AddRectFilled(ImVec2(corner.x - 3.0f, corner.y - 2.0f), ImVec2(corner.x + size.x + 3.0f, corner.y + size.y + 2.0f), 0xA0000000);
        list->AddText(corner, 0xFFFFFFFF, info.mName);
        // Пояснение только у буферов, где без него цвета не прочесть
        const rhi::GBufferView view = layout.mViews[i];
        if (info.mHint && (view == rhi::GBufferView::Flags || view == rhi::GBufferView::Overexposure || view == rhi::GBufferView::Normal || view == rhi::GBufferView::ClusterLights || view == rhi::GBufferView::ShadowAtlas || view == rhi::GBufferView::ShadowCascades || view == rhi::GBufferView::EnvCube || view == rhi::GBufferView::MirrorBall || view == rhi::GBufferView::ReflectionWeight || view == rhi::GBufferView::ScreenReflection || view == rhi::GBufferView::PuddleMask || view == rhi::GBufferView::ScreenReflectionBlur || view == rhi::GBufferView::EnvFarCube)) {
            const ImVec2 hintCorner(corner.x, corner.y + size.y + 6.0f);
            const ImVec2 hintSize = ImGui::CalcTextSize(info.mHint, nullptr, false, wrap);
            list->AddRectFilled(ImVec2(hintCorner.x - 3.0f, hintCorner.y - 2.0f), ImVec2(hintCorner.x + hintSize.x + 3.0f, hintCorner.y + hintSize.y + 2.0f), 0xA0000000);
            list->AddText(nullptr, 0.0f, hintCorner, 0xFFD0D0D0, info.mHint, nullptr, wrap);
        }
    }
    if (font) {
        ImGui::PopFont();
    }
}

void DrawRenderSection() {
    ImGui::Text("%.0f fps", ImGui::GetIO().Framerate);
    bool stats = gFrameProfiler.IsEnabled();
    if (ImGui::Checkbox("Статистика рендера", &stats)) {
        gFrameProfiler.SetEnabled(stats);
    }
    ImGui::Checkbox("Без LOD", &gDisplaySettings.noLod);
    ImGui::SetItemTooltip("Модели всегда самым детальным уровнем; отсечение по дальности остаётся. Сохраняется вместе с настройками игрока");

    ImGui::SeparatorText("Капли на стекле кабины");
    gGlassDropSettings.DrawUi();

    ImGui::SeparatorText("Освещение");
    const bool deferred = gFrameRenderer.IsDeferredLighting();
    ImGui::Text("Режим: %s", deferred ? "deferred" : "forward");
    if (!deferred) {
        ImGui::TextDisabled("Экспозиция, свечения и лампы поддерева - только в режиме deferred");
        return;
    }
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 16.0f);
    ImGui::SliderFloat("Свечения", &gDeferredGlowGain, 0.0f, 20.0f, "%.2f", ImGuiSliderFlags_AlwaysClamp);
    ImGui::Checkbox("Лампы поддерева светят всем", &gDeferredGlobalLamps);
    ImGui::Checkbox("Лампы вне обхода", &gDeferredOffscreenLamps);
    ImGui::SetItemTooltip("Неподвижные лампы комнат светят и при отсечённой модели, если свет попадает в кадр; только при глобальных лампах");
    ImGui::Checkbox("Фары лучами", &gDeferredHeadlightCones);
    ImGui::SetItemTooltip("Лучи от фар машин, стоп-сигналы и задний ход; выключено - прожекторы над пятном, как в forward. Параметры лучей - раздел \"Фары\"");

    ImGui::SeparatorText("Tone mapping");
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 16.0f);
    ImGui::SliderFloat("Экспозиция", &gDeferredExposure, 0.05f, 20.0f, "%.2f", ImGuiSliderFlags_Logarithmic | ImGuiSliderFlags_AlwaysClamp);
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 16.0f);
    ImGui::SliderFloat("Начало сжатия", &gTonemapStart, 0.0f, 1.0f, "%.2f", ImGuiSliderFlags_AlwaysClamp);
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 16.0f);
    ImGui::SliderFloat("Обесцвечивание ярких", &gTonemapDesaturation, 0.0f, 1.0f, "%.2f", ImGuiSliderFlags_AlwaysClamp);
    DrawTonemapCurve();
    ImGui::TextDisabled("Значения освещения действуют до выхода и в файл не пишутся");
    DrawGBufferViewSelection();
}
