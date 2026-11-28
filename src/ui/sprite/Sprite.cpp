#include "Sprite.h"

#include "game/world/NamedResourceStorage.h"
#include "graphics/GfxSurface.h"
#include "graphics/Mask.h"
#include "graphics/Texture.h"
#include "ui/Font.h"
#include "ui/sprite/SpriteControls.h"
#include "ui/sprite/SpriteText.h"
#include "ui/sprite/SpriteTextBtn.h"

#include <cstdio>

Font* gMenuFont  = nullptr;               // 0x702F60
Font* gMenuFont2 = nullptr;               // 0x702F64

SpriteData Sprite::gDefaultStateDataTmp;  // 0x6CE3B0
SpriteData Sprite::gDefaultStateDataTmp2; // 0x6CE428
SpriteData Sprite::gDefaultStateDataTmp3; // 0x6CE3D8
SpriteData Sprite::gDefaultStateDataTmp4; // 0x6CE400
SpriteData Sprite::gDefaultStateDataTmp5; // 0x6CE450
SpriteData Sprite::gDefaultStateDataTmp6; // 0x6CEB58
SpriteData Sprite::gDefaultStateDataTmp7; // 0x6CE9A8

Sprite* gCapturedSprite = nullptr;        // 0x702F44
int gCaptureOffsetX     = 0;              // 0x702F4C
int gCaptureOffsetY     = 0;              // 0x702F50

int gCursorX = 0;                         // 0x702F54
int gCursorY = 0;                         // 0x702F58

// 0x5BD4F0
void SetCapturedSprite(Sprite* sprite, int x, int y) {
    gCapturedSprite = sprite;
    gCaptureOffsetX = gCursorX - x;
    gCaptureOffsetY = gCursorY - y;
}

// 0x5BD520
void ClearCapturedSprite() {
    gCapturedSprite = nullptr;
}

Sprite::Sprite(const char* text, int flags) {
    mFont1 = gMenuFont;
    mFont2 = gMenuFont2;

    int height = 0;
    int width  = 0;
    if (mFont1) {
        height = mFont1->mDefaultCharHeight;
        width  = mFont1->GetProportionalTextLen(text);
    }

    mRect.right  = width + 6;
    mRect.bottom = height + 4;
    mRect.top    = 0;
    mRect.left   = 0;

    mFlags = flags;
    mText  = new char[strlen(text) + 1];
    strcpy(mText, text);
}

Sprite::~Sprite() {
    delete[] mText;
}

// В базовом Sprite пустая
void Sprite::UpdateRect() {
}

// 0x5BD9B0
int Sprite::AreCoordsOn(int x, int y) {
    if (x < mRect.left || x > mRect.right) {
        return 0;
    }
    if (y < mRect.top) {
        return 0;
    }
    return y <= mRect.bottom;
}

// 0x5BD6A0 - заливка или картинка - первый подходящий бит по цепочке kDrawFill, kDrawTexture,
// kDrawMask, kDrawFillTranslucent; рамка - kDrawFrame, иначе kDrawFrameTranslucent. Полупрозрачные
// ветки ставят blend-режим и mOpacity и возвращают прежний режим; mOpacity не восстанавливается
void DrawSpriteState(GfxSurface* surface, Rect* rect, int flags, SpriteData state) {
    const Rect fill                = {rect->left, rect->top, rect->right + 1, rect->bottom + 1};
    const SurfaceColor fillColor   = SurfaceColor::Index(static_cast<uint8>(state.mFillColor));
    const SurfaceColor leftTop     = SurfaceColor::Index(static_cast<uint8>(state.mBorderColorLeftTop));
    const SurfaceColor rightBottom = SurfaceColor::Index(static_cast<uint8>(state.mBorderColorRightBottom));
    if (flags & Sprite::kDrawFill) {
        DrawFillRect(surface, fill, fillColor);
    } else if (flags & Sprite::kDrawTexture) {
        DrawTexture2(surface, rect->left + state.mOffsetX, rect->top + state.mOffsetY, state.mTexture);
    } else if (flags & Sprite::kDrawMask) {
        DrawMask2(surface, rect->left + state.mOffsetX, rect->top + state.mOffsetY, state.mMask, 0);
    } else if (flags & Sprite::kDrawFillTranslucent) {
        const int previous = surface->SetBlendMode(GfxSurface::kBlendTranslucent);
        surface->mOpacity  = state.mOpacity;
        DrawFillRect(surface, fill, fillColor);
        surface->SetBlendMode(previous);
    }

    if (flags & Sprite::kDrawFrame) {
        DrawVLine(surface, rect->left, rect->top, rect->bottom, leftTop);
        DrawHLine(surface, rect->bottom, rect->left, rect->right, rightBottom);
        DrawVLine(surface, rect->right, rect->bottom, rect->top, rightBottom);
        DrawHLine(surface, rect->top, rect->right, rect->left, leftTop);
    } else if (flags & Sprite::kDrawFrameTranslucent) {
        const int previous = surface->SetBlendMode(GfxSurface::kBlendTranslucent);
        surface->mOpacity  = state.mOpacity;
        DrawVLine(surface, rect->left, rect->top, rect->bottom, leftTop);
        DrawHLine(surface, rect->bottom, rect->left, rect->right, rightBottom);
        DrawVLine(surface, rect->right, rect->bottom, rect->top, rightBottom);
        DrawHLine(surface, rect->top, rect->right, rect->left, leftTop);
        surface->SetBlendMode(previous);
    }
}

// 0x5BD8D0 - приоритет записи: disabled -> "нажат мышью" (если у StateUnknown есть текстура
// или маска) -> mStateFlags & kStateIndexMask (без ignoreDisabled только kStateActive)
int Sprite::Draw(GfxSurface* a2, int x, int y, bool ignoreDisabled) {
    Rect rect;
    rect.left   = mRect.left + x;
    rect.top    = mRect.top + y;
    rect.right  = mRect.right + x;
    rect.bottom = mRect.bottom + y;

    const SpriteData* state;
    if (mIsDisabled) {
        state = &mSpriteData[StateDisabled];
    } else if ((mStateFlags & kStateMouseDown) != 0 && (mSpriteData[StateUnknown].mMask || mSpriteData[StateUnknown].mTexture)) {
        state = &mSpriteData[StateUnknown];
    } else {
        state = &mSpriteData[ignoreDisabled ? (mStateFlags & kStateIndexMask) : (mStateFlags & kStateActive)];
    }
    DrawSpriteState(a2, &rect, mFlags, *state);
    return 0;
}

// 0x50E470 - круглая кнопка из масок texture_p/_a/_ap/_f.msk в позиции (x, y)
Sprite* Sprite::CreateRoundButton(const char* texture, int id, int x, int y) {
    char name[32];
    SpriteData hover;
    SpriteData normal;
    SpriteData pressed;
    SpriteData active;
    SpriteData disabled;

    sprintf(name, "%s_a.msk", texture);
    hover       = gDefaultStateDataTmp3;
    hover.mMask = NamedResourceStorage::GetByName<Mask>(name);

    sprintf(name, "%s_p.msk", texture);
    normal       = gDefaultStateDataTmp2;
    normal.mMask = NamedResourceStorage::GetByName<Mask>(name);

    sprintf(name, "%s_ap.msk", texture);
    pressed       = gDefaultStateDataTmp7;
    pressed.mMask = NamedResourceStorage::GetByName<Mask>(name);

    sprintf(name, "%s_ap.msk", texture);
    active       = gDefaultStateDataTmp6;
    active.mMask = NamedResourceStorage::GetByName<Mask>(name);

    SpriteText* btn                = new SpriteText("", kDrawMask, id);
    btn->mSpriteData[StateDefault] = normal;
    btn->mSpriteData[StateHover]   = hover;
    btn->mSpriteData[StateActive]  = active;
    btn->mSpriteData[StatePressed] = pressed;

    sprintf(name, "%s_f.msk", texture);
    disabled                        = gDefaultStateDataTmp6;
    disabled.mMask                  = NamedResourceStorage::GetByName<Mask>(name);
    btn->mSpriteData[StateDisabled] = disabled;

    btn->UpdateRect();

    int32 top         = btn->mRect.top;
    int32 right       = x - btn->mRect.left + btn->mRect.right;
    int32 bottom      = btn->mRect.bottom;
    btn->mRect.left   = x;
    btn->mRect.right  = right;
    btn->mRect.top    = y;
    btn->mRect.bottom = y - top + bottom;
    return btn;
}

// 0x50E170 - базовая текстурная кнопка из texture_a/_p/_ap/_f.txr (без позиции)
static Sprite* CreateSpriteBtn(const char* texture, int id) {
    char name[32];
    SpriteData hover;
    SpriteData normal;
    SpriteData pressed;
    SpriteData active;
    SpriteData disabled;

    sprintf(name, "%s_a.txr", texture);
    hover          = Sprite::gDefaultStateDataTmp3;
    hover.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    sprintf(name, "%s_p.txr", texture);
    normal          = Sprite::gDefaultStateDataTmp2;
    normal.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    sprintf(name, "%s_ap.txr", texture);
    pressed          = Sprite::gDefaultStateDataTmp7;
    pressed.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    sprintf(name, "%s_ap.txr", texture);
    active          = Sprite::gDefaultStateDataTmp6;
    active.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    SpriteText* btn                        = new SpriteText("", Sprite::kDrawTexture, id);
    btn->mSpriteData[Sprite::StateDefault] = normal;
    btn->mSpriteData[Sprite::StateHover]   = hover;
    btn->mSpriteData[Sprite::StateActive]  = active;
    btn->mSpriteData[Sprite::StatePressed] = pressed;

    sprintf(name, "%s_f.txr", texture);
    disabled                                = Sprite::gDefaultStateDataTmp6;
    disabled.mTexture                       = NamedResourceStorage::GetByName<Texture>(name);
    btn->mSpriteData[Sprite::StateDisabled] = disabled;

    btn->UpdateRect();
    return btn;
}

// 0x50EED0 - текстурная кнопка CreateSpriteBtn, сдвинутая в позицию (x, y)
Sprite* Sprite::CreateButtonAtPos(const char* texture, int id, int x, int y) {
    Sprite* result = CreateSpriteBtn(texture, id);

    int32 left         = result->mRect.left;
    result->mRect.left = x;
    result->mRect.right += x - left;

    int32 deltaY         = y - result->mRect.top;
    int32 bottom         = result->mRect.bottom;
    result->mRect.top    = y;
    result->mRect.bottom = deltaY + bottom;
    return result;
}

// 0x50E7A0 - малая текстурная радио-кнопка (SpriteTextBtn) из texture_a/_p/_ap/_pp/_f/_ph.txr
// в позиции (x, y); isActive взводит kStateActive
Sprite* Sprite::CreateSmallButton(const char* texture, int id, int x, int y, bool isActive) {
    char name[32];
    SpriteData hover;
    SpriteData normal;
    SpriteData pressed;
    SpriteData active;
    SpriteData disabled;
    SpriteData hint;

    sprintf(name, "%s_a.txr", texture);
    hover          = gDefaultStateDataTmp3;
    hover.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    sprintf(name, "%s_p.txr", texture);
    normal          = gDefaultStateDataTmp2;
    normal.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    sprintf(name, "%s_ap.txr", texture);
    pressed          = gDefaultStateDataTmp7;
    pressed.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    sprintf(name, "%s_pp.txr", texture);
    active          = gDefaultStateDataTmp6;
    active.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    SpriteText* btn                = new SpriteTextBtn("", kDrawTexture, id);
    btn->mSpriteData[StateDefault] = normal;
    btn->mSpriteData[StateHover]   = hover;
    btn->mSpriteData[StateActive]  = active;
    btn->mSpriteData[StatePressed] = pressed;

    sprintf(name, "%s_f.txr", texture);
    disabled                        = gDefaultStateDataTmp6;
    disabled.mTexture               = NamedResourceStorage::GetByName<Texture>(name);
    btn->mSpriteData[StateDisabled] = disabled;

    sprintf(name, "%s_ph.txr", texture);
    hint                           = gDefaultStateDataTmp6;
    hint.mTexture                  = NamedResourceStorage::GetByName<Texture>(name);
    btn->mSpriteData[StateUnknown] = hint;

    btn->UpdateRect();

    int32 top         = btn->mRect.top;
    int32 right       = x - btn->mRect.left + btn->mRect.right;
    int32 bottom      = btn->mRect.bottom;
    btn->mRect.left   = x;
    btn->mRect.right  = right;
    btn->mRect.top    = y;
    btn->mRect.bottom = y - top + bottom;

    if (isActive) {
        btn->mStateFlags |= kStateActive;
    }
    return btn;
}

// 0x517CC0 - строка-метка настроек (SpriteControls, некликабельна); все 4 состояния используют
// общий шаблон gDefaultStateDataTmp5
Sprite* Sprite::CreateControls(const char* text) {
    SpriteControls* ctrl            = new SpriteControls(text, kNotFocusable);
    ctrl->mSpriteData[StateDefault] = gDefaultStateDataTmp5;
    ctrl->mSpriteData[StateHover]   = gDefaultStateDataTmp5;
    ctrl->mSpriteData[StateActive]  = gDefaultStateDataTmp5;
    ctrl->mSpriteData[StatePressed] = gDefaultStateDataTmp5;
    return ctrl;
}
