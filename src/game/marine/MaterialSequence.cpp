#include "game/marine/MaterialSequence.h"

// 0x6056E0. count не проверяется на вместимость mMaterials: больший count переполняет массив
MaterialSequence::MaterialSequence(uint32 count, Material* const* materials) {
    for (uint32 i = 0; i < count; ++i) {
        mMaterials[i] = materials[i];
    }
    mCount = count;
}

// 0x605720. Кадр = ((time - mBaseTime) / mStep) % mCount; разность времени
// беззнаковая, в деление идут младшие 32 бита усечённого частного
uint32 MaterialSequence::Update(int32 time) {
    if (!mCount) {
        mCurrentFrame = 0;
        return 0;
    }
    const double frames = static_cast<double>(static_cast<uint32>(time - mBaseTime)) / static_cast<double>(mStep);
    const uint32 f      = static_cast<uint32>(static_cast<int64>(frames));
    mCurrentFrame       = f % mCount;
    return f / mCount;
}

// 0x605780
Material* MaterialSequence::GetMaterial() const {
    return mMaterials[mCurrentFrame];
}
