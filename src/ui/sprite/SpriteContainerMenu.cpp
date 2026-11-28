#include "SpriteContainerMenu.h"

#include "platform/Events.h"
#include "ui/ControllerData.h"

// 0x67F3DC / 0x67F3E0 - координаты курсора меню (здесь только пишутся)
static int gMenuMouseX = 160;
static int gMenuMouseY = 100;

// 0x702F48 - контейнер с залипшим меню-капчуром; в non-null не ставится, ветка ниже не исполняется
static SpriteContainer* gPendingCaptureRelease = nullptr;

// 0x5BFD20 - сбросить залипший меню-капчур: активный, захват контейнера и глобал
static void ReleasePendingMenuCapture(SpriteContainer* c) {
    c->ResetSelection();
    gPendingCaptureRelease = nullptr;
}

SpriteContainerMenu::~SpriteContainerMenu() {
}

SpriteContainerMenu::SpriteContainerMenu(const char* name, int flags, Font* font1, Rect rect, Font* font2)
    : SpriteContainer(name, flags) {
    gMenuFont = font1;
    mFont1    = font1;
    if (!font2) {
        font2 = font1;
    }
    gMenuFont2 = font2;
    mFont2     = font2;
    mRect      = rect;
}

// 0x5BDC10
void SpriteContainerMenu::UpdateRect() {
    RecalcBoundsFromContent();
}

// 0x50FEB0 - базовая отрисовка меню: только сам контейнер
int SpriteContainerMenu::RenderMenu(GfxSurface* data) {
    return DrawContainer(data);
}

// 0x5BFE20 - диспетчер оконных сообщений меню: клавиатура -> KeyPressed, движение мыши -> HitTest
// (и сброс hover), кнопки мыши -> ProcessEvent (напрямую или захватившему спрайту)
int SpriteContainerMenu::ProcessInput(void* controllerData) {
    auto* a2   = static_cast<ControllerData*>(controllerData);
    int result = 0;
    int id     = a2->id;

    if (id > platform::kEvMouseMove) {
        switch (id) {
            case platform::kEvLButtonDown:
            case platform::kEvLButtonUp:
            case platform::kEvRButtonDown:
            case platform::kEvRButtonUp: {
                int lx      = a2->x - mRect.left;
                int ly      = a2->y - mRect.top;
                gMenuMouseX = lx;
                gMenuMouseY = ly;
                gCursorX    = lx;
                gCursorY    = ly;
                if (gCapturedSprite) {
                    result = gCapturedSprite->ProcessEvent(id, lx - gCaptureOffsetX, ly - gCaptureOffsetY);
                    if ((result & kEventHandled) && gPendingCaptureRelease) {
                        int code = result & ~kEventHandled;
                        if (code > 0 && code <= 2) {
                            ReleasePendingMenuCapture(gPendingCaptureRelease);
                        }
                    }
                } else {
                    result = ProcessEvent(id, lx, ly);
                }
                break;
            }
            default: // в т.ч. kEvLButtonDblClk
                return result;
        }
    } else if (id == platform::kEvMouseMove) {
        int lx      = a2->x - mRect.left;
        int ly      = a2->y - mRect.top;
        gMenuMouseX = lx;
        gCursorX    = lx;
        gMenuMouseY = ly;
        gCursorY    = ly;
        int hit;
        if (gCapturedSprite) {
            hit = gCapturedSprite->HitTest(lx - gCaptureOffsetX, ly - gCaptureOffsetY);
        } else {
            hit = HitTest(lx, ly);
        }
        if (!hit && gSetMenuActiveCb) {
            gSetMenuActiveCb(nullptr, nullptr);
            gMenuHoverSprite = nullptr;
            return 0;
        }
    } else {
        if (id == platform::kEvKeyDown) {
            result = KeyPressed(a2->keyPressed, 0);
            if (result == platform::kKeyEscape) {
                return kEventHandled | 0x1B;
            }
        } else if (id == platform::kEvChar) {
            int ch = a2->keyPressed;
            if (ch == 0x1B) {
                return 0;
            }
            if (ch >= 0x20) {
                return KeyPressed(ch, 1);
            }
            result = ch;
        }
    }
    return result;
}

int SpriteContainerMenu::DrawContainer(GfxSurface* a2) {
    return Draw(a2, mRect.left, mRect.top, true);
}
