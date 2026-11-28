#include "game/core/Filter.h"

#include "core/GameClock.h"
#include "core/Log.h"
#include "game/core/TheGame.h"

#include <cmath>
#include <cstdio>
#include <cstring>

// --- Весовые ядра. Окно: (-1, 0.001] ---
double FilterKernelRamp(float a) { // 0x4EAAE1
    if (a <= 0.001 && a > -1.0) {
        return a + 1.0;
    }
    return 0.0;
}

double FilterKernelParabola(float a) { // 0x4EAB17
    if (a <= 0.001 && a > -1.0) {
        return 1.0 - a * a;
    }
    return 0.0;
}

double FilterKernelSqrt(float a) { // 0x4EAB50
    if (a > 0.001 || a <= -1.0) {
        return 0.0;
    }
    return 1.0 - std::sqrt(std::fabs((double)a));
}

// Приподнятый косинус; кламп - по строгому "больше"
double FilterKernelCosine(float a) { // 0x4EABA2
    if (a > 0.001 || a <= -1.0) {
        return 0.0;
    }
    return (std::cos((double)a * 3.14159265359) + 1.0) * 0.5;
}

// Игровое время кадра (GameBase::mTimePassed текущего инстанса игры).
static double GameTimePassed() {
    return gTheGameInstance->mTimePassed;
}

// 0x4EABF8 - инициализация фильтра: 2 буфера по mCount float и сброс в дефолт. mCount = (int)(window/0.03)
void Filter::Init(Callback kernel, float window, Callback kernel2, float baseValue) {
    mWeightKernel  = kernel;
    mWeightKernel2 = kernel2;
    mCount         = (int)(window / 0.03);
    mTimeWindow    = window;
    mInvTimeWindow = 1.0f / mTimeWindow;
    mTimes         = new float[mCount];
    mValues        = new float[mCount];
    mBaseValue     = baseValue;
    Reset();
}

// 0x4EAD2E - освобождение буферов.
Filter::~Filter() {
    delete[] mTimes;
    delete[] mValues;
}

// 0x4EACB3 - залить оба буфера: mTimes[i]=t, mValues[i]=v.
int Filter::SetDefaultValues(float t, float v) {
    int result = 0;
    for (int i = 0; i < mCount; ++i) {
        mTimes[i]  = t;
        mValues[i] = v;
        result     = i + 1;
    }
    return result;
}

// 0x4EACFF - сброс в дефолт (метки времени - далеко в прошлом, значения 0).
void Filter::Reset() {
    float t = (float)(GameTimePassed() - 1.0e10);
    SetDefaultValues(t, 0.0f);
}

// 0x4EB038 - взвешенное среднее сохранённых значений. Для каждой ячейки: возраст
// age = (mTimes[i]-t)/mTimeWindow; если age в окне (-1, 0.001] - вес w=mWeightKernel(age),
// вклад w*value (или бленд mBaseValue<->value по mWeightKernel2). Итог = sum/weightSum.
double Filter::Calculate() {
    float sum       = 0.0f;
    float weightSum = 0.0f;
    int n           = 0;
    for (int i = 0; i < mCount; ++i) {
        float t   = (float)GameTimePassed();
        float age = (mTimes[i] - t) * mInvTimeWindow;
        if (age > -1.0f && age <= 0.001f) {
            float w = (float)mWeightKernel(age);
            if (mWeightKernel2) {
                float w2 = (float)mWeightKernel2(age);
                sum += ((1.0f - w2) * mBaseValue + w2 * mValues[i]) * w;
            } else {
                sum += w * mValues[i];
            }
            weightSum += w;
            ++n;
        }
    }
    return n ? (float)(sum / weightSum) : 0.0;
}

// 0x4EAD6E - записать значение с меткой текущего времени. Ищет ячейку: точное
// совпадение времени -> обновить; ячейка старше окна -> переиспользовать; иначе
// занять самую старую. Если свободной нет (в норме недостижимо) - лог диагностики.
void Filter::AddVal(float value, const char* tag) {
    float t              = (float)GameTimePassed();
    float staleThreshold = t - mTimeWindow;
    float oldestTime     = t;
    int oldest           = -1;

    for (int i = 0; i < mCount; ++i) {
        if (t == mTimes[i]) {
            mValues[i] = value;
            return;
        }
        if (staleThreshold > mTimes[i]) {
            mTimes[i]  = t;
            mValues[i] = value;
            return;
        }
        if (oldestTime > mTimes[i]) {
            oldestTime = mTimes[i];
            oldest     = i;
        }
    }

    if (oldest == -1) {
        // Диагностика "нет свободной ячейки" (в норме недостижима)
        double globalRate = gTheGameInstance->mGlobalRate;
        double absTime    = GetGameTickCount();
        char* buf         = new char[1200];
        std::sprintf(buf, "Filter #1 addval (%f) \n%s\n number=%d time0=%f dt=%f app->t=%f Abs_Time=%f", value, tag, mCount, mTimeWindow, globalRate, t, absTime);
        for (int j = 0; j < mCount / 2; ++j) {
            std::sprintf(buf + std::strlen(buf), "\ni=%d t=%6f v=%6f  ", 2 * j, mTimes[2 * j], mValues[2 * j]);
            std::sprintf(buf + std::strlen(buf), "i=%d t=%6f v=%6f", 2 * j + 1, mTimes[2 * j + 1], mValues[2 * j + 1]);
        }
        if (mCount & 1) {
            std::sprintf(buf + std::strlen(buf), "\ni=%d t=%6f v=%6f", mCount - 1, mTimes[mCount - 1], mValues[mCount - 1]);
        }
        WriteLogError(buf);
    }

    mTimes[oldest]  = t;
    mValues[oldest] = value;
}
