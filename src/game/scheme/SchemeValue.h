#pragma once
#include "core/common.h"
#include "game/scheme/SchemeItem.h"

// SchemeValue - 12-байтовый value-handle Scheme-VM (стек-значение / инлайн-поле).
// Держит либо immediate-значение (число/bool/char/nil, без refcount), либо
// указатель на heap value-объект (SchemeItem) с refcount. Это смарт-хендл:
// параметр-handle по значению разрушает вызываемая сторона, car/cdr/makers/ридеры
// возвращают SchemeValue по значению.
class SchemeValue {
public:
    static const uint32 kImmediateBit = 0x10000;

    SchemeItem* mObj; // heap value-объект (0 для nil, payload у immediate)
    int32 mAux;       // вспомогательное поле (для heap-значений копия обнуляет)
    uint32 mTag;      // младший байт - kSchemeTag*, бит 0x10000 - immediate

    SchemeValue()
        : mObj(0), mAux(0), mTag(0) {}

    // 0x4104A0. Immediate - перенос всех трёх слотов без refcount; heap - mAux
    // обнуляется, копия obj/tag, ++refcount.
    SchemeValue(const SchemeValue& src);

    // 0x4A84A0 - взять владение сырым объектом (++refcount), тег - из TypeTag(),
    // усечённый до байта: immediate-бит у такого handle не взведён.
    explicit SchemeValue(SchemeItem* obj);

    // 0x4A6740 - отпустить старое значение и принять новое. При обнулении refcount
    // объект удаляется только если тройка {obj,aux,tag} src отличается от старой -
    // самоприсваивание объект не убивает.
    SchemeValue& operator=(const SchemeValue& src);

    // 0x40EA10 - immediate или null-obj - ничего; иначе --refcount и при нуле delete obj.
    ~SchemeValue();

    bool IsImmediate() const { return (mTag & kImmediateBit) != 0; }

    // 0x4091C0 - равенство тройки слотов (порядок сравнений: mObj, mTag, mAux).
    bool Equals(const SchemeValue& other) const {
        return mObj == other.mObj && mTag == other.mTag && mAux == other.mAux;
    }

    // 0x4B67F0 - равенство ключей конфигов: либо совпадает вся тройка слотов, либо
    // оба значения - символы и их имена равны без учёта регистра. Так разборщик
    // `service` находит свою систему в таблице RESTABLE.SCH по ключу PR_*.
    bool KeyEquals(const SchemeValue& other) const;

    // 0x455A70 - heap value-объект handle'а; проверяет не-null и не-immediate
    // (иначе фатальная Scheme-ошибка).
    SchemeItem* Deref();
};

// ============================================================================
//  Типизированные проверяющие хендлы - наследники SchemeValue без своих полей.
//  Конструктор из handle-источника: занулить, затем, если src непуст, принять
//  значение с ++refcount при верном теге, иначе - фатальный ассерт типа.
//  Конструктор из сырого SchemeItem* - та же проверка по TypeTag().
//  Пустой src (mObj == 0) не ассертится - получается пустой типизированный
//  handle; этим пользуются разборщики опциональных полей конфигов.
// ============================================================================

// 0x455950 - тег 6, "Number".
class SchemeNumberPtr : public SchemeValue {
public:
    SchemeNumberPtr() {}
    SchemeNumberPtr(const SchemeValue& src);
    explicit SchemeNumberPtr(SchemeItem* obj);
};

// 0x4559E0 - тег 3, "String".
class SchemeStringPtr : public SchemeValue {
public:
    SchemeStringPtr() {}
    SchemeStringPtr(const SchemeValue& src);
    explicit SchemeStringPtr(SchemeItem* obj);
};

// 0x44CCC0 - тег 9, "Identifier".
class SchemeSymbolPtr : public SchemeValue {
public:
    SchemeSymbolPtr() {}
    SchemeSymbolPtr(const SchemeValue& src);
    explicit SchemeSymbolPtr(SchemeItem* obj);
};

// 0x4A1D80 - тег 8 immediate. Копирует все три слота безусловно (refcount не
// участвует) и лишь после этого проверяет immediate-бит (код 6) и tag-байт 8.
class SchemeCharPtr : public SchemeValue {
public:
    SchemeCharPtr() {}
    SchemeCharPtr(const SchemeValue& src);
};

// 0x44CD70 - тег 2, "Pair". Собственный operator=: отпустить старое
// значение и принять src с требованием Pair. Release старого идёт без проверки
// immediate-бита, mAux зануляется в обеих ветках принятия.
class SchemePairPtr : public SchemeValue {
public:
    SchemePairPtr() {}
    SchemePairPtr(const SchemeValue& src);
    explicit SchemePairPtr(SchemeItem* obj);

    SchemePairPtr& operator=(const SchemeValue& src);
};

// Тег 10, "Vector" - только форма "из сырого объекта" (хвост makeVector).
class SchemeVectorPtr : public SchemeValue {
public:
    SchemeVectorPtr() {}
    explicit SchemeVectorPtr(SchemeItem* obj);
};

// Тег 11, "Port": форма "из сырого объекта" - хвост опенеров SchemeFilePort.
class SchemePortPtr : public SchemeValue {
public:
    SchemePortPtr() {}
    SchemePortPtr(const SchemeValue& src);
    explicit SchemePortPtr(SchemeItem* obj);
};

// 0x492690 - immediate-bool (тег 7): value (0/1) - сырой payload в mObj,
// mTag = 0x10007. ctx игнорируется.
SchemeValue Scheme_makeBool(void* ctx, int value);

// 0x49C650 - immediate-char (тег 8): код символа - сырой payload в mObj, mTag = 0x10008.
SchemeValue Scheme_makeChar(void* ctx, int code);
