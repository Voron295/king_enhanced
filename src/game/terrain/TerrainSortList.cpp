#include "game/terrain/TerrainSortList.h"

#include "game/terrain/TerrainRoamEdge.h"
#include "game/terrain/TerrainRoamTriangle.h"

static TerrainRoamTriangle* TriFromNode(SortListNode* n) {
    return static_cast<TerrainRoamTriangle*>(n);
}
static float TriKey(const SortListNode* n) {
    return static_cast<const TerrainRoamTriangle*>(n)->mFacet.mPriority;
}

// Треугольники: ключ mFacet.mPriority, по убыванию, порог 500, слияние -
// SortList::MergeHot. Рёбра: ключ mKey, по возрастанию, порог 200, слияние - MergeHotEdges

static TerrainRoamEdge* EdgeFromNode(SortListNode* n) {
    return static_cast<TerrainRoamEdge*>(n); // узел - сам элемент
}

// ++mChurn, при >= 500 - слияние hot в cold
void TerrainSortList::BumpChurn() {
    const uint32 churn = ++mChurn;
    if (churn < 0x1F4u) {
        return;
    }
    MergeHot(TriKey);
}

// 0x613300 - вставка по убыванию mPriority в hot. Треугольник с mPriority == 0
// линкуется в хвост с ++mChurn, но без проверки слияния
void TerrainSortList::InsertTri(TerrainRoamTriangle* tri) {
    TerrainRoamTriangle* const hot = static_cast<TerrainRoamTriangle*>(mHot);
    if (!hot) { // список пуст - элемент становится головой
        mHot = tri;
        BumpChurn();
        return;
    }
    const float prio = tri->mFacet.mPriority;
    if (prio == 0.0f) {
        LinkBefore(tri, hot); // в хвост кольца
        ++mChurn;             // без проверки слияния
        return;
    }
    if (hot->mFacet.mPriority > static_cast<double>(prio)) {
        // Приоритет ниже головы - искать место дальше по кольцу
        TerrainRoamTriangle* const last = TriFromNode(hot->mPrev);
        if (last->mFacet.mPriority >= static_cast<double>(prio)) {
            LinkBefore(tri, hot); // ниже всех - в хвост
            BumpChurn();
            return;
        }
        TerrainRoamTriangle* e = TriFromNode(hot->mNext);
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

// 0x6132D0. mChurn растёт ещё раз после InsertTri: это счётчик перестановок, а не размер
void TerrainSortList::ReinsertTri(TerrainRoamTriangle* tri, float priority) {
    Unlink(tri);
    tri->mFacet.mPriority = priority;
    InsertTri(tri);
    ++mChurn;
}

// 0x613480 - голова с наибольшим приоритетом среди cold/hot; при равенстве
// приоритетов побеждает cold
TerrainRoamTriangle* TerrainSortList::FirstTri() {
    TerrainRoamTriangle* const cold = static_cast<TerrainRoamTriangle*>(mCold);
    TerrainRoamTriangle* const hot  = static_cast<TerrainRoamTriangle*>(mHot);
    if (!cold && !hot) {
        return nullptr;
    }
    if (!hot) {
        return cold;
    }
    if (!cold) {
        return hot;
    }
    return (hot->mFacet.mPriority > static_cast<double>(cold->mFacet.mPriority)) ? hot
                                                                                 : cold;
}

// 0x6134C0 - слить hot в cold по возрастанию mKey. cold исчерпан - остаток hot
// встаёт перед головой, голова не меняется; hot исчерпан - перед текущим cold
void TerrainSortList::MergeHotEdges() {
    TerrainRoamEdge* hot = static_cast<TerrainRoamEdge*>(mHot);
    mChurn               = 0;
    if (!hot) {
        return;
    }
    TerrainRoamEdge* cold = static_cast<TerrainRoamEdge*>(mCold);
    if (!cold) { // cold пуст - hot целиком переезжает в cold
        mCold = hot;
        mHot  = nullptr;
        return;
    }

    // Последние элементы обоих подсписков (терминаторы обхода) берутся один раз
    TerrainRoamEdge* const coldLast = EdgeFromNode(cold->mPrev);
    TerrainRoamEdge* const hotLast  = EdgeFromNode(hot->mPrev);

    TerrainRoamEdge* i = hot;
    for (;;) {
        // Продвигать cold, пока его ключ меньше ключа i
        while (cold->mKey < static_cast<double>(i->mKey)) {
            if (cold == coldLast) {
                // cold исчерпан: весь остаток hot [i..hotLast] - в хвост кольца,
                // голова не меняется
                SortListNode* const posNode =
                    static_cast<TerrainRoamEdge*>(mCold);
                SpliceBefore(i, hotLast, posNode);
                mHot = nullptr;
                return;
            }
            cold = EdgeFromNode(cold->mNext);
        }
        // cold->mKey >= i->mKey: найти первый hot-элемент после пробега. Пробег =
        // [i .. next->mPrev]; next == 0 - hot исчерпан
        TerrainRoamEdge* next = nullptr;
        for (TerrainRoamEdge* e = i; e != hotLast;) {
            TerrainRoamEdge* const n = EdgeFromNode(e->mNext);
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
            TerrainRoamEdge* const posPrev = EdgeFromNode(cold->mPrev);
            SpliceBefore(i, hotLast, cold);
            mHot = nullptr;
            return;
        }
        SpliceBefore(i, next->mPrev, cold);
        i = next;
    }
}

// ++mChurn, при >= 200 - слияние hot в cold
void TerrainSortList::BumpChurnEdges() {
    const uint32 churn = ++mChurn;
    if (churn < 0xC8u) {
        return;
    }
    MergeHotEdges();
}

// 0x6135D0 - вставка по возрастанию mKey
void TerrainSortList::InsertEdge(TerrainRoamEdge* edge) {
    TerrainRoamEdge* const hot = static_cast<TerrainRoamEdge*>(mHot);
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
    TerrainRoamEdge* const last = EdgeFromNode(hot->mPrev);
    if (last->mKey > static_cast<double>(key)) {
        // Ключ попадает внутрь кольца - искать позицию со второго элемента
        TerrainRoamEdge* e = EdgeFromNode(hot->mNext);
        while (e->mKey < static_cast<double>(key)) {
            e = EdgeFromNode(e->mNext);
        }
        LinkBefore(edge, e);
        BumpChurnEdges();
        return;
    }
    LinkBefore(edge, hot); // ключ выше всех - в хвост кольца
    BumpChurnEdges();
}

// 0x6135A0. mChurn растёт ещё раз после InsertEdge
void TerrainSortList::ReinsertEdge(TerrainRoamEdge* edge, float key) {
    Unlink(edge);
    edge->mKey = key;
    InsertEdge(edge);
    ++mChurn;
}

// 0x613740 - голова с наименьшим ключом среди cold/hot; hot побеждает только
// строго меньшим ключом
TerrainRoamEdge* TerrainSortList::FirstEdge() {
    TerrainRoamEdge* const cold = static_cast<TerrainRoamEdge*>(mCold);
    TerrainRoamEdge* const hot  = static_cast<TerrainRoamEdge*>(mHot);
    if (!cold && !hot) {
        return nullptr;
    }
    if (!hot) {
        return cold;
    }
    if (!cold) {
        return hot;
    }
    return (hot->mKey < static_cast<double>(cold->mKey)) ? hot : cold;
}
