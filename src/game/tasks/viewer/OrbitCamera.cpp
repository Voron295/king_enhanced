#include "game/tasks/viewer/OrbitCamera.h"

#include "game/blocks/BlockRoom.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/items/MovingBox.h"
#include "game/tasks/TaskTvCamera.h"
#include "game/tasks/viewer/CameraSettings.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Tractor.h"
#include "game/vehicle/Trailer.h"
#include "game/vehicle/Vehicle.h"
#include "graphics/MirrorObj.h"
#include "input/InputManager.h"
#include "math/EngineAxes.h"
#include "ui/menu/MenuControls.h"

#include <algorithm>
#include <cmath>
#include <stddef.h>

OrbitCamera gOrbitCamera; // 0x6F6988

namespace {

// Дистанция камеры после сброса, м
constexpr double kResetDistance = 11.5;
// Высота орбиты оригинала: дистанция^2 / 1000
constexpr double kOrbitHeightPerDistanceSq = 0.001;
// Охват автопоезда: камера в kFrameGapMin..kFrameGapMin + kFrameGapZoom м (по зуму) за концом прицепа,
// на kFrameRoofClearance м над крышей плюс подъём kFrameSlope на метр отступа (линия вниз под 9 градусов)
constexpr double kFrameGapMin        = 4.0;
constexpr double kFrameGapZoom       = 7.0;
constexpr double kFrameRoofClearance = 1.0;
constexpr double kFrameSlope         = 0.16;
// Постоянная времени перехода при сцепке и отцепке, с; переход закончен ближе kFrameSettle м
constexpr double kFrameEaseTime = 0.5;
constexpr double kFrameSettle   = 0.01;

} // namespace

Matrix OrbitCamera::OrbitPose(const Matrix* vehicleMatrix) {
    return OrbitPose(vehicleMatrix, mDistance, mDistance * mDistance * kOrbitHeightPerDistanceSq);
}

Matrix OrbitCamera::OrbitPose(const Matrix* vehicleMatrix, double distance, double height) {
    Vector3 forward    = vehicleMatrix->TransformDir(gWorldFront);
    forward.z          = 0.0f;
    const Vector3 flat = forward.Normalized();
    double cosAngle    = static_cast<double>(gWorldFront.x) * flat.x + static_cast<double>(gWorldFront.y) * flat.y + static_cast<double>(gWorldFront.z) * flat.z;
    // NaN уходит в -1
    if (cosAngle > 1.0) {
        cosAngle = 1.0;
    } else if (!(cosAngle >= -1.0)) {
        cosAngle = -1.0;
    }
    double angle = std::acos(cosAngle);
    if (static_cast<double>(gWorldRight.x) * flat.x + static_cast<double>(gWorldRight.y) * flat.y + static_cast<double>(gWorldRight.z) * flat.z > 0.0) {
        angle = -angle;
    }
    const Vector3 anchor = GetMirrorCameraPosForVehicle(gViewerInstance->mAttachedVehicle, 1) + vehicleMatrix->pos;
    return Matrix::Translation(0.0f, static_cast<float>(-distance), static_cast<float>(height)) * Matrix::RotationZ(static_cast<float>(angle + mYaw)) * Matrix::Translation(anchor.x, anchor.y, anchor.z);
}

void OrbitCamera::SelectRigZoom(bool hitched, int32 zoomMin, int32 zoomMax) {
    const int32 rig = hitched ? 1 : 0;
    if (mRigHitched != rig) {
        if (mRigHitched >= 0) {
            mRigZoom[mRigHitched] = mDistance;
        }
        if (mRigHitched >= 0 || hitched) {
            mDistance = mRigZoom[rig] < 0.0 ? (zoomMin + zoomMax) * 0.5 : mRigZoom[rig];
        }
        mRigHitched = rig;
    }
    // Без прицепа зум остаётся как в оригинале (с перебегом на шаг); с прицепом дистанция
    // сразу в диапазоне зума автопоезда
    if (hitched) {
        mDistance = std::clamp(mDistance, static_cast<double>(zoomMin), static_cast<double>(zoomMax));
    }
}

Matrix OrbitCamera::FrameRig(const Matrix* vehicleMatrix, Vehicle* vehicle, Trailer* trailer, int32 zoomMin, int32 zoomMax, double rate, bool cut) {
    const Matrix pose         = OrbitPose(vehicleMatrix);
    const double baseDistance = mDistance;
    const double baseHeight   = mDistance * mDistance * kOrbitHeightPerDistanceSq;
    double distance           = baseDistance;
    double height             = baseHeight;
    if (trailer) {
        // Насколько габарит прицепа уходит назад от точки камеры машины вдоль оси камеры и где его крыша
        const Vector3 anchor   = GetMirrorCameraPosForVehicle(vehicle, 1) + vehicleMatrix->pos;
        MovingBox* const box   = trailer->GetTask();
        const Matrix boxMatrix = box->GetPosMatrix();
        double rear            = 0.0;
        double top             = 0.0;
        for (int i = 0; i < 8; ++i) {
            const Vector3 corner {(i & 1) ? box->mBoxMaxX : box->mBoxMinX, (i & 2) ? box->mBoxMaxY : box->mBoxMinY, (i & 4) ? box->mBoxMaxZ : box->mBoxMinZ};
            const Vector3 rel = boxMatrix.TransformPoint(corner) - anchor;
            rear              = std::max(rear, -rel.DotD(pose.front));
            top               = std::max(top, static_cast<double>(rel.z));
        }
        // Зум ставит камеру в 4..11 м за концом прицепа; линия над задней кромкой крыши идёт
        // вниз под 9 градусов - дорогу впереди тягача видно поверх прицепа
        const double zoom = zoomMax > zoomMin ? std::clamp((mDistance - zoomMin) / (zoomMax - zoomMin), 0.0, 1.0) : 0.5;
        distance          = std::max(rear + kFrameGapMin + kFrameGapZoom * zoom, baseDistance);
        height            = std::max(top + kFrameRoofClearance + (distance - rear) * kFrameSlope, baseHeight);
    }
    // Сцепка и отцепка - плавный переход; после сброса камеры - сразу
    const double ease = 1.0 - std::exp(-rate / kFrameEaseTime);
    if (distance <= baseDistance && height <= baseHeight) {
        if (mFrameDistance <= 0.0 || cut) {
            mFrameDistance = 0.0;
            return pose;
        }
        mFrameDistance += (baseDistance - mFrameDistance) * ease;
        mFrameHeight += (baseHeight - mFrameHeight) * ease;
        if (std::fabs(mFrameDistance - baseDistance) < kFrameSettle && std::fabs(mFrameHeight - baseHeight) < kFrameSettle) {
            mFrameDistance = 0.0;
            return pose;
        }
    } else {
        if (cut) {
            mFrameDistance = distance;
            mFrameHeight   = height;
        } else if (mFrameDistance <= 0.0) {
            mFrameDistance = baseDistance;
            mFrameHeight   = baseHeight;
        }
        mFrameDistance += (distance - mFrameDistance) * ease;
        mFrameHeight += (height - mFrameHeight) * ease;
    }
    return OrbitPose(vehicleMatrix, mFrameDistance, mFrameHeight);
}

BlockRoom* OrbitCamera::Reset() {

    Vehicle* const vehicle = gViewerInstance->mAttachedVehicle;
    mRoom                  = static_cast<BlockRoom*>(vehicle->GetTask()->GetRoot());
    mMatrix                = vehicle->GetTask()->GetMatrix();
    mResetPos              = mMatrix.pos;
    // Зум автопоезда запоминается и переживает сброс, без прицепа дистанция возвращается к исходной
    if (mRigHitched == 1) {
        mRigZoom[1] = mDistance;
    }
    mDistance             = kResetDistance;
    mRigZoom[0]           = kResetDistance;
    mRigHitched           = -1;
    mYaw                  = 0.0;
    BlockRoom* const room = UpdatePose(&mMatrix, 0.0);
    mSmoothYaw            = 0.0;
    mSmoothPitch          = 0.0;
    mRoom                 = room;
    mResetPending         = 1;
    return room;
}

BlockRoom* OrbitCamera::UpdatePose(Matrix* out, double k) {
    TaskTvCamera* const tvCamera = gMirrorObj.GetTaskTvCamera();
    if (gMirrorObj.GetMode() == 2 && tvCamera && tvCamera->GetCameraId() != TaskTvCamera::kTvCameraRoadBehind) {
        *out          = *tvCamera->GetCameraMatrix();
        mResetPending = 1;
        return tvCamera->GetCurrentRoom();
    }
    const bool cut = mResetPending != 0;
    if (mResetPending != 0) {
        mResetPending = 0;
        k             = 0.0;
    }
    double rate = gMenuControls->GetTheGame()->mGlobalRate;
    if (rate > 0.3) {
        rate = 0.3;
    }
    double base = k;
    // NaN - 1e-5
    if (!(base >= 1e-05)) {
        base = 1e-05;
    }
    k = std::exp(std::log(base) * rate * 10.0);

    int32 zoomMax          = 15;
    int32 zoomMin          = 8;
    Trailer* trailer       = nullptr;
    Vehicle* const vehicle = gViewerInstance->mAttachedVehicle;
    if (vehicle->GetTowRole() == Vehicle::kTowTractor) {
        trailer = static_cast<Tractor*>(vehicle)->mTrailer;
        // mHasTrailerCoupled приходит только из сетевой записи чужой машины; у своего тягача
        // о сцепке говорит сам прицеп
        if (vehicle->mHasTrailerCoupled != 0 || trailer != nullptr) {
            zoomMax = 25;
            zoomMin = 18;
        }
    }
    if (gCameraSettings.trailerFraming) {
        SelectRigZoom(trailer != nullptr, zoomMin, zoomMax);
    } else {
        mRigHitched    = -1;
        mFrameDistance = 0.0;
    }
    // Шаг зума не клампится - дистанция выходит за предел на один шаг
    if (GetActionKeyState(kActionCamNear) && gViewerInstance->mCameraMode != Viewer::kCameraCab) {
        const double step = gTheGame->mGlobalRate * 15.0;
        if (!(static_cast<double>(zoomMin) + step >= mDistance)) {
            mDistance = mDistance - step;
        }
    }
    if (GetActionKeyState(kActionCamFar) && gViewerInstance->mCameraMode != Viewer::kCameraCab && static_cast<double>(zoomMax) > mDistance) {
        mDistance = gTheGame->mGlobalRate * 15.0 + mDistance;
    }
    if (GetActionKeyState(kActionCamLeft)) {
        mYaw = mYaw - gTheGame->mGlobalRate * gCameraSettings.chaseRotateSpeed;
    }
    if (GetActionKeyState(kActionCamRight)) {
        mYaw = gTheGame->mGlobalRate * gCameraSettings.chaseRotateSpeed + mYaw;
    }
    while (mYaw > 3.1415926) {
        mYaw -= 6.2831852;
    }
    // NaN-угол зацикливает
    while (!(mYaw >= -3.1415926)) {
        mYaw += 6.2831852;
    }

    Matrix vehicleMatrix = vehicle->GetTask()->GetMatrix();
    Matrix pose          = gCameraSettings.trailerFraming ? FrameRig(&vehicleMatrix, vehicle, trailer, zoomMin, zoomMax, rate, cut) : OrbitPose(&vehicleMatrix);
    const double keep    = 1.0 - k;
    pose.pos             = pose.pos * (float)keep + mMatrix.pos * (float)k;
    mMatrix              = pose;

    Vector3 target               = vehicleMatrix.pos + GetMirrorCameraPosForVehicle(vehicle, 1);
    mRoom                        = static_cast<BlockRoom*>(vehicle->GetTask()->GetRoot());
    MovingBox* const trailerTask = trailer ? trailer->GetTask() : nullptr;
    Matrix posMatrix             = vehicle->GetTaskPosMatrix();
    mRoom                        = FindUnobstructedCameraPos(vehicle->GetTask(), mRoom, &posMatrix, &target, &pose.pos, trailerTask);

    const Vector3 delta = pose.pos - vehicle->GetTaskPosMatrix().pos;
    float yaw           = 0.0f;
    float pitch         = 0.0f;
    if (!delta.ApproxEquals(gZeroVector)) {
        ExtractYawPitch((-delta).Normalized(), &yaw, &pitch);
        const double targetPitch = static_cast<double>(pitch) - 1.5707963;
        double targetYaw         = static_cast<double>(yaw) - 1.5707963;
        if (mSmoothYaw - targetYaw > 3.1415926) {
            targetYaw += 6.2831852;
        }
        if (!(mSmoothYaw - targetYaw >= -3.1415926)) {
            targetYaw -= 6.2831852;
        }
        const double blended = targetYaw * keep + k * mSmoothYaw;
        yaw                  = static_cast<float>(blended);
        // Сравнивается неокруглённое значение
        if (!(blended >= 0.0)) {
            yaw = static_cast<float>(static_cast<double>(yaw) + 6.2831852);
        }
        if (static_cast<double>(yaw) > 6.2831852) {
            yaw = static_cast<float>(static_cast<double>(yaw) - 6.2831852);
        }
        pitch        = static_cast<float>(targetPitch * keep + k * mSmoothPitch);
        mSmoothYaw   = yaw;
        mSmoothPitch = pitch;
    }
    *out = Matrix::FromPosAndRot(pose.pos.x, pose.pos.y, pose.pos.z, yaw, pitch, 0.0);
    return mRoom;
}
