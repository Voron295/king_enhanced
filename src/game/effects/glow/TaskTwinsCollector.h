#pragma once
#include "game/blocks/BlockGenerator.h"
#include "game/tasks/Task.h"

class Renderer;
class TheGame;
class ThatSortNode;
class TwinNode;

// Покадровый сборщик двойников: StaticGlowResourceCallback занимает свободные узлы
// и отдаёт их "__ThatSortNode" блоками текущего вида; узлы освобождает начало отрисовки главного вида.
// Объекты между кадрами не пересоздаются, только перезаполняются
class TaskTwinsCollector : public Task {
public:
    TwinNode* mItems;        // массив на 100 узлов
    ThatSortNode* mSortNode; // контейнер "__ThatSortNode"
    uint32 mCount;           // занято узлов за тик

    TaskTwinsCollector(TheGame* game, ThatSortNode* sortNode);
    ~TaskTwinsCollector() override; // 0x4C4DB0

    // 0x4C4D40 - освободить узлы двойников вида. Зовёт начало отрисовки главного вида
    void Clear();

    // 0x4C4AB0 - создать задачу, игра приходит аргументом (старт сессии)
    static void Create(TheGame* game);
    // 0x4C4E10 - то же, игра берётся из gAEffectsGame (перезапуск сессии)
    static void Recreate();
};

// 0x696260 - на teardown не зануляется
extern TaskTwinsCollector* gTaskTwinsCollector;
// 0x696264 - TheGame кластера свечения; заодно флаг его живости
extern TheGame* gAEffectsGame;

// 0x4C4F50 - зануляет только gAEffectsGame: задача не удаляется, gTaskTwinsCollector остаётся висячим
void AEffectsGame_Clear();

// Отрисовка "$$StaticGlow": свечения нет, двойников заводит подготовка
int StaticGlowResourceCallback(int renderFlags, Renderer* renderer, BlockGenerator* block);
// 0x4C49D0 - подготовка "$$StaticGlow": питает коллектор двойников
int StaticGlowPrepareCallback(int renderFlags, Renderer* renderer, BlockGenerator* block);
