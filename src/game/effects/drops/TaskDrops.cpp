#include "game/effects/drops/TaskDrops.h"

#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRef.h"
#include "game/core/TheGame.h"
#include "game/effects/AEffects.h"
#include "game/effects/drops/BlockDropSplash.h"
#include "game/effects/drops/BlockDropStreak.h"
#include "game/effects/drops/DropEmitterLand.h"
#include "game/effects/drops/DropEmitterSea.h"
#include "game/effects/drops/DropEmitterSnow.h"
#include "game/effects/drops/DropEmitterSurface.h"
#include "game/marine/MarineNode.h"
#include "game/tasks/TaskManager.h"
#include "game/weather/WeatherGlobals.h"
#include "graphics/Material.h"

// 0x6F33E0 - эффекты заморожены: пропускаются все Update и публикации,
// но сброс счётчиков вершин и перевзвод задачи идут как обычно
int32 gEffectsFrozen = 0;

// 0x4C0F40
TaskDrops::TaskDrops(TheGame* game, Material* drop, Material* second)
    : Task(kTaskIdEffects, "CDrops") {
    mTheGame = game;
    game->mTaskManager.Add(this);
    Task::Activate(1);

    mDropMaterial       = drop;
    drop->mTransparency = 1.0f;
    mDropMaterial->mFlags |= MATERIAL_NOZWRITE;
    mDropMaterial->mFlags |= MATERIAL_HAS_TTX;

    mSecondMaterial       = second;
    second->mTransparency = 1.0f;
    mSecondMaterial->mFlags |= MATERIAL_NOZWRITE;
    mSecondMaterial->mFlags |= MATERIAL_HAS_TTX;

    mSurfaceEmitter = new DropEmitterSurface(game);
    mLandEmitter    = new DropEmitterLand(game);
    mSeaEmitter     = new DropEmitterSea(game);
    mSnowEmitter    = new DropEmitterSnow(game);

    // Оба батча цепляются к контейнеру "afterThis", по 2000 частиц
    mSplashBlock = new BlockDropSplash();
    mSplashBlock->InitDropBatch(
        BlockContainer::FindBlockByName(game->mForegroundObject, "afterThis"), mDropMaterial, 2000);

    mStreakBlock = new BlockDropStreak();
    mStreakBlock->InitDropBatch(
        BlockContainer::FindBlockByName(game->mForegroundObject, "afterThis"), mSecondMaterial, 2000);

    // Блок-гейт: пока его активный список пуст, задача только перевзводится
    mGateBlock = BlockContainer::FindBlockByName(game->mForegroundObject, "rain_key");
}

// 0x4C46E0 - материалы, mTheGame и блок-гейт - заимствованные указатели, не разрушаются
TaskDrops::~TaskDrops() {
    if (gTaskDrops == this) {
        gTaskDrops = nullptr;
    }
    delete mSurfaceEmitter;
    delete mLandEmitter;
    delete mSeaEmitter;
    delete mSplashBlock;
    delete mStreakBlock;
    delete mSnowEmitter;
}

// 0x4C42D0
void TaskDrops::Process() {
    // Гейт по блоку-ссылке "rain_key": пустой активный список = осадков нет
    if (mGateBlock && BlockRef::GetActiveList(mGateBlock) == 0) {
        mSplashBlock->ResetVertexCount();
        mStreakBlock->ResetVertexCount();
        AddNodeToManager(1);
        return;
    }

    int32 enabled;
    if (gWeatherTask->GetCloudiness(0.0) >= 0.7) {
        // Интенсивности пишутся до включения; у поверхностного узла множитель 2.5, у пары море/земля 1.5
        mSurfaceEmitter->mSpawnInterval = 0.001f * 2.5f;
        mSeaEmitter->mSpawnInterval     = 0.001f * 1.5f;
        mLandEmitter->mSpawnInterval    = 0.001f * 1.5f;

        mSurfaceEmitter->SetEnabled(1);
        mSeaEmitter->SetEnabled(1);
        mLandEmitter->SetEnabled(1);
        enabled = 1;
    } else {
        mSurfaceEmitter->SetEnabled(0);
        mSeaEmitter->SetEnabled(0);
        mLandEmitter->SetEnabled(0);
        enabled = 0;
    }
    // Снежный узел получает тот же флаг
    mSnowEmitter->SetEnabled(enabled);

    // Высотные коридоры пишут TaskSnow/TaskRain
    if (!gSnowAltitudeOk) {
        mSnowEmitter->SetEnabled(0);
    }
    if (!gRainAltitudeOk) {
        mSurfaceEmitter->SetEnabled(0);
        mSeaEmitter->SetEnabled(0);
        mLandEmitter->SetEnabled(0);
    }

    // Гейт заморозки перечитывается перед каждым шагом
    if (!gEffectsFrozen) {
        mSurfaceEmitter->Update(static_cast<float>(mTheGame->mGlobalRate));
    }

    // Развилка море/земля: и для Update, и для публикации спрашивается заново
    if (mSeaEmitter->mMarine->GetMasterMode()) {
        if (!gEffectsFrozen) {
            mSeaEmitter->Update(static_cast<float>(mTheGame->mGlobalRate));
        }
    } else {
        if (!gEffectsFrozen) {
            mLandEmitter->Update(static_cast<float>(mTheGame->mGlobalRate));
        }
    }

    // Публикация в блок брызг: поверхностный узел + один из пары море/земля
    mSplashBlock->ResetVertexCount();
    if (!gEffectsFrozen) {
        mSurfaceEmitter->Render(mSplashBlock);
    }
    if (mSeaEmitter->mMarine->GetMasterMode()) {
        if (!gEffectsFrozen) {
            mSeaEmitter->Render(mSplashBlock);
        }
    } else {
        if (!gEffectsFrozen) {
            mLandEmitter->Render(mSplashBlock);
        }
    }

    // Снег идёт во второй блок через Publish
    if (!gEffectsFrozen) {
        mSnowEmitter->Update(static_cast<float>(mTheGame->mGlobalRate));
    }
    mStreakBlock->ResetVertexCount();
    if (!gEffectsFrozen) {
        mSnowEmitter->Publish(mStreakBlock);
    }

    AddNodeToManager(1);
}
