#pragma once
#include "core/common.h"

class dRoad;

// Шаг маршрута AI, элемент вектора hops в AI_Player.
struct Hop {
    // Биты mFlags
    enum : uint16 {
        kHopReversed = 0x1 // дорога проходится от конца к началу
    };

    int mNodeId;     // +0x00 - id узла (dNode::mId); ctor: -1
    dRoad* mRoad;    // +0x04 - дорога, ведущая К этому узлу (null = терминальный)
    uint16 mFlags;   // +0x08 - kHopReversed: FindClosestOnHops выбирает границу
                     //         дороги по нему и копирует его в mDirFlags позиции-результата
    uint8 mLinkCode; // +0x0A - код перехода по таблице маршрутов узла: ctor и
                     //         читатель сейва кладут 0xFF, пишет и читает трассировка
                     //         маршрута (RouteTrace)

    // 0x475800
    Hop();
    // 0x486B80
    Hop(int32 nodeId, dRoad* road);

    // 0x471AD0 - запись маршрута в потоке занимает 10 байт.
    void ReadInetData(char** data);
};
