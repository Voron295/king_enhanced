#pragma once
#include "core/common.h"
#include "game/scheme/SchemeItem.h"
#include "game/scheme/SchemeValue.h"

#include <vector>

// 0x64C118 - SchemeSymbol: символ/идентификатор Scheme-VM (тег 9). Идентификаторы
// конфигов (male/trucker/define) - Symbol, не String. Не интернируется: каждый
// maker - свежий объект и копия имени (с завершающим '\0').
class SchemeSymbol : public SchemeItem {
public:
    // 0x4B6580
    SchemeSymbol() {}

    // 0x4B66E0 - имя кладётся вместе с завершающим '\0'
    explicit SchemeSymbol(const char* name);

    // 0x4B6760

    virtual int TypeTag() { return kSchemeTagSymbol; }      // 0x4B65A0
    virtual const char* ToString() { return "Identifier"; } // 0x4B65B0

    // nullptr для пустого символа
    const char* GetName() const { return mName.data(); }

    std::vector<char> mName;
};

// 0x4B5320 - символ из C-строки *ppName (копия имени). ctx игнорируется.
SchemeValue Scheme_makeSymbolFromCStr(void* ctx, const char** ppName);

// 0x4B5240 - символ с пустым именем.
SchemeValue Scheme_makeSymbolEmpty();

// 0x4B5400 - то же, что FromCStr, но имя приходит строкой напрямую.
SchemeValue Scheme_makeSymbolFromLiteral(void* ctx, const char* name);

// 0x4B67C0 - главный предикат чтения конфигов: тег символа и совпадение имени
// без учёта регистра.
bool SchemeSymbol_NameEquals(SchemeValue* v, const char* str);
