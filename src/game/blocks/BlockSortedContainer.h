#pragma once
#include "BlockContainer.h"
#include "graphics/RenderCollector.h"

// Контейнер, дети которого рисуются по дальности от камеры (файловый тип 3,
// внутренний 10): сортировка прозрачности. Порядок детей в дереве не меняется
class BlockSortedContainer : public BlockContainer {
public:
    BlockSortedContainer(const char* name);

    int PushBlock(BlockBase* block) override;                                                            // 0x5FB490
    int ReadFromFile(FILE* f, void* data1, void* data2) override;                                        // 0x5FB4A0
    int Render(int renderFlags, Renderer* renderer) override;                                            // 0x5FB4E0
    void Collect(int renderFlags, RenderCollector& collector) override;
    int ProcessColPoint(int flags, ColPoint& point) override;                                            // 0x5F3D10
    int PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) override; // 0x5FCBE0

private:
    // Дети по дальности от камеры cam; world - мировая матрица обхода
    template <class Visit>
    void VisitSorted(RenderCollector::SortBuffer& buffer, int renderFlags, const Vector3& cam, const Matrix& world, Visit visit);
};
