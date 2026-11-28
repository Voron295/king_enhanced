#include "ui/hud/HudLayout.h"

#include "core/GameApp.h"
#include "ui/menu/MenuGraphics.h"

#include <cmath>

// Ширина полосы приборов и строки сообщений в пикселях их графики
static const int32 kBarWidth = 1600;

// Высота полосы приборов; панели и меню заезда начинаются под ней
static const int32 kTopBarHeight = 50;

// Высота штатного кадра по набору графики интерфейса
static const int32 kHudModeHeights[4] = {480, 600, 768, 1200};

static HudSpace FrameSpace() {
    return HudSpace {1.0f, 0, 0, gGameApp.mWidth, gGameApp.mHeight};
}

// Кадр заезда совпадает с экраном; в меню и роликах кадр свой
static bool IsNativeGameFrame() {
    int32 width  = 0;
    int32 height = 0;
    return gMenuGraphics && gMenuGraphics->HasDisplayFrameSize() && gMenuGraphics->GetGameFrameSize(width, height) &&
           width == gGameApp.mWidth && height == gGameApp.mHeight;
}

HudSpace GetSideHudSpace() {
    HudSpace space = FrameSpace();
    if (!IsNativeGameFrame()) {
        return space;
    }
    const int32 mode = gMenuGraphics->GetHudMode();
    if (mode < MenuGraphics::kVideoResSmall || mode > MenuGraphics::kVideoResHuge) {
        return space;
    }
    // Полоса приборов не масштабируется: на высоту кадра растягивается всё, что под ней
    const int32 baseHeight = kHudModeHeights[mode / MenuGraphics::kVideoResStep - 1];
    space.mScale           = static_cast<float>(gGameApp.mHeight - kTopBarHeight) / static_cast<float>(baseHeight - kTopBarHeight);
    space.mOriginY         = kTopBarHeight - static_cast<int32>(std::lround(static_cast<float>(kTopBarHeight) * space.mScale));
    space.mHeight          = baseHeight;
    space.mWidth           = static_cast<int32>(std::lround(static_cast<float>(gGameApp.mWidth) / space.mScale));
    return space;
}

HudSpace GetBottomHudSpace() {
    HudSpace space = FrameSpace();
    if (!IsNativeGameFrame() || gGameApp.mWidth <= kBarWidth) {
        return space;
    }
    space.mScale  = static_cast<float>(gGameApp.mWidth) / static_cast<float>(kBarWidth);
    space.mWidth  = kBarWidth;
    space.mHeight = static_cast<int32>(std::lround(static_cast<float>(gGameApp.mHeight) / space.mScale));
    return space;
}

HudSpace GetTopHudSpace() {
    HudSpace space = FrameSpace();
    if (!IsNativeGameFrame() || gGameApp.mWidth <= kBarWidth) {
        return space;
    }
    space.mOriginX = (gGameApp.mWidth - kBarWidth) / 2;
    space.mWidth   = kBarWidth;
    return space;
}

HudSpace GetLoadingScreenSpace(int32 imageWidth, int32 imageHeight) {
    HudSpace space = FrameSpace();
    if (!IsNativeGameFrame() || imageWidth <= 0 || imageHeight <= 0) {
        return space;
    }
    const float scaleX = static_cast<float>(gGameApp.mWidth) / static_cast<float>(imageWidth);
    const float scaleY = static_cast<float>(gGameApp.mHeight) / static_cast<float>(imageHeight);
    space.mScale       = scaleX > scaleY ? scaleX : scaleY;
    space.mWidth       = static_cast<int32>(std::lround(static_cast<float>(gGameApp.mWidth) / space.mScale));
    space.mHeight      = static_cast<int32>(std::lround(static_cast<float>(gGameApp.mHeight) / space.mScale));
    return space;
}
