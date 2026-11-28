#pragma once
#include "BlockBase.h"

// Спрайт/билборд мира (файловый тип 27, внутренний 12). Хранит позицию,
// материал и способ выравнивания; сам не анимируется (движение - только от
// родительской трансформации или анимированного материала).
// ProcessColPoint не переопределен - спрайты без коллизии.
class BlockSprite : public BlockBase {
public:
    // 0 - экранные координаты как есть, 1 - проецировать позицию камерой.
    // Из файла: (raw & 1) == 0
    int32 mProjectByCamera;
    // Точка привязки маски 0..8 (центр/края/углы). Из файла: raw >> 1
    int32 mAlignType;
    Vector3 mPosition;
    int32 mMaterialId;

    BlockSprite(const char* name);

    bool GetPos(Vector3& pos) override;                           // 0x5FAAC0
    int ReadFromFile(FILE* f, void* data1, void* data2) override; // 0x5FAA60
    int Render(int renderFlags, Renderer* renderer) override;     // 0x5FAAE0
};
