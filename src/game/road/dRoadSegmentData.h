#pragma once
#include "core/common.h"
#include "math/dVector3.h"

#include <vector>

// Полилиния сегмента класса A: точки - равномерно запечённые dVector3 в
// mVectors, mCenter/mRadius - bounding-сфера (центр = середина AABB, радиус =
// максимум расстояний до точек), по ней FindNearest* делают ранний отсев.
// Создаёт только загрузчик.
struct dRoadSegmentData {
    dVector3 mCenter;               // центр bounding-сферы
    double mRadius;                 // радиус bounding-сферы
    std::vector<dVector3> mVectors; // точки полилинии

    // 0x48CA20 - копия точек точной ёмкости + bounding-сфера по ним.
    dRoadSegmentData(const std::vector<dVector3>& points);

    // 0x48DA70 - полная длина полилинии: сумма длин рёбер.
    double TotalLength();
    // 0x48DB10 - длина от (t0, ребро i0) до (t1, ребро i1): хвост первого
    // ребра *(1-t0) + целые рёбра между + начало последнего *t1; в пределах
    // одного ребра - len*(t1-t0). Позиция на последней точке (i+1 == числу
    // точек) нормализуется в {t+1.0, i-1}.
    double PartialLength(double t0, int i0, double t1, int i1);
    // 0x48CB10 - ближайшая к v точка полилинии в диапазоне [tLo,vecLo ..
    // tHi,vecHi]: ранний отсев по bounding-сфере (mRadius + *ioMinDist против
    // линейного расстояния, хотя ioMinDist - квадрат), перевёрнутый диапазон -
    // рекурсия со свапом концов; per-ребро классификация "за началом/за
    // концом/проекция"; при улучшении пишет *ioMinDist (квадрат)/*outT/
    // *outVectorId, в конце t ремапится в координаты диапазона. Возврат 1 =
    // улучшение было.
    int FindNearestInRange(const dVector3* v, double* ioMinDist, double* outT, int* outVectorId, double tLo, int vecLo, double tHi, int vecHi);
    // 0x48D240 - то же по всей полилинии (без ремапа t;
    // t по ребру: 0.0/1.0 на концах, sqrt(proj^2/edge^2) на проекции).
    int FindNearest(const dVector3* v, double* ioMinDist, double* outT, int* outVectorId);
    // 0x48D500 - продвинуть (t, vectorId) вдоль полилинии, съедая знаковый
    // *offset (метры); unused телом не читается. Возврат 1 = упёрлись в
    // границу сегмента (t=1.0 на последнем ребре / t=0.0 на нулевой точке).
    int GetNearestVector(double* t, double* offset, double* unused, int* vectorId);
    // 0x48D930 - шаг (t, vectorId) к границе следующего
    // (dir > 0.0) / предыдущего ребра; NaN dir уходит в ветку "назад".
    // Возврат 1 = граница сегмента (вперёд на последнем ребре повторный
    // вызов: сначала t=1.0 и 0, потом 1).
    int StepVector(double* t, double dir, int* vectorId);
    // 0x48DA00 - разворот полилинии in-place.
    void Reverse();
};
