#pragma once
#include "game/blocks/BlockBase.h"

// Облако коллизионных точек (файловый тип 34, внутренний 22): массив точек и по одному int-тегу на точку
// (тип поверхности). ProcessColPoint не переопределён - данные потребляет внешняя система коллизий по mType
class BlockCollision : public BlockBase {
public:
    int32 mVerticesCount;
    Vector3* mVertices;
    int32* mPointTags;

    BlockCollision(const char* name);
    ~BlockCollision() override;

    int ReadFromFile(FILE* f, void* data1, void* data2) override; // 0x5FA7F0
};
