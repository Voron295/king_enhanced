#include "game/effects/glow/TaskLightOnGlass.h"

#include "core/Log.h"
#include "game/blocks/BlockBase.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRef.h"
#include "game/blocks/BlockSpace.h"
#include "game/core/TheGame.h"
#include "game/tasks/TaskManager.h"
#include "game/world/Room.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"

#include <cmath>
#include <cstdio>
#include <new>

// Десятичные литералы, не M_PI: значения расходятся на ~4e-8
static const double kPi     = 3.1415926;
static const double kTwoPi  = 6.2831852;
static const double kHalfPi = 1.5707963;

// Клампнуть в 1.0 и возвести в 32-ю степень; NaN уходит мимо клампа
static double ClampAndPow32(double value) {
    double x = value;
    if (x > 1.0) {
        x = 1.0;
    }
    double t = x * x; // x^2
    t        = t * t; // x^4
    t        = t * t; // x^8
    t        = t * t; // x^16
    return t * t;     // x^32
}

// 0x5A6810
TaskLightOnGlass::TaskLightOnGlass(TheGame* game, double sunYaw, double sunPitch, const char* prefix, int32 count, int32 flags)
    : Task(31, "lightonglass2") {
    char name[64];

    mSunYaw      = sunYaw;
    mTheGame     = game;
    mSunPitch    = sunPitch;
    mFlags       = flags;
    mSpriteCount = count;

    // Отсутствующий блок-блик только логируется, указатель тут же разыменовывается
    sprintf(name, "%sg0", prefix);
    mGlareBlock0 = BlockContainer::FindBlockByName(nullptr, name);
    if (!mGlareBlock0) {
        LogError(name, nullptr);
    }
    mGlareBlock0->SetFlag(BlockFlag::Hidden);

    sprintf(name, "%sg1", prefix);
    mGlareBlock1 = BlockContainer::FindBlockByName(nullptr, name);
    if (!mGlareBlock1) {
        LogError(name, nullptr);
    }
    mGlareBlock1->SetFlag(BlockFlag::Hidden);

    sprintf(name, "%ss0", prefix);
    mSunSpaces[0] = BlockContainer::FindBlockByName<BlockSpace>(nullptr, name);
    if (!mSunSpaces[0]) {
        LogError(name, nullptr);
    }

    if ((mFlags & kFlagThroughClouds) != 0) {
        // Режим "солнце сквозь облака" - шлейфа нет, нужен ровно один блок
        sprintf(name, "%ss1", prefix);
        mSunSpaces[1] = BlockContainer::FindBlockByName<BlockSpace>(nullptr, name);
        if (!mSunSpaces[1]) {
            LogError(name, nullptr);
        }
    } else {
        for (int32 i = 1; i < count + 1; ++i) {
            sprintf(name, "%ss%d", prefix, i);
            mSunSpaces[i] = BlockContainer::FindBlockByName<BlockSpace>(nullptr, name);
            if (!mSunSpaces[i]) {
                LogError(name, nullptr);
            }
        }
    }

    mTheGame->mTaskManager.Add(this);
}

// 0x5A67E0
void TaskLightOnGlass::SetAngles(double sunYaw, double sunPitch, uint8 lockMask) {
    if ((lockMask & kLockYaw) == 0) {
        mSunYaw = sunYaw;
    }
    if ((lockMask & kLockPitch) == 0) {
        mSunPitch = sunPitch;
    }
}

void TaskLightOnGlass::HideForEnvFace() {
    mEnvSavedHidden0 = mGlareBlock0->IsFlagSet(BlockFlag::Hidden);
    mEnvSavedHidden1 = mGlareBlock1->IsFlagSet(BlockFlag::Hidden);
    mGlareBlock0->SetFlag(BlockFlag::Hidden);
    mGlareBlock1->SetFlag(BlockFlag::Hidden);
}

void TaskLightOnGlass::RestoreAfterEnvFace() {
    if (!mEnvSavedHidden0) {
        mGlareBlock0->ClearFlag(BlockFlag::Hidden);
    }
    if (!mEnvSavedHidden1) {
        mGlareBlock1->ClearFlag(BlockFlag::Hidden);
    }
}

// 0x5A6A50
void TaskLightOnGlass::Process() {
    if ((mFlags & kFlagForceHidden) != 0) {
        mGlareBlock0->SetFlag(BlockFlag::Hidden);
        mGlareBlock1->SetFlag(BlockFlag::Hidden);
        AddNodeToManager(1);
        return;
    }
    mGlareBlock0->ClearFlag(BlockFlag::Hidden);
    mGlareBlock1->ClearFlag(BlockFlag::Hidden);

    TheGame* game = mTheGame;

    // Опорный угол подъёма камеры снимается до циклов приведения
    const double viewPitch = game->mPitchCurrent;

    // Приведение разностей углов в (-PI, PI]. Верхний цикл не ловит NaN, нижний ловит:
    // на NaN нижний цикл бесконечен
    double dYaw = mSunYaw - game->mYawCurrent;
    while (dYaw > kPi) {
        dYaw = dYaw - kTwoPi;
    }
    while (!(dYaw >= -kPi)) {
        dYaw = dYaw + kTwoPi;
    }
    double dPitch = mSunPitch - viewPitch;
    while (dPitch > kPi) {
        dPitch = dPitch - kTwoPi;
    }
    while (!(dPitch >= -kPi)) {
        dPitch = dPitch + kTwoPi;
    }

    // Яркость: косинусы обеих разностей, сдвиг в [0,1] и клампованная 32-я степень
    const double lit = ((std::cos(dPitch) + std::cos(dYaw)) + 2.0) * 0.25;
    mIntensity       = ClampAndPow32(lit);

    Room* room = mTheGame->mCurrentRoom;

    Matrix roomMatrix = gIdentityMatrix;
    room->GetSpace()->GetMatrix(roomMatrix);
    // Дальше здесь живёт обратная матрица пространства комнаты
    roomMatrix = roomMatrix.GetInverse();

    // Направление на источник: мировой front, повёрнутый подъёмом и азимутом
    const Matrix rotPitch = Matrix::RotationX((float)mSunPitch);
    const Matrix rotYaw   = Matrix::RotationZ((float)mSunYaw);
    Vector3 sun           = rotYaw.TransformDir(rotPitch.TransformDir(gWorldFront));

    // В систему координат комнаты
    sun.MultiplyOnMatrix(roomMatrix);

    float glareYaw   = 0.0f;
    float glarePitch = 0.0f;
    ExtractYawPitch(sun, &glareYaw, &glarePitch);
    glareYaw   = (float)((double)glareYaw - kHalfPi);
    glarePitch = (float)(kHalfPi - (double)glarePitch);
    // Те же две несимметричные проверки, что и выше
    if (!((double)glareYaw >= -kPi)) {
        glareYaw = (float)((double)glareYaw + kTwoPi);
    }
    if ((double)glareYaw > kPi) {
        glareYaw = (float)((double)glareYaw - kTwoPi);
    }
    if (!((double)glarePitch >= -kPi)) {
        glarePitch = (float)((double)glarePitch + kTwoPi);
    }
    if ((double)glarePitch > kPi) {
        glarePitch = (float)((double)glarePitch - kTwoPi);
    }

    sun *= 50.0f;

    // Поза основного блика: RotationX(подъём) * RotationZ(азимут) * Translate
    const Matrix trans = Matrix::Translation(sun.x, sun.y, sun.z);
    const Matrix rz    = Matrix::RotationZ(glareYaw);
    const Matrix rx    = Matrix::RotationX(glarePitch);
    Matrix glarePose   = (rx * rz) * trans;
    SetBlockSpaceMatrix(mSunSpaces[0], BlockSpace::kMatrixSet, &glarePose);

    if ((mFlags & kFlagThroughClouds) == 0) {
        // Гейт видимости g1: источник перед камерой и внутри конуса вида; NaN - спрятать
        bool hide;
        if (!((double)sun.y >= 0.1)) {
            hide = true;
        } else if (!((double)room->GetViewScaleX() * 0.5 >= std::fabs((double)sun.x / sun.y))) {
            hide = true;
        } else if (!((double)room->GetViewScaleY() * 0.5 >= std::fabs((double)sun.z / sun.y))) {
            hide = true;
        } else {
            hide = (mFlags & kFlagInvertGate) != 0;
        }
        if (hide) {
            mGlareBlock1->SetFlag(BlockFlag::Hidden);
        } else {
            mGlareBlock1->ClearFlag(BlockFlag::Hidden);
        }

        // Шлейф: направление блика в пространстве его же позы, отражённое по
        // X и Z, с занулённым Y
        sun.MultiplyOnMatrix(glarePose);
        sun = {-sun.x, 0.0f, -sun.z};

        // Спрайты шлейфа: i-й ставится в ((i+1)/count) от вектора; множитель начинается с 2,
        // последний спрайт уходит за конец вектора
        for (int32 i = 1; i < mSpriteCount + 1; ++i) {
            const Vector3 p = sun * (float)((double)(i + 1) / mSpriteCount);
            Matrix pose     = Matrix::Translation(p.x, p.y, p.z);
            SetBlockSpaceMatrix(mSunSpaces[i], BlockSpace::kMatrixSet, &pose);
        }
    } else {
        // Режим флага 0x4: у g1 покадрово крутится активный список (анимация
        // "солнце сквозь облака"), а s1 отводится вдоль мирового верха
        BlockRef::SetActiveList(mGlareBlock1,
            (int32)(game->mTimePassed * 10.0) % mSpriteCount);

        Matrix glareSpace;
        mSunSpaces[0]->GetMatrix(glareSpace);
        const Matrix inv = glareSpace.GetInverse();
        // Мировой верх в пространстве блика; трансляции нет
        const Vector3 p = inv.TransformDir(gWorldUp) * (float)(std::sin(mSunPitch) * -50.0);
        Matrix pose     = Matrix::Translation(p.x, p.y, p.z);
        SetBlockSpaceMatrix(mSunSpaces[1], BlockSpace::kMatrixSet, &pose);
    }

    // Яркость пересчитывается из неклампованного значения второй раз
    mIntensity = ClampAndPow32(lit);
    AddNodeToManager(1);
}
