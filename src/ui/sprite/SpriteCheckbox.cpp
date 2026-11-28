#include "SpriteCheckbox.h"

#include "game/world/NamedResourceStorage.h"
#include "platform/Events.h"

#include <cstdio>

// 0x5BFCC0
int SpriteCheckbox::ProcessEvent(int eventId, int x, int y) {
    if (eventId == platform::kEvLButtonDown) {
        if (mIsDisabled) {
            return platform::kEvLButtonDown;
        }
        mStateFlags ^= kStateActive | kStateMouseDown;
        int id = mSpriteId + ((~mStateFlags >> 1) & 1);
        return id | kEventHandled;
    }

    if (eventId == platform::kEvLButtonUp) {
        mStateFlags &= ~kStateMouseDown;
        return kEventHandled;
    }

    return eventId;
}

// 0x5BFC80
int SpriteCheckbox::KeyPressed(int keyId, int flags) {
    if (!flags && (keyId == platform::kKeyReturn || keyId == platform::kKeySpace) && !mIsDisabled) {
        mStateFlags ^= kStateActive;
        int id = mSpriteId + ((~mStateFlags >> 1) & 1);
        return id | kEventHandled;
    }

    return keyId;
}

// 0x50EB80
SpriteCheckbox* SpriteCheckbox::Create(const char* texture, int id, int x, int y, bool checked) {
    char name[32];
    SpriteData normal;
    SpriteData hover;
    SpriteData active;
    SpriteData pressed;
    SpriteData hint;

    sprintf(name, "%s_a.txr", texture);
    hover          = Sprite::gDefaultStateDataTmp3;
    hover.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    sprintf(name, "%s_p.txr", texture);
    normal          = Sprite::gDefaultStateDataTmp2;
    normal.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    sprintf(name, "%s_ap.txr", texture);
    pressed          = Sprite::gDefaultStateDataTmp7;
    pressed.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    sprintf(name, "%s_pp.txr", texture);
    active          = Sprite::gDefaultStateDataTmp6;
    active.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    SpriteCheckbox* checkbox = new SpriteCheckbox("", kDrawTexture, id);

    checkbox->mSpriteData[StateDefault] = normal;
    checkbox->mSpriteData[StateHover]   = hover;
    checkbox->mSpriteData[StateActive]  = active;
    checkbox->mSpriteData[StatePressed] = pressed;

    sprintf(name, "%s_ph.txr", texture);
    hint          = Sprite::gDefaultStateDataTmp6;
    hint.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    checkbox->mSpriteData[StateUnknown] = hint;

    checkbox->UpdateRect();

    checkbox->mRect.right += x - checkbox->mRect.left;
    checkbox->mRect.bottom += y - checkbox->mRect.top;
    checkbox->mRect.left = x;
    checkbox->mRect.top  = y;

    if (checked) {
        checkbox->mStateFlags |= kStateActive;
    }
    return checkbox;
}
