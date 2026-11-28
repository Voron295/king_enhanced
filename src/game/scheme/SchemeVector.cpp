#include "game/scheme/SchemeVector.h"

#include "game/scheme/SchemeError.h"

// 0x4B6B10 - порвать ссылки на элементы, не разрушая сам вектор: вектор живёт
// дальше, поэтому release явный.
void SchemeVector::ReleaseChildren() {
    for (SchemeValue& item : mItems) {
        item = SchemeValue();
    }
}

// 0x4A2AC0
SchemeValue Scheme_makeVector(void* ctx, SchemeInterpreter* interp) {
    (void)ctx;
    SchemeItem* obj = new SchemeVector(interp);
    return SchemeVectorPtr(obj);
}
