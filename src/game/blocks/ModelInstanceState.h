#pragma once
#include "core/common.h"
#include "graphics/LightData.h"
#include "math/Matrix.h"

#include <deque>
#include <vector>

class BlockBase;

// Состояние экземпляра разделяемой модели: какой список детей рисует и коллизит каждый
// блок-ссылка модели у этого экземпляра, где стоят её подвижные узлы и чем светят лампы. Дерево модели одно на все экземпляры и при обходе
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

    // Лампа модели у этого экземпляра: горит ли и чем светит. Описание света своё у каждого
    // экземпляра: менеджер света держит в нём мерцание и метки кадра
    struct LampState {
        const BlockBase* mLamp {};
        bool mLit {};
        mutable LightData mLight;
    };
    // Запись лампы; первая создаётся погашенной с описанием initial
    LampState& AccessLamp(const BlockBase* lamp, const LightData& initial);
    // nullptr - у экземпляра записи нет
    const LampState* FindLamp(const BlockBase* lamp) const;

    // Раскраска: сколько шагов пройти по цепочке родителей материала (par в .res) от
    // материала модели; 0 - материал модели
    void SetPaint(int32 paint) { mPaint = paint; }
    int32 GetPaint() const { return mPaint; }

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
    // Адреса записей постоянны: на описание света ссылается свет кадра
    std::deque<LampState> mLamps;
    int32 mPaint {};
};
