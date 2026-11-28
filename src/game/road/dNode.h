#pragma once
#include "core/common.h"
#include "math/dVector3.h"

#include <vector>

class dRoad;
class dRoom;
class NodeEvent;
class WayModule;

// Узел сети. Создаёт Way::LoadAllFiles.
class dNode {
public:
    // Биты mFlags
    enum : int32 {
        kFlagTownLoad   = 0x1,  // точка погрузки города
        kFlagTownUnload = 0x2,  // точка разгрузки города
        kFlagParking    = 0x4,  // точка парковки
        kFlagIsolated   = 0x8,  // изолированный: без таблиц маршрутов, не цель и не анкер
        kFlagOccupied   = 0x10, // занят предметом Present
        kFlagRoamTarget = 0x40, // цель случайного маршрута для всех, кроме дальнобойщиков
        kFlagHasBasis   = 0x80  // базис записан из узла-источника
    };

    // Байт таблицы маршрутов mRouteTables
    enum : uint8 {
        kRouteCodeListShift   = 7,    // бит 7 - список дорог: mList20 при 1, mList14 при 0
        kRouteCodeIndexMask   = 0x7F, // индекс дороги в списке
        kRouteCodeUnreachable = 0x7F,
        kRouteCodeUnknown     = 0xFF  // ещё не посчитан
    };

    std::vector<char> mName;     // имя узла (строка с NUL; авто-узлы
                                 // сборщика - "anode")
    int mFlags;                  // init 0
    int mId {};                  // id узла (== NodeId.mId);
                                 // пишет пасс нумерации
    std::vector<dRoad*> mList14; // дороги, начинающиеся в этом узле (сборщик
                                 // Way::BuildRoadFromAnchors пушит dRoad*)
    std::vector<dRoad*> mList20; // дороги, заканчивающиеся в этом узле
    dVector3 mPos;               // координаты узла; ctor
                                 // зануляет, загрузчик пишет из анкера
    dVector3 mBasisRight;        // init {1,0,0}; при kFlagHasBasis
    dVector3 mBasisTop;          // init {0,1,0}; загрузчик копирует
    dVector3 mBasisAt;           // init {0,0,1}; базис из записи
    dVector3 mBasisPos;          // init {0,0,0}; источника
    // Куда узел приписан. Раскладывают инициализаторы мира:
    // PublishTownNodes ставит mTownIndex/mDataId/mDataInternalId и бит 1 (точка
    // погрузки) либо 2 (разгрузки); PublishParkingNodes - mParkingId, бит 4 и ту
    // же пару mDataId/mDataInternalId. Смысл mDataId/mDataInternalId
    // зависит от бита в mFlags: город (id города + номер точки в городе) либо
    // парковка (id парковки + номер точки на ней).
    int mTownIndex;      // init -1; позиция города в gTowns
    int mParkingId;      // init -1; позиция парковки в gParkings
    int mDataId;         // init -1
    int mDataInternalId; // init -1
    dRoom* mRoom;        // комната: roomName / id -> rp.mRoomId (init 0)
    WayModule* mModule;  // модуль: moduleName / id -> rp.mModuleId (init 0)
    // Событие узла (запись `nodeevent` файлов mod_*.sch); вешает
    // LoadAiWorldSchemeFile. Init 0.
    NodeEvent* mNodeEvent;
    // Next-hop таблицы маршрутизатора по режиму (0/1), байт kRouteCode* на узел
    // назначения. Выделяет и заливает kRouteCodeUnknown ResetAiRouteTables в
    // конце загрузки уровня - только узлам без kFlagIsolated; ctor зануляет
    // указатели.
    uint8* mRouteTables[2];

    // Полная инициализация нового узла. Создаёт только загрузчик.
    dNode(const char* name);
    // Сносит событие узла, оба списка дорог и имя; mRouteTables не освобождаются.
    ~dNode();
    // Имена равны? Возврат 1/0.
    int CompareNames(const dNode* other) const;
};
