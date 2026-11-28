#pragma once
#include "core/common.h"
#include "graphics/scene3d/Scene3D.h"

#include <vector>

class TheGame;
class Renderer;
class Material;
class Vector3;

// Ассерты terrain.cpp, общие для чанк- и grid-слоя
static const int32 kTerrainAssertCode       = static_cast<int32>(0x88762715);
static const char* const kTerrainAssertFmt  = " File = %s, Line = #%ld, Date = %s ";
static const char* const kTerrainAssertFile = "C:\\Nek\\VRAPPLVS\\terrain\\terrain.cpp";
static const char* const kTerrainAssertDate = "Dec  4 2007";

// Вершина чанк-слоя, раскладка scene3d::VertexFormat::PositionColorUv
struct TerrainDetailVertex {
    float mX;
    float mY;
    float mZ;
    uint32 mColor; // DIFFUSE
    float mU;
    float mV;
};

// Чанк-слой растительности террейна: вершинный буфер треугольников билбордов одного
// вида ("kust"/"tree23"/"tree45"/"aa2"/"aa3"). Пять штук живут в
// Terrain::mChunkLayers[0..4]; буфер заполняет построитель grid-слоя, слой хранит и
// рисует. Материал ищется при первом Render в модуле, выбранном CreateDetailLayers
// ("aa" одиночная игра, "tr" сетевая)
class TerrainDetailChunkLayer {
public:
    // Вид билборда BuildBillboard. Имена квадов - по слоям, которые их эмитят
    enum : int32 {
        kBillboardBlade        = 0, // травинка (слой kust)
        kBillboardBladeFlip    = 1, // травинка с отражённой UV нижнего угла
        kBillboardTree23       = 2, // обычный квад, весь атлас
        kBillboardTree45       = 3,
        kBillboardAa2          = 4,
        kBillboardTallLeft     = 5, // высокий квад, левая половина атласа
        kBillboardRight        = 6, // обычный квад, правая половина атласа
        kBillboardTallRightSub = 7, // высокий квад, часть правой половины; не эмитится
        kBillboardTallLeftSub  = 8, // высокий квад, часть левой половины; не эмитится
    };

    TheGame* mTheGame; // Render не читает, лукап идёт через gTheGamePtr
    // Вершины кадра: пишет построитель, сбрасывает ResetCount. Квад занимает 6 вершин,
    // и в один слой может попасть каждая клетка сетки; плотность сетки меняется и после
    // создания слоя, поэтому буфер растёт по месту
    std::vector<TerrainDetailVertex> mVerts;
    Material* mMaterial;       // кэш первого Render
    const char* mMaterialName; // имя материала, статическая строка
    const char* mModuleName;   // имя модуля-источника "aa"/"tr"
    // Вершины кадра в кольце Scene3D: главный вид и зеркала рисуют одну заливку
    scene3d::FrameVertices mFrameVertices {};
    bool mMissingReported {};

    // 0x616FF0 - поля, буфер под квад на каждую из count клеток и rand-таблицы
    // раскладки InitRandomTables (сид 0x86E, пересоздаются при каждом создании слоя)
    TerrainDetailChunkLayer(TheGame* game, int32 count, const char* materialName, const char* moduleName);
    // 0x6197E0 - ленивый лукап материала (без материала слой не рисуется) и одна
    // отрисовка списка треугольников из куска кадра
    void Render(Renderer* renderer);

    // 0x6197D0 - сброс счётчика перед пере-раскладкой кадра
    void ResetCount() {
        mVerts.clear();
    }

    // 0x619770 - эмиссия одного инстанса растительности в этот слой: копии *pos/*dir
    // защищают от их мутации в цикле раскладчика
    void EmitInstance(const Vector3* pos, const Vector3* dir, float scale, float k, int32 type);

    // 0x6170A0 - писатель одной вершины в конец mVerts
    void PushVertex(const Vector3& pos, uint32 color, float u, float v);

    // 0x617110 - построитель геометрии билборда по типу (0..8, раскладчик эмитит
    // 0..6). Оси: up = (0, 0, 1), горизонталь = dir (per-instance, не к камере). Цвет -
    // серый по яркости дня, альфа = k * 255
    void BuildBillboard(const Vector3* pos, const Vector3* dir, float scale, float k, int32 type);

    // Квад билборда (типы 2-8): 4 угла от pos/dir, верхняя ось top = H * up, U-атлас
    // [uLo..uHi], зеркалирование по v7
    void EmitBillboardQuad(const Vector3& pos, const Vector3& dir, float scale, uint32 color, int32 v7, const Vector3& top, float uLo, float uHi);
};
