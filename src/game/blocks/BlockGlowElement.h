#pragma once
#include "core/common.h"
#include "math/BoundSphere.h"

#include <cstdio>

class Material;

// Элемент свечения - 2D-контур, разворачиваемый в billboard к камере (TRIANGLEFAN с текстурой)
struct BlockGlowElement {
    // Бит 1 (&2) - есть ring-данные (UV-кольца); бит 8 (&0x100) - billboard
    // полностью ориентируется (up пересобирается из right x normal в рендере)
    enum : uint16 {
        kGlowHasRing    = 0x2,  // UV-кольца
        kGlowFullFacing = 0x100 // билборд полностью развёрнут к камере
    };
    uint16 mFlags {};
    // Уникальный id при загрузке (= gFacesCount++)
    int16 mFaceId {};
    // Число точек 2D-контура
    uint16 mPointCount {};
    // HIBYTE(mFlags), при kGlowHasRing увеличивается на 1
    int16 mRingCount {};
    // UV-кольца (только при kGlowHasRing), по mPointCount*mRingCount float;
    // рендер читает только первое кольцо ([i])
    float* mRingU {};
    float* mRingV {};
    // Координаты точек контура: X - вдоль оси right билборда, Y - вдоль up
    float* mPointsX {};
    float* mPointsY {};
    // Смещение точки вдоль нормали билборда (per-point); у файловых glow 0,
    // заполняют рантайм-создатели ("GlowNode"/"motionTexture")
    float* mPointOffsets {};
    // Индекс материала в стеке модуля (когда mMaterialOverride == 0)
    uint16 mMaterialId {};
    // Прямое переопределение материала (рантайм-создатели)
    Material* mMaterialOverride {};

    BlockGlowElement()                                   = default;
    BlockGlowElement(const BlockGlowElement&)            = delete;
    BlockGlowElement& operator=(const BlockGlowElement&) = delete;

    int ReadFromFile(FILE* f); // 0x5E65F0
    // Строит сферу элемента: контур в плоскости XZ вокруг io.center (x -> X,
    // y контура -> Z, Y = const из io.center); центроид + максимальный радиус.
    // io.radius на входе игнорируется, io перезаписывается целиком
    void ComputeBoundingSphere(BoundSphere& io); // 0x5E67A0
    // То же по контуру из pointCount точек pointsX/pointsY
    static void ComputeOutlineSphere(const float* pointsX, const float* pointsY, int32 pointCount, BoundSphere& io);
    // 0x4C4990 - освобождает пять массивов элемента. Невиртуальный: у элемента нет vptr
    ~BlockGlowElement();
};
