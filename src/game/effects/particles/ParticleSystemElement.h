#pragma once
#include "core/DoubleLinkedNode.h"
#include "graphics/scene3d/MaterialDesc.h"
#include "math/Matrix.h"

// Контекст отрисовки системы частиц: живёт внутри TaskParticleSystem,
// матрицу не читает никто, материал задача описывает перед отрисовкой.
class Scene3D;

struct ParticleRenderContext {
    Matrix mMatrix;
    scene3d::MaterialDesc mMaterial;
    Scene3D* mScene {};
};

// База элементов системы частиц: узел списка и остаток жизни;
// элемент с mLife <= 0 (и NaN) снимает владелец
class ParticleSystemElement : public DoubleLinkedNode {
public:
    explicit ParticleSystemElement(double life)
        : mLife(life) {}

    virtual void Update(double dt)                  = 0;
    virtual void Render(ParticleRenderContext* ctx) = 0;

    double GetLife() const { return mLife; }

protected:
    double mLife;
};

// 0x67FA60 - яркость частиц; каждый кадр пишет TaskTvCameraMonitor::OnService
inline double gParticleBrightness = 1.0;
