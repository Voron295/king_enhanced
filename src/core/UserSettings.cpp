#include "core/UserSettings.h"

UserSettings gUserSettings;
DisplaySettings& gDisplaySettings               = gUserSettings.graphics.display;
GraphicsQualitySettings& gGraphicsQuality       = gUserSettings.graphics.quality;
ShadowUserSettings& gShadowUserSettings         = gUserSettings.graphics.shadows;
ReflectionUserSettings& gReflectionUserSettings = gUserSettings.graphics.reflections;
CameraSettings& gCameraSettings                 = gUserSettings.camera;
TrafficSettings& gTrafficSettings               = gUserSettings.traffic;
CareerSettings& gCareerSettings                 = gUserSettings.career;
EffectsUserSettings& gEffectsUserSettings       = gUserSettings.effects;
HudSettings& gHudSettings                       = gUserSettings.hud;
ControlsSettings& gControlsSettings             = gUserSettings.controls;
AxisSettings& gAxisSettings                     = gUserSettings.axes;
FeedbackSettings& gFeedbackSettings             = gUserSettings.feedback;
NetSettings& gNetSettings                       = gUserSettings.net;

UserSettings UserSettings::MakeBaseline() const {
    UserSettings base;
    // Отсчёт SSR - умолчание уровня игрока; сам уровень сравнивается с умолчанием
    const auto quality = graphics.reflections.quality;
    if (quality < ReflectionUserSettings::Quality::Count) {
        base.graphics.reflections.ssr = ReflectionUserSettings::kQualitySsr[static_cast<size_t>(quality)];
    }
    return base;
}
