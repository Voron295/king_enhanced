#include "game/scheme/SchemeSymbol.h"

#include "core/StringCompare.h"
#include "game/scheme/SchemeError.h"

#include <new>
#include <string.h>

// 0x4B66E0 - имя копируется вместе с завершающим нулём.
SchemeSymbol::SchemeSymbol(const char* name) {
    mName.insert(mName.end(), name, name + strlen(name) + 1);
}

// 0x4B5320. ctx не используется.
SchemeValue Scheme_makeSymbolFromCStr(void* ctx, const char** ppName) {
    (void)ctx;
    SchemeItem* obj = new SchemeSymbol(*ppName);
    return SchemeSymbolPtr(obj);
}

// 0x4B5240
SchemeValue Scheme_makeSymbolEmpty() {
    SchemeItem* obj = new SchemeSymbol();
    return SchemeSymbolPtr(obj);
}

// 0x4B5400 - имя приходит строкой напрямую.
SchemeValue Scheme_makeSymbolFromLiteral(void* ctx, const char* name) {
    (void)ctx;
    SchemeItem* obj = new SchemeSymbol(name);
    return SchemeSymbolPtr(obj);
}

// 0x4B67C0. Пустой символ (имя nullptr) разыменовывается при сравнении; в конфигах
// символы всегда именованные.
bool SchemeSymbol_NameEquals(SchemeValue* v, const char* str) {
    if ((uint8)v->mTag != kSchemeTagSymbol) {
        return false;
    }
    SchemeSymbol* sym = static_cast<SchemeSymbol*>(v->mObj);
    return CompareNoCase(str, sym->GetName()) == 0;
}
