#include "graphics/Mirrors.h"

#include "core/GameApp.h"
#include "game/blocks/BlockBase.h"
#include "game/blocks/BlockSpace.h"
#include "game/core/CabChan.h"
#include "game/core/TheGame.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/tech/TechDataLoader.h"
#include "game/world/Room.h"
#include "graphics/DisplayState.h"
#include "graphics/GfxSurface.h"
#include "graphics/MirrorObj.h"
#include "graphics/Renderer.h"
#include "graphics/frame/FrameRenderer.h"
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

void Mirrors::PrepareRender() {
    PrepareMirror(true);
}

void Mirrors::PrepareMirror(bool sidePass) {
    const Pass pass = sidePass ? Pass::Side : Pass::Top;
    if (mPrepared == pass) {
        mPrepared = Pass::None;
    }
    MirrorFrame frame;
    if (!PrepareView(&frame, sidePass)) {
        return;
    }
    mFrame = frame;
    if (gMirrorObj.GetMode() != 0) {
        mView.mTimePassed = gMenuControls->GetTheGame()->mView.mTimePassed;
        // Шагает только главный вид кадра
        mView.mGlobalRate = 0.0;
        mView.mPass       = RenderPass::Mirror;
        // Камера зеркала у машины игрока - машину не видит, камера ТВ - видит снаружи
        mView.SetCaps(kViewHidesOwnVehicle, frame.mIsCar);
        CollectLayers(*mIniParams);
    }
    mPrepared = pass;
}

bool Mirrors::RenderTop(MirrorFrame* frame) {
    if (mPrepared != Pass::Top) {
        return false;
    }
    mPrepared = Pass::None;
    RenderView(GameView::MirrorTop, mFrame);
    *frame = mFrame;
    return true;
}

void Mirrors::Render() {
    if (mPrepared != Pass::Side) {
        return;
    }
    mPrepared                = Pass::None;
    const MirrorFrame& frame = mFrame;
    RenderView(GameView::MirrorSide, frame);
    GfxSurface* const surface = gGameApp.mRootScreen->pGraphicsData;
    if (frame.mScale != 1.0f) {
        const DrawTransformScope transform(frame.mScale, frame.mX, frame.mY);
        DrawMask2(surface, 0, 0, frame.mMask, 0);
    } else {
        DrawMask2(surface, frame.mX, frame.mY, frame.mMask, 0);
    }
}

bool Mirrors::PrepareView(MirrorFrame* frame, bool sidePass) {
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

    const MirrorView& view = gMirrorObj.GetView();

    // Текущее зеркало
    int32 offsetX  = 0;
    int32 offsetY  = 0;
    int32 mirrorW  = 0;
    int32 mirrorH  = 0;
    Mask* mask     = nullptr;
    int32 x        = 0;
    int32 y        = 0;
    Vector3 camPos = view.cameraPos;
    // Область вида и рамка на экране: у бокового зеркала растут и сжимаются вместе с кабиной
    float scale  = 1.0f;
    int32 areaDX = 0;
    int32 areaDY = 0;
    int32 areaW  = 0;
    int32 areaH  = 0;

    if (view.side == MirrorSide::None) {
        return false;
    }
    if (view.side == MirrorSide::Top) {
        if (sidePass) {
            return false;
        }
        offsetX = gMirrorTopDX;
        offsetY = gMirrorTopDY;
        mirrorW = gMirrorTopW;
        mirrorH = gMirrorTopH;
        mask    = gMirrorObj.GetMaskTop();
        x       = gMirrorTopX;
        y       = gMirrorTopY;
        areaDX  = offsetX;
        areaDY  = offsetY;
        areaW   = mirrorW;
        areaH   = mirrorH;
    } else {
        if (!sidePass) {
            return false;
        }
        if (view.side == MirrorSide::Left) {
            offsetX = gMirrorLeftDX;
            offsetY = gMirrorLeftDY;
            mirrorW = gMirrorLeftW;
            mirrorH = gMirrorLeftH;
            mask    = gMirrorObj.GetMaskLeft();
        } else {
            offsetX = gMirrorRightDX;
            offsetY = gMirrorRightDY;
            mirrorW = gMirrorRightW;
            mirrorH = gMirrorRightH;
            mask    = gMirrorObj.GetMaskRight();
        }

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
        Matrix roomMatrix = gIdentityMatrix;
        gRootRoom->GetSpace()->GetMatrix(roomMatrix);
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

    gMirrorObj.ApplyViewShape();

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
    frame->mIsCar = view.isCar;
    frame->mScale = scale;
    return true;
}

void Mirrors::RenderView(GameView view, const MirrorFrame& frame) {
    const Rect window = pGraphicsData->GetWindowRect();
    const Rect area   = {window.left, window.top, window.left + pGraphicsData->mWidth, window.top + pGraphicsData->mHeight};
    // Боковое зеркало рисуется с экранными цветами: в освещённую сцену оно попадает готовой картинкой
    const bool sideImage = view == GameView::MirrorSide && gFrameRenderer.InLitScene();
    // Зеркало ездит по экрану вместе с головой: цель во весь кадр не пересоздаётся
    const Rect whole   = {0, 0, static_cast<int32>(gFrameRenderer.GetWidth()), static_cast<int32>(gFrameRenderer.GetHeight())};
    FrameViewDesc desc = DescribeGameView(view, &area);
    if (sideImage) {
        desc.mOwnTarget = true;
        desc.mArea      = whole;
    }
    gFrameRenderer.BeginView(desc);
    if (gMirrorObj.GetMode() == 1 && (gRenderStateFlags & kRenderZBuffer)) {
        pGraphicsData->ClearGraphicsBuffers();
    }

    if (gMirrorObj.GetMode() != 0) {
        if (mIniParams->mBackFile == -1) {
            ClearDevice(8);
        }
        SceneElement::Render();
    } else {
        ClearDevice(1);
    }
    gFrameRenderer.EndView();
    if (sideImage) {
        gFrameRenderer.DrawOwnTarget(area);
    }
}
