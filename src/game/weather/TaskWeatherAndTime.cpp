#include "TaskWeatherAndTime.h"

#include "WeatherProfiles.h"
#include "WeatherSettings.h"
#include "audio/AudioSettings.h"
#include "audio/Sound.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockEnv.h"
#include "game/blocks/BlockLamp.h"
#include "game/blocks/BlockRef.h"
#include "game/blocks/BlockSpace.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/effects/glow/TaskLightOnGlass.h"
#include "game/tasks/TaskManager.h"
#include "game/tasks/wipers/TaskWipers.h"
#include "game/vehicle/VehicleRunTrace.h"
#include "game/weather/TaskThunders.h"
#include "game/weather/WeatherGlobals.h"
#include "game/world/GameModule.h"
#include "game/world/NamedResourceStorage.h"
#include "game/world/RoomRenderParams.h"
#include "graphics/DisplayState.h"
#include "graphics/GfxSurface.h"
#include "graphics/Material.h"
#include "graphics/Texture.h"
#include "graphics/frame/FrameRenderer.h"
#include "math/Matrix.h"

#include <cmath>
#include <cstdio>
#include <cstring>

// 0x67E848 - шестнадцать долей часа (0.1 .. 0.9), из которых конструктор собирает времена
// включения и выключения уровней освещённости.
static const double gIllumLevelFractions[16] = {0.1, 0.6, 0.8, 0.3, 0.5, 0.4, 0.9, 0.7, 0.7, 0.8, 0.9, 0.4, 0.5, 0.3, 0.6, 0.5};
// Начиная с середины таблицы второе время пары становится -1.0
static const int32 kIllumLevelCount     = 16;
static const int32 kIllumLevelNoOffFrom = 8;
static const double kIllumOnBase        = 21.5;
static const double kIllumOffBase       = 23.5;
// Окно уровня освещённости, сдвинутое на 17 часов назад (переход через полночь)
static const double kIllumWindow = 17.0;

// Четвёрка профилей weather.ini, между которыми блендится окружение: профиль
// местности (SetWeatherEnvMode) и профиль суточного цикла (0..3), у каждого
// текущий и следующий
static int32 gWeatherEnvProfile       = 0; // 0x6FB3F0
static int32 gWeatherCycleProfile     = 0; // 0x6FB3F4
static int32 gWeatherEnvProfileNext   = 0; // 0x6FB3F8
static int32 gWeatherCycleProfileNext = 0; // 0x6FB3FC
// Вес "текущий -> следующий" профиль
static double gWeatherProfileBlend = 1.0; // 0x6FB400
// Вес "местность -> суточный цикл"
static double gWeatherCycleWeight = 1.0; // 0x6FB408

// 0x7025E0 - профиль запрещает грозу: тогда громкость ветра и дождя не выше
// gWeatherCycleWeight
static int32 gWeatherNoThunder = 0;
// 0x7025E4 - стадия демо-цикла погоды (mDemoCycle != 0)
static int32 gWeatherDemoStage = 0;
// 0x7025E8 - копия силы ветра, читателей нет
static double gWeatherWindCopy = 0.0;
// 0x67E8C8 - ARGB-серый по яркости дня.
static uint32 gIllumColor = 0xFFFFFFFF;

// Константы автора, а не точное pi: 3.1415926/4, 3.1415926/10, 3.1415926/2.
static const double kSunGlareYaw   = -0.78539815;
static const double kSunGlarePitch = 0.31415926;
static const double kInitAngle78   = -1.5707963;

// Пороги бленда профилей
static const double kBlendMin = 0.01;
static const double kBlendMax = 0.99;
// (double)0.05f и обратная к ней
static const double kCycleSwitchFrac  = 0.05000000074505806;
static const double kCycleSwitchScale = 19.99999970197678;
static const double kSunYawScale      = -6.2831852;
static const double kSunPitchScale    = 0.6283185200000001; // 6.2831852 * 0.1
static const double kEnvFogScale      = 0.06666666666666667;

static const char* const kReflRoadMaterial = "mat_refl_road";

// Найти блок по составному имени "<префикс><суффикс>". Буфер 32 байта: длинный префикс его
// переполняет.
template <class T = BlockSpace>
static T* FindKeyBlock(char* tmpKey, const char* prefix, const char* suffix) {
    strcpy(tmpKey, prefix);
    strcat(tmpKey, suffix);
    return BlockContainer::FindBlockByName<T>(nullptr, tmpKey);
}

// 0x5A73B0
TaskWeatherAndTime::TaskWeatherAndTime(TheGame* game, const char* sun, const char* moon, const char* rain, const char* fon, const char* sky)
    : Task(100, "weatherandtime") {
    // Шестой аргумент не читается
    (void)fon;

    mSunDirX     = 0.0f;
    mSunDirY     = 0.0f;
    mSunDirZ     = 0.0f;
    gWeatherTask = this;

    LoadWeatherProfiles(kWeatherIniFile);
    if (gFrameRenderer.IsDeferredLighting() && !gWeatherDeferred.IsDefault()) {
        gWeatherDeferred.ApplyToTables();
    }
    mWindSound = NamedResourceStorage::GetByName<Sound>("windSound");
    mTheGame   = game;

    char tmpKey[32];
    mSunKey      = FindKeyBlock(tmpKey, sun, "key");
    mSunLampKey  = FindKeyBlock<BlockLamp>(tmpKey, sun, "lamp");
    mSunSpaceKey = FindKeyBlock(tmpKey, sun, "space");
    mMoonKey     = FindKeyBlock(tmpKey, moon, "key");
    mMoonLampKey = FindKeyBlock<BlockLamp>(tmpKey, moon, "lamp");
    mRainKey     = FindKeyBlock(tmpKey, rain, "key");

    // Имя звука дождя собирается вторым strcpy в фиксированное смещение 4, а не strcat'ом: при
    // префиксе не из четырёх букв имя не совпадёт с "<rain>Sound".
    strcpy(tmpKey, rain);
    strcpy(&tmpKey[4], "Sound");
    mRainSound = NamedResourceStorage::GetByName<Sound>(tmpKey);

    mSkyEnvKey   = FindKeyBlock<BlockEnv>(tmpKey, sky, "env");
    mSkyLampKey  = FindKeyBlock<BlockLamp>(tmpKey, sky, "lamp");
    mSkyLamp1Key = FindKeyBlock<BlockLamp>(tmpKey, sky, "lamp1");
    // Лампы неба красят купол и облака; на сцену вокруг камеры их свет не рассчитан
    for (BlockLamp* const lamp : {mSkyLampKey, mSkyLamp1Key}) {
        if (lamp) {
            lamp->mKeepScoped = true;
        }
    }
    mSkySpaceKey = FindKeyBlock(tmpKey, sky, "space");

    char levelName[32];
    for (int32 i = 0; i < kIllumLevelCount; ++i) {
        sprintf(levelName, "ILLUM_LEVEL_%02d", i);
        mIllumBlocks[i]   = BlockContainer::FindBlockByName(nullptr, levelName);
        mIllumTimes[i][0] = gIllumLevelFractions[i] + kIllumOnBase;
        if (i >= kIllumLevelNoOffFrom) {
            mIllumTimes[i][1] = -1.0;
        } else {
            mIllumTimes[i][1] = gIllumLevelFractions[i] + kIllumOffBase;
        }
    }

    mDayTime      = 0.0;
    mTimeRate     = 24.0;
    mWeatherAngle = 0.0;
    mWeatherRate  = 1.0;

    mTheGame->mTaskManager.Add(this);
    Task::Activate(1);

    // Блик солнца на стекле.
    mLightOnGlass = new TaskLightOnGlass(mTheGame, kSunGlareYaw, kSunGlarePitch, sun, 8, 8);
    mLightOnGlass->Activate(1);

    // Грозовой таймер: 10 с между вспышками, громкость 0.3.
    mThunders = new TaskThunders(mTheGame, "flash", "thunderSound", 10.0, 0.3);
    mThunders->Activate(1);
    // Грозы запрещены сразу, разрешает их профиль погоды
    mThunders->mFlags |= TaskThunders::kFlagDisabled;

    mSwayAngle            = kInitAngle78;
    mWipers               = nullptr;
    mBaseLightB           = 1.0f;
    mBaseLightG           = 1.0f;
    mBaseLightR           = 1.0f;
    mWindStrength         = 0.0f;
    mRainIntensity        = 0.0f;
    mDemoCycle            = 0;
    mStateFlags           = 0;
    mSunIntensityOverride = 1.0f;
    mWeatherTarget        = 0.5f;
    mBackFileIndex        = 0;
    mDayBrightness        = 1.0f;
    mRainVolumeScale      = 1.0f;

    gWeatherCycleProfileNext = 0;
    gWeatherEnvProfileNext   = 0;
    gWeatherCycleProfile     = 0;
    gWeatherEnvProfile       = 0;
    gWeatherProfileBlend     = 1.0;
    gWeatherCycleWeight      = 1.0;
}

// 0x5A7370. Подчинёнными задачами (блик, гроза, дворники) владеет менеджер задач
TaskWeatherAndTime::~TaskWeatherAndTime() {
    gWeatherTask = nullptr;
    if (gTaskWeather == this) {
        gTaskWeather = nullptr;
    }
}

TaskWeatherAndTime::ProfileBlend TaskWeatherAndTime::GetProfileBlend() {
    ProfileBlend blend;
    blend.mEnvProfile       = gWeatherEnvProfile;
    blend.mEnvProfileNext   = gWeatherEnvProfileNext;
    blend.mCycleProfile     = gWeatherCycleProfile;
    blend.mCycleProfileNext = gWeatherCycleProfileNext;
    blend.mProfileBlend     = gWeatherProfileBlend;
    blend.mCycleWeight      = gWeatherCycleWeight;
    return blend;
}

void TaskWeatherAndTime::SetTimeAndWeather(double timeStart, double weatherStart, double timeRate, double weatherRate) {
    mDayTime      = timeStart;
    mTimeRate     = timeRate;
    mWeatherAngle = weatherStart * 6.2831852;
    mWeatherRate  = weatherRate;
}

void SetWeatherEnvMode(int32 mode, float weight) {
    gWeatherCycleWeight    = weight;
    gWeatherEnvProfileNext = mode;
    gWeatherEnvProfile     = mode;
}

// 0x5A9D40

// Порыв ветра - каждая третья полусекунда игрового времени
static bool IsWindGust(const TheGame* game) {
    return static_cast<int32>(game->mTimePassed * 0.5) % 3 == 0;
}

void TaskWeatherAndTime::Process() {
    const double hours = mDayTime - 2.0;
    mDayFraction       = hours;
    if (!(hours >= 0.0)) {
        mDayFraction = hours + 24.0;
    }
    // Умножение на округлённую 1/24, а не деление на 24
    mDayFraction = mDayFraction * 0.041666666666666664;
    mSunHeight   = std::sin(mDayFraction * 6.2831852 - 1.5707963) + 0.5;
    mCloudiness  = GetCloudiness(0.0);
    mBadWeather  = (mCloudiness - 0.5) * 2.0;
    if (!(mBadWeather >= 0.0)) {
        mBadWeather = 0.0;
    }
    mSunHeightEnv = mSunHeight;
    SetEnv();
    RunTrace("after set_env()\n");
    SetPuddle();
    RunTrace("after set_puddle()\n");

    if (mDemoCycle != 0) {
        const double dt = mTheGame->mGlobalRate;
        switch (gWeatherDemoStage) {
            case 0:
                mWeatherAngle = 0.0;
                mDayTime += dt * 24.0 / (mTimeRate * 3600.0);
                if (mDayTime > 24.0) {
                    ++gWeatherDemoStage;
                }
                break;
            case 1:
                mWeatherAngle = 1.5707963;
                mDayTime += dt * 24.0 / (mTimeRate * 3600.0);
                if (mDayTime > 24.0) {
                    ++gWeatherDemoStage;
                }
                break;
            case 2:
                mWeatherAngle = 3.1415926;
                mDayTime += dt * 24.0 / (mTimeRate * 3600.0);
                if (mDayTime > 24.0) {
                    ++gWeatherDemoStage;
                    mWeatherAngle = 0.0;
                }
                break;
            case 3:
                mDayTime = 2.0;
                mWeatherAngle += dt * 6.2831852 / (mWeatherRate * 3600.0);
                if (mWeatherAngle > 6.2831852) {
                    ++gWeatherDemoStage;
                }
                break;
            case 4:
                mDayTime = 6.0;
                mWeatherAngle += dt * 6.2831852 / (mWeatherRate * 3600.0);
                if (mWeatherAngle > 6.2831852) {
                    ++gWeatherDemoStage;
                }
                break;
            case 5:
                mDayTime = 14.0;
                mWeatherAngle += dt * 6.2831852 / (mWeatherRate * 3600.0);
                if (mWeatherAngle > 6.2831852) {
                    ++gWeatherDemoStage;
                }
                break;
            case 6:
                mDayTime = 22.0;
                mWeatherAngle += dt * 6.2831852 / (mWeatherRate * 3600.0);
                if (mWeatherAngle > 6.2831852) {
                    gWeatherDemoStage = 0;
                    mDayTime          = 0.0;
                }
                break;
        }
    } else if (!(mStateFlags & kStateClockStopped)) {
        const double dt         = mTheGame->mGlobalRate;
        const double weatherDiv = mWeatherRate * 3600.0;
        mDayTime += dt * 24.0 / (mTimeRate * 3600.0);
        if (!mWeatherCycleLocked) {
            mWeatherAngle += dt * 6.2831852 / weatherDiv;
            // 0.17543859649122806 == 1.0 / 5.7
            mSwayAngle += dt * 6.2831852 / weatherDiv * 0.17543859649122806;
        }
    }

    while (mWeatherAngle > 6.2831852) {
        mWeatherAngle -= 6.2831852;
    }
    while (mSwayAngle > 6.2831852) {
        mSwayAngle -= 6.2831852;
    }
    while (mDayTime > 24.0) {
        mDayTime -= 24.0;
    }

    // 3.1415926 / 3.6 и 3.1415926 / 7.2
    if (mSkySpaceKey) {
        Matrix rot = Matrix::RotationY(static_cast<float>(mCloudiness * 0.8726646111111112 - 0.4363323055555556));
        SetBlockSpaceMatrix(mSkySpaceKey, BlockSpace::kMatrixSet, &rot);
    }

    if (mCloudiness > 0.7) {
        mWindStrength = IsWindGust(mTheGame) ? 4.0f : 2.0f;
    } else if (mCloudiness > 0.65 || mCloudiness > 0.2) {
        // 80.00000000000011 == 4.0 / (0.7 - 0.65), 13.333333333333334 == 40.0 / 3. Порыв умножает
        // неокруглённое значение
        const double wind = (mCloudiness > 0.65) ? 6.0 - (mCloudiness - 0.65) * 80.00000000000011
                                                 : (mCloudiness - 0.2) * 13.333333333333334;
        mWindStrength     = IsWindGust(mTheGame) ? static_cast<float>(wind * 3.0) : static_cast<float>(wind);
    } else {
        mWindStrength = 0.0f;
    }
    RunTrace("after windp=\n");

    double windVolume = mCloudiness * 0.25;
    if (!(windVolume >= 0.1)) {
        windVolume = 0.0;
    } else {
        windVolume = (windVolume - 0.1) * 2.0;
    }
    if (gWeatherNoThunder != 0 && windVolume > gWeatherCycleWeight) {
        windVolume = gWeatherCycleWeight;
    }
    if (mWindSound) {
        const float volume = static_cast<float>(windVolume * gAudioSettings.ambience);
        mWindSound->UpdateSoundVoice(volume, volume, 0);
    }

    if (mCloudiness > 0.7) {
        // Включение - без проверки mRainKey на null, выключение - с проверкой
        BlockRef::SetActiveList(mRainKey, 1);
        if (mRainSound) {
            double rainVolume = (mCloudiness - 0.7) * mRainVolumeScale;
            if (gWeatherNoThunder != 0 && rainVolume > gWeatherCycleWeight) {
                rainVolume = gWeatherCycleWeight;
            }
            const float volume = static_cast<float>(rainVolume * gAudioSettings.ambience);
            mRainSound->UpdateSoundVoice(volume, volume, 0);
        }
    } else if (mRainKey) {
        BlockRef::SetActiveList(mRainKey, 0);
    }
    AddNodeToManager(1);
}

// 0x5A8920
void TaskWeatherAndTime::SetPuddle() {
    // Лужи отстают от непогоды: сила берётся со сдвигом назад по углу погоды
    double lag = 0.0;
    if (mWeatherAngle > 1.5707963) {
        if (!(mWeatherAngle >= 2.356194472351742)) {
            lag = mWeatherAngle - 1.5707963;
        } else {
            lag = 0.78539815;
        }
    }
    // 3.333333333333333 == 1.0 / (1.0 - 0.7)
    const double rain = (GetCloudiness(-lag) - 0.7) * 3.333333333333333;
    mRainIntensity    = static_cast<float>(rain);
    if (!(rain >= 0.0)) {
        mRainIntensity = 0.0f;
    }
    if (mRainIntensity > 1.0f) {
        mRainIntensity = 1.0f;
    }
    mRainIntensity = static_cast<float>(std::sqrt(static_cast<double>(mRainIntensity)));

    TheGame* const game = mTheGame;
    if (game->mTaskManager.mTickCount % 4 != 1) {
        return;
    }
    BackgroundModuleLoad* const loader = game->mBackgroundLoader;
    if (loader && loader->mPendingModuleName) {
        return;
    }

    for (GameModule* module = game->mGameModules; module; module = static_cast<GameModule*>(module->mNext)) {
        for (int32 i = 0; i < 6; ++i) {
            const int32 matIndex = module->mRoadSurfaceMat[i];
            if (matIndex) {
                module->mMaterials[matIndex].mColorId = 4;
            }
        }
        // Результат не используется
        NamedResourceStorage::GetByName(kReflRoadMaterial);
        for (int32 j = 0; j < module->mMaterialCount; ++j) {
            Material* const mat = &module->mMaterials[j];
            if (strcmp(mat->mName, kReflRoadMaterial) != 0 || !mat || !mat->mTexture) {
                continue;
            }
            mat->mReflection = static_cast<float>(mRainIntensity * 0.2);
        }
    }

    GraphicsPalette* const palette = game->pGraphicsData->GetPalette();
    if (!palette) {
        return;
    }
    // Произведение остаётся double
    double wet = static_cast<double>(mRainIntensity) * 3.0;
    if (wet > 1.0) {
        wet = 1.0;
    }
    const uint8 shade     = static_cast<uint8>(static_cast<int32>((1.0 - wet * 0.3333333333333333) * 255.0));
    palette->mColors[4].r = shade;
    palette->mColors[4].g = shade;
    palette->mColors[4].b = shade;
}

// SetEnv и его помощники

// 0x5A8CB0 - out = a * t + b * (1 - t), t зажат в [0, 1]. out может совпадать с b: каждая
// компонента читается до записи
static void LerpColor(const float* a, const float* b, float t, float* out) {
    double k = t;
    // NaN уходит в 0
    if (k > 1.0f) {
        k = 1.0f;
    } else if (!(k >= 0.0f)) {
        k = 0.0f;
    }
    for (int32 i = 0; i < 3; ++i) {
        out[i] = static_cast<float>(k * a[i] + (1.0 - k) * b[i]);
    }
}

// 0x5A8BA0 - три ключа по высоте солнца y: c0 в x, c1 посередине, c2 в z
static void LerpSunKeys(const float* c0, const float* c1, const float* c2, float x, float y, float z, float* out) {
    const double mid = (static_cast<double>(x) + z) * 0.5f;
    if (y > z) {
        out[0] = c2[0];
        out[1] = c2[1];
        out[2] = c2[2];
        return;
    }
    if (!(y >= x)) {
        out[0] = c0[0];
        out[1] = c0[1];
        out[2] = c0[2];
        return;
    }
    if (y > mid) {
        const double u = (y - mid) / (z - mid);
        for (int32 i = 0; i < 3; ++i) {
            out[i] = static_cast<float>((1.0 - u) * c1[i] + u * c2[i]);
        }
    } else {
        const double v = (mid - y) / (mid - x);
        for (int32 i = 0; i < 3; ++i) {
            out[i] = static_cast<float>(v * c0[i] + (1.0 - v) * c1[i]);
        }
    }
}

// 0x5A8D20 - цвет одного профиля: ночь / рассвет-или-закат / день по высоте
// солнца отдельно для плохой и хорошей погоды, затем бленд по bad. narrow = 1
// (только лампа солнца) сужает окно ключей
static void GetProfileColor(float sunHeight, float dayFrac, float bad, float* out, const float (*row)[3], int32 narrow) {
    double lo = -0.2;
    double hi = 0.2;
    if (narrow == 1) {
        lo = 0.0;
        hi = 0.05;
    }
    int32 twilight = kWeatherBadSrise;
    if (dayFrac > 0.5) {
        twilight = kWeatherBadSset;
    }
    // Оба ключа роняются во float - их кладут в слоты аргументов
    const float x = static_cast<float>(lo);
    const float z = static_cast<float>(hi);
    float badColor[3];
    float goodColor[3];
    LerpSunKeys(row[kWeatherBadNight], row[twilight], row[kWeatherBadDay], x, sunHeight, z, badColor);
    LerpSunKeys(row[kWeatherGoodNight], row[twilight + 4], row[kWeatherGoodDay], x, sunHeight, z, goodColor);
    LerpColor(badColor, goodColor, bad, out);
}

// 0x5A8E10 - цвет из таблицы, билинейно по четвёрке профилей
static void BlendWeatherColor(float sunHeight, float dayFrac, float bad, float* outR, float* outG, float* outB, const WeatherRgbTable& table, int32 narrow) {
    float cur[3];
    float next[3];
    float tmp[3];
    if (!(gWeatherCycleWeight >= kBlendMin)) {
        if (!(gWeatherProfileBlend >= kBlendMin)) {
            GetProfileColor(sunHeight, dayFrac, bad, cur, table[gWeatherEnvProfile], narrow);
        } else if (!(gWeatherProfileBlend >= kBlendMax)) {
            GetProfileColor(sunHeight, dayFrac, bad, cur, table[gWeatherEnvProfile], narrow);
            GetProfileColor(sunHeight, dayFrac, bad, next, table[gWeatherEnvProfileNext], narrow);
            LerpColor(next, cur, static_cast<float>(gWeatherProfileBlend), cur);
        } else {
            GetProfileColor(sunHeight, dayFrac, bad, cur, table[gWeatherEnvProfileNext], narrow);
        }
    } else if (!(gWeatherCycleWeight >= kBlendMax)) {
        if (!(gWeatherProfileBlend >= kBlendMin)) {
            GetProfileColor(sunHeight, dayFrac, bad, cur, table[gWeatherEnvProfile], narrow);
            GetProfileColor(sunHeight, dayFrac, bad, next, table[gWeatherCycleProfile], narrow);
        } else if (!(gWeatherProfileBlend >= kBlendMax)) {
            GetProfileColor(sunHeight, dayFrac, bad, cur, table[gWeatherEnvProfile], narrow);
            GetProfileColor(sunHeight, dayFrac, bad, next, table[gWeatherEnvProfileNext], narrow);
            LerpColor(next, cur, static_cast<float>(gWeatherProfileBlend), cur);
            GetProfileColor(sunHeight, dayFrac, bad, next, table[gWeatherCycleProfile], narrow);
            GetProfileColor(sunHeight, dayFrac, bad, tmp, table[gWeatherCycleProfileNext], narrow);
            LerpColor(tmp, next, static_cast<float>(gWeatherProfileBlend), next);
        } else {
            GetProfileColor(sunHeight, dayFrac, bad, cur, table[gWeatherEnvProfileNext], narrow);
            GetProfileColor(sunHeight, dayFrac, bad, next, table[gWeatherCycleProfileNext], narrow);
        }
        LerpColor(next, cur, static_cast<float>(gWeatherCycleWeight), cur);
    } else {
        if (!(gWeatherProfileBlend >= kBlendMin)) {
            GetProfileColor(sunHeight, dayFrac, bad, cur, table[gWeatherCycleProfile], narrow);
        } else if (!(gWeatherProfileBlend >= kBlendMax)) {
            GetProfileColor(sunHeight, dayFrac, bad, cur, table[gWeatherCycleProfile], narrow);
            GetProfileColor(sunHeight, dayFrac, bad, next, table[gWeatherCycleProfileNext], narrow);
            LerpColor(next, cur, static_cast<float>(gWeatherProfileBlend), cur);
        } else {
            GetProfileColor(sunHeight, dayFrac, bad, cur, table[gWeatherCycleProfileNext], narrow);
        }
    }
    *outR = cur[0];
    *outG = cur[1];
    *outB = cur[2];
}

// 0x5A9160 (double в st0) - скаляр одного профиля: ночь/день по треугольнику
// доли суток (пик в полдень), бленд по bad
static double GetProfileScalar(float dayFrac, float bad, const float* row) {
    double s = static_cast<double>(dayFrac) + dayFrac;
    if (s > 1.0f) {
        s = 2.0f - s;
    }
    const double night = (1.0 - bad) * row[kWeatherScalarGoodNight] + bad * row[kWeatherScalarBadNight];
    const double day   = (1.0 - bad) * row[kWeatherScalarGoodDay] + bad * row[kWeatherScalarBadDay];
    return night * (1.0 - s) + day * s;
}

// 0x5A91C0 - скаляр из таблицы, билинейно по четвёрке профилей. Промежуточные результаты
// округляются до float
static double BlendWeatherScalar(float dayFrac, float bad, const WeatherScalarTable& table) {
    const double pb = gWeatherProfileBlend;
    const double cw = gWeatherCycleWeight;
    if (!(cw >= kBlendMin)) {
        if (!(pb >= kBlendMin)) {
            return GetProfileScalar(dayFrac, bad, table[gWeatherEnvProfile]);
        }
        if (!(pb >= kBlendMax)) {
            const float a  = static_cast<float>(GetProfileScalar(dayFrac, bad, table[gWeatherEnvProfile]));
            const double b = GetProfileScalar(dayFrac, bad, table[gWeatherEnvProfileNext]);
            return (1.0 - pb) * a + b * pb;
        }
        return GetProfileScalar(dayFrac, bad, table[gWeatherEnvProfileNext]);
    }
    if (!(cw >= kBlendMax)) {
        if (!(pb >= kBlendMin)) {
            const float a  = static_cast<float>(GetProfileScalar(dayFrac, bad, table[gWeatherEnvProfile]));
            const double b = GetProfileScalar(dayFrac, bad, table[gWeatherCycleProfile]);
            return (1.0 - cw) * a + b * cw;
        }
        if (!(pb >= kBlendMax)) {
            const float a      = static_cast<float>(GetProfileScalar(dayFrac, bad, table[gWeatherEnvProfile]));
            const double b     = GetProfileScalar(dayFrac, bad, table[gWeatherEnvProfileNext]);
            const float env    = static_cast<float>((1.0 - pb) * a + b * pb);
            const float c      = static_cast<float>(GetProfileScalar(dayFrac, bad, table[gWeatherCycleProfile]));
            const double d     = GetProfileScalar(dayFrac, bad, table[gWeatherCycleProfileNext]);
            const double cycle = (1.0 - pb) * c + d * pb;
            return cycle * cw + (1.0 - cw) * env;
        }
        const float a  = static_cast<float>(GetProfileScalar(dayFrac, bad, table[gWeatherEnvProfileNext]));
        const double b = GetProfileScalar(dayFrac, bad, table[gWeatherCycleProfileNext]);
        return (1.0 - cw) * a + b * cw;
    }
    if (!(pb >= kBlendMin)) {
        return GetProfileScalar(dayFrac, bad, table[gWeatherCycleProfile]);
    }
    if (!(pb >= kBlendMax)) {
        const float a  = static_cast<float>(GetProfileScalar(dayFrac, bad, table[gWeatherCycleProfile]));
        const double b = GetProfileScalar(dayFrac, bad, table[gWeatherCycleProfileNext]);
        return (1.0 - pb) * a + b * pb;
    }
    return GetProfileScalar(dayFrac, bad, table[gWeatherCycleProfileNext]);
}

// 0x5AA3B0 - серый ARGB по яркости дня и копия силы ветра
static void SetIllumColorAndWind(double brightness, double wind) {
    const uint32 gray = static_cast<uint32>(static_cast<int32>(brightness * 255.0));
    gWeatherWindCopy  = wind;
    // Старшие биты gray не маскируются: при яркости > 1 перетекают в соседние каналы
    gIllumColor = ((((gray | 0xFFFFFF00u) << 8) | gray) << 8) | gray;
}

void TaskWeatherAndTime::SetEnv() {
    RoomRenderParams* const params = mTheGame->mIniParams;

    // Явления берутся у следующего профиля: цикла, если он почти полностью в силе
    const int32 flags = gWeatherFlags[(gWeatherCycleWeight > 0.95) ? gWeatherCycleProfileNext : gWeatherEnvProfileNext];
    if (!(flags & kWeatherFlagRain) && mWipers) {
        mWipers->SetFlags(mWipers->GetFlags() & ~(TaskWipersBase::kWipersRain | TaskWipersBase::kWipersRainNode));
    }
    // mThunders разыменовывается без проверки
    if (mCloudiness >= 0.8 && (flags & kWeatherFlagThund)) {
        mThunders->mFlags &= ~TaskThunders::kFlagDisabled;
    } else {
        mThunders->mFlags |= TaskThunders::kFlagDisabled;
    }
    gWeatherNoThunder = (~flags & kWeatherFlagThund) >> 2;

    // Смена профиля суточного цикла - первые 5% суток
    if (!(mDayFraction >= kCycleSwitchFrac)) {
        gWeatherCycleProfileNext = (gWeatherCycleProfile + 1) % 4;
        gWeatherProfileBlend     = mDayFraction * kCycleSwitchScale;
    } else {
        gWeatherProfileBlend = 1.0;
        gWeatherCycleProfile = gWeatherCycleProfileNext;
    }

    const float sunHeight = static_cast<float>(mSunHeightEnv);
    const float dayFrac   = static_cast<float>(mDayFraction);
    const float bad       = static_cast<float>(mBadWeather);

    float skyR;
    float skyG;
    float skyB;
    BlendWeatherColor(sunHeight, dayFrac, bad, &skyR, &skyG, &skyB, gWeatherSkyAmb, 0);
    BlendWeatherColor(sunHeight, dayFrac, bad, &mBaseLightR, &mBaseLightG, &mBaseLightB, gWeatherEnvAmb, 0);

    // Вспышка молнии мигает с частотой 5 Гц
    if ((mThunders->mFlags & TaskThunders::kFlagFlashActive) && static_cast<int32>(mTheGame->mTimePassed * 5.0) % 2 == 0) {
        mBaseLightR = 0.9f;
        skyR        = 0.9f;
        mBaseLightG = 1.0f;
        skyG        = 1.0f;
        mBaseLightB = 1.0f;
        skyB        = 1.0f;
    }

    params->mAmbientR = mBaseLightR;
    params->mAmbientG = mBaseLightG;
    params->mAmbientB = mBaseLightB;
    params->mFogMode  = 8;
    params->mFogFar   = BlendWeatherScalar(dayFrac, bad, gWeatherFogFar);
    params->mFogNear  = BlendWeatherScalar(dayFrac, bad, gWeatherFogNear);
    params->mFarPlane = BlendWeatherScalar(dayFrac, bad, gWeatherFrpl) * params->mFogFar;

    if (mSkyEnvKey) {
        mSkyEnvKey->mAmbientR      = skyR;
        mSkyEnvKey->mAmbientG      = skyG;
        mSkyEnvKey->mAmbientB      = skyB;
        mSkyEnvKey->mFogStart      = params->mFogNear * kEnvFogScale;
        mSkyEnvKey->mFogEnd        = params->mFogFar * kEnvFogScale;
        mSkyEnvKey->mFogColorIndex = 8;

        double fogBad = mBadWeather + mBadWeather;
        if (fogBad > 1.0) {
            fogBad = 1.0;
        }
        float fogR;
        float fogG;
        float fogB;
        BlendWeatherColor(sunHeight, dayFrac, static_cast<float>(fogBad), &fogR, &fogG, &fogB, gWeatherFog, 0);

        // Цвет тумана уходит в палитру базового модуля
        const int32 fogIndex = mSkyEnvKey->mFogColorIndex;
        if (fogIndex >= 0) {
            GraphicsPalette** const palettes = mTheGame->mGameModules->mPaletteTextures;
            if (palettes && palettes[0]) {
                // Произведение в double: во float 255 * 0.99999994 округлилось бы до 255
                palettes[0]->mColors[fogIndex].r = static_cast<uint8>(static_cast<int32>(static_cast<double>(fogR) * 255.0f));
                palettes[0]->mColors[fogIndex].g = static_cast<uint8>(static_cast<int32>(static_cast<double>(fogG) * 255.0f));
                palettes[0]->mColors[fogIndex].b = static_cast<uint8>(static_cast<int32>(static_cast<double>(fogB) * 255.0f));
            }
        }
    }

    float r;
    float g;
    float b;
    if (mSunLampKey) {
        BlendWeatherColor(sunHeight, dayFrac, bad, &r, &g, &b, gWeatherSunEnv, 1);
        mSunLampKey->mLight.mIntensity = 1.0f;
        mSunLampKey->mLight.mColorR    = r;
        mSunLampKey->mLight.mColorG    = g;
        mSunLampKey->mLight.mColorB    = b;
        mSunLampKey->mEmitsLight       = (static_cast<double>(r) + g + b >= 0.01) ? 1 : 0;
    }
    if (mSkyLampKey) {
        BlendWeatherColor(sunHeight, dayFrac, bad, &r, &g, &b, gWeatherSunSky, 0);
        mSkyLampKey->mLight.mIntensity = 1.0f;
        mSkyLampKey->mLight.mColorR    = r;
        mSkyLampKey->mLight.mColorG    = g;
        mSkyLampKey->mLight.mColorB    = b;
    }
    if (mSkyLamp1Key) {
        BlendWeatherColor(sunHeight, dayFrac, bad, &r, &g, &b, gWeatherSunCld, 0);
        mSkyLamp1Key->mLight.mIntensity = 1.0f;
        mSkyLamp1Key->mLight.mColorR    = r;
        mSkyLamp1Key->mLight.mColorG    = g;
        mSkyLamp1Key->mLight.mColorB    = b;
    }
    if (mMoonLampKey) {
        BlendWeatherColor(sunHeight, dayFrac, bad, &r, &g, &b, gWeatherMoon, 0);
        mMoonLampKey->mLight.mIntensity = 1.0f;
        mMoonLampKey->mLight.mColorR    = r;
        mMoonLampKey->mLight.mColorG    = g;
        mMoonLampKey->mLight.mColorB    = b;
        mMoonLampKey->mEmitsLight       = (static_cast<double>(r) + g + b >= 0.01) ? 1 : 0;
    }
    if (mSunLampKey) {
        if ((mStateFlags & kStateNoSun) && (mStateFlags & kStateSunOverride)) {
            mSunLampKey->mLight.mIntensity = mSunIntensityOverride;
        } else {
            mSunLampKey->mLight.mIntensity = 1.0f;
        }
    }

    if (mLightOnGlass) {
        if (mSunHeightEnv > 0.2 && !(mCloudiness >= 0.2) && !(mStateFlags & kStateNoGlare)) {
            mLightOnGlass->mFlags &= ~TaskLightOnGlass::kFlagInvertGate;
        } else {
            mLightOnGlass->mFlags |= TaskLightOnGlass::kFlagInvertGate;
        }
        const double yaw   = mDayFraction * kSunYawScale;
        const double pitch = mSunHeight * kSunPitchScale;
        mLightOnGlass->SetAngles(yaw, pitch, 0);
        mSunDirX = static_cast<float>(std::cos(yaw) * std::cos(pitch));
        mSunDirY = static_cast<float>(std::sin(yaw) * std::cos(pitch));
        mSunDirZ = static_cast<float>(std::sin(pitch));
    }

    mStateFlags &= ~kStateSunMask;
    if (!(flags & kWeatherFlagSun)) {
        if (mLightOnGlass) {
            mLightOnGlass->mFlags |= TaskLightOnGlass::kFlagInvertGate;
        }
        mStateFlags |= kStateNoSun;
    }
    mTheGame->mIniParams->mBackFile = mBackFileIndex;

    // Лампы солнца и луны разыменовываются без проверки
    const LightData& sun    = mSunLampKey->mLight;
    const LightData& moon   = mMoonLampKey->mLight;
    const double brightness = (sun.mColorR * 0.3 + sun.mColorB * 0.11 + sun.mColorG * 0.59) + (moon.mColorR * 0.3 + moon.mColorB * 0.11 + moon.mColorG * 0.59) + (mBaseLightG * 0.59 + mBaseLightR * 0.3 + mBaseLightB * 0.11);
    mDayBrightness          = static_cast<float>(brightness);
    // Сравнивается неокруглённая сумма
    if (brightness > 1.0f) {
        mDayBrightness = 1.0f;
    }
    SetIllumColorAndWind(mDayBrightness, mWindStrength);

    for (int32 i = 0; i < kIllumLevelCount; ++i) {
        BlockBase* const block = mIllumBlocks[i];
        if (!block) {
            continue;
        }
        const double onTime  = mIllumTimes[i][0];
        const double offTime = mIllumTimes[i][1];
        int32 active;
        if (i < kIllumLevelNoOffFrom) {
            active = ((mDayTime > onTime && !(mDayTime >= offTime)) || (!(onTime - kIllumWindow >= mDayTime) && offTime - kIllumWindow > mDayTime))
                         ? 1
                         : 0;
        } else {
            active = (mDayTime > onTime || onTime - kIllumWindow > mDayTime) ? 1 : 0;
        }
        BlockRef::SetActiveList(block, active);
    }
}
