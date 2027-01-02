#include "BlockEnv.h"

#include "graphics/Renderer.h"
#include "io/GameFile.h"

#include <cstdlib>

BlockEnv::BlockEnv(const char* name)
    : BlockContainer(name, BlockType::Env, 1) {
    mFogStart      = 100.0;
    mFogEnd        = 1000.0;
    mAmbientR      = 0.3;
    mAmbientG      = -1.0;
    mAmbientB      = -1.0;
    mFogColorIndex = 8;
}

// 0x5F3E80 - предложить блок детям списка 0, иначе добавить в список 0
int BlockEnv::PushBlock(BlockBase* block) {
    for (BlockBase* child = BlockContainer::GetSubBlockAt(0); child;
         child            = static_cast<BlockBase*>(child->mNext)) {
        if (child->PushBlock(block)) {
            return 1;
        }
    }
    AddBlock(0, block);
    return 1;
}

// 0x5F3FC0 (файловый тип 39)
// Формат: bounding-сфера, ambient R, int (читается и отбрасывается),
// fogStart, fogEnd, индекс цвета тумана, бюджет детей
int BlockEnv::ReadFromFile(FILE* f, void* data1, void* data2) {
    ReadVector4FromFile(mPos, f);

    mAmbientR = ReadFloatFromFile(f);
    ReadIntFromFile(f); // не используется
    mFogStart      = ReadFloatFromFile(f);
    mFogEnd        = ReadFloatFromFile(f);
    mFogColorIndex = ReadIntFromFile(f);

    int32 count = ReadIntFromFile(f);
    return LoadChildren(f, count, 1, data1, data2);
}

// 0x5F3D30 - туман и фоновый свет зоны в обходе не применяются: их берёт вид фона
int BlockEnv::Render(int renderFlags, Renderer* renderer) {
    RenderChildList(0, renderFlags, renderer);
    return 1;
}

void BlockEnv::Collect(int renderFlags, RenderCollector& collector) {
    CollectChildList(0, renderFlags, collector);
}

// 0x5F3D10
int BlockEnv::ProcessColPoint(int colFlags, ColPoint& point) {
    if (IsFlagSet(BlockFlag::Hidden)) {
        return 0;
    }
    return ProcessColPointChildList(0, colFlags, point);
}

// 0x5FCBE0
int BlockEnv::PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) {
    if (!BlockBase::PreRender(renderFlags, nodeMatrix, viewMatrix, renderer)) {
        return 0;
    }
    PreRenderChildList(0, renderFlags, nodeMatrix, viewMatrix, renderer);
    return 1;
}

// 0x5F3EC0 (файловый тип 5, имя "env*") - bounding-сфера, строка ровно 32 байта
// "fogStart fogEnd colorIndex ambientR" (токены необязательны, дефолты 300 / 3000 / 8 / 0.3), затем бюджет
// детей и LoadChildren. mAmbientG/B не трогает. Буфер 64 байта, читается 32 - хвост не инициализируется,
// и токенайзер упирается в перевод строки или ноль из файла
int BlockEnv::CreateFromFile(FILE* f, void* data1, void* data2) {
    ReadVector4FromFile(mPos, f);

    char buf[64];
    ReadNameFromFile(buf, f);

    char* cur = buf;
    char* tok;

    tok       = GameStrtok(&cur);
    mFogStart = tok ? atof(tok) : 300.0;

    tok     = GameStrtok(&cur);
    mFogEnd = tok ? atof(tok) : 3000.0;

    tok            = GameStrtok(&cur);
    mFogColorIndex = tok ? (int32)atol(tok) : 8;

    tok       = GameStrtok(&cur);
    mAmbientR = tok ? atof(tok) : 0.3;

    int32 count = ReadIntFromFile(f);
    return LoadChildren(f, count, 1, data1, data2);
}
