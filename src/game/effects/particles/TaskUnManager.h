#pragma once
#include "game/tasks/Task.h"

class NodePool;
class TheGame;

// Задача-владелец всех пулов частиц ("UnManager"); создаётся раз за сессию в InitUnManager,
// он же регистрирует в ней 17 пулов
class TaskUnManager : public Task {
public:
    // Ёмкость массива пулов; InitUnManager регистрирует всего 17
    static constexpr uint32 kMaxPools = 100;

    NodePool* mPools[kMaxPools] {};
    uint32 mPoolCount {};

    // 0x579500 - регистрация в TaskManager игры
    explicit TaskUnManager(TheGame* game);
    // 0x5795E0 - разрушить и освободить все зарегистрированные пулы
    ~TaskUnManager() override;

    // 0x579670 - двухфазный драйвер всех частиц кадра
    void OnPrepareFrame() override;

    // 0x579590 - зарегистрировать пул
    void AddPool(NodePool* pool);
};

// 0x6F4BF8 - задача-владелец пулов текущей сессии
extern TaskUnManager* gTaskUnManager;
