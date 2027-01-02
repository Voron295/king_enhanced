#include "debug/DebugTools.h"

#include "core/Log.h"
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
    ImGui::SeparatorText("Отчёт об ошибке");
    if (ImGui::Button("Фатальная ошибка")) {
        LogError("Debug panel");
    }
    ImGui::SameLine();
    if (ImGui::Button("Падение")) {
        *static_cast<volatile int32*>(nullptr) = 0;
    }
}
