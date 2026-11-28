#include "game/blocks/collision/ShapeParams.h"

#include "io/GameFile.h"

// 0x5F9240 - флаги, параметр, счетчик и blob из mValueCount int-значений;
// возвращает mValueCount
int ShapeParams::ReadFromFile(FILE* f) {
    mFlags      = ReadIntFromFile(f);
    mParam      = ReadIntFromFile(f);
    mValueCount = ReadIntFromFile(f);
    if (mValueCount) {
        mValues = new int32[mValueCount];
        fread(mValues, mValueCount, 4, f);
    }
    return mValueCount;
}
