#pragma once
#include "platform/Joystick.h"

// Курки DualSense: упор на газе, за которым газ не ограничен сцеплением колёс, и тугой тормоз, дрожащий при
// срабатывании ABS. Работают, пока игрок за рулём: без Drive курки освобождаются сами
class AdaptiveTriggers {
public:
    // Каждый кадр, пока машиной управляет игрок. absActive - ABS сейчас держит колёса
    void Drive(bool absActive);
    // Каждый кадр после опроса устройства
    void Update();
    // Газ стоит на курке с упором
    bool HasGasWall() const;
    // Доля хода педали, с которой газ не ограничен
    float GasFreeTravel() const;

private:
    double mDriveEndMs = 0.0;
    double mAbsEndMs   = 0.0;
};

extern AdaptiveTriggers gAdaptiveTriggers;
