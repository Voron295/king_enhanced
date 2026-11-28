#include "game/tasks/viewer/Viewer.h"

#include "core/GameApp.h"
#include "core/Log.h"
#include "core/TruckConfig.h"
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockRef.h"
#include "game/blocks/BlockSpace.h"
#include "game/core/CabChan.h"
#include "game/core/ScreenElement.h"
#include "game/core/TheGame.h"
#include "game/vehicle/Tractor.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/VehicleNodes.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/copter/VehicleCopterData.h"
#include "graphics/GfxSurface.h"
#include "ui/Font.h"
#include "ui/sprite/Sprite.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {

// 0x6D210C - гейт "скорость на приборе = предел текущей передачи"; писателей нет, всегда ноль.
const int32 gHudShowGearTopSpeed = 0;

// Перевод скорости и пробега в мили: 1.0 при gUseKmph, иначе 0.606796.
double HudUnitScale() {
    return gUseKmph ? 1.0 : 0.606796;
}

// 0x53E750 - дамп всех машин в warn-лог (gConfTraceVeh > 1).
void DumpAllVehicles() {
    if (!gTheGame || !gViewerInstance) {
        return;
    }
    char text[200];
    OpenWarnLog();
    WriteWarnLogRaw("\n\n=======================================================");
    std::sprintf(text, "\nGlobalTIME=%f frame=%d dt=%f", gTheGame->mTimePassed, gTheGame->mTaskManager.mTickCount, gTheGame->mGlobalRate);
    WriteWarnLogRaw(text);

    const Matrix viewer = gViewerInstance->mCameraWorldMatrix;
    std::sprintf(text, "\n   Viewer_OM=\n     %10f %10f %10f ", viewer.right.x, viewer.right.y, viewer.right.z);
    WriteWarnLogRaw(text);
    std::sprintf(text, "\n     %10f %10f %10f ", viewer.front.x, viewer.front.y, viewer.front.z);
    WriteWarnLogRaw(text);
    std::sprintf(text, "\n     %10f %10f %10f ", viewer.up.x, viewer.up.y, viewer.up.z);
    WriteWarnLogRaw(text);
    std::sprintf(text, "\n     %10f %10f %10f ", viewer.pos.x, viewer.pos.y, viewer.pos.z);
    WriteWarnLogRaw(text);

    int32 count = 0;
    for (ListItem* link = gVehicleListHead; link; link = link->mNext) {
        Vehicle* const veh   = VehicleFromLink(link);
        MovingBox* const box = veh->GetTask();
        std::sprintf(text, "\n\nVEHICLE=%s (%08X) frame=%d ", static_cast<BlockAnmObj*>(veh)->mModel->mName, static_cast<uint32>(reinterpret_cast<uintptr_t>(veh)), box->mRunCount);
        WriteWarnLogRaw(text);
        if (box->mIsViewerAttached) {
            WriteWarnLogRaw("  (VIP)");
        }
        std::sprintf(text, "\n   room=%s", box->GetBlock()->mName);
        WriteWarnLogRaw(text);

        const Matrix pose = box->GetPosMatrix();
        std::sprintf(text, "\n   M=%10f %10f %10f ", pose.right.x, pose.right.y, pose.right.z);
        WriteWarnLogRaw(text);
        std::sprintf(text, "\n     %10f %10f %10f ", pose.front.x, pose.front.y, pose.front.z);
        WriteWarnLogRaw(text);
        std::sprintf(text, "\n     %10f %10f %10f ", pose.up.x, pose.up.y, pose.up.z);
        WriteWarnLogRaw(text);
        std::sprintf(text, "\n     %10f %10f %10f ", pose.pos.x, pose.pos.y, pose.pos.z);
        WriteWarnLogRaw(text);

        const Vector3 v      = box->mVelocity;
        const Matrix inverse = box->GetPoseInverse();
        std::sprintf(text, "\n   iVy=%f", inverse.TransformDir(v).y);
        WriteWarnLogRaw(text);
        std::sprintf(text, "\n   V=%10f %10f %10f ", v.x, v.y, v.z);
        WriteWarnLogRaw(text);
        const Vector3 w = box->mAngularVelocity;
        std::sprintf(text, "\n   iW=%10f %10f %10f ", w.x, w.y, w.z);
        WriteWarnLogRaw(text);

        switch (veh->mVehinMode) {
            case Vehicle::kVehinNothing:
                WriteWarnLogRaw("\n   VEH_IN_MODE_NOTHING      ");
                break;
            case Vehicle::kVehinCarV:
                std::sprintf(text, "\n   VEH_IN_MODE_CARV    hi_fi=%d ", veh->mCarData->mVehinState);
                WriteWarnLogRaw(text);
                break;
            case Vehicle::kVehinGeomCenter:
                WriteWarnLogRaw("\n   VEH_IN_MODE_GEOMCENTER   ");
                break;
            case Vehicle::kVehinOther:
                WriteWarnLogRaw("\n   VEH_IN_MODE_OTHER        ");
                break;
            case Vehicle::kVehinCarVLinkExpl:
                WriteWarnLogRaw("\n   VEH_IN_MODE_CARV_LNK_EXPL");
                break;
            case Vehicle::kVehinCopter:
                WriteWarnLogRaw("\n   VEH_IN_MODE_COPTER       ");
                break;
            default:
                WriteWarnLogRaw("\n   VEH_IN_MODE UNNOUN");
                break;
        }
        std::sprintf(text, "\n   in.main=%10f %10f %10f ", veh->mInPose.pos.x, veh->mInPose.pos.y, veh->mInPose.pos.z);
        WriteWarnLogRaw(text);
        ++count;
    }
    std::sprintf(text, "\n\ntotal vehicles=%d", count);
    WriteWarnLogRaw(text);
    CloseWarnLogFile();
}

} // namespace

// 0x53D4E0. Без машины приборы получают значения по умолчанию: передача 1, автомат 1, предел
// оборотов 20, полный бак.
void Viewer::UpdateHudGauges(int32 x, int32 y) {
    int32 odometer  = 0;
    int32 gear      = 1;
    int32 autoGear  = 1;
    int32 parkBrake = 0;
    int32 lowFuel   = 0;
    int32 trailer   = 0;
    float speed     = 0.0f;
    float rpm       = 0.0f;
    float maxRpm    = 20.0f;
    float fuel      = 1.0f;

    if (Vehicle* const veh = mAttachedVehicle) {
        odometer      = (int32)((double)veh->mDashOdometer * HudUnitScale());
        gear          = veh->mDashGear;
        rpm           = veh->mDashTachRpm;
        maxRpm        = veh->mDashRedlineRpm;
        CarVBase* car = veh->mCarData;
        if (car) {
            autoGear           = car->mIsAutoGearbox;
            parkBrake          = car->mIsHandbrakeOn;
            const double level = car->mFuelCurve.GetFraction();
            fuel               = (float)level;
            // NaN тоже зажигает лампу
            lowFuel = !(level >= 0.1) ? 1 : 0;
        }

        car = mAttachedVehicle->mCarData;
        if (!car) {
            speed = mAttachedVehicle->mDashSpeed;
        } else if (mAttachedVehicle->mCopter) {
            speed = (float)static_cast<VehicleCopterData*>(mAttachedVehicle->mCopter)->mVelocity.Length();
        } else if (car->mSaddleOverload) {
            speed = (float)mAttachedVehicle->GetTask()->mBoxVelocity.Length();
        } else {
            speed = car->mCurrentAllWheelsAirborne ? car->mCurrentSpeed : car->mCurrentForwardSpeed;
            if (gHudShowGearTopSpeed) {
                speed = (float)car->GearTopSpeedAt(gear);
            }
        }

        if (mAttachedVehicle->GetTowRole() == Vehicle::kTowTractor && static_cast<Tractor*>(mAttachedVehicle)->mTrailer) {
            trailer = 1;
        }
    }

    const double speedScaled = HudUnitScale() * speed;
    const float speedOut     = (float)speedScaled;
    const int32 speedKmh     = std::abs((int32)(speedScaled * 3.6));

    int32 speedDigits[3];
    // NaN уходит в ветку цифр; порог сравнивается до умножения на 3.6
    if (!(speedScaled >= 999.0)) {
        speedDigits[0] = speedKmh / 100;
        speedDigits[1] = speedKmh % 100 / 10;
        speedDigits[2] = speedKmh % 10;
    } else {
        speedDigits[0] = 9;
        speedDigits[1] = 9;
        speedDigits[2] = 9;
    }

    // Пять старших разрядов шестизначного счётчика: единицы не выводятся.
    int32 odoDigits[5];
    odoDigits[0] = odometer / 100000;
    odoDigits[1] = odometer % 100000 / 10000;
    odoDigits[2] = odometer % 10000 / 1000;
    odoDigits[3] = odometer % 1000 / 100;
    odoDigits[4] = odometer % 100 / 10;

    UpdateGaugeNeedles(x, y, speedOut, odoDigits, rpm, gear, autoGear, parkBrake, fuel, lowFuel, trailer);
}

// 0x53D1A0
void Viewer::UpdateGaugeNeedles(int32 /*x*/, int32 /*y*/, float speed, const int32* /*odoDigits*/, float rpm, int32 /*gear*/, int32 /*autoGear*/, int32 /*parkBrake*/, float fuel, int32 /*lowFuel*/, int32 /*trailer*/) {
    if (mCameraMode == kCameraCab) {
        float speedLevel      = (float)(std::fabs((double)speed) / mSpeedScaleX);
        double tachLevel      = (double)rpm / mTachScaleX;
        const float fuelAngle = (float)((double)fuel * mFuelScale);
        // NaN не клампится
        if (speedLevel > 1.0f) {
            speedLevel = 1.0f;
        }
        if (tachLevel > 1.0) {
            tachLevel = 1.0;
        }
        const float speedAngle = (float)((double)speedLevel * mSpeedScaleY);
        const float tachAngle  = (float)(tachLevel * mTachScaleY);

        if (mTachoSpace) {
            Matrix m = Matrix::RotationY(tachAngle) * mTachoMatrix;
            ReplaceSpace(mTachoSpace, BlockSpace::kMatrixSet, &m);
        }
        if (mSpeedSpace) {
            Matrix m = Matrix::RotationY(speedAngle) * mSpeedMatrix;
            ReplaceSpace(mSpeedSpace, BlockSpace::kMatrixSet, &m);
        }
        if (mFuelArrowSpace) {
            Matrix m = Matrix::RotationY(fuelAngle) * mFuelArrowMatrix;
            ReplaceSpace(mFuelArrowSpace, BlockSpace::kMatrixSet, &m);
        }
    }
}

// 0x53D870
void Viewer::GetCabPanelOrigin(int32 side, int32* outX, int32* outY) {
    const double scaledHeight = (double)(mGameApp->mHeight - 480) * 0.2061855670103093;
    switch (side) {
        case 0:
            *outX = mHudPanX - 80;
            *outY = (int32)(scaledHeight + mHudPanY - 30.0);
            break;
        case -2:
        case -1:
        case 1:
        case 2:
            *outY = (int32)(scaledHeight + mHudSidePanY - 30.0);
            *outX = mHudSidePanX - 80;
            break;
        default:
            break;
    }
}

// 0x53D980
void Viewer::DrawSoftwareHud() {
    char text[100];

    int32 incidentKind;
    float incidentScale;
    if (gShowGuilty && gViewerInstance->mAttachedVehicle->GetLastIncident(&incidentKind, &incidentScale) && incidentKind) {
        Font* const font = gTheGame->mMenuFont;
        text[0]          = '\0';
        switch (incidentKind) {
            case 1:
                std::strcat(text, "WrongSideDriving :");
                break;
            case 2:
                std::strcat(text, "WrongCrossing :");
                break;
            case 3:
                std::strcat(text, "WrongMovingBack :");
                break;
            case 4:
                std::strcat(text, "WrongParking :");
                break;
            case 5:
                std::strcat(text, "WrongCrossingCentralLine :");
                break;
            case 6:
                std::strcat(text, "RoadHog :");
                break;
            default:
                break;
        }
        std::sprintf(text + std::strlen(text), " %f", (double)incidentScale);
        DrawMenuText(gTheGame->pGraphicsData, 120, 120, font, text, 4, 0);
    }
    if (gConfTraceVeh > 1) {
        DumpAllVehicles();
        std::sprintf(text, "dumping all vehicles");
        DrawMenuText(gTheGame->pGraphicsData, 120, 140, gTheGame->mMenuFont, text, 5, 0);
    }
    if (gConfTraceRoad > 1) {
        std::sprintf(text, "dumping trace road collsisions");
        DrawMenuText(gTheGame->pGraphicsData, 120, 160, gTheGame->mMenuFont, text, 5, 0);
    }
}
