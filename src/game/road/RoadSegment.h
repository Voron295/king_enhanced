#pragma once
#include "core/common.h"
#include "game/road/WayRegistry.h" // dRoom, WayModule
#include "game/road/dRoadSegmentBase.h"
#include "game/road/dRoadSegmentData.h"
#include "math/dVector3.h"

#include <vector>

// Сегмент дороги класса A (vtable 0x64B5C0): геометрия - полилиния mData.
// Создаёт только загрузчик (CreateSegmentClassA): new -> база (init заголовка)
// -> ctor mData (копия точек + сфера); затем загрузчик кладёт
// mRoom/mModule/mTrafficClass/mSideMargin/mWidthRange и собирает mFlags по битам
// источника (бит 0x40 источника взводит 0xC0).
class dRoadSegment : public dRoadSegmentBase {
public:
    dRoadSegmentData mData; // полилиния

    dRoadSegment(const std::vector<dVector3>& points)
        : mData(points) {}

    // 0x4556C0 - точка: покомпонентный лерп
    // pts[id]*(1-t) + pts[id+1]*t (слагаемое cur первым), всё double.
    dVector3 GetPointAt(double t, int id) override;
    // 0x455750 - касательная (double-параметр игнорируется) =
    // pts[id+1] - pts[id] (ненормированная).
    dVector3 GetTangentAt(double t_ignored, int id) override;
    // 0x4557A0 - форвардер в mData.FindNearestInRange.
    int FindNearestInRange(const dVector3* v, double* ioMinDist, double* outT, int* outVectorId, double tLo, int vecLo, double tHi, int vecHi) override;
    // 0x4557E0 - форвардер в mData.FindNearest.
    int FindNearest(const dVector3* v, double* ioMinDist, double* outT, int* outVectorId) override;
    // 0x455800 - форвардер в mData.GetNearestVector.
    int GetNearestVector(double* t, double* offset, double* accuracy, int* vectorId) override;
    // 0x455820 - форвардер в mData.StepVector.
    int StepVector(double* t, double dir, int* vectorId) override;
    // 0x455840 - число рёбер полилинии = точек - 1.
    int VectorCount() override;
    // 0x455860 - реверс: mFlags свап битов 4<->8 (старшие байты нетронуты) +
    // mData.Reverse().
    void Reverse() override;
    // 0x4558A0 - mData.PartialLength.
    double PartialLength(double t0, int i0, double t1, int i1) override;
    // 0x4558D0 - mData.TotalLength.
    double TotalLength() override;
    // 0x458CD0
    ~dRoadSegment() override {}
};
