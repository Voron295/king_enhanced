#pragma once
#include "core/common.h"
#include "graphics/RenderTypes.h"

class Material;

// Операция стадии текстуры
enum : uint32 {
    TEXOP_DISABLE           = 1,
    TEXOP_SELECTARG1        = 2,
    TEXOP_SELECTARG2        = 3,
    TEXOP_MODULATE          = 4,
    TEXOP_MODULATE2X        = 5,
    TEXOP_ADD               = 7,
    TEXOP_SUBTRACT          = 10,
    TEXOP_BLENDTEXTUREALPHA = 13,
    TEXOP_BLENDFACTORALPHA  = 14,
    TEXOP_BLENDCURRENTALPHA = 16,
    TEXOP_BUMPENVMAP        = 22,
};

// Аргумент стадии текстуры
enum : uint32 {
    TEXARG_DIFFUSE = 0,
    TEXARG_CURRENT = 1,
    TEXARG_TEXTURE = 2,
    TEXARG_TFACTOR = 3,
};

// Источник цвета материала
enum : uint32 {
    MATSRC_MATERIAL = 0,
    MATSRC_COLOR1   = 1,
};

struct RenderColor {
    float mR;
    float mG;
    float mB;
    float mA;
};

struct RenderMaterial {
    RenderColor mDiffuse;
    RenderColor mAmbient;
    RenderColor mSpecular;
    RenderColor mEmissive;
    float mPower;
};

namespace scene3d {

constexpr uint32 kMaxStages = 8;

enum class StageKind : uint8 {
    // Текстура, операции, адрес и фильтры стадии
    Texture,
    // Только операции выключены: стадия после последней
    Disabled,
    // Операции выключены и текстура снята
    DisabledNoTexture,
    // Не трогается: слой цепочки без текстуры (он же выключает стадию 0)
    Kept,
};

struct StageDesc {
    StageKind mKind {StageKind::Disabled};
    // Материал цепочки, давший стадию; nullptr - выключенная
    const Material* mSource {};
    RenderSurface* mTexture {};
    uint8 mTexCoord {};
    uint8 mColorOp {TEXOP_DISABLE};
    uint8 mColorArg1 {TEXARG_TEXTURE};
    uint8 mColorArg2 {TEXARG_CURRENT};
    uint8 mAlphaOp {TEXOP_DISABLE};
    uint8 mAlphaArg1 {TEXARG_TEXTURE};
    uint8 mAlphaArg2 {TEXARG_CURRENT};
    // Адрес clamp по u и v, иначе повтор
    bool mClampU {};
    bool mClampV {};
    bool mLinear {};
    bool mMipLinear {};
    // Матрица смещения координат следующей стадии (BUMPENVMAP): 00, 01, 10, 11
    float mBump[4] {};
    // Вместо текстуры материала - копия сцены под стеклом кабины по точке экрана
    bool mBackdrop {};
};

enum class DepthMode : uint8 {
    TestWrite,
    TestNoWrite,
    Off,
};

enum class FogMode : uint8 {
    On,
    Off,
};

// Анимация координат текстур по наборам UV для вершинной стадии статического
// меша: на набор действует последний анимирующий слой цепочки с этим набором
struct UvAnimation {
    enum : int32 {
        kMove     = 0x1,
        kRotation = 0x2,
        kEnv      = 0x4,
        kWave     = 0x8,
        // Вариант граней: поворот, иначе сдвиг, иначе развёртка; без волны
        kFace     = 0x10,
        kEnvShift = 8, // тип развёртки Material::kEnv*
    };
    int32 mMode[4] {};
    // Скорости сдвига u и v, скорость поворота
    float mMove[4][4] {};
    // Точка поворота u и v, масштабы планарной развёртки
    float mParams[4][4] {};
    bool mEnv {};
};

// Полное состояние отрисовки материала: стадии текстур, смешивание, глубина,
// туман, освещение и цвета
struct MaterialDesc {
    StageDesc mStages[kMaxStages];
    uint32 mStageCount {};
    bool mBlend {};
    // Слои текстур с альфой (4444, 8888) требуют смешивания (часть mBlend)
    bool mBlendNeeded {};
    // Смешивание включил только слой с альфой, которая не доходит до
    // результата (отражение на дороге): итог непрозрачен
    bool mBlendLayerOnly {};
    DepthMode mDepth {DepthMode::Off};
    FogMode mFog {FogMode::Off};
    // Освещение нормалями: цвета материала; иначе цвет вершины
    bool mLit {};
    RenderMaterial mMaterial {};
    // Фактор текстуры ставят только отражающие слои
    bool mHasTextureFactor {};
    uint32 mTextureFactor {};
    // Светящийся эффект (ореолы, свечения, блики, искры): в отложенном освещении
    // прибавляется к свету сцены, а не смешивается с ним
    bool mEmissive {};
    // Слой отражения по фактору с плоской развёрткой окружения (мокрая дорога): при
    // отражениях окружения в G-буфер идёт мокрым, тексель стадии mEnvStage - ноль
    bool mEnvReflect {};
    // Слой окружения воды за bump-стадией (море, реки, озёра): при отражениях
    // окружения тексель стадии mEnvStage - куб по нормали воды
    bool mWaterReflect {};
    uint8 mEnvStage {};
    // Салон кабины: в отложенном освещении источники светят на него без нормалей и блика
    bool mInterior {};
};

// Прозрачность отрисовки умножается на alpha: альфа текстуры стадии 0 берётся
// вместе с альфой диффуза, смешивание включено
void ScaleAlpha(MaterialDesc& desc, float alpha);

} // namespace scene3d
