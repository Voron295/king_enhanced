#include "game/tasks/viewer/Viewer.h"

#include "audio/AudioDevSettings.h"
#include "audio/AudioSettings.h"
#include "audio/Doppler.h"
#include "audio/Sound.h"
#include "core/GameClock.h"
#include "core/KingRand.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRef.h"
#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/core/TheGame.h"
#include "game/items/MovingBox.h"
#include "game/tasks/viewer/ListenerSpace.h"
#include "game/tasks/viewer/ViewerSounds.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/tech/TechData.h"
#include "input/InputDevices.h"
#include "input/InputManager.h"
#include "io/GamepadRumble.h"
#include "math/EngineAxes.h"

#include <algorithm>
#include <cmath>

// 0x678780 - задержка повтора шипения pss2 после остановки
static const float gAirBrakeRepeatDelay = 1.0f;

void Viewer::MakeSounds() {
    Vehicle* const veh = mAttachedVehicle;
    gListenerSpace.Update(veh, mGameInstance->mGlobalRate);
    if (!veh) {
        return;
    }
    UpdateAntiRadar(veh);
    // Сигнал радара покадровый
    veh->mRadarSignal = 0.0f;

    const Matrix& vehPose   = veh->GetTask()->mBoxPosMatrix;
    const Vector3 enginePos = mCameraWorldMatrixInv.TransformPoint(vehPose.TransformPoint(gWorldFront - gWorldUp));
    const Vector3 vehPos    = mCameraWorldMatrixInv.TransformPoint(vehPose.pos);
    const float frameDt     = (float)mGameInstance->mGlobalRate;
    const float invFrameDt  = 1.0f / frameDt;

    PlayEngineEvents(veh, enginePos);
    PlayNeighbourSounds(veh);
    UpdateEngineSounds(veh, enginePos, frameDt);
    UpdateBrakeSound(veh, vehPos);

    CarVBase* const car = veh->mCarData;
    if (!car) {
        return;
    }
    const int32 ffbGate = UpdateFfbPause(car);
    UpdateSteeringFfb(veh, car, ffbGate, invFrameDt);
    UpdateStonesAndOffRoad(car, ffbGate, vehPos);
    UpdateHorn(car, vehPos);
    const int32 anyImpact = DebounceImpactRing(veh);
    const int32 bounced   = UpdateBounceFfb(veh, ffbGate, anyImpact);
    DumpFfbState(bounced);
    gGamepadRumble.Update(gInputDevicesReady && mFfbActive && ffbGate);
    UpdateSqueak(veh);
    PlayImpactSounds(veh);
    UpdateAirBrakes(veh, car, enginePos);
}

// Прибор антирадара: mResponseCurves[Vehicle::kCurveAntiRadar].mIndex - признак установленного апгрейда,
// mRadarSignal - уровень сигнала радара (пишет PassCar::Process).
void Viewer::UpdateAntiRadar(Vehicle* veh) {
    if (!veh->mResponseCurves[Vehicle::kCurveAntiRadar].mIndex) {
        BlockRef::SetActiveList(mAntiRadarKey, 0);
        return;
    }
    BlockRef::SetActiveList(mAntiRadarKey, 1);
    // Сигнал <= 0 и NaN гасят лампу
    if (!(veh->mRadarSignal > 0.0f)) {
        BlockRef::SetActiveList(mAntiRadarLampKey, 0);
        return;
    }
    double level = veh->mRadarSignal;
    if (!(level >= 0.0f)) {
        level = 0.0;
    } else if (level > 1.0f) {
        level = 1.0;
    }
    int32 brightness = 1 - (int32)(level * -3.0f);
    if (brightness > 3) {
        brightness = 3;
    } else if (brightness < 1) {
        brightness = 1;
    }

    const int32 tick = gTheGame->mTaskManager.mTickCount;
    if (tick >= mAntiRadarBlinkStart + mAntiRadarBlinkPeriod) {
        mAntiRadarBlinkStart     = tick;
        const float blinkSeconds = (float)(1.0f / (level * 5.0f + 2.0f));
        mAntiRadarBlinkPeriod    = (int32)(blinkSeconds / GetClampedFrameDt());
    }
    const float volume   = mCameraMode != kCameraCab ? 0.5f : 1.0f;
    const int32 litUntil = mAntiRadarBlinkStart + mAntiRadarBlinkPeriod / 2;
    const bool lit       = (mAntiRadarBlinkPeriod & 1) ? tick <= litUntil : tick < litUntil;
    if (lit) {
        UpdateSoundWithMenuVolume(gViewerSounds.mAntiRadar, volume);
        BlockRef::SetActiveList(mAntiRadarLampKey, brightness);
    } else {
        BlockRef::SetActiveList(mAntiRadarLampKey, 0);
    }
}

// Разовые события звукового состояния машины: переключение передачи (с защёлкой),
// стравливание воздуха, скрежет КПП.
void Viewer::PlayEngineEvents(Vehicle* veh, const Vector3& enginePos) {
    auto play = [&](Sound* sound, float volume) {
        if (mCameraMode != kCameraCab) {
            PlayEngineSoundAt(sound, 5.0f, volume, &enginePos);
        } else {
            PlayEngineSound(sound, volume);
        }
    };
    if (veh->mIsShiftingGear) {
        if (!gGearSoundLatch) {
            play(gViewerSounds.mGear, veh->mIsAutoGearbox ? 0.3f : 0.5f);
            gGearSoundLatch = 1;
        }
    } else {
        gGearSoundLatch = 0;
    }
    if (veh->mTirePunctureEvent) {
        play(gViewerSounds.mPss1, 1.0f);
    }
    if (veh->mBreakdownEvent) {
        play(gViewerSounds.mKriak, 2.0f);
    }
}

// Доля оборотов двигателя от красной черты тахометра
static double EngineRpmRatio(const Vehicle* veh) {
    return (double)veh->mDashRpm / veh->mDashRedlineRpm;
}

// Двигатель машины заглушен по снимку приборов; без снимка состояние неизвестно, не "выключен"
static bool IsEngineOff(const Vehicle* car) {
    return car->mDashSnapshotValid && car->mDashEngineState == CarVBase::kEngineOff;
}

// Соседние машины из контактных слотов бокса: вертолёт отдельным звуком, две
// ближайшие чужие машины (не прицепы) - звуком extcar, каждая своим голосом.
void Viewer::PlayNeighbourSounds(Vehicle* veh) {
    auto asVehicle = [](MovingItem* item) -> Vehicle* {
        if (!item || item->mShapeKind != MovingItem::kShapeBox || static_cast<MovingBox*>(item)->mBoxKind != MovingBox::kBoxKindVehicle) {
            return nullptr;
        }
        return static_cast<Vehicle*>(static_cast<MovingBox*>(item));
    };

    Vehicle* heli = nullptr;
    Vehicle* car1 = nullptr;
    Vehicle* car2 = nullptr;
    for (int32 i = 0; i < 6; ++i) {
        MovingItem* const item = veh->GetTask()->mNeighbours[i];
        if (!heli) {
            Vehicle* const v = asVehicle(item);
            if (v && v->mCarClass == kTechClassHelicopters) {
                heli = v;
            }
        }
        Vehicle* const v = asVehicle(item);
        if (!v || v->mCarClass == kTechClassSemiTrailers || v->mCarClass == kTechClassTrailers || v == heli) {
            continue;
        }
        // Заглушенная машина молчит: голос достаётся следующей
        if (gAudioSettings.engineLoad && IsEngineOff(v)) {
            continue;
        }
        if (!car1) {
            car1 = v;
        } else {
            car2 = v;
            break;
        }
    }

    if (heli) {
        const Vector3 pos = mCameraWorldMatrixInv.TransformPoint(heli->GetTask()->mBoxPosMatrix.pos);
        UpdateSoundEffectAt(gViewerSounds.mHelicopter, 5.0f, 2.0f, &pos);
    }
    if (!car1) {
        mExtCarVoiceOwners[0] = nullptr;
        mExtCarVoiceOwners[1] = nullptr;
        ReleaseExtCarVoices();
        return;
    }

    // Вес машины - гейт её голоса; спад громкости - по расстоянию до машины
    const double kMinWeight = 0.001;
    auto weightAt           = [](Vehicle* v, const Vector3& p) {
        return 16.0 / p.LengthSq() * v->GetTask()->mBoxMass * 0.00025;
    };
    struct Voiced {
        Vehicle* car;
        Vector3 pos;
    };
    Voiced voiced[2] {};
    int32 voicedCount = 0;
    // Вторая машина без тягачей - условие оригинала
    const bool car1Class = car1->mCarClass == kTechClassCars || car1->mCarClass == kTechClassLorries || car1->mCarClass == kTechClassTractors;
    const bool car2Class = car2 && (car2->mCarClass == kTechClassCars || car2->mCarClass == kTechClassLorries);
    for (Vehicle* const car : {car1Class ? car1 : nullptr, car2Class ? car2 : nullptr}) {
        if (!car) {
            continue;
        }
        const Vector3 pos = mCameraWorldMatrixInv.TransformPoint(car->GetTask()->mBoxPosMatrix.pos);
        // Только упорядоченное >
        if (weightAt(car, pos) > kMinWeight) {
            voiced[voicedCount++] = {car, pos};
        }
    }

    // Каждая машина звучит своим голосом в своей точке и держит его, пока остаётся среди двух
    // ближайших; голос без машины снимает уборка устаревших голосов
    Sound* const voices[2]   = {gViewerSounds.mExtCar, gViewerSounds.mExtCarSecond.get()};
    const Vehicle* owners[2] = {};
    bool placed[2]           = {};
    for (int32 k = 0; k < 2; ++k) {
        for (int32 i = 0; i < voicedCount; ++i) {
            if (!placed[i] && voiced[i].car == mExtCarVoiceOwners[k]) {
                owners[k] = voiced[i].car;
                placed[i] = true;
                UpdateSoundEffectAt(voices[k], 5.0f, UpdateExtCarLevel(k, voiced[i].car), &voiced[i].pos);
                UpdateExtCarPitch(k, veh, voiced[i].car, voiced[i].pos, false);
            }
        }
    }
    for (int32 i = 0; i < voicedCount; ++i) {
        const int32 k = owners[0] ? 1 : 0;
        if (!placed[i] && !owners[k]) {
            owners[k] = voiced[i].car;
            placed[i] = true;
            UpdateSoundEffectAt(voices[k], 5.0f, UpdateExtCarLevel(k, voiced[i].car), &voiced[i].pos);
            UpdateExtCarPitch(k, veh, voiced[i].car, voiced[i].pos, true);
        }
    }
    mExtCarVoiceOwners[0] = owners[0];
    mExtCarVoiceOwners[1] = owners[1];
    ReleaseExtCarVoices();
}

// Голос без машины возвращается на частоту оригинала: без голоса чужой машины тот же Sound играет
// вертолёт, и он не должен остаться на высоте последней машины
void Viewer::ReleaseExtCarVoices() {
    for (int32 k = 0; k < 2; ++k) {
        Sound* const voice = k == 0 ? gViewerSounds.mExtCar : gViewerSounds.mExtCarSecond.get();
        if (!mExtCarVoiceOwners[k] && voice && mExtCarVoiceFreq[k] != 1.0f) {
            voice->SetFrequencyScale(1.0f);
        }
        if (!mExtCarVoiceOwners[k]) {
            mExtCarVoiceFreq[k]   = 1.0f;
            mExtCarVoicePitch[k]  = 1.0f;
            mExtCarEnginePitch[k] = 1.0f;
        }
    }
}

// Целевые уровень и множитель частоты голоса двигателя чужой машины: нагрузка = доля оборотов от
// красной черты и газ из снимка приборов (свои, сетевые и из повтора); без снимка - по скорости
static void ExtCarEngineTarget(const Vehicle* car, double& level, double& pitch) {
    const EngineVoiceSettings& cfg = gAudioDevSettings.engineVoice;
    const double cap               = cfg.rpmCap;
    double rpmShare;
    double throttle;
    if (car->mDashSnapshotValid) {
        const double rpm = EngineRpmRatio(car);
        rpmShare         = rpm > 0.0 ? std::min(rpm, cap) / cap : 0.0;
        throttle         = std::clamp(static_cast<double>(car->mDashThrottle), 0.0, 1.0);
    } else {
        rpmShare = std::min(static_cast<double>(car->mVelocity.Length()) / cfg.noDataSpeed, cap) / cap;
        throttle = rpmShare;
    }
    const double load = cfg.rpmShare * rpmShare + (1.0 - cfg.rpmShare) * throttle;
    level             = std::min(1.0, cfg.levelBase + load);
    pitch             = cfg.pitchBase + cfg.pitchRange * rpmShare;
}

float Viewer::UpdateExtCarLevel(int32 k, Vehicle* car) {
    if (!gAudioSettings.engineLoad) {
        mExtCarEnginePitch[k] = 1.0f;
        return 1.0f;
    }
    double level;
    double pitch;
    ExtCarEngineTarget(car, level, pitch);
    const int32 tick = gTheGame->mTaskManager.mTickCount;
    // Сглаживание у машины; не звучавшая в прошлом кадре начинает с цели
    if (tick - car->mEngineVoiceTick > 1) {
        car->mEngineVoiceLevel = static_cast<float>(level);
        car->mEngineVoicePitch = static_cast<float>(pitch);
    } else if (tick != car->mEngineVoiceTick) {
        const double blend = std::min(1.0, mGameInstance->mGlobalRate / gAudioDevSettings.engineVoice.smoothing);
        car->mEngineVoiceLevel += static_cast<float>((level - car->mEngineVoiceLevel) * blend);
        car->mEngineVoicePitch += static_cast<float>((pitch - car->mEngineVoicePitch) * blend);
    }
    car->mEngineVoiceTick = tick;
    mExtCarEnginePitch[k] = car->mEngineVoicePitch;
    return car->mEngineVoiceLevel;
}

void Viewer::UpdateExtCarPitch(int32 k, Vehicle* veh, const Vehicle* car, const Vector3& pos, bool fresh) {
    Sound* const voice = k == 0 ? gViewerSounds.mExtCar : gViewerSounds.mExtCarSecond.get();
    if (!voice) {
        return;
    }
    if (!gAudioSettings.doppler) {
        mExtCarVoicePitch[k] = 1.0f;
    } else {
        const Vector3 velocity = mCameraWorldMatrixInv.TransformDir(car->mVelocity - veh->mVelocity);
        const double target    = DopplerPitch(DopplerAway(pos, velocity));
        double pitch           = target;
        if (!fresh) {
            const double blend = std::min(1.0, mGameInstance->mGlobalRate / gAudioDevSettings.dopplerSmoothing);
            pitch              = mExtCarVoicePitch[k] + (target - mExtCarVoicePitch[k]) * blend;
        }
        mExtCarVoicePitch[k] = static_cast<float>(pitch);
    }
    const float total = mExtCarVoicePitch[k] * mExtCarEnginePitch[k];
    // Без обоих эффектов голос на частоте оригинала и частота не трогается; с эффектами задаётся
    // каждый кадр, чтобы заново начатый голос не остался на частоте образца
    const bool effects = gAudioSettings.doppler || gAudioSettings.engineLoad;
    if (effects || total != mExtCarVoiceFreq[k]) {
        voice->SetFrequencyScale(total);
        mExtCarVoiceFreq[k] = total;
    }
}

// mDashEngineState - состояние двигателя (запуск, работает, глушится).
void Viewer::UpdateEngineSounds(Vehicle* veh, const Vector3& enginePos, float frameDt) {
    if (veh->mDashEngineState == CarVBase::kEngineStarting && mRunCount > 1) {
        // NaN как ноль
        const bool stalled = !(veh->mDashFuel < 0.0f || veh->mDashFuel > 0.0f);
        Sound* const sound = stalled ? gViewerSounds.mStartGloch : gViewerSounds.mStart0;
        // NaN тоже играет
        if ((!stalled || sound) && !((double)gViewerSounds.mCameraSoundTime + 6.0f >= gTheGame->mTimePassed)) {
            if (mCameraMode != kCameraCab) {
                PlayEngineSoundAt(sound, 6.0f, 1.0f, &enginePos);
            } else {
                PlayEngineSound(sound, 1.0f);
            }
            gViewerSounds.mCameraSoundTime = (float)gTheGame->mTimePassed;
        }
        gViewerSounds.mStopFadeFrames = 0;
    }

    const int32 state = veh->mDashEngineState;
    if (state != CarVBase::kEngineRunning && state != CarVBase::kEngineStopping) {
        return;
    }
    float fade  = 1.0f;
    float ratio = 1.0f;
    if (state == CarVBase::kEngineStopping) {
        fade                          = 0.0f;
        const int8 frame              = gViewerSounds.mStopFadeFrames;
        gViewerSounds.mStopFadeFrames = (int8)(frame + 1);
        ratio                         = (float)(frame * (double)frameDt / gEngineStopFadeTime);
        float volume                  = 0.4f;
        // NaN уходит в затухание
        if (!(ratio >= 0.5)) {
            volume = (float)((double)ratio * 0.8f);
            fade   = (float)((0.5 - ratio) * 2.0);
        }
        if (mCameraMode != kCameraCab) {
            UpdateEngineSoundAt(gViewerSounds.mStopEng, 6.0f, volume, &enginePos);
        } else {
            UpdateEngineSound(gViewerSounds.mStopEng, volume);
        }
    }
    if (veh->mDashEngineState != CarVBase::kEngineRunning && ratio >= 0.5) {
        return;
    }

    const float rpm       = (float)EngineRpmRatio(veh);
    float load            = (float)((double)veh->mDashThrottle + rpm);
    const double idleLow  = (veh->mDashThrottle * 0.4 + 0.2) * fade;
    const float idleLowF  = (float)(rpm * 0.2 + 0.8);
    const float idleHighF = (float)(rpm * 0.8 + 0.2);
    double idleHigh       = std::sqrt((double)rpm) * fade * 0.1;
    if (idleHigh > 1.0f) {
        idleHigh = 1.0;
    }
    if (load > 1.0f) {
        load = 1.0f;
    }
    const float unload     = 1.0f - load;
    const float idleVolume = (float)(idleHigh * load + unload * idleLow);
    const float idleFreq   = (float)((double)idleHighF * load + (double)unload * idleLowF);
    // Масса <= 3000 и NaN - лёгкие j-варианты
    const bool light  = !(veh->GetTask()->mBoxMass > 3000.0f);
    Sound* const idle = light ? gViewerSounds.mJIdle : gViewerSounds.mIdle;
    if (mCameraMode != kCameraCab) {
        UpdateEngineSoundAtFreq(idle, 10.0f, idleVolume, idleFreq, &enginePos);
    } else {
        UpdateEngineSoundFreq(idle, idleVolume, idleFreq);
    }

    const double loadRoot  = std::sqrt((double)load);
    const float fullVolume = (float)((veh->mDashThrottle * 0.3 + 0.7) * loadRoot * fade * 0.5);
    const float fullFreq   = (float)(loadRoot * rpm * 0.8 + 0.2);
    Sound* const full      = !(veh->GetTask()->mBoxMass > 3000.0f) ? gViewerSounds.mJFull : gViewerSounds.mFull;
    if (mCameraMode != kCameraCab) {
        UpdateEngineSoundAtFreq(full, 10.0f, fullVolume, fullFreq, &enginePos);
    } else {
        UpdateEngineSoundFreq(full, fullVolume, fullFreq);
    }
}

// Визг тормозов.
void Viewer::UpdateBrakeSound(Vehicle* veh, const Vector3& vehPos) {
    // Ноль и NaN молчат
    if (veh->mDashSkidIntensity < 0.0f || veh->mDashSkidIntensity > 0.0f) {
        // Третий аргумент не читается
        UpdateSkidSound2DChecked(gViewerSounds.mBreak, veh->mDashSkidIntensity, 0, &vehPos);
    }
}

// Гравий под колёсами (материалы 6 и 2) + вибрация FFB offRoad по тем же колёсам.
void Viewer::UpdateStonesAndOffRoad(CarVBase* car, int32 ffbGate, const Vector3& vehPos) {
    int32 vibrating = 0;
    if (!car->mSaddleOverload && !car->mCurrentAllWheelsAirborne) {
        double gravel      = 0.0;
        int32 gravelWheels = 0;
        // Материалы hit-дескриптора 6 и 2 - гравий/бездорожье
        for (int32 i = 0; i < 4; ++i) {
            const WheelContact& wheel = car->mCurrentWheels[i];
            const ShapeParams* hit    = wheel.mStoredHit.mHitShapeParams;
            if (wheel.mHasContact && hit && hit->mFlags == 1 && (hit->mParam == 6 || hit->mParam == 2)) {
                gravel += 0.25;
                ++gravelWheels;
            }
        }
        if (gravelWheels && car->mCurrentPlanarSpeed > 1.0f && !car->mCurrentWheelAtLimit[0] && !car->mCurrentWheelAtLimit[1]) {
            const double loud = std::sqrt(((double)car->mCurrentPlanarSpeed - 1.0f) * 0.14285715f) * gravel;
            float volume      = (float)loud;
            if (loud > 1.0f) {
                volume = 1.0f;
            }
            UpdateSoundEffectAt(gViewerSounds.mStones, 5.0f, volume, &vehPos);
            vibrating = UpdateOffRoadFfb(car, ffbGate, volume);
        }
    }
    StopOffRoadFfb(ffbGate, vibrating);
}

// Гудок; в кабине - без громкости меню и с разными каналами.
void Viewer::UpdateHorn(CarVBase* car, const Vector3& vehPos) {
    if (!GetActionKeyState(kActionHorn) || car->mSaddleOverload) {
        return;
    }
    Sound* const horn = mAttachedVehicle->GetHornSound();
    if (mCameraMode != kCameraCab) {
        if (horn) {
            UpdateSoundPanned(horn, 15.0f, 1.0f, &vehPos);
        }
    } else if (horn) {
        horn->UpdateSoundVoice(1.0f, 0.5f, 0);
    }
}

// Сбрасываются активные слоты кольца ударов, чья метка моложе 0.5 с: метку ставит
// PlayImpactSounds при проигрыше звука, так что повтор того же удара в течение 0.5 с не даёт
// ни звука, ни толчка руля. Кольцо к этому моменту уже разослано по сети, сброс влияет только
// на локальные звук и force feedback.
int32 Viewer::DebounceImpactRing(Vehicle* veh) {
    int32 any = 0;
    for (int32 i = 0; i < Vehicle::kImpactSlotCount; ++i) {
        // Отрицательный интервал - время игры отмотали назад (загрузка), метка устарела
        const double elapsed = GetGameTickCount() - veh->mImpactEventTimes[i];
        if (veh->mImpactEventActive[i] && elapsed >= 0.0 && elapsed < 0.5) {
            veh->mImpactEventActive[i] = 0;
        }
        any = (veh->mImpactEventActive[i] || any) ? 1 : 0;
    }
    return any;
}

// Скрип руля на ходу - только при упоре колеса.
void Viewer::UpdateSqueak(Vehicle* veh) {
    const Vector3 pos   = mCameraWorldMatrixInv.TransformPoint(veh->GetTask()->mBoxPosMatrix.pos);
    CarVBase* const car = veh->mCarData;
    if (!car || !car->mCurrentSteerIndex) {
        return;
    }
    const double speed = std::fabs((double)car->mCurrentPlanarSpeed);
    // Только упорядоченное >
    if (!(speed > 0.5)) {
        return;
    }
    const float frequency = (float)(speed * 1.4 / (speed + 5.0f) + 0.4);
    double loud           = speed / (speed + 3.0f);
    float volume          = (float)loud;
    int32 limited         = 0;
    for (int32 i = 0; i < car->mCurrentWheelsCount && i < 2; ++i) {
        if (car->mCurrentWheelAtLimit[i]) {
            limited += ((1 << i) & car->mActiveWheelsMask) != 0;
        }
    }
    if (limited == 2) {
        loud *= 1.5;
        volume = (float)loud;
    }
    if (loud > 1.0f) {
        volume = 1.0f;
    }
    if (limited) {
        UpdateEngineSoundAtFreq(gViewerSounds.mSqueak, 3.0f, volume, frequency, &pos);
    }
}

// Удары по кольцу событий Vehicle. Поля mHitGluhF..mHitBullet ViewerSounds = слоты кольца
// (0 лоб, 1 бок, 2 зад, 3 скольжение, 4..10 - def1, def2, def_fara, suspension, sign,
// ironpillar, bullet); для лобового удара звук выбирают два rand подряд: R, затем M, иначе F.
void Viewer::PlayImpactSounds(Vehicle* veh) {
    for (int32 i = 0; i < Vehicle::kImpactSlotCount; ++i) {
        if (!veh->mImpactEventActive[i]) {
            continue;
        }
        veh->mImpactEventActive[i] = 0;
        veh->mImpactEventTimes[i]  = static_cast<float>(GetGameTickCount());
        const Vector3 pos          = mCameraWorldMatrixInv.TransformPoint(veh->mImpactEventPoints[i]);
        int32 slot                 = i;
        if (i == Vehicle::kImpactFront) {
            if (VisualRand() % 2 == 0) {
                slot = 2;
            } else if (VisualRand() % 2 == 0) {
                slot = 1;
            }
        }
        PlaySoundEffectAt((&gViewerSounds.mHitGluhF)[slot], gViewerSounds.mHitRadius[i], veh->mImpactEventStrengths[i], &pos);
    }
}

// Пневматика тяжёлого тягача: шипение при смене газ/отпуск и повтор pss2 на
// первом кадре стоянки после движения.
void Viewer::UpdateAirBrakes(Vehicle* veh, CarVBase* car, const Vector3& enginePos) {
    // Только упорядоченное >
    if (!(veh->GetTask()->mBoxMass > 5000.0f)) {
        return;
    }
    auto play = [&](Sound* sound) {
        if (mCameraMode != kCameraCab) {
            PlayEngineSoundAt(sound, 5.0f, 1.0f, &enginePos);
        } else {
            PlayEngineSound(sound, 1.0f);
        }
    };
    const int32 on = (car->mCurrentBrake > 0.1 || car->mIsHandbrakeOn) ? 1 : 0;
    if (mAirBrakeOn != on) {
        play(on ? gViewerSounds.mPss2 : gViewerSounds.mPss);
        mAirBrakeOn = on;
        return;
    }
    // NaN как стоянка и как истёкшая задержка
    if (!on && !(car->mCurrentSpeed >= 0.1)) {
        if (!((double)gAirBrakeRepeatDelay + gAirBrakeStopTime >= mGameInstance->mTimePassed)) {
            play(gViewerSounds.mPss2);
        }
        gAirBrakeStopTime = (float)mGameInstance->mTimePassed;
    }
    mAirBrakeOn = on;
}
