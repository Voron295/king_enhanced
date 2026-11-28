#pragma once
#include "core/common.h"
#include "math/Matrix.h"
#include "math/Vector3.h"

#include <stddef.h>

class TaskTouch;

// Стековый сборщик контактов бокса (0x1904 байта). Заполняют его проходы по
// точкам бокса, по соседям и по sharp-узлам комнаты, разбирают ветки слота 17.
struct ContactCollector {
    // 0x587C10
    ContactCollector();

    Vector3 mPoints[64];          // +0x0000 - точка контакта (в системе комнаты)
    Vector3 mNormals[64];         // +0x0300 - нормаль контакта
    TaskTouch* mHitOwners[64] {}; // +0x0600 - уходит в ColPoint::mHitOwner
    void* mShapeParams[64] {};    // +0x0700 - уходит в ColPoint::mHitShapeParams
    float mFraction[64] {};       // доля шага до контакта (её минимизирует MovingBoxResolveContactFull)
    float mFractionFull[64] {};   // доля шага до контакта без отступа 0.01; читателя нет
    float mProjection[64] {};     // +0x0A00 - проекция на нормаль (уходит в *a3)
    int32 mCount {};              // +0x0B00 - число заполненных записей
    int32 mOwner[64] {};          // 0 = слот пуст; -1 = mMatrices[i] значима; проходы sharp-узлов кладут 1
    int32 mKindIndex[64] {};      // +0x0C04 - индекс в MovingBox::mColPointKinds
    Matrix mMatrices[64];         // +0x0D04 - матрица пространства попавшего блока, до попадания - единичная
};
