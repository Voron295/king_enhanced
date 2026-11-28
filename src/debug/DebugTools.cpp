#include "debug/DebugTools.h"

#include "debug/DebugPanel.h"
#include "third_party/imgui/imgui.h"

namespace {

DebugTool sTools[] = {
    {"Габариты физики машин", false, DrawVehicleDebug},
    {"Сетевая сессия", false, DrawNetDebug},
};

} // namespace

std::span<DebugTool> GetDebugTools() {
    return sTools;
}

void DrawToolsSection() {
    for (DebugTool& tool : GetDebugTools()) {
        ImGui::Checkbox(tool.mName, &tool.mEnabled);
    }
}
