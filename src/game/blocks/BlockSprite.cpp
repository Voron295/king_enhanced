#include "BlockSprite.h"

#include "graphics/Renderer.h"
#include "io/GameFile.h"

BlockSprite::BlockSprite(const char* name)
    : BlockBase(name, BlockType::Sprite) {
    mProjectByCamera = 0;
    mAlignType       = 0;
    mPosition        = {};
    mMaterialId      = 0;
}

// 0x5FAAC0 - вопреки имени слота записывает переданную позицию в спрайт
bool BlockSprite::GetPos(Vector3& pos) {
    mPosition = pos;
    return true;
}

// 0x5FAA60
// Формат: bounding-сфера, int флагов (бит 0 - НЕ проецировать камерой,
// остальные биты - выравнивание), позиция Vector3, id материала
int BlockSprite::ReadFromFile(FILE* f, void* data1, void* data2) {
    ReadVector4FromFile(mPos, f);

    int32 rawFlags   = ReadIntFromFile(f);
    mProjectByCamera = (rawFlags & 1) == 0;
    mAlignType       = rawFlags >> 1;

    ReadVectorFromFile(mPosition, f);
    mMaterialId = ReadIntFromFile(f);
    return 1;
}

// 0x5FAAE0 - экранная отрисовка маски материала (BlitMaterialMask -> BlitMask
// -> DrawMask2): проекция камерой при mProjectByCamera, привязка по mAlignType
int BlockSprite::Render(int renderFlags, Renderer* renderer) {
    if ((renderFlags & (kDrawDepthOnly | kDrawNoEffects)) || !BlockBase::Render(renderFlags, renderer)) {
        return 0;
    }
    renderer->BlitMaterialMask(mProjectByCamera, mAlignType, mPosition.x, mPosition.y, mPosition.z, mMaterialId);
    return 1;
}
