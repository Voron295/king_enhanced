#pragma once
#include "core/SelfListItem.h"
#include "core/common.h"

class CarVBase;
class Car_V;

// 0x64D96C - узел планировщика случайных отказов машины (создаёт CarVFailureTimerList::AddTimer).
// Список хранит указатели на звено ListItem, сам узел получается вычитанием 4
class CarVFailureTimer : public SelfListItem {
public:
    float mLastTime {}; // GetGameTickCount последнего перепланирования, сек
    float mNextTime {}; // момент следующего срабатывания, сек
    float mPeriod;      // средний период между отказами, сек (у всех четырёх таймеров 300)
    int mKind;          // вид отказа 0..3 (аргумент Car_V::TriggerRandomFailure)
    int mFired {};      // отказ отработал: узел больше не тикает
    CarVBase* mOwner;   // машина-владелец

    // 0x4EB300 - вписать узел в хвост списка, заполнить период, вид и владельца и запланировать
    // первое срабатывание. Создаёт узел только AddTimer, не удаляет никто
    CarVFailureTimer(ListItem** head, float period, CarVBase* owner, int kind);

    // 0x4EB380 - перепланировать: mLastTime = сейчас, интервал - гауссов вокруг mPeriod
    // с сигмой 0.3*mPeriod, отражённый относительно mPeriod*0.5
    void Reschedule();

    // 0x4EB3E0 - время вышло и отказ ещё не срабатывал -> Car_V::TriggerRandomFailure(mKind);
    // успех -> перепланировать (при результате 1 взвести mOwner->mBreakdownEvent); отказ (0) или
    // отсутствие владельца -> mFired навсегда
    void Tick(float now);
};
