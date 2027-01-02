#include "BlockSpace.h"

#include "game/blocks/ModelInstanceState.h"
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
// Итоговая матрица пространства. У пространства с родителем режим цепочки: out = mMatrix * матрица родителя,
// а родитель без проверки типа считается BlockSpace. Возврат - матрица относительная: домножается на текущую,
// а не заменяет её
bool BlockSpace::GetMatrix(Matrix& out, const ModelInstanceState* state) const {
    const Matrix* const own = state ? state->FindMatrix(this) : nullptr;
    const Matrix& matrix    = own ? *own : mMatrix;
    if (mParentBlock) {
        const bool relative = static_cast<const BlockSpace*>(mParentBlock)->GetMatrix(out, state);
        out                 = matrix * out;
        return relative;
    }
    out = matrix;
    return mMode == BlockSpaceMode::Relative;
}

void BlockSpace::EnterSpace(Matrix& toLocal, const ModelInstanceState* state) {
    // Матрица цепочки зависит от родителей, матрица экземпляра - от него: обращаются целиком
    if (mParentBlock || (state && state->FindMatrix(this))) {
        Matrix total;
        const bool relative  = GetMatrix(total, state);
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
