#pragma once
#include "core/common.h"
#include "game/road/RoadSegmentB.h"
#include "math/dVector3.h"

#include <vector>

// Конструктор геометрии сегмента класса B: B-сплайновый дескриптор и построение
// записей кривых (dRoadVecPoly позиции) из точек источника .way. Единственный
// вызыватель - Way::LoadAllFiles (ветка бита 1 флагов записи):
// RoadBSplineFromPoints -> BuildCurveRecords -> цикл dRoadCurve::Build + push в
// mCurves.

// Дескриптор B-сплайна; живёт локалом Way::LoadAllFiles.
class dRoadBSpline {
public:
    int32 mOrder {};             // степень (загрузчик всегда 3, кубика)
    std::vector<dVector3> mCtrl; // контрольные точки
    std::vector<double> mKnots;  // узловой вектор

    // 0x48ECE0 - построить вектор записей кривых (по одной на невырожденный спан
    // узлового вектора). Возврат out.
    std::vector<dRoadVecPoly>* BuildCurveRecords(std::vector<dRoadVecPoly>* out);
};

// 0x4908E0 - дескриптор из точек источника: order = 3, узлы {0,0,0,0,1,1,1,1}
// (зажатая кубика, один Безье-спан), контрольные точки = первые четыре точки
// записи - лишние точки источника игнорируются.
dRoadBSpline RoadBSplineFromPoints(const dVector3* points);

// 0x48DCF0 - записи кривых по спанам: для каждого i в
// [order, knotCount-order-1) с knots[i] != knots[i+1] (равенство и NaN
// пропускают спан) аккумулируется sum_k N_{i-order+k, order+1}(u) * P_k
// (контрольный индекс по модулю числа точек), затем композиция с
// u = (knots[i+1]-knots[i])*t + knots[i] (ремап спана в t in [0,1]) и push
// записи. Возврат out.
std::vector<dRoadVecPoly>* RoadBSplineSpansToRecords(
    std::vector<dRoadVecPoly>* out, const double* knots, const dVector3* ctrl, int32 knotCount, int32 order);

// 0x48FE90 - символический базис Кокса-де Бура N_{idx,k} на спане
// span как dRoadVecPoly (одинаковые компоненты x/y/z):
//   k == 1: {(1,1,1)} если idx == span, иначе пустой;
//   иначе (t - u[idx]) / (u[idx+k-1] - u[idx]) * N_{idx,k-1}
//       + (u[idx+k] - t) / (u[idx+k] - u[idx+1]) * N_{idx+1,k-1},
//   слагаемое с пустым дочерним базисом опускается (деление его линейного
//   множителя не выполняется вовсе - нулевые знаменатели кратных узлов сюда
//   не доходят). Деление - через DivByVec (умножение на 1/denom).
dRoadVecPoly RoadBSplineBasis(const double* knots, int32 idx, int32 k, int32 span);
