#pragma once
#include "game/tasks/Task.h"

#include <stddef.h>

class TheGame;
class BlockBase;

// 0x64CA58 - светофоры города на перекрёстках трафика (vtable); не путать со стартовым
// светофором заезда TaskTrafficLight. Два блока-ссылки ("TrafficLightKey0"/"TrafficLightKey1")
// переключаются по 12-фазному циклу от игрового времени (2.5 с на фазу, 30 с на круг).
// Активацию делает вызыватель, а не конструктор.
class TaskTrfLights : public Task {
public:
    TheGame* mTheGame; // 0x20
    // 0 - открыт mLightBlock1, 1 - открыт mLightBlock0. Читает обработчик перекрёстков, чтобы
    // выдавать AI-машинам знак "стоять/ехать".
    int32 mLightsState; // 0x24
    // Блоки-ссылки двух направлений перекрёстка: номер активного подсписка = фаза лампы.
    BlockBase* mLightBlock0; // 0x28 - ключ key0 ("TrafficLightKey0")
    BlockBase* mLightBlock1; // 0x2C - ключ key1 ("TrafficLightKey1")

    // 0x4CE210
    TaskTrfLights(TheGame* game, const char* key0, const char* key1);
    ~TaskTrfLights() override;

    // 0x4CE2B0
    void OnLate() override;

    // Данные кадра: фазы ламп обоих направлений в блоки-ссылки
    void ApplyToScene();

private:
    // Номера подсписков блоков-ссылок по текущей фазе цикла
    int32 mLightList0;
    int32 mLightList1;
};

// 0x696358 - живой экземпляр; ставит его InitHudAndSpawnTasks.
extern TaskTrfLights* gTaskTrafficLights;
