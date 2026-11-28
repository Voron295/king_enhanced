#pragma once
#include "core/common.h"
#include "math/Vector3.h"

class BlockLamp;

// Пламя горящей машины: лампа "_FlameLamp" (0x90) с мерцанием цвета по рампе
// gFireLightColor*. Создаёт VehicleFire::IgniteWithFlame.
struct VehicleFlameLamp {
    BlockLamp* mLamp;        // +0x00
    float mIntensity;        // +0x04 - яркость по умолчанию
    float mFlickerTime;      // +0x08 - mTimePassed последней смены кадра рампы
    uint32 mFlickerFrame {}; // +0x0C - кадр рампы 0..31

    // 0x54A0B0 - скрытая точечная лампа "_FlameLamp" в фоновом дереве игры, затем
    // Update(pos, intensity).
    VehicleFlameLamp(const Vector3& pos, float intensity);
    // 0x54A2A0 - снять лампу из дерева блоков и удалить её.
    ~VehicleFlameLamp();

    // 0x54A280 - позиция света.
    void SetPosition(const Vector3& pos);
    // 0x54A1F0 - раз в 0.1 c следующий кадр рампы; отрицательная яркость - mIntensity.
    void Flicker(float intensity);
    // 0x54A1D0 - SetPosition + Flicker.
    void Update(const Vector3& pos, float intensity);
};
