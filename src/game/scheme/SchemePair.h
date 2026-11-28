#pragma once
#include "core/common.h"
#include "game/scheme/SchemeItem.h"
#include "game/scheme/SchemeValue.h"

// 0x64C054 - SchemePair: cons-пара (тег 2) с двумя инлайн value-handle car и cdr.
// Список - цепочка пар по cdr; пара участвует в GC-списке.
class SchemePair : public SchemeCollectable {
public:
    // Пул класса 0x2C
    static void* operator new(size_t size) { return SchemeCollectablePool_Alloc((uint32)size); }
    static void operator delete(void* p) { SchemeCollectablePool_Free(p); }

    // 0x4B1280 - база вшивает пару в GC-список интерпретатора; оба handle пусты.
    explicit SchemePair(SchemeInterpreter* interp);

    virtual int TypeTag() { return kSchemeTagPair; }  // 0x4914E0
    virtual const char* ToString() { return "Pair"; } // 0x4B12D0
    virtual void ReleaseChildren();                   // 0x4B1490

    SchemeValue mCar;
    SchemeValue mCdr;
};

// 0x408050 / 0x4091F0 - копия car/cdr пары с ++refcount. pair.mObj не проверяется
// на null: nil разыменовывается.
SchemeValue SchemePair_Car(SchemeValue& pair);
SchemeValue SchemePair_Cdr(SchemeValue& pair);

// 0x4080B0 / 0x408140 - те же примитивы с проверками Deref (не-null и не-immediate).
// Ими написаны разборщики конфигов, где nil посреди записи - фатальная ошибка конфига.
SchemeValue SchemePair_CarChecked(SchemeValue& pair);
SchemeValue SchemePair_CdrChecked(SchemeValue& pair);

// Продвинуть курсор по списку: cursor = cdr(cursor).
inline void Scheme_AdvanceCdr(SchemeValue& cursor) {
    cursor = SchemePair_Cdr(cursor);
}

// 0x4AF830 - 0-индексный доступ к элементу списка: index раз по cdr, затем car.
SchemeValue Scheme_Nth(int index, SchemeValue list);

// 0x4A2C80 - cons-пара из collectable-пула; ctor вшивает её в GC-список
// интерпретатора. ctx игнорируется.
SchemeValue Scheme_makePair(void* ctx, SchemeInterpreter* interp);
