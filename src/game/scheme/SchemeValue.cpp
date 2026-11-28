#include "game/scheme/SchemeValue.h"

#include "core/StringCompare.h"
#include "game/scheme/SchemeError.h"
#include "game/scheme/SchemeItem.h"
#include "game/scheme/SchemeNumber.h"
#include "game/scheme/SchemePair.h"
#include "game/scheme/SchemeString.h"
#include "game/scheme/SchemeSymbol.h"
#include "game/scheme/SchemeVector.h"

#include <new>

// 0x4104A0
//   immediate -> перенос всех трёх слотов (refcount не трогается);
//   heap+obj  -> mAux = 0, копия obj/tag, ++obj->refcount;
//   heap+null -> обнуление obj/tag.
SchemeValue::SchemeValue(const SchemeValue& src) {
    if (src.mTag & kImmediateBit) {
        mTag = src.mTag;
        mObj = src.mObj;
        mAux = src.mAux;
    } else {
        mAux = 0;
        if (src.mObj) {
            mObj = src.mObj;
            mTag = src.mTag;
            src.mObj->AddRef();
        } else {
            mObj = 0;
            mTag = 0;
        }
    }
}

// 0x4A84A0. Все три слота пишутся безусловно, владение и тег берутся только для
// не-null объекта. Тег усечён до байта, поэтому immediate-бит у такого handle
// взведён быть не может.
SchemeValue::SchemeValue(SchemeItem* obj) {
    mObj = obj;
    mAux = 0;
    mTag = 0;
    if (obj) {
        obj->AddRef();
        mTag = (uint32)(obj->TypeTag() & 0xFF);
    }
}

// 0x40EA10. Immediate или null-obj -> ничего; иначе --refcount и при нуле delete obj.
SchemeValue::~SchemeValue() {
    if ((mTag & kImmediateBit) == 0 && mObj) {
        if (mObj->DecRef() == 0) {
            delete mObj;
        }
    }
}

// 0x4A6740. Две половины:
//  (1) отпустить старое значение: если obj не null и не immediate - --refcount,
//      и при нуле delete, но только если тройка src отличается от старой
//      (самоприсваивание объект не убивает);
//  (2) принять новое: immediate - перенос всех трёх слотов; heap - mAux = 0 и
//      копия obj/tag с ++refcount, для null-obj обнуление obj/tag.
SchemeValue& SchemeValue::operator=(const SchemeValue& src) {
    if (mObj && (mTag & kImmediateBit) == 0) {
        SchemeItem* old = mObj;
        if (old->DecRef() == 0 && (old != src.mObj || mTag != src.mTag || mAux != src.mAux)) {
            delete old;
        }
    }
    if (src.mTag & kImmediateBit) {
        mTag = src.mTag;
        mObj = src.mObj;
        mAux = src.mAux;
    } else {
        mAux = 0;
        if (src.mObj) {
            mObj = src.mObj;
            mTag = src.mTag;
            src.mObj->AddRef();
        } else {
            mObj = 0;
            mTag = 0;
        }
    }
    return *this;
}

// 0x455A70. Требует не-null и не-immediate; иначе Scheme-ассерт (код 0 = пустое
// значение, код 4 = immediate). Срабатывает лишь на ошибках конфига.
SchemeItem* SchemeValue::Deref() {
    if (!mObj) {
        Scheme_AssertNonNull(0, 1);
    }
    if (mTag & kImmediateBit) {
        Scheme_AssertNonNull(4, 1);
    }
    return mObj;
}

// 0x4B67F0 - равенство ключей: тройка слотов либо два символа с равными без учёта
// регистра именами. Сначала дешёвое сравнение слотов, потом теги и сравнение имён.
bool SchemeValue::KeyEquals(const SchemeValue& other) const {
    if (mObj == other.mObj && mTag == other.mTag && mAux == other.mAux) {
        return true;
    }
    return static_cast<uint8>(mTag) == kSchemeTagSymbol && static_cast<uint8>(other.mTag) == kSchemeTagSymbol && CompareNoCase(static_cast<SchemeSymbol*>(mObj)->GetName(), static_cast<SchemeSymbol*>(other.mObj)->GetName()) == 0;
}

// ============================================================================
//  Конструкторы типизированных хендлов: если src.mObj непуст - проверка тега через
//  TypeTag() и копия с ++refcount, иначе ассерт типа с именем из ToString().
//  mAux остаётся 0. Хвосты makers - та же проверка из сырого объекта, тег берётся
//  усечённым TypeTag().
// ============================================================================
static void SchemeValue_CopyChecked(SchemeValue* self, const SchemeValue& src, int kind, const char* typeName) {
    if (src.mObj) {
        if (src.mObj->TypeTag() == kind) {
            self->mObj = src.mObj;
            self->mTag = src.mTag;
            src.mObj->AddRef();
        } else {
            Scheme_AssertType(2, 1, src.mObj->ToString(), typeName);
        }
    }
}

static void SchemeValue_AdoptChecked(SchemeValue* self, SchemeItem* obj, int kind, const char* typeName) {
    if (obj) {
        if (obj->TypeTag() == kind) {
            self->mObj = obj;
            self->mTag = (uint8)obj->TypeTag();
            obj->AddRef();
        } else {
            Scheme_AssertType(2, 1, obj->ToString(), typeName);
        }
    }
}

// 0x455950
SchemeNumberPtr::SchemeNumberPtr(const SchemeValue& src) {
    SchemeValue_CopyChecked(this, src, kSchemeTagNumber, "Number");
}
SchemeNumberPtr::SchemeNumberPtr(SchemeItem* obj) {
    SchemeValue_AdoptChecked(this, obj, kSchemeTagNumber, "Number");
}

// 0x4559E0
SchemeStringPtr::SchemeStringPtr(const SchemeValue& src) {
    SchemeValue_CopyChecked(this, src, kSchemeTagString, "String");
}
SchemeStringPtr::SchemeStringPtr(SchemeItem* obj) {
    SchemeValue_AdoptChecked(this, obj, kSchemeTagString, "String");
}

// 0x44CCC0
SchemeSymbolPtr::SchemeSymbolPtr(const SchemeValue& src) {
    SchemeValue_CopyChecked(this, src, kSchemeTagSymbol, "Identifier");
}
SchemeSymbolPtr::SchemeSymbolPtr(SchemeItem* obj) {
    SchemeValue_AdoptChecked(this, obj, kSchemeTagSymbol, "Identifier");
}

// 0x44CD70
SchemePairPtr::SchemePairPtr(const SchemeValue& src) {
    SchemeValue_CopyChecked(this, src, kSchemeTagPair, "Pair");
}
SchemePairPtr::SchemePairPtr(SchemeItem* obj) {
    SchemeValue_AdoptChecked(this, obj, kSchemeTagPair, "Pair");
}

// хвост makeVector
SchemeVectorPtr::SchemeVectorPtr(SchemeItem* obj) {
    SchemeValue_AdoptChecked(this, obj, kSchemeTagVector, "Vector");
}

// хвост опенеров SchemeFilePort / пролог .sch-загрузчиков
SchemePortPtr::SchemePortPtr(const SchemeValue& src) {
    SchemeValue_CopyChecked(this, src, kSchemeTagPort, "Port");
}
SchemePortPtr::SchemePortPtr(SchemeItem* obj) {
    SchemeValue_AdoptChecked(this, obj, kSchemeTagPort, "Port");
}

// 0x4A1D80 - тег 8, Char. Копирует все три слота безусловно (refcount не
// участвует), и только после этого проверяет: immediate-бит взведён (код 6) и
// tag-байт == 8. Сообщение типа берёт ожидаемое имя без фактического.
SchemeCharPtr::SchemeCharPtr(const SchemeValue& src) {
    mObj = src.mObj;
    mAux = src.mAux;
    mTag = src.mTag;
    if ((src.mTag & kImmediateBit) == 0) {
        Scheme_AssertNonNull(6, 1);
    }
    if ((uint8)src.mTag != kSchemeTagChar) {
        Scheme_AssertTypeExpected(2, kSchemeTagItem, "Char");
    }
}

// 0x44CE00. Две половины:
//  (1) release старого значения без проверки immediate-бита - refcount
//      декрементится у любого не-null mObj; delete только если тройка src отличается;
//  (2) принятие нового требует Pair, иначе ассерт типа; mAux зануляется в обеих
//      ветках (и при null-obj тоже).
SchemePairPtr& SchemePairPtr::operator=(const SchemeValue& src) {
    if (mObj) {
        SchemeItem* old = mObj;
        if (old->DecRef() == 0 && (old != src.mObj || mTag != src.mTag || mAux != src.mAux)) {
            delete old;
        }
    }
    if (src.mObj) {
        if (src.mObj->TypeTag() == kSchemeTagPair) {
            mObj = src.mObj;
            mTag = src.mTag;
            mObj->AddRef();
            mAux = 0;
        } else {
            Scheme_AssertType(2, 1, src.mObj->ToString(), "Pair");
        }
    } else {
        mObj = 0;
        mTag = 0;
        mAux = 0;
    }
    return *this;
}

// 0x492690. ctx не используется. Immediate-значение: mObj = value (0/1) сырым
// payload'ом (бит 0x10000 в теге гарантирует, что obj-слот не разыменуется),
// mAux = 0, mTag = 0x10007.
SchemeValue Scheme_makeBool(void* ctx, int value) {
    (void)ctx;
    SchemeValue r;
    r.mObj = reinterpret_cast<SchemeItem*>(static_cast<intptr_t>(value));
    r.mAux = 0;
    r.mTag = SchemeValue::kImmediateBit | kSchemeTagBool;
    return r;
}

// 0x49C650 - immediate-char: mObj = code (сырой payload), mTag = 0x10008.
SchemeValue Scheme_makeChar(void* ctx, int code) {
    (void)ctx;
    SchemeValue r;
    r.mObj = reinterpret_cast<SchemeItem*>(static_cast<intptr_t>(code));
    r.mAux = 0;
    r.mTag = SchemeValue::kImmediateBit | kSchemeTagChar;
    return r;
}
