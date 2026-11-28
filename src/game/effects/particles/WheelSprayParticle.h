#pragma once
#include "game/effects/particles/WetSprayParticle.h"

class NodePool;

// Облако брызг из-под колеса по мокрой дороге: растёт от size/2 до size*2 за 0.8 с,
// вылетает со скоростью машины минус нормаль и тормозится 15 м/с^2. Цвет - оттенок воды
class WheelSprayParticle : public WetSprayParticle {
public:
    // 0x5A2830 - узел буфера пула (Preallocate)
    WheelSprayParticle() = default;
    // 0x59C680
    WheelSprayParticle(TheGame* game, const Vector3* pos, const Vector3* velocity, const Vector3* normal, float size, Material** frames, int32 frameCount);

    // 0x59C7F0
    int Render(int renderFlags, Renderer* renderer) override;
};

// 0x6F6AB4 - пул облаков брызг (создаёт InitUnManager)
extern NodePool* gWheelSprayPool;

// 0x4BAE70 - облако и капли брызг у колеса, если дождь сильнее 0.2, скорость машины
// не ниже 5 и в flags взведён бит 1; бит 0 не читается. Пул облаков исчерпан - капли всё равно пробуются
void EmitWheelSpray(Vector3 pos, Vector3 velocity, Vector3 normal, int32 flags, float size);
