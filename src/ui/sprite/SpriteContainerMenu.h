#pragma once
#include "SpriteContainer.h"

class SpriteContainerMenu : public SpriteContainer {
public:
    SpriteContainerMenu(const char* name, int flags, Font* font1, Rect rect, Font* font2 = nullptr);
    ~SpriteContainerMenu() override;

    void UpdateRect() override;
    int RenderMenu(GfxSurface* data) override;
    // Покадровая логика меню: идёт до RenderMenu; в кадре, где экраны не обновляются
    // (клавиша Pause), не идёт, поэтому RenderMenu рисует по сохранённому состоянию
    virtual void UpdateMenu() { UpdateState(); }
    virtual int ProcessInput(void* controllerData);
    virtual void SpriteClicked(int spriteId) {}

    // 0x5BFFE0 - нарисовать контейнер по собственному прямоугольнику; результат виртуального Draw
    int DrawContainer(GfxSurface* a2);
};
