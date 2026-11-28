#pragma once
#include "game/blocks/TaskParticlesBlock.h"
#include "game/tasks/Task.h"

class TheGame;

// Задача системы искр сессии; создаёт AEffectsRestart, сносит teardown менеджера задач.
// Удаление блока деревом сцены сносит всю задачу; деструктор снимает блок с дерева
class TaskParticles : public Task, public TaskParticlesBlock {
public:
    // 0x5933D0
    TaskParticles(TheGame* game);
    // 0x593610
    ~TaskParticles() override;

    // 0x5943A0 - баллистика живых частиц, смерть по ресурсу, всплеск вторичных искр
    // из умершего носителя, прокрутка вспышек ThrowLamp и перепланирование задачи
    void Process() override;

    // 0x5936C0 - эмиттер искр удара: два бурста носителей (mTypeFlag = 0) - разлёт по осям
    // базиса со знаковыми единицами и конус вокруг velocity, в конце вспышка ThrowLamp в точке pos
    void Emit(const Vector3* pos, const Vector3* velocity, uint32 count);

    // 0x594070 - снять узел с головы free-списка и вставить в голову активного;
    // 0 - пул из 256 узлов исчерпан
    ParticleNode* AllocNode();

    // 0x594030 - выцепить node из активного списка (prev - предыдущий узел, 0 - node в голове)
    // и вернуть его в free-список
    void FreeNode(ParticleNode* node, ParticleNode* prev);

    // 0x594090 - всплеск count вторичных искр (mTypeFlag = 1) из умирающего носителя src:
    // конус случайных скоростей, позиция и дрейф носителя, цветовой профиль монеткой
    void SpawnFromNode(const ParticleNode* src, uint32 count);
};
