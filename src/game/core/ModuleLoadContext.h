#pragma once
#include "core/common.h"

class GameModule;

// Контекст фоновой загрузки модуля; живёт между вызовами LoadModuleStage
// stage 0/1/2.
struct ModuleLoadContext {
    GameModule* loadedModule;    // результат stage 1, вход stage 2
    void* owner;                 // SceneElement-владелец (ставит stage 0)
    GameModule* unloadRing[100]; // кольцо модулей на отложенную выгрузку
    int32 unloadWrite;           // курсор записи кольца (пишет stage 0)
    int32 unloadRead;            // курсор чтения кольца (читает stage 1)
};
