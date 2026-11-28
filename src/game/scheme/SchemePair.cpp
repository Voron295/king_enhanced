#include "game/scheme/SchemePair.h"

#include "game/scheme/SchemeError.h"

// 0x408050. Копия car с ++refcount.
SchemeValue SchemePair_Car(SchemeValue& pair) {
    SchemePair* p = static_cast<SchemePair*>(pair.mObj);
    return p->mCar;
}

// 0x4091F0
SchemeValue SchemePair_Cdr(SchemeValue& pair) {
    SchemePair* p = static_cast<SchemePair*>(pair.mObj);
    return p->mCdr;
}

// 0x4080B0 / 0x408140 - car/cdr с проверками Deref (код 0 = пустое значение,
// код 4 = immediate).
SchemeValue SchemePair_CarChecked(SchemeValue& pair) {
    SchemePair* p = static_cast<SchemePair*>(pair.Deref());
    return p->mCar;
}

SchemeValue SchemePair_CdrChecked(SchemeValue& pair) {
    SchemePair* p = static_cast<SchemePair*>(pair.Deref());
    return p->mCdr;
}

// 0x4AF830 - элемент списка: index раз по cdr (каждый узел обязан быть парой),
// затем car текущего (или nil, если цепочка кончилась раньше). Курсором служит
// сам by-value параметр. Продвижение - одно присваивание: operator= уже делает
// release старого с alias-проверкой, ручной release дал бы двойной декремент.
SchemeValue Scheme_Nth(int index, SchemeValue list) {
    bool ranOut = false; // цепочка кончилась (не пара) раньше, чем прошли index узлов
    for (int i = 0; i < index; ++i) {
        if ((uint8)list.mTag != kSchemeTagPair) {
            ranOut = true;
            break;
        }
        list = SchemePair_Cdr(list);
    }

    if (ranOut || (uint8)list.mTag != kSchemeTagPair) {
        return SchemeValue(); // nil
    }
    return SchemePair_Car(list);
}

// 0x4B1280 - база вшивает пару в GC-список интерпретатора; оба handle пусты.
SchemePair::SchemePair(SchemeInterpreter* interp)
    : SchemeCollectable(interp) {
}

// 0x4B1490 - порвать ссылки на детей, не разрушая саму пару (сборщик циклов).
// Пара живёт дальше, поэтому release явный: каждый handle получает пустое значение.
void SchemePair::ReleaseChildren() {
    mCar = SchemeValue();
    mCdr = SchemeValue();
}

// 0x4A2C80. ctx не используется.
SchemeValue Scheme_makePair(void* ctx, SchemeInterpreter* interp) {
    (void)ctx;
    SchemeItem* obj = new SchemePair(interp);
    return SchemePairPtr(obj);
}
