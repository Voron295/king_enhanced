#pragma once
#include "game/effects/particles/NodePool.h"

class TheGame;

// Пулы частиц: NodePool с ёмкостью kCount и буфер узлов; различаются типом узла,
// длиной буфера и строкой ассерта
template <class T, uint32 kCount, int32 kAssertLine>
class ParticlePool : public NodePool {
public:
    ParticlePool()
        : NodePool(kCapacity) {}
    ~ParticlePool() override;

    // Буфер new T[kCount] и свободный список из mCapacity узлов
    void Preallocate() override;

private:
    static constexpr int32 kCapacity = 500;

    T* mNodes {};
};

// 0x5A3770 - задача TaskUnManager сессии и 17 пулов частиц
void InitUnManager(TheGame* game);
