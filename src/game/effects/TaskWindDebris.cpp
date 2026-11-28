#include "game/effects/TaskWindDebris.h"

#include "core/KingRand.h"
#include "game/core/TheGame.h"
#include "game/effects/AEffects.h"
#include "game/effects/EffectRandom.h"
#include "game/effects/particles/WindLeafParticle.h"
#include "game/tasks/TaskManager.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/weather/WeatherGlobals.h"
#include "graphics/GfxSurface.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"
#include "math/dVector3.h"

#include <stddef.h>

namespace {

// (to - from) * t + from, без округления до float
double Lerp(float from, float to, float t) {
    return (static_cast<double>(to) - from) * t + from;
}

double RandUnit() {
    return VisualRand() * static_cast<double>(kKingRandScale);
}

float RandUnitF() {
    return VisualRand() * kKingRandScale;
}

} // namespace

TaskWindDebris::TaskWindDebris(TheGame* game)
    : Task(kTaskIdEffects, "CWindDebris") {
    mTheGame = game;
    game->mTaskManager.Add(this);
    Task::Activate(1);
}

TaskWindDebris::~TaskWindDebris() {
    if (gTaskWindDebris == this) {
        gTaskWindDebris = nullptr;
    }
}

void TaskWindDebris::Process() {
    RGB* const c = &mTheGame->pGraphicsData->GetPalette()->mColors[249];
    c->r         = DaylightGrayChannel();
    c->g         = DaylightGrayChannel();
    c->b         = DaylightGrayChannel();

    if (gViewerInstance && gViewerInstance->mAttachedVehicle && !gEffectsFrozen) {
        const float wind      = gWeatherTask->mWindStrength;
        const Vector3 windVec = gWorldFront * wind;

        Vehicle* const vehicle = gViewerInstance->mAttachedVehicle;
        uint32 wheel           = 0;
        while (wheel < 4 && !vehicle->mNetVehIn.mSupportOnSolid[wheel]) {
            ++wheel;
        }
        if (wheel != 4) {
            // Сначала поза машины, затем mBodyMatrixInv
            const Matrix bodyInv  = vehicle->GetTask()->mBodyMatrixInv;
            const Vector3 origin  = bodyInv.TransformPoint(vehicle->GetTaskPosMatrix().TransformPoint(vehicle->mNetVehIn.mContactPoints[wheel]));
            const Vector3 forward = Matrix::RotationZ(static_cast<float>(mTheGame->mYawCurrent)).TransformPoint(gWorldFront);

            // Ясно: листья и пыль. NaN ветра или облачности - мимо
            if (wind > 5.0f && !(gWeatherTask->GetCloudiness(0.0) >= 0.7)) {
                const double tRaw = (static_cast<double>(wind) - 5.0f) * 0.07692308f;
                float t           = static_cast<float>(tRaw);
                // NaN уходит в ноль
                if (tRaw > 1.0) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                // Выброс при !(t * 0.5 >= r): с ростом ветра реже
                if (!(t * 0.5 >= RandUnit())) {
                    const int32 count = static_cast<int32>(Lerp(3.0f, 1.0f, t));
                    const float size  = static_cast<float>(Lerp(0.2f, 0.25f, t));
                    const float r1    = RandUnitF();
                    const float r2    = RandUnitF();

                    const Vector3 lift     = gWorldUp * 0.25f;
                    const Vector3 velocity = (dVector3(windVec) * (RandUnit() + 1.0f)).ToVector3() + lift;

                    const Vector3 right = Matrix::RotationZ(-0.79f).TransformPoint(forward) * 42.0f + origin;
                    const Vector3 left  = Matrix::RotationZ(0.79f).TransformPoint(forward) * 42.0f + origin;

                    const float flutterSpin = static_cast<float>((RandUnit() - r1) * 12.56f);
                    const float speed       = r2 * 2.5f;
                    const Vector3 pos       = RandomPointInTriangle(&origin, &left, &right);
                    EmitWindDebris(&pos, &gWorldFront, &velocity, speed, count, size, flutterSpin, 1, 1);
                }
            }

            // Непогода: мокрый мусор. NaN - мимо
            if (wind > 2.0f && gWeatherTask->GetCloudiness(0.0) > 0.7) {
                const double tRaw = (static_cast<double>(wind) - 2.0f) * 0.5f;
                float t           = static_cast<float>(tRaw);
                // Нижнего клампа нет
                if (tRaw > 1.0) {
                    t = 1.0f;
                }
                if (!(t * 0.5 >= RandUnit())) {
                    const int32 count = static_cast<int32>(Lerp(3.0f, 1.0f, t));
                    const float size  = static_cast<float>(Lerp(0.075f, 0.15f, t));
                    const float r1    = RandUnitF();
                    const float r2    = RandUnitF();

                    const Vector3 lift = gWorldUp * 0.1f;
                    const float r3     = RandUnitF();

                    const float flutterSpin = static_cast<float>((RandUnit() - r1) * 6.28f);
                    const float speed       = r2 * 2.5f;
                    const Vector3 velocity  = windVec * static_cast<float>(static_cast<double>(r3) * 1.5f + 1.0f) + lift;

                    const Vector3 right = Matrix::RotationZ(-0.79f).TransformPoint(forward) * 10.0f + origin;
                    const Vector3 left  = Matrix::RotationZ(0.79f).TransformPoint(forward) * 10.0f + origin;

                    const Vector3 pos = RandomPointInTriangle(&origin, &left, &right);
                    EmitWindDebris(&pos, &gWorldFront, &velocity, speed, count, size, flutterSpin, 1, 0);
                }
            }
        }
    }

    AddNodeToManager(1);
}
