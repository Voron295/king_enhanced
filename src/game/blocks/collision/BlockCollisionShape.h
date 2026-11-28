#pragma once
#include "game/blocks/BlockBase.h"
#include "game/blocks/collision/ShapeData.h"
#include "game/blocks/collision/ShapeFace.h"
#include "game/blocks/collision/ShapeParams.h"

// Блок коллизионного примитива (внутренний тип 9; файловые типы 12-17, 20, 23,
// маппинг на mShape.mType: 12->5, 13->0, 14->1, 15->2, 16->3, 17->4, 20->7, 23->6).
// Рисуется только подтип 0 (меш из mParams), остальные - чистая коллизия
// (ProcessColPoint кладет в результат указатели на mParams и mShape).
// way-блоки (mType 7, имя "way*") конвертируются в RoomRoad при загрузке.
// Генератор деревьев создает такие блоки в рантайме ("sharpTerrainTree", 0x5C8560).
// Деструктор освобождает mShape.mData (по типу) и mParams.mValues
class BlockCollisionShape : public BlockBase {
public:
    ShapeParams mParams;
    ShapeData mShape;
    // Блок, создавший эту форму во время игры (генератор дерева у коллизии ствола)
    BlockBase* mSourceBlock = nullptr;

    BlockCollisionShape(const char* name, int32 shapeType);
    // 0x5C8740 - своя часть: mShape.Destroy() и mParams.mValues
    ~BlockCollisionShape() override;

    int ReadFromFile(FILE* f, void* data1, void* data2) override; // 0x5F9290
    int Render(int renderFlags, Renderer* renderer) override;     // 0x5F9310
    int ProcessColPoint(int flags, ColPoint& point) override;     // 0x5F9360
};

// Колбэк точечного запроса VisitShapesAtPoint: params - параметры формы, содержащей точку (в объекте сразу
// за mParams лежит mShape); возврат игнорируется
typedef int (*ShapeQueryCallback)(ShapeParams* params, void* arg);

// 0x5DBE40 - точечный запрос по дереву блоков от root вглубь: точка (x, y, z) по пути переводится в локальные
// пространства (ContainerStatic / AnmObj - инверсной матрицей их BlockSpace), и для каждого BlockCollisionShape,
// чей объём содержит точку, зовётся callback(&mParams, arg). Так машина, камера и стриминг узнают, в каких
// триггер-объёмах комнаты находятся
void VisitShapesAtPoint(BlockBase* root, float x, float y, float z, ShapeQueryCallback callback, void* arg);
