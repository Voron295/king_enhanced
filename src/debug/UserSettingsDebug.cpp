#include "core/UserSettings.h"

#include "debug/DebugPanel.h"
#include "graphics/frame/ReflectionSettings.h"
#include "graphics/frame/ShadowSettings.h"
#include "third_party/imgui/imgui.h"

void DrawUserSettingsSection() {
    ImGui::TextDisabled("Выбор игрока - config/settings.json; вывод и освещение действуют со следующего запуска");
    const auto shadowQuality     = gShadowUserSettings.quality;
    const auto reflectionQuality = gReflectionUserSettings.quality;
    gUserSettings.DrawUi();
    if (gShadowUserSettings.quality != shadowQuality) {
        gShadowSettings.SelectPreset();
    }
    if (gReflectionUserSettings.quality != reflectionQuality) {
        gReflectionSettings.SelectPreset();
    }
}
