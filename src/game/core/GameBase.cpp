#include "game/core/GameBase.h"

#include "core/GameApp.h"
#include "core/GameClock.h"
#include "core/Log.h"
#include "game/ai/Player.h" // gStateDumpFile
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockLamp.h"
#include "game/blocks/BlockRef.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/BlockSpace.h"
#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/blocks/model/ModelElement.h"
#include "game/blocks/model/StaticMeshBuilder.h"
#include "game/core/PoseInterpolation.h"
#include "game/core/SimulationSettings.h"
#include "game/core/SimulationTuning.h"
#include "game/core/TheGame.h"
#include "game/effects/glow/TaskTwinsCollector.h"
#include "game/effects/particles/LightGlowParticle.h"
#include "game/items/TaskTouch.h"
#include "game/ovl/OvlRoom.h"
#include "game/tasks/EngineTask.h"
#include "game/tasks/Task.h"
#include "game/world/GameModule.h"
#include "game/world/NamedResourceStorage.h"
#include "game/world/Room.h"
#include "graphics/DisplayState.h" // gD3DTexSize
#include "graphics/GameRenderer.h"
#include "graphics/GfxSurface.h"
#include "graphics/Material.h"
#include "graphics/RenderStats.h"
#include "graphics/Renderer.h"
#include "graphics/Texture.h"
#include "graphics/TreeRender.h"
#include "graphics/frame/FrameRenderer.h"
#include "input/InputManager.h"
#include "input/InputPoll.h"
#include "io/ConfigHelpers.h"
#include "io/FilePath.h"
#include "io/GameFile.h"
#include "io/Ini.h"
#include "platform/Events.h"
#include "platform/Platform.h"
#include "ui/ControllerData.h"
#include "ui/Locale.h"
#include "ui/menu/MenuControls.h"
#include "ui/menu/ingame/MenuInGamePause.h" // SetActive меню паузы
#include "ui/sprite/Sprite.h"

#ifdef KING_TEST_HARNESS
#include "test/harness/HarnessHooks.h"
#endif

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <utility>

// RENDER/tanglimith - верхний предел тангажа орбиты свободной камеры
static double gOrbitPitchLimit = 314.15926; // 0x682A08

// INSTALL home/base: путь каталога установки любой глубины
static constexpr size_t kInstallPathSize = 1024;

// Копия строки (длина + extra байт): new(strlen + extra) + strcpy
static char* DupConfigString(const char* text, size_t extra) {
    char* const copy = new char[strlen(text) + extra];
    strcpy(copy, text);
    return copy;
}

// 0x5DC450. Члены с конструкторами строятся в порядке объявления: mViewProbeStart/mStreamingPos - ноль,
// mCurrentRoomMatrix - единичная, mIniParamsData - умолчания, mTaskManager - ноль
GameBase::GameBase(Rect* rect)
    : SceneElement(gGameApp.mRootScreen, rect, static_cast<TheGame*>(this)), mTaskManager() {
    mModuleRegistry.Init();
    mConfigFileName          = DupConfigString(gGameApp.mConfigFileName, 1);
    mIniParams               = &mIniParamsData;
    mTaskManager.mTimePassed = &mTimePassed;

    GameApp* const app = &gGameApp;
    if (app->mDrawFlags & GfxSurface::kStereoBuffers) {
        mRenderFlags |= kRenderStereo;
    }
    if (app->mDepth == kDepth8) {
        mRenderFlags |= kRenderPalette8;
    }

    int32 value = 0;
    GetPrivateProfileInt2("ENV", "taskdump", 0, &value, mConfigFileName);
    if (value) {
        gConsoleEnabled               = 1;
        mTaskManager.mTaskDumpEnabled = 1;
        gStateDumpFile.Open("state.dump", 0x80000);
    }
    GetPrivateProfileInt2("ENV", "debugtime", 0, &value, mConfigFileName);
    mDebugTime = value;

    char text[64];
    char* cursor = text;
    IniReadString("ENV", "stereo", "off", text, 0x3C, mConfigFileName);
    const char* token = GameStrtok(&cursor);
    if (token && strcmp(token, "on") == 0) {
        mStereoSeparation = 2.0;
        mStereoAngle      = 0.0;
        token             = GameStrtok(&cursor);
        if (token) {
            mStereoSeparation = atof(token);
            token             = GameStrtok(&cursor);
            if (token) {
                mStereoAngle = atof(token) * 0.017453292222222222;
            }
        }
    }

    GetPrivateProfileInt2("RENDER", "skyshift", 0, &mIniParams->mBackOffsetY, mConfigFileName);
    GetPrivateProfileInt2("RENDER", "showfacemode", 0, &value, mConfigFileName);
    gShowFaceMode = value;
    GetPrivateProfileFloat("RENDER", "ambient", 0.3, &mIniParams->mAmbientR, mConfigFileName);
    GetPrivateProfileInt2("RENDER", "detail", 100, &mIniParams->mDetailLevel, mConfigFileName);

    auto renderOptionIsOn = [&](const char* key, const char* defaultValue) {
        IniReadString("RENDER", key, defaultValue, text, 0x3C, mConfigFileName);
        return strcmp(text, "on") == 0;
    };
    if (renderOptionIsOn("intensity", "on")) {
        mRenderFlags |= kRenderIntensity;
    }
    if (renderOptionIsOn("alphamir", "on")) {
        mRenderFlags |= kRenderAlphaMirror;
    }
    if (renderOptionIsOn("shadow", "off")) {
        mRenderFlags |= kRenderShadow;
    }
    if (renderOptionIsOn("newkeying", "off")) {
        mRenderFlags |= kRenderNewKeying;
    }

    IniReadString("RENDER", "fog", "off", text, 0x3C, mConfigFileName);
    cursor = text;
    token  = GameStrtok(&cursor);
    if (token && strcmp(token, "on") == 0) {
        mRenderFlags |= kRenderFog;
        mIniParams->mFogNear = 300.0;
        mIniParams->mFogFar  = 900.0;
        mIniParams->mFogMode = 8;
        token                = GameStrtok(&cursor);
        if (token) {
            mIniParams->mFogNear = atof(token);
            token                = GameStrtok(&cursor);
            if (token) {
                mIniParams->mFogFar = atof(token);
                token               = GameStrtok(&cursor);
                if (token) {
                    mIniParams->mFogMode = atol(token);
                }
            } else {
                mIniParams->mFogFar = mIniParams->mFogNear * 3.0;
            }
        }
        if (app->mClearMode >= 0) {
            app->mClearMode = mIniParams->mFogMode;
        }
    }

    GetPrivateProfileFloat("RENDER", "dcoeff", 1.0, &mIniParams->mScreenScale, mConfigFileName);
    GetPrivateProfileFloat("RENDER", "farplane", 100000.0, &mIniParams->mFarPlane, mConfigFileName);
    GetPrivateProfileFloat("RENDER", "nearplane", 1.0, &mIniParams->mNearPlane, mConfigFileName);
    GetPrivateProfileFloat("RENDER", "skyzb", 0.0, &mIniParams->mSkyDomeBaseZ, mConfigFileName);
    GetPrivateProfileFloat("RENDER", "skyfun", 1.0, &mIniParams->mSkyDomeZScale, mConfigFileName);
    GetPrivateProfileFloat("RENDER", "tanglimith", 314.15926, &gOrbitPitchLimit, mConfigFileName);

    if (renderOptionIsOn("zbuf", "on")) {
        mRenderFlags |= kRenderZBuffer;
    }
    if (renderOptionIsOn("antialiasing", "off")) {
        mRenderFlags = (mRenderFlags & ~kRenderZBuffer) | kRenderAntialias;
    }
    if (renderOptionIsOn("ponly", "off")) {
        mRenderFlags |= kRenderPOnly;
    }
    GetPrivateProfileFloat("RENDER", "xpyramid", 0.8, &mXPyramid, mConfigFileName);
    GetPrivateProfileFloat("RENDER", "ypyramid", 0.6, &mYPyramid, mConfigFileName);

    // Каталоги получают завершающий '\\'; "__noinst" у home - отказ запуска,
    // у base - путь без разделителя
    char installPath[kInstallPathSize];
    IniReadString("INSTALL", "home", ".", installPath, sizeof(installPath), mConfigFileName);
    mHomeFolder = DupConfigString(installPath, 2);
    if (strcmp(installPath, "__noinst") == 0) {
        ExitGameWithDebug(GetLocaleString(kStrInstallRequired));
    } else {
        char* const end = mHomeFolder + strlen(mHomeFolder);
        end[0]          = '\\';
        end[1]          = '\0';
    }
    IniReadString("INSTALL", "base", ".", installPath, sizeof(installPath), mConfigFileName);
    mGamePath = DupConfigString(installPath, 2);
    if (strcmp(installPath, "__noinst") != 0) {
        char* const end = mGamePath + strlen(mGamePath);
        end[0]          = '\\';
        end[1]          = '\0';
    }
    IniReadString("INSTALL", "setup", "on", text, 0x3C, mConfigFileName);
    if (strcmp(text, "off") == 0) {
        ExitGameWithDebug(GetLocaleString(kStrSetupRequired));
    }
    gRenderStateFlags = mRenderFlags;
}

// 0x5DDAD0
GameBase::~GameBase() {
    // Незавершённая фоновая догрузка модуля - дождаться потока и доиграть
    // финальную стадию (иначе реестр останется с неактивированными записями)
    if (mBackgroundLoader) {
        mBackgroundLoader->CompletePending();
    }

    // Прямой невиртуальный вызов слота 36
    GameBase::TeardownLevel();

    if (mConfigFileName) {
        delete[] mConfigFileName;
    }
    delete mMenuFont;
}

// 0x5E16C0 (слот 12) - тело одного кадра
void GameBase::ProcessRender() {
    if (mRedrawOnly) {
        RedrawFrame();
        return;
    }
    // Сброс аккумуляторов таймингов кадра
    gSceneTimeAcc      = 0.0;
    gFacesTimeAcc      = 0.0;
    gRasterTimeAcc     = 0.0;
    mExitToMenuPending = 0;

    // Отложенная установка времени кадра
    if (mPendingTimeSet) {
        mTimePassed     = mPendingTimePassed;
        mPendingTimeSet = 0;
    }

    gFrameRenderer.BeginView(FrameView::Main);
    pGraphicsData->ClearGraphicsBuffers();

    // Первый кадр: палитра, очистка. Базовые состояния рендера задаёт каждый вид: отсечение - ApplyIniParams,
    // остальное - описание материала
    if (mTaskManager.mTickCount == 0) {
        pGraphicsData->SetPalette(mGameModules->mPaletteTextures[mGameModules->mMainPaletteId]);
        ClearDevice(0);
        // Первый проход сессии идёт целиком: стадии отрисовки создают в нём своё состояние
        mFixedStepActive = false;
        mTailPending     = false;
        mSimStep.Reset();
        gPoseInterpolation.Stop();
        LightGlowParticle::ClearLatest();
    }

    if (RunsFixedStepFrame()) {
        RunFixedStepFrame();
    } else {
        // Без фиксированного шага часов шага и проходов кадра нет
        mSimStep.Reset();
        mDrawnTime     = 0.0;
        mDrawnFrames   = 0;
        mFramePasses   = 0;
        mKeysAwaitPass = false;
        FinishDeferredPass();
#ifdef KING_TEST_HARNESS
        harness::OnSimPass(static_cast<uint32>(mTaskManager.mTickCount), false);
#endif
        mTaskManager.Tick();
    }
    gFrameRenderer.EndView();

    // Запись таймингов профайлера
    mSceneTime  = gSceneTimeAcc * 0.001;
    mFacesTime  = gFacesTimeAcc * 0.001;
    mRasterTime = gRasterTimeAcc * 0.001;

    // Хвост: конец сессии / обработчик win-app
    if (mExitToMenuPending) {
        if (gGameApp.mSoundEnabled) {
            gGameApp.ReapStaleVoices();
        }
    } else if (mSessionEndPending) {
        // конец сессии при простое фоновой загрузки
        if (!mBackgroundLoader || !mBackgroundLoader->mPendingModuleName) {
            OnSessionEnd();
            mSessionEndPending = 0;
        }
    }
}

// 0x5DBA00 (слот 10)
void GameBase::InitGraphicsData(int width, int height, int depth, int flags) {
    ScreenElement::InitGraphicsData(width, height, depth, flags);
    delete mRenderer;
    mRenderer = new GameRenderer(pGraphicsData, static_cast<TheGame*>(this));
}

// 0x5DBB30 (слот 11)
void GameBase::InitGraphicsRect(Rect rect) {
    ScreenElement::InitGraphicsRect(rect);
    const int marker = mRenderer->mFrameMarker;
    delete mRenderer;
    mRenderer               = new GameRenderer(pGraphicsData, static_cast<TheGame*>(this));
    mRenderer->mFrameMarker = marker;
}

// 0x4E01E0 (слот 13)
int GameBase::ProcessEvents(void* controllerData) {
    ProcessKeyEvent(static_cast<ControllerData*>(controllerData));
    return 0;
}

// 0x5DBAF0 (слот 14). Ветка F9 возвращает сам код клавиши
int GameBase::Draw(void* controllerData) {
    ControllerData* const event = static_cast<ControllerData*>(controllerData);
    const int32 key             = event->keyPressed;
    if (key >= platform::kKeyF5) {
        if (key <= platform::kKeyF7) {
            return GameBase::ProcessKeyEvent(event);
        }
        if (key == platform::kKeyF9) {
            gModelRenderEnabled ^= 1;
            return key;
        }
    }
    return ProcessEvents(controllerData);
}

// 0x5E00F0 (слот 17) - завершение уровня L1: снести реестр модулей и все три списка задач.
// TheGame::EndLevel зовёт это тело прямым вызовом
int GameBase::EndLevel() {
    mModuleRegistry.Destroy();
    mTaskManager.Clear();
    return 0;
}

// 0x71E870 - метка начала замера рендера комнаты (тики * 1000)
static double gSceneTimeStart = 0.0;

// 0x5D2F10 - снять метку начала замера
static void ProfileBegin(double* start) {
    *start = GameTimeMs() * 1000.0;
}

// 0x5D2F30 - добавить прошедшее с метки время в накопитель; метка получает длительность замера
static void ProfileEnd(double* start, double* acc) {
    double elapsed = GameTimeMs() * 1000.0 - *start;
    // NaN тоже уходит в ноль
    if (!(elapsed >= 0.0)) {
        elapsed = 0.0;
    }
    *acc   = elapsed + *acc;
    *start = elapsed;
}

// 0x5DF340
void GameBase::SetViewFromPose(Matrix* pose) {
    double yaw   = 0.0;
    double pitch = 0.0;
    double roll  = 0.0;
    pose->GetPosAndRot(&mViewPos.x, &mViewPos.y, &mViewPos.z, &yaw, &pitch, &roll);

    double yawDelta = yaw - mYawCurrent;
    if (yawDelta > 3.1415926) {
        yawDelta -= 6.2831852;
    }
    if (!(yawDelta >= -3.1415926)) {
        yawDelta += 6.2831852;
    }
    if (yawDelta > 0.001) {
        mYawCurrent = yaw - 0.001;
    }
    // та же разность до правки
    if (!(yawDelta >= -0.001)) {
        mYawCurrent = 0.001 + yaw;
    }

    if (pitch - mPitchCurrent > 0.001) {
        mPitchCurrent = pitch - 0.001;
    }
    if (-0.001 > pitch - mPitchCurrent) {
        mPitchCurrent = 0.001 + pitch;
    }

    if (roll - mRollCurrent > 0.001) {
        mRollCurrent = roll - 0.001;
    }
    if (-0.001 > roll - mRollCurrent) {
        mRollCurrent = 0.001 + roll;
    }

    mStreamingPos = pose->pos;
}

// 0x5DF4D0
BlockRoom* GameBase::PlaceViewInRoom(BlockRoom* room, Matrix* pose) {
    SetViewFromPose(pose);
    Matrix roomPose = Matrix::RotationY(static_cast<float>(mRollCurrent)) * Matrix::RotationX(static_cast<float>(-mPitchCurrent)) * Matrix::RotationZ(static_cast<float>(mYawCurrent));
    roomPose.pos    = pose->pos;
    mRoomRootBlock->MultiplyMatrix(&roomPose, BlockSpace::kMatrixSet);
    mCurrentRoom->SetRoom(room);
    return room;
}

// 0x5DBCB0
Matrix GameBase::GetInversePoseMatrix() {
    return Matrix::FromPosAndRot(mViewPos.x, mViewPos.y, mViewPos.z, mYawOffset + mYawCurrent, mPitchCurrent, mRollCurrent)
        .GetInverse();
}

// 0x5DF660 (слот 25)
void* GameBase::RenderRoom() {
    Matrix nodeMatrix;
    Matrix viewMatrix;

    if (!mCurrentRoom) {
        return nullptr;
    }

    viewMatrix = GetInversePoseMatrix();
    nodeMatrix = viewMatrix;
    ProfileBegin(&gSceneTimeStart);

    if (gRenderStateFlags & kRenderStereo) {
        mRenderer->mStereoEye = mStereoEye;
    }
    mRenderer->mGlobalRate = mGlobalRate;
    mRenderer->mTimePassed = mTimePassed;

    if (mCurrentRoom && mCurrentRoom->GetRoom()) {
        mRenderer->SetCameraTransform(&gIdentityMatrix, &gIdentityMatrix);
        BlockRoom* const room = mCurrentRoom ? mCurrentRoom->GetRoom() : nullptr;
        room->PreRender(PreRenderFlags(), &nodeMatrix, &viewMatrix, mRenderer);
    }
    mGameModules->RenderRoom(mCurrentRoom, mIniParams, 1, mRenderer);

    ProfileEnd(&gSceneTimeStart, &gSceneTimeAcc);
    return &gSceneTimeAcc;
}

// 0x721230 - длительность прохода переднего плана, мс.
static float gForegroundTime = 0.0f;

// 0x5DFF30 (слот 27)
void* GameBase::RenderForeground() {
    Matrix nodeMatrix;
    Matrix viewMatrix;
    if (!mCurrentRoom) {
        return nullptr;
    }

    viewMatrix        = GetInversePoseMatrix();
    nodeMatrix        = viewMatrix;
    const float start = static_cast<float>(GameTimeMs());

    if (gRenderStateFlags & kRenderStereo) {
        mRenderer->mStereoEye = mStereoEye;
    }
    mRenderer->mGlobalRate = mGlobalRate;
    mRenderer->mTimePassed = mTimePassed;

    if (mForegroundObject) {
        mRenderer->SetCameraTransform(&gIdentityMatrix, &gIdentityMatrix);
        mForegroundObject->PreRender(PreRenderFlags(), &nodeMatrix, &viewMatrix, mRenderer);
    }
    SceneElement::RenderForeground();
    gForegroundTime = static_cast<float>(GameTimeMs() - start);
    return nullptr;
}

// 0x721764 - длительность прохода фона, мс
static float gBackgroundTime = 0.0f;

// Код формы-маркера фоновой подгрузки (ShapeParams::mFlags)
static const int32 kStreamingMarkerCode = 0xFFF;

// 0x5DFE60 - колбэк точечного запроса фона: форма-маркер с mFlags == kStreamingMarkerCode отдаёт свои
// данные в заявку фоновой подгрузки
static int StreamingMarkerCallback(ShapeParams* params, void* arg) {
    if (params->mFlags == kStreamingMarkerCode && arg) {
        static_cast<BackgroundModuleLoad*>(arg)->Request(kStreamingMarkerCode, params->mValues);
    }
    return 0;
}

void GameBase::UpdateBackgroundStage() {
    if (mCurrentRoom && mBackgroundLoader) {
        VisitShapesAtPoint(mCurrentRoom->GetRoom(), mStreamingPos.x, mStreamingPos.y, mStreamingPos.z, &StreamingMarkerCallback, mBackgroundLoader);
    }
}

bool GameBase::UpdateForegroundStage() {
    return true;
}

void GameBase::DrawForegroundOverlay() {
}

void GameBase::PrepareFrame() {
    ++mPreparedFrame;
    ReleaseDrawUploadedCopies();
}

// 0x5DFA00 (слот 26), без заявки фоновой подгрузки - она в UpdateBackgroundStage
void* GameBase::RenderBackground() {
    Matrix spaceMatrix;
    Matrix nodeMatrix;
    Matrix viewMatrix;

    if (!mCurrentRoom) {
        return nullptr;
    }

    viewMatrix        = GetInversePoseMatrix();
    nodeMatrix        = viewMatrix;
    const float start = static_cast<float>(GameTimeMs());

    mCurrentRoom->GetSpace()->GetMatrix(spaceMatrix);
    float yaw, pitch, fov;
    GetMatrixRot(&spaceMatrix, &yaw, &pitch, &fov);

    if (gRenderStateFlags & kRenderStereo) {
        mRenderer->mStereoEye = mStereoEye;
    }

    // Проход фона идёт по копии параметров: back-файл ovl-узла комнаты перебивает общий. Пустой блок
    // комнаты не проверяется
    RoomRenderParams params = *mIniParams;
    BlockRoom* const room   = mCurrentRoom->GetRoom();
    if (room->mType == BlockType::Room && room->GetOvlRoom() && room->GetOvlRoom()->mBackFileId != -2) {
        params.mBackFile = room->GetOvlRoom()->mBackFileId;
    }
    // Гейт - по общим параметрам, кадр скайдома - по копии
    int32 frame = 0;
    if (mIniParams->mBackFile >= 0) {
        mGameModules->RenderTerrainLayer(mCurrentRoom, yaw, pitch, fov, mRenderer, &params);
        frame = params.mBackFile + 1;
    }
    BlockRef::SetActiveList(mSkyDomeKey, frame);

    mRenderer->mGlobalRate = mGlobalRate;
    mRenderer->mTimePassed = mTimePassed;

    const double base = mIniParams->mSkyDomeBaseZ;
    const float z     = (float)((spaceMatrix.pos.z - base) * mIniParams->mSkyDomeZScale + base);
    Matrix skyMatrix  = Matrix::Translation(spaceMatrix.pos.x, spaceMatrix.pos.y, z);
    SetBlockSpaceMatrix(mSkyDomeSpace, BlockSpace::kMatrixSet, &skyMatrix);

    if (mBackgroundObject) {
        ApplyIniParams(mCurrentRoom, mBackgroundObject, mIniParams, 1, mRenderer);
    }
    if (mBackgroundObject) {
        mRenderer->SetCameraTransform(&gIdentityMatrix, &gIdentityMatrix);
        mBackgroundObject->PreRender(PreRenderFlags(), &nodeMatrix, &viewMatrix, mRenderer);
    }
    gBackgroundTime = static_cast<float>(GameTimeMs() - start);
    return nullptr;
}

// 0x5DDBE0 (слот 29) - меню паузы QUIT/RESTART, menu.sft. У TheGame слот 29 свой, это тело не вызывается
int GameBase::CreateInGameMenu() {
    LogError("GameBase::CreateInGameMenu", "unreachable L1 slot 29");
    return 0;
}

// Два разных общих буфера пути: строку из каждого надо копировать до следующего вызова
// соответствующей функции
static std::string gFullPathBuf;     // GetFullPath
static std::string gFullPathFileBuf; // GetFullPathToFile

// 0x5DC1B0. subPath может указывать в результат прошлого вызова - строка собирается отдельно
char* GameBase::GetFullPath(const char* subPath) {
    std::string path = strcmp(mGamePath, ".\\") ? mGamePath : "";
    path += subPath;
    gFullPathBuf = std::move(path);
    return gFullPathBuf.data();
}

// 0x5DC250. Отличается от GetFullPath буфером и тем, что подкаталог ".\\" тоже пропускается
char* GameBase::GetFullPathToFile(const char* subFolder, const char* fileName) {
    std::string path = strcmp(mGamePath, ".\\") ? mGamePath : "";
    if (strcmp(subFolder, ".\\")) {
        path += subFolder;
    }
    path += fileName;
    gFullPathFileBuf = std::move(path);
    return gFullPathFileBuf.data();
}

// 0x5DBC40 - матрица вида из позиции и углов камеры: RotationY(rotZ) * RotationX(-rotY) * RotationZ(rotX) *
// Translate(pos), левоассоциативно. Углы и позиция усекаются до float. rotX = mYawOffset + mYawCurrent
Matrix GameBase::GetViewMatrix() {
    float posX = (float)mViewPos.x;
    float posY = (float)mViewPos.y;
    float posZ = (float)mViewPos.z;
    float rotX = (float)(mYawOffset + mYawCurrent);
    float rotY = (float)mPitchCurrent;
    float rotZ = (float)mRollCurrent;
    return Matrix::RotationY(rotZ) * Matrix::RotationX(-rotY) * Matrix::RotationZ(rotX) * Matrix::Translation(posX, posY, posZ);
}

// Создать EngineTask(taskId), поставить в менеджер владения и активировать
static void SpawnInternalTask(GameBase* game, int taskId) {
    EngineTask* t = new EngineTask(game, taskId);
    game->mTaskManager.Add(t); // ставит t->mTaskManager = &mTaskManager
    t->Activate(0);            // mode-2 узел в расписание
}

// 0x5DE010 (слот 30) - регистрирует генератор деревьев $$TreeGenerator1 (TreeRender) и создаёт внутренние
// render-задачи. $$TreeGenerator и $$SeaGenerator не регистрируются: в игре они не используются
void GameBase::InitInternalTasks() {
    gNamedResourceStorage.AddResource("$$TreeGenerator1",
        reinterpret_cast<void*>(&TreeRender::TreeGeneratorCallback1));
    gNamedResourceStorage.ProcessLink();

    SpawnInternalTask(this, EngineTask::kStageBeginFrame);
    SpawnInternalTask(this, EngineTask::kStageEndFrame);
    SpawnInternalTask(this, EngineTask::kStageRoom); // TASKINTERNAL_RENDER
    SpawnInternalTask(this, EngineTask::kStageBackground);
    SpawnInternalTask(this, EngineTask::kStageForeground);
    mStereoStages = (gRenderStateFlags & kRenderStereo) != 0;
    if (mStereoStages) {
        SpawnInternalTask(this, EngineTask::kStageRoomRight);
        SpawnInternalTask(this, EngineTask::kStageBackgroundRight);
        SpawnInternalTask(this, EngineTask::kStageForegroundRight);
    }
    if (mIsViewUpdateTaskEnabled) {
        SpawnInternalTask(this, EngineTask::kStageView);
    }
}

// 0x5E0260 (слот 31) - поза корневого пространства комнаты из mCurrentRoomMatrix, FOV-множители комнаты,
// углы вида, комната старта и стартовая позиция стриминга
void GameBase::PreLoadGame() {
    if (mCurrentRoom) {
        mRoomRootBlock->MultiplyMatrix(&mCurrentRoomMatrix, BlockSpace::kMatrixSet);
        mCurrentRoom->SetViewScaleX(static_cast<float>(mXPyramid));
        mCurrentRoom->SetViewScaleY(static_cast<float>(mYPyramid));
        SetViewFromPose(&mCurrentRoomMatrix);
        if (!mStartRoomBlock) {
            LoadModuleAndSetRoom(mCurrentRoom->GetName(), mCurrentRoom->GetRoomName());
        } else {
            mCurrentRoom->SetRoom(mStartRoomBlock);
        }
    }
    const Vector3 viewPos = mViewPos.ToVector3();
    mViewProbeStart       = viewPos;
    mStreamingPos         = viewPos;
}

// 0x5E0120 (слот 34) - комната и пространство старта, фоновый загрузчик (если комнату придётся догружать),
// обёртка "Viewer_object" вокруг блока вида, главные объекты сцены и немедленный перезапуск сессии слотом 35
void GameBase::OnSessionStart() {
    mCurrentRoom = mGameModules->mRooms;
    if (mCurrentRoom) {
        mRoomRootBlock = mCurrentRoom->GetSpace();
    } else {
        mRoomRootBlock = nullptr;
    }
    if (mRoomRootBlock) {
        mRoomRootBlock->GetMatrix(mCurrentRoomMatrix);
    }
    if (mCurrentRoom) {
        mStartRoomBlock = mCurrentRoom->GetRoom();
    }
    if (!mStartRoomBlock) {
        CreateBackgroundLoader();
    }

    delete mViewerObject;
    BlockBase* const viewerBlock = BlockContainer::FindBlockByName(nullptr, "Viewer_object");
    if (viewerBlock) {
        BlockAnmObj* const wrapper = new BlockAnmObj(nullptr);
        wrapper->mSpace            = mRoomRootBlock;
        wrapper->mModel            = viewerBlock;
        mViewerObject              = wrapper;
    } else {
        mViewerObject = nullptr;
    }

    InitMainObjects();
    OnSessionEnd();
}

// 0x5E0330 (слот 35) - конец сессии на уровне L1 и её немедленный перезапуск
void GameBase::OnSessionEnd() {
    mModuleRegistry.Clear();

    // Ключ прошлой заявки фоновой подгрузки - чтобы тот же модуль заявлялся снова
    if (mBackgroundLoader) {
        mBackgroundLoader->mRequestKey = 0;
    }

    mTimePassed  = 0.0;
    mDrawnTime   = 0.0;
    mDrawnFrames = 0;
    // Таймбейс - игровой QPC-таймер: метку читает BeginFrame как момент прошлого кадра
    const double frameTick = GameTimeMs() * 0.001;
    mGlobalRate            = 0.1;
    mFrameLen              = 0.1;
    mRenderTime            = 0.0;
    mPrevFrameTick         = frameTick;
    mFreeCamSpeed          = 0.0;
    mMouseTurnRate         = 0.0;
    mMousePitchRate        = 0.0;
    mFreeCamStrafe         = 0.0;
    mYawOffset             = 0.0;
    mViewMode              = 0;
    mEventQueueWrite       = 0;
    mEventQueueRead        = 0;
    mLastMainPaletteId     = -1;
    // Голова списка модулей к концу сессии всегда существует
    mGameModules->mMainPaletteId = 0;

    if (gGameApp.mSoundEnabled) {
        gGameApp.ReapStaleVoices();
    }

    mViewInputFlags = 0;
    mTaskManager.Clear();

    // Хвост - перезапуск сессии виртуальными слотами
    PreLoadGame();       // слот 31
    InitInternalTasks(); // слот 30
    mSessionEndPending = 0;
}

// 0x5E00C0 (слот 36) - зовётся напрямую из деструктора L1. Слоты 17 и 51 зовутся виртуально:
// у TheGame слот 51 переопределён
void GameBase::TeardownLevel() {
    EndLevel();      // слот 17
    UnloadModules(); // слот 51
    pGraphicsData->SetPalette(nullptr);
}

// 0x5E16A0 / 0x5E16B0 - слоты 5 и 6; this не читается
int GameBase::GetWidth() {
    return gGameApp.mWidth;
}

int GameBase::GetHeight() {
    return gGameApp.mHeight;
}

// 0x721784 - флаг дампа вида
static int32 gViewKeyDumpEnabled = 0;
// 0x72177C - номер записи в view.key
static int32 gViewKeyIndex;

// 0x5DE520 / 0x5DE540 - пауза профайлера рендера: время между ними попадает
// в mRenderTime и вычитается из шага кадра в BeginFrame
void GameBase::RenderTimerStart() {
    mRenderTimeStart = GameTimeMs() * 0.001;
}

void GameBase::RenderTimerStop() {
    mRenderTime = GameTimeMs() * 0.001 - mRenderTimeStart + mRenderTime;
}

// 0x5E0530 (слот 37) - отладочное управление видом и статистика. Живой путь - прямой вызов из
// TheGame::ProcessKeyEvent
int GameBase::ProcessKeyEvent(ControllerData* event) {
    switch (event->id) {
        case platform::kEvKeyDown:
            break;
        case platform::kEvMouseMove: {
            const int32 x = event->x;
            const int32 y = event->y;
            if (mViewMode == kViewModeOrbit) {
                mMouseTurnRate  = (double)((pGraphicsData->mWidth >> 1) - x) * 0.01 * 0.3;
                mMousePitchRate = (double)(y - (pGraphicsData->mHeight >> 1)) * 0.05;
                return 0;
            }
            const int32 halfWidth = pGraphicsData->mWidth >> 1;
            if (x < halfWidth - 40) {
                mMouseTurnRate = (double)(GetWidth() / 2 - x - 40) * 0.01 * 0.3;
            } else if (x > halfWidth + 40) {
                mMouseTurnRate = (double)(x - GetWidth() / 2 - 40) * 0.01 * -0.3;
            } else {
                mMouseTurnRate = 0.0;
            }
            const int32 halfHeight = pGraphicsData->mHeight >> 1;
            if (y < halfHeight - 40) {
                mMousePitchRate = (double)(GetHeight() / 2 - y - 40) * 0.05;
            } else if (y > halfHeight + 40) {
                mMousePitchRate = -((double)(y - GetHeight() / 2 - 40) * 0.05);
            } else {
                mMousePitchRate = 0.0;
            }
            return 0;
        }
        case platform::kEvLButtonDown:
            mViewInputFlags |= kViewInputLeftButton;
            return 0;
        case platform::kEvLButtonUp:
            mViewInputFlags &= ~kViewInputLeftButton;
            return 0;
        case platform::kEvRButtonDown:
            mViewInputFlags |= kViewInputRightButton;
            return 0;
        case platform::kEvRButtonUp:
            mViewInputFlags &= ~kViewInputRightButton;
            return 0;
        case platform::kEvMButtonDown:
            mViewMode = (mViewMode + 1) % 3;
            return 0;
        default:
            return 0;
    }

    switch (event->keyPressed) {
        case platform::kKeyBack:
            mViewInputFlags ^= kViewInputReverse;
            break;
        case platform::kKeyEscape:
        case 'G':
        case platform::kKeyNumpad7:
            if (mMenuInGamePause) {
                mMenuInGamePause->Preload();
            }
            break;
        case platform::kKeySpace:
            mViewInputFlags |= kViewInputReset;
            break;
        case platform::kKeyAdd: // пустая комната не проверяется
            mCurrentRoom->SetViewScaleX((float)(mCurrentRoom->GetViewScaleX() * 1.1));
            mCurrentRoom->SetViewScaleY((float)(mCurrentRoom->GetViewScaleY() * 1.1));
            break;
        case platform::kKeySubtract:
            mCurrentRoom->SetViewScaleX((float)(mCurrentRoom->GetViewScaleX() * 0.9090909090909091));
            mCurrentRoom->SetViewScaleY((float)(mCurrentRoom->GetViewScaleY() * 0.9090909090909091));
            break;
        case platform::kKeyF2:
            mViewMode = kViewModeFly;
            break;
        case platform::kKeyF3:
            mViewMode = kViewModeOrbit;
            break;
        case platform::kKeyF4:
            mViewMode = kViewModeFlyBank;
            break;
        case platform::kKeyF5: // снимок экрана в .\F5DIR
            RenderTimerStart();
            if (gScreenSeqCount < 9999) {
                char dir[20];
                char fileName[32];
                sprintf(dir, "%s\\", ".\\F5DIR");
                FilePath::MakeDirectory(".\\F5DIR");
                sprintf(fileName, "%sphoto%04d.tga", dir, gScreenSeqCount);
                FILE* const file = FilePath::OpenFile(fileName, "wb");
                WriteScreenshot(pGraphicsData, file);
                fclose(file);
                ++gScreenSeqCount;
            }
            RenderTimerStop();
            break;
        case platform::kKeyF6: { // статистика кадра
            char text[1024];
            char line[256];
            sprintf(text, "length frame : %f\n", mFrameLen * 1000.0);
            sprintf(line, "\tscene        : %f\n", mSceneTime);
            strcat(text, line);
            sprintf(line, "\t\tfaces         : %f\n", mFacesTime);
            strcat(text, line);
            sprintf(line, "\t\t\trastr        : %f\n", mRasterTime);
            strcat(text, line);
            sprintf(line, "\tbackground   : %f\n", gBackgroundTime);
            strcat(text, line);
            sprintf(line, "\tforeground   : %f\n", gForegroundTime);
            strcat(text, line);
            sprintf(line, "\tswap time    : %f\n", gSwapTime);
            strcat(text, line);
            sprintf(line, "\tclear time   : %f\n", gClearTime);
            strcat(text, line);
            strcat(text, "\n");
            sprintf(line, "faces : %d tex %d gou %d\n", gFacesCount, gTextureCount, gGouraudCount);
            strcat(text, line);
            sprintf(line, "masks: %d\n\n", gMasksCount);
            strcat(text, line);
            sprintf(line, "pixels: %u\n\n", gPixelsCount);
            strcat(text, line);
            sprintf(line, "rastr: %d\n\n", gRastrCount);
            strcat(text, line);
            sprintf(line, "position: %f %f %f\n", mViewPos.x, mViewPos.y, mViewPos.z);
            strcat(text, line);
            sprintf(line, "yaw: %f \n", mYawCurrent * 57.295780490442965);
            strcat(text, line);
            sprintf(line, "test info: %d \n", gTestInfoCount);
            strcat(text, line);
            // Пустые комната или её блок не проверяются
            BlockRoom* const room = mCurrentRoom ? mCurrentRoom->GetRoom() : nullptr;
            sprintf(line, "room %s\n", room->mName);
            strcat(text, line);
            sprintf(line, "d3d tex size %d\n", gD3DTexSize);
            strcat(text, line);
            const int32 appFlags = static_cast<int32>(gGameApp.mDrawFlags);
            if (appFlags & GfxSurface::kFullScreen) {
                WriteDebugWarning(text, appFlags);
            } else {
                platform::ShowErrorBox("Statistic", text);
            }
            break;
        }
        case platform::kKeyF7:
            gMakeScreenSeq ^= 1;
            break;
        case platform::kKeyF8: { // дописать матрицу вида в view.key
            RenderTimerStart();
            FILE* const file = FilePath::OpenFile("view.key", "a");
            fprintf(file, "%d\n", gViewKeyIndex);
            const Matrix view = GetViewMatrix();
            fprintf(file, "\t%f %f %f\n", (double)view.right.x, (double)view.right.y, (double)view.right.z);
            fprintf(file, "\t%f %f %f\n", (double)view.front.x, (double)view.front.y, (double)view.front.z);
            fprintf(file, "\t%f %f %f\n", (double)view.up.x, (double)view.up.y, (double)view.up.z);
            fprintf(file, "\t%f %f %f\n", (double)view.pos.x, (double)view.pos.y, (double)view.pos.z);
            fclose(file);
            ++gViewKeyIndex;
            RenderTimerStop();
            break;
        }
        case platform::kKeyF9:
            gViewKeyDumpEnabled ^= 1;
            break;
        default:
            break;
    }
    return 0;
}

// 0x5DEBF0 (слот 39) - реакция вида на упор в стену: (рабочая матрица вида, матрица пространства комнаты,
// результат запроса). Режим вида 1 - вид просто ставится в пространство комнаты; иначе он выталкивается
// вдоль нормали контакта на глубину проникновения |(d,n)|. Сумма: ((n.z*dz) + (n.y*dy)) + (n.x*dx),
// компоненты сдвига округляются до float
int GameBase::PushViewOutOfWall(Matrix* viewMatrix, Matrix* roomMatrix, ColPoint* hit) {
    if (mViewMode == kViewModeOrbit) {
        *viewMatrix = *roomMatrix;
        return 0;
    }
    const double dx  = (double)viewMatrix->pos.x - (double)roomMatrix->pos.x;
    const double dy  = (double)viewMatrix->pos.y - (double)roomMatrix->pos.y;
    const double dz  = (double)viewMatrix->pos.z - (double)roomMatrix->pos.z;
    const Vector3& n = hit->mHitNormal;
    const double depth =
        std::fabs(((double)n.z * dz + (double)n.y * dy) + (double)n.x * dx);
    const Matrix offset = Matrix::Translation((float)(depth * n.x),
        (float)(depth * n.y),
        (float)(depth * n.z));
    viewMatrix->MultiplyInPlace(offset);
    return 0;
}

// 0x5E18B0 (слот 40) - реакция уровня L1 на команду меню паузы: 3 - выйти из сессии, 4 - выйти из игры,
// 27 (Esc) - вернуть управление меню; прочие коды игнорируются (возврат 0). У TheGame слот 40 свой
int GameBase::PauseMenuCommand(int a) {
    if (a == 3) {
        mSessionEndPending = 1;
    } else if (a == 4) {
        mExitToMenuPending = 1;
    } else if (a != 27) {
        return 0;
    }
    if (mMenuInGamePause) {
        mMenuInGamePause->SetActive();
        gGameApp.SetInputScreen(this);
    }
    return 1;
}

// 0x5E0440 (слот 42) - плашка "PAUSE" шрифтом меню и вывод кадра
int GameBase::DrawPauseScreen() {
    SpriteData state;
    if (!mMenuFont) {
        return 0;
    }
    state.mFillColor              = 2;
    state.mTextColor              = 0;
    state.mBorderColorLeftTop     = 4;
    state.mBorderColorRightBottom = 0;
    const int32 textLen           = mMenuFont->GetProportionalTextLen("PAUSE");
    const int32 plateHeight       = mMenuFont->mDefaultCharHeight + 10;
    Rect rect {0x82, 0x5A, textLen + 10 + 0x82, plateHeight + 0x5A};
    DrawSpriteState(pGraphicsData, &rect, 0x201, state);
    DrawMenuText(pGraphicsData, 0x87, plateHeight + 0x55, mMenuFont, "PAUSE", 5, 0);
    pGraphicsData->Flip();
    return 0;
}

// 0x5DECB0 (слот 43) - сопровождение вида, стадия кадрового конвейера (EngineTask id 40): поза вида
// кладётся в корневое пространство комнаты, отрезок "позиция пространства -> позиция вида" пробивается
// заметаемой сферой радиуса mViewCollisionRadius, при попадании камера либо отталкивается вдоль нормали
// (до 10 итераций), либо отдаётся слоту 39; в конце обновляются mViewPos, mStreamingPos, комната наблюдателя
// и его блок-узел
int GameBase::UpdateView() {
    // Рабочий запрос, снимок последнего попадания и его копия для обработчика материала поверхности
    ColPoint query;
    ColPoint lastHit;
    ColPoint handlerHit;
    Matrix roomMatrix;  // матрица корневого пространства комнаты
    Matrix viewMatrix;  // рабочая матрица вида
    Matrix spaceMatrix; // то, что кладётся обратно в mRoomRootBlock
    // Параметры формы для обработчика поверхности: mFlags = 1000, mValues выделяет сам обработчик (слот 8),
    // освобождаем мы в хвосте
    ShapeParams surfaceParams;
    surfaceParams.mFlags  = 1000;
    surfaceParams.mValues = nullptr;

    if (!mCurrentRoom) {
        return 0;
    }

    // Снимок углов вида во float до слота 44 (слот их переписывает); при mViewMode == kViewModeOrbit они
    // возвращаются обратно - уже усечёнными до float
    const float savedYaw   = (float)mYawCurrent;
    const float savedPitch = (float)mPitchCurrent;
    const float savedRoll  = (float)mRollCurrent;
    UpdateFreeCamera(); // слот 44

    mRoomRootBlock->GetMatrix(roomMatrix);
    mViewProbeStart = roomMatrix.pos;
    if (mRenderFlags & kRenderViewInRoomSpace) {
        // вид жёстко привязан к пространству комнаты
        spaceMatrix = roomMatrix;
    } else {
        // поза вида из позиции и углов Эйлера
        spaceMatrix = Matrix::FromPosAndRot(mViewPos.x, mViewPos.y, mViewPos.z, mYawOffset + mYawCurrent, mPitchCurrent, mRollCurrent);
    }
    mRoomRootBlock->MultiplyMatrix(&spaceMatrix, BlockSpace::kMatrixSet);

    lastHit.mHitShapeParams = nullptr;
    lastHit.mHitOwner       = nullptr;
    lastHit.mQueryObject    = nullptr;

    int32 result = 0;
    int32 i      = 0;
    if (mCurrentRoom->GetRoom()) {
        for (;;) {
            mRoomRootBlock->GetMatrix(viewMatrix);
            mStreamingPos = viewMatrix.pos;

            query.mMatrix         = gIdentityMatrix;
            query.mRadius         = (float)mViewCollisionRadius;
            query.mSegStart       = mViewProbeStart;
            query.mSegEnd         = viewMatrix.pos;
            query.mQueryObject    = nullptr;
            query.mHitOwner       = nullptr;
            query.mHitShapeParams = nullptr;

            // colFlags = kColQueryGeometry | kColQuerySweep при включённой коллизии вида, иначе 0
            result = mCurrentRoom->GetRoom()->ProcessColPoint(mIsViewCollisionEnabled ? kColQueryGeometry | kColQuerySweep : 0, query);

            // Точку и нормаль контакта - обратно в пространство запроса
            const Matrix inv = query.mMatrix.GetInverse();
            inv.OffsetPoint(query.mHitPoint);
            {
                // Порядок сложений: X - (up, front, right), Y и Z - (up, right, front); Matrix::TransformDir складывает
                // все три в первом порядке и здесь не подходит
                Vector3& n     = query.mHitNormal;
                const float ny = inv.up.y * n.z + inv.right.y * n.x + inv.front.y * n.y;
                const float nz = inv.up.z * n.z + inv.right.z * n.x + inv.front.z * n.y;
                const float nx = inv.up.x * n.z + inv.front.x * n.y + inv.right.x * n.x;
                n.x            = nx;
                n.y            = ny;
                n.z            = nz;
            }

            if (mIsViewCollisionEnabled == 0) {
                break;
            }
            if (!(result & kColHit)) {
                break;
            }

            bool pushOutOfWall = false;
            if (i != 0) {
                const Vector3 delta = mStreamingPos - mViewProbeStart;
                const Vector3 n     = delta.Normalized();
                const Vector3& hn   = query.mHitNormal;
                // Группировка сумм: (z + y) + x, всё в double
                const double dot = ((double)n.z * hn.z + (double)n.y * hn.y) + (double)hn.x * n.x;
                // В ветку слота 39 уходит только упорядоченное ">", NaN остаётся здесь
                pushOutOfWall = !(std::fabs(dot) > 0.05);
            }

            if (pushOutOfWall) {
                // Скольжение: вернуть вид в комнату и отодвинуть на
                // 0.1 * mViewCollisionRadius вдоль нормали контакта
                viewMatrix.pos     = roomMatrix.pos;
                const Vector3& hn  = query.mHitNormal;
                const float scaleX = (float)((double)hn.x * 0.1f);
                const float scaleY = (float)((double)hn.y * 0.1f);
                // Z не округляется до float, X и Y округляются
                const double scaleZ = (double)hn.z * 0.1f;
                const float radius  = (float)mViewCollisionRadius;
                const Matrix offset = Matrix::Translation((float)((double)scaleX * radius),
                    (float)((double)scaleY * radius),
                    (float)(scaleZ * radius));
                viewMatrix.MultiplyInPlace(offset);
            } else {
                lastHit = query;
                PushViewOutOfWall(&viewMatrix, &roomMatrix, &query);
                if (mViewMode == kViewModeOrbit) {
                    mYawCurrent   = savedYaw;
                    mRollCurrent  = savedRoll;
                    mPitchCurrent = savedPitch;
                }
            }

            mRoomRootBlock->MultiplyMatrix(&viewMatrix, BlockSpace::kMatrixSet);
            ++i;
            if (i >= 10) {
                break;
            }
        }

        if (i == 10) {
            // Десять итераций подряд - вид "застрял": вернуть его в комнату и
            // забыть результат запроса
            viewMatrix.pos = roomMatrix.pos;
            mRoomRootBlock->MultiplyMatrix(&viewMatrix, BlockSpace::kMatrixSet);
            result = 0;
        }
    }

    if (result & kColHitRoom) {
        mCurrentRoom->SetRoom(query.mRoomBlock);
    }

    // Узел наблюдателя перевешивается в текущую комнату; пустая mRoom не проверяется
    if (mViewerObject) {
        mViewerObject->Remove();
        mCurrentRoom->GetRoom()->PushBlock(mViewerObject);
    }

    // Владелец блока последнего попадания получает контакт с параметрами поверхности.
    if (lastHit.mHitOwner) {
        handlerHit                 = lastHit;
        handlerHit.mHitShapeParams = &surfaceParams;
        handlerHit.mHitOwner->OnSurfaceContact(&handlerHit);
    }

    OnViewHit(&lastHit); // слот 38, пустой на всех уровнях

    mRoomRootBlock->GetMatrix(viewMatrix);
    mViewPos.x    = viewMatrix.pos.x;
    mViewPos.y    = viewMatrix.pos.y;
    mViewPos.z    = viewMatrix.pos.z;
    mStreamingPos = viewMatrix.pos;

    if (surfaceParams.mValues) {
        delete[] surfaceParams.mValues;
    }
    return 0;
}

// Состояние свободной камеры; кроме слота 44 его никто не читает
static int32 gFreeCamPrevInput;         // mViewInputFlags прошлого кадра (режим 1)
static float gOrbitYawAnchor;           // углы вида в момент нажатия левой кнопки
static float gOrbitPitchAnchor;         //
static float gFreeCamTurnRate;          // скорости вращения орбиты по инерции
static float gFreeCamPitchRate;         //
static float gOrbitDragTurn;            // ввод мыши последнего кадра перетаскивания
static float gOrbitDragPitch;           //
static float gOrbitDistance = 20000.0f; // база расстояния орбиты (правая кнопка)

// 0x5E1020 (слот 44) - свободная камера по вводу слота 37. Режим 1 - орбита вокруг начала координат
// (левая кнопка вращает, правая приближает), 0 и 2 - полёт со скоростью mFreeCamSpeed (левая кнопка разгоняет,
// правая тормозит или даёт задний ход). Пробел или обе кнопки - сброс. У TheGame слот 44 пустой
int GameBase::UpdateFreeCamera() {
    const int32 input = mViewInputFlags;
    if ((input & kViewInputReset) || ((input & kViewInputLeftButton) && (input & kViewInputRightButton))) {
        mFreeCamSpeed     = 0.0;
        mMouseTurnRate    = 0.0;
        mMousePitchRate   = 0.0;
        gFreeCamTurnRate  = 0.0f;
        gFreeCamPitchRate = 0.0f;
        gGameApp.SetMousePos(gGameApp.mWidth / 2, gGameApp.mHeight / 2);
        mViewInputFlags &= ~kViewInputReset;
        return 0;
    }

    const int32 mode = mViewMode;
    if (mode == kViewModeOrbit) {
        const int32 prev = gFreeCamPrevInput;
        if (!(prev & kViewInputLeftButton) && (input & kViewInputLeftButton)) {
            gOrbitYawAnchor   = (float)mYawCurrent;
            gOrbitPitchAnchor = (float)mPitchCurrent;
            gFreeCamTurnRate  = (float)(mMouseTurnRate + mMouseTurnRate);
            gFreeCamPitchRate = (float)(mMousePitchRate * 0.2);
        }
        if (!(prev & kViewInputRightButton) && (mViewInputFlags & kViewInputRightButton)) {
            const double height = gGameApp.mHeight;
            gOrbitDistance      = (float)(mViewPos.Length() / ((mMousePitchRate * 20.0 + height * 0.5) / height + 0.05));
        }
        if ((prev & kViewInputLeftButton) && !(mViewInputFlags & kViewInputLeftButton)) {
            gFreeCamTurnRate  = (float)(mMouseTurnRate + mMouseTurnRate - gOrbitDragTurn);
            gFreeCamPitchRate = (float)(mMousePitchRate * 0.2 - gOrbitDragPitch);
        }
        if (mViewInputFlags & kViewInputLeftButton) {
            const double turn = mMouseTurnRate + mMouseTurnRate;
            mYawCurrent       = (turn - gFreeCamTurnRate) + gOrbitYawAnchor;
            mPitchCurrent     = (mMousePitchRate * 0.2 - gFreeCamPitchRate) + gOrbitPitchAnchor;
            gOrbitDragTurn    = (float)turn;
            gOrbitDragPitch   = (float)(mMousePitchRate * 0.2);
        } else {
            mYawCurrent   = gFreeCamTurnRate * mGlobalRate + mYawCurrent;
            mPitchCurrent = gFreeCamPitchRate * mGlobalRate + mPitchCurrent;
            if (mPitchCurrent > gOrbitPitchLimit) {
                mPitchCurrent = gOrbitPitchLimit;
            }
            if (!(mPitchCurrent >= -314.15926)) {
                mPitchCurrent = -314.15926;
            }
        }

        const int32 inputNow = mViewInputFlags;
        double radius        = mViewPos.Length();
        if (inputNow & kViewInputRightButton) {
            const double height = gGameApp.mHeight;
            radius              = ((mMousePitchRate * 20.0 + height * 0.5) / height + 0.05) * gOrbitDistance;
        }
        const double cosPitch = std::cos(mPitchCurrent);
        mViewPos.x            = std::sin(mYawCurrent) * cosPitch * radius;
        mViewPos.y            = -(std::cos(mYawCurrent) * cosPitch * radius);
        mViewPos.z            = std::sin(mPitchCurrent) * radius;
        gFreeCamPrevInput     = inputNow;
        return 0;
    }

    // Скорость: левая кнопка разгоняет (x 2^dt), из стоячего или обратного хода сразу даёт 1.0; правая
    // тормозит (/ 2^2dt), ниже 1.0 - задний ход -1.0. speedF - float-копия скорости между шагами
    double speed = mFreeCamSpeed;
    float speedF = (float)speed;
    if (input & kViewInputLeftButton) {
        if (speed > 0.9) {
            speed  = std::pow(2.0, mGlobalRate) * speedF;
            speedF = (float)speed;
        } else if (speed > 0.0) {
            speed  = 1.0;
            speedF = 1.0f;
        } else {
            speed  = speedF / std::pow(2.0, mGlobalRate + mGlobalRate);
            speedF = (float)speed;
            if (speed > -1.0) {
                speed  = 1.0;
                speedF = 1.0f;
            }
        }
    }
    bool clamp = true;
    if (input & kViewInputRightButton) {
        if (!(speed >= -0.9)) {
            speed = std::pow(2.0, mGlobalRate) * speedF;
        } else if (!(speed >= 0.0)) {
            speed = -1.0;
            clamp = false;
        } else {
            speed = speedF / std::pow(2.0, mGlobalRate + mGlobalRate);
            if (!(speed >= 1.0)) {
                speed = -1.0;
                clamp = false;
            }
        }
    }
    if (clamp) {
        if (speed > 200.0) {
            speed = 200.0;
        } else if (!(speed >= -200.0)) {
            speed = -200.0;
        }
    }
    mFreeCamSpeed         = speed;
    const double velocity = (input & kViewInputReverse) ? -speed : speed;

    if (mode == kViewModeFlyBank) {
        // Чувствительность к мыши падает с ростом скорости; выше 205 аргумент sqrt отрицателен - NaN в рыскании
        double turnScale  = 1.0;
        double pitchScale = 0.0;
        if (velocity >= 0.0 && velocity < 5.0) {
            turnScale = velocity * 0.2f;
        } else if (velocity > 5.0) {
            turnScale = (200.0f - (velocity - 5.0f)) * 0.005f;
        }
        if (velocity > 5.0) {
            pitchScale = (velocity >= 100.0f) ? 1.0 : velocity * 0.01f;
        }
        mYawCurrent           = std::sqrt(turnScale) * mMouseTurnRate * mGlobalRate + mYawCurrent;
        mPitchCurrent         = mMousePitchRate * mGlobalRate * pitchScale * 0.05 + mPitchCurrent;
        mRollCurrent          = pitchScale * mMouseTurnRate * -0.3333333333333333 * 0.3 + mRollCurrent * 0.7;
        const double cosPitch = std::cos(mPitchCurrent);
        mViewPos.y += std::cos(mYawCurrent) * cosPitch * velocity * mGlobalRate;
        mViewPos.x += -(std::sin(mYawCurrent) * cosPitch * velocity) * mGlobalRate;
        mViewPos.z += std::sin(-mPitchCurrent) * velocity * mGlobalRate;
    } else if (mode == 0) {
        mYawCurrent         = mMouseTurnRate * mGlobalRate + mYawCurrent;
        const double sinYaw = std::sin(mYawCurrent);
        const double cosYaw = std::cos(mYawCurrent);
        mViewPos.y += (velocity * cosYaw + sinYaw * mFreeCamStrafe) * mGlobalRate;
        mViewPos.x += (cosYaw * mFreeCamStrafe - velocity * sinYaw) * mGlobalRate;
        mViewPos.z += mMousePitchRate * mGlobalRate;
    }
    return 0;
}

int GameBase::PreRenderFlags() const {
    return gGameApp.mSoundEnabled && !mRedrawOnly ? BlockBase::kDrawReverse : BlockBase::kDrawReverse | BlockBase::kDrawSkipSound;
}

// Стадии идут в порядке планировщика: фон, комната, передний план. Всё, что шагает раз за
// кадр (террейн, море, ветер, лампы), стоит. Тени и блики машин остаются от последнего кадра
// с шагом мира, вспышек мигалок нет: они живут один кадр
void GameBase::RedrawFrame() {
    const ClockTrackScope clock(platform::ClockTrack::Render);
    const double rate = mGlobalRate;
    mGlobalRate       = 0.0;
    mStereoEye        = 0;

    gFrameRenderer.BeginView(FrameView::Main);
    pGraphicsData->ClearGraphicsBuffers();
    BeginFrameRender();
    if (mIniParams->mBackFile == -1) {
        ClearDevice(8);
    }
    RenderBackground();
    ReleaseDrawUploadedCopies();
    TreeRender::ResetLamps();
    EngineTask::DrawRoomStage(this);
    RenderForeground();
    // Обход комнаты собрал двойников свечений заново: следующий кадр нарисовал бы их дважды
    if (gAEffectsGame && gTaskTwinsCollector) {
        gTaskTwinsCollector->Clear();
    }
    EndFrameRender();
    gFrameRenderer.EndView();

    mGlobalRate = rate;
}

// 0x5DE570 (слот 45) - начало кадра: замер времени кадра (mFrameLen/mGlobalRate/mTimePassed), сброс
// тайминга рендера, публикация стерео-параметров и маркера кадра в Renderer, копия текущей палитры модуля
// в mPalette, публикация mRenderFlags в gRenderStateFlags. Возврат не используется
int GameBase::BeginFrame() {
    if (mFixedStepActive) {
        // Шаг прохода - шаг расчёта; ENV/debugtime главнее, как и без фиксированного шага
        mGlobalRate = mDebugTime > 0 ? static_cast<double>(mDebugTime) * 0.001 : mSimStep.GetStep();
        mTimePassed += mGlobalRate;
        return 0;
    }
    // Игровой высокоточный таймер: грубый таймер квантует rawDelta в 0 -> dt = 0 -> NaN в физике
    double now    = GameTimeMs() * 0.001;
    int debugTime = mDebugTime;

    double rawDelta = now - mPrevFrameTick;
    mFrameLen       = rawDelta;

    if (debugTime > 0) {
        mGlobalRate = (double)debugTime * 0.001;
    } else if (UsesFixedStep()) {
        // Первый проход сессии с фиксированным шагом - тоже шаг, а не время загрузки
        mGlobalRate = gSimulationTuning.StepSeconds();
    } else {
        double step = rawDelta - mRenderTime - gGameApp.mPauseDurationMs * 0.001;
        mGlobalRate = step;
        if (step > 0.3 && debugTime == 0) {
            mGlobalRate = 0.05; // кламп зависания кадра
        }
    }

    mTimePassed += mGlobalRate;

    if (mGlobalRate < 0.0 || mGlobalRate > 100.0) {
        mGlobalRate = 0.0;
    }

    mRenderTime    = 0.0; // сброс аккумулятора профайлера рендера
    mPrevFrameTick = now;
    return BeginFrameRender();
}

int GameBase::BeginFrameRender() {
    Renderer* r = mRenderer;

    // Начало кадра рендера: сброс статистики, света и кэшей, без clear
    r->BeginRenderPass(-1);

    r->mStereoEyeShift = mStereoSeparation;
    r->mStereoTilt     = mStereoAngle;

    r->mFrameMarker = mGameModules->mFrameCounter; // счётчик кадра
    ++mGameModules->mFrameCounter;

    gPixelsCount = 0;

    // Копия текущей палитры модуля в mPalette (256 RGB); EndFrame применит её при mPaletteChangedFlag
    GraphicsPalette* palTex = mGameModules->mPaletteTextures[mGameModules->mMainPaletteId];
    for (int i = 0; i < 256; ++i) {
        mPalette.mColors[i] = palTex->mColors[i];
    }

    int mainId = mGameModules->mMainPaletteId;
    if (mLastMainPaletteId != mainId) {
        mLastMainPaletteId  = mainId;
        mPaletteChangedFlag = 1;
        gRenderStateFlags   = mRenderFlags;
        return mainId;
    }
    gRenderStateFlags = mRenderFlags;
    return (int)mRenderFlags;
}

void GameBase::EndFrameRender() {
    if (mPaletteChangedFlag) {
        // Залить mPalette в устройство
        mPalette.Upload();
        pGraphicsData->SetPalette(
            mGameModules->mPaletteTextures[mGameModules->mMainPaletteId]);
        mPaletteChangedFlag = 0;
    }

    // Конец кадра рендера: снять текстурные стадии и весь стек света
    mRenderer->EndRenderPass();
}

// 0x5DE740 (слот 46) - конец кадра: применение сменённой палитры, сброс текстур и света рендера,
// удаление устаревших звуковых голосов
void GameBase::EndFrame() {
    if (!mFixedStepActive) {
        EndFrameRender();
    }
    BlockLamp::DeleteRetired();

    // Голос живёт, пока его обновляют между утилизациями. Звуки мира обновляет обход комнат
    // раз за кадр, поэтому с фиксированным шагом утилизирует только первый проход кадра
    if (gGameApp.mSoundEnabled && (!mFixedStepActive || mFramePasses == 0)) {
        gGameApp.ReapStaleVoices();
    }

    // Дамп матрицы камеры в view.key (gViewKeyDumpEnabled) не делается
}

bool GameBase::UsesFixedStep() const {
    // Отладочная заморозка шага (gFixedStepMs) сама задаёт шаг кадра. В записи и воспроизведении
    // поездки и в сетевой игре шаг равен кадру: темп их сообщений и записей задан им
    return gSimulationSettings.fixedStep && gFixedStepMs == 0 && gMenuControls->GetRecordPlayState() == kRecordOff && gMenuControls->GetMultiplayerMode() == 0;
}

void GameBase::RunFixedStepFrame() {
    const double now     = GameTimeMs() * 0.001;
    mFrameLen            = now - mPrevFrameTick;
    const double elapsed = mFrameLen - mRenderTime - gGameApp.mPauseDurationMs * 0.001;
    mPrevFrameTick       = now;
    mRenderTime          = 0.0;

    const int32 passes = mSimStep.BeginFrame(elapsed, gSimulationTuning.StepSeconds());
    mFixedStepActive   = true;
#ifdef KING_TEST_HARNESS
    harness::OnFixedStepFrame();
#endif
    if (!gPoseInterpolation.IsRecording()) {
        gPoseInterpolation.Start();
    }
    for (mFramePasses = 0; mFramePasses < passes; ++mFramePasses) {
#ifdef KING_TEST_HARNESS
        if (!harness::OnSimPass(static_cast<uint32>(mTaskManager.mTickCount + (mTailPending ? 1 : 0)), true)) {
            mSimStep.Defer(passes - mFramePasses);
            break;
        }
#endif
        RunSimPass();
        gPoseInterpolation.Capture(this);
        // Одноразовое нажатие видит один проход; без прохода в кадре оно ждёт следующего
        if (mFramePasses == 0) {
            ReleaseUnboundKeys(gKeyEntries);
        }
    }

    mKeysAwaitPass = mFramePasses == 0;

    // Отрисовка шагает свои анимации (деревья, море) по времени кадра
    const double simRate = mGlobalRate;
    mDrawRate            = std::clamp(elapsed, 0.0, gSimulationTuning.stallLimit);
    mGlobalRate          = mDrawRate;
    mDrawnTime += mGlobalRate;
    ++mDrawnFrames;
    // Кадр рисует мир между двумя последними проходами; позы возвращаются
    // после всех видов кадра (кабина, зеркала)
    gPoseInterpolation.Apply(this, mSimStep.GetAlpha());
    DrawDeferredFrame();
#ifdef KING_TEST_HARNESS
    harness::OnDrawnFrame(mSimStep.GetAlpha());
#endif
    mGlobalRate = simRate;
}

void GameBase::RunSimPass() {
    BeginSimPass();
    if (mTailPending) {
        mTaskManager.RunTail();
    }
    gGameApp.ProcessGamepad();
    mTaskManager.RunHead();
    mTailPending = true;
}

void GameBase::FinishDeferredPass() {
    if (mTailPending) {
        mTaskManager.RunTail();
        mTailPending = false;
    }
    mFixedStepActive = false;
    gPoseInterpolation.Stop();
    LightGlowParticle::ClearLatest();
}

void GameBase::DrawDeferredFrame() {
    BeginFrameRender();
    for (const int stage : EngineTask::kDrawOrder) {
        if (!EngineTask::IsRightEye(stage) || mStereoStages) {
            EngineTask::Draw(this, stage);
        }
    }
    EndFrameRender();
}

// 0x5DC360 (слот 47) - GetFullPath + LoadGameModule + ProcessLink + LinkRoadsInAllRooms
int GameBase::LoadGameModuleFromFolder(char* subFolder, char* b3dName, char* resName) {
    LoadGameModule(GetFullPath(subFolder), b3dName, resName);
    const char* const linkError = gNamedResourceStorage.ProcessLink();
    if (linkError) {
        LogError(linkError);
    }
    if (mGameModules) {
        mGameModules->LinkRoadsInAllRooms();
    }
    return 0;
}

// 0x5DCFF0 (слот 48) - слот 47 с корневым путём ".\\" и пустым именем ресурса
int GameBase::LoadGameModuleFromCurrentDir(char* b3dName) {
    return LoadGameModuleFromFolder(const_cast<char*>(".\\"), b3dName, nullptr);
}

// Слот 49
char* GameBase::LoadModuleAndProcessLink(char* subFolder, const char* moduleName) {
    return SceneElement::LoadModuleAndProcessLink(subFolder, moduleName);
}

// 0x4E0200 (слот 50) - слот 49 с корневым путём ".\\"
char* GameBase::LoadModuleFromCurrentDir(const char* moduleName) {
    return LoadModuleAndProcessLink(const_cast<char*>(".\\"), moduleName);
}

// 0x5DD010 (слот 51) - снести список модулей и забыть текущую комнату
int GameBase::UnloadModules() {
    UnloadAllModules();
    mCurrentRoom = nullptr;
    return 0;
}

// 0x5DC3F0 (слот 52) - переброс семи аргументов; слот не вызывается
int GameBase::CreateRootGameModule(int, int, int, int, int, int, int) {
    LogError("GameBase::CreateRootGameModule", "unreachable slot 52");
    return 0;
}

// Слот 53 - заглушка уровня L1: возвращает адрес статических данных 0x653CD8
int GameBase::ProcessNetMessage(int, char*, int) {
    return 0x653CD8;
}

// Слот 54 - на уровне L1 не исполняется: у TheGame это SyncGame::PumpMessagesAndReplay
int GameBase::PumpMessagesAndReplay() {
    LogError("GameBase::PumpMessagesAndReplay", "unreachable L1 slot 54");
    return 0;
}
