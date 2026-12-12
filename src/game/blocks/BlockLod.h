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
    void Collect(int renderFlags, RenderCollector& collector) override;
    int ProcessColPoint(int flags, ColPoint& point) override;                                            // 0x5F8F80
    int PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) override; // 0x5F8F00

    // Рисуемый список при глазе eye в пространстве блока. В режиме без LOD -
    // самый детальный, если исходный выбор что-то рисует. Деталь без дальнего варианта (фонарь,
    // колесо) вдали рисуют только виды, которые видит игрок: тени и пробы окружения (sideEffectFree)
    // дальше её не показывают
    int32 SelectList(Vector3 eye, bool sideEffectFree = false);

private:
    static constexpr int8 kNoDetailedList = -1;
    // Список с самой детальной геометрией. kNoDetailedList - узел не задаёт уровни
    // детализации: списки не различаются, у плоскости один из списков пуст или единственный
    // список лежит на дальней стороне сферы (отсечение). Единственный список ближней стороны
    // сферы - деталь, у которой нет дальнего варианта
    int8 mDetailedList {kNoDetailedList};
    // Единственный список ближней стороны: у узла нет дальнего варианта
    bool mNearOnly {};

    int8 FindDetailedList();
    // Рисует ли список что-нибудь с учётом выбора вложенных LOD: цепочка может
    // кончиться пустым списком
    bool DrawsSomething(int32 list, Vector3& eye, bool sideEffectFree);
    static uint32 CountFaces(BlockBase* block);
    static uint32 CountListFaces(BlockBase* head);
};
