#pragma once
#include "BlockContainer.h"
#include "math/Matrix.h"

class ModelInstanceState;

// Режим матрицы пространства без родителя. Absolute - матрица заменяет текущую,
// Relative - домножается на текущую (GetMatrix возвращает true)
enum class BlockSpaceMode : int32 {
    Absolute = 0,
    Relative = 1,
};

class BlockSpace : public BlockContainer {
private:
    BlockSpaceMode mMode {BlockSpaceMode::Absolute};
    Matrix mMatrix {};
    // Обратная к mMatrix: считается при первом запросе после смены матрицы
    Matrix mInverse {};
    bool mInverseValid {};

public:
    BlockSpace();
    // Файловый тип 24; mMatrix по умолчанию identity
    BlockSpace(const char* name);

    int ReadFromFile(FILE* f, void* data1, void* data2) override;

    // Итоговая матрица пространства по mMode; true - она относительная. Матрицу узла, записанную
    // в состоянии экземпляра state, пространство берёт оттуда
    bool GetMatrix(Matrix& out, const ModelInstanceState* state = nullptr) const; // 0x5F2580
    // Преобразование "окружение -> текущее пространство" переводится в это пространство:
    // у относительного пространства домножается на обратную матрицу, абсолютное её
    // подставляет вместо него
    void EnterSpace(Matrix& toLocal, const ModelInstanceState* state = nullptr);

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
