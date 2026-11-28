#pragma once
#include "core/common.h"

// Узел-параметр машины.
struct VehicleParamNode {
    int mTypeTag;     // 29 (0x1D) = float-параметр
    int mPassAllowed; // 0 = стоять у стоп-линии (Run применяет расстояние только при 0)
    int mCount;       // число dword в mData
    int* mData;       // буфер dword-значений (game-heap; Run читает mData[0] как float - FloatFromBits)
};

// Пара слотов узлов-параметров, член Vehicle.
class VehicleParamSlots {
public:
    VehicleParamSlots() = default;
    ~VehicleParamSlots();

    // 0x4CFD70 - заменить узел idx: старый удаляется вместе с буфером,
    // при src - глубокая копия (game-heap). idx >= 2 игнорируется.
    void Set(const VehicleParamNode* src, uint32 idx);

    VehicleParamNode* Get(uint32 idx) const { return mNodes[idx]; }

private:
    VehicleParamNode* mNodes[2] {};
};
