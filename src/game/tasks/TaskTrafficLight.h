#pragma once
#include "game/tasks/Task.h"

#include <stddef.h>

// 0x672D84 - id канала светофоров (= gInetMsgIdBase + 1)
inline uint16 gInetMsgIdTrafficLight = 0x3D6;

class TheGame;
class BlockBase;
class Sound;
class NetSyncNode;

// 0x64F428 - стартовый светофор заезда (vtable). Ставит и гасит блоки-переключатели мира
// ("RedSvetKey"/"GreenSvetKey"), отсчитывает фазы предстартовой последовательности по игровому
// времени и на зелёный запускает заезд. Текущий цвет (mLightState) - реплицируемая запись
// сети и реплея, поэтому у сетевого клиента цвет приходит снаружи.
class TaskTrafficLight : public Task {
public:
    // Последовательность считается локально: сингл или хост; у клиента цвет приезжает по сети.
    int32 mLightSequenceLocal {}; // 0x20
    // Текущий цвет - реплицируемая запись.
    enum : int32 {
        kLightDone   = -1, // последовательность отработала
        kLightOff    = 0,
        kLightRed    = 1,
        kLightYellow = 2, // сигнал зуммера
        kLightGreen  = 3,
    };
    int32 mLightState {kLightOff}; // 0x24
    // Зелёный уже отыгран (звук и старт заезда - ровно один раз). Сбрасывает StartSequence().
    int32 mGreenSoundPlayed {}; // 0x28
    // Лампы: [0] "RedSvetKey", [1] и [2] - оба "GreenSvetKey": жёлтой лампы нет, поэтому
    // kLightYellow зажигает зелёный (i = 1) и тут же гасит его (i = 2) -
    // фаза 2 видимого света не даёт, только зуммер.
    BlockBase* mLightBlocks[3] {}; // 0x2C
    // Времена фаз (игровые секунды). Индекс = номер фазы: mPhase ждёт
    // mPhaseTime[mPhase], а мигание фазы N отсчитывается от mPhaseTime[N-1].
    // StartSequence() кладёт сюда now+2 / now+4 / now+6; [3] заполняется только на
    // переходе фазы 2 -> 3 (до этого не читается)
    float mPhaseTime[4] {}; // 0x38
    // Фаза последовательности: 0 -> 2 -> 3 -> 4; значение 1 не присваивается никем.
    int32 mPhase {};       // 0x48
    Sound* mAlarmSound {}; // 0x4C - "alarmSound", зуммер обратного отсчёта
    // Светофор главного инстанса игры обязан реально запустить заезд на зелёный.
    int32 mStartsRace {}; // 0x50
    // Запись mLightState в списке синхронизации игры; список чистится позже задач
    NetSyncNode* mSyncNode {};

    // 0x53E2D0
    TaskTrafficLight(TheGame* game);
    // 0x53E3D0 - гостевой/реплейный вариант: запись цвета идёт в гостевой реестр
    // SyncGame::mNetSyncRegistry под id netId, пакет не рассылается
    TaskTrafficLight(TheGame* game, int32 netId);
    ~TaskTrafficLight() override;

    // 0x53E440 - запустить отсчёт: разложить времена фаз от текущего игрового времени и
    // активировать задачу. Зовёт кнопка "старт" (MenuInGameConnect)
    void StartSequence();

    // 0x53E4C0
    void OnWorld() override;

    // 0x53E480 - данные кадра: зажечь лампу текущего цвета (kLightRed..kLightGreen) и погасить
    // остальные; kLightOff гасит все
    void ApplyToScene();

private:
    // 0x53E1E0 - разрешить блоки и звук по именам и выставить красный. Зовётся только из
    // конструкторов
    void LoadBlockKeys();

    // Цвет, записанный в блоки ламп
    int32 mShownState {kLightDone};
};
