#pragma once
#include "core/common.h"
#include "game/terrain/VertexData.h"

class TerrainRoam;
struct TerrainRoamNode;

// Запись геоморфа в кольце mesh->mVertexRecList. Вершина узла плавно едет от mSource
// (середина ребра родителей - где вершина была до сплита) к mTarget (высота
// хайтмапа) за mDurationMs от mStartTime. RebuildBuffers каждый кадр пишет лерп в
// mesh->mVertexDataArray[*mNode->mIndexPtr]; по истечении запись удаляется
struct VertexRec {
    VertexRec* mNext;       // кольцо
    VertexRec* mPrev;
    uint32 mStartTime;      // mesh->mBuildTime на момент создания
    uint32 mDurationMs;     // 5 / 100 / 250 по lodLevel (<9 / 9..10 / >=11)
    TerrainRoamNode* mNode; // ctor ставит node->mVertexRec = this, dtor обнуляет
    VertexData mTarget;     // финальная вершина, истинная высота
    VertexData mSource;     // стартовая, середина ребра родителей
    TerrainRoam* mMesh;

    // 0x60F060
    VertexRec(uint32 buildTime, TerrainRoamNode* node, const VertexData* interpVD, const VertexData* builtVD, uint32 lodLevel, TerrainRoam* mesh);
    // 0x60F140. Кольцо не трогает: развязывает вызывающий
    ~VertexRec();

    // 0x60F150 - записать лерп в vertex-массив; 1 - анимация истекла
    int UpdateGeomorph(uint32 now);
    // 0x60F210 - поправить UV цели при тороидальном сдвиге origin
    void SetTargetUV0(float u, float v);
    void SetTargetUV1(float u, float v);
};
