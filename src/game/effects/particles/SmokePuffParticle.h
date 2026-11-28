#pragma once
#include "game/effects/particles/SmokeParticle.h"

#include <stddef.h>

class NodePool;

// Клуб дыма пожара: вылетает со скоростью источника, тормозится mDrag до остановки
// (за 15 м от точки выброса - резко), сносится ветром и вращает текстуру
class SmokePuffParticle : public SmokeParticle {
public:
    Vector3 mEmitPos;
    Vector3 mVelocity;
    float mDrag {};   // замедление, м/с^2; 0 - торможение закончилось
    float mUvAngle {};
    float mUvSpin {}; // скорость вращения UV, [-2pi, 2pi]
    float mUvRadiusU {0.70710677f};
    float mUvRadiusV {0.70710677f};

    // 0x5A1DA0 - узел буфера пула (Preallocate)
    SmokePuffParticle() = default;
    // 0x59AD00 - размер от 1 до 5
    SmokePuffParticle(TheGame* game, const Vector3* pos, const Vector3* velocity, Material** frames, int32 frameCount, float lifetime);
    // 0x59AE30
    SmokePuffParticle(TheGame* game, const Vector3* pos, const Vector3* velocity, float sizeStart, float sizeEnd, Material** frames, int32 frameCount, float lifetime, float drag);

    // 0x59AF60
    void Update() override;

protected:
    void Drift(float windScale);
};

// 0x6F6AA0 - пул клубов дыма (создаёт InitUnManager)
extern NodePool* gSmokePuffPool;

// 0x4BA7C0 - дым пожара: клуб пара или дыма с вероятностью по density
// и gDamageSmokeDensity, при density > 0.7 ещё и язык пламени; последний аргумент не читается
void EmitDamageSmoke(Vector3* pos, Vector3* velocity, float density, int32 unused);

// 0x4BAA00 - дым очага огня по gFireSmokeDensity: при intensity < 0.7 пар или дым,
// иначе пламя или дым
void EmitFireSmoke(Vector3* pos, Vector3* velocity, float intensity);
// 0x4BAC40 - лёгкий дым очага огня: дым с долей smokeShare, иначе пар
void EmitFireSmokeLite(Vector3* pos, Vector3* velocity, float smokeShare);
// Шанс выброса дыма пожара в этом кадре: вероятность пропорциональна игровому времени кадра.
// Источники пожара зовутся каждый кадр, а живых спрайтов дыма и пламени столько же при любом fps
bool FireEmitChance();
// Вид клуба EmitExplosionSmoke
enum : int32 {
    kSmokePuff  = 0,
    kSmokeVapor = 1,
    kSmokeBurn  = 2,
};
// 0x4BA680 - клуб взрыва по gExplosionSmokeDensity: kind kSmoke*, иначе ничего
void EmitExplosionSmoke(const Vector3* pos, const Vector3* velocity, float sizeStart, float sizeEnd, float drag, float lifetime, int32 kind);
