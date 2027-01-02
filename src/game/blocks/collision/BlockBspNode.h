#pragma once
#include "game/blocks/BlockContainer.h"

// BSP-узел с плоскостью разбиения (файловый тип 2, внутренний 7). Единственный контейнер с тремя списками детей:
// [0] - перед плоскостью, [1] - на плоскости (в файле не хранится, LoadChildren пропускает слот 1),
// [2] - за плоскостью. Render рисует дальнюю сторону первой (painter's algorithm), список 1 - последним
class BlockBspNode : public BlockContainer {
public:
    // Списки детей относительно плоскости разбиения
    enum : int32 {
        kListFront    = 0, // положительное полупространство
        kListCoplanar = 1,
        kListBack     = 2,
        kListCount    = 3,
    };

    // Плоскость разбиения: нормаль + d (в len)
    Plane mSplitPlane;

    BlockBspNode(const char* name);

    int PushBlock(BlockBase* block) override;                                                            // 0x5F44C0
    int ReadFromFile(FILE* f, void* data1, void* data2) override;                                        // 0x5F48F0
    int Render(int renderFlags, Renderer* renderer) override;                                            // 0x5F4810
    void Collect(int renderFlags, RenderCollector& collector) override;
    int ProcessColPoint(int flags, ColPoint& point) override;                                            // 0x5F4930
    int PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) override; // 0x5F4880

private:
    // Списки детей в порядке обхода: дальняя сторона, ближняя, плоскость. cameraFront -
    // камера с лицевой стороны плоскости
    template <class Visit>
    void VisitOrdered(int renderFlags, int cameraFront, Visit visit);
    // Отдать блок первому ребёнку списка, который его примет, иначе добавить в сам список.
    void PushIntoList(int32 id, BlockBase* block);
};
