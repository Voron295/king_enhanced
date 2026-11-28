#include "game/blocks/collision/BlockCollision.h"

#include "io/GameFile.h"

BlockCollision::BlockCollision(const char* name)
    : BlockBase(name, BlockType::Collision) {
    mVerticesCount = 0;
    mVertices      = nullptr;
    mPointTags     = nullptr;
}

BlockCollision::~BlockCollision() {
    delete[] mVertices;
    delete[] mPointTags;
}

// 0x5FA7F0
// Формат: bounding-сфера, int (читается и отбрасывается), счетчик точек,
// затем на каждую точку Vector3 + int-тег
int BlockCollision::ReadFromFile(FILE* f, void* data1, void* data2) {
    ReadVector4FromFile(mPos, f);
    ReadIntFromFile(f); // не используется

    mVerticesCount = ReadIntFromFile(f);
    mVertices      = new Vector3[mVerticesCount];
    mPointTags     = new int32[mVerticesCount];

    for (int32 i = 0; i < mVerticesCount; ++i) {
        ReadVectorFromFile(mVertices[i], f);
        mPointTags[i] = ReadIntFromFile(f);
    }
    return 1;
}
