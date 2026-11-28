#pragma once
#include "core/common.h"
#include "game/scheme/SchemeItem.h"
#include "game/scheme/SchemeValue.h"

#include <vector>

// 0x64C108 - SchemeString: строковое value Scheme-VM (тег 3). В конфигах это
// строковые литералы ("...") - имена файлов, отображаемые названия; ключи и
// идентификаторы (male/trucker) - это SchemeSymbol (тег 9).
class SchemeString : public SchemeItem {
public:
    // 0x4B6340
    SchemeString() {}

    // 0x4B6520. Аллокация - глобальный new/delete, классового operator new нет.

    virtual int TypeTag() { return kSchemeTagString; }  // 0x4B6360
    virtual const char* ToString() { return "String"; } // 0x4B6370

    // nullptr для пустой строки
    const char* GetText() const { return mText.data(); }

    std::vector<char> mText;
};

// 0x4A27C0 - пустая строка (содержимое дописывает ридер).
SchemeValue Scheme_makeString();
