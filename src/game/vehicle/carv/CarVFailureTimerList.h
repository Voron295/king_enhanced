#pragma once
#include "core/common.h"

class CarVBase;
class CarVFailureTimer;
struct ListItem;

// Голова списка таймеров отказов и обратная ссылка на машину (её кладёт ctor Car_V до первого AddTimer)
struct CarVFailureTimerList {
    ListItem* mHead {};  // link-указатель первого узла
    CarVBase* mOwner {}; // машина, которой раздаются отказы

    // 0x4EB440 - обнулить пару полей
    CarVFailureTimerList* Reset();

    // 0x4EB450 - создать таймер отказа; вызыватель - ctor Car_V (kind 0..3, период 300)
    CarVFailureTimer* AddTimer(float period, int kind);

    // 0x4EB4B0 - каждому узлу Tick(GetGameTickCount())
    void Tick();
};
