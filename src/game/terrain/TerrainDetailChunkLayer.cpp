#include "TerrainDetailChunkLayer.h"

#include "core/KingRand.h"
#include "core/Log.h"
#include "game/core/TheGame.h"
#include "game/terrain/TerrainVegTables.h"
#include "game/weather/WeatherGlobals.h"
#include "game/world/GameModule.h"
#include "graphics/Material.h"
#include "graphics/Renderer.h"
#include "graphics/frame/ReflectionSettings.h"
#include "graphics/rhi/FrameCounters.h"
#include "math/Vector3.h"

#include <math.h>

// 0x616C30 - rand-таблицы раскладки растительности. Генератор - rand MSVC в своём
// состоянии от seed: таблицы детерминированы и не сдвигают ни поток логики, ни
// VisualRand. 10 rand на принятую клетку, 6 на отклонённую попытку;
// altScale = 1.5 / 65536, altOff = 0.25
static void InitRandomTables(int32 seed) {
    uint32 state = static_cast<uint32>(seed);

    const double kInv = 1.0 / 32768.0;

    float* vec         = gVegNormals; // 256 единичных векторов
    int32* const alive = gVegAlive;
    int32* const types = gVegTypes;
    float* const scale = gVegCellScale;

    // Фаза 1: 256 клеток
    for (int32 k = 0; k < 256; ++k) {
        // Rejection sampling единичного вектора в шаре, 6 rand на попытку
        double nx, ny, nz, sumSq;
        do {
            const double r1 = MsvcRandNext(state) * kInv;
            const double r2 = MsvcRandNext(state) * kInv;
            const double r3 = MsvcRandNext(state) * kInv;
            const double r4 = MsvcRandNext(state) * kInv;
            const double r5 = MsvcRandNext(state) * kInv;
            nx              = r4 - r5;
            ny              = r2 - r3;
            nz              = MsvcRandNext(state) * kInv - r1;
            sumSq           = nz * nz + nx * nx + ny * ny; // порядок суммы значим
        } while (sumSq > 1.0);
        const double len = sqrt(sumSq);
        vec[0]           = static_cast<float>(nx / len);
        vec[1]           = static_cast<float>(ny / len);
        vec[2]           = static_cast<float>(nz / len);

        alive[k] = (MsvcRandNext(state) * kInv > 0.0) ? 1 : 0;

        if (MsvcRandNext(state) * kInv <= 0.5) {
            types[k] = (MsvcRandNext(state) * kInv <= 0.5) ? 3 : 2;
        } else {
            types[k] = (MsvcRandNext(state) * kInv <= 0.5) ? 1 : 0;
        }

        scale[k] = static_cast<float>(MsvcRandNext(state) * (1.5 / 65536.0) + 0.25);

        vec += 3;
    }

    // Фаза 2: перестановка индексов
    int32* const shuffle = gVegShuffle;
    for (int32 i = 0; i < 256; ++i) {
        shuffle[i] = i;
    }
    // Перестановка стартует с элемента 256 (первый своп задевает дубль) и идёт
    // с шагом в два элемента, 128 итераций
    for (int32* p = shuffle + 256; p > shuffle; p -= 2) {
        const int32 saved = *p;
        const int32 r     = MsvcRandNext(state) & 0xFF; // rand % 256
        *p                = shuffle[r];
        shuffle[r]        = saved;
    }

    // Фаза 3: дубль первых 258 записей в хвост
    // Сэмплеры индексируют таблицы до 513
    for (int32 i = 0; i < kVegTableDup; ++i) {
        gVegShuffle[256 + i]           = gVegShuffle[i];
        gVegNormals[3 * (256 + i)]     = gVegNormals[3 * i];
        gVegNormals[3 * (256 + i) + 1] = gVegNormals[3 * i + 1];
        gVegNormals[3 * (256 + i) + 2] = gVegNormals[3 * i + 2];
        gVegAlive[256 + i]             = gVegAlive[i];
        gVegTypes[256 + i]             = gVegTypes[i];
        gVegCellScale[256 + i]         = gVegCellScale[i];
    }
}

// 0x616FF0
TerrainDetailChunkLayer::TerrainDetailChunkLayer(TheGame* game, int32 count, const char* materialName, const char* moduleName) {
    mTheGame      = game;
    mMaterialName = materialName;
    mModuleName   = moduleName;
    mMaterial     = nullptr;
    mVerts.reserve(static_cast<size_t>(count) * 6);
    InitRandomTables(0x86E);
}

// 0x6197E0. Пустой слой не рисуется и не резолвит материал. Модуль ищется через
// gTheGamePtr. Отсутствие материала не фатально: отчёт один раз, слой не рисуется
void TerrainDetailChunkLayer::Render(Renderer* renderer) {
    // Растительность теней не отбрасывает; в отражении она мелочь
    const RenderPass pass = renderer->GetView().mPass;
    if (mVerts.empty() || pass == RenderPass::Shadow || (pass == RenderPass::EnvFace && !gReflectionSettings.Active().probeGrass)) {
        return;
    }
    if (!mMaterial) {
        GameModule* const module = gTheGamePtr->FindGameModule(mModuleName);
        mMaterial                = GetMaterialByName(mMaterialName, module);
        if (!mMaterial && !mMissingReported) {
            mMissingReported = true;
            KingReportError(kTerrainAssertCode, kTerrainAssertFmt, kTerrainAssertFile, 745, kTerrainAssertDate);
        }
    }
    scene3d::MaterialDesc material;
    if (!mMaterial || !renderer->DescribeMaterial(mMaterial, 0, &material)) {
        return;
    }
    scene3d::DynamicDraw draw;
    draw.mVertices    = mVerts.data();
    draw.mVertexCount = static_cast<uint32>(mVerts.size());
    draw.mSource      = &mFrameVertices;
    rhi::CountEffectDraw(rhi::kEffectVegetation, renderer->GetScene().IsFrameCurrent(mFrameVertices) ? 0 : draw.mVertexCount);
    renderer->GetScene().DrawDynamic(material, draw);
}

// 0x619770. Копии *pos и *dir защищают от их мутации в цикле раскладчика
void TerrainDetailChunkLayer::EmitInstance(const Vector3* pos, const Vector3* dir, float scale, float k, int32 type) {
    const Vector3 posCopy = *pos;
    const Vector3 dirCopy = *dir;
    BuildBillboard(&posCopy, &dirCopy, scale, k, type);
}

// 0x6170A0
void TerrainDetailChunkLayer::PushVertex(const Vector3& pos, uint32 color, float u, float v) {
    mVerts.push_back(TerrainDetailVertex {pos.x, pos.y, pos.z, color, u, v});
}

// 0x617110. Цвет - серый от яркости дня с альфой k, бит зеркалирования v7 от
// позиции, up = (0, 0, 1). Каждая промежуточная точка усекается во float
// покомпонентно, сворачивать выражения нельзя. type > 8 - ассерт
void TerrainDetailChunkLayer::BuildBillboard(const Vector3* posP, const Vector3* dirP, float scale, float k, int32 type) {
    const Vector3& pos = *posP;
    const Vector3& dir = *dirP;
    const Vector3 up {0.0f, 0.0f, 1.0f};

    // ARGB: альфа = k * 255, RGB - три вызова яркости дня (серый), усечение к нулю
    const double d1    = GetDaylightBrightness();
    const double d2    = GetDaylightBrightness();
    const double d3    = GetDaylightBrightness();
    const uint32 alpha = static_cast<uint32>(static_cast<int32>(k * 255.0));
    const uint32 cR    = static_cast<uint32>(static_cast<int32>(d1 * 255.0));
    const uint32 cG    = static_cast<uint32>(static_cast<int32>(d2 * 255.0));
    const uint32 cB    = static_cast<uint32>(static_cast<int32>(d3 * 255.0));
    const uint32 color = (alpha << 24) | (cR << 16) | (cG << 8) | cB;

    // Бит зеркалирования от позиции (не dir): сумма y + x в double
    const int32 v7 =
        (static_cast<uint32>(static_cast<int32>((double)pos.y + pos.x)) >> 3) & 1;

    switch (type) {
        case kBillboardBlade:
        case kBillboardBladeFlip: {
            // Травинка: 1 треугольник; типы 0 и 1 отличаются только UV нижнего угла P0.
            // Низ опущен под pos на 0.25 * up
            const Vector3 P0 = pos - up * 0.25f;
            const Vector3 P1 = pos + (up - dir) * scale;
            const Vector3 P2 = pos + (up + dir) * scale;
            const float p0uv = (type == kBillboardBladeFlip) ? 1.0f : 0.0f; // тип 0 -> (0, 0), тип 1 -> (1, 1)
            PushVertex(P0, color, p0uv, p0uv);
            if (v7) {
                PushVertex(P1, color, 1.0f, 0.0f);
                PushVertex(P2, color, 0.0f, 1.0f);
            } else {
                PushVertex(P1, color, 0.0f, 1.0f);
                PushVertex(P2, color, 1.0f, 0.0f);
            }
            break;
        }
        case kBillboardTree23:
        case kBillboardTree45:
        case kBillboardAa2:
            // Обычный квад (top = up), U-атлас [0..1]
            EmitBillboardQuad(pos, dir, scale, color, v7, up, 0.0f, 1.0f);
            break;
        case kBillboardTallLeft:
            // Высокий квад: верх на 2 * up, U-атлас [0..0.5]
            EmitBillboardQuad(pos, dir, scale, color, v7, up + up, 0.0f, 0.5f);
            break;
        case kBillboardRight:
            // Квад top = up, U-атлас [0.5..1] (правая половина)
            EmitBillboardQuad(pos, dir, scale, color, v7, up, 0.5f, 1.0f);
            break;
        case kBillboardTallRightSub:
            // Высокий квад 2 * up, U-суб-ректангл [0.5..0.95]
            EmitBillboardQuad(pos, dir, scale, color, v7, up * 2.0f, 0.5f, 0.94999999f);
            break;
        case kBillboardTallLeftSub:
            // Высокий квад 2 * up, U-суб-ректангл [0..0.45]
            EmitBillboardQuad(pos, dir, scale, color, v7, up * 2.0f, 0.0f, 0.44999999f);
            break;
        default:
            // Неизвестный тип (> 8) - фатальный ассерт terrain.cpp:721; раскладчик
            // такие не эмитит
            KingReportError(static_cast<int32>(0x88762712), kTerrainAssertFmt, kTerrainAssertFile, 721, kTerrainAssertDate);
            break;
    }
}

// Квад билборда (типы 2-8): 4 угла A = pos - s * dir, B = pos + s * (top - dir),
// C = pos + s * (top + dir), D = pos + s * dir; эмиссия A, B, C, A, C, D; V = (1, 0, 0, 1);
// U: v7 -> A/B = uLo, C/D = uHi, иначе зеркально. Каждый угол считается пошаговыми
// операциями Vector3 с усечением во float на шаге
void TerrainDetailChunkLayer::EmitBillboardQuad(const Vector3& pos, const Vector3& dir, float scale, uint32 color, int32 v7, const Vector3& top, float uLo, float uHi) {
    const Vector3 A = pos - dir * scale;
    const Vector3 B = pos + (top - dir) * scale;
    const Vector3 C = pos + (top + dir) * scale;
    const Vector3 D = pos + dir * scale;
    const float uAB = v7 ? uLo : uHi;
    const float uCD = v7 ? uHi : uLo;
    PushVertex(A, color, uAB, 1.0f);
    PushVertex(B, color, uAB, 0.0f);
    PushVertex(C, color, uCD, 0.0f);
    PushVertex(A, color, uAB, 1.0f);
    PushVertex(C, color, uCD, 0.0f);
    PushVertex(D, color, uCD, 1.0f);
}
