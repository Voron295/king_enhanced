#include "game/core/PoseInterpolation.h"

#include "game/blocks/BlockSpace.h"
#include "game/core/GameBase.h"
#include "game/core/SimulationTuning.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/world/Room.h"

#include <algorithm>
#include <cmath>
#include <cstring>

PoseInterpolation gPoseInterpolation;

namespace {

constexpr double kPi = 3.14159265358979323846;

Vector3 Lerp(const Vector3& a, const Vector3& b, float t) {
    return a + (b - a) * t;
}

bool IsRigid(const Matrix& m) {
    const auto unit = [](const Vector3& v) { return std::fabs(v.Length() - 1.0) < gSimulationTuning.rigidTolerance; };
    return unit(m.right) && unit(m.front) && unit(m.up);
}

// Угол между осями двух поворотов, наибольший по трём осям
double AxisAngle(const Matrix& a, const Matrix& b) {
    const double cosine = std::min({a.right.DotD(b.right), a.front.DotD(b.front), a.up.DotD(b.up)});
    return std::acos(std::clamp(cosine, -1.0, 1.0));
}

// Промежуточная поза: оси интерполируются и для жёсткого поворота снова ортонормируются,
// масштаб и отражение (кузов, зеркальные части) - по элементам
Matrix Blend(const Matrix& a, const Matrix& b, float t, bool rigid) {
    Matrix out(Lerp(a.right, b.right, t), Lerp(a.front, b.front, t), Lerp(a.up, b.up, t), Lerp(a.pos, b.pos, t));
    if (!rigid) {
        return out;
    }
    const float handed = b.right.Cross(b.front).Dot(b.up) < 0.0f ? -1.0f : 1.0f;
    out.front          = out.front.Normalized();
    out.right          = (out.right - out.front * out.front.Dot(out.right)).Normalized();
    out.up             = out.right.Cross(out.front) * handed;
    return out;
}

bool IsRigidPair(const Matrix& a, const Matrix& b) {
    return IsRigid(a) && IsRigid(b);
}

bool IsCut(const Matrix& a, const Matrix& b, bool rigid) {
    return (b.pos - a.pos).Length() > gSimulationTuning.cutDistance || (rigid && AxisAngle(a, b) > gSimulationTuning.CutAngleRadians());
}

double BlendAngle(double a, double b, double t) {
    const double delta = std::remainder(b - a, 2.0 * kPi);
    return a + delta * t;
}

bool IsSameMatrix(const Matrix& a, const Matrix& b) {
    return std::memcmp(&a, &b, sizeof(Matrix)) == 0;
}

} // namespace

void PoseInterpolation::Start() {
    const std::lock_guard<std::mutex> lock(mLock);
    mMainThread = std::this_thread::get_id();
    mRecording  = true;
    mHasCamera  = false;
    mMoving.clear();
    mPairs.clear();
    ++mStamp;
}

void PoseInterpolation::Stop() {
    Restore();
    const std::lock_guard<std::mutex> lock(mLock);
    mRecording = false;
    mHasCamera = false;
    mMoving.clear();
    mPairs.clear();
    ++mStamp;
}

void PoseInterpolation::Capture(GameBase* game) {
    if (!mRecording) {
        return;
    }
    const std::lock_guard<std::mutex> lock(mLock);
    mPairs.clear();
    for (Moved& moved : mMoving) {
        if (!moved.mSpace) {
            continue;
        }
        moved.mSpace->CopyMatrix(&moved.mCur);
        // Жёсткость пары считается раз за проход: Blend берёт её готовой на каждый кадр
        moved.mRigid = IsRigidPair(moved.mPrev, moved.mCur);
        if (!IsSameMatrix(moved.mPrev, moved.mCur) && !IsCut(moved.mPrev, moved.mCur, moved.mRigid)) {
            mPairs.push_back(moved);
        }
    }
    mMoving.clear();
    ++mStamp;

    const Camera camera = ReadCamera(game);
    mCameraPrev         = mHasCamera ? mCameraCur : camera;
    mCameraCur          = camera;
    mHasCamera          = true;
}

void PoseInterpolation::Apply(GameBase* game, double alpha) {
    if (!mRecording || mApplied) {
        return;
    }
    const std::lock_guard<std::mutex> lock(mLock);
    // Записи самой отрисовки - не движение мира. Один из двух флагов взведён всегда: OnSpaceDestroy
    // читает их без замка
    mApplied      = true;
    mRecording    = false;
    const float t = static_cast<float>(alpha);
    // Камера, перешедшая за проход в другую комнату, рисуется без сглаживания: промежуточный
    // глаз остался бы за порталом новой комнаты, и обход из неё потерял бы прежнюю
    const bool cameraRigid = IsRigidPair(mCameraPrev.mMatrix, mCameraCur.mMatrix);
    const bool cameraMoves = mHasCamera && mCameraPrev.mRoom == mCameraCur.mRoom && !IsCut(mCameraPrev.mMatrix, mCameraCur.mMatrix, cameraRigid);
    for (Moved& moved : mPairs) {
        if (!moved.mSpace) {
            continue;
        }
        moved.mDrawn = cameraMoves || moved.mSpace != game->mRoomRootBlock ? Blend(moved.mPrev, moved.mCur, t, moved.mRigid) : moved.mCur;
        moved.mSpace->MultiplyMatrix(&moved.mDrawn, BlockSpace::kMatrixSet);
    }
    if (cameraMoves) {
        Camera camera     = mCameraCur;
        camera.mViewPos.x = mCameraPrev.mViewPos.x + (mCameraCur.mViewPos.x - mCameraPrev.mViewPos.x) * alpha;
        camera.mViewPos.y = mCameraPrev.mViewPos.y + (mCameraCur.mViewPos.y - mCameraPrev.mViewPos.y) * alpha;
        camera.mViewPos.z = mCameraPrev.mViewPos.z + (mCameraCur.mViewPos.z - mCameraPrev.mViewPos.z) * alpha;
        camera.mYaw       = BlendAngle(mCameraPrev.mYaw, mCameraCur.mYaw, alpha);
        camera.mPitch     = BlendAngle(mCameraPrev.mPitch, mCameraCur.mPitch, alpha);
        camera.mRoll      = BlendAngle(mCameraPrev.mRoll, mCameraCur.mRoll, alpha);
        camera.mYawOffset = BlendAngle(mCameraPrev.mYawOffset, mCameraCur.mYawOffset, alpha);
        camera.mMatrix    = Blend(mCameraPrev.mMatrix, mCameraCur.mMatrix, t, cameraRigid);
        WriteCamera(game, camera);
    }
    mDrawnCameraPos = gCameraMatrix.pos;
    // Время анимаций отрисовки - время нарисованного состояния
    mSavedTime        = game->mTimePassed;
    mAppliedTime      = game->mTimePassed - (1.0 - alpha) * game->mSimStep.GetStep();
    game->mTimePassed = mAppliedTime;
    mAppliedGame      = game;
}

void PoseInterpolation::Restore() {
    if (!mApplied) {
        return;
    }
    const std::lock_guard<std::mutex> lock(mLock);
    for (Moved& moved : mPairs) {
        if (!moved.mSpace) {
            continue;
        }
        Matrix now;
        moved.mSpace->CopyMatrix(&now);
        if (IsSameMatrix(now, moved.mDrawn)) {
            moved.mSpace->MultiplyMatrix(&moved.mCur, BlockSpace::kMatrixSet);
        }
    }
    if (mHasCamera) {
        WriteCamera(mAppliedGame, mCameraCur);
    }
    if (mAppliedGame->mTimePassed == mAppliedTime) {
        mAppliedGame->mTimePassed = mSavedTime;
    }
    mAppliedGame = nullptr;
    mRecording   = true;
    mApplied     = false;
}

void PoseInterpolation::OnSpaceChange(BlockSpace* space, const Matrix& old, uint32& stamp) {
    // Пространства, которые собирает загрузчик модулей, в мир ещё не вошли: их матрицы не сглаживаются
    if (!mRecording || std::this_thread::get_id() != mMainThread.load()) {
        return;
    }
    const std::lock_guard<std::mutex> lock(mLock);
    if (stamp == mStamp) {
        return;
    }
    stamp = mStamp;
    mMoving.push_back({space, old, old, old});
}

void PoseInterpolation::OnSpaceDestroy(BlockSpace* space, uint32 stamp) {
    // Запись старше предыдущего прохода в списках уже не стоит; вне записи и отрисовки списки пусты
    // (Apply и Restore держат взведённым один из флагов). Замок берётся только когда есть что искать
    if (stamp + 1 < mStamp || (!mRecording && !mApplied)) {
        return;
    }
    const std::lock_guard<std::mutex> lock(mLock);
    bool found = false;
    for (std::vector<Moved>* list : {&mMoving, &mPairs}) {
        for (Moved& moved : *list) {
            if (moved.mSpace == space) {
                moved.mSpace = nullptr;
                found        = true;
            }
        }
    }
    if (found && std::this_thread::get_id() != mMainThread.load()) {
        ++mForeignDestroys;
    }
}

PoseInterpolation::Camera PoseInterpolation::ReadCamera(GameBase* game) {
    const void* const room = game->mCurrentRoom ? game->mCurrentRoom->GetRoom() : nullptr;
    return {game->mViewPos, game->mYawCurrent, game->mPitchCurrent, game->mRollCurrent, game->mYawOffset, gCameraMatrix, room};
}

void PoseInterpolation::WriteCamera(GameBase* game, const Camera& camera) {
    game->mViewPos      = camera.mViewPos;
    game->mYawCurrent   = camera.mYaw;
    game->mPitchCurrent = camera.mPitch;
    game->mRollCurrent  = camera.mRoll;
    game->mYawOffset    = camera.mYawOffset;
    gCameraMatrix       = camera.mMatrix;
    gCameraMatrixInv    = camera.mMatrix.GetInverse();
}
