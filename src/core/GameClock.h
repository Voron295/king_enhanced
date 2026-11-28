#pragma once
#include "core/common.h"
#include "platform/Platform.h"

// Четыре шкалы времени игры, между собой не взаимозаменяемы:
//   GameTimeMs        - миллисекунды QPC, кадровый тайминг и dt физики;
//   GetGameTickCount  - секунды, mTimePassed игры;
//   GetClampedFrameDt - dt кадра в секундах;
//   MmTimeGetTime     - грубые миллисекунды winmm, бюджеты и сроки жизни.

// 0x6843D8 - миллисекунд на тик QueryPerformanceCounter
inline double gClockScaleMs = 1.0;

// Тики QPC в double двумя половинами по 32 бита без знака
inline double GameClockTicksToDouble(uint64 ticks) {
    return static_cast<double>(static_cast<uint32>(ticks >> 32)) * 4294967296.0 + static_cast<double>(static_cast<uint32>(ticks));
}

// Состояние защиты от обратного хода; у каждой дорожки часов своё, чтобы
// чтения рендера не попадали в коррекцию логики
struct GameClockFilter {
    double mLast {};       // 0x724138 - последний сэмпл (монотонный)
    double mCorrection {}; // 0x724140 - накопленная коррекция
};

// 0x603D90 - один сэмпл часов в миллисекундах: QPC со сглаживанием джиттера и
// защитой от обратного хода
inline double GameClockSampleMs() {
    double& scale        = gClockScaleMs;
    static int scaleInit = 1; // 0x6843E0 - флаг ленивой инициализации
    static GameClockFilter filters[platform::kClockTrackCount];
    GameClockFilter& filter = filters[static_cast<uint32>(platform::CurrentClockTrack())];
    double& last            = filter.mLast;
    double& correction      = filter.mCorrection;

    if (scaleInit) {
        scaleInit = 0;
        scale     = 1000.0 / GameClockTicksToDouble(platform::PerfFrequency());
    }
    double result = GameClockTicksToDouble(platform::PerfCounter()) * scale;

    if (last < result) {
        if (last == 0.0) {
            last = result;
            return result;
        }
        double k = 1.0 - (result - last) * 0.000001;
        if (k > 1.0) {
            k = 1.0;
        } else if (k < 0.8) {
            k = 0.8;
        }
        correction *= k;
        last = result;
        return result;
    }
    // Время не выросло: назад его не отдаём
    double backDelta = last - result;
    if (correction < backDelta) {
        correction = backDelta;
        return last;
    }
    result = result + correction;
    last   = result;
    return result;
}

// 0x6036B0 - игровой таймер в миллисекундах: среднее двух сэмплов. Грубый
// таймер на его месте квантует dt кадра в ноль, и физика делит на него
inline double GameTimeMs() {
    double s1 = GameClockSampleMs();
    double s2 = GameClockSampleMs();
    return (s1 + s2) * 0.5;
}

inline uint32 MmTimeGetTime() {
    return platform::CoarseTicksMs();
}

// Дорожка часов на время жизни объекта, деструктор возвращает прежнюю
class ClockTrackScope {
public:
    explicit ClockTrackScope(platform::ClockTrack track)
        : mPrevious(platform::SetClockTrack(track)) {}
    ~ClockTrackScope() { platform::SetClockTrack(mPrevious); }
    ClockTrackScope(const ClockTrackScope&)            = delete;
    ClockTrackScope& operator=(const ClockTrackScope&) = delete;

private:
    platform::ClockTrack mPrevious;
};

class TheGame;
extern TheGame* gTheGameInstance; // 0x6974E4
// 0x6974E2 - шаг debug-заморозки кадра в мс (0 - заморозки нет)
inline int16 gFixedStepMs = 0;
// 0x6974DC - замороженное время в секундах
inline float gFixedStepTime = 0.0f;

// 0x4E2845 - игровое время кадра в секундах: mTimePassed игры либо
// замороженное debug-время
double GetGameTickCount();

// 0x4E27E9 - dt кадра в секундах с потолком 0.25 (либо шаг debug-заморозки).
// NaN потолком не срезается
double GetClampedFrameDt();
