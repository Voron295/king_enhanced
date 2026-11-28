#include "Menu.h"

#include "ui/sprite/SpriteContainer.h"

// 0x5D8880
Menu::Menu(ScreenElement* src, Rect rect, int flags, Font* font1, Font* font2)
    : ScreenSprite(src, rect),
      SpriteContainerMenu("", flags, font1, rect, font2) {
    mParent      = this;
    mRect.left   = 0;
    mRect.top    = 0;
    mRect.right  = pGraphicsData->mWidth;
    mRect.bottom = pGraphicsData->mHeight;
}

// 0x5D8960
Menu::~Menu() {
    mParent = 0;
}

// 0x5D89D0. Деактивировать экран: снять биты 0/1 флагов ScreenElement и сбросить
// подсветку активного спрайта меню (колбэк с нулевыми аргументами).
void Menu::SetActive() {
    bFlags &= ~kScreenShown;
    if (gSetMenuActiveCb) {
        gSetMenuActiveCb(nullptr, nullptr);
    }
}
