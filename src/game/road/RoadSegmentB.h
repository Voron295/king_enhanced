#pragma once
#include "core/common.h"
#include "game/road/Road.h"
#include "game/road/dRoadCurve.h"
#include "math/dVector3.h"

#include <vector>

// Сегмент дороги класса B (vtable 0x64B600; создаёт Way::LoadAllFiles при бите 1
// флагов источника): геометрия - аналитические полиномиальные кривые
// ("Bline"-данные .way) вместо запечённой полилинии класса A.

// 0x48E500 - шаг t += dir с клампом в [0,1]; возврат 1 = уже на границе по
// направлению dir (t>=1 вперёд / t<=0 назад; NaN dir - ветка "назад").
int RoadCurveStepT(double* t, double dir);

// 0x469C20 - memberwise-своп двух кривых через полный снимок a.
void dRoadCurveSwap(dRoadCurve* a, dRoadCurve* b);

// 0x48EA00 - скалярный квадрат скорости |C'(t)|^2 = C'.C' из
// векторного полинома позиции: производная, покомпонентная свёртка сама на
// себя, по каждому коэффициенту сумма компонент (Z + X) + Y. out
// предварительно очищается (mCount = 0).
void RoadComputeSpeedSquaredPoly(dRoadCurvePoly* out,
    const dRoadVecPoly* pos);

// 0x490280 - полином из sqrt(poly(t)) интерполяцией Лагранжа по
// n+1 узлам Чебышёва отрезка [a, b] (билдер зовёт с a=0, b=1, n=8):
// x_i = 0.5*(cos((2i+1)*pi/(2(n+1)))*(b-a) + a+b);
// P = sum_i sqrt(poly(x_i)) * prod_{j!=i} (t-x_j)/(x_i-x_j).
void RoadPolyInterpolateSqrt(dRoadCurvePoly* out, double a, double b, int32 n, const dRoadCurvePoly* poly);

// Результат RoadComputeBoundingSphere (ctor класса A кладёт её поля в
// mCenter/mRadius dRoadSegmentData).
struct dRoadSphere {
    dVector3 mCenter;
    double mRadius;
};

// 0x490E20 - bounding-сфера массива dvector3: AABB по точкам
// (инициализация по двум первым точкам со свапом, merge с индекса 2) ->
// center = (max+min)*0.5, radius = max расстояния center-точка
// ((dx^2+dy^2)+dz^2, NaN улучшает).
void RoadComputeBoundingSphere(dRoadSphere* out,
    const std::vector<dVector3>* pts);

// Сегмент класса B. Заголовок - в базе dRoadSegmentBase.
class dRoadSegmentB : public dRoadSegmentBase {
public:
    std::vector<dRoadCurve> mCurves; // кривые

    dRoadSegmentB() {}

    // 0x454D80 - точка C(t) кривой id: Горнер по mPos.
    dVector3 GetPointAt(double t, int id) override;
    // 0x454E50 - касательная C'(t): тот же Горнер по mDeriv (double-параметр
    // здесь используется, в отличие от класса A).
    dVector3 GetTangentAt(double t, int id) override;
    // 0x454F20 - ближайшая к v точка сегмента в
    // диапазоне [tLo,vecLo .. tHi,vecHi]: перевёрнутый диапазон (vecHi <
    // vecLo, либо на одной кривой !(tHi >= tLo) - NaN тоже) - рекурсия со
    // свапом концов; одна кривая - пер-кривая InRange(tLo,tHi); диапазон -
    // первая InRange(tLo,1.0) + промежуточные FindNearest целиком +
    // последняя InRange(0.0,tHi). При улучшении пишет *outVectorId.
    int FindNearestInRange(const dVector3* v, double* ioMinDist, double* outT, int* outVectorId, double tLo, int vecLo, double tHi, int vecHi) override;
    // 0x455100 - то же по всем кривым сегмента.
    int FindNearest(const dVector3* v, double* ioMinDist, double* outT, int* outVectorId) override;
    // 0x455190 - продвижение (t, vectorId) по
    // сегменту, съедая знаковый *offset: пер-кривая AdvanceT + переходы между
    // кривыми (вперёд t=0.0 на следующей, назад t=1.0 на предыдущей).
    // В отличие от класса A третий double* (step) телом используется, а
    // невалидный *vectorId даёт возврат 0 (у A - 1). NaN *offset - ветка
    // "назад".
    int GetNearestVector(double* t, double* offset, double* step, int* vectorId) override;
    // 0x4552E0 - шаг t += dir с переходами между
    // кривыми (RoadCurveStepT + те же переходы, что в GetNearestVector).
    int StepVector(double* t, double dir, int* vectorId) override;
    // 0x455430 - число кривых (без -1, в отличие от класса A: у A
    // vectorId индексирует рёбра точек, у B - кривые целиком).
    int VectorCount() override;
    // 0x455450 - реверс сегмента: свап битов 4<->8 mFlags,
    // разворот вектора кривых встречной петлёй dRoadCurveSwap, затем
    // репараметризация t->1-t каждой кривой (dRoadCurve::Reverse).
    // Вызыватель - сборщик дорог Way::BuildRoadFromAnchors (сегмент против
    // направления дороги).
    void Reverse() override;
    // 0x455500 - длина от (t0, кривая i0) до
    // (t1, i1): нормализация i == числу кривых -> {t+1.0, i-1}; в одной
    // кривой - ArcLength(t0,t1), иначе хвост первой + полные между + голова
    // последней.
    double PartialLength(double t0, int i0, double t1, int i1) override;
    // 0x455640 - сумма полных длин кривых.
    double TotalLength() override;
    // 0x458B60
    ~dRoadSegmentB() override {}
};
