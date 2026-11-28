#pragma once
#include "core/common.h"

#include <cstddef>

// SchemeItem - heap value-объект Scheme-VM, база refcount-подсистемы скриптовых
// значений. Конфиги игры парсятся в деревья этих объектов, рантайм их читает.
// Держатель значения - 12-байтовый handle SchemeValue.
// Возврат блока в пул - классовый operator delete: он есть у Number/Pair, у
// String/Symbol/Vector используется глобальный delete.
class SchemeInterpreter;

// Тег типа: TypeTag() и младший байт SchemeValue::mTag
enum : int32 {
    kSchemeTagNil    = 0,
    kSchemeTagItem   = 1,
    kSchemeTagPair   = 2,
    kSchemeTagString = 3,
    kSchemeTagNumber = 6,
    kSchemeTagBool   = 7,
    kSchemeTagChar   = 8,
    kSchemeTagSymbol = 9,
    kSchemeTagVector = 10,
    kSchemeTagPort   = 11,
};

class SchemeItem {
public:
    // База не абстрактная: часовые GC-списка интерпретатора - живые инстансы без
    // переопределений.
    virtual int TypeTag() { return kSchemeTagItem; }  // 0x604060
    virtual const char* ToString() { return "Item"; } // 0x491350

    // Применение значения как процедуры; зовёт только эвалуатор. У всех value-классов
    // и портов - общий default "не применимо".
    virtual void Apply(SchemeInterpreter* interp);
    virtual ~SchemeItem() {}

    // Копия handle делает AddRef, release - DecRef и при нуле удаляет объект.
    void AddRef() { ++mRefCount; }
    int DecRef() { return --mRefCount; }

    int mRefCount {}; // ctor ставит 0, maker после привязки к handle - 1
    int mFlags {};    // бит 0 - объект помечен литералом

protected:
    SchemeItem() = default;
};

// 0x64BED0 - SchemeCollectable: база значений, участвующих в сборке циклов (Pair,
// Vector). Добавляет интрузивный двусвязный GC-список и ReleaseChildren, который
// рвёт ссылки на детей. Без переопределений живут два часовых GC-списка
// интерпретатора (mGcTail/mGcHead).
class SchemeCollectable : public SchemeItem {
public:
    virtual void ReleaseChildren() {}

    // Конструктор часовых: свободные концы нулевые, в список не вшивается.
    SchemeCollectable()
        : mGcPrev(0), mGcNext(0) {}

    // Отцепление от GC-списка. Оба конца под null-проверками: у часовых ровно
    // один из них нулевой.
    ~SchemeCollectable();

    SchemeCollectable* mGcPrev;
    SchemeCollectable* mGcNext;

protected:
    // Вшивание в интрузивный GC-список перед часовым interp->mGcTail.
    explicit SchemeCollectable(SchemeInterpreter* interp);
};

// Выделение value-объектов. Подключаются к классам как классовый operator
// new/delete: обычный `new SchemeNumber(...)` / `delete obj` идут через них.
void* SchemeCollectablePool_Alloc(uint32 size);
void SchemeCollectablePool_Free(void* block);
void* SchemeNumberPool_Alloc(uint32 size);
void SchemeNumberPool_Free(void* block);
