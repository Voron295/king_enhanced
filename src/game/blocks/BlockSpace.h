#pragma once
#include "BlockContainer.h"
#include "math/Matrix.h"

// Режим итоговой матрицы пространства. Absolute - матрица заменяет текущую,
// Relative - домножается на текущую (GetMatrix возвращает 1), ParentChain -
// произведение с цепочкой родительских пространств
enum class BlockSpaceMode : int32 {
    Absolute    = 0,
    Relative    = 1,
    ParentChain = 2,
};

class BlockSpace : public BlockContainer {
private:
    BlockSpaceMode mMode {BlockSpaceMode::Absolute};
    Matrix mMatrix {};
    uint32 mPoseStamp {}; // проход PoseInterpolation, в котором записана прежняя матрица
    uint32 mPoseSerial;   // номер пространства за время работы игры: адрес удалённого может занять другое
    static uint32 NextPoseSerial();

public:
    BlockSpace();
    // Файловый тип 24; mMatrix по умолчанию identity
    BlockSpace(const char* name);
    ~BlockSpace() override;
    uint32 GetPoseSerial() const { return mPoseSerial; }

    int ReadFromFile(FILE* f, void* data1, void* data2) override;

    // Итоговая матрица пространства по mMode
    Matrix* GetMatrix(Matrix& out); // 0x5F2580

    // Режим MultiplyMatrix
    enum : int32 {
        kMatrixSet             = 0,
        kMatrixPreMultiply     = 1,
        kMatrixMultiplyInPlace = 2,
    };
    // 0x5F2150 - принять матрицу по режиму:
    // kMatrixSet - положить как есть;
    // kMatrixPreMultiply - mMatrix = (*m) * mMatrix (порядок сложений operator*);
    // kMatrixMultiplyInPlace - mMatrix *= *m с другим порядком сложений (MultiplyInPlace);
    // остальное - ничего
    void MultiplyMatrix(Matrix* m, int32 method); // 0x5F2150

    // 0x5F2560 - копия mMatrix наружу без ветки по режиму mMode
    Matrix* CopyMatrix(Matrix* out) const {
        *out = mMatrix;
        return out;
    }
};

extern BlockSpace* gRootBlockSpace;

// 0x5E1920 - домножить матрицу пространства по режиму method; блок другого типа и ноль молча пропускаются
void SetBlockSpaceMatrix(BlockSpace* space, int32 method, Matrix* mat);

// 0x4E4982 - принять матрицу пространству с двумя фатальными диагностиками: нулевой блок и тип не
// BlockType::Space. Хвост - SetBlockSpaceMatrix
void ReplaceSpace(BlockSpace* space, int32 method, Matrix* mat);
