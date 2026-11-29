#include "debug/DebugPanel.h"
#include "game/vehicle/PhysicsSettings.h"
#include "third_party/imgui/imgui.h"

void DrawPhysicsSection() {
    ImGui::SeparatorText("Удары машин");
    gPhysicsSettings.DrawUi();
}
