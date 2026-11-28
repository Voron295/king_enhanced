#pragma once
#include "core/common.h"
#include "game/scheme/SchemeValue.h"

#include <stddef.h>
#include <vector>

// merchandise.sch - таблица типов грузов. Заказы ссылаются на груз индексом в
// этой таблице (MerchandiseId).
//
// Форма записи в конфиге (по расшифрованному merchandise.sch - tools/sch_tool):
//     ( <ключ> <упаковка> <масса> <объём>
//       ( <цена> <f28> <f20> (<флаги>) [<f50>] )
//       <f40> <f48> "<отображаемое имя>" )
// <упаковка> (символ CRATE/PACK/BOX/TON/KILO/UNIT/BARREL/...) и <цена> не читаются.
// Масса в кг: у упаковки TON она 1000, у KILO - 1.
//
// Денежные формулы:
//   награда за заказ: `(dist*K*0.001 + sqrt(mValueScale*Q)*(1.2 - mRewardDiscount)) * 3`,
//                     где Q - число упаковок, K = 115 или 40 по типу прицепа;
//   оценка партии:    `sqrt(mValueScale * Q) * 10`, у стоимости порчи - с множителем износа;
//   штраф/взятка:     сумма `mIllegalFineScale * 15000` по нелегальным грузам в
//                     машине (слот mMerch2Id).
//
// Прочие поля:
//   mRewardDiscount - коэффициент 0.2..1.0; в награду входит как `1.2 - mRewardDiscount`
//                     (чем больше, тем меньше платят);
//   mDurability     - прочность груза: у легальных равна mRewardDiscount, у нелегальных 1.0;
//                     потеря сохранности заказа от удара пропорциональна
//                     (1 - mDurability), панель заказа показывает её процентом;
//   mIconIndex      - индекс иконки 0..71 (у всех нелегальных 70), уходит в
//                     MerchandiseProperties::mIconIndex, которое никто не читает.
class Merchandise {
public:
    // Флаги по символам конфига. Бит "fuel" = требование цистерны.
    enum Flags {
        kIllegal  = 0x01, // illegal
        kForMafia = 0x02, // formafia
        kFuel     = 0x04, // fuel
        kCars     = 0x08, // cars
        kTrucks   = 0x10, // trucks
    };

    // Числовые поля, кроме флагов и mIllegalFineScale, разбор пишет всегда.
    Merchandise() = default;

    // Ключ - по refcount-протоколу (copy-ctor SchemeValue), имя - глубокой копией,
    // остальное почленно.
    Merchandise(const Merchandise& other)
        : mKey(other.mKey), mUnitWeight(other.mUnitWeight), mUnitVolume(other.mUnitVolume), mRewardDiscount(other.mRewardDiscount), mValueScale(other.mValueScale), mFlags(other.mFlags), mDurability(other.mDurability), mIconIndex(other.mIconIndex), mIllegalFineScale(other.mIllegalFineScale), mName(other.mName) {
    }

    // Присваивание в живом коде не используется.
    Merchandise& operator=(const Merchandise&) = delete;

    SchemeValue mKey;          // ключ груза как он лежит в конфиге
    double mUnitWeight {};     // масса упаковки, кг
    double mUnitVolume {};     // объём упаковки, м³
    double mRewardDiscount {}; // в награду входит как (1.2 - mRewardDiscount)
    double mValueScale {};     // масштаб денежной оценки партии (под корнем
                               // во всех трёх денежных формулах)
    int32 mFlags {};           // маска Flags
    double mDurability {};
    int32 mIconIndex {};
    // Штраф/взятка за нелегальный груз = mIllegalFineScale * 15000.
    // По умолчанию 1.0; в конфиге задаётся только у грузов с флагом illegal.
    double mIllegalFineScale {1.0};
    std::vector<char> mName;
};

inline std::vector<Merchandise> gMerchandises; // 0x68CCD8

// Груз по позиции в gMerchandises; позиция вне таблицы (в том числе -1) -> nullptr
inline const Merchandise* FindMerchandiseByIndex(int32 index) {
    if (index < 0 || static_cast<size_t>(index) >= gMerchandises.size()) {
        return nullptr;
    }
    return &gMerchandises[static_cast<size_t>(index)];
}

// Снимок записи груза для UI/HUD.
struct MerchandiseProperties {
    const char* mName;
    int32 mIconIndex;
    int32 mFlags;
    double mUnitWeight;
    double mUnitVolume;
    double mDurability;
};

// 0x440440 - снимок записи груза по индексу в gMerchandises. Индекс вне
// таблицы - фатальный ассерт (severity 100), раннего выхода нет.
void GetMerchandiseProperties(int32 merchId, MerchandiseProperties* out);

// 0x405440 - индекс груза в gMerchandises по символу-ключу, handle потребляется;
// не нашёл - фатальный ассерт ("Cannot find a
// merchandize class", Ai_main.cpp:1176).
int32 FindMerchandiseIndexBySymbol(SchemeValue symbol);

// 0x40C4E0 - прочитать merchandise.sch каталога уровня.
void LoadMerchandiseTable();

class AI_Town;

// 0x41B390 - случайный груз таблицы, у которого
// `flagsValue == (flagsMask & mFlags)`; нелегальные (бит kIllegal) предикат
// исключает всегда. Не нашёлся - мягкий ассерт "Can not find merchandise"
// (severity 200) и -1. Возврат - позиция в gMerchandises.
int32 PickMerchandiseByFlags(int32 flagsValue, int32 flagsMask);

// 0x41B450 - то же, но нелегальные грузы не исключаются (так
// fillTownOrder выбирает контрабанду); ассерт тот же, строка 5726.
int32 PickAnyMerchandiseByFlags(int32 flagsValue, int32 flagsMask);

// 0x41B510 - то же, но только из ассортимента города (AI_Town::mMerchIds);
// ассерта нет, пусто -> -1. Возврат - значение элемента вектора, то есть уже
// готовый индекс груза.
int32 PickTownMerchandise(AI_Town* town, int32 flagsValue, int32 flagsMask);
