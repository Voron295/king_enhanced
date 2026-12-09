#include "game/vehicle/Vehicle.h"

#include "core/GameClock.h"
#include "core/Log.h"
#include "debug/LightCapture.h"
#include "game/ai/Player.h"
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockLamp.h"
#include "game/blocks/BlockRef.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/BlockSpace.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/core/TheGame.h"
#include "game/effects/AEffects.h"
#include "game/effects/EffectSettings.h"
#include "game/effects/blasts/LightGlowEffect.h"
#include "game/effects/blasts/LightNoiseEffect.h"
#include "game/effects/blasts/WetReflectionEffect.h"
#include "game/effects/glow/VehLightVolume.h"
#include "game/effects/shadows/ContactShadow.h"
#include "game/items/MovingItem.h"
#include "game/road/PositionId.h"
#include "game/road/Road.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/VehicleNodes.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/copter/VehicleCopterData.h"
#include "game/vehicle/tech/TechData.h"
#include "game/vehicle/tech/TechDataLoader.h"
#include "game/vehicle/wear/VehicleWearRecord.h"
#include "game/weather/WeatherGlobals.h"
#include "game/world/CollisionQuery.h"
#include "game/world/Room.h"
#include "game/world/ShadowViews.h"
#include "graphics/GfxSurface.h"
#include "graphics/MirrorObj.h"
#include "graphics/Mirrors.h"
#include "graphics/Renderer.h"
#include "graphics/TreeLampGrid.h"
#include "graphics/frame/DeferredRenderer.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/frame/HeadlightSettings.h"
#include "graphics/frame/ReflectionSettings.h"
#include "graphics/frame/VehicleLight.h"
#include "math/EngineAxes.h"
#include "math/Vector4.h"
#include "ui/menu/MenuControls.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <stddef.h>

namespace {

// Точка стоп-сигнала и заднего хода - за стеклом фонаря на этом расстоянии вдоль оси света, м
constexpr float kTailLightOffset = 0.1f;

// Экранная проекция точки дев-оверлея: c - точка в системе полной матрицы
// рендерера, глубина по y.
bool ProjectToScreen(const Vector3& c, const GfxSurface* surface, int32& sx, int32& sy) {
    // NaN и c.y <= 1 - мимо
    if (!(c.y > 1.0f)) {
        return false;
    }
    const int32 w = surface->mWidth;
    const int32 h = surface->mHeight;
    sx            = (int32)((double)c.x / c.y * w * 0.5f + w / 2);
    sy            = (int32)((double)(h / 2) - (double)c.z / c.y * h * 0.5f);
    return true;
}

// Крест и косой крест 8x8 вокруг (x, y).
void DrawMarker(GfxSurface* surface, int32 x, int32 y, int32 crossColor, int32 diagColor) {
    DrawLine(surface, x, y - 4, x, y + 4, SurfaceColor::Index(static_cast<uint8>(crossColor)));
    DrawLine(surface, x - 4, y, x + 4, y, SurfaceColor::Index(static_cast<uint8>(crossColor)));
    DrawLine(surface, x - 3, y - 3, x + 3, y + 3, SurfaceColor::Index(static_cast<uint8>(diagColor)));
    DrawLine(surface, x + 3, y - 3, x - 3, y + 3, SurfaceColor::Index(static_cast<uint8>(diagColor)));
}

void DrawProjectedMarker(const Vector3& c, GfxSurface* surface, int32 crossColor, int32 diagColor) {
    int32 sx;
    int32 sy;
    if (ProjectToScreen(c, surface, sx, sy)) {
        DrawMarker(surface, sx, sy, crossColor, diagColor);
    }
}

// Пороги дистанции до камеры для трёх эффектов фар.
const float kReflectionMaxDist = 70.0f;
const float kGlowMaxDist       = 500.0f;
const float kNoiseMaxDist      = 100.0f;

int32 QuerySegmentContact(MovingItem* owner, BlockBase* room, const Vector3* from, const Vector3* to, ColPoint* col) {
    return QueryItemSegmentContact(owner, room, from, to, col);
}

// 0x695ED0 - общий буфер отладочных строк aeffects
char gAEffectsMsgBuf[384] = {};

// 0x4CA5A0 - середина передней кромки бокса.
Vector3 FrontEdgeMid(Vehicle* veh) {
    const MovingBox* const task = veh->GetTask();
    return (task->mObstacleRayCorners[0] + task->mObstacleRayCorners[1]) * 0.5f;
}

// 0x4CA550 - комната отрезка; если отрезок упёрся в переход между
// комнатами, остаётся root.
BlockContainer* RoomForSegment(BlockContainer* root, Vector3* top, Vector3* bottom) {
    char transition[256];
    transition[0]         = 0;
    BlockRoom* const room = FindRoomForSegment(root, top, bottom, transition);
    if (transition[0] != 0) {
        return root;
    }
    return room;
}

// 0x4CA640 - видимость пятна фары {центр, радиус} с камеры
// вьювера: 1 вблизи, -1 вне конуса обзора и вне полосы глубины [-15, 150],
// иначе спад к дальней (100..150) либо к ближней (0..-15) границе.
double SpotVisibility(const Vector4& spot) {
    const Matrix& cam      = gViewerInstance->mCameraWorldMatrix;
    const Vector3 camFront = cam.TransformDir(gWorldFront);
    const Vector3 toSpot   = spot.xyz() - cam.TransformPoint(gZeroVector);
    const double dist      = toSpot.Length();
    if (!(dist > 1.0f)) {
        return 1.0f;
    }
    const float depth = toSpot.Dot(camFront);
    const float nearD = depth + spot.w;
    if (!(nearD >= -15.0f)) {
        return -1.0f;
    }
    const float farD = depth - spot.w;
    if (farD > 150.0f) {
        return -1.0f;
    }
    const float distF = (float)dist;
    const double inv  = 1.0 / distF;
    const float invF  = (float)inv;
    const float sinA  = (float)(inv * spot.w);
    // NaN уходит в asin
    if (sinA >= 1.0f) {
        return 1.0f;
    }
    // Угол сферы пятна плюс pi/4 - порог конуса; asin без клампа, аргумент < 1.
    const double cone = std::cos(std::asin((double)sinA) + 0.785398185f);
    double cosView    = (double)depth * invF;
    if (!(depth > 0.0f)) {
        cosView = -cosView;
    }
    if (!(cosView > cone)) {
        return -1.0f;
    }
    double fade;
    if (depth > 0.0f) {
        fade = ((double)farD - 100.0f) / ((double)150.0f - 100.0f);
    } else {
        fade = (double)nearD / -15.0f;
    }
    // NaN - полный свет
    if (fade > 1.0f) {
        return 1.0f - 1.0f;
    }
    if (!(fade >= 0.0f)) {
        return 1.0f - 0.0f;
    }
    return 1.0f - fade;
}

// Пятна фар на земле впереди машины (часть setLampValue): проба сцены вниз в точке
// прицела, пятно второй лампы дальше на шаг пятна. Видимые пятна уходят в
// подсветку деревьев
void ComputeHeadlightSpots(Vehicle* veh, int32 lampCount, float spotStep, Vehicle::HeadlightSpot* spots) {
    MovingBox* const task = veh->GetTask();
    BlockContainer* room  = static_cast<BlockContainer*>(task->GetBlock());
    ColPoint col;
    Vector3 aim    = gWorldFront * 20.0f + FrontEdgeMid(veh);
    Vector3 top    = task->GetPosMatrix().TransformPoint(aim) + gWorldUp * 30.0f;
    Vector3 origin = task->GetPosMatrix().TransformPoint(gZeroVector);
    room           = RoomForSegment(room, &origin, &top);
    Vector3 hitPoint {};
    Vector3 hitNormal {};

    for (int32 i = 0; i < lampCount; ++i) {
        Vector3 probeBottom = task->GetPosMatrix().TransformPoint(aim) - gWorldUp * 30.0f;
        Vector3 probeTop    = task->GetPosMatrix().TransformPoint(aim) + gWorldUp * 30.0f;
        if (ProbeSceneSegment(room, &probeTop, &probeBottom, &col)) {
            hitPoint  = col.mHitPoint;
            hitNormal = col.mHitNormal;
        } else {
            hitNormal = gWorldUp;
            hitPoint  = task->GetPosMatrix().TransformPoint(aim);
        }
        aim                            = gWorldFront * spotStep + aim;
        Vector3 ahead                  = task->GetPosMatrix().TransformPoint(aim) + gWorldUp * 30.0f;
        BlockContainer* const nextRoom = RoomForSegment(room, &hitPoint, &ahead);

        Vector4 spot;
        spot.xyz()          = hitPoint;
        spot.w              = spotStep;
        const double light  = SpotVisibility(spot);
        spots[i].mHitPoint  = hitPoint;
        spots[i].mHitNormal = hitNormal;
        spots[i].mLight     = (float)light;
        if (light > 0.0f && gTreeLampGrid) {
            gTreeLampGrid->AddLamp({spot.x, spot.y, spot.z, spot.w});
        }
        room = nextRoom;
    }
}

// 0x4CA940 ("setLampValue") - лампы-прожекторы фар: mode 0 - погашены,
// 1 - ближний (только lamp), 2 - дальний (обе). Каждая лампа светит в пятно
// на земле впереди машины; пятно второй лампы дальше на шаг пятна.
void SetHeadlightLamps(Vehicle* veh, BlockLamp* lamp, BlockLamp* lamp1, int32 mode) {
    if (!veh) {
        return;
    }
    if (!lamp && !lamp1) {
        return;
    }
    if (lamp) {
        lamp->SetFlag(BlockFlag::Hidden);
    }
    if (lamp1) {
        lamp1->SetFlag(BlockFlag::Hidden);
    }
    // Приоритет в менеджере света: у машины игрока выше.
    int32 priority  = 150;
    int32 priority1 = 140;
    if (veh != gViewerInstance->mAttachedVehicle) {
        if (!(gRemoteHeadlightsEnabled >= 0.5f)) {
            return;
        }
        priority  = 140;
        priority1 = 130;
    }
    if (lamp) {
        lamp->mLight.mPriority = priority;
    }
    if (lamp1) {
        lamp1->mLight.mPriority = priority1;
    }

    int32 beam = mode;
    switch (mode) {
        case Vehicle::kHeadlightsOff:
            return;
        case Vehicle::kHeadlightsLow:
            if (lamp) {
                lamp->ClearFlag(BlockFlag::Hidden);
            }
            break;
        case Vehicle::kHeadlightsHigh:
            if (lamp) {
                lamp->ClearFlag(BlockFlag::Hidden);
            }
            if (lamp1) {
                lamp1->ClearFlag(BlockFlag::Hidden);
            } else {
                beam = Vehicle::kHeadlightsLow;
            }
            break;
        default:
            sprintf(gAEffectsMsgBuf, "setLampValue:: val = %d", mode);
            WriteDebugWarning(gAEffectsMsgBuf, 0);
            return;
    }

    const int32 lampCount   = beam != Vehicle::kHeadlightsLow ? 2 : 1;
    const float halfAngle   = beam == Vehicle::kHeadlightsLow ? 22.5f : 30.0f;
    const float innerCone   = (float)(std::atan2((double)halfAngle * 0.0166666675f, 1.0) * 2.0);
    const double outerDelta = std::atan2((double)halfAngle * 0.0500000007f, 1.0) * 2.0 - innerCone;
    const float spotStep    = (float)(std::tan((outerDelta + innerCone) * 0.5f) * 30.0f);

    MovingBox* const task = veh->GetTask();
    const uint32 frame    = gTheGamePtr->mPreparedFrame;
    if (veh->mHeadlightSpotFrame != frame || veh->mHeadlightSpotCount != lampCount) {
        veh->mHeadlightSpotFrame = frame;
        veh->mHeadlightSpotCount = lampCount;
        ComputeHeadlightSpots(veh, lampCount, spotStep, veh->mHeadlightSpots);
    }

    // При lamp == nullptr и непустой lamp1 обе ветки ниже пишут по нулевому
    // указателю.
    BlockLamp* const lamps[2] = {lamp, lamp1};
    for (int32 i = 0; i < lampCount; ++i) {
        BlockLamp* const l        = lamps[i];
        l->mLight.mOuterConeDelta = (float)outerDelta;
        l->mLight.mInnerCone      = innerCone;
        l->mEmitsLight            = 1;
        l->mHidden                = 1;
        l->mLight.mType           = LightData::kTypeSpot;
        l->mLight.mAttenuation0   = 1.0f;
        l->mLight.mAttenuation1   = 0.0f;
        l->mLight.mAttenuation2   = 0.00111111114f;
        l->mLight.mColorR         = 1.0f;
        l->mLight.mColorG         = 1.0f;
        l->mLight.mColorB         = 1.0f;

        const Vehicle::HeadlightSpot& spot = veh->mHeadlightSpots[i];
        if (spot.mLight > 0.0f) {
            const Matrix body    = task->mBodyMatrix;
            l->mLight.mPosition  = body.TransformPoint(task->GetPoseInverse().TransformPoint(spot.mHitPoint + spot.mHitNormal * 30.0f));
            l->mLight.mDirection = body.TransformDir(task->GetPoseInverse().TransformDir(-spot.mHitNormal));
            l->mLight.mIntensity = spot.mLight;
        } else {
            l->SetFlag(BlockFlag::Hidden);
        }
    }
}

} // namespace

// 0x546CA0
void Vehicle::UpdateLampKeys() {
    const VehicleNodes& nodes = gVehicleNodes[mTechId];
    // kFeatureWear снят - износ задних зон фонари не гасит.
    const bool ignoreWear = (mFeatureFlags & kFeatureWear) == 0;
    auto intact           = [&](int32 zone) {
        return ignoreWear || GetTask()->mWearRecords[zone].mValue == 0;
    };
    BlockRef::SetActiveList(nodes.mStopFaraL, intact(kWearZoneBackLeft) && mIsBraking != 0 ? 1 : 0);
    BlockRef::SetActiveList(nodes.mBackFaraL, intact(kWearZoneBackLeft) && mIsReverseLightOn != 0 ? 1 : 0);
    BlockRef::SetActiveList(nodes.mBackFaraR, intact(kWearZoneBackRight) && mIsReverseLightOn != 0 ? 1 : 0);
    // Левый стоп-сигнал выставляется второй раз, по зоне 6, и первый вызов (по
    // зоне 7) теряется.
    const int32 stopList = intact(kWearZoneBackRight) && mIsBraking != 0 ? 1 : (mIsMarkerLightsOn != 0 ? 2 : 0);
    BlockRef::SetActiveList(nodes.mStopFaraL, stopList);
    BlockRef::SetActiveList(nodes.mStopFaraR, stopList);
    for (int32 i = 0; i < 4; ++i) {
        BlockRef::SetActiveList(nodes.mGlowKey[i], mIsMarkerLightsOn != 0 ? 1 : 0);
    }
    BlockRef::SetActiveList(nodes.mGlowFLKey, 0);
    BlockRef::SetActiveList(nodes.mGlowFRKey, 0);
    BlockRef::SetActiveList(mHeadLightKey, mHeadlightMode != kHeadlightsOff || mIsMarkerLightsOn != 0 ? 1 : 0);
}

bool Vehicle::IsSkippedInPass(const Renderer* renderer) const {
    // Из кабины своя машина не видна, но тень отбрасывает
    if (mCargo.mIsCabView != 0 && renderer->GetPassKind() != Renderer::PassKind::Shadow) {
        return true;
    }
    // Проба окружения стоит в камере за своей машиной: та закрыла бы ей полкуба.
    // Полуприцеп в кубе остаётся: без него отражение мокрой дороги за краем бокса
    // параллакса берёт асфальт под пробой
    return renderer->GetPassKind() == Renderer::PassKind::EnvFace && !gReflectionSettings.probeSelf && IsViewerVehicle();
}

bool Vehicle::IsOutOfView(Renderer* renderer) {
    if (IsSkippedInPass(renderer)) {
        return true;
    }
    // Мигалка вертолёта шагает в его Render
    if (mCarClass == kTechClassHelicopters) {
        return false;
    }
    return IsModelOutOfView(renderer);
}

// 0x546FC0
int Vehicle::Render(int renderFlags, Renderer* renderer) {
    if (IsSkippedInPass(renderer)) {
        return 0;
    }

    MovingBox* const task = GetTask();

    int32 testList = 0;
    if (gConfBolvanShow > 1) {
        if (mVehinMode != kVehinCarV || mCarData == nullptr) {
            testList = 4;
        } else if (IsAtRest()) {
            testList = 3;
        } else if (mCarData->mVehinState == CarVBase::kVehinStateSimple) {
            testList = 2;
        } else if (mCarData->mVehinState == CarVBase::kVehinStateSolver && task->mIsViewerAttached == 0) {
            testList = 1;
        }
    }
    const VehicleNodes& nodes = gVehicleNodes[mTechId];
    BlockRef::SetActiveList(nodes.mTestKey, testList);

    if (mCarClass == kTechClassHelicopters) {
        if (mCopter) {
            static_cast<VehicleCopterData*>(mCopter)->UpdateLights();
        }
        return BlockAnmObj::Render(renderFlags, renderer);
    }

    static_cast<BlockAnmObj*>(task->mAttachBlock)->mRenderPass = mCarClassSlot;
    UpdateLampKeys();

    for (int32 i = 0; i < mNumWheelSlots; ++i) {
        if (mWheelSpace[i]) {
            SetBlockSpaceMatrix(mWheelSpace[i], BlockSpace::kMatrixSet, &mWheelMatrices[i]);
        }
    }
    for (int32 i = 0; i < mNumWheels; ++i) {
        BlockRef::SetActiveList(nodes.mDamageWheelKey[i], mDamageLevels[17 + i]);
    }
    BlockRef::SetActiveList(mHornKey, mResponseCurves[Vehicle::kCurveHorn].mIndex != 0 ? 1 : 0);

    Matrix booth = Matrix::RotationX(mCabRoll) * Matrix::RotationY(mCabPitch) * nodes.mBoothMatrix;
    SetBlockSpaceMatrix(nodes.mBoothSpace, BlockSpace::kMatrixSet, &booth);

    if (mIsSirenGlowOn != 0) {
        BlockRef::SetActiveList(nodes.mCopSirenKey, 1);
        int32 light = (int32)((double)mSirenPhase * 0.954929658551372 + 1.0);
        if (light == 7) {
            light = 1;
        }
        BlockRef::SetActiveList(nodes.mCopLightKey, light);
        Matrix red = Matrix::RotationZ(mSirenPhaseSigned + mSirenPhaseSigned) * Matrix::Translation(nodes.mClRedPos.x, nodes.mClRedPos.y, nodes.mClRedPos.z);
        SetBlockSpaceMatrix(nodes.mClRedSpace, BlockSpace::kMatrixSet, &red);
        Matrix blue = Matrix::RotationZ(mSirenPhaseSigned + mSirenPhaseSigned) * Matrix::Translation(nodes.mClBluePos.x, nodes.mClBluePos.y, nodes.mClBluePos.z);
        SetBlockSpaceMatrix(nodes.mClBlueSpace, BlockSpace::kMatrixSet, &blue);
    } else {
        BlockRef::SetActiveList(nodes.mCopSirenKey, 0);
        BlockRef::SetActiveList(nodes.mCopLightKey, 0);
    }

    const int32 techId = mTechId;
    if (techId >= gTechClassFirst[1] && techId < gTechClassFirst[2] && mPlayerId != gPlayersPool.end()) {
        BlockRef::SetActiveList(nodes.mIconKey, GetPlayerCompanyLogoSlot(mPlayerId) + 1);
    } else if (techId < gTechClassFirstSemiTrailers || techId >= gTechClassFirstTrailers || (mCarData != nullptr && mCarData->mCabState.mHitchMode != CarVCabState::kHitchSaddleWheel)) {
        // У полуприцепа без Car_V иконка не сбрасывается.
        BlockRef::SetActiveList(nodes.mIconKey, 0);
    }

    const int result = MovingBox::Render(renderFlags, renderer);

    if (gConfBolvanShow > 1 && mCarData != nullptr && !renderer->IsSideEffectFree()) {
        Renderer* const view   = gViewProvider->mRenderer;
        GfxSurface* const surf = view->mSurface;
        const Matrix full      = view->mFullMatrixStack[view->mFullMatrixTop];
        if (gConfBolvanShow == 3) {
            for (int32 i = 0; i < mNumWheels; ++i) {
                DrawProjectedMarker(full.TransformPoint(mCarData->mCurrentWheelWorldPos[i]), surf, 0, 4);
            }
        }
        if (mTechId >= gTechClassFirst[2] && mTechId < gTechClassFirstSemiTrailers) {
            const Vector3 saddle = task->mPosMatrixA.TransformPoint(task->mBodyMatrixInv.TransformPoint(gTechData[mTechId].mLowSaddle));
            DrawProjectedMarker(full.TransformPoint(saddle), surf, 5, 4);
        }
        if (mTechId >= gTechClassFirstSemiTrailers && mTechId < gTechClassFirstTrailers) {
            const Vector3 saddle = task->mPosMatrixA.TransformPoint(task->mBodyMatrixInv.TransformPoint(gTechData[mTechId].mTopSaddle));
            DrawProjectedMarker(full.TransformPoint(saddle), surf, 6, 7);
        }

        PositionId roadPos;
        BlockBase* roadRoom;
        FindRoadRoomBlock(task->GetBlock()->mName, &task->mPosMatrixA.pos, &roadRoom, &roadPos, 0);
        if (roadRoom) {
            const Vector3 p = GetCoordinatesByPosId(roadPos);
            int32 sx;
            int32 sy;
            if (ProjectToScreen(full.TransformPoint(p), surf, sx, sy)) {
                const Matrix& cam = gCameraMatrixInv;
                const double camY = (double)cam.up.y * p.z + (double)cam.front.y * p.y + (double)cam.right.y * p.x + cam.pos.y;
                const int32 r     = (int32)(60.0f / (std::fabs(camY) + 1.0f) + 1.0f);
                const int32 xl    = sx - r;
                const int32 xr    = sx + r;
                const int32 yt    = sy - r;
                const int32 yb    = sy + r;
                DrawLine(surf, xl, yt, xr, yt, SurfaceColor::Index(6));
                DrawLine(surf, xl, yb, xr, yb, SurfaceColor::Index(6));
                DrawLine(surf, xl, yt, xl, yb, SurfaceColor::Index(6));
                DrawLine(surf, xr, yt, xr, yb, SurfaceColor::Index(6));
                DrawLine(surf, xl, yt, xr, yb, SurfaceColor::Index(7));
                DrawLine(surf, xr, yt, xl, yb, SurfaceColor::Index(7));
            }
        }
    }

    return result;
}

// 0x5528D0
void Vehicle::BuildShadowAndLightFlares() {
    if (mCargo.mIsCabView != 0) {
        return;
    }
    MovingBox* const task = GetTask();
    const Matrix& pose    = task->mPosMatrixA;
    const Matrix& body    = task->mBodyMatrixInv;
    const float extentZ   = gTechData[mTechId].mBodyExtentZ;

    ColPoint contacts[8];
    for (ColPoint& c : contacts) {
        c.mHitPoint       = gZeroVector;
        c.mHitNormal      = gWorldUp;
        c.mHitShapeParams = nullptr;
        c.mHitShapeData   = nullptr;
    }
    Vector3 corners[4];
    for (int32 i = 0; i < 4; ++i) {
        corners[i] = pose.TransformPoint(task->mObstacleRayCorners[i]);
    }

    auto isRemoteState = [] {
        const int32 netMode = gMenuControls->GetMultiplayerMode();
        return gMenuControls->GetRecordPlayState() > kRecordOn || netMode == 1 || netMode == 2;
    };
    if (task->mIsGuest != 0 && isRemoteState()) {
        if ((mFeatureFlags & kFeatureContactShadow) != 0 && mCarClass != kTechClassHelicopters && pose.up.z > 0.5) {
            // Контакт опоры i пишется в слот i, а передаётся только число опор:
            // при дырявой маске в счёт попадают пустые слоты.
            int32 count      = 0;
            const int32 mask = mNetVehIn.mContactMask;
            for (int32 i = 0; i < 4; ++i) {
                if ((mask & (1 << i)) != 0) {
                    contacts[i].mHitPoint  = pose.TransformPoint(body.TransformPoint(mNetVehIn.mContactPoints[i]));
                    contacts[i].mHitNormal = pose.TransformDir(body.TransformDir(mNetVehIn.mContactNormals[i]));
                    ++count;
                }
            }
            RenderRemoteContactShadow(contacts, count, corners, extentZ, 0);
        }
    } else if (mVehinMode == kVehinCarV && mCarData != nullptr && (mFeatureFlags & kFeatureContactShadow) != 0) {
        CarVBase* const car    = mCarData;
        const Vector3 toViewer = gViewerInstance->mCameraWorldMatrix.pos - pose.pos;
        int32 count            = 0;
        // NaN крена уходит в пробу лучом
        if (car->mSaddleOverload != 0 || !(pose.up.z >= 0.5)) {
            const Vector3 base = pose.TransformPoint(body.pos - gWorldUp * body.pos.z);
            Vector3 top        = base + gWorldUp * 10.0f;
            Vector3 bottom     = base - gWorldUp * 5.0f;
            ColPoint hit;
            BlockRoom* const room = ResolveRoomForBoxSegment(static_cast<BlockContainer*>(task->mBlockA), &pose.pos, &top);
            if ((QuerySegmentContact(task, room, &top, &bottom, &hit) & kColHit) != 0 && hit.mHitOwner == nullptr) {
                contacts[0] = hit;
                count       = 1;
            }
        } else if (car->mVehinState == CarVBase::kVehinStateSolver && !(toViewer.LengthSq() > 1000.0f)) {
            for (int32 i = 0; i < car->mCurrentWheelsCount; ++i) {
                const WheelContact& w = car->mCurrentWheels[i];
                if (w.mHasContact != 0 && w.mContactPending == 0) {
                    contacts[count] = w.mStoredHit;
                    ++count;
                }
            }
            // задним ходом и при NaN - задние колёса
        } else if (!(car->mCurrentForwardSpeed >= 0.0f)) {
            if (car->mCurrentWheelsCount >= 3 && car->mCurrentWheels[2].mHasContact != 0 && car->mCurrentWheels[2].mContactPending == 0) {
                contacts[count] = car->mCurrentWheels[2].mStoredHit;
                ++count;
            }
            if (car->mCurrentWheelsCount >= 4 && car->mCurrentWheels[3].mHasContact != 0 && car->mCurrentWheels[3].mContactPending == 0) {
                contacts[count] = car->mCurrentWheels[3].mStoredHit;
                ++count;
            }
        } else {
            if (car->mCurrentWheels[0].mHasContact != 0 && car->mCurrentWheels[0].mContactPending == 0) {
                contacts[count] = car->mCurrentWheels[0].mStoredHit;
                ++count;
            }
            if (car->mCurrentWheels[1].mHasContact != 0 && car->mCurrentWheels[1].mContactPending == 0) {
                contacts[count] = car->mCurrentWheels[1].mStoredHit;
                ++count;
            }
        }
        RenderContactShadow(contacts, count, corners, extentZ, 0, gViewerInstance->mCameraWorldMatrix.pos);
    }

    const double dayTime = gTaskWeather->mDayTime;
    // NaN времени суток - ночь
    const bool night     = dayTime > 22.0f || !(dayTime >= 5.0f);
    const bool wet       = gTaskWeather->mRainIntensity > 0.2;
    const double camDist = (gCameraPos - pose.pos).Length();
    const float camDistF = (float)camDist;
    float maxDist        = kReflectionMaxDist > kGlowMaxDist ? kReflectionMaxDist : kGlowMaxDist;
    if (!(maxDist > kNoiseMaxDist)) {
        maxDist = kNoiseMaxDist;
    }
    // NaN дистанции проходит
    if (camDist >= maxDist) {
        return;
    }
    if (!wet && !night) {
        return;
    }
    if (gEffectsFrozen) {
        return;
    }

    ColPoint col;
    col.mRoomBlock           = nullptr;
    col.mHitShapeData        = nullptr;
    col.mHitOwner            = nullptr;
    col.mHitShapeParams      = nullptr;
    col.mMatrix              = gIdentityMatrix;
    col.mHitPoint            = gZeroVector;
    col.mHitNormal           = gZeroVector;
    const ColPoint noContact = col;

    const TechData& tech                = gTechData[mTechId];
    const VehicleWearRecord* const wear = task->mWearRecords;
    Vector3 dir                         = pose.TransformDir(gWorldFront);
    for (int32 lamp = 0; lamp < 4; ++lamp) {
        // Контакт и корень пробы фары берутся у колеса той же точки подвески.
        BlockContainer* probeRoot;
        if (mNetVehIn.mSupportOnSolid[lamp] == 0) {
            col       = noContact;
            probeRoot = static_cast<BlockContainer*>(task->mBlockA);
        } else {
            CarVBase* const car = mCarData;
            if (car) {
                col = car->mCurrentWheels[mWheelIndexMap[lamp]].mStoredHit;
            } else {
                // Остальные поля col остаются от прошлой фары.
                col.mHitPoint  = mNetVehIn.mContactPoints[lamp];
                col.mHitNormal = mNetVehIn.mContactNormals[lamp];
            }
            if (car) {
                probeRoot = static_cast<BlockContainer*>(car->mCurrentWheels[mWheelIndexMap[lamp]].mProbeRoot);
            } else {
                probeRoot = ResolveRoomForBoxSegment(static_cast<BlockContainer*>(task->mBlockA), &pose.pos, &col.mHitPoint);
            }
        }
        if (!probeRoot) {
            WriteLogError("showNic(): LampRoom==NULL");
        }

        // Огни фары в системе бокса: позиция, вид kLamp*, размер.
        Vector3 lightPos[3] = {};
        int32 lightKind[3];
        float lightSize[3];
        int32 lightCount = 0;
        // Огонь виден, только если камера перед ним.
        auto facesCamera = [&](const Vector3& local) {
            return (gCameraPos - pose.TransformPoint(local)).DotD(dir) > 0.0;
        };
        // Задние огни фар 2 и 3: задний ход, затем стоп-сигнал либо габарит.
        auto addRearLights = [&](const Vector3& reverseLight, const Vector3& stopLight) {
            if (mIsReverseLightOn != 0) {
                lightPos[0]  = body.TransformPoint(reverseLight);
                lightKind[0] = kLampReverse;
                lightSize[0] = tech.mFaraWidth.z;
                lightCount   = 1;
            }
            if (mIsBraking != 0) {
                lightPos[lightCount]  = body.TransformPoint(stopLight);
                lightKind[lightCount] = kLampStop;
                lightSize[lightCount] = (float)(tech.mFaraWidth.y * 1.5);
                ++lightCount;
            } else if (mIsMarkerLightsOn != 0) {
                lightPos[lightCount]  = body.TransformPoint(stopLight);
                lightKind[lightCount] = kLampStop;
                lightSize[lightCount] = tech.mFaraWidth.y;
                ++lightCount;
            }
        };
        switch (lamp) {
            case 0:
                dir = pose.TransformDir(tech.mFaraDir0);
                if (wear[3].mValue == 0 && mHeadlightMode != kHeadlightsOff) {
                    lightPos[0] = body.TransformPoint(tech.mHeadlight[0]);
                    if (facesCamera(lightPos[0])) {
                        lightKind[0] = kLampHead;
                        lightSize[0] = tech.mFaraWidth.x;
                        lightCount   = 1;
                    }
                }
                break;
            case 1:
                dir = pose.TransformDir(Vector3 {-tech.mFaraDir0.x, tech.mFaraDir0.y, tech.mFaraDir0.z});
                if (wear[2].mValue == 0 && mHeadlightMode != kHeadlightsOff) {
                    lightPos[0] = body.TransformPoint(tech.mHeadlight[1]);
                    if (facesCamera(lightPos[0])) {
                        lightKind[0] = kLampHead;
                        lightSize[0] = tech.mFaraWidth.x;
                        lightCount   = 1;
                    }
                }
                break;
            case 2:
                dir = pose.TransformDir(Vector3 {-tech.mFaraDir1.x, tech.mFaraDir1.y, tech.mFaraDir1.z});
                if (wear[7].mValue == 0 && facesCamera(body.TransformPoint(tech.mHeadlight[4]))) {
                    addRearLights(tech.mHeadlight[4], tech.mHeadlight[2]);
                }
                break;
            default:
                dir = pose.TransformDir(tech.mFaraDir1);
                if (wear[6].mValue == 0 && facesCamera(body.TransformPoint(tech.mHeadlight[5]))) {
                    addRearLights(tech.mHeadlight[5], tech.mHeadlight[3]);
                }
                break;
        }

        for (int32 j = 0; j < lightCount; ++j) {
            const Vector3 prevPos = task->mPrevPosMatrix.TransformPoint(lightPos[j]);
            const Vector3 curPos  = pose.TransformPoint(lightPos[j]);
            // Сдвиг огня поперёк луча зрения за кадр (середины отрезков
            // "огонь - камера" прошлого и текущего кадра).
            const Vector3 prevMid = (prevPos + gCameraMatrixPrev.pos) * 0.5f;
            const Vector3 curMid  = (curPos + gCameraPos) * 0.5f;
            const Vector3 axis    = mCarData != nullptr ? mCarData->mCurrentMovingZVector : gWorldUp;
            const Vector3 side    = axis.Cross(curPos - gCameraPos).Cross(axis).Normalized();
            const float shift     = (float)(prevMid - curMid).DotD(side);
            if (j == 0) {
                const double speed         = std::sqrt(task->mVelocity.DotD(task->mVelocity));
                mLampReflectionPhase[lamp] = std::fmod((3.5 / (speed + 5.0f) + 0.3) * shift + mLampReflectionPhase[lamp], (double)gVehicleRandRange);
            }
            // У всех трёх порогов NaN дистанции проходит.
            if (wet && !(camDistF >= kReflectionMaxDist)) {
                WetReflectionEffect::Queue(&curPos, (float)mLampReflectionPhase[lamp], lightSize[j], &dir, lightKind[j], probeRoot, &col);
            }
            if (!(camDistF >= kGlowMaxDist)) {
                LightGlowEffect::Queue(&curPos, &dir, lightSize[j], &col, lightKind[j]);
            }
            if (!(camDistF >= kNoiseMaxDist)) {
                LightNoiseEffect::Queue(this, &curPos, &dir, j + 10 * lamp, lightKind[j]);
            }
        }
    }
}

namespace {

// Пирамида вида наблюдателя комнаты
struct ViewPyramid {
    Matrix mCamera;
    float mTanX;
    float mTanY;
    float mFar;
};

ViewPyramid PyramidOf(Room* room, double farPlane) {
    ViewPyramid pyramid;
    pyramid.mCamera = gIdentityMatrix;
    room->GetSpace()->GetMatrix(pyramid.mCamera);
    pyramid.mTanX = room->GetViewScaleX() * 0.5f;
    pyramid.mTanY = room->GetViewScaleY() * 0.5f;
    pyramid.mFar  = static_cast<float>(farPlane);
    return pyramid;
}

bool SphereInPyramid(const ViewPyramid& pyramid, const Vector3& center, float radius) {
    const Vector3 d   = center - pyramid.mCamera.pos;
    const float depth = d.Dot(pyramid.mCamera.front);
    if (depth + radius < 0.0f || depth - radius > pyramid.mFar) {
        return false;
    }
    const float inside  = std::max(depth, 0.0f);
    const float spreadX = radius * std::sqrt(1.0f + pyramid.mTanX * pyramid.mTanX);
    const float spreadY = radius * std::sqrt(1.0f + pyramid.mTanY * pyramid.mTanY);
    return std::fabs(d.Dot(pyramid.mCamera.right)) <= pyramid.mTanX * inside + spreadX && std::fabs(d.Dot(pyramid.mCamera.up)) <= pyramid.mTanY * inside + spreadY;
}

} // namespace

void Vehicle::UpdateGuestWheels() {
    for (ListItem* link = gVehicleListHead; link; link = link->mNext) {
        Vehicle* const veh = VehicleFromLink(link);
        if (veh->mCarClass == kTechClassHelicopters || veh->GetTask()->mIsGuest == 0) {
            continue;
        }
        const VehicleNodes& nodes = gVehicleNodes[veh->mTechId];
        const NetVehIn& net       = veh->mNetVehIn;
        for (int32 i = 0; i < veh->mNumWheelSlots; ++i) {
            Matrix& wheel = veh->mWheelMatrices[i];
            wheel         = Matrix::RotationX(net.mWheelSpinAngle[i]);
            if (i < 2) {
                const float steer = (float)((double)net.mSteerByte * gSteerLimit * 0.007874015748031496);
                wheel             = wheel * Matrix::RotationZ(steer);
            }
            wheel.pos   = nodes.mWheelMatrix[i].pos;
            wheel.pos.z = (float)((double)wheel.pos.z - (double)net.mSuspTravelByte[i] * veh->mSuspTravelMax[i] * 0.00392156862745098);
        }
    }
}

void Vehicle::UpdateFrameVisibility() {
    ViewPyramid views[2];
    int32 viewCount    = 0;
    views[viewCount++] = PyramidOf(gTheGame->mCurrentRoom, gTheGame->mIniParams->mFarPlane);
    if (gMirrorObj.GetMode() != 0 && gMirrorObj.GetView().side != MirrorSide::None) {
        views[viewCount++] = PyramidOf(gMirrorObj.GetRoom(), gMirrorObj.GetMirrors()->mIniParams->mFarPlane);
    }
    for (ListItem* link = gVehicleListHead; link; link = link->mNext) {
        Vehicle* const veh   = VehicleFromLink(link);
        veh->mVisibleInFrame = 0;
        if (!veh->BlockAnmObj::mSpace) {
            continue;
        }
        Matrix pose;
        veh->BlockAnmObj::mSpace->GetMatrix(pose);
        const Vector3 center = pose.TransformPoint(veh->BlockAnmObj::mPos.center);
        for (int32 i = 0; i < viewCount; ++i) {
            if (SphereInPyramid(views[i], center, veh->BlockAnmObj::mPos.radius)) {
                veh->mVisibleInFrame = 1;
                veh->mDrawnTime      = GetGameTickCount();
                break;
            }
        }
    }
}

void Vehicle::BuildVisibleShadowsAndFlares() {
    for (ListItem* link = gVehicleListHead; link; link = link->mNext) {
        Vehicle* const veh = VehicleFromLink(link);
        if (veh->mVisibleInFrame == 0) {
            continue;
        }
        veh->BuildShadowAndLightFlares();
        // Автопоезд строится целиком: сферу одного из двоих вид может отсечь
        Vehicle* const coupled = veh->GetCoupledVehicle();
        if (coupled && coupled->mVisibleInFrame == 0) {
            coupled->BuildShadowAndLightFlares();
        }
    }
}

void Vehicle::SubmitDeferredLights() {
    if (!gDeferredHeadlightCones || !gFrameRenderer.IsDeferredLighting()) {
        return;
    }
    for (ListItem* link = gVehicleListHead; link; link = link->mNext) {
        VehicleFromLink(link)->AddDeferredLights();
    }
}

// Фары чужих машин - при том же качестве эффектов, что их прожекторы фар в
// forward, стопы и задний ход - всегда, как их ореолы
void Vehicle::AddDeferredLights() {
    if ((mHeadlightMode == kHeadlightsOff && mIsBraking == 0 && mIsReverseLightOn == 0) || !IsInDeferredLightRange()) {
        return;
    }
    const bool player = IsViewerVehicle();
    VehicleLight lights[kMaxLights];
    const int32 count  = GatherLights(HasDeferredBeams() ? mHeadlightMode : kHeadlightsOff, lights);
    const bool capture = gLightCapture.IsCapturing();
    for (int32 i = 0; i < count; ++i) {
        const VehicleLight& light = lights[i];
        const int32 index         = gDeferredRenderer.AddVehicleLight(light);
        if (index >= 0 && (light.mKind == VehicleLight::Kind::LowBeam || light.mKind == VehicleLight::Kind::HighBeam)) {
            gShadowViews.OfferBeam(this, light, index, player);
        }
        if (!capture) {
            continue;
        }
        LightOrigin origin = LightOrigin::VehicleBeam;
        if (light.mKind == VehicleLight::Kind::Stop) {
            origin = LightOrigin::VehicleStop;
        } else if (light.mKind == VehicleLight::Kind::Reverse) {
            origin = LightOrigin::VehicleReverse;
        }
        gLightCapture.RecordVehicleLight(this, origin, light.mName, index, light.mPosition, light.mDirection);
    }
}

bool Vehicle::IsViewerVehicle() const {
    return gViewerInstance && gViewerInstance->mAttachedVehicle == this;
}

bool Vehicle::IsInDeferredLightRange() {
    const float maxDistance = gHeadlightSettings.maxDistance;
    return mCarClass != kTechClassHelicopters && (GetTask()->mPosMatrixA.pos - gCameraPos).LengthSq() <= maxDistance * maxDistance;
}

bool Vehicle::HasDeferredBeams() const {
    return IsViewerVehicle() || gRemoteHeadlightsEnabled >= 0.5f;
}

// Лучи фар требуют ещё и целой середины переда (kWearZoneFrontCenter), у ореолов фар
// этой проверки нет. При одних габаритах лучей нет: габариты дорогу не освещают
int32 Vehicle::GatherLights(int32 beamMode, VehicleLight* out) {
    MovingBox* const task               = GetTask();
    const VehicleWearRecord* const wear = task->mWearRecords;
    if (mCarClass == kTechClassHelicopters || !wear) {
        return 0;
    }
    const Matrix& pose   = task->mPosMatrixA;
    const Matrix& body   = task->mBodyMatrixInv;
    const TechData& tech = gTechData[mTechId];
    const Vector3 up     = pose.TransformDir(gWorldUp);
    const Vector3 right  = pose.TransformDir(gWorldRight);
    int32 count          = 0;
    const auto add       = [&](VehicleLight::Kind kind, uint8 slot, const Vector3& dir, const char* name) {
        const Vector3& point = tech.mHeadlight[slot];
        // Точки огня нет в техданных
        if (point.LengthSq() == 0.0) {
            return;
        }
        const bool front              = kind == VehicleLight::Kind::LowBeam || kind == VehicleLight::Kind::HighBeam;
        const LightPointOffset& shift = front ? gHeadlightSettings.headlightPoint : gHeadlightSettings.tailLightPoint;
        const float outward           = point.x < 0.0f ? -shift.outward : (point.x > 0.0f ? shift.outward : 0.0f);
        const Vector3 source          = point + gWorldRight * outward + gWorldFront * (front ? shift.along : -shift.along) + gWorldUp * shift.up;
        VehicleLight& light           = out[count++];
        light.mKind                   = kind;
        light.mDirection              = pose.TransformDir(dir);
        light.mPosition               = pose.TransformPoint(body.TransformPoint(source));
        if (!front) {
            light.mPosition += light.mDirection.Normalized() * kTailLightOffset;
        }
        light.mUp    = up;
        light.mRight = right;
        light.mName  = name;
        light.mSlot  = slot;
    };
    const Vector3 frontRightDir {-tech.mFaraDir0.x, tech.mFaraDir0.y, tech.mFaraDir0.z};
    const Vector3 rearLeftDir {-tech.mFaraDir1.x, tech.mFaraDir1.y, tech.mFaraDir1.z};
    const bool rearLeft  = wear[kWearZoneBackLeft].mValue == 0;
    const bool rearRight = wear[kWearZoneBackRight].mValue == 0;
    if (beamMode != kHeadlightsOff && wear[kWearZoneFrontCenter].mValue == 0) {
        const VehicleLight::Kind beam = beamMode == kHeadlightsHigh ? VehicleLight::Kind::HighBeam : VehicleLight::Kind::LowBeam;
        if (wear[kWearZoneFrontLeft].mValue == 0) {
            add(beam, 0, tech.mFaraDir0, "фара левая");
        }
        if (wear[kWearZoneFrontRight].mValue == 0) {
            add(beam, 1, frontRightDir, "фара правая");
        }
    }
    if (mIsBraking != 0) {
        if (rearLeft) {
            add(VehicleLight::Kind::Stop, 2, rearLeftDir, "стоп левый");
        }
        if (rearRight) {
            add(VehicleLight::Kind::Stop, 3, tech.mFaraDir1, "стоп правый");
        }
    }
    if (mIsReverseLightOn != 0) {
        if (rearLeft) {
            add(VehicleLight::Kind::Reverse, 4, rearLeftDir, "задний ход левый");
        }
        if (rearRight) {
            add(VehicleLight::Kind::Reverse, 5, tech.mFaraDir1, "задний ход правый");
        }
    }
    return count;
}

// 0x546AF0
int Vehicle::PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) {
    const VehicleNodes& nodes = gVehicleNodes[mTechId];
    if (mIsSirenOn != 0 && GetConditionFactor() > 0.4) {
        BlockRef::SetActiveList(nodes.mCopSirenKey, 1);
        BlockRef::SetActiveList(nodes.mCopLightKey, 1);
    } else {
        mIsSirenOn = 0;
        BlockRef::SetActiveList(nodes.mCopSirenKey, 0);
        BlockRef::SetActiveList(nodes.mCopLightKey, 0);
    }
    MovingBox* const task = GetTask();
    task->ApplyWearRecords();

    BlockLamp* const lamp  = static_cast<BlockLamp*>(nodes.mFaraLamp);
    BlockLamp* const lamp1 = static_cast<BlockLamp*>(nodes.mFaraLamp1);
    if ((lamp || lamp1) && !renderer->IsSideEffectFree()) {
        // Ночью фары горят, пока цела зона 1 и хотя бы одна из зон 2/3.
        const VehicleWearRecord* const wear = task->mWearRecords;
        const bool broken                   = wear[1].mValue != 0 || (wear[2].mValue != 0 && wear[3].mValue != 0);
        SetHeadlightLamps(this, lamp, lamp1, mHeadlightMode != kHeadlightsOff && !broken ? mHeadlightMode : kHeadlightsOff);
    }
    BlockRef::SetActiveList(mHeadLightKey, mHeadlightMode != kHeadlightsOff || mIsMarkerLightsOn != 0 ? 1 : 0);
    return BlockAnmObj::PreRender(renderFlags, nodeMatrix, viewMatrix, renderer);
}
