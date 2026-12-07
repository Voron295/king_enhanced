#include "core/DisplaySettings.h"
#include "debug/DebugPanel.h"
#include "graphics/DisplayState.h"
#include "graphics/FrameProfiler.h"
#include "graphics/RenderSettings.h"
#include "graphics/frame/DeferredRenderer.h"
#include "graphics/frame/FrameRenderer.h"
#include "third_party/imgui/imgui.h"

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
    gRenderSettings.DrawField(gRenderSettings.glassShift);
    gRenderSettings.DrawField(gRenderSettings.glassBlur);
    gRenderSettings.DrawField(gRenderSettings.glassShade);
    ImGui::TextDisabled("Действуют до выхода; в dev/render.json - glassShift, glassBlur, glassShade");

    ImGui::SeparatorText("Освещение");
    const bool deferred = gFrameRenderer.IsDeferredLighting();
    ImGui::Text("Режим: %s", deferred ? "deferred" : "forward");
    if (!deferred) {
        ImGui::TextDisabled("Экспозиция, свечения и лампы поддерева - только в режиме deferred");
        return;
    }
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 16.0f);
    ImGui::SliderFloat("Экспозиция", &gDeferredExposure, 0.05f, 20.0f, "%.2f", ImGuiSliderFlags_Logarithmic | ImGuiSliderFlags_AlwaysClamp);
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 16.0f);
    ImGui::SliderFloat("Свечения", &gDeferredGlowGain, 0.0f, 20.0f, "%.2f", ImGuiSliderFlags_AlwaysClamp);
    ImGui::Checkbox("Лампы поддерева светят всем", &gDeferredGlobalLamps);
    ImGui::Checkbox("Лампы вне обхода", &gDeferredOffscreenLamps);
    ImGui::SetItemTooltip("Неподвижные лампы комнат светят и при отсечённой модели, если свет попадает в кадр; только при глобальных лампах");
    ImGui::Checkbox("Фары лучами", &gDeferredHeadlightCones);
    ImGui::SetItemTooltip("Лучи от фар машин, стоп-сигналы и задний ход; выключено - прожекторы над пятном, как в forward. Параметры лучей - раздел \"Фары\"");
    ImGui::TextDisabled("Значения освещения действуют до выхода и в файл не пишутся");
    DrawGBufferViewSelection();
}
