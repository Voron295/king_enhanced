#pragma once
#include "core/common.h"

class ModuleRegistry;
class VrStateMod;
class CfbStream;

// Запись одного анимобъекта ("anmobj") - экземпляра модуля vrStateMod. Хранится и в
// ModuleRegistry::mClassBlocks[class][obj], и в списке экземпляров своего модуля
class VrStateObj {
public:
    // Упаковка mId: класс * kIdClassStride + номер объекта; класс / 100 - группа
    enum : int32 {
        kIdClassStride = 1000,
        kIdGroupStride = 100000,

        kClassVehicle     = 100, // машина записи игрока
        kClassSemitrailer = 101, // полуприцеп-презент
        kClassTrashBase   = 200, // + номер AO придорожного объекта
        kClassCopter      = 300,

        kGroupVehicles = 1,
        kGroupTrash    = 2,
        kGroupCopter   = 3
    };

    // Значения mState
    enum : int32 {
        kStateUnloaded = 0,
        kStateLoaded   = 1,
        kStateDeferred = 2 // ждёт подгрузки по бюджету
    };

    // Биты mFlags
    enum : uint8 {
        kFlagPinned = 0x1 // не подгружается вместе с модулем
    };

    int32 mState;
    int32 mId;
    uint8 mFlags;
    VrStateMod* mModule;  // модуль-владелец
    int32 mMemSize;       // вклад в бюджет видеопамяти
    int32 mPayloadSize;   // размер mPayload в байтах
    void* mPayload;       // владеемый дескриптор
    void* mSpawned;       // порождённый игровой объект (Vehicle*)

    VrStateObj(int32 id); // 0x5E45E0
    VrStateObj(const VrStateObj&)            = delete;
    VrStateObj& operator=(const VrStateObj&) = delete;
    ~VrStateObj();                            // 0x5E46C0
    void StreamByBudget(ModuleRegistry* reg); // 0x5E4880 подгрузить по бюджету
    void Unload(ModuleRegistry* reg);         // 0x5E4950 выгрузить экземпляр
    void ReadPayload(CfbStream* stream);      // 0x5E4610 читать дескриптор из потока
    void WritePayload(CfbStream* stream);     // 0x5E4680 писать дескриптор в поток
};
