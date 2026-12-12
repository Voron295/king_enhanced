#include "game/world/Room.h"

#include "debug/DebugUi.h"
#include "game/blocks/BlockSpace.h"
#include "game/core/TheGame.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/DisplayState.h"
#include "graphics/GfxSurface.h"
#include "graphics/Renderer.h"
#include "io/GameFile.h"
#include "math/Matrix.h"

#include <cmath>
#include <cstring>

Room* gRootRoom = nullptr; // 0x696CCC

Room::Room(BlockSpace* space)
    : mSpace(space) {
}

// 0x5EB430 / 0x5EB440 - 2*atan2(scale*0.5, 1.0)
double Room::GetFovX() const {
    return 2.0 * std::atan(static_cast<double>(mViewScaleX) * 0.5);
}

double Room::GetFovY() const {
    return 2.0 * std::atan(static_cast<double>(mViewScaleY) * 0.5);
}

// 0x5EB640 - первое имя - отложенная ссылка на пространство, второе - либо ссылка на комнату,
// либо пара "имя:комната" в собственные буферы (без SetLink)
int Room::LoadFromFile(FILE* f) {
    char buf[64];

    ReadNameFromFile(buf, f);
    gNamedResourceStorage.SetLink(buf, &mSpace);

    ReadNameFromFile(buf, f);
    int32 i = 0;
    while (buf[i] && buf[i] != ':') {
        ++i;
    }
    if (!buf[i]) {
        gNamedResourceStorage.SetLink(buf, &mRoom);
    } else {
        buf[i] = 0;
        strcpy(mName, buf);
        strcpy(mRoomName, &buf[i + 1]);
    }

    // Фиксированные FOV-множители 4:3 (гориз./верт.), не зависят от разрешения
    mViewScaleY = 0.6f;
    mViewScaleX = 0.8f;
    return 1;
}

void Room::SetupCamera(Renderer* renderer) {
    Matrix view;
    Matrix proj;
    BuildCamera(renderer, &view, &proj);
    renderer->SetCameraTransform(&view, &proj);
    CaptureDebugCamera(*renderer);
}

void Room::CaptureDebugCamera(const Renderer& renderer) const {
    // Кабина и зеркала рисуются своими камерами, отладочному слою нужна камера мира
    if (gTheGame && gTheGame->mCurrentRoom == this) {
        const RenderView& view = renderer.GetView();
        DebugCaptureCamera(view.mViewMatrix * view.mProjection, renderer.mViewportOutX, renderer.mViewportOutY, renderer.mViewportOutHalfW, renderer.mViewportOutHalfH);
    }
}

void Room::BuildCamera(const Renderer* renderer, Matrix* outView, Matrix* outProj) {
    Matrix view = kIdentityMatrix;
    GetSpace()->GetMatrix(view);
    view = view.GetInverse();

    if (gRenderStateFlags & kRenderStereo) {
        float shift = (float)(renderer->mStereoEyeShift * 0.5);
        float tilt;
        if (renderer->mStereoEye) {
            tilt = (float)renderer->mStereoTilt;
        } else {
            tilt  = -(float)renderer->mStereoTilt;
            shift = -shift;
        }
        Matrix eye = Matrix::Translation(shift, 0.0f, 0.0f) * Matrix::RotationZ(tilt);
        view.MultiplyInPlace(eye);
    }

    const Rect wr = renderer->mSurface->GetWindowRect();
    double hRatio = 1.0;
    double vRatio = 1.0;
    if (wr.left < 0) {
        hRatio = (double)wr.right / (double)(wr.right - wr.left);
    }
    if (wr.top < 0) {
        vRatio = (double)wr.bottom / (double)(wr.bottom - wr.top);
    }
    int xNum = GetMirrorFlag() ? -2 : 2;
    float sx = (float)((double)xNum / ((double)GetViewScaleX() * hRatio));
    float sz = (float)(2.0 / (vRatio * (double)GetViewScaleY()));
    *outView = view;
    *outProj = Matrix::Scale(sx, 1.0f, sz);
}
