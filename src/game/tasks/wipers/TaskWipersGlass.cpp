#include "game/tasks/wipers/TaskWipersGlass.h"

#include "core/Log.h"
#include "game/blocks/BlockBase.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRef.h"
#include "game/blocks/BlockSpace.h" // SetBlockSpaceMatrix
#include "game/core/CabChan.h"
#include "game/core/TheGame.h"      // GetWidth/GetHeight
#include "game/tasks/TaskManager.h"
#include "game/world/GameModule.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/DisplayState.h"
#include "graphics/GfxSurface.h"
#include "graphics/Material.h"
#include "graphics/SurfaceStore.h"
#include "graphics/Texture.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/scene3d/Scene3D.h"
#include "math/Matrix.h"

#include <cstdio>
#include <cstring>

// Грузит материал капель и его 2 маски по имени, выбирает текстуру рефракции из модуля
// glassKey, выделяет offscreen-поверхность капель. Материал на null не проверяется.
TaskWipersGlass::TaskWipersGlass(TheGame* game, BlockBase* rainNode, BlockContainer* glassKey, const char* glass, BlockBase* wiper, BlockSpace* wiperSpace, BlockBase* wiper1, BlockSpace* wiper1Space, BlockBase* wiper2, BlockSpace* wiper2Space)
    : TaskWipersBase(game, 9, wiper, wiperSpace, wiper1, wiper1Space, wiper2, wiper2Space) {
    if (!glassKey) {
        WriteDebugWarning("Key for the frontal glass is absent", 0);
    }
    mGlassKey = glassKey;
    // Модели стёкол лежат вне комнат модуля, копии находятся по имени
    gNamedResourceStorage.ForEachByName(
        "refer_GlassKey",
        [](void* data, void* context) {
            BlockBase* const block = static_cast<BlockBase*>(data);
            if (block && block->mType == BlockType::Ref) {
                static_cast<std::vector<BlockBase*>*>(context)->push_back(block);
            }
        },
        &mGlassKeyCopies);
    DebugLog("Wipers: glass key copies %d", static_cast<int>(mGlassKeyCopies.size()));

    char name[32];
    sprintf(name, "%s", glass);
    Material* mat = NamedResourceStorage::GetByName<Material>(name);
    if (!mat) {
        WriteDebugWarning("Material for drops not found", 0);
        mDropTexture = nullptr;
    } else {
        mDropTexture = mat->mTexture;
    }
    if (!mDropTexture) {
        WriteDebugWarning("Material for drops is not textured", 0);
    } else if (mDropTexture->mDepth != 2) {
        // Капли пишутся в текстуру 16-битными пикселями 4444
        WriteDebugWarning("Texture for drops is not 16-bit", 0);
        mDropTexture = nullptr;
    }
    mRefractTexture = nullptr;
    if (mat && mat->mInternalId >= 0 && glassKey && gRainDetailMode) {
        mRefractTexture = glassKey->mModule->mMaterials[mat->mInternalId].mTexture;
    } else if (mat) {
        mat->mInternalId = -1;
        gScene3D.InvalidateMaterials();
    }

    sprintf(name, "txr\\%s_1.msk", glass);
    mGlass1Mask = NamedResourceStorage::GetByName<Mask>(name);
    if (!mGlass1Mask) {
        WriteDebugWarning("Mask for drops not found", 0);
    }
    sprintf(name, "txr\\%s_2.msk", glass);
    mGlass2Mask = NamedResourceStorage::GetByName<Mask>(name);
    if (!mGlass2Mask) {
        WriteDebugWarning("Mask for drops1 not found", 0);
    }

    mRainNode      = rainNode;
    mWiperMinAngle = -7.0 * 3.1415926 / 180.0; // -7 градусов
    mSpawnRate     = 20.0;
    mWiperLen1     = 61;
    mWiperLen2     = 190;
    mWiperOriginX  = 64;
    mWiperOriginY  = 234;

    if (mDropTexture) {
        GfxSurface* surf = new GfxSurface(mDropTexture);
        mDropSurface     = surf;
        surf->ClearDevice(SurfaceColor::Pixel(0));
    } else {
        mDropSurface = nullptr;
    }
}

TaskWipersGlass::~TaskWipersGlass() {
    if (mDropTexture) {
        mDropTexture->InitAtMemory(nullptr, nullptr, 0);
    }
    delete mDropSurface;
}

// Под kWipersGlassView текстура рефракции получает уменьшенную искажённую копию
// прошлого кадра, текстура капель перезаливается из памяти
void TaskWipersGlass::Process() {
    // Видимость блока дождя rain_node
    if ((mFlags & kWipersRainNode) && mRainNode && (mFlags & kWipersRain)) {
        mRainNode->flags &= ~1u;
    } else if (mRainNode) {
        mRainNode->flags |= 1u;
    }
    TaskWipersBase::Process();

    // Поворот 3 wiper-space матриц на (mWiperAngle - pi/2)
    float ang  = static_cast<float>(mWiperAngle - 1.5707963);
    Matrix rot = Matrix::RotationY(ang);
    SetBlockSpaceMatrix(mWiperSpace, BlockSpace::kMatrixSet, &rot);
    rot = Matrix::RotationY(ang);
    SetBlockSpaceMatrix(mWiper1Space, BlockSpace::kMatrixSet, &rot);
    rot = Matrix::RotationY(ang);
    SetBlockSpaceMatrix(mWiper2Space, BlockSpace::kMatrixSet, &rot);

    const int32 glassList = (mFlags & kWipersGlassView) ? 1 : 0;
    for (BlockBase* copy : mGlassKeyCopies) {
        BlockRef::SetActiveList(copy, glassList);
    }
    if (mFlags & kWipersGlassView) {
        BlockRef::SetActiveList(mGlassKey, 1);
        if (mDropTexture) {
            if (gRainDetailMode && mRefractTexture) {
                // 0x67E448
                static const int32 kWobble[256] = {2, 6, -4, 2, 5, -9, 4, 6, 2, 6, -4, 2, 8, -9, 4, 6, 4, 2, -4, -8, 7, 2, 6, -9, 4, 2, -4, -8, 6, 2, 6, -9, 5, -6, 2, 6, -4, 8, 7, -2, 4, 6, 2, 6, -5, 9, 5, -3, -4, 9, -5, 2, 7, -9, 5, 6, -4, 8, 9, 3, 6, -9, 4, 6, 6, 2, 6, -4, 4, -4, 8, 7, 6, 2, 6, -4, -6, -4, 9, 7, -9, 4, 3, 7, 5, 7, -6, -8, -9, -5, 7, 4, 3, 7, -6, -4, 6, -3, -6, -9, 7, -8, 4, -3, 6, 3, -6, -9, -7, -8, 4, -3, -9, 4, 6, 3, -7, 5, -6, -4, -9, 4, 6, 3, 8, 7, 5, -4, -4, -9, 5, -2, 7, -9, 5, 6, -4, 8, -9, 9, 6, -9, 4, 6, 2, 6, -4, 6, -4, 9, 7, 6, 2, -6, 4, -3, -4, 8, 7, 6, 5, -7, 4, -3, 7, -6, -4, -9, 4, 3, 7, 5, 7, -6, -8, -9, -6, -4, 2, 8, -9, 4, 6, 2, -6, -4, 2, 5, -9, 4, 6, 2, 6, 2, 6, -5, 9, 5, -3, 5, 6, 2, 6, -4, 8, 7, -2, 4, -8, 9, 3, 6, -9, -4, 6, -4, -9, 5, 2, 7, -9, -5, 6, -4, 2, 6, -4, -6, -4, 9, 7, 6, 2, 6, -4, 4, -4, 8, 7, 6, 2, -4, -8, 6, 2, 6, -9, 4, -2, -4, -8, 7, 2, 6, -9, 4};
                GlassCapture capture;
                if (!gCabChan || !gCabChan->GetGlassCaptureGrid(&capture)) {
                    capture.SetSourceRect(20.0f, 50.0f, static_cast<float>(mTheGame->GetWidth() - 41), static_cast<float>(mTheGame->GetHeight() - 100));
                }
                capture.mWobble = kWobble;
                capture.mTick   = mTheGame->mTaskManager.mTickCount;
                if (gSurfaces.PrepareGlassTarget(mRefractTexture, &capture)) {
                    gFrameRenderer.RequestGlassCapture(capture);
                }
            }
            mDropTexture->CreateSurface(0, nullptr, 1.0);
        }
    } else {
        BlockRef::SetActiveList(mGlassKey, 0);
    }
    Task::AddNodeToManager(1);
}
