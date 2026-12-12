#include "game/vehicle/CarShowOverlay.h"

#include "core/GameApp.h"
#include "game/core/TheGame.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/carv/Car_V.h"
#include "graphics/Renderer.h"
#include "io/Ini.h"
#include "math/EngineAxes.h"

#include <cstring>

// 0x672980 - кэш ключа carshow: -1 - ещё не прочитан, 0 - выключен, 1 - включен
static int32 gCarShowState = -1;

void DrawCarShowOverlay(Vehicle* veh, const RenderView& view) {
    if (gCarShowState == -1) {
        char value[80];
        IniReadString("EFFECTS", "carshow", "off", value, 0x32, gGameApp.mConfigFileName);
        if (std::strcmp(value, "on") != 0) {
            gCarShowState = 0;
            return;
        }
        gCarShowState = 1;
    } else if (gCarShowState == 0) {
        return;
    }

    if (view.IsSideEffectFree()) {
        return;
    }
    Renderer* const renderer = gViewProvider->mRenderer;
    Car_V* const cv          = static_cast<Car_V*>(veh->mCarData);
    Vector3 pos              = veh->GetTaskPosMatrix().pos;

    const Vector3 throttleTop = pos + gWorldUp * cv->mCabState.mThrottleInput;
    renderer->DrawLine3D(pos + gWorldRight, throttleTop + gWorldRight, 5);
    const Vector3 brakeBottom = pos - gWorldUp * cv->mCabState.mBrakeInput;
    renderer->DrawLine3D(pos + gWorldRight, brakeBottom + gWorldRight, 7);

    if (cv->mAiLaneFlags & Car_V::kAiBlocked) {
        renderer->DrawLine3D(pos, pos + (gWorldUp + gWorldUp), 7);
        return;
    }
    // NaN уходит в лесенку
    if (cv->mAiStopDistance > 0.0) {
        renderer->DrawLine3D(pos, pos + (gWorldUp + gWorldUp), 5);
        return;
    }

    for (int32 i = 2; i < 10; ++i) {
        if (i >= cv->mAiStepCount + 4) {
            break;
        }
        const Vector3 top = pos + gWorldUp * 0.7f;
        renderer->DrawLine3D(pos, top, (cv->mAiTrafficMask & (1 << i)) ? 5 : 6);
        if (cv->mAiLaneSlot + 4 == i) {
            renderer->DrawLine3D(top, top + gWorldUp * 0.3f, 7);
        }
        if (i == 4) {
            renderer->DrawLine3D(pos, pos + gWorldRight * 0.5f, 4);
            renderer->DrawLine3D(pos, pos + gWorldFront * 0.5f, 4);
        }
        pos += gWorldUp;
    }
}
