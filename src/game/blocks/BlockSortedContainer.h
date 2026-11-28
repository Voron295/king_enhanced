#pragma once
#include "BlockContainer.h"

// Контейнер с покадровой сортировкой детей по дальности (файловый тип 3,
// внутренний 10): Render пузырьком переставляет список 0 от дальних к ближним
// (сортировка прозрачности), затем рисует.
class BlockSortedContainer : public BlockContainer {
public:
    BlockSortedContainer(const char* name);

    int PushBlock(BlockBase* block) override;                                                            // 0x5FB490
    int ReadFromFile(FILE* f, void* data1, void* data2) override;                                        // 0x5FB4A0
    int Render(int renderFlags, Renderer* renderer) override;                                            // 0x5FB4E0
    int ProcessColPoint(int flags, ColPoint& point) override;                                            // 0x5F3D10
    int PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) override; // 0x5FCBE0
};
