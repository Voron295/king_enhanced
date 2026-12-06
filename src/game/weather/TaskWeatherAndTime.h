#pragma once
#include "game/tasks/Task.h"

#include <cmath>

class BlockBase;
class BlockEnv;
class BlockLamp;
class BlockSpace;
class Sound;
class TaskLightOnGlass;
class TaskThunders;
class TaskWipers;
class TheGame;

// 0x651628 - головная задача погоды и времени суток (vtable): профили из weather.ini, ключевые
// блоки солнца, луны, дождя и неба, шестнадцать "уровней освещённости" и подчинённые задачи
// (блик на стекле, гроза, дворники). Экземпляр - gWeatherTask.
class TaskWeatherAndTime : public Task {
public:
    // Биты mStateFlags
    enum : int32 {
        kStateNoSun        = 0x40,   // у профиля нет солнца (ставит SetEnv)
        kStateNoGlare      = 0x80,   // блик солнца на стекле запрещён
        kStateSunOverride  = 0x100,  // лампа солнца берёт mSunIntensityOverride (писатели не найдены)
        kStateSunMask      = 0x1C0,  // три бита выше, SetEnv гасит их каждый кадр
        kStateClockStopped = 0x10000 // часы стоят (мультиплеер до старта)
    };

    // 0x20..0x4F пишет OnWorld перед вызовом SetEnv
    double mSunHeightEnv {}; // 0x20 - копия mSunHeight, ключ цветовых таблиц
    double mSunHeight {};    // 0x30 - sin(mDayFraction * 6.2831852 - 1.5707963) + 0.5: -0.5 в 02:00 .. 1.5 в 14:00
    double mCloudiness {};   // 0x38 - GetCloudiness(0.0), > 0.7 - дождь
    double mBadWeather {};   // 0x40 - max(0, 2 * (mCloudiness - 0.5))
    double mDayFraction {};  // 0x48 - доля суток, 0 = 02:00

    TheGame* mTheGame;       // 0x50

    double mDayTime;         // 0x58 = 0.0; время суток в часах
    double mTimeRate;        // 0x60 = 24.0; длительность суток в часах реального времени
    double mWeatherAngle;    // 0x68 = 0.0; фаза цикла погоды [0, 6.2831852)
    double mWeatherRate;     // 0x70 = 1.0; длительность цикла погоды в часах
    double mSwayAngle;       // 0x78 = -1.5707963 (литерал автора); медленная качка непогоды

    // Ключевые блоки, найденные по именам-префиксам из аргументов ctor'а
    BlockSpace* mSunSpaceKey; // 0x8C  "<sun>space"
    BlockSpace* mSkySpaceKey; // 0x90  "<sky>space"
    BlockSpace* mSunKey;      // 0x94  "<sun>key"
    BlockSpace* mRainKey;     // 0x98  "<rain>key"
    BlockSpace* mMoonKey;     // 0x9C  "<moon>key"

    // Шестнадцать блоков "ILLUM_LEVEL_00".."ILLUM_LEVEL_15" и парные времена включения/выключения
    BlockBase* mIllumBlocks[16] {}; // 0xA0..0xDF
    // [i][0] = таблица[i] + 21.5 (всегда), [i][1] = таблица[i] + 23.5 при i < 8
    // и -1.0 при i >= 8
    double mIllumTimes[16][2] {};    // 0xE0..0x1DF

    BlockEnv* mSkyEnvKey;            // 0x1E0 "<sky>env"
    BlockLamp* mSkyLampKey;          // 0x1E4 "<sky>lamp"
    BlockLamp* mSkyLamp1Key;         // 0x1E8 "<sky>lamp1"
    Sound* mWindSound;               // 0x1EC "windSound"
    TaskWipers* mWipers;             // 0x1F0 = 0 (создаёт не ctor)
    TaskLightOnGlass* mLightOnGlass; // 0x1F4
    TaskThunders* mThunders;         // 0x1F8
    Sound* mRainSound;               // 0x1FC "<rain>Sound"
    // Лампы солнца и луны
    BlockLamp* mSunLampKey;  // 0x200 "<sun>lamp"
    BlockLamp* mMoonLampKey; // 0x204 "<moon>lamp"

    // Базовый (аддитивный) RGB света от погоды: ambient комнаты, цвет деревьев,
    // а max(R,G) с полом B - дневной свет тени
    float mBaseLightR; // 0x208 = 1.0f
    float mBaseLightG; // 0x20C = 1.0f
    float mBaseLightB; // 0x210 = 1.0f
    // Сила ветра: масштаб gWorldFront у осадков
    float mWindStrength;         // 0x214 = 0.0f
    float mRainIntensity;        // 0x218 = 0.0f
    float mSunIntensityOverride; // 0x21C = 1.0f; интенсивность лампы солнца при kStateNoSun|kStateSunOverride
    float mWeatherTarget;        // 0x220 = 0.5f (цель погоды, её перебивает SpawnWeatherAndSceneTasks)
    float mDayBrightness;        // 0x224 = 1.0f; серая яркость тени, снег красит частицы по ней
    float mRainVolumeScale;      // 0x228 = 1.0f
    // Направление на солнце (SetEnv): cos(yaw)cos(pitch), sin(yaw)cos(pitch), sin(pitch)
    float mSunDirX;       // 0x22C = 0.0f
    float mSunDirY;       // 0x230 = 0.0f
    float mSunDirZ;       // 0x234 = 0.0f
    int32 mDemoCycle;     // 0x238 = 0; != 0 - демо-цикл погоды из семи стадий ("wdemo")
    int32 mStateFlags;    // 0x23C = 0
    int32 mBackFileIndex; // 0x240 = 0; уходит в mIniParams->mBackFile

    // 0x5A73B0. Аргумент fon не используется
    TaskWeatherAndTime(TheGame* game, const char* sun, const char* moon, const char* rain, const char* fon, const char* sky);
    // 0x5A7370
    ~TaskWeatherAndTime() override;

    // 0x5A9D40
    void OnWorld() override;

    // Данные кадра: посчитанное окружение в сцену - параметры комнаты, блок неба, палитра,
    // лампы, уровни освещённости, дождь, мокрая дорога
    void ApplyToScene();

    // 0x5A88E0 - стартовые время суток и погода; только weatherStart умножается на 6.2831852
    void SetTimeAndWeather(double timeStart, double weatherStart, double timeRate, double weatherRate);

    // 0x5A9CC0 - сила непогоды [0..1] по фазе цикла погоды со сдвигом arg, качке и цели погоды.
    // Время суток не читает.
    double GetCloudiness(double arg) const {
        if (mCloudinessOverride >= 0.0) {
            return mCloudinessOverride;
        }
        const double overcast = 1.0f - mWeatherTarget * 2.0;
        const double sway     = std::sin(mSwayAngle) * 0.3 + 1.0;
        const double light    = (1.0 - std::fabs(overcast)) * sway * std::sin(mWeatherAngle - 1.5707963 + arg);
        const double phase    = (overcast + light + 1.0) * 0.5;
        // NaN-фаза уходит в ноль
        if (phase > 1.0) {
            return 1.0;
        }
        if (!(phase >= 0.0)) {
            return 0.0;
        }
        return phase;
    }

    // Отладка: облачность вручную, отрицательная - по циклу погоды
    double GetCloudinessOverride() const { return mCloudinessOverride; }
    void SetCloudinessOverride(double cloudiness) { mCloudinessOverride = cloudiness; }
    // Отладка: фаза цикла погоды и качка стоят на месте
    bool IsWeatherCycleLocked() const { return mWeatherCycleLocked; }
    void SetWeatherCycleLocked(bool locked) { mWeatherCycleLocked = locked; }

    // Четвёрка профилей, между которыми смешивается окружение, и веса смешивания
    struct ProfileBlend {
        int32 mEnvProfile {};
        int32 mEnvProfileNext {};
        int32 mCycleProfile {};
        int32 mCycleProfileNext {};
        double mProfileBlend {};
        double mCycleWeight {};
    };
    static ProfileBlend GetProfileBlend();

private:
    // Окружение сцены, посчитанное SetEnv
    struct SceneEnv {
        bool mReady {};
        double mFogFar {};
        double mFogNear {};
        double mFarPlane {};
        float mSky[3] {}; // ambient блока неба
        float mFog[3] {};
        float mSun[3] {};
        float mSkyLamp[3] {};
        float mSkyLamp1[3] {};
        float mMoon[3] {};
        float mSunIntensity {1.0f};
        bool mIllum[16] {};
    };

    // 0x5A94C0 - окружение по профилям weather.ini: ambient, туман, дальняя плоскость, лампы неба,
    // блик, яркость дня, уровни освещённости
    void SetEnv();
    // 0x5A8920 - сила дождя для мокрой дороги
    void SetPuddle();
    // Мокрая дорога: отражение материалов и цвет 4 палитры
    void ApplyPuddle();

    SceneEnv mEnv;
    // Мокрая дорога пересчитывается раз в четыре тика расчёта
    bool mPuddleDue {};
    double mCloudinessOverride {-1.0};
    bool mWeatherCycleLocked {};
};

// 0x5A8DF0 - профиль окружения по типу местности: mode уходит в оба профиля местности (текущий
// и следующий), weight - вес "местность -> суточный цикл" (0 - только местность)
void SetWeatherEnvMode(int32 mode, float weight);
