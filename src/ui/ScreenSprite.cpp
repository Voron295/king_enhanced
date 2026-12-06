#include "ScreenSprite.h"

#include "graphics/GfxSurface.h"
#include "platform/Events.h"
#include "ui/ControllerData.h"
#include "ui/hud/HudLayout.h"
#include "ui/sprite/Sprite.h"
#include "ui/sprite/SpriteContainerMenu.h"

#include <cmath>

// Строка курсора выше любого спрайта меню
static const int16 kCursorOutsideY = -30000;

// 0x5D8A70
ScreenSprite::ScreenSprite(ScreenElement* src, Rect rect)
    : ScreenElement(src, &rect, 0) {
    bFlags |= kScreenCursor;
}

ScreenSprite::~ScreenSprite() {
    if (mParent) {
        delete mParent;
    }
}

// 0x5DA390. Если у mParent ровно один ребёнок, привязывает его к краям:
// коэффициенты scaleX/scaleY = отношение отступа к остатку (1000 - элемент
// упирается в край, 2 по умолчанию), ребёнок сдвигается в content*scale/(scale+1).
// Входной flags игнорируется
void ScreenSprite::InitGraphicsData(int width, int height, int depth, int flags) {
    double scaleX = 2.0;
    double scaleY = 2.0;

    if (mParent && mAnchorSingleChild) {
        Sprite* child = mParent->GetChildren();
        if (child && !child->mNext) { // ровно один ребёнок
            int w = GetWidth();
            if (w == child->mRect.right) {
                scaleX = 1000.0;
            } else {
                scaleX = fabs(static_cast<double>(child->mRect.left) / static_cast<double>(w - child->mRect.right));
            }
            int h = GetHeight();
            if (h == child->mRect.bottom) {
                scaleY = 1000.0;
            } else {
                scaleY = fabs(static_cast<double>(child->mRect.top) / static_cast<double>(h - child->mRect.bottom));
            }
        }
    }

    ScreenElement::InitGraphicsData(width, height, depth, 0);

    if (!mParent || !mAnchorSingleChild) {
        return;
    }
    mParent->mRect.right  = mParent->mRect.left + width;
    mParent->mRect.bottom = mParent->mRect.top + height;
    if ((mParent->GetFlags() & Sprite::kDrawTexture) != 0) {
        return;
    }

    Sprite* child = mParent->GetChildren();
    if (!child || child->mNext) {
        return;
    }

    int newLeft = static_cast<int>(
        static_cast<double>(child->mRect.left - child->mRect.right + GetWidth()) * (scaleX / (scaleX + 1.0)));
    int newTop = static_cast<int>(
        static_cast<double>(child->mRect.top - child->mRect.bottom + GetHeight()) * (scaleY / (scaleY + 1.0)));

    int32 oldLeft      = child->mRect.left;
    int32 oldRight     = child->mRect.right;
    child->mRect.left  = newLeft;
    child->mRect.right = oldRight + (newLeft - oldLeft);

    int32 oldTop        = child->mRect.top;
    int32 oldBottom     = child->mRect.bottom;
    child->mRect.top    = newTop;
    child->mRect.bottom = oldBottom + (newTop - oldTop);
}

void ScreenSprite::Update() {
    if (mParent) {
        static_cast<SpriteContainerMenu*>(mParent)->UpdateMenu();
    }
}

// 0x5D8B10. Кадр экрана - RenderMenu дерева спрайтов в собственную поверхность
void ScreenSprite::Render() {
    if (mParent) {
        const HudSpace space = GetSideHudSpace();
        const DrawTransformScope transform(space.mScale, space.mOriginX, space.mOriginY, space.mClipTop);
        mParent->RenderMenu(pGraphicsData);
    }
}

// 0x5D8B30. Если событие поглощено и вернулся id клика - зовёт SpriteClicked меню.
// mParent - подобъект SpriteContainerMenu самого меню
int ScreenSprite::ProcessEvents(void* controllerData) {
    auto* menu = static_cast<SpriteContainerMenu*>(mParent);
    // Спрайты разложены в пространстве боковых панелей: курсор переводится в него
    const HudSpace space = GetSideHudSpace();
    ControllerData event = *static_cast<ControllerData*>(controllerData);
    if ((space.mScale != 1.0f || space.mOriginX != 0 || space.mOriginY != 0) && event.id >= platform::kEvMouseFirst && event.id <= platform::kEvMButtonDblClk) {
        // Курсор приходит в координатах поверхности меню, а пространство задано в кадре
        int16 offsetX = 0;
        int16 offsetY = 0;
        pGraphicsData->ClientToParent(&offsetX, &offsetY);
        // Выше границы вывода меню не видно: курсор там мимо всех спрайтов. Захваченный
        // спрайт тянется за курсором и там
        const bool hidden = space.mClipTop > 0 && event.y - offsetY < space.mClipTop && !gCapturedSprite;
        event.x           = static_cast<int16>(static_cast<float>(event.x - offsetX - space.mOriginX) / space.mScale + offsetX);
        event.y           = hidden ? kCursorOutsideY : static_cast<int16>(static_cast<float>(event.y - offsetY - space.mOriginY) / space.mScale + offsetY);
    }
    int r = menu->ProcessInput(&event);
    if ((r & Sprite::kEventHandled) == 0) {
        return 0;
    }
    int id = r & ~Sprite::kEventHandled;
    if (id) {
        menu->SpriteClicked(id);
    }
    return 1;
}
