#include "BlockSpace.h"

#include "game/vehicle/VehicleNodes.h" // PrintBlockNameType
#include "io/GameFile.h"

BlockSpace* gRootBlockSpace = nullptr; // 0x696CC8

BlockSpace::BlockSpace()
    : BlockSpace("") {
}

BlockSpace::BlockSpace(const char* name)
    : BlockContainer(name, BlockType::Space, 1) {
}

// 0x5F2600
int BlockSpace::ReadFromFile(FILE* f, void* data1, void* data2) {
    ReadMatrixFromFile(mMatrix, f);
    mInverseValid = false;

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
    switch (method) {
        case kMatrixSet:
            mMatrix = *m;
            break;
        case kMatrixPreMultiply:
            mMatrix = (*m) * mMatrix;
            break;
        case kMatrixMultiplyInPlace:
            mMatrix.MultiplyInPlace(*m);
            break;
        default:
            return;
    }
    mInverseValid = false;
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
// матрица родителя, а родитель без проверки типа считается BlockSpace. Возврат - матрица относительная:
// домножается на текущую, а не заменяет её
bool BlockSpace::GetMatrix(Matrix& out) {
    if (mParentBlock) {
        mMode = BlockSpaceMode::ParentChain;
    }

    switch (mMode) {
        case BlockSpaceMode::Absolute:
            out = mMatrix;
            return false;
        case BlockSpaceMode::Relative:
            out = mMatrix;
            return true;
        case BlockSpaceMode::ParentChain:
            if (mParentBlock) {
                const bool relative = static_cast<BlockSpace*>(mParentBlock)->GetMatrix(out);
                out                 = mMatrix * out;
                return relative;
            }
            out = mMatrix;
            return false;
    }
    out = mMatrix;
    return false;
}

void BlockSpace::EnterSpace(Matrix& toLocal) {
    // Матрица цепочки зависит от родителей: обращается целиком
    if (mParentBlock) {
        Matrix total;
        const bool relative  = GetMatrix(total);
        const Matrix inverse = total.GetInverse();
        toLocal              = relative ? toLocal * inverse : inverse;
        return;
    }
    if (!mInverseValid) {
        mInverse      = mMatrix.GetInverse();
        mInverseValid = true;
    }
    toLocal = mMode == BlockSpaceMode::Relative ? toLocal * mInverse : mInverse;
}
