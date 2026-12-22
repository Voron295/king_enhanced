#pragma once
#include "game/tasks/Task.h"
#include "ui/sprite/Sprite.h" // SpriteData

#include <stddef.h>

struct HudSpace;
class Font;
class Mask;
class ScreenElement;
class Sound;
class Texture;
class TheGame;
class Vehicle;

// 0x64FDD4 - HUD заезда (vtable): верхняя приборная строка (позиция в гонке, оставшееся время,
// лицензии, скорость, передача, обороты, топливо, износ, стрелка направления) плюс всплывающая
// панель пейджера с текстом задания.
// Конвейер сообщений (три отдельных индекса):
//   очередь mMessageQueue[4] - пишет PushMessage по mQueueWriteIndex, читает OnHud по
//       mQueueReadIndex;
//   mCurrentMessage - строка, которую сейчас "печатает" пейджер;
//   история mShownMessages[4] - OnHud кладёт туда добитую строку по mShownWriteIndex,
//       RecallLastMessage достаёт её по mHistoryReadIndex.
class TaskPager : public Task {
public:
    // Момент (мс, GameTimeMs) последнего шага анимации пейджера или начала показа строки.
    double mShowTimeStart {};        // 0x20
    TheGame* mTheGame;               // 0x28

    char mMessageQueue[4][0x80] {};  // 0x2C
    char mCurrentMessage[0x80] {};   // 0x22C
    char mShownMessages[4][0x80] {}; // 0x2AC

    // Счётчик прокрутки: 0 - пейджер только что закрылся, 1 - простой (закрыт), >= 2 - идёт печать.
    // Растёт на elapsed * 0.02 за шаг, на 1100 строка уезжает в историю. Draw использует его и как
    // счётчик символов, и как фазу мигания.
    int32 mShowingCounter {}; // 0x4AC
    // Индекс записи очереди, пишет только PushMessage.
    int32 mQueueWriteIndex {}; // 0x4B0
    // Индекс чтения очереди (OnHud)
    int32 mQueueReadIndex {}; // 0x4B4
    // Индекс записи истории (OnHud)
    int32 mShownWriteIndex {}; // 0x4B8
    // Индекс чтения истории; пишет только RecallLastMessage (он же взводит mRecallShown).
    int32 mHistoryReadIndex {}; // 0x4BC
    // Показывать панель пейджера с mCurrentMessage при закрытом пейджере (режим "перечитать").
    // Единицу ставит только RecallLastMessage; OnHud гасит её по таймауту 10 с и при новой строке.
    int32 mRecallShown {}; // 0x4C0

    // Копия Sprite::gDefaultStateDataTmp4 с полем 0 = 5; читателей нет.
    SpriteData mSpriteData; // 0x4C4

    // "m15\tablo.txr" / "m16\tablo.txr" (фон приборной строки)
    Texture* mTabloTexture; // 0x4E8
    // Имена ресурсов без подчёркивания: "m15\", а не "m_15\".
    Mask* mPagerBlinkMask; // 0x4EC - "m15\pager_a.msk", мигающая накладка
    Mask* mPagerPanelMask; // 0x4F0 - "m15\pager_p.msk", подложка панели
    // Автомат "полуприцеп": 0 нет, 1 сцеплен, 2 только что отцеплен (10-секундный холд, всё это
    // время Draw рисует иконку "MN" вместо "KL").
    int32 mSemitrailerState {}; // 0x4F4
    // Время (мс, усечённое до int32) последней принятой строки; PushMessage по нему давит повтор
    // той же строки < 10 с.
    int32 mLastPushTimeMs; // 0x4F8
    // Счётчик тиков HUD: по нему троттлится пересъём значений приборов (раз в ~секунду) и мигание;
    // ResetPagerFlag обнуляет его при каждом возврате из внутриигрового меню.
    int32 mRefreshCounter {}; // 0x4FC
    Sound* mPagerSound;       // 0x500 - ресурс "pagerSound"
    Sound* mEmptyTankSound;   // 0x504 - ресурс "emptytankSound"
    Font* mMatrixFont;        // 0x508 - "matrix.fon" (подписи)
    Font* mIconFont;          // 0x50C - "icon.fon" (цифры и пиктограммы)

    // 0x5696F0
    TaskPager(TheGame* game);

    // 0x5698C0
    ~TaskPager() override;

    void DrawBarSideFill(GfxSurface* surface, const HudSpace& space, int32 tabloRight) const;

    // 0x56AA00
    void OnHud() override;

    // 0x569A40 - вся 2D-отрисовка HUD заезда и панели пейджера по снимку UpdateHud.
    void Draw() const;

    // 0x56A990 - перечитать строку истории по mHistoryReadIndex и показать её при закрытом
    // пейджере. Вызыватель - клавиша kActionPagerNext в TaskTvCameraMonitor::OnPostCamera.
    void RecallLastMessage();

    // 0x569940 - поставить строку в очередь входящих.
    void PushMessage(const char* text);

private:
    // Приборная строка: пересчёт значений, мигание и тревога в тике, отрисовка по последнему
    // пересчёту каждый кадр.
    void UpdateHud();
    void UpdateInstruments(Vehicle* veh, int32 fps);
    void DrawInstruments(ScreenElement* screen, int32 hudX) const;
};

// 0x6F3458 - живой экземпляр; ставит его InitHudAndSpawnTasks.
extern TaskPager* gTaskPager;
