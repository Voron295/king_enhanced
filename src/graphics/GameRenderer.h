#pragma once
#include "core/common.h"
#include "graphics/Renderer.h"

class GfxSurface;
class TheGame;

// 0x652280 - игровой рендерер (vtable).
struct GameRenderer : Renderer {
    TheGame* mFrameTimer;          // 0x51F8 - маркеры кадра (OnRenderBegin/End)

    void OnRenderBegin() override; // 0x5D9E50
    void OnRenderEnd() override;   // 0x5D9E60

    GameRenderer(GfxSurface* surface, TheGame* game);
};
