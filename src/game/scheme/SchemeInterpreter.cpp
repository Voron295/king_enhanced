#include "game/scheme/SchemeInterpreter.h"

#include "core/GameHeap.h"
#include "game/scheme/SchemeError.h"

#include <memory>
#include <new>

// 0x4AD7F0. Список collectable растёт между двумя часовыми: вставка идёт перед mGcTail
SchemeInterpreter::SchemeInterpreter() {
    mGcTail.mGcPrev = &mGcHead;
    mGcHead.mGcNext = &mGcTail;
}

// Присваивание nil handle'у контекста. Источник всегда свежий nil, поэтому проверка
// типа источника не нужна: отпустить старое значение и обнулить слоты.
// Immediate-бит старого значения не проверяется; Equals сравнивает уже обновлённый
// handle (target->mObj перечитывается после декремента).
static void SchemeAssignNil(SchemeValue* target) {
    SchemeValue nil;
    nil.mObj = nullptr;
    nil.mAux = 0;
    nil.mTag = 0;

    SchemeItem* old = target->mObj;
    if (old != nullptr) {
        old->DecRef();
        if (target->mObj->mRefCount == 0 && !target->Equals(nil) && target->mObj != nullptr) {
            delete target->mObj;
        }
    }
    target->mObj = nullptr;
    target->mTag = 0;
    target->mAux = 0;
}

// 0x4AF200
SchemeInterpreter::~SchemeInterpreter() {
    // 1. Три порта и два окружения - в nil
    SchemeAssignNil(&mInputPort);
    SchemeAssignNil(&mOutputPort);
    SchemeAssignNil(&mErrorPort);
    SchemeAssignNil(&mInteractionEnv);
    SchemeAssignNil(&mGlobalEnv);

    // 2. Разрушить каждый кадр, ёмкость буфера сохранить
    mFrames.clear();

    // 3. То же для вектора handle'ов
    mRoots.clear();

    SchemeCollectable* const gcEnd   = &mGcHead;
    SchemeNamedObjectList& namedList = mNamedObjects;

    {
        // 4. Приколоть владеющим handle'ом каждый живой collectable - иначе шаг 5
        //    убил бы узел, по которому ещё предстоит идти.
        std::list<SchemeValue> live;

        for (SchemeCollectable* node = mGcTail.mGcPrev; node != gcEnd; node = node->mGcPrev) {
            SchemeValue handle(node);
            live.push_back(handle);
        }
        for (SchemeNamedObjectList::iterator it = namedList.begin();
             it != namedList.end();
             ++it) {
            if (*it) {
                SchemeValue handle(*it);
                live.push_back(handle);
            }
        }

        // 5. GC-shutdown: слот 4 рвёт ссылки на детей, разбирая циклы, которые
        //    refcount сам не разберёт. Следующий узел читается после вызова;
        //    узел пришпилен списком, поэтому связи живы.
        for (SchemeCollectable* node = mGcTail.mGcPrev; node != gcEnd; node = node->mGcPrev) {
            node->ReleaseChildren();
        }
        for (SchemeNamedObjectList::iterator it = namedList.begin();
             it != namedList.end();
             ++it) {
            if (*it) {
                (*it)->ReleaseChildren();
            }
        }

        // 6. Снять пришпиливание (тут объекты и умирают) и опустошить кольцо
        live.clear();
        namedList.erase(namedList.begin(), namedList.end());

        // 7. GC-список обязан опустеть; severity 0x300 информационное, игру не роняет
        if (mGcTail.mGcPrev != gcEnd) {
            Scheme_AssertNonNull(5, 0x300);
        }
    }
}

// 0x68BB78 - единственный экземпляр
SchemeInterpreter gSchemeInterpreter;
