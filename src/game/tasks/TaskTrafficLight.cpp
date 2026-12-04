#include "game/tasks/TaskTrafficLight.h"

#include "audio/Sound.h"
#include "core/GameClock.h"
#include "game/ai/Player.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRef.h"
#include "game/core/TheGame.h"
#include "game/tasks/TaskMess.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/weather/WeatherGlobals.h"
#include "game/world/NamedResourceStorage.h"
#include "net/InetMessage.h"
#include "net/NetSyncSendList.h"
#include "ui/menu/MenuControls.h"
#include "ui/menu/MenuHost.h"

#include <cstring>

// 0x56D670 - "заезд поехал": у игроков с битом 0x4000 снять бит 0x4 и позвать
// beginRace/startRaces (у MP-клиента гонки типа 2 - пропуск), а в сетевой игре погасить строку
// TaskMess и снять бит 0x10000 у TaskWeather.
static void StartRaces() {
    if (gMenuControls->GetMultiplayerMode() == 0 || gMenuHost->GetRaceType() != MenuHost::kRaceTBall) {
        for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
            if (GetPlayerFlags(p) & AI_Player::kFlagRacing) {
                SetPlayerFlags(p, GetPlayerFlags(p) & ~AI_Player::kFlagHeld);
            }
        }
        // gPlayerRunGate - флаг game.ini [EFFECTS] live_absent
        if (gPlayerRunGate) {
            BeginRace();
        } else {
            startRaces();
        }
    }
    if (gMenuControls->GetMultiplayerMode() != 0) {
        gTaskMess->mMessageState = TaskMess::kMessNone;
        gTaskWeather->mStateFlags &= ~TaskWeatherAndTime::kStateClockStopped;
    }
}

// Запись, которую конструктор рассылает игрокам блоком 0x384: 0xFA байт от начала имени.
// Заполняются только имя и id, хвост зануляется: приёмник делает strlen+strcpy полей внутри
// mName в буферы по 32/40 байт.
#pragma pack(push, 1)
struct TrafficLightNetRecord {
    char mName[0xA0]; // 0x00 - "Traffic_Light"
    int32 mChannelId; // 0xA0 - gInetMsgIdTrafficLight
    char mTail[0x56]; // 0xA4 - не заполняется, зануляется
};
#pragma pack(pop)
static_assert(sizeof(TrafficLightNetRecord) == 0xFA, "сетевой формат");

// 0x53E2D0. Разбор блоков -> регистрация реплицируемой записи цвета -> рассылка пакета
// "Traffic_Light" всем игрокам.
TaskTrafficLight::TaskTrafficLight(TheGame* game)
    : Task("_Traffic_Light", TaskPhase::kWorld) {
    LoadBlockKeys();

    const int32 channelId = static_cast<int32>(static_cast<int16>(gInetMsgIdTrafficLight));

    // Реплицируемая запись: 4 байта mLightState в списке SyncGame+0x206C
    mSyncNode = game->mNetSyncSendList.AddRecord(channelId, &mLightState, 4);

    InetMessage msg;

    // Зануление обязательно: приёмник читает строки записи до нуля
    TrafficLightNetRecord record {};
    strcpy(record.mName, "Traffic_Light");
    record.mChannelId = channelId;
    msg.AddDataBlock(kNetMsgItemBirth, &record, static_cast<int32>(sizeof(record)));

    game->SendMsgToAllPlayers(&msg);
}

// 0x53E3D0
TaskTrafficLight::TaskTrafficLight(TheGame* game, int32 netId)
    : Task("_Traffic_Light", TaskPhase::kWorld) {
    LoadBlockKeys();
    mSyncNode = game->mNetSyncRegistry.AddRecord(netId, &mLightState, 4);
}

TaskTrafficLight::~TaskTrafficLight() {
    if (mSyncNode) {
        mSyncNode->Remove();
        delete mSyncNode;
    }
}

// 0x53E1E0
void TaskTrafficLight::LoadBlockKeys() {
    // Локально считают только режимы 0 и 1; отрицательный режим даёт 0
    const int32 mpMode  = gMenuControls->GetMultiplayerMode();
    mLightSequenceLocal = (mpMode == 0 || mpMode == 1) ? 1 : 0;
    mStartsRace         = 0;

    // Оба зелёных слота получают один и тот же блок (жёлтой лампы нет)
    BlockBase* const green = BlockContainer::FindBlockByName(nullptr, "GreenSvetKey");
    mLightBlocks[2]        = green;
    mLightBlocks[1]        = green;
    mLightBlocks[0]        = BlockContainer::FindBlockByName(nullptr, "RedSvetKey");

    // Заготовки; реальные времена кладёт StartSequence()
    mPhaseTime[0] = 2.0f;
    mPhaseTime[1] = 2.0f;
    mPhaseTime[2] = 5.0f;
    mPhase        = 0;
    mAlarmSound   = NamedResourceStorage::GetByName<Sound>("alarmSound");

    if (gViewerInstance) {
        if (gViewerInstance->mFlags & Viewer::kViewerHostRaceSeat) {
            SetLightState(kLightOff);
            Vehicle* const vehicle = gViewerInstance->mAttachedVehicle;
            if (vehicle) {
                CarVBase* const carData = vehicle->mCarData;
                if (carData) {
                    carData->mCabState.mSeatMode = 0;
                    mLightState                  = kLightRed;
                    SetLightState(kLightRed);
                    return;
                }
            }
        } else {
            Vehicle* const vehicle = gViewerInstance->mAttachedVehicle;
            if (vehicle) {
                CarVBase* const carData = vehicle->mCarData;
                if (carData) {
                    carData->mCabState.mSeatMode = 2;
                }
            }
        }
    }

    mLightState = kLightRed;
    SetLightState(kLightRed);
}

// 0x53E440. GetGameTickCount зовётся трижды; mPhaseTime[3] здесь не трогается
void TaskTrafficLight::StartSequence() {
    mPhaseTime[0]     = static_cast<float>(GetGameTickCount() + 2.0f);
    mPhaseTime[1]     = static_cast<float>(GetGameTickCount() + 4.0f);
    mPhaseTime[2]     = static_cast<float>(GetGameTickCount() + 6.0f);
    mPhase            = 0;
    mGreenSoundPlayed = 0;
    Start();
}

// 0x53E480. Лампе с номером state ставится подсписок 1, остальным 0.
void TaskTrafficLight::SetLightState(int32 state) {
    for (int32 i = 0; i < 3; ++i) {
        BlockRef::SetActiveList(mLightBlocks[i], (state == i + 1) ? 1 : 0);
    }
}

// 0x53E4C0. Время кадра сразу округляется до float, дальше арифметика идёт от float; слагаемое
// мигания 0.01 - double. Проверки фаз - последовательные if, каждый перечитывает mPhase.
void TaskTrafficLight::OnWorld() {
    if (!gViewerInstance) {
        Task::Suspend();
        return;
    }

    if ((gViewerInstance->mFlags & Viewer::kViewerHostRaceSeat) == 0) {
        // Камера ни к чему не привязана: если светофор наш - отпустить заезд; задача
        // останавливается
        if (!mStartsRace) {
            Task::Suspend();
            return;
        }
        Vehicle* const vehicle = gViewerInstance->mAttachedVehicle;
        if (vehicle) {
            CarVBase* const carData = vehicle->mCarData;
            if (carData) {
                carData->mCabState.mSeatMode = 2;
            }
        }
        StartRaces();
        Task::Suspend();
        return;
    }

    if (mLightSequenceLocal && mPhase < 4) {
        const float now = static_cast<float>(GetGameTickCount());

        if (mPhase == 3) {
            if (now > mPhaseTime[3]) {
                mPhase      = 4;
                mLightState = kLightDone;
            } else {
                mLightState = kLightGreen;
            }
        }
        if (mPhase == 2) {
            if (now > mPhaseTime[2]) {
                mPhase        = 3;
                mPhaseTime[2] = now;
                mLightState   = kLightGreen;
                mPhaseTime[3] = now + 5.0f;
            } else {
                // (now - t1) * 3 + 0.01, усечение к нулю
                const int32 tick = static_cast<int32>(
                    (static_cast<double>(now) - static_cast<double>(mPhaseTime[1])) * 3.0f + 0.01);
                if (tick % 3 == 2 && tick < 9) {
                    mLightState = kLightYellow;
                } else {
                    mLightState = kLightOff;
                }
            }
        }
        // Недостижимая ветка: единицу в mPhase не пишет никто
        if (mPhase == 1) {
            if (now > mPhaseTime[1]) {
                mPhase        = 2;
                mPhaseTime[1] = now;
                mLightState   = kLightYellow;
                mPhaseTime[2] = now + 3.0f;
            } else {
                const int32 tick = static_cast<int32>(
                    (static_cast<double>(now) - static_cast<double>(mPhaseTime[0])) * 3.0f + 0.01);
                if (tick % 3 == 0 && tick < 5) {
                    mLightState = kLightRed;
                } else {
                    mLightState = kLightOff;
                }
            }
        }
        if (mPhase == 0 && now >= mPhaseTime[0]) {
            // Фаза 1 пропускается: сразу 2, и заготавливаются ОБА базиса мигания
            mPhase        = 2;
            mPhaseTime[0] = now;
            mPhaseTime[1] = now;
            mLightState   = kLightOff;
            // 3.5 - double, в отличие от float-задержек 3.0/5.0 выше
            mPhaseTime[2] = static_cast<float>(now + 3.5);
        }
    }

    // Зуммер на каждом кадре "жёлтой" вспышки
    if (mLightState == kLightYellow && mAlarmSound) {
        mAlarmSound->UpdateSoundVoice(1.0f, 1.0f, 0);
    }

    const int32 state = mLightState;
    if (state == kLightDone) {
        // Последовательность отработала: зелёный остаётся гореть, задача останавливается
        SetLightState(kLightGreen);
        Task::Suspend();
    } else if (state == kLightGreen) {
        if (!mGreenSoundPlayed) {
            Sound* const alarmSound = mAlarmSound;
            mGreenSoundPlayed       = 1;
            if (alarmSound) {
                alarmSound->Play(1.0f, 1.0f);
            }
            if (mStartsRace) {
                if (gViewerInstance) {
                    Vehicle* const vehicle = gViewerInstance->mAttachedVehicle;
                    if (vehicle) {
                        CarVBase* const carData = vehicle->mCarData;
                        if (carData) {
                            carData->mCabState.mSeatMode = 2;
                        }
                    }
                }
                StartRaces();
            }
        }
        SetLightState(kLightGreen);
    } else {
        SetLightState(state);
    }
}
