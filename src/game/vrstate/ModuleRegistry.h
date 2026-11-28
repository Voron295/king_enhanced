#pragma once
#include "core/common.h"

class VrStateObj;

// Счётчик текстурных операций игры; стриминг ведут VrStateObj
inline int32 gTexOpCounter = 0; // 0x7217C4
// 0x67B738 - общий порог остатка видеопамяти реестра; задаётся уровнем детализации текстур при старте
inline int32 gVrMemBudgetThreshold = 153600;
class VrStateMod;
class CfbStream;

// Реестр загруженных "модулей состояния" (vrStateMod) и их экземпляров-анимобъектов ("anmobj"),
// член GameBase. mClassBlocks[400] - доступ по id = class*1000 + obj (obj < 500), блоки по 500
// указателей выделяются лениво; класс кодирует тип объекта (100xxx грузовик, 101xxx полуприцеп,
// 2xxxxx/3xxxxx вертолёт). mBuckets[100] - хэш-таблица модулей по 2-символьному имени
// (sum(chars) % 100). mMemBudget/mLoadCb/mUnloadCb - бюджет видеопамяти и callback загрузки и
// выгрузки экземпляров. Формат сейва - у LoadFromStream

class ModuleRegistry {
public:
    // Маркеры потока сейва
    enum : int32 {
        kStreamEmptySlot = -1,
        kStreamClassEnd  = -2
    };

    VrStateObj** mClassBlocks[400]; // [class] -> VrStateObj*[500] (лениво)
    VrStateMod* mBuckets[100];      // хэш-корзины модулей по имени
    int32 mMemBudget;               // остаток бюджета видеопамяти
    // Callback загрузки и выгрузки экземпляра (mUnloadCb non-null - выгрузка разрешена);
    // результат "запись обработана" читают звенья цепочки
    int (*mLoadCb)(VrStateObj*, int);
    int (*mUnloadCb)(VrStateObj*, int);

    // Идемпотентно (зануляет указатели)
    ~ModuleRegistry() { Destroy(); }

    ModuleRegistry* Init();                                                    // 0x5E4A70 обнулить реестр
    void Destroy();                                                            // 0x5E4D80 снести всё содержимое
    ModuleRegistry* Clear();                                                   // 0x5E4CB0 очистка + сброс колбэков

    VrStateMod* FindByName(const char* name);                                  // 0x5E4E40 модуль по имени
    VrStateObj* GetById(int32 id);                                             // 0x5E52F0 запись по id
    int CreateById(int32 id, char* name);                                      // 0x5E50B0 создать запись под id
    int AllocClassBlock(int32 classIndex);                                     // 0x5E5050 выделить блок класса
    int RemoveById(int32 id);                                                  // 0x5E5190 удалить запись по id
    int SetObjData(int32 id, char* moduleName, uint32 size, const void* data); // 0x5E5230
    int BindObjByName(char* moduleName, VrStateObj* rec);                      // 0x5E53A0
    int BindAndSyncObj(char* moduleName, VrStateObj* rec, int hardUnload);     // 0x5E5440
    int NotifyLoaded(const char* name);                                        // 0x5E5380 активировать модуль
    int NotifyUnloaded(const char* name);                                      // 0x5E5360 деактивировать модуль
    int AddModule(char* name);                                                 // 0x5E4EE0 addmod - создать модуль
    int LoadFromStream(CfbStream* stream);                                     // 0x5E4AB0 десериализация сейва
    int SaveToStream(CfbStream* stream);                                       // 0x5E4B80 сериализация сейва
};
