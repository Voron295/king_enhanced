#include "game/core/CabChan.h"

#include "core/GameApp.h"
#include "core/GameClock.h"
#include "core/Log.h"
#include "core/TruckConfig.h"
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockBase.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRef.h"
#include "game/blocks/BlockSpace.h"
#include "game/blocks/model/BlockModel7.h"
#include "game/blocks/model/MeshVertex.h"
#include "game/core/CabLight.h"
#include "game/core/DashBacklight.h"
#include "game/core/TheGame.h"
#include "game/ovl/OvlBase.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/VehicleNodes.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/tech/TechData.h"
#include "game/vehicle/tech/TechDataLoader.h" // IniGetVector
#include "game/vehicle/wear/VehicleWearRecord.h"
#include "game/weather/WeatherGlobals.h"
#include "game/world/NamedResourceStorage.h"
#include "game/world/Room.h"
#include "game/world/RoomRenderParams.h"
#include "graphics/GfxSurface.h"
#include "graphics/Renderer.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/scene3d/Scene3D.h"
#include "input/InputManager.h"
#include "math/EngineAxes.h"
#include "ui/hud/HudLayout.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

CabChan* gCabChan = nullptr; // 0x696CD0

float gCabViewAngle = 0.0f;  // 0x696D30

int gCabViewAngleReset = 0;  // 0x696D34

float& gFloat6D1BB8 = gMouseAxes[0].value;

// Множитель "градусы -> радианы"
static const float gDegToRad = 0.0174532924f; // 0x672D88

// 0x696CD4 - блок-ключ "DamageFCKey" (передний центр кузова): по уровню износа этой зоны кабина
// переключает активный список геометрии повреждений
static BlockBase* gDamageFCKey = nullptr;

// 0x4DDB40
CabChan::CabChan(Rect rect)
    : SceneElement(gGameApp.mRootScreen, &rect, gRootRoom, gTheGame->mIniParams) {
    mTiltFilter.Init(FilterKernelRamp, 0.3f, nullptr, 0.0f);
    mSeatVertFilter.Init(FilterKernelRamp, 1.0f, FilterKernelRamp, 0.0f);
    mSeatSideFilter.Init(FilterKernelRamp, 0.5f, FilterKernelRamp, 0.0f);
    mHeadTurnFilter.Init(FilterKernelRamp, 0.6f, nullptr, 0.0f);
    m_pTheGame = gTheGame;
    gRootRoom->SetViewScaleX(2.0f * GetRaceViewWideScreenFactor());
    gRootRoom->SetViewScaleY(1.5f);
}

// 0x4DDE50 (слот 17). Возврат - bFlags после снятия битов базовым SetActive
int CabChan::EndLevel() {
    ReleaseCallCab();
    SetActive();
    return bFlags;
}

// 0x4DF380 - кадр кабины (слот 12, vtable 0x64D5EC). Ненулевой Viewer::mCameraMode - вид не из кабины:
// модель кабины прячется, накопители тряски и три фильтра гасятся. Иначе кабина рисуется под подменённым ambient'ом
void CabChan::ProcessRender() {
    if (UpdateCabState()) {
        RenderCabView();
    }
}

bool CabChan::UpdateCabState() {
    Viewer* viewer = gViewerInstance;
    if (viewer && viewer->mAttachedVehicle) {
        ScreenElement* const screen = gGameApp.mRootScreen;
        const int32 width           = screen->GetWidth();
        const int32 height          = screen->GetHeight();

        const int32 top = GetTopBarBottom();

        const Rect rectGame = m_pTheGame->GetWinRect();
        const Rect rectSelf = GetWinRect();

        if (rectSelf.left != 0 || rectSelf.top != top || rectSelf.right != width || rectSelf.bottom != height) {
            const Rect r = {0, top, width, height};
            InitGraphicsRect(r);
        }
        if (rectGame.left != 0 || rectGame.top != top || rectGame.right != width || rectGame.bottom != height) {
            const Rect r = {0, top, width, height};
            m_pTheGame->InitGraphicsRect(r);
        }

        viewer = gViewerInstance;
        if (viewer->mCameraMode != Viewer::kCameraCab) {
            if (Cab) {
                Cab->SetFlag(BlockFlag::Hidden);
            }
            mCabShakeRotX = 0.0f;
            mCabShakeRotY = 0.0f;
            mTiltFilter.AddVal(0.0f, "CabChan.tilt#1");
            mSeatVertFilter.AddVal(0.0f, "CabChan.seetAmmortisator#1");
            mSeatSideFilter.AddVal(0.0f, "CabChan.seetAmmortisator#2");
            return false;
        }
    }

    // Без наблюдателя или привязанной машины управление тоже приходит сюда: viewer разыменовывается без проверки,
    // при пустом gViewerInstance - падение
    VehicleWearRecord* const wear = viewer->mAttachedVehicle->mWearRecords;
    int32 list                    = wear[1].mValue;
    if (list == wear[1].mSource) {
        list = 2;
    }
    BlockRef::SetActiveList(gDamageFCKey, list);

    callCabNode->mRenderPass = gViewerInstance->mAttachedVehicle->mCarClassSlot;
    ReinitCabCluster(gViewerInstance->mAttachedVehicle->mCarClassSlot + 1);
    return true;
}

void CabChan::RenderCabView() {
    RoomRenderParams* const ini = mIniParams;
    const double s              = std::sin(gTaskWeather->mDayTime * 0.1308996938995747);
    const double ambient        = s * s * 0.5 + 0.5;

    // Сохранение через float: восстановление после рендера возвращает уже округлённые величины
    const float savedR = (float)ini->mAmbientR;
    const float savedG = (float)ini->mAmbientG;
    const float savedB = (float)ini->mAmbientB;

    ini->mAmbientR        = ambient;
    mIniParams->mAmbientG = ambient;
    mIniParams->mAmbientB = ambient;

    // Время анимаций - игровое; шагает только главный вид кадра
    mRenderer->mTimePassed = m_pTheGame->mTimePassed;
    mRenderer->mGlobalRate = 0.0;

    ModelElement::FaceRun moduleRun;
    if (mGlassElement) {
        moduleRun                   = mGlassElement->mFaceRuns[0];
        mGlassElement->mFaceRuns[0] = mGlassRun;
    }
    gFrameRenderer.BeginView(FrameView::Cab);
    gCabLight.Begin(*m_pTheGame, *gViewerInstance);
    dashbacklight::Begin(*gViewerInstance, gCabLight.GetSunLight(), gTaskWeather ? gTaskWeather->mSunHeight : 0.0);
    SceneElement::ProcessRender();
    dashbacklight::End();
    gCabLight.End();
    gFrameRenderer.EndView();
    if (mGlassElement) {
        mGlassElement->mFaceRuns[0] = moduleRun;
    }

    mIniParams->mAmbientR = savedR;
    mIniParams->mAmbientG = savedG;
    mIniParams->mAmbientB = savedB;
}

// 0x4DE310 - вход игровой сессии. Позиция сиденья отрицается по всем трём компонентам
void CabChan::Init(TheGame* game) {
    m_pTheGame = game;

    for (int32 i = 0; i < 80; ++i) {
        mRuleSpaceMatrixValid[i] = 0;
        mRuleSpaceMatrix[i]      = gIdentityMatrix;
    }
    m_dwTechId = 0;
    ReleaseGlass();

    ShareGameModules(game->mGameModules);

    IniGetVector("CAR", "Driver_Seat", &gZeroVector, &DriverSeatIni, ".\\truck.ini");
    DriverSeatIni = -DriverSeatIni;

    gRootRoom->SetViewScaleX(kCabViewScaleX * GetRaceViewWideScreenFactor());
    gRootRoom->SetViewScaleY(kCabViewScaleY);

    cabRWindowAngle_ = 0.0f;

    Panel          = BlockContainer::FindBlockByName<BlockContainer>(nullptr, "Panel");
    PanelSpace     = BlockContainer::FindBlockByName<BlockSpace>(nullptr, "PanelSpace");
    TachoSpace     = BlockContainer::FindBlockByName<BlockSpace>(nullptr, "TachoSpace");
    SpeedSpace     = BlockContainer::FindBlockByName<BlockSpace>(nullptr, "SpeedSpace");
    FuelArrowSpace = BlockContainer::FindBlockByName<BlockSpace>(nullptr, "FuelArrowSpace");
    GearKey        = BlockContainer::FindBlockByName<BlockSpace>(Panel, "GearKey");
    AvtoKey        = BlockContainer::FindBlockByName<BlockSpace>(Panel, "AvtoKey");
    ParkKey        = BlockContainer::FindBlockByName<BlockSpace>(Panel, "ParkKey");
    FuelLampKey    = BlockContainer::FindBlockByName<BlockSpace>(Panel, "FuelLampKey");

    for (int32 i = 0; i < 5; ++i) {
        char name[100];
        sprintf(name, "KMeter%dKey", i);
        KMeterKey[i] = BlockContainer::FindBlockByName<BlockSpace>(Panel, name);
    }

    if (TachoSpace) {
        BlockSpaceGetTheMatrix(TachoSpace, &TachoSpaceMatrix);
    } else {
        TachoSpaceMatrix = gIdentityMatrix;
    }
    if (SpeedSpace) {
        BlockSpaceGetTheMatrix(SpeedSpace, &SpeedSpaceMatrix);
    } else {
        SpeedSpaceMatrix = gIdentityMatrix;
    }
    if (FuelArrowSpace) {
        BlockSpaceGetTheMatrix(FuelArrowSpace, &FuelArrowSpaceMatrix);
    } else {
        FuelArrowSpaceMatrix = gIdentityMatrix;
    }

    callCabNode = nullptr;
}

void CabChan::InitNeckAngles() {
    for (int32 i = 0; i < 7; ++i) {
        mDriversNeckAngles[i] = gTechData[m_dwTechId].mDriversNeckAngles[i];
    }
    // Край широкого обзора при крайнем повороте головы - там же, где в 4:3: дальше кабина кончается
    const float narrowing = static_cast<float>((std::atan(0.8 * GetRaceViewWideScreenFactor()) - std::atan(0.8)) * 180.0 / 3.14159265358979);
    for (const int32 i : {0, 6}) {
        const float offset    = mDriversNeckAngles[i] - mDriversNeckAngles[3];
        mDriversNeckAngles[i] = mDriversNeckAngles[3] + std::copysign(std::max(std::fabs(offset) - narrowing, 0.0f), offset);
    }
}

void CabChan::UpdateWideScreen(float previousFactor) {
    if (previousFactor > 0.0f) {
        gRootRoom->SetViewScaleX(gRootRoom->GetViewScaleX() * GetRaceViewWideScreenFactor() / previousFactor);
    }
    InitNeckAngles();
}

// 0x4DDEF0 - привязка кабины к tech-у машины. Каждый из трёх фильтров получает свой снимок GetGameTickCount;
// частное угла правого окна считается в double и округляется до float один раз, на записи
void CabChan::InitCabSpaces(Vehicle* veh) {

    m_dwTechId = veh->mTechId;

    char prefix[100];
    std::strcpy(prefix, gTechData[m_dwTechId].mResourcePrefixCab);

    char cabName[100];
    std::sprintf(cabName, "%sCab", prefix);
    Cab = BlockContainer::FindBlockByName(nullptr, cabName);
    if (!Cab) {
        // Фолбэк - кабина первого тягача, gTechClassFirstTractors + 1
        std::strcpy(prefix, gTechData[gTechClassFirstTractors + 1].mResourcePrefixCab);
        std::sprintf(cabName, "%sCab", prefix);
        Cab = BlockContainer::FindBlockByName(nullptr, cabName);
    }

    // Cab не проверяется: если блок кабины не найден ни по имени, ни фолбэком, здесь падение
    BlockAnmObj* const node = new BlockAnmObj("callCabNode", Cab);
    node->mModule           = Cab->mModule;
    callCabNode             = node;

    char cabSpaceName[100];
    std::sprintf(cabSpaceName, "%sCabSpace", prefix);
    CabSpace = BlockContainer::FindBlockByName<BlockSpace>(nullptr, cabSpaceName);

    char ruleSpaceName[200]; // буфер шире соседних
    std::sprintf(ruleSpaceName, "%sRuleSpace", prefix);
    RuleSpace = BlockContainer::FindBlockByName<BlockSpace>(nullptr, ruleSpaceName);

    if (RuleSpace && mRuleSpaceMatrixValid[m_dwTechId] == 0) {
        BlockSpaceGetTheMatrix(RuleSpace, &mRuleSpaceMatrix[m_dwTechId]);
        mRuleSpaceMatrixValid[m_dwTechId] = 1;
    }

    mCabRadius = 0.0f;
    if (Cab) {
        Cab->TraverseTree(
            [](BlockBase* block, void* data) {
                if (block->mType != BlockType::Model7) {
                    return -1;
                }
                const BlockModel7* const mesh = static_cast<const BlockModel7*>(block);
                if (mesh->mVertices) {
                    float& radius = *static_cast<float*>(data);
                    for (int32 i = 0; i < mesh->mVerticesCount; ++i) {
                        radius = std::max(radius, std::hypot(mesh->mVertices[i].mPos.x, mesh->mVertices[i].mPos.y));
                    }
                }
                return -1;
            },
            &mCabRadius);
    }
    InitCylinderGlass(prefix);

    if (!Cab || !CabSpace || !RuleSpace) {
        char msg[500];
        std::sprintf(msg, " %s==%08X \n %s==%08X \n %s==%08X", cabName, static_cast<uint32>(reinterpret_cast<uintptr_t>(Cab)), cabSpaceName, static_cast<uint32>(reinterpret_cast<uintptr_t>(CabSpace)), ruleSpaceName, static_cast<uint32>(reinterpret_cast<uintptr_t>(RuleSpace)));
        WriteLogError(msg);
    }

    // Корневая комната рисует узел кабины вместо своей геометрии: BlockAnmObj* кладётся в поле типа BlockRoom*
    gRootRoom->SetRoom(reinterpret_cast<BlockRoom*>(callCabNode));

    const TechData& td = gTechData[m_dwTechId];
    cabRWindowAngle_ =
        (float)(-std::atan2((double)td.mCabRWindow.y / td.mCabRWindow.z, 1.0));

    InitNeckAngles();

    mLoadedCabClusterKey = -1; // форсировать перезагрузку кластера
    ReinitCabCluster(veh->mCarClassSlot + 1);

    bFlags |= kScreenShown;

    // Три отдельных снимка времени
    mTiltFilter.SetDefaultValues((float)GetGameTickCount(), 0.0f);
    mSeatVertFilter.SetDefaultValues((float)GetGameTickCount(), 0.0f);
    mSeatSideFilter.SetDefaultValues((float)GetGameTickCount(), 0.0f);

    gDamageFCKey = BlockContainer::FindBlockByName(nullptr, "DamageFCKey");

    ScreenElement* const screen = gGameApp.mRootScreen;
    const int32 width           = screen->GetWidth();
    const int32 height          = screen->GetHeight();
    const Rect r                = {0, GetTopBarBottom(), width, height};
    InitGraphicsRect(r); // пересобрать render-данные под новый размер

    mHeadTurnFilter.SetDefaultValues(0.0f, 0.0f);
}

// 0x4DE2B0 - перезагрузка CPU-данных кластера кабины при смене класса кабины. Имя кластера "%s_cab_cl"
// берётся из префикса кабины по m_dwTechId и от cabClassSlot не зависит: аргумент служит только ключом кэша
void CabChan::ReinitCabCluster(int32 cabClassSlot) {
    if (mLoadedCabClusterKey == cabClassSlot) {
        return;
    }
    mLoadedCabClusterKey = cabClassSlot;

    char name[100];
    std::sprintf(name, "%s_cab_cl", gTechData[m_dwTechId].mResourcePrefixCab);

    OvlBase* const cluster = NamedResourceStorage::GetByName<OvlBase>(name);
    if (cluster) {
        cluster->Reinit(); // результат отбрасывается
    }
}

// 0x4DDE90 - сброс call-cab узла: сначала пространство, потом узел
void CabChan::ReleaseCallCab() {
    if (callCabNode) {
        if (callCabNode->mSpace) {
            delete callCabNode->mSpace;
        }
        callCabNode->mSpace = nullptr;
        delete callCabNode;
    }
    callCabNode = nullptr;
    SetActive();
}

// 0x4DE590 - сброс рантайм-состояния кабины на конец сессии; маркеры времени - -1000.0f
void CabChan::ResetSessionState() {
    mCabShakeRotX      = 0.0f;
    mCabShakeRotY      = 0.0f;
    mLookStartTime     = 0.0f;
    mLookLeftLastTime  = -1000.0f;
    mLookRightLastTime = -1000.0f;
    mLookLeftDuration  = 0.0f;
    mLookRightDuration = 0.0f;
    mHeadTurnFilter.SetDefaultValues(0.0f, 0.0f);
    ReleaseGlass();
}

// 0x4DEA10 - базис камеры. Индекс бокового обзора = mSideView + 2, всё вне -2..+2 - без поворота.
// Углы: -2 -> -90 град, -1 -> -42 град, 0 - без поворота, +1 -> +30 град, +2 -> +90 град; поворот
// умножается слева. При noPitch != 0 матрица tilt остаётся identity, но участвует в умножении.
// NaN угла уходит в ветку косинуса
Matrix GetCabCameraBasis(int32 noPitch) {
    Matrix local = gIdentityMatrix;

    // Нет наблюдателя или машины - наружу уходит identity
    Viewer* const viewer = gViewerInstance;
    Vehicle* const veh   = viewer ? viewer->mAttachedVehicle : nullptr;
    if (viewer && veh) {
        const float ang = -gCabViewAngle;

        Matrix tilt = gIdentityMatrix;
        if (noPitch == 0) {
            const double tang = gViewerInstance->GetTangViewer();
            double cosAng;
            if (!(std::fabs((double)ang) > 1.5707963267948966)) {
                cosAng = std::cos((double)ang);
            } else {
                cosAng = 0.0;
            }
            tilt = Matrix::RotationX((float)(tang * cosAng));
        }

        local = tilt * Matrix::RotationZ(ang);

        local = gViewerInstance->mCabShakeMatrix * local;
    }

    return local;
}

// 0x4DE5D0 - шаг угла бокового обзора: довести gCabViewAngle к целевому углу режима Viewer::mSideView
// (<0 влево, >0 вправо, 0 - возврат к центру) со скоростью не больше 2*(mGlobalRate*pi) за кадр. Фаза
// считается по неокруглённому GetGameTickCount, а ветка "по центру" - по float-снимку того же тика
double CabChan::UpdateViewAngle() {
    if (!gViewerInstance) {
        return 0.0f;
    }

    const double tick = GetGameTickCount();
    const float tickF = (float)tick; // неокруглённый tick остаётся для фазы

    CabChan* const cab = gCabChan;

    const float phase    = (float)((tick - cab->mLookStartTime) * 1.6666666269302368f);
    const float rateStep = (float)(gTheGame->mGlobalRate * 3.141592653589793);

    double blend = 1.0f;
    if (!(phase >= 1.0f)) {
        blend = (std::sin(((double)phase - 0.5) * 3.141592653589793) + 1.0) * 0.5;
    }

    if (gCabViewAngleReset && !(std::fabs((double)gFloat6D1BB8) >= 0.01)) {
        gCabViewAngleReset = 0;
    }

    Viewer* const viewer = gViewerInstance;
    const int32 mode     = viewer->mSideView;

    float angle;
    if (mode < 0) {
        angle           = (float)((((double)cab->mDriversNeckAngles[0] - cab->mDriversNeckAngles[3]) * blend + cab->mDriversNeckAngles[3]) * gDegToRad);
        const double lo = (double)rateStep * 0.5 + gCabViewAngle;
        if (!((double)angle >= lo)) {
            angle = (float)lo;
        }
    } else if (mode > 0) {
        angle           = (float)((((double)cab->mDriversNeckAngles[6] - cab->mDriversNeckAngles[3]) * blend + cab->mDriversNeckAngles[3]) * gDegToRad);
        const double hi = (double)gCabViewAngle - (double)rateStep * 0.5;
        if ((double)angle > hi) {
            angle = (float)hi;
        }
    } else {
        double p = (double)cab->mLookLeftDuration * 1.6666666269302368f;
        if (p > 1.0f) {
            p = 1.0f;
        }
        double q = (double)cab->mLookRightDuration * 1.6666666269302368f;
        if (q > 1.0f) {
            q = 1.0f;
        }
        // Слагаемое (1.0f - p) считается отдельно
        const float u = (float)(((double)tickF - cab->mLookLeftLastTime) * 3.3333332538604736f + (1.0f - p));
        const float v = (float)(((double)tickF - cab->mLookRightLastTime) * 3.3333332538604736f + (1.0f - q));
        if ((double)v > 1.0f && (double)u > 1.0f) {
            angle = (float)((double)gDegToRad * cab->mDriversNeckAngles[3]);
        } else if (!((double)u >= 1.0f)) {
            const double w = (std::sin(((double)u - 0.5) * 3.141592653589793) + 1.0) * 0.5;
            angle          = (float)((double)gDegToRad * (w * ((double)cab->mDriversNeckAngles[3] - cab->mDriversNeckAngles[6]) + cab->mDriversNeckAngles[6]));
        } else {
            const double w = (std::sin(((double)v - 0.5) * 3.141592653589793) + 1.0) * 0.5;
            angle          = (float)((double)gDegToRad * (w * ((double)cab->mDriversNeckAngles[3] - cab->mDriversNeckAngles[0]) + cab->mDriversNeckAngles[0]));
        }
    }

    // Доворот взгляда за рулём (ключ truck.ini "turnHead").
    if (viewer && viewer->mAttachedVehicle && viewer->mAttachedVehicle->mCarData && gUseTurnHead) {
        CarVBase* const cd = viewer->mAttachedVehicle->mCarData;
        // +-7.5 град
        const double steer = -(double)cd->mCurrentSteerAngle;
        float wz;
        if (steer > 0.13089969754219055f) {
            wz = (float)(steer - 0.13089969754219055f);
        } else if (!(steer >= -0.13089969754219055f)) {
            // Положительная константа прибавляется к уже отрицательному steer
            wz = (float)(steer + 0.13089969754219055f);
        } else {
            wz = 0.0f;
        }
        cab->mHeadTurnFilter.AddVal(wz, "makeWz");

        // Пороги 0.03 и +-54 град
        double turn = gCabChan->mHeadTurnFilter.Calculate();
        turn        = turn * gViewerInstance->mAttachedVehicle->mCarData->mCurrentForwardSpeed;
        turn        = turn * 0.03;
        if (turn > 0.942477822303772f) {
            turn = 0.942477822303772f;
        } else if (!(turn >= -0.942477822303772f)) {
            turn = -0.942477822303772f;
        }
        angle = (float)(turn + (double)angle);
    }

    const double hiLimit = (double)gDegToRad * cab->mDriversNeckAngles[0];
    if ((double)angle > hiLimit) {
        angle = (float)hiLimit;
    }
    const double loLimit = (double)gDegToRad * cab->mDriversNeckAngles[6];
    if (!((double)angle >= loLimit)) {
        angle = (float)loLimit;
    }

    const double delta = (double)angle - gCabViewAngle;
    const float step   = (float)((double)rateStep + rateStep);

    // Оба выхода: в глобал ложится float-округление, наружу уходит неокруглённая величина
    if (delta > (double)step) {
        const double result = (double)step + gCabViewAngle;
        gCabViewAngle       = (float)result;
        return result;
    }
    const float negStep = -step;
    double moved        = delta;
    if (!(moved >= (double)negStep)) {
        moved = (double)negStep;
    }
    const double result = moved + gCabViewAngle;
    gCabViewAngle       = (float)result;
    return result;
}

// 0x4DED40 - вид из кабины (Viewer::mCameraMode == 0): снимает Hidden с модели кабины и подменяет пространство
// корневой комнаты, где CabChan рисует cab-узел. У клампуемых величин первое сравнение идёт по неокруглённому
// значению, второе - по float-копии. GetGameTickCount зовётся дважды подряд в каждой ветке отметки времени;
// множители k1/k2 несимметричны (большой минус: k1 -0.8, k2 +0.5); кламп крена асимметричен (+0.08 / -0.1309);
// ход по Y клампуется до и после фильтра, по Z - только до
void CabChan::UpdateCabView() {
    Viewer* const viewer = gViewerInstance;
    if (!viewer || !viewer->mAttachedVehicle || viewer->mCameraMode != Viewer::kCameraCab) {
        return;
    }

    if (Cab) {
        Cab->ClearFlag(BlockFlag::Hidden);
    }

    Matrix rule = mRuleSpaceMatrix[m_dwTechId];

    Vehicle* const veh = viewer->mAttachedVehicle;
    if (CarVBase* const cd = veh->mCarData) {
        // Угол руля (-1..+1) разворачивает рулевое пространство на четверть оборота
        rule = Matrix::RotationZ((float)((double)cd->mSteerInput * 1.5707963267948966)) * rule;
    }

    // Отметки времени переключения бокового обзора; в поле и в разность
    // уходят разные снимки GetGameTickCount.
    const int32 mode = viewer->mSideView;
    if (mode < 0) {
        mLookRightLastTime = (float)GetGameTickCount();
        mLookRightDuration = (float)(GetGameTickCount() - mLookStartTime);
    } else if (mode > 0) {
        mLookLeftLastTime = (float)GetGameTickCount();
        mLookLeftDuration = (float)(GetGameTickCount() - mLookStartTime);
    } else {
        mLookStartTime = (float)GetGameTickCount();
    }

    // НЕ const: ниже базис правится на месте (тряска/крен) и уходит
    // изменяемым указателем в ReplaceSpace.
    Matrix cam = GetCabCameraBasis(1); // noPitch = 1

    Viewer* const viewer2 = gViewerInstance;
    Vehicle* const veh2   = viewer2->mAttachedVehicle;
    if (CarVBase* const cd2 = veh2->mCarData) {
        const Vector3 accel = cd2->mApparentGravityLocal;

        const Matrix& bodyInv = veh2->GetTask()->mBodyMatrixInv;
        const Vector3 seat    = viewer2->GetEyeMatrix().pos;

        const Vector3 seatBody = bodyInv.TransformPoint(seat);
        const float ny         = seatBody.y;
        const float nz         = seatBody.z;

        const double spin = cd2->mCurrentRotationVelocity.Length();
        const float q     = (float)((double)ny * spin);

        double vert       = ((spin * nz + accel.z) + 9.8) * 0.05999999865889549;
        vert              = std::fabs(vert) * vert;
        const float vertF = (float)vert;
        float vertClamped;
        if (vert > 0.20000000298023224f) {                      // по неокруглённому
            vertClamped = 0.20000000298023224f;
        } else if (!((double)vertF >= -0.20000000298023224f)) { // по округлённому
            vertClamped = -0.20000000298023224f;
        } else {
            vertClamped = vertF;
        }
        mSeatVertFilter.AddVal(vertClamped, "CabChan.seetAmmortisator#3");
        cam.pos.z = (float)((double)cam.pos.z + mSeatVertFilter.Calculate());

        double side       = ((double)q + accel.y) * 0.05999999865889549f * 0.8;
        side              = std::fabs(side) * side;
        const float sideF = (float)side;
        float sideClamped;
        if (!(side >= -0.20000000298023224f)) { // порядок проверок зеркален
            sideClamped = -0.20000000298023224f;
        } else if ((double)sideF > 0.20000000298023224f) {
            sideClamped = 0.20000000298023224f;
        } else {
            sideClamped = sideF;
        }
        mSeatSideFilter.AddVal(sideClamped, "CabChan.seetAmmortisator#3");

        double sideOut = mSeatSideFilter.Calculate(); // второй кламп
        if (sideOut > 0.20000000298023224f) {
            sideOut = 0.20000000298023224f;
        } else if (!(sideOut >= -0.20000000298023224f)) {
            sideOut = -0.20000000298023224f;
        }
        cam.pos.y = (float)((double)cam.pos.y + sideOut);
    }

    if (gViewerInstance->mFlags & Viewer::kViewerFollowHorizon) {
        Vehicle* const veh3 = gViewerInstance->mAttachedVehicle;
        const float cosSide = (float)std::fabs(std::cos((double)gCabViewAngle));

        // Синусы тангажа и крена кузова
        const float pitchSin = veh3->GetTask()->mBoxPosMatrix.right.z;
        double k1; // несимметричен с k2
        if ((double)pitchSin > 0.0f) {
            k1 = ((double)pitchSin > 0.8) ? (double)pitchSin : 0.8;
        } else if (!((double)pitchSin >= -0.8)) {
            k1 = -0.8;
        } else {
            k1 = -(double)pitchSin;
        }
        const float tiltRaw = (float)(std::asin((double)pitchSin) * cosSide * k1 * 0.8);

        const float rollSin = veh3->GetTask()->mBoxPosMatrix.front.z;
        double k2;
        if ((double)rollSin > 0.0f) {
            k2 = ((double)rollSin > 0.5) ? (double)rollSin : 0.5;
        } else if (!((double)rollSin >= -0.5)) {
            k2 = 0.5;
        } else {
            k2 = -(double)rollSin;
        }
        const float rollRaw = (float)(-(std::asin((double)rollSin) * cosSide * k2));

        // +-15 град
        float tilt = tiltRaw;
        if ((double)tilt > 0.2617993950843811f) {
            tilt = 0.2617993950843811f;
        } else if (!((double)tilt >= -0.2617993950843811f)) {
            tilt = -0.2617993950843811f;
        }
        // Верх сравнивается с double 0.08, низ - с float -0.1308997
        float roll = rollRaw;
        if ((double)roll > 0.08) {
            roll = 0.07999999821186066f;
        } else if (!((double)roll >= -0.13089969754219055f)) {
            roll = -0.13089969754219055f;
        }

        mTiltFilter.AddVal(tilt, "CabChan.tilt#2");
        const double tiltRaw2 = mTiltFilter.Calculate();
        const float tiltF     = (float)tiltRaw2;

        // Смещение по X считается по неокруглённому результату фильтра, квадрат в Z - по округлённому
        float shiftX       = (float)(tiltRaw2 * 4.0f);
        const float shiftY = (float)((double)roll * -4.0f); // не клампуется
        float shiftZ       = (float)((((double)roll * roll) + (double)tiltF * tiltF) * -4.0f);

        if ((double)shiftX > 0.10000000149011612f) {
            shiftX = 0.10000000149011612f;
        } else if (!((double)shiftX >= -0.10000000149011612f)) {
            shiftX = -0.10000000149011612f;
        }
        if ((double)shiftZ > 0.10000000149011612f) {
            shiftZ = 0.10000000149011612f;
        } else if (!((double)shiftZ >= -0.10000000149011612f)) {
            shiftZ = -0.10000000149011612f;
        }

        cam = ((Matrix::RotationX(roll) * Matrix::RotationY(tiltF)) * cam) * Matrix::Translation(shiftX, shiftY, shiftZ);
    }

    ReplaceSpace(gRootRoom->GetSpace(), BlockSpace::kMatrixSet, &cam);
    ReplaceSpace(RuleSpace, BlockSpace::kMatrixSet, &rule);
}

namespace {

struct GlassModelSearch {
    BlockSpace* mSpace;
    BlockBase* mModel;
};

struct GlassMeshSearch {
    BlockModel7* mMesh;
    ModelElement* mElement;
};

// Вершина раскладки Lit2
struct GlassVertex {
    Vector3 mPos;
    Vector3 mNormal;
    float mUv[2][2];
};
static_assert(sizeof(GlassVertex) == 40);

} // namespace

void CabChan::ReleaseGlass() {
    mGlassElement = nullptr;
    mGlassSpace   = nullptr;
    mGlassArena.reset();
    mCaptureCenters.clear();
    mCaptureCenterInGlass.clear();
    mCaptureCorners.clear();
}

// Точка стекла уходит вдоль луча от центра цилиндра (глаза без сдвига) на
// стенку цилиндра; чуть дальше стенки, чтобы стойки кабины закрывали стекло
bool CabChan::GetCylinderGlassPoint(float a, float b, Vector3* plane, Vector3* cylinder) const {
    *plane            = (mGlassCorners[0] * (1.0f - a) + mGlassCorners[1] * a) * (1.0f - b) + (mGlassCorners[2] * (1.0f - a) + mGlassCorners[3] * a) * b;
    const Vector3 cab = mGlassToCab.TransformPoint(*plane);
    const float range = std::hypot(cab.x, cab.y);
    if (!(range > 0.01f)) {
        return false;
    }
    *cylinder = mGlassFromCab.TransformPoint(cab * (mCabRadius * 1.02f / range));
    return std::isfinite(cylinder->x) && std::isfinite(cylinder->y) && std::isfinite(cylinder->z);
}

void CabChan::InitCylinderGlass(const char* prefix) {
    ReleaseGlass();
    char name[128];
    std::snprintf(name, sizeof(name), "%sGlassSpace", prefix);
    BlockBase* const spaceBlock = BlockContainer::FindBlockByName(nullptr, name);
    if (!Cab || !spaceBlock || spaceBlock->mType != BlockType::Space || !(mCabRadius > 0.0f)) {
        DebugLog("Cab glass %s: no glass space or cab radius", prefix);
        return;
    }
    BlockSpace* const space = static_cast<BlockSpace*>(spaceBlock);
    // У стёкол Газели, Daf и ЗИЛ в данных нулевая ось front: плоский квад лежит в её
    // плоскости и не замечает её, а изогнутому стеклу нужна обратная матрица
    Matrix local;
    space->CopyMatrix(&local);
    if (!(std::fabs(local.Determinant3()) > 1e-6)) {
        local.front = local.up.Cross(local.right).Normalized();
        SetBlockSpaceMatrix(space, BlockSpace::kMatrixSet, &local);
        DebugLog("Cab glass %s: degenerate glass space axis restored", prefix);
    }

    // Модель стекла - объект кабины в пространстве стекла
    GlassModelSearch model {space, nullptr};
    Cab->TraverseTree(
        [](BlockBase* block, void* data) {
            GlassModelSearch& found = *static_cast<GlassModelSearch*>(data);
            if (block->mType == BlockType::AnmObj && static_cast<BlockAnmObj*>(block)->mSpace == found.mSpace) {
                found.mModel = static_cast<BlockAnmObj*>(block)->mModel;
            }
            return -1;
        },
        &model);
    if (!model.mModel) {
        DebugLog("Cab glass %s: glass model not found", prefix);
        return;
    }
    // Четырёхугольник из одной грани: вершины и элемент с одним прогоном
    GlassMeshSearch mesh {nullptr, nullptr};
    model.mModel->TraverseTree(
        [](BlockBase* block, void* data) {
            GlassMeshSearch& found = *static_cast<GlassMeshSearch*>(data);
            if (block->mType == BlockType::Model7 && !found.mMesh) {
                found.mMesh = static_cast<BlockModel7*>(block);
            } else if (block->mType == BlockType::ModelElement && !found.mElement) {
                found.mElement = static_cast<ModelElement*>(block);
            }
            return -1;
        },
        &mesh);
    if (!mesh.mMesh || !mesh.mElement || !mesh.mMesh->mVertices || mesh.mMesh->mVerticesCount != 4 || mesh.mElement->mFaceRuns.size() != 1) {
        DebugLog("Cab glass %s: glass mesh is not a single quad", prefix);
        return;
    }
    const ModelElement::FaceRun& moduleRun = mesh.mElement->mFaceRuns[0];
    if (moduleRun.mRange.mLayout != scene3d::MeshLayout::Lit2 || moduleRun.mRange.mVertexCount != 4) {
        DebugLog("Cab glass %s: glass mesh layout %d, %u vertices", prefix, static_cast<int>(moduleRun.mRange.mLayout), static_cast<unsigned>(moduleRun.mRange.mVertexCount));
        return;
    }

    // Углы по развёртке: (u0, v0), (u1, v0), (u0, v1), (u1, v1)
    const MeshVertex* const vertices = mesh.mMesh->mVertices;
    float u[2]                       = {vertices[0].mU, vertices[0].mU};
    float v[2]                       = {vertices[0].mV, vertices[0].mV};
    for (int32 i = 0; i < 4; ++i) {
        u[0] = std::min(u[0], vertices[i].mU);
        u[1] = std::max(u[1], vertices[i].mU);
        v[0] = std::min(v[0], vertices[i].mV);
        v[1] = std::max(v[1], vertices[i].mV);
    }
    bool found[4] {};
    for (int32 i = 0; i < 4; ++i) {
        const int32 column = std::fabs(vertices[i].mU - u[0]) < 1e-4f ? 0 : (std::fabs(vertices[i].mU - u[1]) < 1e-4f ? 1 : -1);
        const int32 row    = std::fabs(vertices[i].mV - v[0]) < 1e-4f ? 0 : (std::fabs(vertices[i].mV - v[1]) < 1e-4f ? 1 : -1);
        if (column < 0 || row < 0 || found[row * 2 + column]) {
            DebugLog("Cab glass %s: glass corners do not form a uv rectangle", prefix);
            return;
        }
        found[row * 2 + column]         = true;
        mGlassCorners[row * 2 + column] = vertices[i].mPos;
    }
    mGlassU[0]  = u[0];
    mGlassU[1]  = u[1];
    mGlassV[0]  = v[0];
    mGlassV[1]  = v[1];
    mGlassToCab = gIdentityMatrix;
    space->GetMatrix(mGlassToCab);
    mGlassFromCab = mGlassToCab.GetInverse();
    // Нормаль грани - как у вершин модели
    const Vector3 normal = (mGlassCorners[2] - mGlassCorners[0]).Cross(mGlassCorners[1] - mGlassCorners[0]).Normalized();

    constexpr uint32 kColumns = 32;
    constexpr uint32 kRows    = 8;
    std::vector<GlassVertex> grid;
    grid.reserve((kColumns + 1) * (kRows + 1));
    for (uint32 row = 0; row <= kRows; ++row) {
        for (uint32 column = 0; column <= kColumns; ++column) {
            const float a = static_cast<float>(column) / kColumns;
            const float b = static_cast<float>(row) / kRows;
            Vector3 p;
            GlassVertex vertex;
            if (!GetCylinderGlassPoint(a, b, &p, &vertex.mPos)) {
                DebugLog("Cab glass %s: glass point off the cylinder", prefix);
                return;
            }
            vertex.mNormal   = normal;
            vertex.mUv[0][0] = u[0] + (u[1] - u[0]) * a;
            vertex.mUv[0][1] = v[0] + (v[1] - v[0]) * b;
            // Второй набор развёртки у стёкол cabines.b3d - x и y вершины
            vertex.mUv[1][0] = p.x;
            vertex.mUv[1][1] = p.y;
            grid.push_back(vertex);
        }
    }

    // Треугольники в обходе грани модуля (0, 1, 2), (0, 2, 3): по развёртке
    // (u0, v0) -> (u0, v1) -> (u1, v1); затем те же в обратном порядке
    std::vector<uint16> indices;
    for (uint32 row = 0; row < kRows; ++row) {
        for (uint32 column = 0; column < kColumns; ++column) {
            const uint16 c00 = static_cast<uint16>(row * (kColumns + 1) + column);
            const uint16 c10 = static_cast<uint16>(c00 + 1);
            const uint16 c01 = static_cast<uint16>(c00 + kColumns + 1);
            const uint16 c11 = static_cast<uint16>(c01 + 1);
            const uint16 cell[6] {c00, c01, c11, c00, c11, c10};
            indices.insert(indices.end(), cell, cell + 6);
        }
    }
    const uint32 forwardCount = static_cast<uint32>(indices.size());
    for (uint32 i = forwardCount / 3; i-- > 0;) {
        indices.insert(indices.end(), indices.begin() + 3 * i, indices.begin() + 3 * i + 3);
    }

    mGlassArena               = std::make_unique<StaticMeshArena>();
    ModelElement::FaceRun run = moduleRun;
    mGlassArena->BeginMesh(static_cast<uint32>(grid.size() * sizeof(GlassVertex)));
    run.mRange             = mGlassArena->AddVertices(scene3d::MeshLayout::Lit2, grid.data(), static_cast<uint32>(grid.size()));
    run.mRange.mIndexCount = forwardCount;
    run.mRange.mUvCount    = moduleRun.mRange.mUvCount;
    run.mRange.mFirstIndex = mGlassArena->AddIndices(run.mRange.mChunk, indices.data(), static_cast<uint32>(indices.size()));
    run.mReverseFirstIndex = run.mRange.mFirstIndex + forwardCount;
    run.mStripFaces        = 0;
    run.mStripTriangles    = 0;
    mGlassArena->MarkBuilt();
    if (gScene3D.IsDeviceThread()) {
        mGlassArena->Upload();
    }
    mGlassRun     = run;
    mGlassElement = mesh.mElement;
    mGlassSpace   = space;
    BuildGlassCaptureGrid();
    DebugLog("Cab glass %s: cylinder glass built", prefix);
}

Vector3 CabChan::GetGlassGridPoint(float u, float v) const {
    Vector3 plane;
    Vector3 cylinder;
    if (!GetCylinderGlassPoint((u - mGlassU[0]) / (mGlassU[1] - mGlassU[0]), (v - mGlassV[0]) / (mGlassV[1] - mGlassV[0]), &plane, &cylinder)) {
        cylinder = plane;
    }
    return cylinder;
}

// Середина и углы каждой клетки сетки захвата в каждом периоде развёртки; середина
// за краем стекла не считается
void CabChan::BuildGlassCaptureGrid() {
    constexpr uint32 n  = GlassCapture::kGridSize;
    constexpr float ds  = 1.0f / n;
    mCaptureFirstPeriod = static_cast<int32>(std::floor(mGlassU[0]));
    mCapturePeriods     = std::max(static_cast<int32>(std::ceil(mGlassU[1])) - mCaptureFirstPeriod, 1);
    const size_t count  = static_cast<size_t>(n) * n * static_cast<size_t>(mCapturePeriods);
    mCaptureCenters.assign(count, Vector3 {});
    mCaptureCenterInGlass.assign(count, 0);
    mCaptureCorners.assign(count * 4, Vector3 {});
    for (uint32 i = 0; i < n; ++i) {
        for (uint32 j = 0; j < n; ++j) {
            const float s0 = static_cast<float>(i) / n;
            const float t0 = static_cast<float>(j) / n;
            for (int32 p = 0; p < mCapturePeriods; ++p) {
                const size_t cell  = (static_cast<size_t>(i) * n + j) * static_cast<size_t>(mCapturePeriods) + static_cast<size_t>(p);
                const float period = static_cast<float>(mCaptureFirstPeriod + p);
                const float u      = s0 + 0.5f * ds + period;
                if (!(u < mGlassU[0] || u > mGlassU[1])) {
                    mCaptureCenterInGlass[cell] = 1;
                    mCaptureCenters[cell]       = GetGlassGridPoint(u, t0 + 0.5f * ds);
                }
                for (uint32 corner = 0; corner < 4; ++corner) {
                    const float s                      = s0 + ((corner & 1) ? ds : 0.0f);
                    const float t                      = t0 + ((corner & 2) ? ds : 0.0f);
                    mCaptureCorners[cell * 4 + corner] = GetGlassGridPoint(s + period, t);
                }
            }
        }
    }
}

// Текстура преломления повторяется по развёртке с периодом 1: клетка сетки берёт
// тот период, точка которого ближе к середине кадра, и сводит к нему свои углы
bool CabChan::GetGlassCaptureGrid(GlassCapture* capture) {
    if (!mGlassSpace || !gRootRoom || mCaptureCorners.empty()) {
        return false;
    }
    Matrix glassToCab = gIdentityMatrix;
    mGlassSpace->GetMatrix(glassToCab);
    Matrix room = gIdentityMatrix;
    gRootRoom->GetSpace()->GetMatrix(room);
    const Matrix toCamera = glassToCab * room.GetInverse();

    const Rect area       = GetWinRect();
    const float halfW     = (area.right - area.left) * 0.5f;
    const float halfH     = (area.bottom - area.top) * 0.5f;
    const float centerX   = area.left + halfW;
    const float centerY   = area.top + halfH;
    const float tanX      = gRootRoom->GetViewScaleX() * 0.5f;
    const float tanY      = gRootRoom->GetViewScaleY() * 0.5f;
    constexpr float kNear = 0.05f;

    constexpr uint32 n = GlassCapture::kGridSize;
    for (uint32 i = 0; i < n; ++i) {
        for (uint32 j = 0; j < n; ++j) {
            const size_t firstCell = (static_cast<size_t>(i) * n + j) * static_cast<size_t>(mCapturePeriods);

            int32 period    = 0;
            float bestScore = 0.0f;
            bool chosen     = false;
            for (int32 p = 0; p < mCapturePeriods; ++p) {
                if (!mCaptureCenterInGlass[firstCell + p]) {
                    continue;
                }
                const Vector3 c = toCamera.TransformPoint(mCaptureCenters[firstCell + p]);
                if (!(c.y > kNear)) {
                    continue;
                }
                const float score = std::max(std::fabs(c.x / (c.y * tanX)), std::fabs(c.z / (c.y * tanY)));
                if (!chosen || score < bestScore) {
                    period    = p;
                    bestScore = score;
                    chosen    = true;
                }
            }

            const Vector3* const corners = &mCaptureCorners[(firstCell + static_cast<size_t>(period)) * 4];
            for (uint32 corner = 0; corner < 4; ++corner) {
                const Vector3 c               = toCamera.TransformPoint(corners[corner]);
                const float y                 = std::max(c.y, kNear);
                capture->mGridX[i][j][corner] = centerX + halfW * c.x / (y * tanX);
                capture->mGridY[i][j][corner] = centerY - halfH * c.z / (y * tanY);
            }
        }
    }
    return true;
}
