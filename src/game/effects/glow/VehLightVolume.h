#pragma once
#include "core/common.h"
#include "game/core/PoseInterpolation.h"
#include "math/Plane.h"
#include "math/Vector3.h"

// Вид огня машины
enum : int32 {
    kLampStop    = 0, // стоп-сигнал и габарит
    kLampHead    = 1,
    kLampReverse = 2,
};

class Vehicle;

// Световой объём луча фары: усечённая пирамида из шести плоскостей
class VehLightVolume {
public:
    // 0x59F710
    VehLightVolume() = default;

    // 0x59F7F0 - пирамида луча: вершина отнесена назад по dir, четыре боковые грани
    // повёрнуты на угол раскрытия, ближняя и дальняя - поперёк dir на mNear/mFar от pos
    void Build(Vehicle* owner, const Vector3* pos, Vector3 dir, int32 lightId, int32 kind);
    // Пространство кузова и его матрица при постройке: на отрисовке объём едет с кузовом
    const PoseInterpolation::Anchor& GetAnchor() const {
        return mAnchor;
    }
    // 0x59FEA0 - a обязана быть внутри всех граней, иначе 0 и t = 0; t - доля отрезка
    // a -> b до первого выхода (1 - b внутри)
    int32 ClipSegment(const Vector3* a, const Vector3* b, float* t) const;
    // 0x59F790 - расстояние от ближней грани, делённое на глубину объёма, в [0, 1]
    double DepthFactor(const Vector3* pos) const;

    void AddHit() {
        ++mHitCount;
    }

    // 0x59F740 - плоскость с нормалью normal через точку point
    static Plane MakePlane(const Vector3& normal, const Vector3& point);

private:
    friend class TaskVehGlowManager;

    Vehicle* mOwner {};
    PoseInterpolation::Anchor mAnchor;
    int32 mLightId {};
    Plane mPlanes[6];   // четыре стороны, ближняя, дальняя
    int32 mHitCount {}; // пылинки, попавшие в объём за кадр
    int32 mTouched {};  // объём обновлён в этом кадре
    float mNear {};
    float mFar {};
    int32 mKind {kLampStop}; // 0 стоп, 1 фара, 2 задний ход
};
