#pragma once
#include "game/world/SceneView.h"
#include "graphics/CollectedView.h"
#include "graphics/rhi/Device.h"

class Renderer;

// Настройка render.debugView: вид из фар машины игрока проходом без побочных
// эффектов (CollectSceneView, DrawSceneView) в свою цель, показ в левом верхнем углу кадра.
// Проверка фундамента теней: с ним состояние игры то же, что без него
class DebugSceneView {
public:
    // В подготовке кадра, после видов кадра игры
    void Collect();
    // После видов кадра игры, до конца сцены
    void Render();
    // Поверх кадра, после 2D
    void Present();
    // До закрытия устройства
    void Shutdown();

private:
    bool CreateTarget();

    CollectedView mView;
    SceneViewDesc mDesc;
    Vector3 mLodEye;
    bool mCollected {};
    rhi::Texture mColor;
    rhi::Texture mDepth;
    rhi::RenderTarget mTarget;
    bool mDrawn {};
};

inline bool gDebugSceneViewEnabled = false;
extern DebugSceneView gDebugSceneView;
