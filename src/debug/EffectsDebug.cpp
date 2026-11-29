#include "debug/DebugPanel.h"
#include "game/effects/DustSettings.h"
#include "game/vehicle/ClodSettings.h"
#include "third_party/imgui/imgui.h"

void DrawEffectsSection() {
    ImGui::SeparatorText("Пыль из-под колёс");
    gDustSettings.DrawUi();
    ImGui::TextDisabled("Новые клубы - с новыми значениями, живые доживают с прежними");
    ImGui::SeparatorText("Комья грязи из-под колёс");
    gClodSettings.DrawUi();
}
