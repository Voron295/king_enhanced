#pragma once
#include "core/common.h"
#include "math/Vector3.h"

class BlockLamp;
class GameBase;

// Короткоживущая точечная вспышка света в точке удара искр: яркость strength * 0.01,
// время жизни 0.5 c, квадратичное затухание 0.08. Узел списка gThrowLampList: прокручивает
// TaskParticles::OnPrepareFrame, сносит деструктор задачи частиц. Свет - скрытый блок BlockLamp("ThrowLamp")
// в mBackgroundObject: поддерево не рисуется, но PreRender отдаёт источник в стек света
class ThrowLamp {
public:
    ThrowLamp* mNext;  // следующий узел списка
    ThrowLamp* mPrev;  // предыдущий узел списка
    float mLifetime;   // полное время жизни вспышки, секунды
    Vector3 mPosition; // мировая позиция света
    BlockLamp* mLamp;  // блок-светильник в дереве mBackgroundObject
    float mStartTime;  // GameBase::mTimePassed на момент рождения

    // 0x594990 - создать вспышку и её блок-светильник
    ThrowLamp(GameBase* game, const Vector3* pos, float intensity, float lifetime, float attenuation2);

    // 0x594B00 - вставить узел перед head; при пустом списке узел сам становится головой
    void LinkBefore(ThrowLamp* head);

    // 0x594B40 - выцепить узел из списка и обнулить связи
    void Unlink();

    // 0x594B70 - снять блок-светильник с дерева и удалить его
    void DestroyLamp();

    // 0x594BA0 - продвинуть вспышку на текущее время; возврат 0 = отжила
    int Update(float time);

    // 0x594C30 - фабрика: клампует яркость и вешает новый узел в голову
    static void Spawn(GameBase* game, const Vector3* pos, float intensity, float lifetime, float attenuation2);

    // 0x594BE0 - прокрутить весь список, отжившие снести
    static void UpdateAll(float time);

    // 0x594D10 - снести весь список (teardown задачи частиц)
    static void DestroyAll();
};
