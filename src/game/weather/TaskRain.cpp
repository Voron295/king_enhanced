#include "TaskRain.h"

#include "BlockRain.h"
#include "WeatherEmitter.h"
#include "WeatherGlobals.h"
#include "core/Log.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRef.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/effects/EffectColor.h"
#include "game/tasks/TaskManager.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "graphics/GfxSurface.h"
#include "graphics/Material.h"
#include "math/Matrix.h"

#include <new>

// 0x4BEF40. taskId 0x62 - тот же, что у TaskSnow
TaskRain::TaskRain(TheGame* game, Material* material)
    : Task(0x62, "CRain") {
    mTheGame = game;
    game->mTaskManager.Add(this);
    Task::Activate(1);

    // Материал на null не проверяется.
    material->mTransparency = 1.0f;
    material->mFlags |= MATERIAL_NOZWRITE | MATERIAL_HAS_TTX;

    mEmitter = new WeatherEmitter(game);
    mEmitter->AllocPool(0);
    // Пишется то же значение, что уже поставил конструктор эмиттера.
    mEmitter->mEmitInterval = 0.0001f;

    mBlock = new BlockRain();

    // Гейт дождя: блок "rain_key" в переднем плане. Если его нет - предупреждение
    // и откат на общий контейнер "afterThis" с другим номером списка
    int32 listId = 1;
    BlockBase* parent =
        BlockContainer::FindBlockByName(mTheGame->mForegroundObject, "rain_key");
    if (!parent) {
        WriteDebugWarning("rain_key not found", 0);
        parent = BlockContainer::FindBlockByName(mTheGame->mForegroundObject, "afterThis");
        listId = 0;
    }
    mBlock->Init(parent, material, 2000, listId);

    mEnabled = 1;
}

// 0x4BF500
TaskRain::~TaskRain() {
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

// 0x4BF0B0
void TaskRain::Process() {
    if (!mEnabled) {
        mBlock->ResetVertexCount();
        AddNodeToManager(1);
        return;
    }
    // Гейт по блоку-ссылке: пока "rain_key" указывает на пустой список,
    // дождя нет. Не-Ref блок (в т.ч. откат на "afterThis") даёт -1, т.е. дождь
    // идёт всегда
    if (mBlock->mGateBlock && BlockRef::GetActiveList(mBlock->mGateBlock) == 0) {
        mBlock->ResetVertexCount();
        AddNodeToManager(1);
        return;
    }

    MovingBox* veh = gViewerInstance->mAttachedVehicle->GetTask();

    Matrix m    = Matrix::RotationZ((float)mTheGame->mYawCurrent);
    Vector3 dir = m.TransformPoint(gWorldFront);

    const float speed = (float)veh->mVelocity.Length();

    Vector3 emitPos = dir * (0.3f * speed) + mTheGame->mViewPos.ToVector3();

    const double cloudiness = gWeatherTask->GetCloudiness(0.0);

    // Цвет дождя - запись 8 палитры кадра, прокрученная через HSL: насыщенность вдвое ниже,
    // светлота поднята на 0.425 с клампом
    const RGB& src = mTheGame->pGraphicsData->GetPalette()->mColors[8];
    float r        = src.r * (1.0f / 255.0f);
    float g        = src.g * (1.0f / 255.0f);
    float b        = src.b * (1.0f / 255.0f);

    float hue, lightness, saturation;
    RgbToHsl(r, g, b, &hue, &lightness, &saturation);
    saturation *= 0.5f;
    lightness += 0.425f;
    if (lightness < 0.0f) {
        lightness = 0.0f;
    } else if (lightness > 1.0f) {
        lightness = 1.0f;
    }
    HslToRgb(hue, lightness, saturation, &r, &g, &b);

    // Альфа 0xFF (у снега 0xBF)
    mEmitter->mColor = 0xFF000000 | ((uint32)(int32)(r * 255.0f) << 16) | ((uint32)(int32)(g * 255.0f) << 8) | (uint32)(int32)(b * 255.0f);

    if (cloudiness < 0.7) {
        mEmitter->SetEmitting(0);
    } else {
        mEmitter->SetEmitting(1);
        float t = ((float)cloudiness - 0.7f) * 3.3333333f;
        if (t < 0.5f) {
            t = 0.5f;
        }
        const float u           = 1.0f - t;
        mEmitter->mEmitInterval = (u * u * 10.0f + 1.0f) * 0.0001f;
    }

    // Высотный коридор дождя 0..475 (у снега 470..580)
    const float z = (float)mTheGame->mViewPos.z;
    if (z > 0.0f && z < 475.0f) {
        gRainAltitudeOk = 1;
    } else {
        gRainAltitudeOk = 0;
        mEmitter->SetEmitting(0);
    }

    const float dt = (float)mTheGame->mGlobalRate;
    mEmitter->SetEmitPos(&emitPos);
    mEmitter->Tick(dt);
    mEmitter->BuildRainGeometry(mBlock);

    // Один вызов за тик (у TaskSnow их два)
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
}
