#include "game/marine/MarineSortList.h"

#include "game/marine/MarineRoamEdge.h"
#include "game/marine/MarineRoamTriangle.h"

static MarineRoamTriangle* TriFromNode(SortListNode* node) {
    return static_cast<MarineRoamTriangle*>(node);
}

static float TriKey(const SortListNode* node) {
    return static_cast<const MarineRoamTriangle*>(node)->mFacet.mPriority;
}

// Треугольный список сортирован по убыванию mPriority: голова - наибольший
// приоритет, кандидат на дробление

// ++mChurn, при >= 500 - слияние hot в cold
void MarineSortList::BumpChurn() {
    const uint32 churn = ++mChurn;
    if (churn < 0x1F4u) {
        return;
    }
    MergeHot(TriKey);
}

// 0x60F4C0 - вставка треугольника в hot по убыванию приоритета. Треугольник с
// mPriority == 0 линкуется в хвост без ++mChurn и без проверки на слияние
void MarineSortList::InsertTri(MarineRoamTriangle* tri) {
    MarineRoamTriangle* hot = static_cast<MarineRoamTriangle*>(mHot);
    if (!hot) { // список пуст - элемент становится головой
        mHot = tri;
        BumpChurn();
        return;
    }
    const float prio = tri->mFacet.mPriority;
    if (prio == 0.0f) {
        LinkBefore(tri, hot);
        return; // без ++mChurn
    }
    if (hot->mFacet.mPriority > static_cast<double>(prio)) {
        // Приоритет ниже головы - искать место дальше по кольцу
        MarineRoamTriangle* last = TriFromNode(hot->mPrev);
        if (last->mFacet.mPriority >= static_cast<double>(prio)) {
            LinkBefore(tri, hot); // ниже всех - в хвост
            BumpChurn();
            return;
        }
        MarineRoamTriangle* e = TriFromNode(hot->mNext);
        while (e->mFacet.mPriority > static_cast<double>(prio)) {
            e = TriFromNode(e->mNext);
        }
        LinkBefore(tri, e);
        BumpChurn();
        return;
    }
    // Приоритет >= головы - элемент становится новой головой
    LinkBefore(tri, hot);
    mHot = tri;
    BumpChurn();
}

// 0x60F490. mChurn растёт ещё раз после InsertTri, поэтому это счётчик перестановок,
// а не размер списка
void MarineSortList::ReinsertTri(MarineRoamTriangle* tri, float priority) {
    Unlink(tri);
    tri->mFacet.mPriority = priority;
    InsertTri(tri);
    ++mChurn;
}

// 0x60F750 - голова с наибольшим приоритетом среди cold/hot
MarineRoamTriangle* MarineSortList::FirstTri() {
    MarineRoamTriangle* cold = static_cast<MarineRoamTriangle*>(mCold);
    MarineRoamTriangle* hot  = static_cast<MarineRoamTriangle*>(mHot);
    if (!cold && !hot) {
        return nullptr;
    }
    if (!hot) {
        return cold;
    }
    if (!cold) {
        return hot;
    }
    return (hot->mFacet.mPriority < static_cast<double>(cold->mFacet.mPriority)) ? cold : hot;
}

// Список рёбер: порядок возрастающий (голова - минимум, кандидат на схлопывание),
// порог слияния 200

// 0x60F790 - слить hot в cold, обе стороны отсортированы по возрастанию ключа
void MarineSortList::MergeHotEdges() {
    MarineRoamEdge* hot = static_cast<MarineRoamEdge*>(mHot);
    mChurn              = 0;
    if (!hot) {
        return;
    }
    MarineRoamEdge* cold = static_cast<MarineRoamEdge*>(mCold);
    if (!cold) { // cold пуст - hot целиком переезжает в cold
        mCold = hot;
        mHot  = nullptr;
        return;
    }

    // Последние элементы обоих подсписков (терминаторы обхода) берутся один раз
    MarineRoamEdge* const coldLast = cold->prev();
    MarineRoamEdge* const hotLast  = hot->prev();

    MarineRoamEdge* i = hot;
    for (;;) {
        // Продвигать cold, пока его ключ меньше ключа i
        while (cold->mKey < static_cast<double>(i->mKey)) {
            if (cold == coldLast) {
                // cold исчерпан: весь остаток hot [i..hotLast] - в хвост кольца,
                // голова не меняется
                SpliceBefore(i, hotLast, mCold);
                mHot = nullptr;
                return;
            }
            cold = cold->next();
        }
        // cold->key >= i->key: найти первый hot-элемент после пробега. Пробег =
        // [i .. next->mPrev]; next == 0 - hot исчерпан
        MarineRoamEdge* next = nullptr;
        for (MarineRoamEdge* e = i; e != hotLast;) {
            MarineRoamEdge* const n = e->next();
            if (cold->mKey < static_cast<double>(n->mKey)) {
                next = n;
                break;
            }
            e = n;
        }
        if (cold == mCold) { // пробег встаёт перед головой - он и есть голова
            mCold = i;
        }
        if (!next) {
            // hot исчерпан: остаток [i..hotLast] перед cold - слияние закончено
            MarineRoamEdge* const posPrev = cold->prev();
            SpliceBefore(i, hotLast, cold);
            mHot = nullptr;
            return;
        }
        SpliceBefore(i, next->mPrev, cold);
        i = next;
    }
}

// ++mChurn, при >= 200 - слияние hot в cold
void MarineSortList::BumpChurnEdges() {
    const uint32 churn = ++mChurn;
    if (churn < 0xC8u) {
        return;
    }
    MergeHotEdges();
}

// 0x60F8A0 - вставка ребра в hot по возрастанию ключа. Самолинковка при вставке в
// пустой hot не нужна: элемент уже кольцо-одиночка
void MarineSortList::InsertEdge(MarineRoamEdge* edge) {
    MarineRoamEdge* hot = static_cast<MarineRoamEdge*>(mHot);
    if (!hot) { // список пуст - элемент становится головой
        mHot = edge;
        BumpChurnEdges();
        return;
    }
    const float key = edge->mKey;
    if (hot->mKey >= static_cast<double>(key)) {
        // Ключ не больше головы - элемент становится новой головой
        LinkBefore(edge, hot);
        mHot = edge;
        BumpChurnEdges();
        return;
    }
    MarineRoamEdge* const last = hot->prev();
    if (last->mKey > static_cast<double>(key)) {
        // Ключ попадает внутрь кольца - искать позицию со второго элемента
        MarineRoamEdge* e = hot->next();
        while (e->mKey < static_cast<double>(key)) {
            e = e->next();
        }
        LinkBefore(edge, e);
        BumpChurnEdges();
        return;
    }
    LinkBefore(edge, hot); // ключ выше всех - в хвост кольца
    BumpChurnEdges();
}

// 0x60F870. mChurn растёт ещё раз после InsertEdge
void MarineSortList::ReinsertEdge(MarineRoamEdge* edge, float key) {
    Unlink(edge);
    edge->mKey = key;
    InsertEdge(edge);
    ++mChurn;
}

// 0x60F970 - голова с наименьшим ключом среди cold/hot; cold отдаётся только при
// строгом hot > cold
MarineRoamEdge* MarineSortList::FirstEdge() {
    MarineRoamEdge* cold = static_cast<MarineRoamEdge*>(mCold);
    MarineRoamEdge* hot  = static_cast<MarineRoamEdge*>(mHot);
    if (!cold && !hot) {
        return nullptr;
    }
    if (!hot) {
        return cold;
    }
    if (!cold) {
        return hot;
    }
    return (hot->mKey > static_cast<double>(cold->mKey)) ? cold : hot;
}
