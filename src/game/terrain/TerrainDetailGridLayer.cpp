#include "TerrainDetailGridLayer.h"

#include "Terrain.h"
#include "TerrainDetailChunkLayer.h"
#include "core/Log.h"
#include "game/blocks/BlockContainer.h"
#include "game/core/TheGame.h"
#include "game/terrain/TerrainSharpMarker.h"
#include "game/terrain/TerrainVegTables.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"
#include "ui/menu/MenuControls.h"

#include <math.h>
#include <string.h>

// Пороги высот выбора деревьев
static float gVegAltUpper = 497.0f; // 0x728838 - порог высокорослых

// Масштабы типов растительности
static float gVegScale[7] = {1.0f, 7.5f, 3.0f, 7.5f, 15.0f, 7.5f, 7.5f}; // 0x685D70

// 0x616EF0 - детерминированный per-cell хэш по rand-таблицам: индекс цепочкой
// перестановок от |x|, |y|, |z| (младшие байты). Выдаёт нормаль, масштаб и тип;
// возврат - есть ли в клетке растительность
static int32 TerrainVeg_SampleCellRaw(int32 x, int32 y, int32 z, float* outNormal, float* outScale, int32* outType) {
    const uint32 ax = static_cast<uint8>(x <= 0 ? -x : x);
    const uint32 ay = static_cast<uint8>(y <= 0 ? -y : y);
    const uint32 az = static_cast<uint8>(z <= 0 ? -z : z);
    const int32 idx = static_cast<int32>(az) + gVegShuffle[ay + gVegShuffle[ax]];
    outNormal[0]    = gVegNormals[3 * idx];
    outNormal[1]    = gVegNormals[3 * idx + 1];
    outNormal[2]    = gVegNormals[3 * idx + 2];
    *outType        = gVegTypes[idx];
    *outScale       = gVegCellScale[idx];
    return gVegAlive[idx];
}

// 0x616FB0 - обёртка для сетки: z = 1
static int32 TerrainVeg_SampleCell(int32 x, int32 y, Vector3* outNormal, float* outScale, int32* outType) {
    float n[3];
    const int32 alive = TerrainVeg_SampleCellRaw(x, y, 1, n, outScale, outType);
    outNormal->x      = n[0];
    outNormal->y      = n[1];
    outNormal->z      = n[2];
    return alive;
}

// 0x619900
TerrainDetailGridLayer::TerrainDetailGridLayer(TheGame* game, Terrain* terrain) {
    mTerrain = terrain;
    mTheGame = game;
}

// 0x619930. В конце mMarkerCount = 0: на это опирается цикл скрытия в Driver
void TerrainDetailGridLayer::CreateMarkers() {
    for (int i = 0; i < 10; ++i) {
        if (mMarkers[i]) {
            continue;
        }
        TerrainSharpMarker* const m = new TerrainSharpMarker(&mMarkers[i]);
        mMarkers[i]                 = m;
        m->SetFlag(BlockFlag::Hidden);
        m->mParams.mFlags      = 1;
        m->mParams.mParam      = 50;
        m->mParams.mValueCount = 2;
        // Ширина 0.0 и два word {2, 0}
        int32* const values = new int32[2];
        values[0]           = 0;
        values[1]           = 2;
        m->mParams.mValues  = values;
        m->mShape.mCount    = 2;
        // Две точки маркера
        m->mShape.mData = new Vector3[2];
    }
    mMarkerCount = 0;
}

// 0x619AE0. Без комнаты после ассерта следует вызов по нулевому указателю room
void TerrainDetailGridLayer::BindMarkers() {
    const char* const roomName =
        gMenuControls->GetMultiplayerMode() ? "room_tr_000" : "room_aa_000";
    BlockBase* const room = BlockContainer::FindBlockByName(nullptr, roomName);
    if (!room) {
        KingReportError(kTerrainAssertCode, kTerrainAssertFmt, kTerrainAssertFile, 810, kTerrainAssertDate);
    }
    for (int i = 0; i < 10; ++i) {
        if (mMarkers[i]) {
            room->AddBlock(0, static_cast<BlockBase*>(mMarkers[i]));
        }
    }
}

// 0x619B60
TerrainDetailGridLayer::~TerrainDetailGridLayer() {
    for (int32 i = 0; i < 10; ++i) {
        BlockBase* const marker = static_cast<BlockBase*>(mMarkers[i]);
        if (marker) {
            marker->Remove();
            delete marker;
        }
    }
}

// 0x619BB0 - кадровая раскладка растительности.
// chunkLayers = {kust, tree23, tree45, aa2, aa3, nullptr}.
// Фаза 1 (ближняя сетка 250): кусты в слой [0], только ниже отметки 457.
// Фаза 2 (дальняя сетка 750): деревья и строения в слои [1..4] по типу клетки и
// высоте, только выше 457; после каждого эмита в радиусе 50 от камеры - показ
// маркера крутого склона. X-цепочки считаются без промежуточных усечений, Y - с
// усечением во float
void TerrainDetailGridLayer::Driver(TerrainDetailChunkLayer** chunkLayers) {
    Terrain* const terrain = mTerrain;

    // Камера кадра - double-поля GameBase, усекаются во float
    const float camX = static_cast<float>(mTheGame->mViewPos.x);
    const float camY = static_cast<float>(mTheGame->mViewPos.y);

    // Проекция gWorldFront точкой через RotationZ(yaw); для базы сеток нужны только X/Y
    Matrix m              = Matrix::RotationZ(static_cast<float>(mTheGame->mYawCurrent));
    const float baseProjX = gWorldFront.z * m.up.x + gWorldFront.y * m.front.x + gWorldFront.x * m.right.x + m.pos.x;
    const float baseProjY = gWorldFront.z * m.up.y + gWorldFront.y * m.front.y + gWorldFront.x * m.right.y + m.pos.y;

    // База ближней сетки: floor((proj * 250 * 0.25 + cam) / шаг); Y-цепочка усекается
    // во float пошагово
    const int32 nearBaseX = static_cast<int32>(floor(
        ((double)baseProjX * 250.0 * 0.25 + camX) / terrain->mNearStepX));
    float baseYf          = baseProjY * 250.0f;
    baseYf                = baseYf * 0.25f;
    baseYf                = baseYf + camY;
    const int32 nearBaseY =
        static_cast<int32>(floor((double)baseYf / terrain->mNearStepY));

    Vector3 pos {};
    Vector3 normal {}; // перетираются сэмплом клетки
    float cellScale = 1.0f;
    int32 cellType  = 0;

    // Полный проекционный вектор и направление билборда = cross(proj, gWorldUp)
    m                 = Matrix::RotationZ(static_cast<float>(mTheGame->mYawCurrent));
    const float projX = gWorldFront.z * m.up.x + gWorldFront.y * m.front.x + gWorldFront.x * m.right.x + m.pos.x;
    const float projY = gWorldFront.z * m.up.y + gWorldFront.y * m.front.y + gWorldFront.x * m.right.y + m.pos.y;
    const float projZ = gWorldFront.z * m.up.z + gWorldFront.y * m.front.z + gWorldFront.x * m.right.z + m.pos.z;
    Vector3 dir;
    dir.x = projZ * gWorldUp.y - projY * gWorldUp.z;
    dir.y = projX * gWorldUp.z - projZ * gWorldUp.x;
    dir.z = projY * gWorldUp.x - projX * gWorldUp.y;

    // Фаза 1: ближняя сетка - кусты (слой [0])
    chunkLayers[0]->ResetCount();
    for (int32 cx = 0, cellX = nearBaseX; cx < terrain->mNearCellsX; ++cx, ++cellX) {
        for (int32 cy = 0, cellY = nearBaseY; cy < terrain->mNearCellsY;
             ++cy, ++cellY) {
            if (!TerrainVeg_SampleCell(cellX, cellY, &normal, &cellScale, &cellType)) {
                continue;
            }
            const float stepX = terrain->mNearStepX;
            pos.x             = static_cast<float>((double)cellX * stepX - 250.0 * 0.5);
            pos.y             = static_cast<float>((double)cellY * terrain->mNearStepY - 250.0 * 0.5);
            pos.z             = 0.0f;
            Vector3 off;
            off.x          = normal.x * 2.8f * stepX; // X - одна цепочка,
            const float ny = normal.y * 2.8f;         // Y/Z - усечение после * 2.8,
            off.y          = ny * stepX;              // все три - на шаг X
            const float nz = normal.z * 2.8f;
            off.z          = nz * stepX;
            pos += off;
            if (!terrain->IsInsideDetailPatch(&pos)) {
                continue;
            }
            const double h = terrain->SampleDetailHeight(pos.x, pos.y);
            pos.z          = static_cast<float>(h);
            if (h < 457.0) {
                pos.x = pos.x - projX * 0.5f; // сдвиг куста к камере
                pos.y = pos.y - projY * 0.5f;
                pos.z = pos.z - projZ * 0.5f;
                chunkLayers[0]->EmitInstance(&pos, &dir, gVegScale[0] * cellScale, 1.0f, cellType & 1);
            }
        }
    }

    // Фаза 2: дальняя сетка - деревья и строения (слои [1..4])
    chunkLayers[1]->ResetCount();
    chunkLayers[2]->ResetCount();
    chunkLayers[3]->ResetCount();
    chunkLayers[4]->ResetCount();

    const int32 farBaseX = static_cast<int32>(floor(
        ((double)baseProjX * 750.0 * 0.25 + camX) / terrain->mFarStepX));
    baseYf               = baseProjY * 750.0f;
    baseYf               = baseYf * 0.25f;
    baseYf               = baseYf + camY;
    const int32 farBaseY =
        static_cast<int32>(floor((double)baseYf / terrain->mFarStepY));

    // Спрятать активные маркеры. CreateMarkers обнуляет mMarkerCount, поэтому после
    // первого ленивого создания цикл выходит сразу и остальные маркеры не прячутся
    if (static_cast<uint32>(mMarkerCount) > 0) {
        uint32 i = 0;
        do {
            if (!mMarkers[i]) {
                CreateMarkers();
            }
            BlockBase* const marker = static_cast<BlockBase*>(mMarkers[i]);
            ++i;
            marker->SetFlag(BlockFlag::Hidden);
        } while (i < static_cast<uint32>(mMarkerCount));
    }
    mMarkerCount = 0;

    for (int32 cx = 0, cellX = farBaseX; cx < terrain->mFarCellsX; ++cx, ++cellX) {
        for (int32 cy = 0, cellY = farBaseY; cy < terrain->mFarCellsY;
             ++cy, ++cellY) {
            if (!TerrainVeg_SampleCell(cellX, cellY, &normal, &cellScale, &cellType)) {
                continue;
            }
            const float stepX = terrain->mFarStepX;
            pos.x             = static_cast<float>((double)cellX * stepX - 750.0 * 0.5);
            pos.y             = static_cast<float>((double)cellY * terrain->mFarStepY - 750.0 * 0.5);
            pos.z             = 0.0f;
            Vector3 off;
            off.x          = normal.x * 2.8f * stepX;
            const float ny = normal.y * 2.8f;
            off.y          = ny * stepX;
            const float nz = normal.z * 2.8f;
            off.z          = nz * stepX;
            pos += off;
            if (!terrain->IsInsideDetailPatch(&pos)) {
                continue;
            }
            const double h = terrain->SampleDetailHeight(pos.x, pos.y);
            pos.z          = static_cast<float>(h);
            if (!(h > 457.0)) {
                continue;
            }
            Vector3 slope;
            terrain->SampleDetailNormal(pos.x, pos.y, &slope);

            TerrainDetailChunkLayer* target;
            float typeScale;
            int32 emitType;
            if (slope.x < 0.2f && slope.y < 0.2f) {
                // Пологая клетка: сдвиг к камере и выбор дерева по высоте и типу
                pos.x = pos.x - projX * 0.15f;
                pos.y = pos.y - projY * 0.15f;
                pos.z = pos.z - projZ * 0.15f;
                if (!(pos.z > gVegAltMin)) {
                    continue;
                }
                if (pos.z > gVegAltUpper) {
                    switch (cellType) {
                        case 0:
                            target    = chunkLayers[4];
                            typeScale = gVegScale[4];
                            emitType  = TerrainDetailChunkLayer::kBillboardTallLeft;
                            break;
                        case 1:
                            target    = chunkLayers[1];
                            typeScale = gVegScale[1];
                            emitType  = TerrainDetailChunkLayer::kBillboardTree23;
                            break;
                        case 2:
                            target    = chunkLayers[2];
                            typeScale = gVegScale[2];
                            emitType  = TerrainDetailChunkLayer::kBillboardTree45;
                            break;
                        case 3:
                            target    = chunkLayers[3];
                            typeScale = gVegScale[3];
                            emitType  = TerrainDetailChunkLayer::kBillboardAa2;
                            break;
                        default:
                            continue; // тип > 3 - без эмита
                    }
                } else if (cellType & 1) {
                    target    = chunkLayers[4];
                    typeScale = gVegScale[4];
                    emitType  = TerrainDetailChunkLayer::kBillboardTallLeft;
                } else {
                    target    = chunkLayers[4];
                    typeScale = gVegScale[5];
                    emitType  = TerrainDetailChunkLayer::kBillboardRight;
                }
            } else {
                // Крутой склон: позиция не сдвигается, всегда tree45
                if (!(pos.z > gVegAltMin)) {
                    continue;
                }
                target    = chunkLayers[2];
                typeScale = gVegScale[2];
                emitType  = TerrainDetailChunkLayer::kBillboardTree45;
            }
            target->EmitInstance(&pos, &dir, typeScale * cellScale, 1.0f, emitType);

            // Маркер крутого склона - после каждого дальнего эмита в радиусе 50 от камеры
            if (fabs((double)camX - pos.x) < 50.0 && fabs((double)camY - pos.y) < 50.0 && mMarkerCount != 10) {
                TerrainSharpMarker* const marker =
                    static_cast<TerrainSharpMarker*>(mMarkers[mMarkerCount]);
                if (marker) {
                    if (!marker->mParentBlock) {
                        BindMarkers();
                    }
                    marker->ClearFlag(BlockFlag::Hidden);
                    marker->mParams.mParam = 50;
                    const float width      = 10.0f;
                    memcpy(&marker->mParams.mValues[0], &width, sizeof(width));
                    Vector3* const points = static_cast<Vector3*>(marker->mShape.mData);
                    points[0].x           = gWorldUp.x * 1.5f + pos.x;
                    points[0].y           = gWorldUp.y * 1.5f + pos.y;
                    points[0].z           = gWorldUp.z * 1.5f + pos.z;
                    points[1].x           = gWorldUp.x * 3.5f + pos.x;
                    points[1].y           = gWorldUp.y * 3.5f + pos.y;
                    points[1].z           = gWorldUp.z * 3.5f + pos.z;
                    ++mMarkerCount;
                }
            }
        }
    }
}
