#pragma once
#include "Menu.h"

class MainMenuElement : public Menu {
public:
    MainMenuElement(ScreenElement* src, Rect rect, int flags, Font* font1, Font* font2);

    int ProcessEvents(void* controllerData) override;
};
