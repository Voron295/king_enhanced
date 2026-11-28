#pragma once
#include "core/common.h"
#include "core/rlist.h"
#include "game/economy/OrderInfo.h"
#include "game/road/Road.h" // PositionId
#include "math/Matrix.h"
#include "math/dVector3.h"

#include <stddef.h>

struct VehicleOrders;

// Презент - неуправляемый объект на занятом pos-узле дорожной сети: цистерна,
// контейнер, полуприцеп (в том числе гружёный - "миссия"), припаркованная
// машина или дорожная техника. Раскладывается по миру при старте уровня и
// подсевается job'ом updatePresents.

struct TownOrder;

class Present {
public:
    // Биты mFlags
    enum Flags {
        kFuel        = 0x010, // цистерна           (pos_hidden)
        kSemitrailer = 0x020, // полуприцеп         (pos_base)
        kCargo       = 0x040, // с грузом: контейнер (pos_hidden) либо, вместе
                              //           с kSemitrailer, "миссия" (pos_road)
        kParked   = 0x080,    // припаркованная машина (pos_parking)
        kRoadwork = 0x400,    // дорожная техника на узле работ (+ kParked)
        // Род презента: kFuel, kSemitrailer, kCargo, kSemitrailer | kCargo либо kParked
        kKindMask = 0x0F0,
    };

    // Значение mMagic живой записи
    enum : int32 {
        kMagicAlive = 0x12345678
    };

    Present() = default;

    // Слот VR-модуля презента (-1 - модуль не назначен).
    int32 mVrId {-1};           // 0x00
    int32 mMagic {kMagicAlive}; // 0x04
    int32 mFlags {};            // 0x08 - Flags
    // Всегда -1; никем не читаются, но ходят через запись PRNT сохранения.
    int32 mReservedA {-1}; // 0x0C
    int32 mReservedB {-1}; // 0x10
    // Блок заказов - есть только у полуприцепов (фазы pos_base / pos_road);
    // у "миссии" в нём лежит один DeliveryOrder.
    VehicleOrders* mOrders {}; // 0x14
    int32 mNodeId {-1};        // 0x18 - позиция узла в gNodes (не dNode::mId)
    dVector3 mPos {};          // 0x20 - координаты узла
    PositionId mPosId;         // 0x38 - та же точка на дорожной сети
    TownOrder* mCargo {};      // 0x58 - груз контейнера (pos_hidden с kCargo), иначе 0
    // Время появления: у припаркованных машин и дорожной техники - GetAiGameTime(),
    // у остальных DBL_MAX.
    double mSpawnTime {1.7976931348623158e308}; // 0x60
    // Полуприцеп отцеплен игроком, а не разложен миром. У мирового дедлайн
    // первого заказа запускается в момент подбора, у брошенного игроком уже идёт;
    // job'ы истечения заказов и уборки полуприцепов обслуживают только брошенные.
    uint8 mDroppedByPlayer {}; // 0x68
    int32 mTrashBoxId {-1};    // 0x6C - позиция записи в gTrashBoxes, -1 - рулетка ничего не выбрала
};

// Реестр презентов. PresentId - итератор списка, хендл передаётся по значению.
typedef rlist<Present*> PresentList;
typedef PresentList::Node PresentNode;
typedef PresentList::iterator PresentId;

inline PresentList gPresents = PresentList::Make(); // 0x68CF8C

// Счётчики живых презентов по родам; каждый сравнивается со своей квотой из
// game.cnf.
inline int32 gPresentCountFuel         = 0; // 0x68A988
inline int32 gPresentCountSemitrailers = 0; // 0x68D03C
inline int32 gPresentCountMissions     = 0; // 0x68D104
inline int32 gPresentCountContainers   = 0; // 0x68D004
// Один счётчик на припаркованные машины и дорожную технику.
inline int32 gPresentCountParked = 0; // 0x68CF54

// Снимок презента, заполняет GetPresentData 0x41C0D0. Диапазон 0x50..0x10F -
// OrderInfo.
struct PresentData {
    int32 mFlags {};            // 0x000 - Present::mFlags
    Matrix mMatrix;             // 0x004 - базис и позиция презента
    Vector3 mPos;               // 0x034 - Present::mPos во float
    const char* mModuleName {}; // 0x040 - модуль дорожной сети
    const char* mRoomName {};   // 0x044 - комната дорожной сети
    int32 mRoomId {-1};         // 0x048
    int32 mModuleId {-1};       // 0x04C
    OrderInfo mOrder;           // 0x050
    // Вид техники презента: из EVehicle блока заказов либо из записи
    // gTrashBoxes; -1, если нет ни того, ни другого.
    int32 mTechIndex {-1}; // 0x110
    int32 mColorId {-1};   // 0x114

    PresentData() = default;
};

// 0x43F970 - флаги презента; невалидный хендл - фатальный ассерт.
int32 PresentIdGetFlags(PresentId id);

// 0x456F60 - у узла нет презента либо сбит маркер живости.
int IsPresentIdInvalid(PresentId id);

// Фатальный ассерт "Invalid id (PresentId)" (severity 100 завершает игру).
void AimsPresentAssert(int32 line);

// 0x41C0D0 - снимок презента для UI, HUD и карты.
// player == gPlayersPool.end() - без пересчёта заказа под игрока.
void GetPresentData(PlayerId player, PresentId present, PresentData* out);

// 0x41F330 - игрок подбирает презент: у полуприцепа его
// блок заказов переезжает игроку в SVEH, затем презент снимается с реестра.
// У припаркованной машины - мягкий ассерт и выход.
void PickPresentNow(PlayerId player, PresentId present);

// 0x41F840 - то же отложенно: в начало списка job'ов встаёт одноразовый
// "PresentPick", который зовёт PickPresentNow.
void SchedulePickPresent(PlayerId player, PresentId present);

// Событие колбэка реестра презентов (gRacePlayerCallback)
enum : int32 {
    kPresentEventSpawn  = 1, // завести анимобъект презента
    kPresentEventRemove = 4  // выгрузить
};

// 0x4D8BE0 - колбэк реестра презентов (gRacePlayerCallback) на события
// kPresentEvent*. handle - узел gPresents.
int PresentModuleCallback(void* handle, int event);
