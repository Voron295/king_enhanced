#pragma once
#include "game/effects/particles/ScaledParticle.h"

class NodePool;

// Лист на ветру: летит с торможением до остановки, порхает по спирали вокруг оси
// (скорость x up), не опускается ниже точки выброса + 0.25, крутит текстуру; цвет - серый по яркости дня
class WindLeafParticle : public ScaledParticle {
public:
    // 0x5A30A0 - узел буфера пула (Preallocate)
    WindLeafParticle() = default;
    // 0x59E280 - квад size x size, жизнь 4 с
    WindLeafParticle(TheGame* game, const Vector3* pos, const Vector3* velocity, float size, Material** frames, int32 frameCount);

    // 0x59E420 - ScaledParticle::Update не зовёт: квад не меняет размер
    void Update() override;

    // 0x59E880
    int Render(int renderFlags, Renderer* renderer) override;

    void SetFlutterSpin(float spin) {
        mFlutterSpin = spin;
    }

private:
    Vector3 mEmitPos;
    Vector3 mVelocity;
    float mUvSpin {}; // скорость вращения UV, [pi, 2pi]
    float mUvAngle {};
    float mUvRadiusU {0.70710677f};
    float mUvRadiusV {0.70710677f};
    float mDrag {3.0f};    // торможение, м/с^2; 0 - остановлен
    float mFlutterSpin {}; // угловая скорость спирали, пишет эмиттер
    float mFlutterPhase {};
};

// 0x6F6AC4 - пул листьев (создаёт InitUnManager)
extern NodePool* gWindLeafPool;

// 0x4BBB60 - ветровой мусор: count раз разлёт по четверти плоскости поперёк normal
// со скоростью speed плюс velocity. dry != 0 - листья (если leaves) и с шансом 1/4 пыль,
// dry == 0 - с шансом 1/4 мокрый мусор (только при leaves). Пул исчерпан - выход из всего цикла
void EmitWindDebris(const Vector3* pos, const Vector3* normal, const Vector3* velocity, float speed, uint32 count, float size, float flutterSpin, int32 leaves, int32 dry);

// Канал серого по яркости дня
uint8 DaylightGrayChannel();
