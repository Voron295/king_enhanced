#include "game/tasks/viewer/Viewer.h"

#include "audio/Sound.h"
#include "core/GameApp.h"
#include "core/GameClock.h"
#include "core/KingRand.h"
#include "core/Log.h"
#include "core/MainWindow.h"
#include "core/TruckConfig.h"
#include "game/ai/GameplayEvent.h"
#include "game/ai/Player.h"
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/BlockSpace.h"
#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/core/CabChan.h"
#include "game/core/TheGame.h"
#include "game/effects/EffectMaterials.h"
#include "game/effects/EffectSettings.h"
#include "game/effects/particles/FlameParticle.h"
#include "game/effects/particles/NodePool.h"
#include "game/effects/particles/SmokePuffParticle.h"
#include "game/effects/particles/SteamPuffParticle.h"
#include "game/road/Road.h"
#include "game/tasks/viewer/CameraSettings.h"
#include "game/tasks/viewer/OrbitCamera.h"
#include "game/tasks/viewer/ViewerSounds.h" // gViewerSounds
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/VehicleList.h"
#include "game/vehicle/VehicleNodes.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/tech/TechData.h"
#include "game/world/NamedResourceStorage.h"
#include "game/world/Room.h"
#include "graphics/GfxSurface.h"
#include "graphics/MirrorObj.h"
#include "input/InputManager.h"
#include "io/Joystick.h"
#include "math/EngineAxes.h"
#include "net/InetMessage.h"
#include "ui/Font.h"
#include "ui/hud/HudLayout.h"
#include "ui/menu/MenuControls.h"
#include "ui/menu/MenuGraphics.h"
#include "ui/menu/ingame/MenuInGameCtrl.h"
#include "ui/menu/ingame/MenuInGameSound.h"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <new>

Viewer* gViewerInstance = nullptr; // 0x6D2098

Vector3 GetPlayerReferencePos() {
    if (gViewerInstance && gViewerInstance->mAttachedVehicle) {
        return gViewerInstance->mAttachedVehicle->GetTask()->GetPosMatrix().pos;
    }
    return gCameraPos;
}

// Снимок "смещения погони" кадра: в погоне - mBoxVelocity машины, в интерьере - дельта позы
// камеры, делённая на mGlobalRate.
static Vector3 gCamPosCache = {0.0f, 0.0f, 0.0f}; // 0x696760

// Ширина окна времени, в течение которого после mSmokeEmitStartTime камера ещё выбрасывает
// шлейф дыма.
static float gSmokeEmitWindow = 1.0f; // 0x678784
// "Up"-вектор, который пишет UpdateDeadUpVector; читателей нет.
static Vector3 gDeadUpVector = {0.0f, 0.0f, 9.80000019f};

// 0x531240
Viewer::Viewer(TheGame* game, GameApp* gameApp)
    : Task("_Viewer", TaskPhase::kCamera) {
    mThrottleAxisFilter.Init(FilterKernelRamp, 1.0f, nullptr, 0);
    mSteerAxisFilter.Init(FilterKernelParabola, 0.2f, nullptr, 0);
    mSteerDriftFilter.Init(FilterKernelSqrt, 1.0f, nullptr, 0);
    mCamRollFilter.Init(FilterKernelRamp, 0.30000001f, nullptr, 0);
    mCamPitchFilter.Init(FilterKernelRamp, 0.30000001f, nullptr, 0);

    mGameInstance = game;
    mGameApp      = gameApp;

    // Матрица камеры из состояния игры.
    Matrix camMtx = game->GetViewMatrix();
    mCameraMatrix = camMtx;

    Room* room = game->mCurrentRoom;
    mRoomBlock = room ? room->GetRoom() : nullptr;

    gCameraMatrix     = mCameraMatrix;
    gCameraMatrixPrev = gCameraMatrix;
    // Именно GetInverse, а не Inverse: близнецы расходятся строкой pos.
    gCameraMatrixInv  = mCameraMatrix.GetInverse();
    gCamPosCache      = Vector3 {0.0f, 0.0f, 0.0f};
    gCurrentRoomBlock = nullptr;
    std::strcpy(gCurrentRoomName, "None_Room");

    // Панель-маски по режиму видео (msk\ / m16\ / нет).
    int videoMode = gMenuGraphics->GetVideoIni() & MenuGraphics::kVideoDepthMask;
    if (videoMode == 1) {
        mLFase2Mask  = NamedResourceStorage::GetByName<Mask>("msk\\lfase_2.msk");
        mLFase4MaskA = NamedResourceStorage::GetByName<Mask>("msk\\lfase_4.msk");
        mLFase4MaskB = NamedResourceStorage::GetByName<Mask>("msk\\lfase_4.msk");
        mFase2Mask   = NamedResourceStorage::GetByName<Mask>("msk\\fase_2.msk");
        mFase4MaskA  = NamedResourceStorage::GetByName<Mask>("msk\\fase_4.msk");
        mFase4MaskB  = NamedResourceStorage::GetByName<Mask>("msk\\fase_4.msk");
        mMPanelMask  = NamedResourceStorage::GetByName<Mask>("msk\\m_panel.msk");
    } else if (videoMode == 2) {
        mLFase2Mask  = NamedResourceStorage::GetByName<Mask>("m16\\lfase_2.msk");
        mLFase4MaskA = NamedResourceStorage::GetByName<Mask>("m16\\lfase_4.msk");
        mLFase4MaskB = NamedResourceStorage::GetByName<Mask>("m16\\lfase_4.msk");
        mFase2Mask   = NamedResourceStorage::GetByName<Mask>("m16\\fase_2.msk");
        mFase4MaskA  = NamedResourceStorage::GetByName<Mask>("m16\\fase_4.msk");
        mFase4MaskB  = NamedResourceStorage::GetByName<Mask>("m16\\fase_4.msk");
        mMPanelMask  = NamedResourceStorage::GetByName<Mask>("m16\\m_panel.msk");
    } else {
        mLFase2Mask  = nullptr;
        mLFase4MaskA = nullptr;
        mLFase4MaskB = nullptr;
        mFase2Mask   = nullptr;
        mFase4MaskA  = nullptr;
        mFase4MaskB  = nullptr;
        mMPanelMask  = nullptr;
    }

    for (int i = 0; i < 7; ++i) {
        gCodeProgress[i] = 0;
        gCodeLength[i]   = (int)std::strlen(gCodeStrings[i]);
    }

    mSmokeEmitDir       = -gWorldFront;
    mSmokeEmitStartTime = (float)(GetGameTickCount() - 100.0);

    // container = null -> поиск через NamedResourceStorage.
    mAntiRadarKey     = BlockContainer::FindBlockByName<BlockContainer>(nullptr, "RD_Key");
    mAntiRadarLampKey = BlockContainer::FindBlockByName<BlockContainer>(nullptr, "RD_LampKey");

    mAntiRadarBlinkStart = gTheGame->mTaskManager.mTickCount;
}

// 0x5323E0 - инициализация приборной панели: HUD-маски по видеорежиму (msk\ / m16\ / без
// префикса), камера и проекция в HUD-глобалы, шрифт панели, viewport, запуск задачи.
void Viewer::Init() {
    mCameraWorldMatrix    = kIdentityMatrix;
    mCabViewBasis         = kIdentityMatrix;
    mCabShakeMatrix       = kIdentityMatrix;
    mSmoothedSkid         = 0.0f;
    mSmoothedAccelX       = 0.0f;
    mSmoothedAccelY       = 0.0f;
    mSmoothedAccelZ       = 0.0f;
    mSaddleBlastStartTime = 1000000.0f;
    mRulFrame             = 19;

    int videoMode      = gMenuGraphics->GetVideoIni() & MenuGraphics::kVideoDepthMask;
    const char* prefix = (videoMode == 1) ? "msk" : (videoMode == 2) ? "m16"
                                                                     : "";

    char name[52];

    // Маски руля m_rul_01..m_rul_39 (полный путь по режиму; иначе "$$$.$$$").
    for (int i = 1; i <= 39; ++i) {
        std::sprintf(name, "$$$.$$$");
        if (videoMode == 1)
            std::sprintf(name, "msk\\m_rul_%02d.msk", i);
        if (videoMode == 2)
            std::sprintf(name, "m16\\m_rul_%02d.msk", i);
        mRulMask[i - 1] = NamedResourceStorage::GetByName<Mask>(name);
    }
    mSideView        = 0;
    mSideViewStepRun = 0;

    // Цифровые маски приборов (big/small/smallr/gear) 0..9.
    for (int i = 0; i < 10; ++i) {
        std::sprintf(name, "%s\\big%d.msk", prefix, i);
        mBigMask[i] = NamedResourceStorage::GetByName<Mask>(name);
        std::sprintf(name, "%s\\small%d.msk", prefix, i);
        mSmallMask[i] = NamedResourceStorage::GetByName<Mask>(name);
        std::sprintf(name, "%s\\smallr%d.msk", prefix, i);
        mSmallRMask[i] = NamedResourceStorage::GetByName<Mask>(name);
        std::sprintf(name, "%s\\gear%02d.msk", prefix, i);
        mGearMask[i + 1] = NamedResourceStorage::GetByName<Mask>(name);
    }
    std::sprintf(name, "%s\\gear_r.msk", prefix);
    mGearMask[0] = NamedResourceStorage::GetByName<Mask>(name);

    for (int i = 0; i < 18; ++i) {
        std::sprintf(name, "%s\\rpm%02d.msk", prefix, i);
        mRpmMask[i] = NamedResourceStorage::GetByName<Mask>(name);
    }
    std::sprintf(name, "%s\\autogear.msk", prefix);
    mAutogearMask = NamedResourceStorage::GetByName<Mask>(name);
    std::sprintf(name, "%s\\park.msk", prefix);
    mParkMask = NamedResourceStorage::GetByName<Mask>(name);
    std::sprintf(name, "%s\\f_panel.msk", prefix);
    mFPanelMask = NamedResourceStorage::GetByName<Mask>(name);

    mHudPanX    = 0;
    mHudPanY    = 0;
    mCameraMode = gMenuControls->GetVmodeIni();

    // Позиция камеры и проекция мирового front (северная ось {0,1,0}) в камеру -> HUD-глобалы
    // (компас, миникарта).
    Vector3 camPos           = mCameraMatrix.pos;
    gJumpEventPos            = camPos;
    gJumpEventPoints.mPos[0] = camPos;
    Vector3 sunCam           = mCameraMatrix.TransformDir(gWorldFront);
    gJumpEventDir            = sunCam;
    gJumpEventPoints.mDir[0] = sunCam;
    gJumpEventPoints.mCount  = 1;
    gJumpEventPoints.mGroup  = 0;
    gJumpEventRoom[0]        = '\0';

    if (mFlags & kViewerHudFont) {
        mHudFont.reset(Font::LoadFromFile("d1.sft"));
    }

    SetupHudViewport();

    gGearSoundLatch    = 0;
    mFfbActive         = 1;
    mVehicleFrontWorld = gWorldRight;
    mCameraPos         = mCameraMatrix.pos;
    // Имя комнаты из блока комнаты.
    std::strcpy(mRoomName, mRoomBlock->mName);
    gGearDownFrame = 0;
    gGearDownTime  = static_cast<float>(mGameInstance->mTimePassed);

    Start();
}

// 0x5322E0 - прямоугольник viewport'а приборки по размеру окна и смещениям (индекс
// mSideView = 0/1), затем TheGame::InitGraphicsRect.
void Viewer::SetupHudViewport() {
    // Записи лобового и бокового вида
    const int32* const kLeftBias   = gMaskXView0 + 2;
    const int32* const kTopBias    = gMaskYView0 + 2;
    const int32* const kHeightBias = gMaskYView1 + 2;
    const int kMinTop              = GetTopBarBottom();

    int idx  = mSideView;
    int h    = mGameApp->mHeight;
    int w    = mGameApp->mWidth;
    int base = idx ? mHudSidePanX : mHudPanX;
    int add  = idx ? mHudSidePanY : mHudPanY;

    int left   = base + kLeftBias[idx];
    int top    = (int)((double)(h - 480) * 0.2061855670103093 + (double)kTopBias[idx] + (double)add);
    int bottom = top + kHeightBias[idx];
    if (w >= 780 && h >= 580) {
        top += 50;
        bottom += 50;
    }
    if (left < 0) {
        left = 0;
    }
    if (top < kMinTop) {
        top = kMinTop;
    }
    if (bottom <= top) {
        bottom = top + 1;
    }
    if (bottom > h) {
        bottom = h;
    }

    int right;
    if (w > left) {
        right = w;
    } else {
        right = left + 1;
        if (left + 1 < w) {
            right = w;
        }
    }

    Rect rect {left, top, right, bottom};
    mGameInstance->InitGraphicsRect(rect);
}

// 0x5319A0 - отцепление машины от камеры: сброс call-cab у CabChan, room-глобалы в
// "None_Room", для машины из глобального списка - выход из кабины, обнуление callback'а и
// флагов, сброс полей привязки. При debug-флагах закрываются warn/debug-логи.
Vehicle* Viewer::DetachVehicle() {
    gCabChan->ReleaseCallCab();
    gCurrentRoomBlock = nullptr;
    std::sprintf(gCurrentRoomName, "None_Room");
    Vehicle* found = FindVehicleInList(mAttachedVehicle);
    if (!found) {
        return found;
    }
    mAttachedVehicle->LeaveCabView();
    mAttachedVehicle->SetViewerAttached(0);
    mAttachedVehicle->mCallback51DC = nullptr;
    Vehicle* veh                    = mAttachedVehicle;
    veh->mFeatureFlags &= ~Vehicle::kFeaturesViewer;
    mAttachedVehicle = nullptr;
    mVehTechId       = 0;
    mDebugCopter     = nullptr;
    if (gPrintDynamics || gPrintTimeStatistics || gPrintJoy) {
        CloseWarnLogFile();
        CloseDebugLogFiles();
    }
    return veh;
}

// 0x531A70 - настройка кабины и приборки для tech-а привязанной машины. Ключи ищутся в
// контейнере пер-tech таблицы (при null-контейнере - по глобальному хранилищу); шкалы и
// лобовое окно - из techData.
void Viewer::SetupVehicleCab(Vehicle* veh) {
    int techId               = veh->mTechId;
    VehicleNodes& cab        = gVehicleNodes[techId];
    BlockContainer* keysRoot = cab.mCabNode;
    if (keysRoot) {
        mGearKey     = BlockContainer::FindBlockByName(keysRoot, "GearKey");
        mAvtoKey     = BlockContainer::FindBlockByName(keysRoot, "AvtoKey");
        mParkKey     = BlockContainer::FindBlockByName(keysRoot, "ParkKey");
        mFuelLampKey = BlockContainer::FindBlockByName(keysRoot, "FuelLampKey");
        mTrailerKey  = BlockContainer::FindBlockByName(keysRoot, "TrailerKey");
    } else {
        mGearKey     = nullptr;
        mAvtoKey     = nullptr;
        mParkKey     = nullptr;
        mFuelLampKey = nullptr;
        mTrailerKey  = nullptr;
    }
    char name[100];
    for (int i = 0; i < 5; ++i) {
        std::sprintf(name, "KMeter%dKey", i);
        mKMeterKey[i] = BlockContainer::FindBlockByName(keysRoot, name);
    }
    mTachoSpace      = cab.mTachoSpace;
    mTachoMatrix     = cab.mTachoMatrix;
    mSpeedSpace      = cab.mSpeedSpace;
    mSpeedMatrix     = cab.mSpeedMatrix;
    mSpeedScaleX     = gTechData[techId].mSpeedScaleX;
    mTachScaleX      = gTechData[techId].mTachScaleX;
    mSpeedScaleY     = gTechData[techId].mSpeedScaleY;
    mTachScaleY      = gTechData[techId].mTachScaleY;
    mFuelArrowSpace  = cab.mFuelArrowSpace;
    mFuelArrowMatrix = cab.mFuelArrowMatrix;
    mFuelScale       = gTechData[techId].mFuelScale;
    gCabChan->InitCabSpaces(veh);
    mCabFrontWindow0               = gTechData[techId].mCabFrontWindow[0];
    mCabFrontWindow1               = gTechData[techId].mCabFrontWindow[1];
    mCabFrontWindow2               = gTechData[techId].mCabFrontWindow[2];
    mCabFrontWindow3               = gTechData[techId].mCabFrontWindow[3];
    gViewerSounds.mCameraSoundTime = 0.0f;
}

// 0x53B0E0 - применить флаги устройства ввода к cab-состоянию привязанной машины.
void Viewer::ApplyCabInputFlags() {
    if (mAttachedVehicle && mAttachedVehicle->mCarData) {
        mAttachedVehicle->mCarData->mCabState.SetInputFlags(
            gInputFromDevice1 != 0, gInputFromDevice2 != 0);
    }
}

// 0x531A50 - callback mCallback51DC привязанной машины: при нулевом аргументе отцепить её.
static void DetachViewerVehicleCb(int32 arg) {
    if (gViewerInstance && arg == 0) {
        gViewerInstance->DetachVehicle();
    }
}

// 0x531C70 - привязка машины к камере.
void Viewer::AttachVehicle(Vehicle* veh) {
    DetachVehicle();
    if (!veh) {
        WriteLogError("_Viewer::attach_vehicle(): veh==NULL");
    }
    mAttachedVehicle = veh;
    veh->SetViewerAttached(1);
    mAttachedVehicle->mCallback51DC = DetachViewerVehicleCb;
    mAttachedVehicle->mFeatureFlags |= Vehicle::kFeaturesViewer;

    if (veh->mCarData) {
        mVehTechId        = mAttachedVehicle->mCarData->mTechId;
        CarVBase* carData = mAttachedVehicle->mCarData;
        mCameraMatrix     = carData->mCameraMatrix;
        mRoomBlock        = carData->mRoomBlock;
        mAttachedVehicle->SetVehinStateRaw(CarVBase::kVehinStateSolver);
        mAttachedVehicle->mCarData->mCabState.mIsRealisticHandling = (gMenuControls->GetArcarIni() == 0);
        mAttachedVehicle->mCarData->mCabState.mSteerRate =
            (float)((double)gMenuInGameCtrl->GetSens() * 0.01);
        mAttachedVehicle->mCarData->mCabState.mSteerDamp =
            (float)((double)gMenuInGameCtrl->GetPower() * 0.01);
        mAttachedVehicle->mCarData->SetAutoGearbox(gMenuInGameCtrl->GetAutGb());
        // Режим посадки по типу сессии: сингл - 2; мультиплеер-клиент - 0;
        // хост - 0 только при активном светофоре.
        int netMode = gMenuControls->GetMultiplayerMode();
        if (netMode == 0) {
            mAttachedVehicle->mCarData->mCabState.mSeatMode = 2;
        } else if (netMode == 2 || ((mFlags & kViewerHostRaceSeat) && mTaskTrafficLight && mTaskTrafficLight->mStartsRace)) {
            mAttachedVehicle->mCarData->mCabState.mSeatMode = 0;
        } else {
            mAttachedVehicle->mCarData->mCabState.mSeatMode = 2;
        }
        ApplyCabInputFlags();
        mAirBrakeOn = mAttachedVehicle->mCarData->mIsHandbrakeOn;
    } else {
        mVehTechId = mAttachedVehicle->mTechId;
    }

    // Наблюдатель из techData: наклон mViewerTangent и mEyeMatrix = mEyeBaseMatrix =
    // Translation(OV).
    mMPanelMask    = nullptr;
    mViewerTangent = gTechData[mVehTechId].mViewerTangent;
    mEyeMatrix     = Matrix::Translation(gTechData[mVehTechId].mObserverOffset.x,
        gTechData[mVehTechId].mObserverOffset.y,
        gTechData[mVehTechId].mObserverOffset.z);
    mEyeBaseMatrix = mEyeMatrix;

    // Поправка высоты посадки: h = z-компонента OV в системе кузова минус локальный офсет машины;
    // при h > 1.5 базовая матрица опускается до 1 м, от неё зеркала проецируются на кабину.
    // Глаз опускается вместе с ней только по настройке (GetEyeMatrix)
    Matrix bodyM   = mAttachedVehicle->GetTask()->mBodyMatrixInv;
    float h        = bodyM.TransformPoint(mEyeMatrix.pos).z - mAttachedVehicle->mSupportPoint.z;
    mHighCabinDrop = 0.0f;
    if (h > 1.5) {
        mHighCabinDrop = h >= 3.0f ? 1.0f : (float)((h - 1.5) * 0.6666666666666666);
    }
    mEyeBaseMatrix.pos.z -= mHighCabinDrop;

    gOrbitCamera.Reset();
    gSurfaceCfgFlag = 0;
    SetupVehicleCab(mAttachedVehicle);

    if (gPrintDynamics || gPrintTimeStatistics || gPrintSlave || gPrintJoy) {
        OpenWarnLog();
        EnableDebugLogs();
        char timeBuf[100];
        GetTime(timeBuf);
        char dest[200];
        std::sprintf(dest, "\n----------Vehicle ATTACHED--------%s-------------", timeBuf);
        WriteWarnLog(dest);
    }

    mOffRoadFfbTime             = (float)mGameInstance->mTimePassed;
    mDriftNoiseTravel[0]        = 0.0f;
    mDriftNoiseTravel[1]        = 0.0f;
    mDriftNoiseTravel[2]        = 0.0f;
    mDriftNoiseTravel[3]        = 0.0f;
    mDriftNoiseInterval[0]      = 1.0f;
    mDriftNoiseInterval[1]      = 1.0f;
    mDriftNoiseInterval[2]      = 1.0f;
    mDriftNoiseInterval[3]      = 1.0f;
    mDriftNoiseIntervalScale[0] = 3.0f;
    mDriftNoiseIntervalBase[0]  = 1.0f;
    mDriftNoiseAmplitude[0]     = 0.06f;
    mDriftNoiseIntervalScale[1] = 5.0f;
    mDriftNoiseIntervalBase[1]  = 15.0f;
    mDriftNoiseAmplitude[1]     = 0.08f;
    mDriftNoiseIntervalScale[2] = 20.0f;
    mDriftNoiseIntervalBase[2]  = 10.0f;
    mDriftNoiseAmplitude[2]     = 0.12f;
    mDriftNoiseIntervalScale[3] = 50.0f;
    mDriftNoiseIntervalBase[3]  = 10.0f;
    mDriftNoiseAmplitude[3]     = 0.15f;
    mFfbActive                  = 0;
    joySendFFBCommand(4);

    mVehicleFrontWorld = gWorldRight;
    mCameraPos         = mAttachedVehicle->GetTaskPosMatrix().pos;
    // Имя комнаты машины.
    std::strcpy(mRoomName, mAttachedVehicle->GetTaskBlock()->mName);

    mSteerDriftFilter.SetDefaultValues((float)GetGameTickCount(), 0.0f);
    mThrottleAxisFilter.SetDefaultValues((float)GetGameTickCount(), 0.0f);
    mSteerAxisFilter.SetDefaultValues((float)GetGameTickCount(), 0.0f);
    mCamRollFilter.SetDefaultValues((float)GetGameTickCount(), 0.0f);
    mCamPitchFilter.SetDefaultValues((float)GetGameTickCount(), 0.0f);

    WinSetCursorPosition(gGameApp.mWidth / 2, gGameApp.mHeight / 2);
    gFloat6D1BB8       = 0.0f;
    gCabViewAngle      = 0.0f;
    gCabViewAngleReset = 0;
    gMirrorObj.ClearView();
    mIsZoneWarningShown = 0;
    mEventZone          = 0;
    mPrevEventZone      = 0;
    mPrevPrevEventZone  = 0;
    mCameraWorldMatrix  = mAttachedVehicle->GetTaskPosMatrix();
    mSmokeEmitDir       = -gWorldFront;
    mSmokeEmitStartTime = (float)(GetGameTickCount() - 100.0);
    gAirBrakeStopTime   = (float)GetGameTickCount();
}

// 0x531900. Фильтры и база ~Task разрушаются C++-цепочкой.
Viewer::~Viewer() {
    DetachVehicle();
}

// 0x52F9C0 - проиграть звук-эффект с громкостью, домноженной на множитель меню звука.
// Произведение округляется до float один раз, обе громкости Play получают одно значение.
static void PlaySoundWithMenuVolume(Sound* snd, float volume) {
    if (!snd) {
        return;
    }
    double scale = 1.0;
    if (gMenuInGameSound) {
        scale = (double)gMenuInGameSound->GetEffectVolumePercent() * 0.01;
    }
    const float scaled = (float)((double)volume * scale);
    snd->Play(scaled, scaled);
}

// 0x53B370 - "полное ТО" привязанной машины.
void Viewer::RepairAttachedVehicle(float fraction) {
    if (!mAttachedVehicle) {
        return;
    }
    PlaySoundWithMenuVolume(gViewerSounds.mRepair, 0.4f);
    mAttachedVehicle->RestoreAllWear(fraction);
}

// 0x535F30 - локальная матрица камеры вида из кабины. Матрица только с yaw и её обратная
// считаются, но не читаются; наружу в обеих ветках уходит mCabViewBasis.
Matrix* Viewer::GetCabCameraLocal(Matrix* out) {
    const Matrix chaseLocal = GetCabCameraBasis(0);
    double posX, posY, posZ, rotX, rotY, rotZ;
    chaseLocal.GetPosAndRot(&posX, &posY, &posZ, &rotX, &rotY, &rotZ);
    const Matrix yawOnly    = Matrix::FromPosAndRot(posX, posY, posZ, 0.0, rotY, 0.0);
    const Matrix yawOnlyInv = yawOnly.GetInverse();
    (void)yawOnlyInv;

    const Matrix result = mCabViewBasis; // копируется до подгонки viewport'а

    // Подгон HUD-viewport'а под окно: InitGraphicsRect зовётся, только если текущий
    // прямоугольник элемента разошёлся с видом под полосой приборов {0, top, w, h}.
    const int32 winW   = mGameApp->mWidth;
    const int32 winH   = mGameApp->mHeight;
    const int32 top    = GetTopBarBottom();
    const Rect current = mGameInstance->GetWinRect();
    if (current.left != 0 || current.top != top || current.right != winW || current.bottom != winH) {
        Rect full {0, top, winW, winH};
        mGameInstance->InitGraphicsRect(full);
    }

    *out = result;
    return out;
}

// 0x53B130 - "up"-вектор в gDeadUpVector. Три пути дают разные знаки:
//   P1 (нет машины / нет carData): (+up.x, +up.y, +up.z)
//   P2 (седло сорвано):            (+n.x,  +n.y,  -n.z), n = normalize(mApparentGravityLocal)
//   P3 (иначе):                    (-up.x, -up.y, +up.z)
void Viewer::UpdateDeadUpVector() {
    const Vector3 up = gWorldUp;

    Vehicle* const veh  = mAttachedVehicle;
    CarVBase* const car = veh ? veh->mCarData : nullptr;
    if (!veh || !car) {
        // P1 - знаки не меняются.
        gDeadUpVector = up;
        return;
    }

    float tailX, tailY, tailZ;
    if (car->mSaddleOverload != 0) {
        // P2 - направление срыва седла.
        const Vector3 n = car->mApparentGravityLocal.Normalized();
        tailX           = -n.x;
        tailY           = -n.y;
        tailZ           = -n.z;
    } else {
        // P3: ускорение машины в системе кузова считается и нормируется, но результат не используется.
        const double dt       = GetClampedFrameDt();
        MovingBox* const task = veh->GetTask();
        const Vector3& v0     = task->mVelocity;
        const Vector3& v1     = task->mPrevVelocity;

        // Из ускорения вычитается up * -9.8
        const Vector3 acc = (v0 - v1) / (float)dt - up * -9.8f;
        Vector3 dir       = task->GetPoseInverse().TransformDir(acc);
        dir.Normalize();
        (void)dir;

        tailX = up.x;
        tailY = up.y;
        tailZ = up.z;
    }

    // Общий хвост P2/P3: знак меняют только X и Y.
    gDeadUpVector.x = -tailX;
    gDeadUpVector.y = -tailY;
    gDeadUpVector.z = tailZ;
}

// 0x535A20 - тряска кабины и камеры. Сравнения идут с double (0.2 / 0.087 / 0.3), а
// присваиваются float-литералы (0.2f / 0.087f / 0.30000001f) - это разные числа, сливать нельзя.
// Верхний кламп z NaN не ловит, нижний - ловит.
void Viewer::UpdateCabShake() {
    Vehicle* const veh = mAttachedVehicle;
    if (!veh) {
        mCabShakeMatrix = gIdentityMatrix;
        return;
    }
    CarVBase* const cd = veh->mCarData;
    if (!cd) {
        mCabShakeMatrix = gIdentityMatrix;
        return;
    }

    float shakeY = cd->mApparentGravityLocal.y * 0.004999999888241291f;
    float shakeX = cd->mApparentGravityLocal.x * 0.004999999888241291f;

    const double dt10 = GetClampedFrameDt() * 10.0;
    const float kA    = (float)std::pow(0.8, dt10);

    // Деление идёт над точным double, а не над float-копией.
    const double sp = std::fabs((double)cd->mCurrentPlanarSpeed);
    const float kB  = (float)std::pow((1.0 - sp / (sp + 5.0)) * 0.1 + 0.9, dt10);

    if (cd->mCabState.mSurfaceMode != 0 || cd->mMaterialCurve.mIndex == 1) {
        shakeY = (float)(shakeY * 0.3);
        shakeX = (float)(shakeX * 0.3);
    }

    // Кламп по величине - строгое ">" (NaN мимо), знак через "> 0.0f" (NaN уходит в минус).
    if (std::fabs(shakeY) > 0.04363323003053665) {
        shakeY = (shakeY > 0.0f) ? 0.04363323003053665f : -0.04363323003053665f;
    }
    if (std::fabs(shakeX) > 0.0872664600610733) {
        shakeX = (shakeX > 0.0f) ? 0.0872664600610733f : -0.0872664600610733f;
    }

    const float oneMinusA = 1.0f - kA;
    {
        CabChan* const cab = gCabChan;
        cab->SetCabShakeRotX(oneMinusA * shakeY + kA * cab->GetCabShakeRotX());
    }
    {
        CabChan* const cab = gCabChan;
        cab->SetCabShakeRotY(oneMinusA * shakeX + kA * cab->GetCabShakeRotY());
    }

    Vector3 acc   = gZeroVector;
    float skidSum = 0.0f;
    for (int32 i = 0; i < 4; ++i) {
        const float skid = cd->mWheelSkidAccumCopy[i];
        skidSum += skid;

        const Vector3& w = cd->mWheelBasePosSnapshot[i];
        // 0.7 / длина проекции w на плоскость xy
        const float r  = (float)(0.7 / std::sqrt((double)w.x * w.x + (double)w.y * w.y));
        const double a = std::asin((double)r * skid);
        acc += gWorldUp.Cross(w) * (float)(2.0 * a * r);
    }

    // Сравнения с double, присваиваются float-литералы.
    double z = (double)skidSum * 0.3;
    if (z > 0.3) {
        z = 0.30000001192092896f;
    }
    if (!(z >= -0.3)) { // NaN клампится вниз, а вверх - нет
        z = -0.30000001192092896f;
    }

    const float oneMinusB = 1.0f - kB;
    mSmoothedSkid         = (float)(oneMinusB * z + kB * mSmoothedSkid);

    if (!(cd->mCurrentForwardSpeed >= 3.0f)) {
        acc *= (float)std::fabs((double)cd->mCurrentForwardSpeed * 0.3333333432674408f);
    }

    if ((double)acc.x > 0.2) {
        acc.x = 0.2f;
    }
    if (!((double)acc.x >= -0.2)) {
        acc.x = -0.2f;
    }
    if ((double)acc.y > 0.087) {
        acc.y = 0.087f;
    }
    if (!((double)acc.y >= -0.087)) {
        acc.y = -0.087f;
    }
    // acc.z не клампится вовсе.

    mSmoothedAccelX = oneMinusB * acc.x + kB * mSmoothedAccelX;
    mSmoothedAccelY = oneMinusB * acc.y + kB * mSmoothedAccelY;
    mSmoothedAccelZ = oneMinusB * acc.z + kB * mSmoothedAccelZ;

    CabChan* const cab = gCabChan;
    const float rx     = -cab->GetCabShakeRotX() - mSmoothedAccelX;
    const float ry     = cab->GetCabShakeRotY() - mSmoothedAccelY;

    const Matrix shift = Matrix::Translation(ry * 4.0f, rx * -4.0f, mSmoothedSkid - (ry * ry + rx * rx) * 4.0f);

    mCabShakeMatrix = (Matrix::RotationX(rx) * Matrix::RotationY((float)(ry * 0.1))) * shift;
}

static_assert(offsetof(TechData, mSmokePos) == 0x740, "TechData::mSmokePos");
static_assert(offsetof(TechData, mSmokePos2) == 0x758, "TechData::mSmokePos2");

// 0x4BC2C0 - один клуб шлейфа: пар или дым с долей по threshold, при threshold > 0.5 ещё и
// язык пламени.
static void SpawnSmokePlumePuff(const Vector3* pos, const Vector3* vel) {
    const float threshold = static_cast<float>(VisualRand() * static_cast<double>(kKingRandScale) + 0.1f);
    // При NaN - дым
    if (VisualRand() * static_cast<double>(kKingRandScale) > threshold) {
        if (PoolNode* const node = PoolAlloc(0xC0, gSteamPuffPool)) {
            new (node) SteamPuffParticle(gTheGamePtr, pos, vel, gMvaporMaterials, gMvaporMaterialsCount, 0.75f);
        }
    } else {
        if (PoolNode* const node = PoolAlloc(0xC0, gSmokePuffPool)) {
            new (node) SmokePuffParticle(gTheGamePtr, pos, vel, gMsmokeMaterials, gMsmokeMaterialsCount, 0.75f);
        }
    }
    if (!(threshold > 0.5f)) {
        return;
    }
    if (PoolNode* const node = PoolAlloc(0xD4, gFlamePool)) {
        new (node) FlameParticle(gTheGamePtr, pos, vel, gBurnMaterials, gBurnMaterialsCount, 1.0f, 0.5f);
    }
}

namespace {
// Блок kNetMsgEffectAtPos с родом kNetEffectSmokePlume: байт вида, добивка, позиция и скорость
struct SmokePlumePacket {
    uint8 mKind;
    uint8 mPad[3];
    Vector3 mPos;
    Vector3 mVelocity;
};
} // namespace

// 0x4BC430 - шлейф дыма из точки pos со скоростью vel: пять клубов со скоростями
// vel * {0.5, 0.8, 1, 1.2, 1.5}. sendToNet != 0 при записи реплея или в сети дублирует выброс
// пакетом.
void SpawnSmokePlume(const Vector3* pos, const Vector3* vel, int32 sendToNet) {
    if (sendToNet && (gMenuControls->GetRecordPlayState() == kRecordOn || gMenuControls->GetMultiplayerMode())) {
        SmokePlumePacket packet;
        packet.mKind     = kNetEffectSmokePlume;
        packet.mPos      = *pos;
        packet.mVelocity = *vel;
        gTheGamePtr->mFramePacket.AddDataBlock(kNetMsgEffectAtPos, &packet, static_cast<int32>(sizeof(packet)));
    }
    // NaN-настройка шлейф гасит
    if (!(gSmokePlumeEnabled > 0.5f)) {
        return;
    }
    Vector3 puffVel = *vel * 0.5f;
    SpawnSmokePlumePuff(pos, &puffVel);
    puffVel = *vel * 0.8f;
    SpawnSmokePlumePuff(pos, &puffVel);
    puffVel = *vel;
    SpawnSmokePlumePuff(pos, &puffVel);
    puffVel = *vel * 1.2f;
    SpawnSmokePlumePuff(pos, &puffVel);
    puffVel = *vel * 1.5f;
    SpawnSmokePlumePuff(pos, &puffVel);
}

// 0x5360B0
static void EmitVehicleSmokePlume(Vehicle* veh, const Vector3* dir) {
    if (!veh) {
        return;
    }
    MovingBox* const box  = veh->GetTask();
    const Matrix& boxPose = box->mBoxPosMatrix;
    const Matrix pose     = box->mBodyMatrixInv * boxPose;
    const TechData& tech  = gTechData[veh->mTechId];

    const Vector3 vel = boxPose.TransformDir(*dir * 10.0f) + box->mBoxVelocity;

    Vector3 point = pose.TransformPoint(tech.mSmokePos);
    SpawnSmokePlume(&point, &vel, 1);

    // NaN уходит во второй выброс.
    if (!(std::fabs((double)tech.mSmokePos2.z) >= 10.0)) {
        point = pose.TransformPoint(tech.mSmokePos2);
        SpawnSmokePlume(&point, &vel, 1);
    }
}

// 0x536310 - главный покадровый шаг камеры. Фазы: A валидация -> B темп кадра -> C боковой
// обзор -> D переключение вида -> E настройки и saddle-подрыв -> F снимок -> G поза камеры
// (интерьер либо погоня) -> H публикация -> I точка обзора и дорога -> J HUD, свет, звук ->
// K debug.
void Viewer::OnCamera() {
    // ---- A - привязанная машина ещё в глобальном списке? ----
    mAttachedVehicle = FindVehicleInList(mAttachedVehicle);
    if (!mAttachedVehicle) {
        return;
    }

    // ---- B - темп кадра и порог автоповтора клавиш обзора ----
    const float globalRate = (float)mGameInstance->mGlobalRate;
    // Каскад трёхступенчатый, но вторая и третья ступени в обоих исходах оставляют 0: фактически
    // это !(dt >= 0.06) ? 1 : 0 ценой до трёх вызовов GetClampedFrameDt. NaN уходит в живую ветку.
    int32 repeatThreshold = 0;
    if (!(GetClampedFrameDt() >= 0.06)) {
        repeatThreshold = 1;
    } else if (!(GetClampedFrameDt() >= 0.10001)) {
        repeatThreshold = 0;
    } else if (!(GetClampedFrameDt() >= 0.2)) {
        repeatThreshold = 0;
    }

    // ---- C - машина состояний бокового обзора ----
    if (mCameraMode != kCameraCab) {
        // Вне кабины боковой обзор сбрасывается целиком.
        gCabViewAngle      = 0.0f;
        gCabViewAngleReset = 0;
        mSideView          = 0;
    } else {
        if (mSideView == 0) {
            mSideViewStepRun = mRunCount;
        }
        if (GetActionKeyState(kActionCamLeft) || GetActionKeyState(kActionCamRight)) {
            if (gMenuControls->GetRecordPlayState() <= kRecordOn) {
                WinSetCursorPosition(gGameApp.mWidth / 2, gGameApp.mHeight / 2);
            }
        }
        if (GetActionKeyState(kActionCamLeft)) {
            const int32 shift = mSideView;
            if (shift < 0) {
                mSideView = 0;
            } else if (shift == 0 || mRunCount - mSideViewStepRun > repeatThreshold) {
                mSideViewStepRun = mRunCount;
                mSideView        = shift + 1;
            }
        } else if (GetActionKeyState(kActionCamRight)) {
            const int32 shift = mSideView;
            if (shift > 0) {
                mSideView = 0;
            } else if (shift == 0 || mRunCount - mSideViewStepRun > repeatThreshold) {
                mSideViewStepRun = mRunCount;
                mSideView        = shift - 1;
            }
        } else {
            // Клавиши отпущены - шаг обратно к центру (2 -> 1, -2 -> -1, иначе 0).
            const int32 shift = mSideView;
            if (shift == 2) {
                mSideView = 1;
            } else {
                mSideView = (shift == -2) ? -1 : 0;
            }
        }
        if (mSideView > 2) {
            mSideView = 2;
        }
        if (mSideView < -2) {
            mSideView = -2;
        }
    }

    // ---- D - переключение интерьер/внешний вид (kActionOutsideView) ----
    if ((mFlags & kViewerAllowViewToggle) && GetActionKeyState(kActionOutsideView) == 1) {
        if (mCameraMode == kCameraCab) {
            mCameraMode = kCameraExternal;
            if (gMenuControls->GetRecordPlayState() <= kRecordOn) {
                WinSetCursorPosition(gGameApp.mWidth / 2, gGameApp.mHeight / 2);
            }
            gOrbitCamera.Reset();
        } else {
            mCameraMode        = kCameraCab;
            gCabViewAngleReset = 1;
            if (gMenuControls->GetRecordPlayState() <= kRecordOn) {
                WinSetCursorPosition(gGameApp.mWidth / 2, gGameApp.mHeight / 2);
            }
        }
        gMenuControls->SetVmodeIni(mCameraMode);
    }

    // ---- E - настройки руля и saddle-таймер подрыва ----
    if (mAttachedVehicle && mAttachedVehicle->mCarData) {
        // Чувствительность/центровка руля из меню управления (int16 -> градусы).
        mAttachedVehicle->mCarData->mCabState.mSteerRate =
            (float)((double)gMenuInGameCtrl->GetSens() * 0.01);
        mAttachedVehicle->mCarData->mCabState.mSteerDamp =
            (float)((double)gMenuInGameCtrl->GetPower() * 0.01);

        if (mAttachedVehicle->mCarData->mSaddleOverload != 0) {
            // NaN игрового времени уходит в живую ветку (перевзвод отсчёта).
            if (!(GetGameTickCount() >= mSaddleBlastStartTime)) {
                mSaddleBlastStartTime = (float)GetGameTickCount();
                if (mFlags & kViewerSounds) {
                    PlaySoundWithMenuVolume(gViewerSounds.mExplos, 0.3f);
                }
            }
            // Оба сравнения знаковые - подрыв и при переполнении, и при уходе < 0.
            const int32 remain =
                1 - (int32)((GetGameTickCount() - mSaddleBlastStartTime) * -10.0f);
            if (remain > 100000 || remain < 0) {
                JumpToEvent(1);
                mGameApp->SetMousePos(mGameApp->mWidth / 2, mGameApp->mHeight / 2);
            }
        } else {
            mSaddleBlastStartTime = 1000000.0f;
        }
    }

    // ---- F..I - весь блок работает только с живой машиной ----
    if (mAttachedVehicle) {
        // UpdateViewAngle сам пишет gCabViewAngle, здесь та же величина пишется повторно.
        gCabViewAngle = (float)CabChan::UpdateViewAngle();

        // Снимок "смещения погони" - линейная скорость бокса машины.
        Vector3 chaseOffset = mAttachedVehicle->GetTask()->mBoxVelocity;
        BlockBase* room     = nullptr;

        if (mCameraMode != kCameraCab) {
            // ---- G1 - внешняя камера: поза берётся у gOrbitCamera (зум, обход препятствий), матрицы
            // тряски кабины обнуляются, боковой обзор гасится.
            const Vector3 savedPos = mCameraWorldMatrix.pos;
            room                   = gOrbitCamera.UpdatePose(&mCameraWorldMatrix, gCameraSettings.chaseSmoothing);
            chaseOffset            = (mCameraWorldMatrix.pos - savedPos) / globalRate;

            mAttachedVehicle->LeaveCabView();
            mCabShakeMatrix = kIdentityMatrix;
            mSmoothedSkid   = 0.0f;
            mSmoothedAccelX = gZeroVector.x;
            mSmoothedAccelY = gZeroVector.y;
            mSmoothedAccelZ = gZeroVector.z;
            mCabViewBasis   = kIdentityMatrix;

            const int32 winW = mGameApp->mWidth;
            const int32 winH = mGameApp->mHeight;
            Rect full {0, GetTopBarBottom(), winW, winH};
            mGameInstance->InitGraphicsRect(full);

            mCamRollFilter.AddVal(0.0f, "_Viewer::run tilt #1");
            mCamPitchFilter.AddVal(0.0f, "_Viewer::run tang #2");
            if (gCabChan) {
                gCabChan->ResetCabView();
            }
        } else {
            // ---- G2 - вид из кабины: тряска кабины, базис бокового обзора, CabChan::UpdateCabView
            // показывает 3D-модель кабины и подменяет пространство корневой комнаты.
            mAttachedVehicle->EnterCabView();
            UpdateCabShake();

            mCabViewBasis = GetCabCameraBasis(0);

            Matrix camLocal;
            GetCabCameraLocal(&camLocal);

            // НЕ const: ветка флага 0x100 ниже пересобирает матрицу на месте.
            Matrix attachSpace = mAttachedVehicle->GetTask()->GetAttachSpaceMatrix(); // a10

            mCameraWorldMatrix = camLocal * GetEyeMatrix();

            // Флаг 0x100 читается через глобал gViewerInstance, а не через this.
            const float cosAbs = (float)std::fabs(std::cos((double)gCabViewAngle));
            if (gViewerInstance->mFlags & kViewerFollowHorizon) {
                double px, py, pz, rX, rY, rZ;
                attachSpace.GetPosAndRot(&px, &py, &pz, &rX, &rY, &rZ);
                mCamRollFilter.AddVal((float)(rZ * 0.6), "_Viewer::run tilt #3");
                mCamPitchFilter.AddVal((float)(rY * 0.6), "_Viewer::run tang #4");
                // Уменьшаемое - rY: зеркальная запись накренит камеру в противоположную сторону.
                const float tangY     = (float)(rY - mCamPitchFilter.Calculate() * cosAbs);
                const double halfTilt = ((double)cosAbs + 1.0f) * rZ * 0.5;
                const double tiltZ =
                    halfTilt - mCamRollFilter.Calculate() * cosAbs * 0.5;
                attachSpace =
                    Matrix::FromPosAndRot(px, py, pz, rX, (double)tangY, tiltZ);
            }

            // Линейная скорость точки камеры от вращения бокса: B x A,
            // A = mCameraWorldMatrix.pos, B = угловая скорость бокса
            const Vector3& a = mCameraWorldMatrix.pos;
            const Vector3& b = mAttachedVehicle->GetTask()->mBoxAngularVelocity;
            chaseOffset += attachSpace.TransformDir(b.Cross(a));

            mCameraWorldMatrix = mCameraWorldMatrix * attachSpace;

            const Matrix vehPose      = mAttachedVehicle->GetTaskPosMatrix();
            const Vector3& posePos    = vehPose.pos;
            BlockBase* const vehBlock = mAttachedVehicle->GetTaskBlock();
            room                      = ResolveRoomForBoxSegment(static_cast<BlockContainer*>(vehBlock),
                &posePos,
                &mCameraWorldMatrix.pos);
            if (!room) {
                room = mAttachedVehicle->GetTaskBlock();
            }
            gCabChan->UpdateCabView();
        }

        // ---- H - публикация матриц камеры ----
        mGameInstance->PlaceViewInRoom(static_cast<BlockRoom*>(room), &mCameraWorldMatrix);
        mCameraWorldMatrixInv = mCameraWorldMatrix.GetInverse();
        // Prev забирает старую gCameraMatrix строго до того, как в неё ляжет mCameraWorldMatrix.
        gCameraMatrixPrev = gCameraMatrix;
        gCameraMatrix     = mCameraWorldMatrix;
        gCameraMatrixInv  = mCameraWorldMatrixInv;
        gMirrorObj.SelectView(*this);

        BlockBase* const prevRoom = gCurrentRoomBlock;
        if (prevRoom != room) {
            std::snprintf(gCurrentRoomName, sizeof(gCurrentRoomName), "%s", room->mName);
        }

        // ---- I - точка обзора -> мир, дорога, свет ----
        gCurrentRoomBlock = room;
        gCamPosCache      = chaseOffset;

        Vector3 viewPoint = -gWorldUp;
        GetEyeMatrix().OffsetPoint(viewPoint);
        const Matrix attachSpaceI = mAttachedVehicle->GetTask()->GetAttachSpaceMatrix();
        attachSpaceI.OffsetPoint(viewPoint);

        {
            // Результат этого вызова не используется.
            const Matrix probePose      = mAttachedVehicle->GetTaskPosMatrix();
            const Vector3& probePos     = probePose.pos;
            BlockBase* const probeBlock = mAttachedVehicle->GetTaskBlock();
            ResolveRoomForBoxSegment(static_cast<BlockContainer*>(probeBlock),
                &probePos,
                &viewPoint);
        }

        const ShapeQueryCallback shapeCb = &GameplayEventCallback;
        VisitShapesAtPoint(mAttachedVehicle->GetTaskBlock(), viewPoint.x, viewPoint.y, viewPoint.z, shapeCb, nullptr);
        VisitShapesAtPoint(mGameInstance->mBackgroundObject, viewPoint.x, viewPoint.y, viewPoint.z, shapeCb, nullptr);

        CarVBase* const car = mAttachedVehicle->mCarData;
        if (car && car->mSaddleOverload == 0 && mAttachedVehicle->mPlayerId != gPlayersPool.end()) {
            PositionId pos = GetPlayerPositionId(mAttachedVehicle->mPlayerId);

            LocalRoadParameters rp;

            if (pos.mRoadId != -1) {
                GetRoadParameters(pos, &rp);
                Vector3 roadPoint = GetCoordinatesByPosId(pos);

                const Matrix poseM  = mAttachedVehicle->GetTaskPosMatrix();
                const Vector3 delta = roadPoint - poseM.pos;
                const double gap    = delta.Length() - rp.mRoadWidth;
                // NaN уходит в пропуск.
                if ((double)car->mCurrentPlanarSpeed * 0.3 > gap) {
                    const Matrix p     = mAttachedVehicle->GetTaskPosMatrix();
                    mVehicleFrontWorld = p.TransformDir(gWorldFront);
                    mCameraPos         = mAttachedVehicle->GetTaskPosMatrix().pos;
                    std::strcpy(mRoomName, mAttachedVehicle->GetTaskBlock()->mName);
                }
            }
        }
    }

    // ---- J - HUD, окно пересчёта света, звуки камеры ----
    UpdateDeadUpVector();
    if (mAttachedVehicle) {
        UpdateHudGauges(0, 0);
    }
    if (mAttachedVehicle && GetGameTickCount() >= mSmokeEmitStartTime) {
        const float windowEnd = (float)((double)gSmokeEmitWindow + mSmokeEmitStartTime);
        // Живая ветка - "не больше" вместе с NaN.
        if (!(GetGameTickCount() > windowEnd)) {
            EmitVehicleSmokePlume(mAttachedVehicle, &mSmokeEmitDir);
        }
    }
    if (mFlags & kViewerSounds) {
        MakeSounds();
    }

    // ---- K - debug-накладки (truck.ini [ENV] prn_dynamics / prn_time_statistics) ----
    if (gPrintDynamics || gPrintTimeStatistics || gPrintJoy) {
        // TODO: debug-накладки не реализованы.
    }

    if (gPrintDynamics || gPrintTimeStatistics || gPrintJoy) {
        FlushWarnLog();
    }
}

Matrix Viewer::GetEyeMatrix() const {
    Matrix eye = mEyeMatrix;
    if (!gCameraSettings.highCabinEye) {
        eye.pos.z -= mHighCabinDrop;
    }
    return eye;
}
