#include "graphics/Mirrors.h"

#include "core/GameApp.h"
#include "game/blocks/BlockBase.h"
#include "game/blocks/BlockSpace.h"
#include "game/core/CabChan.h"
#include "game/core/TheGame.h"
#include "game/tasks/TaskTvCamera.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/tech/TechDataLoader.h"
#include "game/world/Room.h"
#include "graphics/DisplayState.h"
#include "graphics/GfxSurface.h"
#include "graphics/MirrorObj.h"
#include "graphics/Renderer.h"
#include "graphics/frame/FrameRenderer.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"
#include "ui/hud/HudLayout.h"
#include "ui/menu/MenuControls.h"

#include <cmath>
#include <stddef.h>

Mirrors::Mirrors(ScreenElement* screen, Rect* rect, Room* room)
    : SceneElement(screen, rect, room, gTheGame->mIniParams) {
    mOwnIniParams           = *mIniParams;
    mOwnIniParams.mBackFile = 1;
    mIniParams              = &mOwnIniParams;
}

int Mirrors::ProcessEvents(void* controllerData) {
    gTheGame->ProcessEvents(controllerData);
    return 1;
}

void Mirrors::ProcessRender() {
    // При взгляде прямо, качение кабины меняет знак отклонения frontX в функции PrepareView(),
    // из-за чего постоянно переключается отрисовка то правого, то левого зеркала, и возникает мерцание.
    // Поэтому при малых углах поворота салонной камеры не производим расчёт и отрисовку зеркал.
    constexpr float kMinMirrorRenderAngleRad = 0.2f;

    if (std::fabs(gCabViewAngle) < kMinMirrorRenderAngleRad) {
        return;
    }

    MirrorFrame frame;
    if (!PrepareView(&frame)) {
        return;
    }
    const int32 savedCabView  = RenderView(FrameView::MirrorSide, frame);
    GfxSurface* const surface = gGameApp.mRootScreen->pGraphicsData;
    if (frame.mScale != 1.0f) {
        const DrawTransformScope transform(frame.mScale, frame.mX, frame.mY);
        DrawMask2(surface, 0, 0, frame.mMask, 0);
    } else {
        DrawMask2(surface, frame.mX, frame.mY, frame.mMask, 0);
    }
    RestoreCabView(savedCabView);
}

bool Mirrors::PrepareView(MirrorFrame* frame) {
    Viewer* const viewer = gViewerInstance;
    if (!viewer || !viewer->mAttachedVehicle || viewer->mCameraMode != Viewer::kCameraCab || !(gTheGame->bFlags & ScreenElement::kScreenVisible)) {
        return false;
    }
    const RoomRenderParams* const gameParams = gMenuControls->GetTheGame()->mIniParams;
    mIniParams->mFogFar                      = gameParams->mFogFar;
    mIniParams->mFogNear                     = gameParams->mFogNear;
    mIniParams->mAmbientR                    = gameParams->mAmbientR;
    mIniParams->mAmbientG                    = gameParams->mAmbientG;
    mIniParams->mAmbientB                    = gameParams->mAmbientB;
    mIniParams->mBackFile                    = gameParams->mBackFile;

    const int32 width  = gGameApp.mRootScreen->GetWidth();
    const int32 height = gGameApp.mRootScreen->GetHeight();

    Matrix roomMatrix = gIdentityMatrix;
    gRootRoom->GetSpace()->GetMatrix(roomMatrix);

    const float frontX = roomMatrix.TransformDir(gWorldFront).x;

    // Текущее зеркало
    int32 offsetX = 0;
    int32 offsetY = 0;
    int32 mirrorW = 0;
    int32 mirrorH = 0;
    Mask* mask    = nullptr;
    int32 x       = 0;
    int32 y       = 0;
    int32 isCar   = 0;
    Vector3 camPos {};
    // Область вида и рамка на экране: у бокового зеркала растут и сжимаются вместе с кабиной
    float scale  = 1.0f;
    int32 areaDX = 0;
    int32 areaDY = 0;
    int32 areaW  = 0;
    int32 areaH  = 0;

    // NaN уходит в верхнее зеркало, а затем в левое
    if (gTopMirrorOn && !(std::fabs(frontX) >= 0.1)) {
        if (gMirrorSidePass) {
            return false;
        }
        Vehicle* const vehicle    = viewer->mAttachedVehicle;
        const CarVBase* const car = vehicle->mCarData;
        if (car && car->mTechId >= gTechClassFirst[0] && car->mTechId < gTechClassFirst[1]) {
            isCar               = 1;
            const Vector3 left  = GetMirrorCameraPosForVehicle(vehicle, 0);
            const Vector3 right = GetMirrorCameraPosForVehicle(vehicle, 2);
            camPos              = (left + right) * 0.5f;
        } else {
            camPos = GetMirrorCameraPosForVehicle(vehicle, 0);
        }
        offsetX = gMirrorTopDX;
        offsetY = gMirrorTopDY;
        mirrorW = gMirrorTopW;
        mirrorH = gMirrorTopH;
        mask    = gMirrorObj.GetMaskTop();
        gMirrorObj.GetTaskTvCamera()->SetPose(TaskTvCamera::kTvCameraFixed, Matrix::RotationZ(3.14159274f) * Matrix::Translation(camPos.x, camPos.y, camPos.z));
        x      = gMirrorTopX;
        y      = gMirrorTopY;
        areaDX = offsetX;
        areaDY = offsetY;
        areaW  = mirrorW;
        areaH  = mirrorH;
    } else {
        if (!gMirrorSidePass) {
            return false;
        }
        if (!(frontX >= 0.0f)) {
            camPos  = GetMirrorCameraPosForVehicle(viewer->mAttachedVehicle, 0);
            offsetX = gMirrorLeftDX;
            offsetY = gMirrorLeftDY;
            mirrorW = gMirrorLeftW;
            mirrorH = gMirrorLeftH;
            mask    = gMirrorObj.GetMaskLeft();
        } else {
            camPos  = GetMirrorCameraPosForVehicle(viewer->mAttachedVehicle, 2);
            offsetX = gMirrorRightDX;
            offsetY = gMirrorRightDY;
            mirrorW = gMirrorRightW;
            mirrorH = gMirrorRightH;
            mask    = gMirrorObj.GetMaskRight();
        }
        gMirrorObj.GetTaskTvCamera()->SetPose(TaskTvCamera::kTvCameraFixed, Matrix::RotationZ(3.14159274f) * Matrix::Translation(camPos.x, camPos.y, camPos.z));

        // Проекция точки зеркала камерой кабины: центр и половины размеров её
        // области на экране, тангенсы половин углов обзора
        const Rect cabArea   = gCabChan ? gCabChan->GetWinRect() : Rect {0, 0, width, height};
        const double halfW   = (cabArea.right - cabArea.left) * 0.5;
        const double halfH   = (cabArea.bottom - cabArea.top) * 0.5;
        const double centerX = cabArea.left + halfW;
        const double centerY = cabArea.top + halfH;
        const double tanX    = gRootRoom->GetViewScaleX() * 0.5;
        const double tanY    = gRootRoom->GetViewScaleY() * 0.5;
        // Якорь зеркала - по штатному обзору кабины в области под полосой приборов высотой
        // kTopBarHeight: ни зум, ни высота полосы не сдвигают его по кабине
        const double baseTanX     = kCabViewScaleX * GetWideScreenFactor() * 0.5;
        const double baseTanY     = kCabViewScaleY * 0.5;
        const int32 baseTop       = gCabChan ? cabArea.top - (GetTopBarBottom() - kTopBarHeight) : cabArea.top;
        const double baseHalfH    = (cabArea.bottom - baseTop) * 0.5;
        const double baseCenterY  = baseTop + baseHalfH;
        const Vector3 eyeToMirror = camPos - viewer->mEyeBaseMatrix.pos;
        const auto toCamera       = [](Vector3 point, const Matrix& view) {
            view.GetInverse().OffsetPoint(point);
            return point;
        };
        // Место зеркала на кабине задано штатной проекцией (90 градусов по ширине,
        // высота кадра по высоте) при голове, до упора повёрнутой к зеркалу. Точка,
        // которую камера кабины при этом повороте видит там же, проецируется камерой
        // кабины при любом повороте: зеркало движется вместе с кабиной
        Vector3 anchor             = eyeToMirror;
        const float* const neck    = gTechData[viewer->mAttachedVehicle->mTechId].mDriversNeckAngles;
        constexpr float kDegToRad  = 3.14159265f / 180.0f;
        const Matrix lookLeftView  = Matrix::RotationZ(-neck[0] * kDegToRad);
        const Matrix lookRightView = Matrix::RotationZ(-neck[6] * kDegToRad);
        const Vector3 lookLeft     = toCamera(eyeToMirror, lookLeftView);
        const Vector3 lookRight    = toCamera(eyeToMirror, lookRightView);
        const bool leftCloser      = lookLeft.y > lookRight.y;
        const Vector3& look        = leftCloser ? lookLeft : lookRight;
        if (look.y > 0.1) {
            const double fullHalfW = width / 2;
            const double fullHalfH = height / 2;
            const double ox        = fullHalfW * look.x / (look.y * GetWideScreenFactor());
            const double oy        = fullHalfH - fullHalfH * look.z / look.y;
            anchor                 = {static_cast<float>((fullHalfW + ox - centerX) * look.y * baseTanX / halfW), look.y, static_cast<float>((baseCenterY - oy) * look.y * baseTanY / baseHalfH)};
            (leftCloser ? lookLeftView : lookRightView).OffsetPoint(anchor);
        }
        // Тряска сдвигает камеру относительно цилиндра кабины: зеркало держится
        // стенки цилиндра, точка уходит вдоль луча от глаза на его радиус
        const float horizontal = std::hypot(anchor.x, anchor.y);
        if (gCabChan && gCabChan->GetCabRadius() > 0.0f && horizontal > 0.01f) {
            anchor *= gCabChan->GetCabRadius() / horizontal;
        }
        camPos = toCamera(anchor, roomMatrix);
        // Зеркало за спиной и NaN не рисуются
        if (!(camPos.y > 0.1)) {
            return false;
        }
        // Зеркало растёт и сжимается вместе с кабиной на экране. Множители обзора кабины при
        // зуме считаются во float: у штатного обзора зеркало остаётся ровно штатного размера
        const double zoom = baseTanY / tanY * (halfH / baseHalfH);
        if (std::fabs(zoom - 1.0) > 1e-4) {
            scale = static_cast<float>(zoom);
        }
        areaDX = static_cast<int32>(std::lround(offsetX * scale));
        areaDY = static_cast<int32>(std::lround(offsetY * scale));
        areaW  = static_cast<int32>(std::lround(mirrorW * scale));
        areaH  = static_cast<int32>(std::lround(mirrorH * scale));
        x      = static_cast<int32>(centerX + halfW * camPos.x / (camPos.y * tanX) - areaW / 2);
        y      = static_cast<int32>(centerY - halfH * camPos.z / (camPos.y * tanY) - areaH / 2);
        if (x < 0) {
            return false;
        }
        if (areaW + x >= width - 1) {
            return false;
        }
    }

    mCurrentRoom->SetMirrorFlag(1);
    mCurrentRoom->SetViewScaleX(1.0f);
    // Угол обзора зеркала задаёт штатная форма области, размер на экране на него не влияет
    mCurrentRoom->SetViewScaleY(static_cast<float>(static_cast<double>(mirrorH) * mCurrentRoom->GetViewScaleX() / mirrorW));

    if (gMirrorObj.GetMode() == 1) {
        const int32 left   = areaDX + x;
        const int32 top    = y + areaDY;
        const int32 right  = areaW + left;
        const int32 bottom = areaH + top;
        if (left <= 0 || right >= width - 1 || top <= 0 || bottom >= height - 1) {
            return false;
        }
        InitGraphicsRect(Rect {left, top, right, bottom});
    }
    frame->mMask  = mask;
    frame->mX     = x;
    frame->mY     = y;
    frame->mIsCar = isCar;
    frame->mScale = scale;
    return true;
}

int32 Mirrors::RenderView(FrameView view, const MirrorFrame& frame) {
    Viewer* const viewer = gViewerInstance;
    const Rect window    = pGraphicsData->GetWindowRect();
    const Rect area      = {window.left, window.top, window.left + pGraphicsData->mWidth, window.top + pGraphicsData->mHeight};
    gFrameRenderer.BeginView(view, &area);
    if (gMirrorObj.GetMode() == 1 && (gRenderStateFlags & kRenderZBuffer)) {
        pGraphicsData->ClearGraphicsBuffers();
    }

    // Зеркало видит машину снаружи: на время его кадра вид кабины снимается
    int32 savedCabView = 0;
    if (Vehicle* const vehicle = viewer->mAttachedVehicle) {
        savedCabView = vehicle->mCargo.mIsCabView;
        if (frame.mIsCar) {
            vehicle->EnterCabView();
        } else {
            vehicle->LeaveCabView();
        }
    }

    if (gMirrorObj.GetMode() != 0) {
        if (mIniParams->mBackFile == -1) {
            ClearDevice(8);
        }
        BlockBase* const rainNode = gMirrorObj.GetRainNode();
        const bool rainHidden     = rainNode && rainNode->IsFlagSet(BlockFlag::Hidden);
        mRenderer->mTimePassed    = gMenuControls->GetTheGame()->mRenderer->mTimePassed;
        // Шагает только главный вид кадра
        mRenderer->mGlobalRate = 0.0;
        mRenderer->SetPassKind(Renderer::PassKind::Mirror);
        SceneElement::ProcessRender();
        if (rainNode && rainHidden) {
            rainNode->SetFlag(BlockFlag::Hidden);
        }
    } else {
        ClearDevice(1);
    }
    gFrameRenderer.EndView();
    return savedCabView;
}

void Mirrors::RestoreCabView(int32 savedCabView) {
    if (savedCabView) {
        gViewerInstance->mAttachedVehicle->EnterCabView();
    } else {
        gViewerInstance->mAttachedVehicle->LeaveCabView();
    }
}
