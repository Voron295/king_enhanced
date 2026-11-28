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

#include <cmath>
#include <stddef.h>

OrbitCamera gOrbitCamera; // 0x6F6988

Matrix OrbitCamera::OrbitPose(const Matrix* vehicleMatrix) {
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
    return Matrix::Translation(0.0f, static_cast<float>(-mDistance), static_cast<float>(mDistance * mDistance * 0.001)) * Matrix::RotationZ(static_cast<float>(angle + mYaw)) * Matrix::Translation(anchor.x, anchor.y, anchor.z);
}

BlockRoom* OrbitCamera::Reset() {

    Vehicle* const vehicle = gViewerInstance->mAttachedVehicle;
    mRoom                  = static_cast<BlockRoom*>(vehicle->GetTask()->GetRoot());
    vehicle->GetTask()->GetMatrix(&mMatrix);
    mResetPos             = mMatrix.pos;
    mDistance             = 11.5;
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

    Matrix vehicleMatrix;
    vehicle->GetTask()->GetMatrix(&vehicleMatrix);
    Matrix pose       = OrbitPose(&vehicleMatrix);
    const double keep = 1.0 - k;
    pose.pos          = pose.pos * (float)keep + mMatrix.pos * (float)k;
    mMatrix           = pose;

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
