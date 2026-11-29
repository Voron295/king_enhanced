#pragma once
#include "game/blocks/model/EffectVertex.h"
#include "game/core/PoseInterpolation.h"

class ColPoint;
class GameModule;
class Material;
class Renderer;

// Элемент стека теней BlockShadowObj: готовая к сабмиту сетка тени под объектом - rows строк
// по 6 вершин над четырёхугольником опоры corners[4] (corners[1] вдоль одной стороны от corners[0],
// corners[2] - вдоль другой, corners[3] - напротив). BuildHeightGrid берёт высоту по пространствам
// коллизионных точек (веер граней, терраин, плоскость, интерполяция пропусков), BuildShadowMesh -
// напрямую по терраину или ближайшей точке контакта. Индексы - общий узор сетки тени Scene3D
class ShadowStackItem {
public:
    // 6 столбцов x 36 строк вершин - ровно под общий узор индексов
    static const int32 kMaxVerts = 216;

    EffectVertex mVerts[kMaxVerts];
    uint32 mIndexCount {};
    uint32 mVertexCount {};
    Material* mMaterial {};
    // Модуль материала: по его таблицам разрешается цепочка родителей и слоёв
    GameModule* mModule {};
    // 1 после BuildShadowMesh, 0 после BuildHeightGrid; читателей нет
    uint32 mFlatMesh {};
    // Пространство кузова, по чьей позе построена тень: на отрисовке тень едет с ним
    PoseInterpolation::Anchor mAnchor;

    ~ShadowStackItem() {}

    // 0x5799C0 - освещённая сетка без отсечения граней
    void Draw(Renderer* renderer);

    // 0x579A30 - 0: тень не построена (вызыватель снимает элемент со стека)
    int BuildHeightGrid(ColPoint* records, uint32 count, const Vector3* corners, uint32 rows, float extentZ, Material* material);

    // 0x57B260 - 0: тень не построена
    int BuildShadowMesh(ColPoint* records, uint32 count, const Vector3* corners, uint32 rows, float extentZ, Material* material);
};
