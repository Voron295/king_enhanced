#include "game/core/DashBacklight.h"

#include "core/UserSettings.h"
#include "game/core/CabLightSettings.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "graphics/scene3d/Scene3D.h"
#include "math/SmoothStep.h"

#include <algorithm>

namespace dashbacklight {

void Begin(const Viewer& viewer, float sunLight, double sunHeight) {
    const Vehicle* const vehicle = viewer.mAttachedVehicle;
    const CabLightSettings& s    = gCabLightSettings;
    float strength               = 0.0f;
    if (gGraphicsQuality.dashBacklight && vehicle && vehicle->mHeadlightMode != Vehicle::kHeadlightsOff) {
        // Лампы приборов теряются в дневном свете, но светят в сумерки, в грозу и в тоннеле
        const float sun  = SmoothStep(s.backlightSunDim, s.backlightSunFull, sunLight);
        const float dusk = SmoothStep(0.0f, s.backlightDuskEnd, static_cast<float>(sunHeight));
        strength         = s.backlight * (1.0f - (1.0f - s.backlightDayShare) * sun * dusk);
    }
    // Без подсветки константы остаются нулевыми, как в оригинале
    const float tint[4]   = {s.backlightTint[0], s.backlightTint[1], s.backlightTint[2], std::max(strength, 0.0f)};
    const float params[4] = {s.backlightGlow, s.backlightLamp, s.needleGlow, 0.0f};
    gScene3D.SetBacklight(tint, params);
}

void End() {
    const float tint[4] {};
    const float params[4] {};
    gScene3D.SetBacklight(tint, params);
}

} // namespace dashbacklight
