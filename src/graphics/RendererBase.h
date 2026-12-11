#pragma once
#include "core/common.h"
#include "graphics/LightData.h"
#include "math/Matrix.h"
#include "math/Plane.h"
#include "math/Vector3.h"

class GfxSurface;
class GameModule;
class Material;
class Texture;
class Mask;
struct MeshVertex;

// 0x651718 - абстрактная база рендерера (vtable); отдельно не создаётся, только как база
// Renderer. Порядок виртуальных методов совпадает с таблицей. Данные объявлены здесь,
// невиртуальные методы - в Renderer.
class RendererBase {
public:
    // [2] 0x5ED940 - GameModule::SetupRenderer
    virtual void SetupFromGameModule(GameModule* module);

    // 0x5ACCD0
    RendererBase(GfxSurface* surface);

    // Состояние 3D-рендера. Создаётся в конструкторе SceneElement и пересоздаётся целиком при
    // смене разрешения или окна; переносится только маркер кадра вида.
    // 0x14 - экранные точки DrawLine3D (по одной на вершину клипнутого отрезка); запись 0x2C
    // байт, остаток записи не размечен
    struct ScreenPoint {
        int32 mX;
        int32 mY;
        uint8 gap8[0x2C - 0x8];
    };
    ScreenPoint mScreenPoints[22]; // 0x14

    // --- Ресурсы текущего модуля (заполняет SetupFromGameModule) ---
    int32 mTextureFilesCount {}; // 0x790
    int32 mMaterialsCount {};    // 0x794
    int32 mMasksCount {};        // 0x798
    GfxSurface* mSurface;        // 0x79C (аргумент ctor)
    Material* mMaterials {};     // 0x2044 (стек материалов модуля)
    Texture** mTextureFiles {};  // 0x2048
    Mask** mMasks {};            // 0x204C
    // Минимум проходов цепочки материалов (BlockAnmObj::mRenderPass): пропускаются первые N
    // материалов цепочки
    int32 mMaterialPassSkip {}; // 0x2054
    // --- Статистика кадра ---
    int32 mStatSwFaces {}; // 0x2058 (треугольники SW/per-face пути)
    // Строка "old" профайлера; только зануляется, всегда 0
    int32 mStatSwFacesByKind[8] {}; // 0x205C
    // HW-треугольники по категориям: индекс = (mat.mFlags & MATERIAL_HAS_TEXTURE) +
    // {0: flag 2, 2: flag 1, 4: flag 3 processed, 6: flag 3}
    int32 mStatHwFaces[8] {}; // 0x207C
    int32 mStatHwMeshes {};   // 0x209C (число HW draw-вызовов)
    // [0] - треугольники STRIP-граней одного per-face HW-пути, [1] - другого, [8] - число STRIP
    // draw-вызовов (общий для обоих); остальное только зануляется
    int32 mStatStripFaces[19] {}; // 0x20A0
    // Статистика кадра от mStatSwFaces до конца mStatStripFaces обнуляется одним блоком
    static constexpr size_t kFrameStatsSize = (1 + 8 + 8 + 1 + 19) * sizeof(int32);
    // Статистика коллизий кадра: снимок счётчика в EndRenderPass, печать в
    // DrawProfilerStats
    int32 mColFacesTested {}; // 0x20EC

    // Глобальная fade-альфа 0..255. BlockLodFade::Render ставит на время отрисовки уровня;
    // подготовка материала умножает на альфу материала и при != 0xFF включает смешивание
    uint8 mFadeAlpha {0xFF}; // 0x20F8
    // Индекс глаза для стерео-рендера (0/1, меняет знак сдвига/наклона)
    int32 mStereoEye {};       // 0x210C
    double mStereoEyeShift {}; // 0x2130
    double mStereoTilt {};     // 0x2138
    // Текущий ambient (R-компонента) - кэш SetAmbient для восстановления
    double mAmbientR {0.3}; // 0x2140
    // Туман: нормированные на mNearPlane границы (кэш SetFog для
    // восстановления)
    float mFogEndNorm {1000.0f};   // 0x2158
    float mFogStartNorm {1000.0f}; // 0x215C
    // Индекс цвета тумана в палитре GfxSurface (+8), -1 = выключен
    int32 mFogColorIndex {-1}; // 0x2160
    // Вьюпорт в пикселях (из fixed-point полей >> 20)
    int32 mViewportOutX {};            // 0x2164
    int32 mViewportOutY {};            // 0x2168
    int32 mViewportOutHalfW {};        // 0x216C
    int32 mViewportOutHalfH {};        // 0x2170
    GameModule* mCurrentGameModule {}; // 0x21B0
};
