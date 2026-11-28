#pragma once
#include "core/common.h"
#include "game/scheme/SchemeItem.h"
#include "game/scheme/SchemeValue.h"

#include <vector>

// 0x64C128 - SchemeVector: вектор Scheme (тег 10), элементы держат ссылки.
// В игровых .sch векторов нет - тип нужен ради полноты ридера.
class SchemeVector : public SchemeCollectable {
public:
    // 0x4B6850 - база вшивает вектор в GC-список. Аллокация - глобальный new.
    explicit SchemeVector(SchemeInterpreter* interp)
        : SchemeCollectable(interp) {}

    virtual int TypeTag() { return kSchemeTagVector; }  // 0x4B6890
    virtual const char* ToString() { return "Vector"; } // 0x4B68A0
    virtual void ReleaseChildren();                     // 0x4B6B10

    std::vector<SchemeValue> mItems;
};

// 0x4A2AC0 - вектор из глобальной кучи, вшитый в GC-список. ctx игнорируется.
SchemeValue Scheme_makeVector(void* ctx, SchemeInterpreter* interp);
