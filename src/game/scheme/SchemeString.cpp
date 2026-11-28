#include "game/scheme/SchemeString.h"

#include "game/scheme/SchemeError.h"

// 0x4A27C0 - пустая строка, содержимое дописывает ридер.
SchemeValue Scheme_makeString() {
    SchemeItem* obj = new SchemeString();
    return SchemeStringPtr(obj);
}
