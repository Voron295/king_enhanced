#pragma once
#include "game/blocks/BlockBase.h"
#include "game/blocks/model/Face.h"
#include "game/blocks/model/MeshData.h"

#include <vector>

class BlockContainer;
class Material;
struct ModelStats;

// Подряд идущие грани элемента типа 8 с одним материалом, отсечением,
// порогом детализации, раскладкой вершин и числом видимых наборов UV: одна
// отрисовка из арены модуля
struct ModelFaceRun {
    uint32 mFaceCount {};
    // Головная грань прогона: грани освобождаются после заливки в арену
    int16 mFormat {};
    int32 mMaterialId {};
    int16 mDetailThreshold {};
    // Вершины граней подряд и треугольники в порядке граней
    StaticMeshRange mRange {};
    // Те же треугольники в обратном порядке граней
    uint32 mReverseFirstIndex {};
    // Статистика полос
    uint32 mStripFaces {};
    uint32 mStripTriangles {};
};

// Элемент модели - набор граней (файловые типы 8 и 35, внутренний 1).
// 0x683B54 - главный флаг рендера моделей
inline uint32 gModelRenderEnabled = 1;

// Вершины НЕ хранит - берет массив родительского меш-контейнера
// (data1 в LoadChildren). ProcessColPoint не переопределен - коллизия
// живет в блоках-примитивах, не в визуальном меше.
class ModelElement : public BlockBase {
public:
    // Вершины родительского меш-контейнера (не владеет)
    MeshVertex* mVertices;
    int32 mFacesCount;
    // После сборки render-данных (Lit/Baked) или заливки в арену модуля -
    // nullptr; mFacesCount остаётся
    Face* mFaces;
    MeshPrimitiveData mPrimData;
    // 0 - обычный меш (тип 8); тип 35 читает режим из файла
    enum : int16 {
        kElementFaces   = 0,
        kElementLit     = 1, // нормали для освещения; без kRenderIntensity - kElementBaked
        kElementBaked   = 2, // HW-статика с запечённым цветом
        kElementIndexed = 3, // triangle list, индексы запекаются при загрузке
    };
    int16 mRenderFlag;
    int32 mMaterialId;

    std::vector<ModelFaceRun> mFaceRuns;

    ModelElement(const char* name, int16 renderFlag);             // 0x5F14F0
    ~ModelElement() override;                                     // 0x5F14D0

    int ReadFromFile(FILE* f, void* data1, void* data2) override; // 0x5F0890
    int Render(int renderFlags, Renderer* renderer) override;     // 0x5F16E0
    void UpdateBoundingSphere() override;                         // 0x5F0A40
    // Модель собирается кусками: у неё есть модуль (материалы), и все дети - элементы
    static bool CanCollectModel(BlockContainer& model);
    // Видимые куски элементов модели в список вида; inside - модель целиком в виде
    static void CollectModel(BlockContainer& model, int renderFlags, bool inside, RenderCollector& collector);
    // Запекает HW render-данные при загрузке: не kElementIndexed - по граням; kElementIndexed - перекрашивает
    // вершины родителя цветом материала; kElementLit/kElementBaked - собирает элемент-буфер из граней и освобождает
    // CPU-массив граней. ctx - от родительского меша
    void BuildRenderData(RenderBuildContext* ctx); // 0x5F0AD0

private:
    // Куски элемента в порядке отрисовки: visit(const ModelPiece&). forcedRun - вместо прогона
    // граней элемента с единственным прогоном
    template <class Visit>
    void VisitPieces(int renderFlags, Material* materials, int32 paint, int32 detailPercent, uint8 fadeAlpha, ModelStats& stats, const ModelFaceRun* forcedRun, Visit visit) const;
};
