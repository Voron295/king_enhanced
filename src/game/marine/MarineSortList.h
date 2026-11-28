#pragma once
#include "core/SortList.h"
#include "core/common.h"

struct MarineRoamEdge;
struct MarineRoamTriangle;

// Сортированный контейнер моря: два интрузивных кольцевых двусвязных списка.
// mCold - накопленный отсортированный список, mHot - буфер вставок, сливаемый в
// cold по порогу mChurn (счётчик вставок, не размер). Обход: cold целиком, затем
// hot; head->mPrev - последний элемент подсписка, он же терминатор обхода.
// Треугольники: узел по элементу +0x04, ключ mPriority, по убыванию, порог 500.
// Рёбра: узел по элементу +0x00, ключ mKey, по возрастанию, порог 200
struct MarineSortList : SortList {
    // Вставка по убыванию mPriority в hot; при mChurn >= 500 - слияние hot в cold
    void InsertTri(MarineRoamTriangle* tri); // 0x60F4C0
    // Отвязать, переставить приоритет и вставить заново
    void ReinsertTri(MarineRoamTriangle* tri, float priority); // 0x60F490
    // Треугольник с наибольшим mPriority среди голов cold/hot; 0, если оба пусты
    MarineRoamTriangle* FirstTri(); // 0x60F750

    // Вставка в hot по возрастанию ключа; при mChurn >= 200 - слияние hot в cold
    void InsertEdge(MarineRoamEdge* edge); // 0x60F8A0
    // Отвязать, переставить ключ и вставить заново
    void ReinsertEdge(MarineRoamEdge* edge, float key); // 0x60F870
    // Ребро с наименьшим ключом среди голов cold/hot; 0, если оба пусты
    MarineRoamEdge* FirstEdge(); // 0x60F970
    // Слить hot в cold, обнулить hot и mChurn; зовётся только из InsertEdge
    void MergeHotEdges(); // 0x60F790

private:
    // ++mChurn, при >= 500 - SortList::MergeHot
    void BumpChurn();
    // То же для рёбер: порог 200, слияние - MergeHotEdges
    void BumpChurnEdges();
};
