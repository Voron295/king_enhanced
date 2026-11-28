#pragma once
#include "BlockBase.h"

// Спрайт с выбором маски по дальности (файловый тип 31, внутренний 20), vtable 0x651590: массив пар
// (порог дальности, id маски). Render проецирует mAnchor камерой и по порогам mBlendDistances выбирает маску
// (те же 8 режимов выравнивания)
class BlockSpriteLod : public BlockBase {
public:
    // 0 - экранные координаты как есть, 1 - проецировать камерой ((raw & 1) == 0)
    int32 mProjectByCamera;
    // Точка привязки маски 0..8 (raw >> 1)
    int32 mAlignType;
    // Мировая позиция + размер (w)
    BoundSphere mAnchor;
    int32 mMaskCount;
    // Пороги дальности выбора маски
    float* mBlendDistances;
    int32* mMaskIds;
    Vector3 mPosition;

    BlockSpriteLod(const char* name);
    ~BlockSpriteLod() override;                                   // 0x5A7220 - массивы

    bool GetPos(Vector3& pos) override;                           // 0x5FAD30
    int ReadFromFile(FILE* f, void* data1, void* data2) override; // 0x5FAB40
    int Render(int renderFlags, Renderer* renderer) override;     // 0x5FABF0
};
