#pragma once
#include "core/common.h"
#include "graphics/scene3d/StaticMeshArena.h"

class Material;

// Состав вершины: битовая маска, число наборов текстурных координат - в битах 8-11
enum : uint32 {
    VERTEX_XYZ     = 0x002,
    VERTEX_NORMAL  = 0x010,
    VERTEX_DIFFUSE = 0x040,
};

// Один поток вершинных данных: указатель на первый элемент и шаг в байтах
struct VertexStream {
    void* mData {};
    uint32 mStride {};
};

// Потоки текстурных координат вершины: основной набор и дополнительные
constexpr int32 kMaxTexCoordSets = 8;

// Вершина, собранная из раздельных потоков
struct StridedVertexData {
    VertexStream mPosition;
    VertexStream mNormal;
    VertexStream mDiffuse;
    VertexStream mSpecular;
    VertexStream mTexCoords[kMaxTexCoordSets];
};

// Данные отрисовки примитива; встроен в BlockModel6/BlockModel7, ModelElement и Face. Собирается при загрузке
// модуля, упаковывается в арену статических буферов и после её заливки освобождается - остаются место
// в арене и описание формата
struct MeshPrimitiveData {
    uint32 mVertsCount {};
    StridedVertexData* mStrideData {};
    int32 mFormat {}; // биты VERTEX_*; VERTEX_NORMAL выбирает путь материала при отрисовке
    // Число UV-наборов на вершину в mUVSets
    uint8 mUVSetCount {};
    // Пары u/v, mUVSetCount наборов на вершину: у граней - доп. слои без
    // основного UV, у Model6/Model7 - основной UV в слоте 0 и доп. наборы
    void* mUVSets {};
    // Исходные UV для анимации материалов, mUVSetCount + 1 набор на вершину
    // (слот 0 - основной UV); создаётся, только если материал анимирует UV
    void* mAnimSourceUVs {};
    // Освещение нормалями (грань format-bit1 при SW или элемент kElementLit):
    // 32-байтные вершины с нормалью, FVF XYZ|NORMAL
    void* mProcessedA {};
    // HW-путь (все прочие / kElementBaked): 32-байтные вершины с запеченным
    // diffuse-цветом, FVF XYZ|DIFFUSE
    void* mProcessedB {};
    uint16* mIndices {};
    // Место в арене статических буферов модуля: вершины меша или склеенного
    // элемента; у индексного элемента - вершины меша-родителя и свои индексы
    StaticMeshRange mStatic {};

    MeshPrimitiveData()                                    = default;
    MeshPrimitiveData(const MeshPrimitiveData&)            = delete;
    MeshPrimitiveData& operator=(const MeshPrimitiveData&) = delete;
    ~MeshPrimitiveData(); // 0x5E57E0
    // Собирает D3DStridedData (mStrideData) по цепочке материала: слоты
    // позиции/нормали/диффуза + доп. UV-потоки, число texcoord-наборов в
    // старший байт mFormat. Не строит ничего, если оба mProcessed* пусты
    void BuildStridedData(Material* materials, int32 materialId); // 0x5E5C70
    // Буферы залиты в арену: копии в памяти процесса (вершины, наборы UV,
    // потоки, индексы) больше не читаются. Возврат - освобождённые байты
    uint32 ReleaseRenderCopies();
};
