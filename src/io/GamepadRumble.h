#pragma once
#include "core/common.h"

// Вибрация геймпада по тем же сигналам, из которых Viewer строит force
// feedback руля. Сигналы задаются заново каждый кадр Viewer и гаснут, если их
// не задали; Update смешивает их в два мотора и отправляет устройству.
class GamepadRumble {
public:
    // Выбрано устройство-геймпад с вибрацией
    static bool IsAvailable();

    // Увод руля от бокового проскальзывания колёс, -1..1
    void SetSlip(float force) { mSlip = force; }
    // Кочки под передними колёсами, 0..1
    void SetRoughness(float level) { mRoughness = level; }
    // Гравий и бездорожье: амплитуда вибрации offRoad, 0..0.5
    void SetOffRoad(float magnitude) { mOffRoad = magnitude; }
    // Удар: сила 0..1 на durationSec секунд
    void Impact(float force, float durationSec);
    // FFB-команды паузы и продолжения
    void SetPaused(bool paused);

    // active == 0 - force feedback сейчас выключен, моторы гаснут
    void Update(int32 active);

private:
    void Send(float low, float high);

    float mSlip         = 0.0f;
    float mRoughness    = 0.0f;
    float mOffRoad      = 0.0f;
    float mImpact       = 0.0f;
    double mImpactEndMs = 0.0;
    bool mPaused        = false;
    float mSentLow      = 0.0f;
    float mSentHigh     = 0.0f;
    double mSentAtMs    = 0.0;
};

extern GamepadRumble gGamepadRumble;
