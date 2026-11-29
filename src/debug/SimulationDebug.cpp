#include "debug/DebugPanel.h"
#include "game/core/SimulationTuning.h"
#include "third_party/imgui/imgui.h"

void DrawSimulationSection() {
    ImGui::SeparatorText("Постоянный шаг расчёта");
    gSimulationTuning.DrawUi();
    ImGui::TextDisabled("Постоянный шаг включает ключ simulation.fixedStep в config/settings.json; правки действуют со следующего кадра");
}
