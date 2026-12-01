#pragma once
#include "game/tasks/Task.h"

#include <stddef.h>
#include <string>

class TheGame;
class Texture;

// 0x64FE34 - строка всплывающих сообщений HUD (vtable). ShowMessage(state, text) копирует текст
// в кучу игры, запоминает состояние и время показа. Process каждый кадр гасит состояние по
// таймауту (3 с у kMessRaceResult и kMessBanner, иначе 4 с) и перепланирует себя. Строку
// рисует DrawHudLine.
class TaskMess : public Task {
public:
    // Момент начала показа текущего сообщения в миллисекундах игрового времени
    // (mTimePassed * 1000). Первое значение кладёт Process на прогонах mRunCount < 2.
    double mShowStartMs {}; // 0x20
    TheGame* mTheGame;      // 0x28
    // "m_15\MessTop.txr" / "m_16\MessTop.txr" по GetDepthModeForRes().
    Texture* mMessTopTexture; // 0x2C
    // Копия текста сообщения; освобождают ~TaskMess и повторный ShowMessage.
    char* mMessageText {}; // 0x30
    // Два параметра строки для DrawHudLine; пишет их только ShowTaskMessage.
    // mMessageArg - селектор/первое число (счёт побед, номер, вид бонуса),
    // mMessageValue - выводимое число (время в сотых секунды, очки, сумма)
    int32 mMessageArg {};   // 0x34
    int32 mMessageValue {}; // 0x38
    // Состояние и приоритет текущего сообщения.
    enum : int32 {
        kMessNone        = 0,
        kMessWaitClients = 1, // без таймаута
        kMessWaitServer  = 2, // без таймаута, каждый кадр шлёт серверу отметку загрузки
        kMessLaps        = 3, // mMessageArg - пройдено кругов, mMessageValue - всего
        kMessRaceResult  = 5, // экран результата; не перебивается ничем
        kMessRouteBroken = 6,
        kMessCheckpoint  = 7,
        // Начиная с kMessHint сообщение перебивает любое текущее. Подсказка
        // живёт один кадр отрисовки
        kMessHint   = 8,
        kMessText   = 9,
        kMessBanner = 10,            // mMessageArg - вид баннера, mMessageValue - сумма
    };
    int32 mMessageState {kMessNone}; // 0x3C

    // Виды баннера kMessBanner - номер маски mess%d.msk
    enum : int32 {
        kBannerForfeit           = 6,
        kBannerOrderLost         = 7,
        kBannerOrderExpired      = 8,
        kBannerIllegalCargoFine  = 9,
        kBannerSpeedingFine      = 10, // выводит предел и скорость
        kBannerBriberyFine       = 11,
        kBannerRedLightFine      = 12,
        kBannerStolenTractorFine = 13,
        kBannerAccidentFine      = 14, // с текстом нарушения
        kBannerFineList          = 15, // несколько штрафов сразу, текст - список
        kBannerRadarFine         = 16, // выводит предел и скорость
        kBannerMafiaDebtPaid     = 20,
        kBannerMafiaForfeit      = 21,
    };

    // 0x56AE80
    TaskMess(TheGame* game);

    // 0x56AF40
    ~TaskMess() override;

    // 0x56B980
    void Process() override;

    // 0x56B030 - нарисовать строку сообщения на HUD.
    void DrawHudLine();

    // 0x56AF70 - показать сообщение: гейт приоритетов -> копия текста -> состояние и время.
    // Возврат: 1 принято, 0 отказ.
    int32 ShowMessage(int32 state, const char* message);
};

// 0x6F3450 - живой экземпляр; ставит его InitHudAndSpawnTasks. ShowMessage адресует текст
// через этот глобал, а не через this.
extern TaskMess* gTaskMess;

// 0x56AE10 - состояние текущего сообщения, без задачи - 0.
inline int32 GetTaskMessageState() {
    return gTaskMess ? gTaskMess->mMessageState : TaskMess::kMessNone;
}

// Текст подсказки с клавишами по текущим привязкам: клавиша по умолчанию и клавиша без имени
// остаются как в тексте. Вызывается только для подсказок покупки, продажи, найма, обслуживания,
// загрузки и запуска двигателя: остальные сообщения слова "плюс" и "минус" не заменяют.
std::string BindKeyHints(const char* text);

// 0x56AE20 - строка в TaskMess; принятой строке запоминаются два параметра для HUD.
void ShowTaskMessage(int32 state, const char* text, int32 arg, int32 value);

// 0x6F34A0 / 0x6F34A4 - два счётчика экрана результата (TaskMess::kMessRaceResult)
extern int32 gResultScreenValueA;
extern int32 gResultScreenValueB;
