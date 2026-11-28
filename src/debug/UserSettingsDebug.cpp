#include "core/UserSettings.h"

#include "debug/DebugPanel.h"
#include "third_party/imgui/imgui.h"

void DrawUserSettingsSection() {
    ImGui::TextDisabled("Выбор игрока - config/settings.json; вывод и освещение действуют со следующего запуска");
    gUserSettings.DrawUi();
}
