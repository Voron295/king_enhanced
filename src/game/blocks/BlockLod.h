#pragma once
#include "BlockContainer.h"
#include "game/blocks/collision/BlockCollisionShape.h"

// LOD-контейнер (файловые типы 9/22 - плоскость, 10 - сфера, 11 - цилиндр;
// внутренний тип 8). Два списка детей: [0] рисуется, когда камера внутри
// объема mShape, [1] - когда снаружи. У сферы [0] - ближний детальный вариант;
// у плоскости детальный список бывает любым (полосы дорог у краёв карты).
// Переключение - чистый тест точки против объема, без порога расстояния.
// mShape.mType задаёт диспетчер загрузки по файловому типу (9/22 -> 5, 10 -> 1, 11 -> 3)
class BlockLod : public BlockContainer {
public:
    // Объем-переключатель; mType задает диспетчер, payload читает ReadFromFile
    ShapeData mShape;

    BlockLod(const char* name, int32 shapeType);
    ~BlockLod() override;                                                                                // 0x5F0730 - своя часть: mShape.Destroy()

    int ReadFromFile(FILE* f, void* data1, void* data2) override;                                        // 0x5F8E60
    int Render(int renderFlags, Renderer* renderer) override;                                            // 0x5F8EA0
    int ProcessColPoint(int flags, ColPoint& point) override;                                            // 0x5F8F80
    int PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) override; // 0x5F8F00

    // Рисуемый список при глазе eye в пространстве блока. В режиме без LOD -
    // самый детальный, если исходный выбор что-то рисует
    int32 SelectList(Vector3 eye);

private:
    static constexpr int8 kNoDetailedList = -1;
    // Список с самой детальной геометрией; kNoDetailedList - один из списков
    // пуст (отсечение, а не уровень детализации) или списки не различаются
    int8 mDetailedList {kNoDetailedList};

    int8 FindDetailedList();
    // Рисует ли исходный выбор списка что-нибудь: цепочка вложенных LOD может
    // кончиться пустым списком
    bool DrawsSomething(int32 list, Vector3& eye);
    static uint32 CountFaces(BlockBase* block);
    static uint32 CountListFaces(BlockBase* head);
};
