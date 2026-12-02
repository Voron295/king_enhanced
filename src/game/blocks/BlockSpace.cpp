#include "BlockSpace.h"

#include "game/core/PoseInterpolation.h"
#include "game/vehicle/VehicleNodes.h" // PrintBlockNameType
#include "io/GameFile.h"

#include <atomic>

BlockSpace* gRootBlockSpace = nullptr; // 0x696CC8

BlockSpace::BlockSpace()
    : BlockSpace("") {
}

BlockSpace::BlockSpace(const char* name)
    : BlockContainer(name, BlockType::Space, 1), mPoseSerial(NextPoseSerial()) {
}

// Пространства создаёт и загрузчик модулей
uint32 BlockSpace::NextPoseSerial() {
    static std::atomic<uint32> counter {1};
    return counter++;
}

BlockSpace::~BlockSpace() {
    gPoseInterpolation.OnSpaceDestroy(this, mPoseStamp);
}

// 0x5F2600
int BlockSpace::ReadFromFile(FILE* f, void* data1, void* data2) {
    ReadMatrixFromFile(mMatrix, f);

    // Режим меняется только при значениях 0 и 1, иначе остается прежним
    int32 flag = ReadIntFromFile(f);
    if (flag == 0) {
        mMode = BlockSpaceMode::Absolute;
    } else if (flag == 1) {
        mMode = BlockSpaceMode::Relative;
    }

    int32 count = ReadIntFromFile(f);
    return LoadChildren(f, count, 1, data1, data2);
}

// 0x5F2150 - принять матрицу по режиму. operator* и MultiplyInPlace суммируют в разном порядке - не сливать
void BlockSpace::MultiplyMatrix(Matrix* m, int32 method) {
    if (gPoseInterpolation.IsRecording()) {
        gPoseInterpolation.OnSpaceChange(this, mMatrix, mPoseStamp);
    }
    switch (method) {
        case kMatrixSet:
            mMatrix = *m;
            return;
        case kMatrixPreMultiply:
            mMatrix = (*m) * mMatrix;
            return;
        case kMatrixMultiplyInPlace:
            mMatrix.MultiplyInPlace(*m);
            return;
        default:
            return;
    }
}

// 0x5E1920
void SetBlockSpaceMatrix(BlockSpace* space, int32 method, Matrix* mat) {
    if (space && space->mType == BlockType::Space) {
        space->MultiplyMatrix(mat, method);
    }
}

// 0x4E4982. Обе проверки фатальны (PrintBlockNameType не возвращается): до хвоста доходит только
// пространство типа Space
void ReplaceSpace(BlockSpace* space, int32 method, Matrix* mat) {
    if (!space) {
        PrintBlockNameType(space, "ReplaceSpace");
    }
    if (space->mType != BlockType::Space) {
        PrintBlockNameType(space, "ReplaceSpace(n->getType()!=ntSpace)");
    }
    SetBlockSpaceMatrix(space, method, mat);
}

// 0x5F2580
// Итоговая матрица пространства. При ненулевом mParentBlock режим принудительно ParentChain: out = mMatrix *
// матрица родителя, а родитель без проверки типа считается BlockSpace. Relative возвращает литерал 1, не указатель
Matrix* BlockSpace::GetMatrix(Matrix& out) {
    if (mParentBlock) {
        mMode = BlockSpaceMode::ParentChain;
    }

    switch (mMode) {
        case BlockSpaceMode::Absolute:
            out = mMatrix;
            return nullptr;
        case BlockSpaceMode::Relative:
            out = mMatrix;
            return (Matrix*)1;
        case BlockSpaceMode::ParentChain:
            if (mParentBlock) {
                Matrix* result = static_cast<BlockSpace*>(mParentBlock)->GetMatrix(out);
                out            = mMatrix * out;
                return result;
            }
            out = mMatrix;
            return nullptr;
        default:
            return nullptr;
    }
}
