#pragma once
#include "game/blocks/BlockBase.h"
#include "graphics/scene3d/ColorVertex.h"
#include "graphics/scene3d/MaterialDesc.h"

// Облако светящихся точек (файловый тип 34, внутренний 22): массив Vector3+Color
class BlockGlowingDots : public BlockBase {
public:
    int32 mVerticesCount;

    scene3d::ColorVertex* mVertices;
    scene3d::MaterialDesc mMaterial;

    BlockGlowingDots(const char* name);
    ~BlockGlowingDots() override;

    int ReadFromFile(FILE* f, void* data1, void* data2) override; // 0x5FA7F0
    int Render(int renderFlags, Renderer* renderer) override;     // 0x5FA960
};
