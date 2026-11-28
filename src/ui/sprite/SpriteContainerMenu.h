#pragma once
#include "SpriteContainer.h"

class SpriteContainerMenu : public SpriteContainer {
public:
    SpriteContainerMenu(const char* name, int flags, Font* font1, Rect rect, Font* font2 = nullptr);
    ~SpriteContainerMenu() override;

    void UpdateRect() override;
    int RenderMenu(GfxSurface* data) override;
    virtual int ProcessInput(void* controllerData);
    virtual void SpriteClicked(int spriteId) {}

    // 0x5BFFE0 - нарисовать контейнер по собственному прямоугольнику; результат виртуального Draw
    int DrawContainer(GfxSurface* a2);
};
