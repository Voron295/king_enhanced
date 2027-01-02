#include "game/tasks/viewer/Viewer.h"

#include "core/GameApp.h"
#include "core/KingRand.h"
#include "core/Log.h"
#include "core/TruckConfig.h"
#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/core/TheGame.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/tech/TechData.h"
#include "input/FeedbackSettings.h"
#include "input/InputDevices.h"
#include "io/FfbBounce.h"
#include "io/FfbConstant.h"
#include "io/FfbOffRoad.h"
#include "io/FfbResistOnMove.h"
#include "io/FfbToCenter.h"
#include "io/GamepadRumble.h"
#include "io/Joystick.h"
#include "math/EngineAxes.h"

#include <cmath>
#include <cstdio>

// 0x678788 - прошлая частота вибрации offRoad
static float gOffRoadFfbFrequency = 1.0f;

namespace {

void LogFfb(const char* format, double a) {
    if (gPrintJoy) {
        char buf[0x100];
        std::sprintf(buf, format, a);
        WriteWarnLog(buf);
    }
}

void LogFfb(const char* text) {
    if (gPrintJoy) {
        WriteWarnLog(text);
    }
}

} // namespace

int32 Viewer::UpdateFfbPause(CarVBase* car) {
    int32 ffbGate = car->mCabState.mAnalogSteering == 1;
    if (gPrintJoy) {
        ffbGate = 1;
    }
    if (car->mCurrentWheelAtLimit[0] && car->mCurrentWheelAtLimit[1]) {
        if (mFfbActive == 1) {
            if (gFfbToCenter) {
                gFfbToCenter->Stop();
            }
            LogFfb("dief_Center 0 0");
            if (gFfbResistOnMove) {
                gFfbResistOnMove->Stop();
            }
            LogFfb("dief_Resist 0 ");
            if (gFfbDriftage) {
                gFfbDriftage->Stop();
            }
            LogFfb("dief_Driftage 0 ");
            if (gFfbSteerDamage) {
                gFfbSteerDamage->Stop();
            }
            LogFfb("dief_SteerDamage 0 ");
            if (gFfbOffRoad) {
                gFfbOffRoad->Stop();
            }
            LogFfb("dief_offRoad 0 0 0 ");
            if (gFfbBounce) {
                gFfbBounce->Stop();
            }
            LogFfb("dief_Bounce 0 0 ");
            joySendFFBCommand(kFfbCommandPause);
            mFfbActive = 0;
        }
    } else if (mFfbActive == 0) {
        joySendFFBCommand(kFfbCommandContinue);
        mFfbActive = 1;
    }
    return ffbGate;
}

// Самоцентрирование, сопротивление, увод руля по контактам передних колёс и
// повреждение рулевого.
void Viewer::UpdateSteeringFfb(Vehicle* veh, CarVBase* car, int32 ffbGate, float invFrameDt) {
    if (!gInputDevicesReady || !mFfbActive) {
        return;
    }
    const float grip = (float)((0.0 + car->mCurrentWheelGrip[0] + car->mCurrentWheelGrip[1]) * 0.5);
    if (!ffbGate) {
        return;
    }
    const float lateral = car->mCurrentForwardSpeed;

    if (gFfbToCenter) {
        const double wanted = (double)lateral * grip * 0.1;
        float centering     = (float)wanted;
        if (wanted > grip) {
            centering = grip;
        }
        if (centering > 1.0f) {
            centering = 1.0f;
        }
        const int32 steer = car->SteerIndex();
        float side        = 0.0f;
        if (steer > 0) {
            side = 0.2f;
        } else if (steer < 0) {
            side = -0.2f;
        }
        if (steer == car->SteerIndexCount()) {
            side = 0.5f;
        }
        if (steer == -car->SteerIndexCount()) {
            side = -0.5f;
        }
        // Только упорядоченное >
        if (centering > 0.025) {
            gFfbToCenter->SetCentering(centering * gFeedbackSettings.WheelGain(), side);
            if (gPrintJoy) {
                char buf[0x100];
                std::sprintf(buf, "dief_Center %f %f", (double)centering, (double)side);
                WriteWarnLog(buf);
            }
        } else {
            gFfbToCenter->Stop();
            LogFfb("dief_Center 0 0");
        }
    }

    if (gFfbResistOnMove) {
        const double wanted = (10.0f - (double)lateral) * grip * 0.1;
        float resist        = (float)wanted;
        if (wanted > grip) {
            resist = grip;
        }
        if (resist > 1.0) {
            resist = 1.0f;
        }
        if (resist > 0.05) {
            gFfbResistOnMove->SetGain(resist * gFeedbackSettings.WheelGain());
            LogFfb("dief_Resist %f ", resist);
        } else {
            gFfbResistOnMove->Stop();
            LogFfb("dief_Resist 0 ");
        }
    }

    // Вибрации геймпада нужен увод без случайных толчков
    const bool rumble = GamepadRumble::IsAvailable();
    if (gFfbDriftage || rumble) {
        // Направление "вперёд" колёс 0/1 на плоскости контакта не считается: результат не нужен.
        const Matrix pose    = veh->GetTask()->GetPosMatrix();
        const Matrix prevInv = veh->GetTask()->GetPrevPosMatrixInverse();
        const Matrix delta   = pose * prevInv;
        float px, py, pz, rx, ry, rz;
        delta.GetPosAndRot(&px, &py, &pz, &rx, &ry, &rz);
        const Matrix prev       = veh->GetTask()->GetPrevPosMatrix();
        const Vector3 velocity  = (pose.pos - prev.pos) * invFrameDt;
        Vector3 angularVelocity = {-ry, rz, rx};
        angularVelocity *= invFrameDt;

        // скорость точки контакта, касательная к плоскости контакта, на синус угла увода
        auto slipDrift = [&](int32 i) {
            const WheelContact& wheel   = car->mCurrentWheels[i];
            const Vector3 lever         = pose.TransformDir(car->mCurrentWheelBasePos[i].Cross(angularVelocity));
            const Vector3 pointVelocity = lever + velocity;
            const Vector3& normal       = wheel.mContactNormal;
            const Vector3 tangent       = normal.Cross(pointVelocity).Cross(normal);
            return tangent.Length() * std::sin((double)car->mCurrentWheelSlipAngle[i]);
        };
        const TechData& tech = gTechData[car->mTechId];
        double total         = 0.0;
        for (int32 i = 0; i < 2; ++i) {
            if (car->mCurrentWheels[i].mHasContact && !car->mCurrentWheelAtLimit[i]) {
                total += (double)car->mCurrentSuspTravel[i] * 2.0 / tech.mSuspension[i] * slipDrift(i);
            }
        }

        if (veh->GetTask()->mStepContactKinds != 0) {
            total = total / (std::fabs(total) + 0.15);
        } else {
            total *= 0.03;
        }
        const double scaled = total * grip;
        float steer         = (float)scaled;
        if (scaled > grip) {
            steer = grip;
        }
        if (steer > 1.0) {
            steer = 1.0f;
        }
        // NaN уходит в нижнюю границу
        if (!(steer >= -grip)) {
            steer = -grip;
        }
        if (!(steer >= -1.0)) {
            steer = -1.0f;
        }

        float overtravel = 0.0f;
        if (car->mSuspOvertravelLog) {
            overtravel = (float)car->mSuspOvertravelLog;
        }
        mSteerDriftFilter.AddVal(overtravel, "_Viewer::make_sounds: filterSteerBach#1");
        double filtered = mSteerDriftFilter.Calculate();
        if (filtered > 1.0f) {
            filtered = 1.0;
        } else if (!(filtered >= -1.0f)) {
            filtered = -1.0;
        }
        if (rumble) {
            gGamepadRumble.SetSlip(steer);
            gGamepadRumble.SetBump((float)filtered);
        }

        // Мелкие толчки на дороге (материал 1 под передним колесом): толчок
        // случайного знака, когда пробег колеса превысил случайный порог.
        if (gFfbDriftage) {
            steer = (float)(filtered * gFeedbackSettings.road + steer * gFeedbackSettings.slip);

            int32 roadWheels = 0;
            for (int32 i = 0; i < 2; ++i) {
                const WheelContact& wheel = car->mCurrentWheels[i];
                const ShapeParams* hit    = wheel.mStoredHit.mHitShapeParams;
                if (wheel.mHasContact && hit && hit->mFlags == 1 && hit->mParam == 1 && !car->mCurrentWheelAtLimit[i]) {
                    ++roadWheels;
                }
            }
            float noise = 0.0f;
            if (roadWheels) {
                const double dt = mGameInstance->mGlobalRate;
                for (int32 k = 0; k < 4; ++k) {
                    mDriftNoiseTravel[k] = (float)(dt * car->mCurrentPlanarSpeed + mDriftNoiseTravel[k]);
                }
                const double s              = std::sqrt(std::sqrt((double)car->mCurrentPlanarSpeed + 1.0f));
                mDriftNoiseIntervalScale[0] = (float)(s * 3.0f);
                mDriftNoiseIntervalBase[0]  = (float)s;
                mDriftNoiseIntervalScale[1] = (float)(s * 5.0f);
                mDriftNoiseIntervalBase[1]  = (float)(s * 15.0f);
                mDriftNoiseIntervalScale[2] = (float)(s * 20.0);
                mDriftNoiseIntervalBase[2]  = (float)(s * 10.0);
                mDriftNoiseIntervalScale[3] = (float)(s * 50.0);
                mDriftNoiseIntervalBase[3]  = (float)(s * 10.0);
                for (int32 k = 0; k < 2; ++k) {
                    // Только упорядоченное >
                    if (!(mDriftNoiseTravel[k] > mDriftNoiseInterval[k])) {
                        continue;
                    }
                    mDriftNoiseTravel[k] = 0.0f;
                    double interval      = ((double)VisualRand() * kKingRandScale + 1.0) * 0.5;
                    if (car->mCurrentPlanarSpeed > 0.01) {
                        interval /= car->mCurrentPlanarSpeed * 0.1;
                    } else {
                        interval = 10.0f;
                    }
                    mDriftNoiseInterval[k] = (float)(interval * mDriftNoiseIntervalScale[k] + mDriftNoiseIntervalBase[k]);
                    double kick            = (double)VisualRand() * kKingRandScale - 0.5;
                    // Ноль и NaN - отрицательный толчок
                    if (kick > 0.0f) {
                        kick += 1.0;
                    } else {
                        kick -= 1.0;
                    }
                    noise = (float)(kick * mDriftNoiseAmplitude[k] + noise);
                }
            }

            const double withNoise = noise * gFeedbackSettings.road + steer;
            steer                  = (float)withNoise;
            if (withNoise > 1.0) {
                steer = 1.0f;
            }
            if (!(steer >= -1.0)) {
                steer = -1.0f;
            }
            steer *= (float)gFeedbackSettings.strength;
            if (std::fabs((double)steer) > 0.02) {
                gFfbDriftage->SetForce(steer);
                LogFfb("dief_Driftage %f ", steer);
            } else {
                gFfbDriftage->Stop();
                LogFfb("dief_Driftage 0 ");
            }
        }
    }

    if (gFfbSteerDamage) {
        // Отрицательная сила не применяется никогда - нижней границы нет.
        float damage      = 0.0f;
        const int32 steer = car->SteerIndex();
        if (steer != 0) {
            const double wanted = (double)steer / (car->SteerIndexCount() - 1) * lateral * 0.1;
            damage              = (float)wanted;
            if (wanted > 0.5) {
                damage = 0.5f;
            }
        }
        if (damage > 0.05) {
            gFfbSteerDamage->SetForce(damage * gFeedbackSettings.WheelGain());
            LogFfb("dief_SteerDamage %f ", damage);
        } else {
            gFfbSteerDamage->Stop();
            LogFfb("dief_SteerDamage 0 ");
        }
    }
}

// Частота вибрации растёт со скоростью и раз в полпериода случайно сдвигается
// не меньше чем на 40% от прошлой; смещение - сторона колеса в упоре.
int32 Viewer::UpdateOffRoadFfb(CarVBase* car, int32 ffbGate, float stonesVolume) {
    if (!ffbGate || !gInputDevicesReady || !mFfbActive) {
        return 0;
    }
    float magnitude   = 0.2f;
    int32 stoneWheels = 0;
    for (int32 i = 0; i < 2; ++i) {
        const WheelContact& wheel = car->mCurrentWheels[i];
        const ShapeParams* hit    = wheel.mStoredHit.mHitShapeParams;
        if (!wheel.mHasContact || !hit || hit->mFlags != 1) {
            continue;
        }
        if (hit->mParam == 6) {
            magnitude = (float)(stonesVolume * 0.4);
            ++stoneWheels;
        } else if (hit->mParam == 2) {
            magnitude = (float)(stonesVolume * 0.5);
        }
    }
    if (GamepadRumble::IsAvailable()) {
        gGamepadRumble.SetOffRoad(magnitude);
    }
    if (!gFfbOffRoad) {
        return 0;
    }

    const double speed   = std::fabs((double)car->mCurrentPlanarSpeed);
    const float baseFreq = (float)(speed * 15.0 / (speed + 15.0));
    int32 side           = -1;
    if (!car->mCurrentWheelAtLimit[0]) {
        side = car->mCurrentWheelAtLimit[1] != 0;
    }
    const float offset = (float)side;
    double frequency;
    // NaN тоже начинает новый период
    if (!(0.5 / baseFreq >= mGameInstance->mTimePassed - mOffRoadFfbTime)) {
        mOffRoadFfbTime = (float)mGameInstance->mTimePassed;
        double candidate;
        // Повтор, пока сдвиг меньше 40%; NaN выходит
        do {
            candidate = ((double)VisualRand() * kKingRandScale * 1.5 + 0.5) * baseFreq;
        } while (gOffRoadFfbFrequency * 0.4 > std::fabs(candidate - gOffRoadFfbFrequency));
        gOffRoadFfbFrequency = (float)candidate;
    }
    frequency = gOffRoadFfbFrequency;
    for (int32 i = 0; i < stoneWheels; ++i) {
        frequency *= 1.1;
    }
    const float vibration = (float)frequency;
    gFfbOffRoad->SetVibration(magnitude * gFeedbackSettings.RoadGain(), offset * gFeedbackSettings.RoadGain(), vibration);
    if (gPrintJoy) {
        char buf[0x100];
        std::sprintf(buf, "dief_offRoad %f %f %f ", (double)magnitude, (double)offset, (double)vibration);
        WriteWarnLog(buf);
    }
    return 1;
}

void Viewer::StopOffRoadFfb(int32 ffbGate, int32 vibrating) {
    if (ffbGate && !vibrating && gFfbOffRoad && gInputDevicesReady && mFfbActive) {
        gFfbOffRoad->Stop();
        LogFfb("dief_offRoad 0 0 0 ");
    }
}

// Толчок от удара: сила - последний взведённый слот кольца, знак - по стороне
// суммарной точки удара в системе бокса.
int32 Viewer::UpdateBounceFfb(Vehicle* veh, int32 ffbGate, int32 anyImpact) {
    const bool rumble = GamepadRumble::IsAvailable();
    if (!gInputDevicesReady || !mFfbActive || !ffbGate || !(gFfbBounce || rumble) || !anyImpact) {
        return 0;
    }
    Vector3 impact = gZeroVector;
    float force    = 0.0f;
    for (int32 i = 0; i < Vehicle::kImpactSlotCount; ++i) {
        if (veh->mImpactEventActive[i]) {
            force = veh->mImpactEventStrengths[i];
            impact += veh->GetTask()->mBoxPosMatrixInv.TransformPoint(veh->mImpactEventPoints[i]) * force;
        }
    }
    // Только упорядоченное >
    if (!(force > 0.1)) {
        return 0;
    }
    if (force > 1.0f) {
        force = 1.0f;
    }
    if (impact.x > 0.0f) {
        force = -force;
    }
    const float duration = (float)(std::fabs(force * 0.2) + 0.1);
    if (rumble) {
        gGamepadRumble.Impact(force, duration);
    }
    if (!gFfbBounce) {
        return 0;
    }
    gFfbBounce->Play(force * gFeedbackSettings.ImpactGain(), duration);
    if (gPrintJoy) {
        char buf[0x100];
        std::sprintf(buf, "dief_Bounce %f %f ", (double)force, (double)duration);
        WriteWarnLog(buf);
    }
    return 1;
}

// Только при gPrintJoy: статусы эффектов и параметры толчка в warn-лог.
void Viewer::DumpFfbState(int32 bounced) {
    if (mFfbActive) {
        if (!gPrintJoy) {
            return;
        }
        if (!bounced) {
            WriteWarnLog("dief_Bounce 0 0 ");
        }
    }
    if (!gPrintJoy) {
        return;
    }
    char buf[0x100];
    uint32 status  = 0;
    auto logStatus = [&](FfbEffect* effect, const char* format) {
        if (effect) {
            effect->GetStatus(&status);
            std::sprintf(buf, format, status, effect->IsStarted());
            WriteWarnLog(buf);
        }
    };
    logStatus(gFfbToCenter, "  ffstatus_Center %d ");
    logStatus(gFfbResistOnMove, "  ffstatus_Resist %d ");
    logStatus(gFfbDriftage, "  ffstatus_Driftage %d ");
    logStatus(gFfbSteerDamage, "  ffstatus_SteerDamage %d ");
    if (!gFfbBounce) {
        return;
    }
    logStatus(gFfbBounce, "  ffstatus_Bounce %d %d");

    platform::FfbEffectReport report {};
    gFfbBounce->GetReport(&report);

    std::sprintf(buf, "ffpB_flag %d 0x%X", report.mFlags, report.mFlags);
    WriteWarnLog(buf);
    std::sprintf(buf, "ffpB_Duration %f ", report.mDurationUs * 1e-6);
    WriteWarnLog(buf);
    std::sprintf(buf, "ffpB_SPeriod %f ", report.mSamplePeriodUs * 1e-6);
    WriteWarnLog(buf);
    std::sprintf(buf, "ffpB_Gain %f ", report.mGain * 0.0001);
    WriteWarnLog(buf);
    if (report.mHasEnvelope) {
        std::sprintf(buf, "ffpB_envelope %f %f %f %f ", report.mAttackLevel * 0.0001, report.mAttackTimeUs * 1e-6, report.mFadeLevel * 0.0001, report.mFadeTimeUs * 1e-6);
    } else {
        std::sprintf(buf, "ffpB_envelope %d %d %d %d ", -1, -1, -1, -1);
    }
    WriteWarnLog(buf);
    std::sprintf(buf, "ffpB_StartDelay %f ", static_cast<double>(report.mStartDelayUs) * 1e-6);
    WriteWarnLog(buf);
    std::sprintf(buf, "ffpB_NumAxes %d ", report.mNumAxes);
    WriteWarnLog(buf);
    std::sprintf(buf, "ffpB_rgdwAxes %d", report.mAxis0);
    WriteWarnLog(buf);
    std::sprintf(buf, "ffpB_rglDirection %d", report.mDirection0);
    WriteWarnLog(buf);
    if (report.mHasPeriodic) {
        std::sprintf(buf,
            "ffpB_TSpecPar  %f %f %f %f",
            report.mMagnitude * 0.0001,
            report.mPeriodUs * 1e-6,
            report.mPhase * 2.7778549404150115e-05,
            report.mOffset * 0.0001);
    } else {
        std::sprintf(buf, "ffpB_TSpecPar 0 0 0 0 0");
    }
    WriteWarnLog(buf);
}
