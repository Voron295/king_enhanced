#pragma once
#include "game/core/PoseInterpolation.h"
#include "game/effects/particles/ScaledParticle.h"

#include <stddef.h>

class NodePool;
class Vehicle;
class VehLightVolume;

// Пылинка в луче фары: дрейфует со скоростью машины и по ветру, живёт, пока объём её фары
// есть у TaskVehGlowManager. Квад обрезается гранями объёма под камерой главного вида,
// прозрачность растёт с глубиной луча; в зеркалах Render обрезает квад без записи в узел
class LightNoiseParticle : public ScaledParticle {
public:
    // 0x5A1750 - узел буфера пула (Preallocate)
    LightNoiseParticle() = default;
    // 0x5A02F0 - скорость - velocity плюс разброс до 0.1 * scatter по каждой оси
    LightNoiseParticle(Vehicle* owner, int32 lightId, const Vector3* pos, const Vector3* velocity, float scatter, float size, Material** frames, int32 frameCount);

    // 0x5A0490
    void Update() override;

    // 0x5A05D0
    int Render(int renderFlags, Renderer* renderer) override;

private:
    // Квад по граням объёма фары и счёт попадания; false - объёма нет или
    // квад вне его
    // countHit - квад засчитывается в число пылинок объёма (проход расчёта)
    bool ClipToVolume(bool countHit);
    // Точки квада, обрезанного гранями объёма, при взгляде вдоль front;
    // false - квад вне объёма
    bool ClipQuad(const VehLightVolume& volume, const Vector3& front, float* pointsX, float* pointsY) const;

    Vehicle* mOwner {}; // ключ объёма фары
    int32 mLightId {};
    Vector3 mVelocity;
    float mUvAngle {};   // случайный, [0, 2pi]
    float mUvRadiusU {}; // 0.70710677f
    float mUvRadiusV {}; // 0.70710677f
    float mSize {};      // полуразмер квада
    float mDepthFade {}; // прозрачность по глубине луча
};

// 0x6F6AD8 - пул пылинок (создаёт InitUnManager)
extern NodePool* gLightNoisePool;

// 0x4CBA30 - перестраивает объём фары и досыпает в него пылинки до числа от шума позиции
// (5..9, у фары 30..50) за вычетом попавших в объём в прошлом кадре.
// У машины игрока - только при виде снаружи
void EmitLightNoise(Vehicle* owner, const Vector3* pos, const Vector3* dir, int32 lightId, int32 kind, const PoseInterpolation::Anchor& anchor);
