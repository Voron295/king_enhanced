#include "MarineNode.h"

#include "MarineGlobals.h"
#include "MarineMesh.h"
#include "core/Log.h"
#include "game/blocks/BlockContainer.h"
#include "game/core/TheGame.h"
#include "game/weather/WeatherGlobals.h"
#include "game/world/GameModule.h"
#include "game/world/Room.h"
#include "graphics/Material.h"
#include "graphics/Renderer.h"
#include "graphics/frame/ReflectionSettings.h"
#include "graphics/rhi/FrameCounters.h"
#include "graphics/scene3d/Scene3D.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"
#include "math/dVector3.h"

#include <cmath>
#include <cstring>
#include <new>

static GameModule* MarineFindGameModule(TheGame* game, const char* name) {
    return game->FindGameModule(name);
}

// Ассерт-лог
static const KingReportErrorFn ReportError = KingReportError;

// Код обоих ассертов ctor'а: ресурс не найден
static const int32 kAppErrNotFound   = static_cast<int32>(0x88762715);
static const char* const kAssertFmt  = " File = %s, Line = #%ld, Date = %s ";
static const char* const kAssertFile = "C:\\Nek\\VRAPPLVS\\marine\\MarineTask.cpp";
static const char* const kAssertDate = "Dec  4 2007";

static const float kWaveLevelMax   = 5.0f;   // и максимум, и нормировка fade
static const float kHorizonRise    = 250.0f; // высота полосы горизонта при fade = 1
static const float kHorizonSkirt   = 10.0f;  // юбка под воду, шов с water-mesh
static const float kFarPlaneMargin = 0.985f; // запас от отсечения far-плоскостью

// sqrt считается в double, во float усекается только при записи поля
static const double kVisRadiusSq = 13000000.0;

// 0x60E080
MarineNode::MarineNode(TheGame* game)
    : BlockGenerator("MarineNode"), Task(0, "MarineNode") {
    gMarineTheGame = game;
    mTheGame       = game;

    game->mTaskManager.Add(this);
    Task::Activate(1);

    mMasterMode = 0;
    mSimGate    = 0;
    mWarmup     = 0;

    // Поле фасада ставит BuildMesh. Патч моря: центр {-400, 3500, 0}, 4500 x 2000
    MarineMesh* facade = new MarineMesh;
    mMesh              = facade->BuildMesh(Vector3 {-400.0f, 3500.0f, 0.0f}, 4500.0f, 2000.0f, 0);

    // Разовая ориентация сетки по камере
    Matrix viewOut    = game->GetViewMatrix();
    const Matrix m    = viewOut;
    const Vector3 pos = m.pos;
    const Vector3 dir = m.TransformDir(gWorldFront);
    mMesh->InitMeshView(&pos, &dir);

    // Встроить блок в дерево сразу после "rain_node" (сосед по смыслу - осадки),
    // взяв его родителя и модуль. Без "rain_node" после ассерта следует разыменование нуля
    if (game->mForegroundObject) {
        GameModule* common  = MarineFindGameModule(game, "common");
        BlockBase* rainNode = common->FindBlockByName("rain_node");
        if (!rainNode) {
            ReportError(kAppErrNotFound, kAssertFmt, kAssertFile, 46, kAssertDate);
        }
        mParentBlock = rainNode->mParentBlock;
        BlockBase::InsertAfter(rainNode);
        mModule = rainNode->mModule;
    }

    // Материал пены - "zero" из модуля "common"
    GameModule* common         = MarineFindGameModule(mTheGame, "common");
    Material* matZero          = nullptr;
    const uint32 materialCount = static_cast<uint32>(common->mMaterialCount);
    if (materialCount) {
        Material* materials = common->mMaterials;
        for (uint32 i = 0; i < materialCount; ++i) {
            if (!strcmp(materials[i].mName, "zero")) {
                matZero = &materials[i];
                break;
            }
        }
    }
    // Ассерт не прерывает: SetFoamMaterial зовётся и с nullptr
    if (!matZero) {
        ReportError(kAppErrNotFound, kAssertFmt, kAssertFile, 61, kAssertDate);
    }
    mMesh->SetFoamMaterial(matZero);

    mVisSphere.center.x = -200.0f;
    mVisSphere.center.y = 3500.0f;
    mVisSphere.center.z = 0.0f;
    mVisSphere.radius   = static_cast<float>(std::sqrt(kVisRadiusSq));
    mWaterArmed         = 0;
    mHorizonArmed       = 0;
}

// 0x60E430
MarineNode::~MarineNode() {
    if (mMesh) {
        delete mMesh;
        mMesh = nullptr;
    }
    BlockBase::Remove();
    mWaterArmed   = 0;
    mHorizonArmed = 0;
}

// Камера игры и её взгляд, уплощённый в плоскость моря и нормированный: отсюда
// dir.z == +0.0, на которое опирается DrawHorizonQuad. Нулевая длина не проверяется:
// взгляд строго по вертикали даёт inf/NaN
void MarineNode::GetSeaView(Vector3* camPos, Vector3* flatDir) const {
    const Matrix m = mTheGame->GetViewMatrix();
    Vector3 flat   = m.TransformDir(gWorldFront);
    *camPos        = m.pos;
    flat.z         = 0.0f;
    *flatDir       = flat / static_cast<float>(flat.Length());
}

// 0x60E6D0
int MarineNode::Render(int renderFlags, Renderer* renderer) {
    // Море теней не отбрасывает
    const Renderer::PassKind pass = renderer->GetPassKind();
    if (pass == Renderer::PassKind::Shadow || (pass == Renderer::PassKind::EnvFace && !gReflectionSettings.probeSea) || !renderer->IsPointVisible(&mVisSphere)) {
        return 0;
    }

    // Горизонт - только основному рендереру, не в зеркала и отражения
    if (renderer == mTheGame->mRenderer && mHorizonArmed) {
        Vector3 camPos;
        Vector3 dirN;
        GetSeaView(&camPos, &dirN);
        DrawHorizonQuad(&camPos, &dirN, renderer);
    }
    if (!mMasterMode) {
        return 0; // только горизонт, он тут затухает
    }
    if (!mSimGate) {
        return 0; // прогрев ещё не закончен
    }
    if (mWaterArmed) {
        mMesh->DrawWater(renderer);
    }
    return 1;
}

// Набор и затухание горизонта раз в кадр; rate - GameBase::mGlobalRate. Накопитель
// держится в [0, kWaveLevelMax]
void MarineNode::StepHorizonFade(double rate) {
    if (!mHorizonArmed) {
        return;
    }
    if (mMasterMode) {
        mHorizonFade = static_cast<float>(rate + mHorizonFade);
    } else {
        mHorizonFade = static_cast<float>(mHorizonFade - rate);
    }
    if (mHorizonFade > kWaveLevelMax) {
        mHorizonFade = kWaveLevelMax;
    } else if (mHorizonFade < 0.0f) {
        mHorizonFade = 0.0f;
    }
}

bool MarineNode::IsInRange(const Vector3& pos, double range) const {
    return (pos - mVisSphere.center).Length() - mVisSphere.radius <= range;
}

void MarineNode::StepFrame(double dt) {
    StepHorizonFade(dt);
    if (!mMasterMode || !mSimGate) {
        return;
    }
    Vector3 camPos;
    Vector3 dirN;
    GetSeaView(&camPos, &dirN);
    mMesh->SetMeshDirs(&camPos, &dirN);

    const float windSpeed = gWeatherTask->mWindStrength;
    const Vector3 wind    = gWorldFront * windSpeed;
    mMesh->WindToWave(&wind);

    if (mWaterArmed) {
        mMesh->StepWater(dt);
    }
}

// 0x60E5A0
void MarineNode::Process() {
    if (static_cast<uint32>(mWarmup) >= 20u) {
        // После прогрева задача не останавливается: каждый тик заново пишет флаг и
        // перепланирует себя. От этого зависят нагрузка на планировщик и порядок TaskNode
        mSimGate = 1;
        AddNodeToManager(1);
        return;
    }

    Matrix viewOut = mTheGame->GetViewMatrix();
    const Matrix m = viewOut;

    const Vector3 pos = m.pos;
    const Vector3 dir = m.TransformDir(gWorldFront);
    mMesh->SetMeshDirs(&pos, &dir);

    ++mWarmup;
    AddNodeToManager(1);
}

// 0x60EA20 - полоса горизонта: вертикальный билборд поперёк взгляда на 98.5%
// far-плоскости шириной в её полудиагональ (перекрывает экран при любом рыскании).
// Гейт - у Render
void MarineNode::DrawHorizonQuad(const Vector3* camPos, const Vector3* flatDir, Renderer* renderer) {
    // NaN тоже уводит в выход
    if (!(mHorizonFade > 0.0f)) {
        return;
    }

    // fade хранится во float, а сравнение с 1.0 идёт по частному в double
    const double fadeFull = static_cast<double>(mHorizonFade) / kWaveLevelMax;
    float fade            = static_cast<float>(fadeFull);
    if (fadeFull > 1.0) {
        fade = 1.0f;
    } else if (fade < 0.0f) {
        // Недостижимо: mHorizonFade > 0 уже проверено
        fade = 0.0f;
    }

    const double farPlane = renderer->mFarPlane; // double

    const Vector3 alongView = (dVector3(*flatDir) * farPlane).ToVector3();
    const Vector3 anchor    = alongView * kFarPlaneMargin;
    // z берётся без camPos->z: полоса якорится на уровне моря z = 0. Работает,
    // потому что оба вызывающих гарантируют flatDir->z == +0.0
    const Vector3 center {anchor.x + camPos->x, anchor.y + camPos->y, anchor.z};

    // Единичная горизонтальная поперечина = up x flatDir
    const Vector3 lateral {-(flatDir->y - 0.0f), -(0.0f - flatDir->x), -0.0f};
    const Vector3 up {0.0f, 0.0f, 1.0f};

    // Полудиагональ far-плоскости. X-путь усечён до float дважды (после * 0.5 и
    // после * farPlane), Y-путь считается в double до sqrt - выравнивать нельзя.
    // FOV берётся из Room, а не из камеры
    Room* room            = mTheGame->mCurrentRoom;
    const float fovXHalf  = static_cast<float>(room->GetFovX() * 0.5);
    const double fovYHalf = room->GetFovY() * 0.5;
    const float halfW     = static_cast<float>(std::tan(static_cast<double>(fovXHalf)) * farPlane);
    const double halfH    = std::tan(fovYHalf) * farPlane;
    const float radius    = static_cast<float>(
        std::sqrt(halfH * halfH + static_cast<double>(halfW) * static_cast<double>(halfW)));

    const Vector3 rise  = (up * kHorizonRise) * fade; // подъём верхней кромки
    const Vector3 skirt = up * kHorizonSkirt;         // юбка нижней кромки под воду
    const Vector3 half  = lateral * radius;

    // Квад: верх-лево -> верх-право -> низ-право -> низ-лево. Нормаль у всех
    // (0, 0, 1): материал с lightmapFlag = 1 даёт плоский цвет
    MarineHorizonVertex verts[4];
    verts[0].pos    = rise + (center - half);
    verts[0].normal = up;
    verts[0].u      = 0.0f;
    verts[0].v      = 0.0f;

    verts[1].pos    = (half + center) + rise;
    verts[1].normal = up;
    verts[1].u      = 1.0f;
    verts[1].v      = 0.0f;

    verts[2].pos    = (center + half) - skirt;
    verts[2].normal = up;
    verts[2].u      = 1.0f;
    verts[2].v      = 1.0f;

    verts[3].pos    = (center - half) - skirt;
    verts[3].normal = up;
    verts[3].u      = 0.0f;
    verts[3].v      = 1.0f;

    scene3d::MaterialDesc material;
    if (!mHorizonMaterial || !renderer->DescribeMaterial(mHorizonMaterial, 1, &material)) {
        return;
    }
    // Вершины в мировых координатах, мировая матрица - вершина стека рендерера
    scene3d::DynamicDraw draw;
    draw.mFormat       = scene3d::VertexFormat::Lit1;
    draw.mVertices     = verts;
    draw.mVertexCount  = 4;
    draw.mIndexBuffer  = gScene3D.GetIndexPattern(scene3d::IndexPattern::Quads);
    draw.mIndexCount   = 6;
    draw.mDepthInOrder = true;
    rhi::CountEffectDraw(rhi::kEffectHorizon, draw.mVertexCount);
    gScene3D.DrawDynamic(material, draw);
}

// 0x60E9E0 - материалы воды пришли из TaskTvCameraMonitor::Process (массив из
// одного "mat_sea0"). mMesh не проверяется: вызов после teardown упадёт
MaterialSequence* MarineNode::ArmWaterDraw(uint32 count, Material* const* materials) {
    mWaterArmed = 1;
    return mMesh->ArmWaterGeom(count, materials);
}

// 0x60EA00. Оба поля пишутся разом: Render (гейт по mHorizonArmed) не прочитает
// неинициализированный mHorizonMaterial. TaskTvCameraMonitor ищет "mat_horizon" в
// ту же ячейку, что и "mat_sea0", не обнуляя её: без горизонта сюда приходит
// материал воды
void MarineNode::ArmHorizonDraw(Material* material) {
    mHorizonArmed    = 1;
    mHorizonMaterial = material;
}

// После выезда с моря горизонт ещё гаснет несколько секунд, а его материал лежит в модуле морского участка,
// который за это время могут выгрузить: тогда полоса гаснет сразу
void MarineNode::ForgetModule(const GameModule* module) {
    if (mHorizonMaterial >= module->mMaterials && mHorizonMaterial < module->mMaterials + module->mMaterialCount) {
        mHorizonArmed    = 0;
        mHorizonMaterial = nullptr;
        mHorizonFade     = 0.0f;
    }
}

// 0x60E4F0
void MarineNode::OnEnterSea(int32 flag) {
    // Счётчик тиков отделяет въезд по ходу игры от старта уровня в море
    if (mTheGame->mTaskManager.mTickCount > 5) {
        mSimGate = 0;                     // въезд по ходу игры - нужен 20-тиковый прогрев
        if (flag == 0 && mMasterMode == 0) {
            mHorizonFade = 0.0f;          // первый вход - разгон с нуля
        } else {
            mHorizonFade = kWaveLevelMax; // сразу максимум
        }
        mMasterMode = 1;
        mWarmup     = 0;
    } else {
        mSimGate = 1; // старт уровня в море - вода включается сразу
        if (mMasterMode != 1) {
            mHorizonFade = kWaveLevelMax;
        }
        mMasterMode = 1;
        mWarmup     = 0; // flag в этой ветке не учитывается
    }
}

// 0x60E570. mSimGate и mWarmup не трогает
void MarineNode::OnExitSea(int32 flag) {
    if (mMasterMode == 1 && flag == 0) {
        mMasterMode  = 0;
        mHorizonFade = kWaveLevelMax; // горизонту есть что плавно гасить
    } else {
        mHorizonFade = 0.0f;
        mMasterMode  = 0;
    }
}

// 0x60EF90
double MarineNode::SampleWaveHeight(const Vector3* pos) {
    return mMesh->SampleWaveHeight(pos);
}

// 0x60EFA0
double MarineNode::SampleWaveHeightCopy(const Vector3* pos) {
    // Копия-инициализация: у полей Vector3 есть инициализаторы {}
    const Vector3 local = *pos;
    return mMesh->SampleWaveHeight(&local);
}
