#include "debug/DebugPanel.h"

#include "third_party/imgui/imgui.h"

namespace {

struct DebugPanelSection {
    const char* mTitle;
    void (*mDraw)();
};

const DebugPanelSection kSections[] = {
    {"Погода", DrawWeatherSection},
    {"Рендер", DrawRenderSection},
    {"Свет", DrawLightSection},
    {"Фары", DrawHeadlightSection},
    {"Тени", DrawShadowSection},
    {"Отражения", DrawReflectionSection},
    {"Эффекты", DrawEffectsSection},
    {"Камера", DrawCameraSection},
    {"Расчёт мира", DrawSimulationSection},
    {"Игрок", DrawUserSettingsSection},
    {"Машина", DrawPlayerVehicleSection},
    {"Инструменты", DrawToolsSection},
};

int32 sSelected = 0;

} // namespace

void DrawDebugPanel(bool* open, ImFont* font) {
    if (font) {
        ImGui::PushFont(font);
    }
    ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(1000.0f, 660.0f), ImGuiCond_FirstUseEver);
    if (ImGui::Begin("Отладка###DebugPanel", open, ImGuiWindowFlags_NoMove)) {
        ImGui::BeginChild("##sections", ImVec2(ImGui::GetFontSize() * 8.0f, 0.0f), ImGuiChildFlags_Borders);
        for (int32 i = 0; i < static_cast<int32>(ARRAY_SIZE(kSections)); ++i) {
            if (ImGui::Selectable(kSections[i].mTitle, sSelected == i)) {
                sSelected = i;
            }
        }
        ImGui::EndChild();
        ImGui::SameLine();
        ImGui::BeginChild("##content");
        kSections[sSelected].mDraw();
        ImGui::EndChild();
    }
    ImGui::End();
    if (font) {
        ImGui::PopFont();
    }
}
