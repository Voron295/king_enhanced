#include "MirrorObj.h"

#include "core/GameApp.h"
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/BlockSpace.h"
#include "game/core/CabChan.h"
#include "game/core/SceneElement.h" // слоты 12/15 экрана зеркал
#include "game/core/TheGame.h"      // mTheGame->mTaskManager
#include "game/tasks/TaskManager.h"
#include "game/tasks/TaskTvCamera.h"
#include "game/tasks/TaskTvCameraMonitor.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/tech/TechDataLoader.h"
#include "game/world/NamedResourceStorage.h"
#include "game/world/Room.h"
#include "graphics/GfxSurface.h"
#include "graphics/Mask.h"
#include "graphics/Mirrors.h"
#include "graphics/frame/FrameRenderer.h"
#include "math/EngineAxes.h"
#include "ui/hud/HudLayout.h"
#include "ui/menu/MenuGraphics.h" // gMenuGraphics, GetVideoIni

#include <cmath>

MirrorObj gMirrorObj;      // 0x6F68D0

int32 gMirrorSidePass = 1; // 0x67E178

int32 gMirrorLeftDX  = 0;  // 0x6F6A40
int32 gMirrorLeftDY  = 0;  // 0x6F6A30
int32 gMirrorLeftW   = 0;  // 0x6F6970
int32 gMirrorLeftH   = 0;  // 0x6F695C
int32 gMirrorRightDX = 0;  // 0x6F6A44
int32 gMirrorRightDY = 0;  // 0x6F6A38
int32 gMirrorRightW  = 0;  // 0x6F6974
int32 gMirrorRightH  = 0;  // 0x6F6964
int32 gMirrorTopDX   = 0;  // 0x6F6A3C
int32 gMirrorTopDY   = 0;  // 0x6F6A34
int32 gMirrorTopW    = 0;  // 0x6F696C
int32 gMirrorTopH    = 0;  // 0x6F6960
int32 gMirrorTopX    = 0;  // 0x6F6A5C
int32 gMirrorTopY    = 0;  // 0x6F6A60

// 0x595200. Сперва настройка вьюпорта, затем кадр зеркала.
void MirrorObj::RenderTopMirror() {
    mTopMirrorDrawn = false;
    gMirrorSidePass = 0;
    GetMirrorsScreen()->SetupViewport();
    MirrorFrame frame;
    if (GetMirrorsScreen()->PrepareView(&frame)) {
        Mirrors* const mirrors   = GetMirrorsScreen();
        const int32 savedCabView = mirrors->RenderView(GameView::MirrorTop, frame);
        mirrors->RestoreCabView(savedCabView);
        const GfxSurface* const surface = mirrors->pGraphicsData;
        const Rect window               = mirrors->pGraphicsData->GetWindowRect();
        mTopArea                        = {window.left, window.top, window.left + surface->mWidth, window.top + surface->mHeight};
        mTopMask                        = frame.mMask;
        mTopX                           = frame.mX;
        mTopY                           = frame.mY;
        mTopMirrorDrawn                 = true;
    }
    gMirrorSidePass = 1;
}

void MirrorObj::DrawTopMirror() {
    if (!mTopMirrorDrawn) {
        return;
    }
    mTopMirrorDrawn  = false;
    const Rect& area = mTopArea;
    const RectF dst  = {static_cast<float>(area.left), static_cast<float>(area.top), static_cast<float>(area.right), static_cast<float>(area.bottom)};
    gCanvas.DrawTexture(gFrameRenderer.GetOwnTargetTexture(), gFrameRenderer.GetOwnTargetWidth(), gFrameRenderer.GetOwnTargetHeight(), dst, area);
    DrawMask2(gGameApp.mRootScreen->pGraphicsData, mTopX, mTopY, mTopMask, 0);
}

void MirrorObj::Init() {
    BlockSpace* const space = new BlockSpace();
    mOwnSpace               = space;
    mSpace                  = space;
    Room* const room        = new Room(mOwnSpace);
    mOwnRoom                = room;
    mRoom                   = room;
    mRect.left              = 0x1AE;
    mRect.right             = 0x212;
    mRect.top               = 0x2B;
    mRect.bottom            = 0x76;
    Mirrors* const mirrors  = new Mirrors(gGameApp.mRootScreen, &mRect, mOwnRoom);
    mMirrors                = mirrors;
    mMirrorsScreen          = mirrors;
    gGameApp.AddScreenElement(mirrors);
}

// 0x598C70
void MirrorObj::Disable(int32 mode) {
    if (mMode == 0) {
        return;
    }
    if (mode == 2) {
        mMode = 0;
        return;
    }
    if (mMode == 2 || !mMirrors) {
        return;
    }
    mMode = 0;
    mMirrors->SetActive();
    if (mTaskTvCamera && mTaskTvCamera->mTaskManager) {
        mTaskTvCamera->Suspend();
    }
}

void MirrorObj::ForgetTaskTvCamera(const TaskTvCamera* camera) {
    if (mTaskTvCamera == camera) {
        mTaskTvCamera = nullptr;
    }
}

// 0x598D10
void MirrorObj::Init2() {
    if (mMode == 2) {
        return;
    }
    Disable(1);
    mMirrorsScreen->SetActive();
}

// 0x598CC0
void MirrorObj::SetRoomBlock(BlockRoom* room, Matrix* matrix) {
    if (mMode == 0 || mMode == 2) {
        return;
    }
    ReplaceSpace(mSpace, BlockSpace::kMatrixSet, matrix);
    mRoom->SetRoom(room);
}

void MirrorObj::SelectView(const Viewer& viewer) {
    // При взгляде прямо качение кабины меняет знак frontX, и боковое зеркало мерцало бы,
    // переключаясь между левым и правым: при малых углах поворота головы его нет
    constexpr float kMinSideMirrorAngleRad = 0.2f;

    mView                  = {};
    Vehicle* const vehicle = viewer.mAttachedVehicle;
    if (!vehicle || viewer.mCameraMode != Viewer::kCameraCab) {
        return;
    }
    Matrix roomMatrix = gIdentityMatrix;
    gRootRoom->GetSpace()->GetMatrix(roomMatrix);
    const float frontX = roomMatrix.TransformDir(gWorldFront).x;

    // NaN уходит в верхнее зеркало, а затем в левое
    if (gTopMirrorOn && !(std::fabs(frontX) >= 0.1)) {
        mView.side                = MirrorSide::Top;
        const CarVBase* const car = vehicle->mCarData;
        if (car && car->mTechId >= gTechClassFirst[0] && car->mTechId < gTechClassFirst[1]) {
            mView.isCar         = true;
            const Vector3 left  = GetMirrorCameraPosForVehicle(vehicle, 0);
            const Vector3 right = GetMirrorCameraPosForVehicle(vehicle, 2);
            mView.cameraPos     = (left + right) * 0.5f;
        } else {
            mView.cameraPos = GetMirrorCameraPosForVehicle(vehicle, 0);
        }
    } else if (!(std::fabs(gCabViewAngle) < kMinSideMirrorAngleRad)) {
        if (!(frontX >= 0.0f)) {
            mView.side      = MirrorSide::Left;
            mView.cameraPos = GetMirrorCameraPosForVehicle(vehicle, 0);
        } else {
            mView.side      = MirrorSide::Right;
            mView.cameraPos = GetMirrorCameraPosForVehicle(vehicle, 2);
        }
    }
    ApplyViewShape();
}

void MirrorObj::ApplyViewShape() {
    int32 width  = 0;
    int32 height = 0;
    switch (mView.side) {
        case MirrorSide::Top:
            width  = gMirrorTopW;
            height = gMirrorTopH;
            break;
        case MirrorSide::Left:
            width  = gMirrorLeftW;
            height = gMirrorLeftH;
            break;
        case MirrorSide::Right:
            width  = gMirrorRightW;
            height = gMirrorRightH;
            break;
        default:
            return;
    }
    mRoom->SetMirrorFlag(1);
    mRoom->SetViewScaleX(1.0f);
    // Угол обзора зеркала задаёт штатная форма области, размер на экране на него не влияет
    mRoom->SetViewScaleY(static_cast<float>(static_cast<double>(height) * mRoom->GetViewScaleX() / width));
}

void MirrorObj::ReselectView(const Viewer& viewer) {
    SelectView(viewer);
    if (mTaskTvCamera && mTaskTvCamera->IsActive()) {
        mTaskTvCamera->OnCamera();
    }
}

// 0x597500. Комната - ItemBase::mRootBlock подобъекта MovingBox.
void MirrorObj::UpdateVehicleRoom(Vehicle* vehicle) {
    mVehicle = vehicle;
    if (!vehicle) {
        return;
    }
    Matrix pose = vehicle->GetTaskPosMatrix();
    SetRoomBlock(static_cast<BlockRoom*>(mVehicle->GetTask()->mRootBlock), &pose);
}

namespace {

// Одна ветка switch'а SetupView: маски для набора "15" и "16" (выбор по
// GetDepthModeForRes() == kResDepth15) и значения глобалов раскладки.
struct MirrorLayout {
    int32 frameWidth;       // ширина штатного кадра, под который снята раскладка
    const char* masks15[3]; // левое, правое, верхнее
    const char* masks16[3];
    int32 topX, topY, topDX, topDY, topW, topH;
    int32 leftDX, leftDY, leftW, leftH;
    int32 rightDX, rightDY, rightW, rightH;
};

// Индекс - ступень графики интерфейса.
const MirrorLayout kMirrorLayouts[4] = {
    {640,
        {"m15\\mirrLS.msk", "m15\\mirrRS.msk", "m15\\mirrTS.msk"},
        {"m16\\mirrLS.msk", "m16\\mirrRS.msk", "m16\\mirrTS.msk"},
        0x1D4,
        50,
        7,
        6,
        0x9C,
        50,
        5,
        7,
        0x33,
        0x99,
        4,
        3,
        0x19,
        0x48},
    {800,
        {"m15\\mirrLM.msk", "m15\\mirrRM.msk", "m15\\mirrTM.msk"},
        {"m16\\mirrLM.msk", "m16\\mirrRM.msk", "m16\\mirrTM.msk"},
        0x23C,
        50,
        8,
        8,
        0xD2,
        0x3C,
        7,
        9,
        0x3F,
        0xBE,
        6,
        4,
        0x1E,
        0x5A},
    {1024,
        {"m15\\mirrLL.msk", "m15\\mirrRL.msk", "m15\\mirrTL.msk"},
        {"m16\\mirrLL.msk", "m16\\mirrRL.msk", "m16\\mirrTL.msk"},
        0x2A8,
        50,
        10,
        10,
        0x118,
        0x50,
        9,
        12,
        0x51,
        0xF3,
        8,
        6,
        0x26,
        0x72},
    {1600,
        {"m15\\mirrLH.msk", "m15\\mirrRH.msk", "m15\\mirrTH.msk"},
        {"m16\\mirrLH.msk", "m16\\mirrRH.msk", "m16\\mirrTH.msk"},
        0x45D,
        50,
        10,
        10,
        0x1CC,
        0x96,
        14,
        0x13,
        0x7E,
        0x17B,
        14,
        9,
        0x3C,
        0xB6},
};

} // namespace

// 0x597570. Ступень вне 0x10..0x40 оставляет маски и раскладку прежними.
void MirrorObj::SetupView(BlockRoom* room, Matrix* viewMatrix, int32 /*unused*/) {
    mSpace         = mOwnSpace;
    mMirrorsScreen = mMirrors;
    mRoom          = mOwnRoom;
    mMode          = 0;
    mView          = {};
    mRoomBlock     = room;
    mViewMatrix    = *viewMatrix;
    mRoom->SetRoom(room);
    mRoom->SetViewScaleX(1.0f);
    mRoom->SetViewScaleY(1.0f);
    ReplaceSpace(mSpace, BlockSpace::kMatrixSet, &mViewMatrix);
    mMirrorsScreen->ShareGameModules(mTheGame->mGameModules);
    mMirrorsScreen->InitMainObjects();
    ApplyHudLayout();
    mRainNode = BlockContainer::FindBlockByName(nullptr, "RainNode");
}

void MirrorObj::ApplyHudLayout() {
    const int32 resolution = gMenuGraphics->GetHudMode();
    if (resolution >= 0x10 && resolution <= 0x40) {
        const MirrorLayout& layout = kMirrorLayouts[resolution / 0x10 - 1];
        const char* const* masks   = GetDepthModeForRes() == kResDepth15 ? layout.masks15 : layout.masks16;
        mMaskLeft                  = NamedResourceStorage::GetByName<Mask>(masks[0]);
        mMaskRight                 = NamedResourceStorage::GetByName<Mask>(masks[1]);
        mMaskTop                   = NamedResourceStorage::GetByName<Mask>(masks[2]);
        // Верхнее зеркало держится правого края кадра и стоит под полосой приборов
        gMirrorTopX    = layout.topX + gGameApp.mWidth - layout.frameWidth;
        gMirrorTopY    = layout.topY + GetTopBarBottom() - kTopBarHeight;
        gMirrorTopDX   = layout.topDX;
        gMirrorTopDY   = layout.topDY;
        gMirrorTopW    = layout.topW;
        gMirrorTopH    = layout.topH;
        gMirrorLeftDX  = layout.leftDX;
        gMirrorLeftDY  = layout.leftDY;
        gMirrorLeftW   = layout.leftW;
        gMirrorLeftH   = layout.leftH;
        gMirrorRightDX = layout.rightDX;
        gMirrorRightDY = layout.rightDY;
        gMirrorRightW  = layout.rightW;
        gMirrorRightH  = layout.rightH;
    }
}

void MirrorObj::SetEnabled(int32 on) {
    if (mMode != 0 || on == 0) {
        return;
    }
    mMode = on;
    if (mMirrorsScreen) {
        mMirrorsScreen->bFlags |= ScreenElement::kScreenShown;
    }
    if (mTaskTvCamera) {
        mTaskTvCamera->Restart();
        SetCameraMode(0);
        SetRoomBlock(mTaskTvCamera->GetCurrentRoom(), mTaskTvCamera->GetCameraMatrix());
    }
}

void MirrorObj::SetCameraMode(int32 mode) {
    mCameraMode = mode;
    if (!mTaskTvCamera) {
        return;
    }
    if (mode != 0) {
        mTaskTvCamera->SelectPreset(TaskTvCamera::kTvCameraFixed);
        return;
    }
    mTaskTvCamera->SetPose(TaskTvCamera::kTvCameraFixed, GetMirrorCameraOffset(GetMirrorCameraPosForVehicle(mVehicle, 0)));
}

// 0x598CF0
void MirrorObj::Reinstall() {
    if (mMode == 2) {
        return;
    }
    mMirrorsScreen->bFlags |= ScreenElement::kScreenShown;
    SetEnabled(1);
}

// 0x5979B0. Создаёт две задачи и отдаёт их планировщику игры: TaskTvCamera (в mTaskTvCamera) и
// TaskTvCameraMonitor (никуда не сохраняется, ею владеет только планировщик).
void MirrorObj::Rebuild() {
    TaskTvCamera* const camera = new TaskTvCamera();
    mTaskTvCamera              = camera;
    mTheGame->mTaskManager.Add(camera);
    mTaskTvCamera->Attach(mRoomBlock, &mViewMatrix);
    mTaskTvCamera->Restart();

    TaskTvCameraMonitor* const monitor = new TaskTvCameraMonitor();
    mTheGame->mTaskManager.Add(monitor);
    monitor->Start();
}
