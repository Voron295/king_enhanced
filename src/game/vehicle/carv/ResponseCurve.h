#pragma once
#include "core/common.h"

// Кусочно-линейная кривая-таблица отклика. Встроена в Car_V семью экземплярами
// (момент/топливо/материал/повреждение/вращение/момент-делитель/сопротивление) и в Vehicle -
// массивом кривых апгрейдов. Interp сэмплирует её как плоский float-массив:
// (mKnots[mIndex+3] - mKnots[mIndex]) * mFraction + mKnots[mIndex]. Курсор mFraction [0,1]
// задаётся SetCurveFraction (кламп) и затухает в BlendFractionDown шагом mKnots[6+mIndex].
struct ResponseCurve {
    // Куда ставится курсор при смене сегмента (апгрейд на СТО).
    enum UpgradeMode : int32 {
        kUpgradeCursorFull  = 0, // курсор в 1.0
        kUpgradeCursorEmpty = 1, // курсор в 0.0
        kUpgradeKeepValue   = 2, // курсор пересчитывается так, чтобы значение кривой не прыгнуло
        kUpgradeKeepCursor  = 3, // курсор не трогается
    };

    // +0x00 - контрольные точки кривой (доступ плоским float-массивом в Interp/BlendCurveDown)
    float mKnots[9] {0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f};
    float mFraction {1.0f};                        // +0x24 - дробь интерполяции-курсор [0,1]
    int mIndex {};                                 // +0x28 - индекс сегмента кривой (строка таблицы отклика материала)
    int32 mSegmentCount {};                        // +0x2C - число заданных сегментов
    UpgradeMode mUpgradeMode {kUpgradeCursorFull}; // +0x30

    // 0x4EB610 - задать сегмент кривой. Сегменты заполняются строго по порядку: idx выше
    // mSegmentCount игнорируется, ровно равный - расширяет mSegmentCount на единицу. blendTime -
    // время затухания, в узел кладётся обратная величина. В "нулевую" ветку уходит и NaN.
    void SetSegment(int32 idx, float low, float high, float blendTime) {
        if (idx < 0 || idx >= 3) {
            return;
        }
        if (idx > mSegmentCount) {
            return;
        }
        if (idx == mSegmentCount) {
            mSegmentCount = mSegmentCount + 1;
        }
        (&mKnots[0])[idx]     = low;
        (&mKnots[0])[idx + 3] = high;
        if (!(blendTime < 0.0f) && !(blendTime > 0.0f)) {
            (&mKnots[0])[idx + 6] = 0.0f;
        } else {
            (&mKnots[0])[idx + 6] = static_cast<float>(1.0 / static_cast<double>(blendTime));
        }
    }

    // 0x4EB710 - верхний узел текущего сегмента; для mFuelCurve - ёмкость полного бака.
    double GetUpperKnot() const { return (&mKnots[0])[mIndex + 3]; }
    // 0x4EB720 - текущее положение курсора-дроби [0,1]; для mFuelCurve = уровень топлива.
    double GetFraction() const { return mFraction; }

    // 0x4EB690 - выставить курсор по абсолютному значению value: кламп в отрезок текущего сегмента
    // с учётом его направления (сегмент может убывать), затем mFraction = доля внутри отрезка.
    // Вырожденный сегмент -> mFraction = 1.0f. Для mFuelCurve value - литры в баке.
    void SetCurveFraction(float value) {
        const float low  = (&mKnots[0])[mIndex];
        const float high = (&mKnots[0])[mIndex + 3];
        float v          = value;
        if (low < high) {
            if (v < low) {
                v = low;
            }
            if (v > high) {
                v = high;
            }
        } else {
            if (v > low) {
                v = low;
            }
            if (v < high) {
                v = high;
            }
        }
        // Промежуточные - double, до float округляется один раз
        const double range = (double)high - (double)low;
        if (range == 0.0) {
            mFraction = 1.0f;
        } else {
            mFraction = (float)(((double)v - (double)low) / range);
        }
    }

    // 0x4EB670 - интерполяция текущего сегмента: (mKnots[i+3] - mKnots[i]) * mFraction + mKnots[i].
    double Interp() const {
        const int32 i = mIndex;
        return ((double)(&mKnots[0])[i + 3] - (&mKnots[0])[i]) * mFraction + (&mKnots[0])[i];
    }

    // 0x4EB730 - положить курсор в абсолютное значение a с клампом [0, 1]: NaN уходит в ноль,
    // 1.0f ставится только при упорядоченном a > 1.
    void SetFractionClamped(float a) {
        if (!(a >= 0.0f)) {
            mFraction = 0.0f;
            return;
        }
        if (a > 1.0f) {
            mFraction = 1.0f;
            return;
        }
        mFraction = a;
    }

    // 0x4EB770 - шаг затухания курсора: mFraction -= a * шаг текущего сегмента (mKnots[6 + mIndex]),
    // затем кламп [0, 1]. Сравнение с 1.0 идёт по неокруглённой разности, с 0.0 - по уже
    // записанному полю; NaN уходит в ноль.
    void BlendFractionDown(float a) {
        const float step = (&mKnots[0])[6 + mIndex];
        const double v   = (double)mFraction - (double)a * (double)step;
        mFraction        = (float)v;
        if (v > 1.0) {
            mFraction = 1.0f;
        }
        if (!(mFraction >= 0.0f)) {
            mFraction = 0.0f;
        }
    }

    // 0x4EB7B0 - то же, отсчитывая от единицы: mFraction = 1.0 - a * шаг.
    void SetFractionFromOne(float a) {
        const float step = (&mKnots[0])[6 + mIndex];
        const double v   = 1.0 - (double)a * (double)step;
        mFraction        = (float)v;
        if (v > 1.0) {
            mFraction = 1.0f;
        }
        if (!(mFraction >= 0.0f)) {
            mFraction = 0.0f;
        }
    }
};
