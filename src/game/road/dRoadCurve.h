#pragma once
#include "core/common.h"
#include "game/road/dRoadCurvePoly.h"
#include "game/road/dRoadVecPoly.h"
#include "math/dVector3.h"

// Полиномиальная кривая класса B - один "вектор" сегмента (индексируется
// PositionId.mVectorId, t на кривой в [0,1]). Строится билдером Build из
// записи загрузчика = готового векторного полинома позиции.
struct dRoadCurve {
    dRoadVecPoly mPos;   // позиция C(t) (mCoeffs[0] - старшая степень)
    dVector3 mCenter;    // bounding-сфера кривой
    double mRadius;
    dRoadVecPoly mDeriv; // производная C'(t)
    // |C'(t)|^2; читает только Build, дальше лишь копируется
    dRoadCurvePoly mSpeedSqPoly;
    dRoadCurvePoly mArcLenPoly; // первообразная длины дуги:
                                // ArcLen(t0,t1) = P(t1) - P(t0)

    // 0x48E7C0 - знаковая длина дуги t0..t1 по
    // mArcLenPoly: P(t1) - P(t0), оба значения Горнером.
    double ArcLengthSigned(double t0, double t1);
    // 0x48E830 - |ArcLengthSigned(t0, t1)|.
    double ArcLength(double t0, double t1);
    // 0x48E850 - полная длина кривой = ArcLength(0, 1).
    double FullLength();
    // 0x48E380 - продвинуть t по кривой, съедая знаковый
    // *offset (метры дуги): если дуги до границы (t=1 вперёд / t=0 назад) не
    // хватает - t на границу, *offset -= дуга (кламп к 0), возврат 1; иначе
    // 6 итераций подгонки *step (параметрический шаг: step = offset/arc(t,
    // t+step)*step), t += step с клампом в [0,1] (NaN -> 0.0), *offset = 0,
    // возврат 0. *offset == 0.0 идёт по ветке "внутри кривой" (шаг ~0).
    int AdvanceT(double* t, double* offset, double* step);
    // 0x48E150 - ближайшая к v точка кривой (t в [0,1]): ранний отсев по сфере
    // (mRadius + *ioMinDist против линейного расстояния до центра, хотя
    // ioMinDist - квадрат, как у класса A; NaN проходит отсев) -> полином
    // расстояния D(t)=|C(t)-v|^2 -> Ньютон. При улучшении пишет *ioMinDist
    // (квадрат)/*outT, возврат 1.
    int FindNearest(const dVector3* v, double* ioMinDist, double* outT);
    // 0x48E240 - то же в диапазоне [tLo, tHi]; перевёрнутый диапазон (tLo > tHi;
    // NaN не рекурсит) - рекурсия со свапом концов.
    int FindNearestInRange(const dVector3* v, double* ioMinDist, double* outT, double tLo, double tHi);
    // 0x48DFB0 - билдер кривой из записи загрузчика (= готовый mPos):
    // производная, |C'(t)|^2 в mSpeedSqPoly, полином скорости sqrt(|C'|^2)
    // интерполяцией Лагранжа по 9 узлам Чебышёва, mArcLenPoly = его
    // первообразная, bounding-сфера по 100 сэмплам C(t) t = 0.00..0.99. Возврат
    // this. Вызыватели - Way::LoadAllFiles и dRoadCurve::Reverse.
    dRoadCurve* Build(const dRoadVecPoly* rec);
    // 0x48E590 - репараметризация t -> 1-t: композиция mPos с линейным
    // полиномом {(-1,-1,-1),(1,1,1)} и перестройка билдером во временную
    // кривую, memberwise-копия в this.
    void Reverse();
};
