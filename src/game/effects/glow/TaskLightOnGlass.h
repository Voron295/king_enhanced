#pragma once
#include "game/tasks/Task.h"

class BlockBase;
class BlockSpace;
class TheGame;

// Блик солнца или луны на лобовом стекле ("lightonglass2"): основной блик и шлейф из
// mSpriteCount спрайтов к центру экрана. Блоки ищутся по префиксу: "<p>g0"/"<p>g1" - блики,
// "<p>s0" - пространство основного блика, "<p>s1".."<p>sN" - шлейф (при флаге 0x4 только s1)
class TaskLightOnGlass : public Task {
public:
    TheGame* mTheGame;

    // Направление источника света в мире: азимут уходит в RotationZ, подъём - в RotationX
    double mSunYaw;
    double mSunPitch;
    // Яркость блика 0..1 в степени 32; читает TaskWeatherAndTime
    double mIntensity {};

    // Пространства блика: [0] - основной ("s0"), [1..mSpriteCount] - шлейф
    BlockSpace* mSunSpaces[10] {};
    int32 mSpriteCount;      // число спрайтов шлейфа
    BlockBase* mGlareBlock0; // "g0", гасится и зажигается вместе с g1
    BlockBase* mGlareBlock1; // "g1", у него же переключается список кадров в режиме kFlagThroughClouds

    // Бит 0x08 ставит вызыватель, читателя нет
    enum : int32 {
        kFlagThroughClouds = 0x04, // вместо шлейфа один блок "s1", у g1 покадрово переключается список (BlockRef)
        kFlagForceHidden   = 0x40, // спрятать оба блока и выйти
        kFlagInvertGate    = 0x80  // прятать g1, когда он в кадре
    };

    int32 mFlags;

    // 0x5A6810
    TaskLightOnGlass(TheGame* game, double sunYaw, double sunPitch, const char* prefix, int32 count, int32 flags);

    // 0x5A6A50
    void OnPreBackground() override;

    // Биты lockMask у SetAngles запрещают запись угла
    enum : uint8 {
        kLockYaw   = 0x10,
        kLockPitch = 0x20,
    };
    // 0x5A67E0
    void SetAngles(double sunYaw, double sunPitch, uint8 lockMask);

    // Блик стоит в координатах камеры главного вида: на время граней куба окружения
    // он прячется, после - возвращается прежняя видимость
    void HideForEnvFace();
    void RestoreAfterEnvFace();

private:
    bool mEnvSavedHidden0 {};
    bool mEnvSavedHidden1 {};
};
