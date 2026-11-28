#include "game/core/ScreenElement.h"

#include "core/GameApp.h"
#include "game/world/NamedResourceStorage.h"

Rect ScreenElement::DefaultPos = {}; // 0x720958

// 0x5D8540
Rect ScreenElement::GetWinRect() {
    return pGraphicsData->GetWindowRect();
}

// 0x5D8670
ScreenElement::~ScreenElement() {
    if (pGraphicsData) {
        delete pGraphicsData;
    }
    delete cursor2;
}

// 0x5D85C0
ScreenElement::ScreenElement(uint16 width, uint16 height, uint16 depth, int flags) {
    pGraphicsData = new GfxSurface(width, height, depth, flags);
}

// 0x5D8690
ScreenElement::ScreenElement(ScreenElement* src, Rect* clipRect, int flags) {
    Rect a3 = *clipRect;
    if (clipRect->left || clipRect->right || clipRect->top) {
        pGraphicsData = new GfxSurface(src->pGraphicsData, &a3, flags & GfxSurface::kZBuffer);
    } else {
        GfxSurface* gd = src->pGraphicsData;
        a3             = {0, 0, gd->mWidth, gd->mHeight};
        pGraphicsData  = new GfxSurface(src->pGraphicsData, &a3, flags & GfxSurface::kZBuffer);
        bFlags |= kScreenFillParent;
    }
}

// 0x4DDD60
int ScreenElement::GetWidth() {
    return pGraphicsData->mWidth;
}

// 0x4DDD70
int ScreenElement::GetHeight() {
    return pGraphicsData->mHeight;
}

// 0x4DDD80
int ScreenElement::GetDepth() {
    return pGraphicsData->mBytesPerPixel;
}

// 0x4DDD90
void ScreenElement::SetActive() {
    bFlags &= ~kScreenShown;
}

// 0x5D8560
void ScreenElement::Preload() {
    bFlags |= kScreenShown;
    GameApp* const app        = &gGameApp;
    ScreenElement* const prev = app->mInputScreen;
    app->SetInputScreen(this);
}

// 0x5DA100. Корневой экран пересоздаёт свою поверхность, остальные - подокно корневой, прижатое к его краям
// по флагам kScreenPin*/kScreenStretch*
void ScreenElement::InitGraphicsData(int width, int height, int depth, int flags) {
    ScreenElement* const root = gGameApp.mRootScreen;
    if (root == this) {
        delete pGraphicsData;
        pGraphicsData = new GfxSurface(static_cast<uint16>(width), static_cast<uint16>(height), static_cast<uint16>(depth), flags);
        pGraphicsData->ClearDevice(SurfaceColor::Index(0));
        return;
    }

    Rect rect = pGraphicsData->mClipRect;
    if (bFlags & kScreenPinLeft) {
        if (bFlags & kScreenStretchWidth) {
            rect.left  = 0;
            rect.right = root->pGraphicsData->mWidth;
        } else {
            rect.right -= rect.left;
            rect.left = 0;
        }
    } else if (rect.left >= root->GetWidth()) {
        const int32 w = rect.right - rect.left;
        rect.right    = root->GetWidth();
        rect.left     = rect.right - w;
        if (rect.left < 0) {
            rect.left = 0;
        }
    }

    if (bFlags & kScreenPinTop) {
        if (bFlags & kScreenStretchHeight) {
            rect.top    = 0;
            rect.bottom = root->pGraphicsData->mHeight;
        } else {
            rect.bottom -= rect.top;
            rect.top = 0;
        }
    } else if (rect.top >= root->GetHeight()) {
        const int32 h = rect.bottom - rect.top;
        rect.bottom   = root->GetHeight();
        rect.top      = rect.bottom - h;
        if (rect.top < 0) {
            rect.top = 0;
        }
    }

    delete pGraphicsData;
    pGraphicsData = new GfxSurface(root->pGraphicsData, &rect, flags & GfxSurface::kZBuffer);
}

// 0x5DA2E0
void ScreenElement::InitGraphicsRect(Rect rect) {
    ScreenElement* const root = gGameApp.mRootScreen;
    if (root == this) {
        return;
    }
    // Флаги читаются до проверки на nullptr
    const int32 surfaceFlags = pGraphicsData->mFlags;
    delete pGraphicsData;
    pGraphicsData = new GfxSurface(root->pGraphicsData, &rect, surfaceFlags & GfxSurface::kZBuffer);
    SetupViewport();
}

void ScreenElement::ProcessRender() {
}

int ScreenElement::ProcessEvents(void* controllerData) {
    return 0;
}

// 0x4DDDA0
int ScreenElement::Draw(void* controllerData) {
    return ProcessEvents(controllerData);
}

// 0x50FEC0
int ScreenElement::SetupViewport() {
    pGraphicsData->SetupViewport();
    return 0;
}

// 0x5D8580
void ScreenElement::ClearDevice(int mode) {
    if (mode >= 0 && (bFlags & kScreenPresent)) {
        pGraphicsData->ClearDevice(SurfaceColor::Index(static_cast<uint8>(mode)));
    }
}

// 0x5D8840
void ScreenElement::SwapBuffers() {
    if (bFlags & kScreenPresent) {
        pGraphicsData->SetupViewport();
        pGraphicsData->Flip();
    }
}
