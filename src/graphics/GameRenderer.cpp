#include "GameRenderer.h"

#include "core/GameClock.h"
#include "game/core/TheGame.h"

int GameRenderer::NotifyEvent(intptr_t event) {
    // 0x5D9DC0 - событие в кольцевую очередь рендера
    mTheGame->PushEvent(event);
    return 0;
}

void GameRenderer::OnRenderBegin() {
    // 0x5D9E50 - снимок времени начала кадра. Таймер игры, а не GetTickCount: mRenderTime
    // вычитается из dt кадра в BeginFrame и должен быть в том же таймбейсе
    mFrameTimer->mRenderTimeStart = GameTimeMs() * 0.001;
}

void GameRenderer::OnRenderEnd() {
    // 0x5D9E60 - += длительность кадра в накопитель
    mFrameTimer->mRenderTime = GameTimeMs() * 0.001 - mFrameTimer->mRenderTimeStart + mFrameTimer->mRenderTime;
}

GameRenderer::GameRenderer(GfxSurface* surface, TheGame* game)
    : Renderer(surface) {
    mTheGame    = game;
    mFrameTimer = game;
}
