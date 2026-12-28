#pragma once
#include "core/common.h"
#include "graphics/scene3d/StaticMeshArena.h"

#include <unordered_map>
#include <vector>

class BlockBase;
class GameModule;
class Material;
class ModelElement;
struct MeshPrimitiveData;
struct MeshVertex;

// Упаковка готовых данных отрисовки моделей модуля (после BuildRenderData) в
// арену статических буферов: вершины мешей Model6/7 и индексы их элементов,
// вершины склеенных элементов, прогоны граней элементов типа 8. Вершины собираются
// из потоков примитива
class StaticMeshBuilder {
public:
    StaticMeshBuilder(StaticMeshArena* arena, Material* materials);

    // Колбэк обхода дерева модуля (контекст - StaticMeshBuilder)
    static int Visit(BlockBase* block, void* context);

private:
    void AddMesh(MeshVertex* vertices, MeshPrimitiveData* prim);
    void AddElement(ModelElement* element);
    void RankMaterial(int32 materialId);
    void AddIndexedElement(ModelElement* element);
    void AddFaceRuns(ModelElement* element);
    // Вершины примитива в раскладке арены; false - у примитива нет позиций
    bool PackPrimitive(const MeshPrimitiveData& prim, scene3d::MeshLayout layout, std::vector<uint8>& out) const;

    StaticMeshArena* mArena;
    Material* mMaterials;
    uint32 mRank {};
    // Меш по массиву вершин, который получают его элементы
    std::unordered_map<const MeshVertex*, MeshPrimitiveData*> mMeshes;
    std::vector<uint8> mVertices;
    std::vector<uint16> mIndices;
};

// Наборы координат текстур в потоках примитива (подряд с нулевого, не больше 4)
uint32 StaticUvStreams(const MeshPrimitiveData& prim);
// Раскладка арены для примитива с нормалями или без
scene3d::MeshLayout StaticMeshLayout(bool lit, uint32 uvStreams);

// Арена модуля: упаковка после BuildRenderData. Буферы создаются сразу в потоке
// устройства, иначе позже (UploadModuleStaticMeshes)
void BuildModuleStaticMeshes(GameModule* module);
// Поток устройства: создание буферов загруженного в фоне модуля
void UploadModuleStaticMeshes(GameModule* module);
// Главный поток вне отрисовки: освобождение копий у модулей, чьи буферы создала
// первая отрисовка (модуль загружен до создания устройства). Из самой отрисовки
// нельзя: вызывающий ещё держит указатели на данные примитивов
void ReleaseDrawUploadedCopies();
