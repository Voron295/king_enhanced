#include "RendererBase.h"

// 0x651718 - пустые виртуальные методы базы
void RendererBase::SetupFromGameModule(GameModule* module) {
    // 0x5DD230 - пусто
}

// 0x5ACCD0
RendererBase::RendererBase(GfxSurface* surface)
    : mSurface(surface) {}
