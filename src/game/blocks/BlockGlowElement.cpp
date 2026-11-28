#include "game/blocks/BlockGlowElement.h"

#include "graphics/RenderStats.h"
#include "io/GameFile.h"

#include <cmath>

// 0x5E65F0
// Формат: flags, 4 байта и int (отбрасываются), mMaterialId, число точек;
// далее на точку: x, y контура, при flags&2 - пары ring UV по кольцам
// (индекс i + 2*j, страйд 2 - как UV-слои Face)
int BlockGlowElement::ReadFromFile(FILE* f) {
    mFlags     = (uint16)ReadIntFromFile(f);
    mRingCount = (int16)(mFlags >> 8);

    char skip[4];
    fread(skip, 4, 1, f);

    ReadIntFromFile(f);
    mMaterialId = (uint16)ReadIntFromFile(f);
    mPointCount = (uint16)ReadIntFromFile(f);
    mFaceId     = (int16)gFacesCount++;

    mPointsX = new float[mPointCount];
    mPointsY = new float[mPointCount];
    if (mFlags & kGlowHasRing) {
        ++mRingCount;
        mRingU = new float[mPointCount * mRingCount];
        mRingV = new float[mPointCount * mRingCount];
    }

    for (int32 i = 0; i < mPointCount; ++i) {
        mPointsX[i] = ReadFloatFromFile(f);
        mPointsY[i] = ReadFloatFromFile(f);
        if (mFlags & kGlowHasRing) {
            for (int32 j = 0; j < mRingCount; ++j) {
                mRingU[i + 2 * j] = ReadFloatFromFile(f);
                mRingV[i + 2 * j] = ReadFloatFromFile(f);
            }
        }
    }

    return 1;
}

// 0x5E67A0 - центроид + максимальный радиус по точкам контура в мире
void BlockGlowElement::ComputeBoundingSphere(BoundSphere& io) {
    ComputeOutlineSphere(mPointsX, mPointsY, mPointCount, io);
}

void BlockGlowElement::ComputeOutlineSphere(const float* pointsX, const float* pointsY, int32 pointCount, BoundSphere& io) {
    Vector3 c {};
    for (int32 i = 0; i < pointCount; ++i) {
        c.x += pointsX[i] + io.center.x;
        c.y += io.center.y;
        c.z += pointsY[i] + io.center.z;
    }
    c.x /= pointCount;
    c.y /= pointCount;
    c.z /= pointCount;

    float maxR = 0.0f;
    for (int32 i = 0; i < pointCount; ++i) {
        Vector3 d {c.x - (pointsX[i] + io.center.x), c.y - io.center.y, c.z - (pointsY[i] + io.center.z)};
        float r = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
        if (r > maxR) {
            maxR = r;
        }
    }
    io.center = c;
    io.radius = maxR;
}

// 0x4C4990 - освобождает пять массивов элемента; mMaterialOverride не трогает
BlockGlowElement::~BlockGlowElement() {
    delete[] mRingU;
    delete[] mRingV;
    delete[] mPointsX;
    delete[] mPointsY;
    delete[] mPointOffsets;
}
