#pragma once
#include "core/common.h"
#include "math/Matrix.h"

#include <vector>

class BlockBase;

// Состояние экземпляра разделяемой модели: какой список детей рисует и коллизит каждый
// блок-ссылка модели у этого экземпляра и где стоят её подвижные узлы. Дерево модели одно на все экземпляры и при обходе
// только читается; блок без записи здесь берёт своё значение
class ModelInstanceState {
public:
    // Чужой тип блока и номер вне его списков не запоминаются
    void SetList(BlockBase* key, int32 list);
    // -1 - у экземпляра записи нет
    int32 FindList(const BlockBase* key) const;

    // Матрица подвижного узла модели; блок другого типа не запоминается
    void SetMatrix(BlockBase* space, const Matrix& matrix);
    // nullptr - у экземпляра записи нет
    const Matrix* FindMatrix(const BlockBase* space) const;

private:
    struct KeyList {
        const BlockBase* mKey;
        int32 mList;
    };
    struct SpaceMatrix {
        const BlockBase* mSpace;
        Matrix mMatrix;
    };
    std::vector<KeyList> mLists;
    std::vector<SpaceMatrix> mMatrices;
};
