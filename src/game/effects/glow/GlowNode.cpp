#include "game/effects/glow/GlowNode.h"

#include "core/Log.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockGenerator.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/effects/AEffects.h"
#include "game/effects/glow/TaskTwinsCollector.h"
#include "game/world/EnvProbeLights.h"
#include "game/world/GameModule.h"
#include "graphics/EffectMaterialOverride.h"
#include "graphics/GlowOutline.h"
#include "graphics/Material.h"
#include "graphics/Renderer.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"
#include "ui/menu/MenuControls.h"

#include <cmath>
#include <cstdio>

// 0x696268 - пул из 100 узлов
GlowNode* gBlockGlowPool = nullptr;

// 0x69626C - курсор пула; обнуляет его начало отрисовки главного вида, поэтому за 100 он
// не уходит
int32 gGlowPoolCursor = 0;

namespace {

// Таблица фаз UV-вращения короны: 5pi/4, 7pi/4, pi/4, 3pi/4 и дважды sqrt(2)/2
const float gGlowUvPhase0    = 3.92699051f;  // 5pi/4
const float gGlowUvPhase1    = 5.497787f;    // 7pi/4
const float gGlowUvPhase2    = 0.785398126f; // pi/4
const float gGlowUvPhase3    = 2.3561945f;   // 3pi/4
const float gGlowUvRadiusCos = 0.707106769f;
const float gGlowUvRadiusSin = 0.707106769f;

// Сдвиг края блика у mKind == 1
const float kFlareEdge = 0.031f;

const int32 kGlowPoolCapacity = 100;

// Кламп в [0,1]. При mFarDistSq == mNearDistSq деление даёт NaN, и он уходит в 0.0
double ClampUnit(double v) {
    if (v > 1.0) {
        return 1.0;
    }
    if (!(v >= 0.0)) {
        return 0.0;
    }
    return v;
}

} // namespace

// 0x4C5190
GlowNode::GlowNode()
    : BlockGlow("GlowNode") {
    // Render доходит и до узла, который наполнитель ещё не заполнял: поля начинают с нуля
    mKind       = 0;
    mPhaseBase  = 0.0f;
    mPhaseMul   = 0.0f;
    mFarDistSq  = 0.0f;
    mNearDistSq = 0.0f;
    mSizeFar    = 0.0f;
    mSizeNear   = 0.0f;
    mPullNear   = 0.0f;
    mPullFar    = 0.0f;
    mBasePos    = {};
}

// 0x4C51C0 - разворачивает квад к камере своего вида, интерполирует размер по дистанции,
// подтягивает точку к камере и рисует. Узел не меняется, поэтому заполненный главным видом
// узел видят и зеркала того же кадра
int GlowNode::Render(int renderFlags, Renderer* renderer) {
    const EffectViewCamera view = GetEffectViewCamera(renderer);

    // Курс камеры - double, в расчёт идёт усечённым до float
    const Vector3 cam  = view.mPos;
    const float camYaw = static_cast<float>(view.mYaw);

    // Направление камеры: мировой front, повёрнутый на курс
    const Matrix rot     = Matrix::RotationZ(camYaw);
    const Vector3 camDir = rot.TransformPoint(gWorldFront);

    // Синус угла между направлением на узел и направлением камеры
    const Vector3 delta = cam - mBasePos;
    const Vector3 n     = delta.Normalized();
    const double cosA   = n.Dot(camDir);
    float sinA          = static_cast<float>(std::sqrt(1.0 - cosA * cosA));
    if (delta.y * camDir.x - camDir.y * delta.x > 0.0f) {
        sinA = -sinA;
    }

    const float dist2 = static_cast<float>(delta.LengthSq());

    const double t = ClampUnit((dist2 - mNearDistSq) / (mFarDistSq - mNearDistSq));

    // Углы квада и UV. Порядок в массивах - как у BlockGlowElement:
    // [0] левый-нижний, [1] правый-нижний, [2] правый-верхний, [3] левый-верхний.
    // При mKind >= 2 расчёт пропускается и квад остаётся вырожденным
    float px[4] {};
    float py[4] {};
    float u[4] {};
    float v[4] {};

    const double phase = view.mYaw * mPhaseMul + mPhaseBase;

    if (mKind == 0) {
        // Корона: осевой квад, вращаются UV
        const float size    = static_cast<float>((mSizeFar - mSizeNear) * t + mSizeNear);
        const float negHalf = size * -0.5f;
        const float posHalf = size * 0.5f;

        py[0] = negHalf;
        py[1] = negHalf;
        py[2] = posHalf;
        py[3] = posHalf;
        px[0] = negHalf;
        px[1] = posHalf;
        px[2] = posHalf;
        px[3] = negHalf;

        const double p0 = gGlowUvPhase0 + phase;
        u[0]            = static_cast<float>(std::cos(p0) * gGlowUvRadiusCos + 0.5f);
        v[0]            = static_cast<float>(std::sin(p0) * gGlowUvRadiusSin + 0.5f);
        const double p1 = gGlowUvPhase1 + phase;
        u[1]            = static_cast<float>(std::cos(p1) * gGlowUvRadiusCos + 0.5f);
        v[1]            = static_cast<float>(std::sin(p1) * gGlowUvRadiusSin + 0.5f);
        const double p2 = gGlowUvPhase2 + phase;
        u[2]            = static_cast<float>(std::cos(p2) * gGlowUvRadiusCos + 0.5f);
        v[2]            = static_cast<float>(std::sin(p2) * gGlowUvRadiusSin + 0.5f);
        const double p3 = phase + gGlowUvPhase3;
        u[3]            = static_cast<float>(std::cos(p3) * gGlowUvRadiusCos + 0.5f);
        v[3]            = static_cast<float>(std::sin(p3) * gGlowUvRadiusSin + 0.5f);
    } else if (mKind == 1) {
        // Блик: UV фиксированы, а квад скошен по синусу угла обзора
        u[0] = 0.45f;
        u[1] = 0.55f;
        u[2] = 0.55f;
        u[3] = 0.45f;
        v[0] = 1.0f;
        v[1] = 1.0f;
        v[2] = 0.0f;
        v[3] = 0.0f;

        const float size    = static_cast<float>((mSizeFar - mSizeNear) * t + mSizeNear);
        const float negHalf = size * -0.5f;
        const float posHalf = size * 0.5f;

        py[0] = negHalf;
        py[1] = negHalf;
        py[2] = posHalf;
        py[3] = posHalf;

        // Формулы [1] и [0] различаются порядком операций и в IEEE дают разные результаты
        px[1] = (sinA + kFlareEdge) * posHalf;
        px[0] = posHalf * sinA - posHalf * kFlareEdge;
        px[3] = -px[1];
        px[2] = -px[0];
    }
    // Точка кадра: опорная точка, подтянутая к камере вдоль луча взгляда
    const float pull  = static_cast<float>((mPullFar - mPullNear) * t + mPullNear);
    const Vector3 pos = mBasePos + (cam - mBasePos).Normalized() * pull;

    BoundSphere sphere {};
    sphere.center = pos;
    BlockGlowElement::ComputeOutlineSphere(px, py, 4, sphere);
    if (!renderer->IsPointVisible(&sphere)) {
        return 0;
    }
    if (!BlockBase::Render(renderFlags, renderer)) {
        return 0;
    }

    // Затухание в тумане: 1 у ближней границы, 0 за дальней
    const double fog = ClampUnit((std::sqrt(static_cast<double>(dist2)) - renderer->GetView().mFogStartNorm * 0.5f) / (renderer->GetView().mFogEndNorm - renderer->GetView().mFogStartNorm * 0.5f));

    const BlockGlowElement& elem = mElements[0];
    GlowOutline outline;
    outline.mPointsX    = px;
    outline.mPointsY    = py;
    outline.mRingU      = u;
    outline.mRingV      = v;
    outline.mPointCount = 4;
    outline.mFlags      = elem.mFlags;
    outline.mMaterial   = elem.mMaterialOverride;

    EffectMaterialOverride effect;
    effect.mSetFlags = MATERIAL_IS_TRANSPARENT;
    effect.SetTransparency(static_cast<float>(fog));
    renderer->RenderGlowOutline(outline, pos, rhi::kEffectDynamicGlow, &effect);
    return 1;
}

// --- Пул ---

// 0x4C4F60
void GlowNode::PoolCreate(TheGame* game) {
    gAEffectsGame = game;

    if (!gBlockGlowPool) {
        gBlockGlowPool = new GlowNode[kGlowPoolCapacity];
    }

    BlockContainer* sortNode = BlockContainer::FindBlockByName<BlockContainer>(
        game->mForegroundObject, "__ThatSortNode");

    for (int32 i = 0; i < kGlowPoolCapacity; ++i) {
        GlowNode* node = &gBlockGlowPool[i];
        node->mKind    = 0;

        // Квад-билборд узла - массив из одного элемента: ~BlockGlow освобождает его через delete[]
        BlockGlowElement* quad = new BlockGlowElement[1];
        quad->mFlags           = BlockGlowElement::kGlowHasRing;
        quad->mPointCount      = 4;

        quad->mRingU    = new float[4];
        quad->mRingU[0] = 0.0f;
        quad->mRingU[1] = 1.0f;
        quad->mRingU[2] = 1.0f;
        quad->mRingU[3] = 0.0f;

        quad->mRingV    = new float[4];
        quad->mRingV[0] = 1.0f;
        quad->mRingV[1] = 1.0f;
        quad->mRingV[2] = 0.0f;
        quad->mRingV[3] = 0.0f;

        quad->mPointsX    = new float[4];
        quad->mPointsX[0] = -5.5f;
        quad->mPointsX[1] = 5.5f;
        quad->mPointsX[2] = 5.5f;
        quad->mPointsX[3] = -5.5f;

        quad->mPointOffsets = nullptr;

        quad->mPointsY    = new float[4];
        quad->mPointsY[0] = -5.5f;
        quad->mPointsY[1] = -5.5f;
        quad->mPointsY[2] = 5.5f;
        quad->mPointsY[3] = 5.5f;

        quad->mFlags |= BlockGlowElement::kGlowFullFacing;
        quad->mMaterialOverride = nullptr;

        node->SetElements(quad, 1);
        node->UpdateBoundingSphere();
        sortNode->AddBlock(0, node);
        node->SetFlag(BlockFlag::Hidden);

        // Материал элемента и бит Hidden проставляются повторно
        node->mElements[0].mMaterialOverride = nullptr;
        node->SetFlag(BlockFlag::Hidden);
    }
}

// 0x4C5850
void GlowNode::PoolHideAll() {
    if (!gBlockGlowPool) {
        return;
    }
    for (int32 i = 0; i < kGlowPoolCapacity; ++i) {
        gBlockGlowPool[i].SetFlag(BlockFlag::Hidden);
    }
}

// 0x4C5880
void GlowNode::PoolDestroy() {
    if (!gBlockGlowPool) {
        return;
    }
    // Сперва отцепить каждый узел от "__ThatSortNode", потом снести весь массив
    for (int32 i = 0; i < kGlowPoolCapacity; ++i) {
        gBlockGlowPool[i].Remove();
    }
    delete[] gBlockGlowPool;
    gBlockGlowPool = nullptr;
}

// --- Наполнители пула ---

namespace {

// Отказ при исчерпании пула; у каждого наполнителя свой буфер сообщения
void ReportGlowPoolOverflow(char* buf) {
    const TheGame* game = gTheGamePtr;
    if (!game) {
        return;
    }
    const GameModule* module = game->mGameModules;
    if (!module) {
        return;
    }
    if (!module->mModuleName) {
        return;
    }
    // Позиция вьювера - три double
    sprintf(buf, "Invalid number of static glow in module %s, viewer (%f,%f,%f)", module->mModuleName, game->mViewPos.x, game->mViewPos.y, game->mViewPos.z);
    WriteDebugWarning(buf, 0);
}

} // namespace

// 0x4C58D0
int32 GlowNode::PoolAdd(int32 kind, const Vector3* pos, float phaseBase, float nearDist, float farDist, float sizeNear, float sizeFar, Material* material, float phaseMul) {
    // Курсор обнуляется каждый кадр, поэтому проверки на равенство достаточно
    if (gGlowPoolCursor == kGlowPoolCapacity) {
        static char buf[256];
        ReportGlowPoolOverflow(buf);
        return 0;
    }

    GlowNode* node = &gBlockGlowPool[gGlowPoolCursor];

    node->mPullFar  = 0.0f;
    node->mPullNear = 0.0f;
    node->mKind     = kind;

    // Точка пишется в три поля: mPos - центр сферы (радиус от PoolCreate),
    // mPosition - глубина сортировки ThatSortNode
    node->mPos.center = *pos;
    node->mPosition   = *pos;
    node->mBasePos    = *pos;

    node->mPhaseBase  = phaseBase;
    node->mFarDistSq  = farDist * farDist;
    node->mSizeFar    = sizeFar;
    node->mSizeNear   = sizeNear;
    node->mNearDistSq = nearDist * nearDist;

    // Ни nearDist <= farDist, ни material != nullptr не проверяются;
    // Render разыменовывает mMaterialOverride без проверки
    node->mElements->mMaterialOverride = material;
    node->mPhaseMul                    = phaseMul;

    node->ClearFlag(BlockFlag::Hidden);
    ++gGlowPoolCursor;
    return 1;
}

// 0x4C5AB0
int32 GlowNode::PoolAddEx(int32 kind, const Vector3* pos, float phaseBase, float nearDist, float farDist, float sizeNear, float sizeFar, Material* material, float pullNear, float pullFar, float phaseMul) {
    if (gGlowPoolCursor == kGlowPoolCapacity) {
        static char buf[256];
        ReportGlowPoolOverflow(buf);
        return 0;
    }

    GlowNode* node = &gBlockGlowPool[gGlowPoolCursor];

    // Отличие от PoolAdd: подтяг из аргументов, а не нули
    node->mPullFar  = pullFar;
    node->mPullNear = pullNear;
    node->mKind     = kind;

    node->mPos.center = *pos;
    node->mPosition   = *pos;
    node->mBasePos    = *pos;

    node->mPhaseBase  = phaseBase;
    node->mFarDistSq  = farDist * farDist;
    node->mSizeFar    = sizeFar;
    node->mSizeNear   = sizeNear;
    node->mNearDistSq = nearDist * nearDist;

    node->mElements->mMaterialOverride = material;
    node->mPhaseMul                    = phaseMul;

    node->ClearFlag(BlockFlag::Hidden);
    ++gGlowPoolCursor;
    return 1;
}

// --- "$$DynamicGlow" ---

namespace {

// Код ассерта во всех десяти ветках один, различаются только номера строк
const int32 kGlowAssertCode    = 0x88762715;
const char* const kGlowSrcFile = "C:\\Nek\\VRAPPLVS\\TRUCK\\aeffects.cpp";
const char* const kGlowSrcDate = "Dec  4 2007";

// Биты, которые свечение безусловно ставит своему материалу
const int32 kGlowMaterialFlags = MATERIAL_NOF | MATERIAL_NOTILE | MATERIAL_NOZWRITE;

// Шаг шлейфа: смещение вдоль луча "глаз -> источник", добавка к фазе и масштаб кручения.
// Порядок строк значим: каждый вызов занимает следующий узел пула.
// Литералы дают точные биты: сокращение цифр (0.5233333f) сдвинуло бы младший бит фазы
struct GlowTrailStep {
    float mAlong;         // множитель вдоль луча; знак задаёт сторону
    float mPhaseAdd;      // добавка к mPhaseBase
    float mPhaseMulScale; // множитель для mPhaseMul
};

const GlowTrailStep kGlowTrail[6] = {
    {0.5f, 0.78500003f, -1.0f},
    {1.5f, 1.5700001f, 0.5f},
    {2.0f, 0.39250001f, 0.25f},
    {-0.5f, 1.0466667f, -0.5f},
    {-1.5f, 0.52333337f, -1.5f},
    {-2.0f, 0.44857144f, -1.25f},
};

// Запись параметров, приведённая к общему виду. У формы B фазы в файле нет (ядро идёт
// с фазой 0 и множителем 1), у не-Ex типов нет подтяга - читать его нельзя, там конец mValues
struct GlowConfig {
    float mNearDist {};
    float mFarDist {};
    float mSizeNear {};
    float mSizeFar {};
    float mPhaseMul {};
    float mPhaseBase {};
    Material* mMaterial {};
    bool mUsePull {};
    float mPullNear {};
    float mPullFar {};
};

// Материал ищется по имени один раз и запоминается в генераторе
Material* ResolveGlowMaterial(BlockGenerator* block, const char* materialName, int32 srcLine) {
    if (!block->mCachedMaterial) {
        block->mCachedMaterial = GetMaterialByName(materialName, block->mModule);
        if (!block->mCachedMaterial) {
            KingReportError(kGlowAssertCode, " File = %s, Line = #%ld, Date = %s ", kGlowSrcFile, srcLine, kGlowSrcDate);
        }
        // Ненайденный материал разыменовывается сразу после сообщения об ошибке
        block->mCachedMaterial->mFlags |= kGlowMaterialFlags;
    }
    return block->mCachedMaterial;
}

GlowConfig ReadGlowConfigA(BlockGenerator* block, int32 srcLine, bool usePull) {
    DynamicGlowParamsA* p = reinterpret_cast<DynamicGlowParamsA*>(block->mParams.mValues);

    GlowConfig c;
    c.mNearDist  = p->mNearDist;
    c.mFarDist   = p->mFarDist;
    c.mSizeNear  = p->mSizeNear;
    c.mSizeFar   = p->mSizeFar;
    c.mPhaseMul  = p->mPhaseMul;
    c.mPhaseBase = p->mPhaseBase;
    c.mUsePull   = usePull;
    if (usePull) {
        c.mPullNear = p->mPullNear;
        c.mPullFar  = p->mPullFar;
    }
    c.mMaterial = ResolveGlowMaterial(block, p->mMaterialName, srcLine);
    return c;
}

GlowConfig ReadGlowConfigB(BlockGenerator* block, int32 srcLine, bool usePull) {
    DynamicGlowParamsB* p = reinterpret_cast<DynamicGlowParamsB*>(block->mParams.mValues);

    GlowConfig c;
    c.mNearDist = p->mNearDist;
    c.mFarDist  = p->mFarDist;
    c.mSizeNear = p->mSizeNear;
    c.mSizeFar  = p->mSizeFar;
    c.mUsePull  = usePull;
    if (usePull) {
        c.mPullNear = p->mPullNear;
        c.mPullFar  = p->mPullFar;
    }
    c.mMaterial = ResolveGlowMaterial(block, p->mMaterialName, srcLine);
    return c;
}

// Единая точка эмиссии: Add и AddEx отличаются ровно наличием подтяга
int32 EmitGlow(const GlowConfig& c, int32 kind, const Vector3& pos, float phaseBase, float sizeNear, float sizeFar, float phaseMul) {
    if (c.mUsePull) {
        return GlowNode::PoolAddEx(kind, &pos, phaseBase, c.mNearDist, c.mFarDist, sizeNear, sizeFar, c.mMaterial, c.mPullNear, c.mPullFar, phaseMul);
    }
    return GlowNode::PoolAdd(kind, &pos, phaseBase, c.mNearDist, c.mFarDist, sizeNear, sizeFar, c.mMaterial, phaseMul);
}

// Базовый блик в самой точке источника
int32 EmitGlowBase(const GlowConfig& c, const Vector3& pos) {
    return EmitGlow(c, 0, pos, c.mPhaseBase, c.mSizeNear, c.mSizeFar, c.mPhaseMul);
}

// Ядро: kind 1, фаза 0, множитель 1. У форм с базовым бликом размеры удвоены,
// у одиночного ядра формы B берутся как есть
int32 EmitGlowCore(const GlowConfig& c, const Vector3& pos, float sizeNear, float sizeFar) {
    return EmitGlow(c, 1, pos, 0.0f, sizeNear, sizeFar, 1.0f);
}

// Шлейф из шести бликов, растянутый вдоль луча взгляда
int32 EmitGlowTrail(const GlowConfig& c, const Vector3& pos, const Vector3& dir) {
    int32 acc = 0;
    for (int32 i = 0; i < 6; ++i) {
        const GlowTrailStep& s = kGlowTrail[i];
        const Vector3 p        = pos + dir * s.mAlong;
        acc |= EmitGlow(c, 0, p, c.mPhaseBase + s.mPhaseAdd, c.mSizeNear, c.mSizeFar, c.mPhaseMul * s.mPhaseMulScale);
    }
    return acc;
}

// Локальная точка блока -> мир вершиной стека мировых матриц рендерера
Vector3 GlowWorldPos(const BlockGenerator* block, const Renderer* renderer) {
    return renderer->GetWorldMatrix().TransformPoint(block->mPos.center);
}

// Единичное направление "глаз -> источник"
Vector3 GlowEyeDir(const Vector3& pos) {
    return (pos - gAEffectsGame->mViewPos.ToVector3()).Normalized();
}

// Отказ "у типа неверное число параметров"; длинная форма строки - когда доступно имя модуля
int ReportGlowParamError(int32 type) {
    char msg[256];
    const GameModule* module = gTheGamePtr ? gTheGamePtr->mGameModules : nullptr;
    if (module && module->mModuleName) {
        sprintf(msg, "Glow type %d param2 error (module %s)", type, module->mModuleName);
    } else {
        sprintf(msg, "Glow type %d param2 error", type);
    }
    KingLogPrintf(kKingLogWarning, msg);
    return 0;
}

int ReportUnknownGlowType(int32 type) {
    char msg[256];
    const GameModule* module = gTheGamePtr ? gTheGamePtr->mGameModules : nullptr;
    if (module && module->mModuleName) {
        sprintf(msg, "Unknown glow type %d in module (%s)", type, module->mModuleName);
    } else {
        sprintf(msg, "Unknown glow type %d", type);
    }
    KingLogPrintf(kKingLogWarning, msg);
    return 0;
}

} // namespace

int DynamicGlowResourceCallback(int renderFlags, Renderer* renderer, BlockGenerator* block) {
    // Грань куба окружения берёт свечение в куб; пул не трогается, материал - только уже найденный
    if (renderer->GetView().mPass == RenderPass::EnvFace) {
        if (gEnvProbeLights.IsCollecting() && block->mCachedMaterial) {
            gEnvProbeLights.AddGlow(GlowWorldPos(block, renderer), block->mCachedMaterial);
        }
    }
    return 0;
}

// 0x4C5C90 - подготовка "$$DynamicGlow". Десять типов - пять форм в двух вариантах:
// без подтяга (0-4, PoolAdd) и с подтягом (5-9, PoolAddEx, mValueCount на 2 больше).
// 0/5: база + шлейф(6) + ядро с удвоенными размерами; 1/6: только база; 2/7: база + шлейф(6);
// 3/8: только ядро, форма B; 4/9: база + ядро с удвоенными размерами.
// В данных встречаются только типы 9 (светофоры TLGlowR/Y/G) и 6 (фонари DPGlow00 и родня)
int DynamicGlowPrepareCallback(int renderFlags, Renderer* renderer, BlockGenerator* block) {
    // Свечение копится только для главного вида игры
    if (!renderer->GetView().Has(kViewPrimary)) {
        return 0;
    }

    const Vector3 pos = GlowWorldPos(block, renderer);

    // Результат каждой ветки OR'ится с единицей, поэтому итог всегда ненулевой
    // и варнинг "Problem with glow in module %s" недостижим
    int32 emitted = 1;

    switch (block->mParams.mFlags) {
        case kGlowBaseTrailCore: {
            if (block->mParams.mValueCount != 9) {
                return ReportGlowParamError(kGlowBaseTrailCore);
            }
            const GlowConfig c = ReadGlowConfigA(block, 4606, false);
            const Vector3 dir  = GlowEyeDir(pos);
            emitted |= EmitGlowBase(c, pos);
            emitted |= EmitGlowTrail(c, pos, dir);
            emitted |= EmitGlowCore(c, pos, c.mSizeNear + c.mSizeNear, c.mSizeFar + c.mSizeFar);
            break;
        }
        case kGlowBase: {
            if (block->mParams.mValueCount != 9) {
                return ReportGlowParamError(kGlowBase);
            }
            const GlowConfig c = ReadGlowConfigA(block, 4646, false);
            emitted |= EmitGlowBase(c, pos);
            break;
        }
        case kGlowBaseTrail: {
            if (block->mParams.mValueCount != 9) {
                return ReportGlowParamError(kGlowBaseTrail);
            }
            const GlowConfig c = ReadGlowConfigA(block, 4678, false);
            const Vector3 dir  = GlowEyeDir(pos);
            emitted |= EmitGlowBase(c, pos);
            emitted |= EmitGlowTrail(c, pos, dir);
            break;
        }
        case kGlowCore: {
            if (block->mParams.mValueCount != 7) {
                return ReportGlowParamError(kGlowCore);
            }
            const GlowConfig c = ReadGlowConfigB(block, 4717, false);
            emitted |= EmitGlowCore(c, pos, c.mSizeNear, c.mSizeFar);
            break;
        }
        case kGlowBaseCore: {
            if (block->mParams.mValueCount != 9) {
                return ReportGlowParamError(kGlowBaseCore);
            }
            const GlowConfig c = ReadGlowConfigA(block, 4749, false);
            emitted |= EmitGlowBase(c, pos);
            emitted |= EmitGlowCore(c, pos, c.mSizeNear + c.mSizeNear, c.mSizeFar + c.mSizeFar);
            break;
        }
        case kGlowBaseTrailCoreEx: {
            if (block->mParams.mValueCount != 11) {
                return ReportGlowParamError(kGlowBaseTrailCoreEx);
            }
            const GlowConfig c = ReadGlowConfigA(block, 4783, true);
            const Vector3 dir  = GlowEyeDir(pos);
            emitted |= EmitGlowBase(c, pos);
            emitted |= EmitGlowTrail(c, pos, dir);
            emitted |= EmitGlowCore(c, pos, c.mSizeNear + c.mSizeNear, c.mSizeFar + c.mSizeFar);
            break;
        }
        case kGlowBaseEx: {
            if (block->mParams.mValueCount != 11) {
                return ReportGlowParamError(kGlowBaseEx);
            }
            const GlowConfig c = ReadGlowConfigA(block, 4825, true);
            emitted |= EmitGlowBase(c, pos);
            break;
        }
        case kGlowBaseTrailEx: {
            if (block->mParams.mValueCount != 11) {
                return ReportGlowParamError(kGlowBaseTrailEx);
            }
            const GlowConfig c = ReadGlowConfigA(block, 4859, true);
            const Vector3 dir  = GlowEyeDir(pos);
            emitted |= EmitGlowBase(c, pos);
            emitted |= EmitGlowTrail(c, pos, dir);
            break;
        }
        case kGlowCoreEx: {
            if (block->mParams.mValueCount != 9) {
                return ReportGlowParamError(kGlowCoreEx);
            }
            const GlowConfig c = ReadGlowConfigB(block, 4900, true);
            emitted |= EmitGlowCore(c, pos, c.mSizeNear, c.mSizeFar);
            break;
        }
        case kGlowBaseCoreEx: {
            if (block->mParams.mValueCount != 11) {
                return ReportGlowParamError(kGlowBaseCoreEx);
            }
            const GlowConfig c = ReadGlowConfigA(block, 4935, true);
            emitted |= EmitGlowBase(c, pos);
            emitted |= EmitGlowCore(c, pos, c.mSizeNear + c.mSizeNear, c.mSizeFar + c.mSizeFar);
            break;
        }
        default:
            return ReportUnknownGlowType(block->mParams.mFlags);
    }

    // Недостижимо: emitted всегда ненулевой
    if (!emitted) {
        if (block && block->mModule && block->mModule->mModuleName) {
            char warn[256];
            sprintf(warn, "Problem with glow in module %s", block->mModule->mModuleName);
            WriteDebugWarning(warn, 0);
            return 0;
        }
    }
    return 0;
}
