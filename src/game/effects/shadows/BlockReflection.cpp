#include "game/effects/shadows/BlockReflection.h"

#include "core/Log.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/core/TheGame.h"
#include "game/effects/AEffects.h"
#include "game/effects/EffectSettings.h"
#include "game/effects/shadows/ShadowHeightSampling.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/terrain/Terrain.h"
#include "game/weather/WeatherGlobals.h"
#include "game/world/CollisionQuery.h"
#include "game/world/GameModule.h"
#include "graphics/DisplayState.h"
#include "graphics/Material.h"
#include "graphics/Renderer.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/scene3d/Scene3D.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"
#include "math/Plane.h"

#include <cfloat>
#include <cmath>
#include <cstring>
#include <new>

namespace {

const int32 kAppErrAssert = static_cast<int32>(0x88762715);

// Пороги выбора уровня тесселяции
const float kLevelDist1 = 20.0f;
const float kLevelDist2 = 50.0f;
const float kLevelDist3 = 90.0f;

// Константы DrawWetRoadLightReflection
const float kHalf          = 0.5f;
const float kZeroF         = 0.0f;
const float kOneF          = 1.0f;
const float kMinFacing     = 0.1f;
const float kMaxHalfLength = 5.0f;
const float kProbeHalfSpan = 30.0f;
const float kMultiTexWiden = 2.5f;
const float kVScale        = 0.2f;
const float kAtlasColumn   = 0.33333334f;
const float kAlphaScale    = 255.0f;

// Перекрыт ли отрезок статикой: запрос-отрезок (радиус 0, без владельца) через
// TraceObjCollision(root, 4); результат - если взведён бит 0, иначе 0
int ProbeSegmentBlockedByObj(BlockContainer* root, const Vector3* segStart, const Vector3* segEnd, ColPoint* out) {
    out->mMatrix      = gIdentityMatrix;
    out->mSegStart    = *segStart;
    out->mSegEnd      = *segEnd;
    out->mRadius      = 0.0f;
    out->mQueryObject = nullptr;
    const int result  = TraceObjCollision(root, kColQueryGeometry, *out);
    if ((result & kColHit) == 0) {
        return 0;
    }
    return result;
}

} // namespace

// --- BlockReflection ---

// 0x4C87A0 - за один проход по материалам модуля отбираются сразу три имени
BlockReflection::BlockReflection(TheGame* game)
    : BlockGenerator("Reflection") {
    if (game->mForegroundObject) {
        game->mForegroundObject->AddBlock(0, this);
    }

    mTrucksModule   = game->FindGameModule("trucks");
    mMaterialRefl3  = nullptr;
    mMaterialRefl32 = nullptr;

    // Без "effect_ReflNoise" в модуле ниже разыменовывается NULL; в trucks.res материал есть
    Material* noise = nullptr;

    // Три независимых проверки на каждой итерации
    const uint32 count = static_cast<uint32>(mTrucksModule->mMaterialCount);
    for (uint32 i = 0; i < count; ++i) {
        Material* const material = &mTrucksModule->mMaterials[i];
        // Регистр имён именно такой, сравнение регистрозависимое
        if (!strcmp(material->mName, "effect_Refl3")) {
            mMaterialRefl3 = material;
        }
        if (!strcmp(material->mName, "effect_Refl32")) {
            mMaterialRefl32 = material;
        }
        if (!strcmp(material->mName, "effect_ReflNoise")) {
            noise = material;
        }
    }

    // Ошибка только логируется: при ненайденном материале правки флагов ниже разыменовывают NULL
    if (!mMaterialRefl3 || !mMaterialRefl32 || !noise) {
        KingReportError(kAppErrAssert, " File = %s, Line = #%ld, Date = %s ", "C:\\Nek\\VRAPPLVS\\TRUCK\\aeffects.cpp", 5385, "Dec  4 2007");
    }

    mMaterialRefl3->mFlags &= ~MATERIAL_NOZ;
    mMaterialRefl3->mFlags |= MATERIAL_NOZWRITE | MATERIAL_HAS_ITX;
    noise->mFlags |= MATERIAL_HAS_ITX;
    mMaterialRefl32->mFlags &= ~MATERIAL_NOZ;
    mMaterialRefl32->mFlags |= MATERIAL_NOZWRITE;
    gScene3D.InvalidateMaterials();
}

// 0x4C89F0
BlockReflection::~BlockReflection() {
    BlockBase::Remove();
}

// 0x4C8A50 - без отражений render-состояния не трогаются, возврат 0. Очередь кадра рисует
// только главный вид: кабина, зеркала и виды вне кадра её не видят
int BlockReflection::Render(int renderFlags, Renderer* renderer) {
    if (mReflections.empty() || gFrameRenderer.GetView() != FrameView::Main || renderer->IsSideEffectFree()) {
        return 0;
    }

    // Материал у батча один на все отражения
    renderer->SetupFromGameModule(mTrucksModule);
    scene3d::MaterialDesc material;
    if (renderer->DescribeMaterial(mMaterialRefl3, 0, &material)) {
        for (auto it = mReflections.rbegin(); it != mReflections.rend(); ++it) {
            (*it)->Draw(material);
        }
    }

    // Модуль рендерера восстанавливается на модуль самого блока, а не на trucks
    renderer->SetupFromGameModule(mModule);
    return 1;
}

// 0x4C8B30 - records - привязки "у фары"/"у дальнего конца", tri - три вершины треугольника
int BlockReflection::AddReflection(ColPoint* records, uint32 recordCount, ReflectionVertex* tri, const PoseInterpolation::Anchor& anchor) {
    if (mReflections.size() >= kMaxReflections) {
        WriteDebugWarning("Reflection stack overflow", 0);
        return 0;
    }

    // Дистанция до камеры считается от первой вершины треугольника
    const Vector3& camPos = gViewerInstance->mCameraWorldMatrix.pos;
    const double dist     = (tri->pos - camPos).Length();

    // Уровни: NaN - level 2 на первом же сравнении. Дальше 90 м снова строится
    // самая подробная сетка
    uint32 level = 2;
    if (dist >= kLevelDist1) {
        if (dist >= kLevelDist2) {
            if (!(dist >= kLevelDist3)) {
                level = 0;
            }
        } else {
            level = 1;
        }
    }

    auto item       = std::make_unique<ReflectionItem>();
    const int built = item->Build(records, recordCount, tri, level);
    if (built != 0) {
        item->mAnchor = anchor;
        mReflections.push_back(std::move(item));
    }
    return built;
}

// 0x4C8C50 - по позиции и направлению фары строит на мокрой дороге трапецию блика
// и отдаёт её двумя треугольниками в AddReflection. Позиция и курс камеры - double,
// округляются до float покомпонентно. Гейт "фара смотрит в камеру" сравнивает
// неокруглённое скалярное произведение, а делится округлённое. Цвет - усечение к нулю,
// альфа в старшем байте. hint разыменовывается без проверки на null
void DrawWetRoadLightReflection(const Vector3* lampPos, float vBase, float width, const Vector3* lampDir, int32 texColumn, BlockContainer* root, const ColPoint* hint, const PoseInterpolation::Anchor& anchor) {
    if (root == nullptr) {
        return;
    }
    // Гейт качества "блики мокрой дороги"
    if (!(gWetRoadReflectionEnabled >= kHalf)) {
        return;
    }

    const float halfWidth = width * kHalf;

    const Vector3 camPos  = gTheGamePtr->mViewPos.ToVector3();
    const Vector3 viewDir = (camPos - *lampPos).Normalized();

    // Боковая ось блика в экранном смысле
    const Vector3 beamSide = viewDir.Cross(gWorldUp);

    // Боковая ось блика в мире (перпендикуляр к лучу фары)
    const Vector3 lampSide = lampDir->Cross(gWorldUp);

    // Скаляр "фара смотрит в камеру"; сравнивается неокруглённое значение
    const double facing = lampDir->DotD(viewDir);
    const float facingF = static_cast<float>(facing);
    if (!(facing > kMinFacing)) {
        return;
    }

    // Курс камеры -> плоское направление взгляда
    const Matrix yaw = Matrix::RotationZ(static_cast<float>(gTheGamePtr->mYawCurrent));
    const Vector3 flatLamp {lampDir->x, lampDir->y, kZeroF};
    Vector3 flatView = yaw.TransformPoint(gWorldFront);
    flatView.z       = kZeroF;

    const Vector3 nLamp = flatLamp.Normalized();
    const Vector3 nView = flatView.Normalized();
    // Из него читается только z - наклон блика по V
    const Vector3 lampTilt = nView.Cross(nLamp);

    // Прозрачность блика = скаляр * интенсивность дождя
    const float alpha = facingF * gTaskWeather->mRainIntensity;

    const double halfDist = (*lampPos - camPos).Length() * kHalf;
    // Потолок только при упорядоченном >: NaN проходит насквозь
    const float halfLength = (halfDist > kMaxHalfLength)
                                 ? kMaxHalfLength
                                 : static_cast<float>(halfDist);

    Vector3 bottom = *lampPos + viewDir * halfLength;
    Vector3 top    = *lampPos;

    // hint без проверки на null; NaN в координате считается нулём
    const ColPoint* attach = hint;
    if (!(hint->mHitPoint.z < kZeroF || hint->mHitPoint.z > kZeroF) && !(hint->mHitPoint.x < kZeroF || hint->mHitPoint.x > kZeroF) && !(hint->mHitPoint.y < kZeroF || hint->mHitPoint.y > kZeroF)) {
        attach = nullptr;
    }

    ColPoint records[2];

    if (attach != nullptr) {
        std::memcpy(&records[0], attach, sizeof(ColPoint));
    } else {
        // Вертикальный зонд +-30 м вокруг фары
        const Vector3 span    = gWorldUp * kProbeHalfSpan;
        Vector3 probeLowCopy  = *lampPos - span;
        Vector3 probeHighCopy = span + *lampPos;

        if (ProbeSceneSegment(root, &probeHighCopy, &probeLowCopy, &records[0]) == 0) {
            return;
        }
    }

    // Комната отрезка "фара -> дальний конец". Непустая строка перехода - отрезок упёрся
    // в стык комнат, кадр пропускается целиком
    char transition[256];
    transition[0]         = 0;
    BlockRoom* const room = FindRoomForSegment(root, &top, &bottom, transition);
    if (transition[0] != 0) {
        return;
    }

    // Тот же вертикальный зонд у дальнего конца, но уже внутри найденной комнаты
    const Vector3 span3 = gWorldUp * kProbeHalfSpan;
    Vector3 farLowCopy  = bottom - span3;
    Vector3 farHighCopy = span3 + bottom;

    if (ProbeSceneSegment(room, &farHighCopy, &farLowCopy, &records[1]) == 0) {
        return;
    }

    // Не перекрыт ли путь "фара -> дальняя точка" статикой. Комната совпала с корнем -
    // хватает одной пробы, разошлась - проверяются обе
    ColPoint blocker;
    if (static_cast<BlockContainer*>(room) != root) {
        Vector3 segStart = *lampPos;
        Vector3 segEnd   = records[1].mHitPoint;
        if (ProbeSegmentBlockedByObj(room, &segStart, &segEnd, &blocker) != 0) {
            return;
        }
        if (ProbeSegmentBlockedByObj(root, &segStart, &segEnd, &blocker) != 0) {
            return;
        }
    } else {
        Vector3 segStart = *lampPos;
        Vector3 segEnd   = records[1].mHitPoint;
        if (ProbeSegmentBlockedByObj(room, &segStart, &segEnd, &blocker) != 0) {
            return;
        }
    }

    // Обе высоты подтянуты к найденной поверхности; x/y остаются исходными
    bottom.z = records[1].mHitPoint.z;
    top.z    = records[0].mHitPoint.z;

    Vector3 corner0;
    Vector3 corner1;
    Vector3 corner2;

    // Полуширина у фары: чем острее угол к камере, тем шире полка
    double nearWiden = (kOneF * static_cast<double>(halfWidth)) / static_cast<double>(facingF);
    float farWiden   = kOneF * halfWidth;
    // Наклон блика по V
    const float tilt = -(lampTilt.z * halfWidth);
    nearWiden        = nearWiden * kMultiTexWiden;
    farWiden         = static_cast<float>(static_cast<double>(farWiden) * kMultiTexWiden);

    const float vNearBase = vBase * kVScale;
    // Дальняя V: сумма округляется до float один раз
    const float vFar = static_cast<float>(
        (static_cast<double>(halfLength) + vBase) * static_cast<double>(kVScale));
    // U левой колонки атласа
    const float uLeft  = static_cast<float>(static_cast<double>(texColumn) * kAtlasColumn);
    const float uRight = static_cast<float>(
        (static_cast<double>(texColumn) + kOneF) * static_cast<double>(kAtlasColumn));

    // Боковая полка у фары
    const Vector3 nearOffset = lampSide * static_cast<float>(nearWiden);
    corner0                  = top - nearOffset;
    corner1                  = nearOffset + top;
    const Vector3 along      = viewDir * halfLength;
    const Vector3 farSide    = beamSide * farWiden;
    corner2                  = (top - farSide) + along;

    // Цвет: альфа в старшем байте, RGB - единицы; усечение к нулю
    const int32 alphaByte = static_cast<int32>(static_cast<double>(alpha) * kAlphaScale);
    const uint32 color    = (static_cast<uint32>(alphaByte) << 24) | 0x00FFFFFFu;

    // Первый треугольник трапеции
    ReflectionVertex tri[3];
    tri[0].pos   = corner0;
    tri[0].color = color;
    tri[0].tu0   = uLeft;
    tri[0].tv0   = kZeroF;
    tri[0].tu1   = kZeroF;
    tri[0].tv1   = vNearBase - tilt;

    // Ближняя V (её читает второй треугольник)
    const float vNear = vNearBase + tilt;
    tri[1].pos        = corner1;
    tri[1].color      = color;
    tri[1].tu0        = uRight;
    tri[1].tv0        = kZeroF;
    tri[1].tu1        = kOneF;
    tri[1].tv1        = vNear;

    tri[2].Set(corner2, color, uLeft, kOneF, kZeroF, vFar);

    gBlockReflection->AddReflection(&records[0], 2, &tri[0], anchor);

    // Второй треугольник
    corner0 = top + nearOffset;
    corner1 = (top + farSide) + along;
    corner2 = (top - farSide) + along;

    tri[0].Set(corner0, color, uRight, kZeroF, kOneF, vNear);
    tri[1].Set(corner1, color, uRight, kOneF, kOneF, vFar);
    tri[2].Set(corner2, color, uLeft, kOneF, kZeroF, vFar);

    gBlockReflection->AddReflection(&records[0], 2, &tri[0], anchor);
}
