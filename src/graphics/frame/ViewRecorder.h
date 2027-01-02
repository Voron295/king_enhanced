#pragma once
#include "graphics/Renderer.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/rhi/CommandList.h"
#include "graphics/scene3d/Scene3D.h"
#include "graphics/scene3d/SceneHost.h"

// Запись вида вне кадра (тени, грани куба, отладочный вид) в свой список команд: контекст
// сцены, рендерер и кольца кадра здесь свои. Готовый список вставляется в кадр целиком.
// Проходом цели владеет FrameRenderer, в списке его нет
class ViewRecorder final : public SceneHost {
public:
    // После SceneResources::Init
    bool Init(rhi::Device* device);
    void Shutdown();

    // Вид начинается с нынешнего состояния главного контекста (свет, окружение, время) и
    // модуля материалов главного рендерера; сами они не меняются
    Renderer& Begin(const OffscreenView& view);
    // Записанное вставляется в кадр
    void End();

    bool HasScene() const override { return gFrameRenderer.HasScene(); }
    bool Bind3D(const Rect* viewport) override;
    void NoteDepthDraw() override {}
    rhi::Texture UpdateSceneBackdrop() override { return {}; }
    bool FlushCanvas() override { return false; }
    bool InPrimaryView() const override { return false; }

private:
    rhi::CommandList mCommands;
    Scene3D mScene;
    Renderer mRenderer {mScene};
    OffscreenView mView;
};

extern ViewRecorder gViewRecorder;
