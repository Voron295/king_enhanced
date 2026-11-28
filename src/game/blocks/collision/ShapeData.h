#pragma once
#include "core/common.h"
#include "math/Vector3.h"

#include <cstdio>

// Payload цилиндра (kShapeCylinder/kShapeCylinderOutside). В файле последние два float идут в обратном порядке:
// halfLen, затем radius
struct ShapeCylinder {
    Vector3 mCenter {};
    Vector3 mAxis {};
    float mRadius {};
    float mHalfLen {};
};

// Данные геометрической формы (payload зависит от mType); используют BlockCollisionShape и LOD-контейнеры (BlockLod)
struct ShapeData {
    // Тип формы; семантика подтверждена тестом точки ContainsPoint
    enum : int32 {
        kShapeNone            = 0, // нет payload: видимый меш в ShapeParams, точка всегда "внутри"
        kShapeSphere          = 1, // Vector4: центр + радиус
        kShapeSphereOutside   = 2, // то же, "внутри" - снаружи сферы
        kShapeCylinder        = 3, // ShapeCylinder
        kShapeCylinderOutside = 4,
        kShapePlane           = 5, // Vector4: нормаль + d; "внутри" - положительное полупространство
        kShapeFaces           = 6, // выпуклые грани ShapeFace[mCount]
        kShapePolyline        = 7, // Vector3[mCount]; у way-блоков - опорные точки дороги
        kShapeTerrain         = 8, // Terrain*, payload не освобождается
    };
    int32 mType {};
    int32 mCount {};
    void* mData {};

    // Читает payload по уже установленному mType
    int ReadFromFile(FILE* f); // 0x5F8B80
    // Точка внутри объема? (kShapeSphereOutside/kShapeCylinderOutside инвертированы, kShapeNone - всегда 1)
    int ContainsPoint(Vector3& point); // 0x5F8860
    // Ядро коллизии: тест отрезка или заметаемой сферы против формы. p0/p1 - in/out: на входе сегмент запроса,
    // на выходе точка контакта и нормаль (пишутся только при попадании; при промахе вход не трогается).
    // colFlags & kColQuerySweep - проба радиусом radius, иначе тонкий луч. Возврат: 0 - мимо,
    // для kShapeFaces/kShapePolyline - индекс грани/сегмента + 1, иначе 1
    int TestSegment(int colFlags, Vector3& p0, Vector3& p1, float radius); // 0x5F67B0
    // Освобождает mData по типу
    void Destroy(); // 0x5F4A20
};
