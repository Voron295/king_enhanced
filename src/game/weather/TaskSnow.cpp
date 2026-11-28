#include "TaskSnow.h"

#include "BlockSnow.h"
#include "WeatherEmitter.h"
#include "WeatherGlobals.h"
#include "core/Log.h"
#include "game/blocks/BlockContainer.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/tasks/TaskManager.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "graphics/Material.h"
#include "math/Matrix.h"

#include <new>

// 0x4BE9E0. taskId 0x62 - тот же, что у TaskRain
TaskSnow::TaskSnow(TheGame* game, Material* material)
    : Task(0x62, "CSnow") {
    mTheGame = game;
    game->mTaskManager.Add(this);
    Task::Activate(1);

    if (!material) {
        LogError("Snow material not found.");
    }
    // Материал разыменовывается сразу после лога, так что на null всё равно падает.
    material->mFlags |= MATERIAL_NOZWRITE | MATERIAL_HAS_TTX;
    material->mTransparency = 1.0f;

    mEmitter = new WeatherEmitter(game);
    mEmitter->AllocPool(0xFFFFFFFF);
    // Тюнинг под снег. Конструктор эмиттера уже посчитал базисы от mColumnHeight = 15, здесь оно
    // становится 30 и не пересчитывается: базисы остаются от прежнего масштаба.
    mEmitter->mEmitInterval  = 0.01f;
    mEmitter->mBaseFallSpeed = -7.0f;
    mEmitter->mGravity       = 0.0f;
    mEmitter->mHalfSize      = 0.05f;
    mEmitter->mColumnHeight  = 30.0f;
    mEmitter->mSpawnDist     = 7.0f;

    mBlock = new BlockSnow();
    BlockBase* parent =
        BlockContainer::FindBlockByName(mTheGame->mForegroundObject, "afterThis");
    mBlock->Init(parent, material, 2000, 0);

    mEnabled = 1;
}

// 0x4BEEC0. Блок сносится через его виртуальный деструктор, эмиттер - руками
TaskSnow::~TaskSnow() {
    if (mBlock) {
        delete mBlock;
        mBlock = nullptr;
    }
    if (mEmitter) {
        mEmitter->FreePool();
        delete mEmitter;
        mEmitter = nullptr;
    }
}

// 0x4BEB70. Гейта "выключено" у снега нет: задача работает всегда
void TaskSnow::Process() {
    MovingBox* veh = gViewerInstance->mAttachedVehicle->GetTask();

    Matrix m    = Matrix::RotationZ((float)mTheGame->mYawCurrent);
    Vector3 dir = m.TransformPoint(gWorldFront);

    const float speed = (float)veh->mVelocity.Length();

    // Точка эмиссии = позиция камеры + направление * 0.3 * скорость.
    Vector3 emitPos = dir * (0.3f * speed) + mTheGame->mViewPos.ToVector3();

    const double cloudiness = gWeatherTask->GetCloudiness(0.0);

    // Цвет снега - серый с фиксированной альфой 0xBF
    float c = gWeatherTask->mDayBrightness * 1.25f;
    if (c < 0.25f) {
        c = 0.25f;
    } else if (c > 0.76f) {
        c = 0.76f;
    }
    const int32 ci   = (int32)(c * 255.0f);
    mEmitter->mColor = 0xBF000000 | (ci << 16) | (ci << 8) | ci;

    if (cloudiness < 0.7) {
        mEmitter->SetEmitting(0);
    } else {
        mEmitter->SetEmitting(1);
        float t = ((float)cloudiness - 0.7f) * 3.3333333f;
        if (t < 0.5f) {
            t = 0.5f;
        }
        const float u           = 1.0f - t;
        mEmitter->mEmitInterval = (u * u * 10.0f + 1.0f) * 0.01f;
    }

    // Высотный коридор снега 470..580
    const float z = (float)mTheGame->mViewPos.z;
    if (z > 470.0f && z < 580.0f) {
        gSnowAltitudeOk = 1;
    } else {
        gSnowAltitudeOk = 0;
        mEmitter->SetEmitting(0);
    }

    const float dt = (float)mTheGame->mGlobalRate;
    mEmitter->SetEmitPos(&emitPos);
    mEmitter->Tick(dt);
    mEmitter->BuildSnowGeometry(mBlock);

    // Первый из двух вызовов за тик: снег ставит в расписание два узла на кадр.
    AddNodeToManager(1);

    const float fps = 1.0f / dt;
    if (fps <= 5.0f) {
        mEmitter->mBudget = 50;
    } else {
        mEmitter->mBudget = (int32)((fps - 5.0f) * 130.0f + 50.0f);
    }
    if (mEmitter->mBudget < 50) {
        mEmitter->mBudget = 50;
    } else if (mEmitter->mBudget > 2000) {
        mEmitter->mBudget = 2000;
    }
    // Второй вызов - есть на обеих ветках клампа
    AddNodeToManager(1);
}
