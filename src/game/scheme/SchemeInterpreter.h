#pragma once
#include "core/common.h"
#include "game/scheme/SchemeFrame.h"
#include "game/scheme/SchemeItem.h"
#include "game/scheme/SchemeValue.h"

#include <list>
#include <vector>

// SchemeInterpreter - контекст встроенного Scheme (единственный глобальный объект).
// GC-список collectable лежит между двумя часовыми: mGcHead (mGcPrev = 0,
// mGcNext -> mGcTail) и mGcTail (mGcPrev -> последний живой). Обход в деструкторе
// идёт от mGcTail.mGcPrev по mGcPrev до mGcHead. Этот якорь makePair/makeVector
// получают третьим аргументом.

// Список именованных объектов; указатели на collectable не владеющие
typedef std::list<SchemeCollectable*> SchemeNamedObjectList;

class SchemeInterpreter {
public:
    // 0x4AD7F0. Конструктор держит только то, что нужно игре: контекст чтения
    // конфигов и список всех cons-ячеек. Примитивы, окружения, порты и чтение
    // init.sch нужны только эвалуатору, который в игре не исполняется.
    SchemeInterpreter();

    // 0x4AF200. Разбор при выходе из игры:
    //   1. три порта и два окружения получают nil;
    //   2. стек кадров и вектор корней очищаются;
    //   3. все живые collectable прикалываются временным списком владеющих
    //      handle'ов, чтобы обход не убил узел у себя под ногами;
    //   4. каждому вызывается ReleaseChildren - разрыв ссылочных циклов;
    //   5. временный список и список именованных объектов очищаются - здесь
    //      объекты умирают;
    //   6. список обязан опустеть, иначе в журнал уходит сообщение 5
    ~SchemeInterpreter();

    SchemeInterpreter(const SchemeInterpreter&)            = delete;
    SchemeInterpreter& operator=(const SchemeInterpreter&) = delete;

    SchemeCollectable mGcTail;           // часовой-хвост
    SchemeCollectable mGcHead;           // часовой-голова
    SchemeNamedObjectList mNamedObjects; // кольцо GC-якорей
    SchemeValue mGlobalEnv;              // глобальное окружение (тег 12)
    SchemeValue mInteractionEnv;         // дочернее окружение от mGlobalEnv
    SchemeValue mInputPort;              // три stdio-порта эвалуатора (тег 11)
    SchemeValue mOutputPort;
    SchemeValue mErrorPort;
    std::vector<SchemeFrame> mFrames;
    int32 mUnwinding = 0;            // флаг ошибки: главный цикл выходит и сносит стек кадров
    std::vector<SchemeValue> mRoots; // наполняет только эвалуатор, в игре всегда пуст
};

// 0x68BB78 - единственный экземпляр
extern SchemeInterpreter gSchemeInterpreter;
