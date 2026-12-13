#include "BlockLod.h"

#include "core/DisplaySettings.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/blocks/model/ModelElement.h"
#include "graphics/Renderer.h"
#include "io/GameFile.h"
#include "math/Matrix.h"

#include <algorithm>

BlockLod::BlockLod(const char* name, int32 shapeType)
    : BlockContainer(name, BlockType::Lod, 2) {
    mShape.mType = shapeType;
}

// 0x5F0730
BlockLod::~BlockLod() {
    mShape.Destroy();
}

// 0x5F8E60
// Формат: bounding-сфера, payload объема (по mShape.mType), бюджет детей
int BlockLod::ReadFromFile(FILE* f, void* data1, void* data2) {
    ReadVector4FromFile(mPos, f);
    mShape.ReadFromFile(f);

    int32 count        = ReadIntFromFile(f);
    const int32 result = LoadChildren(f, count, 2, data1, data2);
    mDetailedList      = FindDetailedList();
    mNearOnly          = mDetailedList != kNoDetailedList && !GetSubBlockAt(1);
    return result;
}

// Сферы и цилиндры в поставке вложены кольцами: ближний вариант - детальный. Плоскости делят
// мир на области без ближней стороны, и детальный вариант - где граней больше. Единственный
// список ближней стороны - деталь, которую модель убирает вдали; единственный дальний или
// плоскостной - отсечение по области, а не уровень детализации
int8 BlockLod::FindDetailedList() {
    BlockBase* const inside  = GetSubBlockAt(0);
    BlockBase* const outside = GetSubBlockAt(1);
    if (!inside && !outside) {
        return kNoDetailedList;
    }
    if (mShape.mType == ShapeData::kShapePlane) {
        if (!inside || !outside) {
            return kNoDetailedList;
        }
        const uint32 insideFaces  = CountListFaces(inside);
        const uint32 outsideFaces = CountListFaces(outside);
        if (insideFaces == outsideFaces) {
            return kNoDetailedList;
        }
        return insideFaces > outsideFaces ? 0 : 1;
    }
    return inside ? 0 : kNoDetailedList;
}

uint32 BlockLod::CountListFaces(BlockBase* head) {
    uint32 faces = 0;
    for (BlockBase* block = head; block; block = static_cast<BlockBase*>(block->mNext)) {
        faces += CountFaces(block);
    }
    return faces;
}

// Ключ и LOD рисуют один список: берётся самый богатый
uint32 BlockLod::CountFaces(BlockBase* block) {
    if (block->mType == BlockType::ModelElement) {
        return static_cast<uint32>(static_cast<ModelElement*>(block)->mFacesCount);
    }
    if (block->mType == BlockType::Lod) {
        BlockLod* const lod = static_cast<BlockLod*>(block);
        if (lod->mDetailedList != kNoDetailedList) {
            return CountListFaces(lod->GetSubBlockAt(lod->mDetailedList));
        }
    }
    const bool single = block->mType == BlockType::Lod || block->mType == BlockType::Ref;
    uint32 faces      = 0;
    for (int32 list = 0; list < block->GetSubBlocksCount(); ++list) {
        const uint32 listFaces = CountListFaces(block->GetSubBlockAt(list));
        faces                  = single ? std::max(faces, listFaces) : faces + listFaces;
    }
    return faces;
}

int32 BlockLod::SelectList(Vector3 eye, bool forceNearOnly) {
    const int32 list = mShape.ContainsPoint(eye) ? 0 : 1;
    if (!gDisplaySettings.noLod || mDetailedList == kNoDetailedList || list == mDetailedList || (mNearOnly && !forceNearOnly)) {
        return list;
    }
    // Вложенный узел, который ничего не рисует, - намеренно пустой список; отсутствующий - расстояние без детали
    if (GetSubBlockAt(list) && !DrawsSomething(list, eye, forceNearOnly)) {
        return list;
    }
    return mDetailedList;
}

bool BlockLod::DrawsSomething(int32 list, Vector3& eye, bool forceNearOnly) {
    BlockBase* const head = GetSubBlockAt(list);
    if (!head) {
        return false;
    }
    if (head->mNext || head->mType != BlockType::Lod) {
        return true;
    }
    // Вложенный узел сам выбирает список по тому же правилу, что при отрисовке
    BlockLod* const next = static_cast<BlockLod*>(head);
    return next->DrawsSomething(next->SelectList(eye, forceNearOnly), eye, forceNearOnly);
}

// 0x5F8EA0
int BlockLod::Render(int renderFlags, Renderer* renderer) {
    if (!BlockBase::Render(renderFlags, renderer)) {
        return 0;
    }
    RenderChildList(SelectList(renderer->GetLodLocalPos(), renderer->GetView().Has(kViewLodForcedDetail)), renderFlags, renderer);
    return 1;
}

void BlockLod::Collect(int renderFlags, RenderCollector& collector) {
    if (BeginCollect(collector)) {
        CollectChildList(SelectList(collector.GetLodLocalPos(), collector.GetView().Has(kViewLodForcedDetail)), renderFlags, collector);
    }
}

// 0x5F8F80 - порядок обхода списков по положению сегмента запроса относительно
// границы объема: целиком внутри - только список 0; целиком снаружи - только
// список 1; пересекает границу - оба, порядок по стартовой точке (внутри ->
// (0,1), снаружи -> (1,0)), причем попадание засчитывается только если точка
// контакта ребенка лежит с той же стороны границы, что и его список
int BlockLod::ProcessColPoint(int colFlags, ColPoint& point) {
    point.mHitShapeData = &mShape;

    Vector3 start      = point.mMatrix.TransformPoint(point.mSegStart);
    Vector3 end        = point.mMatrix.TransformPoint(point.mSegEnd);
    Vector3 savedStart = start;

    // Пересекает ли сегмент границу объема (TestSegment ловит вход только
    // с "правильной" стороны - проверяются оба направления; p0/p1 клобберятся)
    bool crosses = mShape.TestSegment(colFlags, start, end, point.mRadius) != 0;
    if (!crosses) {
        crosses = mShape.TestSegment(colFlags, end, start, point.mRadius) != 0;
    }
    bool inside = mShape.ContainsPoint(savedStart) != 0;

    if (!crosses) {
        if (inside) {
            // Целиком внутри
            return ProcessColPointChildList(0, colFlags, point);
        }
        // Целиком снаружи
        return ProcessColPointChildList(1, colFlags, point);
    }

    if (inside) {
        // Вход изнутри: (0, 1)
        int r = ProcessColPointChildList(0, colFlags, point);
        if (r && mShape.ContainsPoint(point.mHitPoint)) {
            return r;
        }
        r = ProcessColPointChildList(1, colFlags, point);
        if (r && !mShape.ContainsPoint(point.mHitPoint)) {
            return r;
        }
        return 0;
    }

    // Выход снаружи: (1, 0)
    int r = ProcessColPointChildList(1, colFlags, point);
    if (r && !mShape.ContainsPoint(point.mHitPoint)) {
        return r;
    }
    r = ProcessColPointChildList(0, colFlags, point);
    if (r && mShape.ContainsPoint(point.mHitPoint)) {
        return r;
    }
    return 0;
}

// 0x5F8F00 - выбор списка по позиции обратной матрицы узла (nodeMatrix). Режим
// без LOD сюда не доходит: звуки и свет скрытых ламп выбираются по объему
int BlockLod::PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) {
    if (!BlockBase::PreRender(renderFlags, nodeMatrix, viewMatrix, renderer)) {
        return 0;
    }

    Vector3 origin = renderer->GetInverseOrigin(*nodeMatrix);
    PreRenderChildList(mShape.ContainsPoint(origin) ? 0 : 1, renderFlags, nodeMatrix, viewMatrix, renderer);
    return 1;
}
