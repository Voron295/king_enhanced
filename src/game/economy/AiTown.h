#pragma once
#include "core/common.h"
#include "game/economy/TownId.h"
#include "game/economy/TownNode.h"
#include "game/economy/TownOrder.h"
#include "game/scheme/SchemeValue.h"
#include "math/Vector3.h"

#include <stddef.h>
#include <vector>

// Город AI-мира - запись `town` файлов ENV/mod_*.sch.
//
// Форма записи (оракул - расшифрованные mod_*.sch, tools/sch_tool):
//   ( town  TOWN_AA  "Название"  10  ()
//       ( ( node "node_store_1000" unload ) ( node "node_store_1001" ) ... )
//       ()
//       ( ( RDIAMOND 100 ) ( C_MAIL 0 ) ... )
//       ( 5000 ) )
// Позиционно: [1] ключ-символ, [2] отображаемое имя, [3] id, [4] необязательное
// число -> mFlags (в стоке взведено только у городков-АЗС: `TOWN_AC_GS0 ...
// 31 2`), [5] список точек, [6] пропускается, [7] список товаров (цена в паре
// игнорируется), [8] картографический блок.

class AI_Town {
public:
    // Биты mFlags
    enum : int32 {
        kFlagSellsFuel  = 0x1, // среди грузов города есть топливо (MarkTownsSellingFuel)
        kFlagGasStation = 0x2  // городок-АЗС (из конфига), на карте значок заправки
    };

    // Имя-ключ копируется вместе с завершающим '\0'.
    explicit AI_Town(const char* keyName);

    std::vector<char> mName;        // 0x00 - ключ города (символ записи)
    std::vector<char> mDisplayName; // 0x0C - вторая строка записи
    int32 mTownId {-1};             // 0x18 - id из конфига (init -1);
                                    //        уезжает в dNode::mDataId
    std::vector<TownNode> mNodes;   // 0x1C - точки города на дорожной сети
    std::vector<int32> mMerchIds;   // 0x28 - индексы грузов gMerchandises,
                                    //        которыми город торгует
    // Опорный узел города для маршрутных трассировок: mNodeId последней точки
    // города с флагом TownNode::kUnload (ставит PublishTownUnloadNodes), init -1.
    int32 mUnloadNodeId {-1};
    // Init -1; ставится, если в картографическом блоке записи встретилась
    // одиночная строка - имя узла-метки города на карте ("mapBenzo_ac").
    int32 mCenterNodeId {-1}; // 0x44
    // Два списка узлов из картографического блока: каждый вложенный список строк
    // наполняет очередной элемент. В стоке это четвёрки имён вида
    // ("map_town_adh" "map_town_ad" "map_town_ad" "map_town_adl") и четвёрка
    // узлов-целей. Вложенные списки сверх двух пропускаются.
    std::vector<int32> mNodeLists[2]; // 0x48, 0x54
    // Init 0; необязательный 5-й элемент записи кладёт сюда число из конфига.
    int32 mFlags {}; // 0x60
    // Кеш расстояний до всех городов (индекс - позиция в gTowns, не mTownId);
    // наполняет BuildTownRouteDistanceCache.
    std::vector<double> mRouteDistanceCache; // 0x64

    // 0x404FE0 - опорный узел города для маршрутных запросов:
    // mUnloadNodeId, а если там -1 - первая точка города с валидным mNodeId.
    int32 GetRouteNodeId() const;
};

inline std::vector<AI_Town*> gTowns; // 0x68CEE0

// Город по позиции в gTowns; позиция вне реестра (в том числе -1) -> nullptr
inline AI_Town* FindTownByIndex(int32 index) {
    if (index < 0 || static_cast<size_t>(index) >= gTowns.size()) {
        return nullptr;
    }
    return gTowns[static_cast<size_t>(index)];
}

// 0x40EA40 - разбор одной записи `town`, handle потребляется. Возвращает новый
// город; в реестр его кладёт вызыватель.
AI_Town* LoadTownFromScheme(SchemeValue entry);

// 0x68D120 - момент последней загрузки заказа в технику: окно тишины, в котором
// formOrders не трогает доски городов. xAiStartWorld ставит -2000.0 (то есть
// окно заведомо истекло), дальше его двигает только loadOrder_.
inline double gLastOrderLoadTime = 0.0;

// 0x41B990 - периодический job "formOrders" (10 с): истечь просроченные заказы
// на досках городов и заполнить освободившиеся слоты.
void formOrders();

struct Ran3State;

// 0x404E90 - случайный город, торгующий грузом merchId; нет -> -1.
// Возврат - позиция в gTowns. Генератор - gAiRan3.
int32 PickTownSellingMerchandise(int32 merchId);

// 0x404EE0 - случайный город-покупатель груза merchId относительно города
// `from`; нет -> -1. Возврат - позиция в gTowns. Генератор - параметр.
int32 PickDestinationTown(AI_Town* from, int32 merchId, Ran3State* gen);

// 0x4053F0 - город назначения нового заказа доски города `from`
// под груз merchId (взвешенный жребий gAiRan3); нет -> -1. Возврат - позиция
// в gTowns.
int32 PickOrderDestinationTown(AI_Town* from, int32 merchId);

// 0x404F30 - равновероятный город, отличный от town; нет -> -1.
int32 PickOtherTown(AI_Town* town, Ran3State* gen);

// 0x440600 - координаты опорного узла города. Без узла -
// фатальный ассерт.
void GetAiTownCoordinates(Vector3* out, const AI_Town* town);

// 0x440BA0 - то же по позиции города в gTowns.
void GetTownCoordinates(Vector3* out, int32 town);

// 0x440A00 - точка подписи города на карте: mapResolution -
// ступень карты (выбор mNodeLists), screenResolution - ступень экрана.
Vector3 GetTownNameCoordinates(int32 town, int32 mapResolution, uint32 screenResolution);
