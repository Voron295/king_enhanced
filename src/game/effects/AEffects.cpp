#include "AEffects.h"

#include "core/KingRand.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockEffectGroup.h"
#include "game/blocks/BlockPeople.h"
#include "game/blocks/BlockRef.h"
#include "game/blocks/BlockShadow.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/core/TheGame.h"
#include "game/effects/EffectMaterials.h"
#include "game/effects/EffectSettings.h"
#include "game/effects/SoundRef.h"
#include "game/effects/TaskDelayEff.h"
#include "game/effects/TaskDustColor.h"
#include "game/effects/TaskWindDebris.h"
#include "game/effects/ThatSortNode.h"
#include "game/effects/WeldingSparkles.h"
#include "game/effects/drops/TaskDrops.h"
#include "game/effects/glow/GlowNode.h"
#include "game/effects/glow/TaskTwinsCollector.h"
#include "game/effects/glow/TaskVehGlowManager.h"
#include "game/effects/particles/ParticlePools.h"
#include "game/effects/particles/TaskParticles.h"
#include "game/effects/shadows/BlockReflection.h"
#include "game/effects/shadows/BlockShadowObj.h"
#include "game/effects/traces/TraceManager.h"
#include "game/tasks/TaskManager.h"
#include "game/terrain/Terrain.h"
#include "game/weather/TaskRain.h"
#include "game/weather/TaskSnow.h"
#include "game/weather/WeatherGlobals.h"
#include "game/world/CollisionQuery.h"
#include "game/world/GameModule.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/DisplayState.h"
#include "graphics/Renderer.h"
#include "graphics/TreeRender.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"
#include "ui/menu/MenuGraphics.h"

#include <cmath>
#include <cstring>

BlockEffectGroup* gAfterThisContainer = nullptr; // 0x696250
ThatSortNode* gThatSortNode           = nullptr; // 0x69624C
ThatSortNode* gThatSortNodeAlias      = nullptr; // 0x6F6A88
BlockShadowObj* gBlockShadowObj       = nullptr; // 0x6F63F0
BlockReflection* gBlockReflection     = nullptr; // 0x696274
GameModule* gModuleCommon             = nullptr; // 0x696220
GameModule* gModuleTrucks             = nullptr; // 0x696224
TaskDelayEff* gTaskDelayEff           = nullptr; // 0x696214
TaskParticles* gTaskParticles         = nullptr; // 0x6F66C8
Task* gTaskDrops                      = nullptr; // 0x696254
TaskWindDebris* gTaskWindDebris       = nullptr; // 0x696258

// 0x671700 - конфиг "GeometryKey", читает эмиттер пыли из-под колёс
int32 gGeometryKeyLimit = 200;
// 0x695FD0 / 0x695348 / 0x695E50 - рампа огненных ламп
float gFireLightColorR[32] = {};
float gFireLightColorG[32] = {};
float gFireLightColorB[32] = {};
// 0x696724 - звуковые хэндлы
SoundRef* gAEffectsSounds[10] = {};

namespace {

// 0x6716F4 - назначение не выяснено; Init обнуляет, читателей нет
int32 gUnkEffectsFlag = 1;
// 0x696248 - конфиг из блока-ссылки "GeometryKey" карты; значение никто не читает
int32 gGeometryKeyValue = 0;

const int32 kAEffectsSoundCount = 10;

// --- Движок деревьев ---

// 0x5CB950
void SetTreeShadowsEnabled(int32 enabled) {
    gTreeShadowsEnabled = enabled;
}
// 0x5CB960 - сеттер двух callback движка деревьев; сигнатуру первого знает сторона-читатель
void SetTreeShadowCallbacks(void* emitShadow, void* raycastGround) {
    gTreeShadowEmit    = reinterpret_cast<TreeShadowEmitFn>(emitShadow);
    gTreeShadowRaycast = raycastGround;
}
// --- Звуковые хэндлы кластера ---

// 0x4B8B40
void AEffectsSounds_Destroy() {
    for (int32 i = 0; i < kAEffectsSoundCount; ++i) {
        if (gAEffectsSounds[i]) {
            delete gAEffectsSounds[i];
            gAEffectsSounds[i] = nullptr;
        }
    }
}

// 0x4B8900
void AEffectsSounds_Create() {
    // За сессию зовётся несколько раз подряд: прежние хэндлы снимаются здесь
    AEffectsSounds_Destroy();
    gAEffectsSounds[0] = new SoundRef("blowgazstation0Sound");
    gAEffectsSounds[1] = new SoundRef("blowgazstation1Sound");
    gAEffectsSounds[2] = new SoundRef("blowgazstation2Sound");
    gAEffectsSounds[3] = new SoundRef("blowgazstation3Sound");
    gAEffectsSounds[4] = new SoundRef("blowkapot0Sound");
    gAEffectsSounds[5] = new SoundRef("blowkapot1Sound");
    gAEffectsSounds[6] = new SoundRef("blowkapot2Sound");
    gAEffectsSounds[7] = new SoundRef("blowkapot3Sound");
    gAEffectsSounds[8] = new SoundRef("burning0Sound");
    gAEffectsSounds[9] = new SoundRef("burning1Sound");
}

// 0x4C48E0 / 0x4C4900 / 0x4C4910 - TaskTwinsCollector и пул 100 узлов glow
// Restart не пересоздаёт пул, а скрывает все его узлы
void TwinsAndGlowPool_Create(TheGame* game) {
    TaskTwinsCollector::Create(game);
    GlowNode::PoolCreate(game);
}
void TwinsAndGlowPool_Restart() {
    TaskTwinsCollector::Recreate();
    GlowNode::PoolHideAll();
}
void TwinsAndGlowPool_Destroy() {
    AEffectsGame_Clear();
    GlowNode::PoolDestroy();
}

// 0x4BB4F0 - цветовая кривая огненных ламп: случайная кусочно-линейная ломаная
// из 32 узлов, R = v, G = 0.6*v, B = 0.3*v (оранжевый мерцающий градиент)

// Константы подобраны так, чтобы давать ровно исходные биты float
const float kFireRampRunScale = 1.2207404e-04f; // 0x39000100
const float kFireRampValScale = 2.2888882e-05f; // 0x37C00180
const float kFireRampValBase  = 0.25f;

double NextFireRampValue() {
    return static_cast<double>(VisualRand()) * kFireRampValScale + kFireRampValBase;
}
int32 NextFireRampRunLength() {
    return static_cast<int32>(static_cast<double>(VisualRand()) * kFireRampRunScale + 1.0f);
}

void InitFireLightColorRamp() {
    int32 runLength      = NextFireRampRunLength();
    int32 remainingInRun = runLength;

    double segStart = NextFireRampValue();
    // Самое первое значение запоминается, чтобы замкнуть кривую в кольцо
    const double firstValue = segStart;
    double segEnd           = NextFireRampValue();

    int32 i = 0;
    do {
        if (remainingInRun == 0) {
            runLength      = NextFireRampRunLength();
            remainingInRun = runLength;

            // Сравнение беззнаковое, остаток считается по ещё не увеличенному i
            const int32 remainingSlots = 32 - i;
            if (static_cast<uint32>(runLength) < static_cast<uint32>(remainingSlots)) {
                segStart = segEnd;
            } else {
                // Хвост не помещается - обрезаем его и целимся в первое значение
                segStart       = firstValue;
                runLength      = remainingSlots;
                remainingInRun = remainingSlots;
            }
            segEnd = NextFireRampValue();
        }

        // Числитель - значение до декремента
        const int32 numerator = remainingInRun;
        --remainingInRun;
        const double f = static_cast<double>(numerator) / static_cast<double>(runLength);
        const double v = (1.0 - f) * segEnd + f * segStart;

        // G и B считаются от неокруглённого значения v, поэтому промежуточное - double
        gFireLightColorR[i] = static_cast<float>(v);
        gFireLightColorG[i] = static_cast<float>(v * 0.6f);
        gFireLightColorB[i] = static_cast<float>(v * 0.3f);
        ++i;
    } while (i < 32);
}

// --- Callback ресурсов ---
// Все четыре - GeneratorRenderCallback: раздаются в BlockGenerator::mRenderCallback по ссылкам из b3d
void* const kStaticGlowCallback      = reinterpret_cast<void*>(&StaticGlowResourceCallback);
void* const kDynamicGlowCallback     = reinterpret_cast<void*>(&DynamicGlowResourceCallback);
void* const kWeldingSparklesCallback = reinterpret_cast<void*>(&WeldingSparklesResourceCallback);
void* const kPeopleCallback          = reinterpret_cast<void*>(&PeopleResourceCallback);

// --- Колбэки движка деревьев ---

// 0x4CB470 - raycast земли под тенью дерева: отрезок от pos + 5*up до pos - 5*up
static int TreeShadowRaycast(BlockBase* block, const Vector3* pos, Vector3* outPoint, Vector3* outNormal) {
    BlockBase* const root = block->GetRoot();
    ColPoint hit;
    const Vector3 up     = gWorldUp * 5.0f;
    const Vector3 bottom = *pos - up;
    const Vector3 top    = up + *pos;
    if (!ProbeSceneSegment(static_cast<BlockContainer*>(root), &top, &bottom, &hit)) {
        return 0;
    }
    *outPoint  = hit.mHitPoint;
    *outNormal = hit.mHitNormal;
    return 1;
}

// 0x4CB5B0 - тень дерева: новый BlockShadow, при неудачном Init - nullptr
// Блок, отвергнутый Init до подвешивания к родителю, не освобождается
static BlockShadow* EmitTreeShadowBlock(BlockGenerator* node, Material* material, const Vector3* pos, float scale) {
    BlockShadow* const shadow = new BlockShadow();
    return shadow->Init(node, material, pos, scale) ? shadow : nullptr;
}

void* const kTreeShadowEmit    = reinterpret_cast<void*>(&EmitTreeShadowBlock);
void* const kTreeShadowRaycast = reinterpret_cast<void*>(&TreeShadowRaycast);

// Высотные коридоры осадков: у снега 470/580, у дождя 0/475
void UpdatePrecipitationAltitudeGates() {
    const double z  = gTheGamePtr->mViewPos.z;
    gSnowAltitudeOk = (z > 470.0 && z < 580.0) ? 1 : 0;

    const double z2 = gTheGamePtr->mViewPos.z;
    gRainAltitudeOk = (z2 > 0.0 && z2 < 475.0) ? 1 : 0;
}

// Создание задач осадков для Init и Restart; различается только второй материал TaskDrops
void CreatePrecipitationTasks(const char* dropsSecondMaterial) {
    UpdatePrecipitationAltitudeGates();

    if (gRainEnabled > 0.5f) {
        new TaskRain(gTheGamePtr, GetMaterialByName("rain", gModuleCommon));
    }
    if (gSnowEnabled > 0.5f) {
        new TaskSnow(gTheGamePtr, GetMaterialByName("snow", gModuleCommon));
    }
    if (gDropsEnabled > 0.5f) {
        Material* const second = GetMaterialByName(dropsSecondMaterial, gModuleCommon);
        Material* const drop   = GetMaterialByName("drop", gModuleCommon);
        gTaskDrops             = new TaskDrops(gTheGamePtr, drop, second);
    }
}

void CreateTraceManager() {
    gTraceManager = new TraceManager("trace", gTheGamePtr, 20);
    gTraceManager->AttachToContainer(gAfterThisContainer);
}

} // namespace

// 0x4B96D0 - старт игровой сессии
const char* AEffectsInit(TheGame* game) {
    gUnkEffectsFlag = 0;
    SetTreeShadowsEnabled(1);

    AEffectsSounds_Create();
    DecodeGraphicsEffectFlags();

    gTheGamePtr   = game;
    gModuleCommon = game->FindGameModule("common");
    gModuleTrucks = gTheGamePtr->FindGameModule("trucks");

    gBlockShadowObj  = new BlockShadowObj(gTheGamePtr);
    gBlockReflection = new BlockReflection(gTheGamePtr);

    ThatSortNode* const sortNode = new ThatSortNode("__ThatSortNode");
    // Один объект кладётся в два глобала; Shutdown зануляет только gThatSortNode
    gThatSortNodeAlias = sortNode;
    gThatSortNode      = sortNode;

    gAfterThisContainer = new BlockEffectGroup("afterThis");

    Material* const shadTree0 = GetMaterialByName("shadtree0", gModuleCommon);
    Material* const shadTree1 = GetMaterialByName("shadtree1", gModuleCommon);
    TreeEngineInit(shadTree1, shadTree0);
    SetTreeShadowCallbacks(kTreeShadowEmit, kTreeShadowRaycast);

    CreateTraceManager();

    if (game->mForegroundObject) {
        game->mForegroundObject->AddBlock(0, gAfterThisContainer);
        game->mForegroundObject->AddBlock(0, gThatSortNodeAlias);
    }

    CreatePrecipitationTasks("snow");

    // Init*Materials сами обнуляют свои счётчики; gLeaveMaterials здесь не чистится
    gMsmokeMaterialsCount = 0;
    memset(gBurnMaterials, 0, sizeof(gBurnMaterials));
    memset(gDustMaterials, 0, sizeof(gDustMaterials));
    memset(gCrPartMaterials, 0, sizeof(gCrPartMaterials));
    memset(gMvaporMaterials, 0, sizeof(gMvaporMaterials));
    memset(gMsmokeMaterials, 0, sizeof(gMsmokeMaterials));
    gMvaporMaterialsCount = 0;
    gCrPartMaterialsCount = 0;
    gBurnMaterialsCount   = 0;

    InitMsmokeMaterials();
    InitMvaporMaterials();
    InitCrPartMaterials();
    InitDustMaterials();
    InitBurnMaterials();
    InitLeaveMaterials();
    InitNoiseMaterials();
    InitEffectShadowMaterials();

    // Маркер настроек геометрии уровня - BlockRef: номер активного варианта "refer"-группы работает ключом пресета
    BlockRef* const geometryKey = BlockContainer::FindBlockByName<BlockRef>(nullptr, "GeometryKey");
    gGeometryKeyValue           = geometryKey ? geometryKey->mActiveList : 0;
    gGeometryKeyLimit           = (gGeometryKeyValue == 0) ? 200 : 100;

    InitFireLightColorRamp();
    TwinsAndGlowPool_Create(gTheGamePtr);
    BlockPeople::Create(gAfterThisContainer);

    gNamedResourceStorage.AddResource("$$StaticGlow", kStaticGlowCallback);
    gNamedResourceStorage.AddResource("$$DynamicGlow", kDynamicGlowCallback);
    BlockGenerator::SetPrepareCallback(&StaticGlowResourceCallback, &StaticGlowPrepareCallback);
    BlockGenerator::SetPrepareCallback(&DynamicGlowResourceCallback, &DynamicGlowPrepareCallback);
    gNamedResourceStorage.AddResource("$$WeldingSparkles", kWeldingSparklesCallback);
    gNamedResourceStorage.AddResource("$$People", kPeopleCallback);
    return gNamedResourceStorage.ProcessLink();
}

void AEffectsBeginFrame() {
    if (gBlockShadowObj) {
        gBlockShadowObj->BeginFrame();
    }
    if (gBlockReflection) {
        gBlockReflection->BeginFrame();
    }
}

void AEffectsBeginRender() {
    GlowNode::PoolHideAll();
    if (gAEffectsGame && gTaskTwinsCollector) {
        gTaskTwinsCollector->Clear();
    }
}

EffectViewCamera GetEffectViewCamera(const Renderer* renderer) {
    EffectViewCamera view;
    if (gTheGamePtr && renderer->GetView().Has(kViewPrimary)) {
        view.mPos = gTheGamePtr->mViewPos.ToVector3();
        view.mYaw = gTheGamePtr->mYawCurrent;
        return view;
    }
    const Matrix& toWorld = renderer->GetView().mCameraToWorld;
    const Vector3 front   = toWorld.TransformDir(gWorldFront);
    view.mPos             = toWorld.pos;
    view.mYaw             = std::atan2(-static_cast<double>(front.x), static_cast<double>(front.y));
    return view;
}

// 0x4B9CF0 - конец игровой сессии: пересоздание per-session задач
void AEffectsRestart(TheGame* game) {
    // Очередь отложенных эффектов на 255 слотов; ctor сам встаёт в TaskManager
    gTaskDelayEff = new TaskDelayEff(game);

    AEffectsSounds_Create();
    DecodeGraphicsEffectFlags();
    gTheGamePtr = game;

    ClearVehGlowManager();
    InitVehGlowManager();

    if (gTerrain) {
        // Слайдеры 0..182 -> доли; результат округляется до float
        const float detail  = static_cast<float>(gMenuGraphics->GetDetailLevel()) * 0.01f;
        const float quality = static_cast<float>(gMenuGraphics->GetGraphicsQuality()) * 0.01f;
        gTerrain->SetDetailDensity(quality, detail);
        gTerrain->CreateDetailLayers(game);
    }

    gModuleCommon = gTheGamePtr->FindGameModule("common");

    gTaskParticles = new TaskParticles(gTheGamePtr);

    InitUnManager(game);

    gTaskWindDebris = new TaskWindDebris(gTheGamePtr);

    // Осадки пересоздаются только при живом контейнере прошлой сессии
    if (gAfterThisContainer) {
        CreatePrecipitationTasks("rain");
    }

    SetDustPaletteBaseColors();
    InitTaskDustColor(gTheGamePtr);

    // Менеджер следов сносится и создаётся заново - но только если он был
    if (gTraceManager) {
        delete gTraceManager;
        CreateTraceManager();
    }

    TwinsAndGlowPool_Restart();
}

// 0x4BAD60 - выгрузка уровня
void AEffectsShutdown() {
    TreeEngineShutdown();

    if (gBlockShadowObj) {
        delete gBlockShadowObj;
        gBlockShadowObj = nullptr;
    }
    if (gBlockReflection) {
        delete gBlockReflection;
        gBlockReflection = nullptr;
    }
    if (gTraceManager) {
        delete gTraceManager;
        gTraceManager = nullptr;
    }

    // Указатели зануляются без разрушения объектов, а gThatSortNodeAlias не зануляется вовсе
    // и после выгрузки уровня остаётся висячим
    gTaskWindDebris     = nullptr;
    gThatSortNode       = nullptr;
    gAfterThisContainer = nullptr;
    gTaskDrops          = nullptr;

    TwinsAndGlowPool_Destroy();
    AEffectsSounds_Destroy();
    BlockPeople::Destroy();
}
