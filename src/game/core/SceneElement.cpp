#include "game/core/SceneElement.h"

#include "audio/Sound.h" // gAudioInitialized
#include "audio/SoundDevice.h"
#include "audio/SoundGlobals.h"
#include "core/GameApp.h"
#include "core/GameClock.h"
#include "core/Log.h"
#include "game/ai/Player.h" // gStateDumpFile
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockBase.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockEnv.h"
#include "game/blocks/BlockRef.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/BlockRoomDesc.h"
#include "game/blocks/BlockSpace.h"
#include "game/blocks/model/BlockModel6.h"
#include "game/blocks/model/BlockModel7.h"
#include "game/blocks/model/ModelElement.h"
#include "game/blocks/model/StaticMeshBuilder.h"
#include "game/core/CabChan.h"
#include "game/core/GameBase.h" // GetFullPath (mGamePath - поле уровня GameBase)
#include "game/core/ModuleLoadContext.h"
#include "game/core/TheGame.h"
#include "game/items/MovingItem.h"
#include "game/marine/MarineGlobals.h"
#include "game/marine/MarineNode.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/world/GameModule.h"
#include "game/world/NamedResourceStorage.h"
#include "game/world/OffscreenLamps.h"
#include "game/world/OverlayModule.h"
#include "game/world/Room.h"
#include "game/world/RoomRenderParams.h"
#include "game/world/SceneView.h"
#include "graphics/DisplayState.h"
#include "graphics/GfxSurface.h"
#include "graphics/Mask.h"
#include "graphics/Material.h"
#include "graphics/MirrorObj.h"
#include "graphics/Mirrors.h"
#include "graphics/RenderStats.h"
#include "graphics/Renderer.h"
#include "graphics/Texture.h"
#include "graphics/scene3d/Scene3D.h"
#include "io/ConfigHelpers.h"
#include "io/FilePath.h"
#include "io/GameFile.h"
#include "ui/menu/MenuGraphics.h" // gMenuGraphics

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <new>
#include <string>

// 0x5D9EE0
SceneElement::SceneElement(ScreenElement* parent, Rect* rect, Room* room, RoomRenderParams* iniParams)
    : ScreenElement(parent, rect, static_cast<int>(gGameApp.mDrawFlags) & GfxSurface::kZBuffer), mCurrentRoom(room) {
    mView.SetTarget(pGraphicsData);
    mIniParams = iniParams;
    bFlags |= kScreenShown;
}

// 0x5D9C70
SceneElement::SceneElement(ScreenElement* parent, Rect* rect, TheGame* game)
    : ScreenElement(parent, rect, static_cast<int>(gGameApp.mDrawFlags) & GfxSurface::kZBuffer) {
    mView.SetTarget(pGraphicsData);
    bFlags |= kScreenShown;
    mIniParams = &game->mIniParamsData;
}

int SceneElement::SetupViewport() {
    pGraphicsData->SetupViewport();
    if (mGameModules && mGameModules->mBackFileCount && (gGameApp.mDrawFlags & GfxSurface::kTextureBlit) && gGameApp.mAppActive) {
        mGameModules->mBackFiles[0]->AllocSurface(0);
    }
    return 0;
}

int SceneElement::DrawProfilerStats(ScreenElement* target, int y) {
    GameApp* const app = &gGameApp;
    if (!(app->mStateFlags & GameApp::kAppStatistic) || !target) {
        return y;
    }
    Font* const font = static_cast<Font*>(app->mMenuFont);
    if (!font) {
        return y;
    }
    const double scale = app->mScaleTime;
    if ((app->mStateFlags & (GameApp::kAppStatistic | GameApp::kAppStatisticFull)) != (GameApp::kAppStatistic | GameApp::kAppStatisticFull)) {
        return y;
    }

    GfxSurface* const surface = target->pGraphicsData;
    DrawMenuText(surface, 50, y, font, "ch", 5, 0);
    int32 setup = static_cast<int32>(scale * setupTime);
    int32 rest  = static_cast<int32>((drawTime - setupTime - unkTime) * scale);
    int32 draw  = static_cast<int32>(scale * drawTime);
    DrawHLine(surface, y, 100, draw + 100, SurfaceColor::Index(7));
    DrawHLine(surface, y - 1, 100, draw + 100, SurfaceColor::Index(7));
    DrawHLine(surface, y - 2, 100, draw + 100, SurfaceColor::Index(7));
    DrawHLine(surface, y - 3, 100, setup + 100, SurfaceColor::Index(5));
    DrawHLine(surface, y - 4, 100, setup + 100, SurfaceColor::Index(5));
    setup += 0x69;
    DrawHLine(surface, y - 3, setup, rest + 0x69, SurfaceColor::Index(5));
    DrawHLine(surface, y - 4, setup, rest + 0x69, SurfaceColor::Index(5));
    rest += 0x6E;
    draw += 0x6E;
    DrawHLine(surface, y - 3, rest, draw, SurfaceColor::Index(5));
    DrawHLine(surface, y - 4, rest, draw, SurfaceColor::Index(5));

    DrawMenuText(surface, 50, y - 10, font, "tree", 5, 0);
    for (int32 i = 0; i < 3; ++i) {
        DrawHLine(surface, y - 10 - i, 100, static_cast<int32>((mSceneTime - mFacesTime) * scale) + 100, SurfaceColor::Index(5));
    }
    DrawMenuText(surface, 50, y - 20, font, "geom", 5, 0);
    for (int32 i = 0; i < 3; ++i) {
        DrawHLine(surface, y - 20 - i, 100, static_cast<int32>((mFacesTime - mRasterTime) * scale) + 100, SurfaceColor::Index(5));
    }
    DrawMenuText(surface, 50, y - 30, font, "fill", 5, 0);
    for (int32 i = 0; i < 3; ++i) {
        DrawHLine(surface, y - 30 - i, 100, static_cast<int32>(mRasterTime * scale) + 100, SurfaceColor::Index(5));
    }

    const Renderer* const r = &gRenderer;
    char text[128];
    const int32* const sw = r->mStatSwFacesByKind;
    sprintf(text, "old %5d %5d %5d %5d %5d %5d %5d %5d | %d", r->mStatSwFaces, sw[0], sw[1], sw[2], sw[3], sw[4], sw[5], sw[6], sw[7]);
    DrawMenuText(surface, 50, y - 40, font, text, 7, 0);
    const int32* const hw = r->mStatHwFaces;
    sprintf(text, "set %5d %5d %5d %5d %5d %5d %5d %5d | %d", hw[0], hw[1], hw[2], hw[3], hw[4], hw[5], hw[6], hw[7], r->mStatHwMeshes);
    DrawMenuText(surface, 50, y - 50, font, text, 7, 0);
    const int32* const st = r->mStatStripFaces;
    sprintf(text, "str %5d %5d %5d %5d %5d %5d %5d %5d | %d", st[0], st[1], st[2], st[3], st[4], st[5], st[6], st[7], st[8]);
    DrawMenuText(surface, 50, y - 60, font, text, 7, 0);
    DrawMenuText(surface, 50, y - 70, font, "      f     t     d     td    i     ti    di    tdi    c", 7, 0);
    sprintf(text, "col %d", r->mColFacesTested);
    DrawMenuText(surface, 50, y - 80, font, text, 7, 0);
    return y - 100;
}

// 0x5DA710
SceneElement::~SceneElement() {
    if (mGameModules && !(bFlags & kScreenForeignModules)) {
        UnloadAllModules();
    }
}

// 0x5DA570 (слот 10)
void SceneElement::InitGraphicsData(int width, int height, int depth, int flags) {
    ScreenElement::InitGraphicsData(width, height, depth, flags);
    mView.SetTarget(pGraphicsData);
}

// 0x5DA630 (слот 11)
void SceneElement::InitGraphicsRect(Rect rect) {
    ScreenElement::InitGraphicsRect(rect);
    mView.SetTarget(pGraphicsData);
}

// Контекст обхода при сшивке и расшивке порталов между модулями
struct PortalLinkContext {
    GameModule* mModuleList = nullptr; // голова списка модулей, в нём ищется сосед по имени
    GameModule* mModule     = nullptr; // модуль, чьи порталы сшиваются или снимаются
    BlockBase* mRoot        = nullptr; // корень поддерева портала, на который вешается обратная связь
};

// --- Разрешение name-режимных RoomDesc-порталов между модулями --------------
// name-режим RoomDesc (флаг PortalNamed) хранит пару имён "mRoomName0:mRoomName1" =
// <имя модуля>:<имя комнаты>.

// 0x5D8BE0 - обратная привязка: в поддереве найденной комнаты найти name-режимные RoomDesc, чья пара
// (модуль == целевой модуль, комната == корень поддерева) указывает назад на этот корень, и привязать их к нему.
// Всегда -1 (полный обход)
static int LinkRoomDescBack(BlockBase* block, void* context) {
    const PortalLinkContext* ctx = static_cast<const PortalLinkContext*>(context);
    if (block->mType == BlockType::RoomDesc && (block->IsFlagSet(BlockFlag::PortalNamed))) {
        BlockRoomDesc* rd        = (BlockRoomDesc*)block;
        GameModule* targetModule = ctx->mModule;
        BlockBase* root          = ctx->mRoot;
        if (!strcmp(targetModule->mModuleName, rd->mRoomName0) && !strcmp(root->mName, rd->mRoomName1)) {
            rd->mLinkedBlock = root;
        }
    }
    return -1;
}

// 0x5D8B70 - обойти поддерево найденной комнаты room, симметрично привязывая её обратные порталы к root.
// targetModule - целевой (не базовый) модуль
static void LinkPortalsToRoom(GameModule* targetModule, BlockBase* root, BlockBase* room) {
    PortalLinkContext ctx;
    ctx.mModule = targetModule;
    ctx.mRoot   = root;
    room->TraverseTree(LinkRoomDescBack, &ctx);
}

// 0x5D92F0 - колбэк-диспетчер ResolveModulePortals: для каждого name-режимного RoomDesc целевого модуля найти
// в списке базового модуля модуль с именем mRoomName0, в нём - комнату mRoomName1, привязать портал к ней
// (mLinkedBlock) и симметрично привязать обратные порталы её поддерева. Всегда -1 = полный обход
static int ResolveRoomDescLink(BlockBase* block, void* context) {
    const PortalLinkContext* ctx = static_cast<const PortalLinkContext*>(context);
    if (block->mType != BlockType::RoomDesc || !(block->IsFlagSet(BlockFlag::PortalNamed))) {
        return -1;
    }
    BlockRoomDesc* rd = (BlockRoomDesc*)block;

    // Найти модуль по имени mRoomName0 в списке базового модуля
    GameModule* linkedModule = ctx->mModuleList;
    while (linkedModule) {
        if (linkedModule->mModuleName && !strcmp(linkedModule->mModuleName, rd->mRoomName0)) {
            break;
        }
        linkedModule = (GameModule*)linkedModule->mNext;
    }
    if (!linkedModule) {
        return -1;
    }

    // Найти комнату по имени mRoomName1 в списке комнат найденного модуля
    BlockBase* room = (BlockBase*)linkedModule->mRoomBlocks;
    if (!room) {
        return -1;
    }
    while (strcmp(room->mName, rd->mRoomName1)) {
        if (!room->mNext) {
            return -1;
        }
        room = (BlockBase*)room->mNext;
    }

    // Прямая привязка + симметричная обратная по поддереву комнаты
    BlockBase* root = rd->GetRoot();
    LinkPortalsToRoom(ctx->mModule, root, room);
    rd->mLinkedBlock = room;
    return -1;
}

// 0x5D9280 (слот 20) - разрешить name-режимные RoomDesc-порталы указанного модуля (не базового): сшить
// их с комнатами соседних модулей. Render-данные к этому моменту уже запечены
int SceneElement::ResolveModulePortals(GameModule* module) {
    if (!module || mGameModules == module) {
        return 0;
    }
    PortalLinkContext ctx;
    ctx.mModuleList = mGameModules;
    ctx.mModule     = module;
    return module->TraverseTree(ResolveRoomDescLink, &ctx);
}

// --- Машина загрузки модуля (слот 21) и её хелперы ---------------------------

// --- Снятие name-режимных RoomDesc-порталов при выгрузке модуля ---

// 0x5D9450 - в поддереве комнаты обнулить привязку у name-режимных RoomDesc, чей mRoomName0 == имя
// выгружаемого модуля (mRoomName1 и root не сверяются)
static int ClearBackLinkCallback(BlockBase* block, void* context) {
    const PortalLinkContext* ctx = static_cast<const PortalLinkContext*>(context);
    if (block->mType == BlockType::RoomDesc && (block->IsFlagSet(BlockFlag::PortalNamed))) {
        BlockRoomDesc* rd        = (BlockRoomDesc*)block;
        GameModule* targetModule = ctx->mModule;
        if (!strcmp(targetModule->mModuleName, rd->mRoomName0)) {
            rd->mLinkedBlock = nullptr;
        }
    }
    return -1;
}

// 0x5D93F0 - обойти поддерево комнаты, обнуляя её обратные порталы к целевому модулю
static void UnlinkPortalsFromRoom(GameModule* targetModule, BlockBase* room) {
    PortalLinkContext ctx;
    ctx.mModule = targetModule;
    room->TraverseTree(ClearBackLinkCallback, &ctx);
}

// 0x5D9550 - колбэк обхода выгружаемого модуля: для каждого name-режимного RoomDesc найти в списке
// базового модуля модуль mRoomName0, в нём - комнату mRoomName1, симметрично снять её обратные порталы
// и обнулить mLinkedBlock самого RoomDesc
static int UnlinkRoomDescCallback(BlockBase* block, void* context) {
    const PortalLinkContext* ctx = static_cast<const PortalLinkContext*>(context);
    if (block->mType != BlockType::RoomDesc || !(block->IsFlagSet(BlockFlag::PortalNamed))) {
        return -1;
    }
    BlockRoomDesc* rd = (BlockRoomDesc*)block;

    // Найти модуль по имени mRoomName0 в списке базового модуля
    GameModule* linkedModule = ctx->mModuleList;
    if (!linkedModule) {
        return -1;
    }
    while (strcmp(linkedModule->mModuleName, rd->mRoomName0)) {
        if (!linkedModule->mNext) {
            return -1;
        }
        linkedModule = (GameModule*)linkedModule->mNext;
    }

    // Найти комнату по имени mRoomName1 в списке комнат найденного модуля
    BlockBase* room = (BlockBase*)linkedModule->mRoomBlocks;
    if (!room) {
        return -1;
    }
    while (strcmp(room->mName, rd->mRoomName1)) {
        if (!room->mNext) {
            return -1;
        }
        room = (BlockBase*)room->mNext;
    }

    UnlinkPortalsFromRoom(ctx->mModule, room);
    rd->mLinkedBlock = nullptr;
    return -1;
}

void SceneElement::UnloadModule(GameModule* module) {
    // Модуль удаляется и в потоке загрузки: список ламп забывает его здесь, в главном
    OffscreenLamps::Invalidate();
    GameModule* baseModule = mGameModules;
    if (baseModule == module) {
        return;
    }
    if (baseModule == mCurrentRoom->GetRoom()->mModule) {
        LogError("Try to unload module with viewer", module->mModuleName);
    }
    if (gMarineNode) {
        gMarineNode->ForgetModule(module);
    }
    PortalLinkContext ctx;
    ctx.mModuleList = baseModule;
    ctx.mModule     = module;
    module->TraverseTree(UnlinkRoomDescCallback, &ctx);
}

// 0x5D99A0 - колбэк stage 0: для каждого name-режимного RoomDesc с разрешённой привязкой (mLinkedBlock)
// выгружает модуль привязанного блока, снимает его из списка модулей и кладёт в кольцо ctx на отложенное
// удаление (снесёт stage 1). Всегда -1 = полный обход
static int UnloadLinkedModuleCallback(BlockBase* block, void* context) {
    ModuleLoadContext* ctx = (ModuleLoadContext*)context;
    if (block->mType != BlockType::RoomDesc || !(block->IsFlagSet(BlockFlag::PortalNamed))) {
        return -1;
    }
    BlockBase* linked = ((BlockRoomDesc*)block)->mLinkedBlock;
    if (!linked) {
        return -1;
    }
    GameModule* module  = linked->mModule;
    SceneElement* owner = (SceneElement*)ctx->owner;

    MovingItem::MoveRoomsOutOfModule(module);
    ModuleRegistry* registry = owner->GetModuleRegistry();
    if (registry) {
        MovingItem::MoveRecordsToModule(module, registry);
        registry->NotifyUnloaded(module->mModuleName);
    }
    owner->UnloadModule(module);
    module->Remove(); // снять из списка модулей

    // положить в кольцо отложенного удаления (переполнение - только лог)
    ctx->unloadRing[ctx->unloadWrite] = module;
    int next                          = (ctx->unloadWrite + 1) % 100;
    if (next == ctx->unloadRead) {
        LogError("DL Module to delete too many");
    }
    ctx->unloadWrite = next;
    return -1;
}

// 0x5D9A30 (слот 21) - пошаговая машина загрузки модуля.
// stage 0 - обход модуля текущей комнаты колбэком UnloadLinkedModuleCallback: снять portal-привязки к уходящим
// модулям и накопить их в кольце;
// stage 1 - снести накопленные модули из кольца и загрузить новый .b3d/.res (пути слот 22, LoadGameModule),
// результат в ctx->loadedModule;
// stage 2 - ProcessLink, регистрация в реестре (слот 28), пост-обработка (слот 23) и привязка порталов
// нового модуля (слот 20)
int SceneElement::LoadModuleStage(char* moduleName, int stage, void* context) {
    ModuleLoadContext* ctx = (ModuleLoadContext*)context;

    if (stage == 0) {
        ctx->owner             = this;
        GameModule* roomModule = mCurrentRoom->GetRoom()->mModule;
        roomModule->TraverseTree(UnloadLinkedModuleCallback, ctx);
        return 0;
    }

    if (stage == 1) {
        // слить кольцо отложенной выгрузки
        while (ctx->unloadWrite != ctx->unloadRead) {
            delete ctx->unloadRing[ctx->unloadRead];
            ctx->unloadRing[ctx->unloadRead] = nullptr;
            ctx->unloadRead                  = (ctx->unloadRead + 1) % 100;
        }

        // построить пути (слот 22) и загрузить новый модуль
        std::string modulePath;
        std::string b3dName;
        std::string resName;
        GetPathsForModuleName(moduleName, modulePath, b3dName, resName);
        ctx->loadedModule = LoadGameModule(modulePath.data(), b3dName.data(), resName.data());
        if (!ctx->loadedModule) {
            LogError("Incorrect module name ", moduleName);
        }
        return ctx->loadedModule != nullptr;
    }

    if (stage == 2) {
        UploadModuleStaticMeshes(ctx->loadedModule);
        const char* err = gNamedResourceStorage.ProcessLink();
        if (err) {
            LogError(err);
        }
        ModuleRegistry* registry = GetModuleRegistry(); // слот 28
        if (registry) {
            registry->AddModule(moduleName);
            OnModuleLoaded(ctx->loadedModule); // слот 23
            registry->NotifyLoaded(moduleName);
        }
        ResolveModulePortals(ctx->loadedModule); // слот 20
        if (ctx->loadedModule) {
            ctx->loadedModule->SetBackgroundLoading(false);
        }
        return ctx->loadedModule != nullptr;
    }

    return 0;
}

// 0x5D9BA0 (слот 22) - пути по имени модуля: ".\\", name.b3d, name.res. У TheGame слот переопределён
// (пути с учётом mGamePath)
int SceneElement::GetPathsForModuleName(const char* moduleName, std::string& outPath, std::string& outB3dName, std::string& outResName) {
    outPath    = ".\\";
    outB3dName = std::string(moduleName) + ".b3d";
    outResName = std::string(moduleName) + ".res";
    return 0;
}

// --- Хелперы рендер-слотов 24..27 ---

void ApplyRoomParams(RenderView& view, const RoomRenderParams& ini) {
    view.mDetailPercent = std::clamp(100 - ini.mDetailLevel, 0, 100);
    view.mScreenScale   = ini.mScreenScale;
    view.mFarPlane      = ini.mFarPlane;
    view.mNearPlane     = ini.mNearPlane;
    SetViewEnvironment(view, ini);
}

void CollectRoomLayer(CollectedView& out, Room* room, BlockBase* block, const RoomRenderParams& ini, int flags, const RenderView& base, const ModelInstanceState* state) {
    RenderView& view = out.EditView();
    view             = base;
    ApplyRoomParams(view, ini);

    Matrix camera;
    Matrix proj;
    room->BuildCamera(view, &camera, &proj);
    out.SetCamera(camera, proj);

    RenderCollector& collector = out.GetCollector();
    collector.BeginList();
    collector.SetInstanceState(state);
    block->Collect(flags, collector);
    collector.SetInstanceState(nullptr);
    collector.EndList();
}

void DrawRoomLayer(const CollectedView& view, Room* room, BlockBase* block, int flags, Renderer* renderer) {
    renderer->BeginView(view);
    room->CaptureDebugCamera(*renderer);

    // Зеркальные комнаты (GetMirrorFlag) отражают геометрию, поэтому у них
    // обратный порядок обхода: CCW против обычного CW
    renderer->GetScene().SetCull(room->GetMirrorFlag() ? rhi::CullMode::Back : rhi::CullMode::Front);

    renderer->SetupFromGameModule(block->mModule);
    renderer->ReplayView(view, flags);
}

// 0x5DFE90 (слот 24) - углы Эйлера из копии матрицы: X как есть, Y/Z с инверсией знака. Возвращает outZ
// (= -rZ), вызыватели результат игнорируют
double SceneElement::GetMatrixRot(Matrix* out, float* outX, float* outY, float* outZ) {
    double px, py, pz, rX, rY, rZ;
    out->GetPosAndRot(&px, &py, &pz, &rX, &rY, &rZ);
    *outX = (float)rX;
    *outY = (float)-rY;
    *outZ = (float)-rZ;
    return -rZ;
}

void SceneElement::PrepareRender() {
    CollectLayers(*mIniParams);
}

void SceneElement::CollectLayers(const RoomRenderParams& params) {
    mLayersCollected = false;
    if (!mCurrentRoom) {
        return;
    }
    mView.mFrameMarker = mGameModules->mFrameCounter++;
    if (mBackgroundObject) {
        const ModelInstanceState* const state = PlaceBackground();
        CollectLayer(mBackgroundView, mBackgroundObject, WithSkyEnvironment(params), state);
    }
    if (BlockBase* const room = mCurrentRoom->GetRoom()) {
        CollectLayer(mRoomView, room, params);
    }
    if (mForegroundObject) {
        CollectLayer(mForegroundView, mForegroundObject, params);
    }
    mLayersCollected = true;
}

void SceneElement::CollectLayer(CollectedView& view, BlockBase* block, const RoomRenderParams& params, const ModelInstanceState* state) {
    CollectRoomLayer(view, mCurrentRoom, block, params, 1, mView, state);
    gSceneViewCollection.Finish(view);
    gRenderer.PrepareListed(view, 1);
}

// Кадр скайдома по back-файлу; пространство скайдома у камеры вида, высота сжата к плоскости отсчёта
const ModelInstanceState* SceneElement::PlaceBackground() {
    mSkyState.SetList(mSkyDomeKey, mIniParams->mBackFile < 0 ? 0 : mIniParams->mBackFile + 1);
    if (!mSkyDomeSpace) {
        return &mSkyState;
    }
    Matrix spaceMat = kIdentityMatrix;
    mCurrentRoom->GetSpace()->GetMatrix(spaceMat);
    const double base = mIniParams->mSkyDomeBaseZ;
    const float z     = (float)((spaceMat.pos.z - base) * mIniParams->mSkyDomeZScale + base);
    mSkyState.SetMatrix(mSkyDomeSpace, Matrix::Translation(spaceMat.pos.x, spaceMat.pos.y, z));
    return &mSkyState;
}

// 0x5DF610 (слот 25) - отрисовка текущей комнаты: PreRender root-блока под единичными матрицами, затем
// собранный слой комнаты
void* SceneElement::RenderRoom() {
    BlockBase* roomBlock = mCurrentRoom->GetRoom();
    if (roomBlock) {
        roomBlock->PreRender(BlockBase::kDrawSkipSound, &gIdentityMatrix, &gIdentityMatrix, &gRenderer);
        if (mLayersCollected) {
            DrawRoomLayer(mRoomView, mCurrentRoom, roomBlock, 1, &gRenderer);
        }
    }
    return nullptr;
}

// 0x5DF890 (слот 26) - отрисовка фона: из матрицы пространства комнаты берутся углы обзора, рисуется слой
// террейна, затем собранный слой mBackgroundObject
void* SceneElement::RenderBackground() {
    Matrix spaceMat = kIdentityMatrix;
    mCurrentRoom->GetSpace()->GetMatrix(spaceMat);

    float yaw, pitch, fov;
    GetMatrixRot(&spaceMat, &yaw, &pitch, &fov);

    if (mIniParams->mBackFile >= 0) {
        mGameModules->RenderTerrainLayer(mCurrentRoom, yaw, pitch, fov, pGraphicsData, mIniParams);
    }
    BlockBase* bg = (BlockBase*)mBackgroundObject;
    if (!bg) {
        return nullptr;
    }
    if (mLayersCollected) {
        DrawRoomLayer(mBackgroundView, mCurrentRoom, bg, 1, &gRenderer);
    }
    bg->PreRender(BlockBase::kDrawSkipSound, &gIdentityMatrix, &gIdentityMatrix, &gRenderer);
    return nullptr;
}

// 0x5DFF00 (слот 27) - отрисовка переднего плана (mForegroundObject)
void* SceneElement::RenderForeground() {
    BlockBase* fg = (BlockBase*)mForegroundObject;
    if (fg && mLayersCollected) {
        DrawRoomLayer(mForegroundView, mCurrentRoom, fg, 1, &gRenderer);
    }
    return nullptr;
}

// Префикс каталога модуля: ".\\" означает текущий каталог и в путь не попадает
static std::string ModuleFolderPrefix(const char* folder) {
    return strcmp(folder, ".\\") ? folder : "";
}

// Замена всего после последней точки; без точки путь не меняется
static bool ReplaceExtension(std::string& path, const char* ext) {
    const size_t dot = path.rfind('.');
    if (dot == std::string::npos) {
        return false;
    }
    path.replace(dot + 1, std::string::npos, ext);
    return true;
}

// 0x5D2F00 - доступная память, константа
static int32 GetAllowedMemory() {
    return 1000000;
}

// 0x568F60 - режим глубины экрана для выбора ресурсов по MenuGraphics (mVideoIni, mDepthMode): 3 при
// mDepthMode != 3, иначе 2
int32 GetDepthModeForRes() {
    if ((gMenuGraphics->GetVideoIni() & MenuGraphics::kVideoDepthMask) == 1) {
        return kResDepth8;
    }
    return gMenuGraphics->GetDepthMode() != kPixel555 ? kResDepth16 : kResDepth15;
}

// 0x5E9F90 - текст ошибки загрузки модуля по коду
static const char* GameModuleGetErrById(int32 id) {
    switch (id) {
        case kLoadErrorFileNotFound:
            return "File not found";
        case kLoadErrorNoMemory:
            return "Memory not enough";
        case kLoadErrorFormat:
            return "Unsupport format\n(Impossible conver rgb to palette may be)";
        default:
            return "Unrecognized error";
    }
}

// --- Звуковая подсистема -------------------------------------------------

// 0x5FCDB0 - инициализация звуковой подсистемы, идемпотентна. Устройство открывает SoundLib_Init, колбэк
// очистки слота - ReleaseResSoundSlot
static void InitAudioSubsystem() {
    if (gAudioInitialized) {
        return;
    }
    gAudioInitialized = 1;
    gSoundFilesCount  = 0;
    gSoundFiles       = 0;
    SoundLib_Init(10, ReleaseResSoundSlot);
    // Громкость меню звука применяется только со стартом сессии; до неё (заставки,
    // главное меню, загрузка) устройство звучало бы на полной громкости
    const char* const cfg = gGameApp.mConfigFileName;
    int32 sfxVol          = 0;
    int32 midiVol         = 0;
    GetPrivateProfileInt2("EFFECTS", "sfxvol", 50, &sfxVol, cfg);
    GetPrivateProfileInt2("EFFECTS", "midivol", 50, &midiVol, cfg);
    SetMasterVolumeScaled(static_cast<float>(sfxVol * 0.01));
    SetMidiVolume(static_cast<double>(sfxVol * midiVol) * 0.0001);
    gVoiceGeneration = 0;
    for (int32 i = 0; i < 32; ++i) {
        gResSounds[i] = nullptr;
    }
}

// --- Загрузчик ресурса модуля --------------------------------------------

// 0x5DAC10 - подбор и открытие ресурса модуля: пробы расширений rmp("rb") -> res("rb") -> PRO("r") -> pro("r").
// Возврат: 3 rmp, 2 res, 1 pro/PRO - в том числе если файл не найден: тогда LoadRes и fclose получают
// f == nullptr; 0 - в имени нет точки. Расширение fileName заменяется на найденное
static int32 OpenAndLoadModuleRes(GameModule* resFile, const char* subFolder, std::string& fileName) {
    if (fileName.rfind('.') == std::string::npos) {
        return 0;
    }

    int32 code = GameModule::kResFormatPacked;
    ReplaceExtension(fileName, "rmp");
    FILE* f = FilePath::OpenFile(fileName.c_str(), "rb");
    if (!f) {
        code = GameModule::kResFormatBinary;
        ReplaceExtension(fileName, "res");
        f = FilePath::OpenFile(fileName.c_str(), "rb");
        if (!f) {
            code = GameModule::kResFormatText;
            ReplaceExtension(fileName, "PRO");
            f = FilePath::OpenFile(fileName.c_str(), "r");
            if (!f) {
                ReplaceExtension(fileName, "pro"); // code остаётся kResFormatText
                f = FilePath::OpenFile(fileName.c_str(), "r");
                if (!f) {
                    LogError("*.pro/*.res file is absent", fileName.c_str());
                }
            }
        }
    }

    // GameModule::LoadRes: nullptr при успехе либо строка ошибки (имя ресурса / "num materials" / "illegal keyword %s")
    const char* err = resFile->LoadRes(subFolder, f, code, fileName.c_str());
    if (err) {
        if (GetAllowedMemory() < 150000) {
            LogError("Not enough memory\n");
        }
        const char* byId          = GameModuleGetErrById(gModuleLoadingError);
        const std::string message = std::string("A problem was found in the resource file of ") + resFile->mModuleName + " module. (" + err + ")(" + byId + ")";
        LogError(message.c_str());
    }

    if (code == 1) {
        fclose(f); // f может быть nullptr
    }
    return code;
}

// --- Колбэк построения render-данных --------------------------------------

// 0x5DB5E0 - колбэк-диспетчер BuildRenderData по mType листового элемента. Всегда -1 = полный обход
static int BuildRenderDataCallback(BlockBase* block, void* context) {
    RenderBuildContext* ctx = static_cast<RenderBuildContext*>(context);
    switch (block->mType) {
        case BlockType::ModelElement: {
            ((ModelElement*)block)->BuildRenderData(ctx);
            break;
        }
        case BlockType::Model6: {
            ((BlockModel6*)block)->BuildRenderData(ctx);
            break;
        }
        case BlockType::Model7: {
            ((BlockModel7*)block)->BuildRenderData(ctx);
            break;
        }
        default: {
            break;
        }
    }
    return -1;
}

// 0x5DAE10
GameModule* SceneElement::LoadGameModule(char* modulePath, char* b3dName, char* resName) {
    // --- имя b3d: снять обрамляющие кавычки, отрезать расширение (.b3d) ---
    std::string b3dFile = b3dName;
    if (!b3dFile.empty() && b3dFile[0] == '"') {
        b3dFile.erase(0, 1);
        if (!b3dFile.empty()) {
            b3dFile.pop_back();
        }
    }
    if (b3dFile.size() < 5) {
        LogError("Incorrect b3d file name");
    }
    const std::string moduleName = b3dFile.substr(0, b3dFile.size() - 4);

    // --- создать GameModule и вставить в список модулей ---
    GameModule* module = new GameModule(moduleName.c_str());
    module->SetBackgroundLoading(!gSceneResources.IsDeviceThread());
    // Главный поток обходит список модулей во время фоновой загрузки: признак и
    // связи нового модуля видны до того, как модуль попадает в список
    std::atomic_thread_fence(std::memory_order_release);

    GameModule* head = mGameModules;
    if (head) {
        if (head->mPaletteTextures) {
            module->InsertAfter(head); // новый модуль - вторым в списке
        } else {
            head->InsertAfter(module); // старую голову - после нового
            std::atomic_thread_fence(std::memory_order_release);
            mGameModules = module;     // новый - головой
        }
    } else {
        mGameModules = module;
    }

    // --- собрать путь к .b3d и загрузить ---
    std::string path = ModuleFolderPrefix(modulePath) + b3dFile;

    FILE* f = FilePath::OpenFile(path.c_str(), "rb");
    if (!f) {
        LogError((path + " is not found").c_str());
    }

    void (*cb)(void) = mDrawLoadingBarFunc;
    if (cb) {
        cb();
    }
    module->mLoadProgressCallback = mDrawLoadingBarFunc;
    gNamedResourceStorage.SetCurrentModule(module);

    if (!module->LoadB3D(f)) {
        if (GetAllowedMemory() < 500000) {
            LogError("Not enough memory\n");
        }
        LogError("*.b3d is bad");
    }
    fclose(f);

    // --- собрать путь к ресурсу (при resName == nullptr остаётся путь от .b3d) ---
    if (resName) {
        path = ModuleFolderPrefix(modulePath) + resName;
    }
    if (path.find('.') == std::string::npos) {
        path += '.';
    }

    if (gGameApp.mSoundEnabled) {
        InitAudioSubsystem();
    }

    int32 format = OpenAndLoadModuleRes(module, modulePath, path);
    if (!format) {
        if (mGameModules == module) {
            mGameModules = nullptr;
        }
        delete module;
        module = nullptr;
    }

    // --- заменить расширение на "ovl" и создать OverlayModule ---
    if (ReplaceExtension(path, "ovl")) {
        // rmp и res - аппаратный формат (общая память off)
        const bool useCommonMem = format != 2 && format != 3;
        module->mOvlFile        = new OverlayModule(path.c_str(), module, useCommonMem);
    }

    // --- back-file поверхность (при kTextureBlit приложения) ---
    if (module->mBackFileCount && (gGameApp.mDrawFlags & GfxSurface::kTextureBlit)) {
        module->mBackFiles[0]->AllocSurface(0);
    }

    // --- проброс color-key/ITX флагов на текстуры материалов ---
    for (int32 i = 0; i < module->mMaterialCount; ++i) {
        Material& mat = module->mMaterials[i];
        if (mat.mFlags & MATERIAL_HAS_TTX) {
            module->mTextureFiles[mat.mTextureId]->mFlags |= TEXTURE_COLOR_KEY;
        }
        if (mat.mFlags & MATERIAL_HAS_ITX) {
            Texture* tex = module->mTextureFiles[mat.mTextureId];
            if (!(tex->mFlags & TEXTURE_COLOR_KEY)) {
                tex->mFlags |= TEXTURE_ITX;
            }
        }
    }

    // --- маски: применить палитру текущей головы списка ---
    for (int32 k = 0; k < module->mMaskCount; ++k) {
        if (!mGameModules->mPaletteTextures) {
            LogError("Module has masks and has not palette");
        }
        module->mMasks[k]->UsePalette(*mGameModules->mPaletteTextures);
    }

    // --- render-данные мешей + поверхности текстур/масок ---
    if (!mGameModules->mPaletteTextures) {
        LogError("Base module have not palette");
    }
    GraphicsPalette* basePalette = *mGameModules->mPaletteTextures;

    RenderBuildContext context;
    context.mMaterials   = module->mMaterials;
    context.mBasePalette = basePalette->mColors;
    module->TraverseTree(BuildRenderDataCallback, &context);
    BuildModuleStaticMeshes(module);

    for (int32 i = 0; i < module->mMaterialCount; ++i) {
        Material& mat = module->mMaterials[i];
        if (!(mat.mFlags & MATERIAL_HAS_TEXTURE)) {
            continue;
        }
        Texture* tex = mat.mTexture;
        if (mat.mFlags & MATERIAL_NOTILE) {
            tex->mFlags |= TEXTURE_NOTILE;
        }
        if ((tex->mFlags & TEXTURE_LOADED) && !(tex->mFlags & TEXTURE_HAS_SURFACE)) {
            if (!tex->AllocSurface((tex->mFlags & TEXTURE_STREAMED) != 0)) {
                WriteDebugWarning(mat.mName, 0);
            }
            if (tex->mTextureFormat == TextureBump) {
                mat.mFlags |= MATERIAL_HAS_BUMP;
            }
            if (tex->mFlags & TEXTURE_COLOR_KEY) {
                // color-key из палитры в формате 565 (обе границы равны). Пиксель 888 сравнивается
                // приведённым к 565, у 8888 ключа нет - прозрачность из альфы
                const RGB& col = basePalette->mColors[mat.mColorId];
                uint32 key     = (((uint32)(col.r & 0xF8) << 5 | (col.g & 0xFC)) << 3) | (col.b >> 3);
                tex->SetSourceColorKey(key);
            }
        }
    }

    for (int32 m = 0; m < module->mMaskCount; ++m) {
        Mask* msk = module->mMasks[m];
        if (msk->mFlags & MASK_LOADED) {
            msk->InitSurface();
        }
    }

    for (int32 n = 0; n < module->mTextureFilesCount; ++n) {
        Texture* tex = module->mTextureFiles[n];
        if ((tex->mFlags & TEXTURE_LOADED) && !(tex->mFlags & TEXTURE_HAS_SURFACE)) {
            tex->AllocSurface((tex->mFlags & TEXTURE_STREAMED) ? (kTextureAllocFromStream | kTextureAllocPlainSurface) : kTextureAllocPlainSurface);
        }
    }

    // --- проба 50000 байт доступной памяти ---
    char* probe = new char[0xC350];
    if (!probe) {
        LogError("Not enough memory\n");
    }
    delete[] probe;
    gNamedResourceStorage.SetCurrentModule(nullptr);

    for (BlockBase* block = module->mRoomBlocks; block; block = static_cast<BlockBase*>(block->mNext)) {
        if (block->mType == BlockType::Room) {
            static_cast<BlockRoom*>(block)->ComputeContentBounds();
        }
    }
    return module;
}

// 0x5DA7C0
void SceneElement::CreateBackgroundLoader() {
    if (!mBackgroundLoader) {
        mBackgroundLoader = new BackgroundModuleLoad(this);
    }
}

// 0x5DA820
void SceneElement::UnloadAllModules() {
    if (!mGameModules) {
        return;
    }
    delete mBackgroundLoader;
    mBackgroundLoader = nullptr;
    if (bFlags & kScreenForeignModules) {
        mGameModules = nullptr;
        return;
    }
    if (gGameApp.mSoundEnabled) {
        DeinitSoundFiles();
    }
    for (DoubleLinkedNode* node = mGameModules->mNext; node;) {
        DoubleLinkedNode* const next = node->mNext;
        delete static_cast<GameModule*>(node);
        node = next;
    }
    // Кабина и зеркала держат указатель на этот же список
    if (gCabChan && gCabChan->mGameModules == mGameModules) {
        gCabChan->mGameModules = nullptr;
    }
    SceneElement* const mirrors = gMirrorObj.GetMirrorsScreen();
    if (mirrors && mirrors->mGameModules == mGameModules) {
        mirrors->mGameModules = nullptr;
    }
    delete mGameModules;
    mGameModules = nullptr;
    if (NamedResourceStorage::IsInitialized()) {
        gNamedResourceStorage.Flush();
    }
}

// Отладочная метка этапа в state-dump (только при gConsoleEnabled)
static void DumpLoadStage(const char* text) {
    if (gConsoleEnabled) {
        gStateDumpFile.WriteString(text);
    }
}

// 0x5D9640
GameModule* SceneElement::LoadModuleAndSetRoom(const char* moduleName, const char* roomName) {
    ModuleLoadContext ctx {};
    ctx.owner                = this;
    ModuleRegistry* registry = GetModuleRegistry(); // слот 28

    if (BlockRoom* const room = mCurrentRoom->GetRoom()) {
        GameModule* const roomModule = room->mModule;
        MovingItem::MoveRoomsOutOfModule(roomModule);
        roomModule->TraverseTree(UnloadLinkedModuleCallback, &ctx);
        while (ctx.unloadRead != ctx.unloadWrite) {
            delete ctx.unloadRing[ctx.unloadRead];
            ctx.unloadRing[ctx.unloadRead] = nullptr;
            ctx.unloadRead                 = (ctx.unloadRead + 1) % 100;
        }
        if (registry) {
            MovingItem::MoveRecordsToModule(roomModule, registry);
            registry->NotifyUnloaded(roomModule->mModuleName);
        }
        UnloadModule(roomModule);
        roomModule->Remove();
        delete roomModule;
    }

    std::string resName;
    std::string b3dName;
    std::string modulePath;
    GetPathsForModuleName(moduleName, modulePath, b3dName, resName); // слот 22
    GameModule* const module = LoadGameModule(modulePath.data(), b3dName.data(), resName.data());
    if (!module) {
        LogError("Incorrect module name", moduleName);
    }
    const char* const linkError = gNamedResourceStorage.ProcessLink();
    if (linkError) {
        LogError(linkError);
    }

    // После неудачной загрузки nullptr разыменовывается ниже
    if (registry) {
        DumpLoadStage("before addmod\n");
        registry->AddModule(module->mModuleName);
        DumpLoadStage("before preparemod\n");
        OnModuleLoaded(module); // слот 23
        DumpLoadStage("before load\n");
        registry->NotifyLoaded(module->mModuleName);
    }
    DumpLoadStage("before dLink\n");
    ResolveModulePortals(module); // слот 20
    DumpLoadStage("after addmod\n");

    mCurrentRoom->SetRoom(static_cast<BlockRoom*>(module->FindBlockByName(roomName)));
    if (!mCurrentRoom->GetRoom()) {
        LogError("Module has not needed room");
    }
    if (mBackgroundLoader) {
        mBackgroundLoader->mRequestKey = -1;
    }
    return module;
}

// 0x5D9210. Обход по mNext до nullptr (интрузивный список, без sentinel)
GameModule* SceneElement::FindGameModule(const char* name) {
    for (GameModule* module = mGameModules; module;
         module             = static_cast<GameModule*>(module->mNext)) {
        if (!strcmp(module->mModuleName, name)) {
            return module;
        }
    }
    return nullptr;
}

// 0x5DB660
DoubleLinkedNode* SceneElement::AddGameModule(GameModule* module) {
    if (mGameModules) {
        return module->InsertAfter(mGameModules);
    }
    mGameModules = module;
    return module;
}

// 0x5D9E70 - принять чужой список игровых модулей. kScreenForeignModules помечает список как чужой:
// ~SceneElement по этому биту пропускает его teardown. Зовут CabChan::Init и MirrorObj::SetupView со списком
// своего TheGame
void SceneElement::ShareGameModules(GameModule* modules) {
    bFlags |= kScreenForeignModules;
    mGameModules = modules;
}

void SceneElement::InitMainObjects() {
    mForegroundObject = BlockContainer::FindBlockByName<BlockContainer>(nullptr, "Foreground_object");
    mBackgroundObject = BlockContainer::FindBlockByName<BlockAnmObj>(nullptr, "Background_object");
    mSkyDomeSpace     = BlockContainer::FindBlockByName<BlockSpace>(nullptr, "SkyDomeSpace");
    mSkyDomeKey       = BlockContainer::FindBlockByName<BlockContainer>(nullptr, "SkyDomeKey");
    mSkyEnvironment   = nullptr;
    if (mBackgroundObject) {
        mBackgroundObject->TraverseTree(
            [](BlockBase* block, void* data) {
                BlockEnv*& found = *static_cast<BlockEnv**>(data);
                if (!found && block->mType == BlockType::Env) {
                    found = static_cast<BlockEnv*>(block);
                }
                return 0;
            },
            &mSkyEnvironment);
    }
}

RoomRenderParams SceneElement::WithSkyEnvironment(const RoomRenderParams& base) const {
    RoomRenderParams params = base;
    if (const BlockEnv* const env = mSkyEnvironment) {
        params.mFogNear     = env->mFogStart;
        params.mFogFar      = env->mFogEnd;
        params.mFogMode     = env->mFogColorIndex;
        params.mFogOverride = env->mFogColorIndex >= 0 ? FogOverride::On : FogOverride::Off;
        params.mAmbientR    = env->mAmbientR;
        params.mAmbientG    = env->mAmbientG;
        params.mAmbientB    = env->mAmbientB;
    }
    return params;
}

// 0x510970 - грузит ресурс-модуль <moduleName>15.res/16.res (по режиму глубины) в GameModule и добавляет
// его в список игры
DoubleLinkedNode* LoadResModule(const char* subFolder, const char* moduleName) {
    GameModule* resFile = new GameModule(moduleName);

    std::string fileName = gTheGame->GetFullPath(subFolder);
    fileName += moduleName;
    fileName += GetDepthModeForRes() != kResDepth15 ? "16.res" : "15.res";

    FILE* f = FilePath::OpenFile(fileName.c_str(), "rb");
    if (!f) {
        LogError(moduleName, " not found");
    }
    resFile->LoadRes(subFolder, f, GameModule::kResFormatBinary, fileName.c_str());

    for (int32 i = 0; i < resFile->mMaskCount; ++i) {
        Mask* msk = resFile->mMasks[i];
        if (msk->mFlags & 1) {
            msk->InitSurface();
        }
    }
    for (int32 j = 0; j < resFile->mTextureFilesCount; ++j) {
        Texture* tex = resFile->mTextureFiles[j];
        if (tex->mFlags & TEXTURE_LOADED) {
            tex->AllocSurface(kTextureAllocFromStream | kTextureAllocPlainSurface);
        }
    }
    return gTheGame->AddGameModule(resFile);
}

// 0x5DB690. Без .b3d-ветки
GameModule* SceneElement::LoadBaseModule(char* subFolder, const char* moduleName) {
    GameModule* module = new GameModule(moduleName);
    mGameModules       = module; // голова, без вставки в список

    std::string path = ModuleFolderPrefix(subFolder) + moduleName;

    void (*cb)(void) = mDrawLoadingBarFunc;
    if (cb) {
        cb();
    }
    if (gGameApp.mSoundEnabled) {
        InitAudioSubsystem();
    }
    module->mLoadProgressCallback = mDrawLoadingBarFunc;
    gNamedResourceStorage.SetCurrentModule(module);

    int32 format = OpenAndLoadModuleRes(module, subFolder, path);
    if (!format) {
        delete mGameModules;
        mGameModules = nullptr;
    }

    // --- заменить расширение на "ovl" и создать OverlayModule ---
    if (ReplaceExtension(path, "ovl")) {
        // rmp и res - аппаратный формат (общая память off)
        const bool useCommonMem = format != 2 && format != 3;
        mGameModules->mOvlFile  = new OverlayModule(path.c_str(), mGameModules, useCommonMem);

        // back-file поверхность (если бит 0x800 приложения)
        if (mGameModules->mBackFileCount && (gGameApp.mDrawFlags & GfxSurface::kTextureBlit)) {
            mGameModules->mBackFiles[0]->AllocSurface(0);
        }
        // проба непрерывного блока 0xC350 байт - падаем при нехватке памяти
        char* probe = new char[0xC350];
        if (!probe) {
            LogError("Not enough memory\n");
        }
        delete[] probe;
        gNamedResourceStorage.SetCurrentModule(nullptr);
    } else {
        gNamedResourceStorage.SetCurrentModule(nullptr);
    }
    return mGameModules;
}

// 0x5DC3B0
char* SceneElement::LoadModuleAndProcessLink(char* subFolder, const char* moduleName) {
    // GetFullPath читает mGamePath уровня GameBase: метод виртуален начиная с GameBase (слот 49), одиночных
    // SceneElement здесь не бывает
    char* fullPath = static_cast<GameBase*>(this)->GetFullPath(subFolder);
    LoadBaseModule(fullPath, moduleName);
    const char* err = gNamedResourceStorage.ProcessLink();
    if (err) {
        LogError(err);
    }
    return const_cast<char*>(err);
}

// 0x5DA000 (слот 12) - тело кадра одиночного оверлея или меню: фон, комната, передний план
void SceneElement::Render() {
    if (!mCurrentRoom || !mLayersCollected) {
        return;
    }
    const ClockTrackScope clock(platform::ClockTrack::Render);
    pGraphicsData->ClearGraphicsBuffers();
    gSceneTimeAcc  = 0.0;
    gFacesTimeAcc  = 0.0;
    gRasterTimeAcc = 0.0;
    gRenderer.SetView(mView);
    gRenderer.SetOverlaySurface(pGraphicsData);
    gRenderer.BeginRenderPass();
    RenderBackground(); // слот 26
    RenderRoom();       // слот 25
    RenderForeground(); // слот 27
    gRenderer.EndRenderPass();
    mLayersCollected = false;
    mSceneTime       = gSceneTimeAcc * 0.001;
    mFacesTime       = gFacesTimeAcc * 0.001;
    mRasterTime      = gRasterTimeAcc * 0.001;
}
