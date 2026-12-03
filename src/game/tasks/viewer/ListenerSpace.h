#pragma once
#include "game/world/Enclosure.h"

class Vehicle;

// Место вокруг слушателя - тоннель, улица, открытая дорога - по пробам вокруг машины под
// камерой; доли отражений уходят в звук
class ListenerSpace {
public:
    // Раз в кадр игры; frameDt - шаг игрового времени, с
    void Update(Vehicle* vehicle, double frameDt);
    // Игра кончилась: звук без отражений
    void Reset();

private:
    Enclosure mRaw {};
    float mTunnel       = 0.0f;
    float mOpen         = 0.0f;
    double mSinceSample = 0.0;
    bool mSampled       = false;
};

inline ListenerSpace gListenerSpace;
