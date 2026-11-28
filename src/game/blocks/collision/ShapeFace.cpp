#include "game/blocks/collision/ShapeFace.h"

#include "io/GameFile.h"

// 0x5E6940
// Точки грани, плоскость по первым трём, центроид (среднее) и максимальный радиус от центроида (double)
int ShapeFace::ReadFromFile(FILE* f) {
    mPointCount = (uint16)ReadIntFromFile(f);
    mPoints     = new Vector3[mPointCount];

    for (int32 i = 0; i < mPointCount; ++i) {
        ReadVectorFromFile(mPoints[i], f);
    }

    mPlane.SetFromPoints(mPoints[0], mPoints[1], mPoints[2]);

    mCentroid = {};
    for (int32 i = 0; i < mPointCount; ++i) {
        mCentroid.x += mPoints[i].x;
        mCentroid.y += mPoints[i].y;
        mCentroid.z += mPoints[i].z;
    }
    mCentroid.x /= mPointCount;
    mCentroid.y /= mPointCount;
    mCentroid.z /= mPointCount;

    mMaxRadius = 0.0;
    for (int32 i = 0; i < mPointCount; ++i) {
        // Разности округляются до float, длина - Vector3::Length: mMaxRadius читает broadphase-отсев TestFacePlane
        Vector3 d;
        d.x        = mCentroid.x - mPoints[i].x;
        d.y        = mCentroid.y - mPoints[i].y;
        d.z        = mCentroid.z - mPoints[i].z;
        double len = d.Length();
        if (len > mMaxRadius) {
            mMaxRadius = len;
        }
    }
    return 1;
}

// 0x5F4AB0 - освобождает единственный массив грани
ShapeFace::~ShapeFace() {
    delete[] mPoints;
}
