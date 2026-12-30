#include "game/vehicle/carv/CarVBase.h"

#include "audio/Sound.h"
#include "core/GameClock.h"
#include "core/KingRand.h"
#include "core/Log.h"
#include "game/ai/Player.h"
#include "game/blocks/BlockBase.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/BlockSpace.h"
#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/road/Road.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleFrame.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/VehicleNodes.h"
#include "game/vehicle/VehicleRunTrace.h"
#include "game/vehicle/carv/AbsSettings.h"
#include "game/vehicle/tech/TechData.h"
#include "game/vehicle/wear/VehicleWearSnapshot.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/vrstate/VrStateObj.h"
#include "game/world/CollisionQuery.h"
#include "game/world/SharpNodeQuery.h"
#include "math/EngineAxes.h"
#include "ui/menu/MenuControls.h"
#include "ui/menu/MenuHost.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>

ShapeParams gDefaultObjShapeParams[1] = {{1, 12, 0, nullptr}};

// 0x4EB670 - сэмпл кривой отклика; определение ниже по файлу.
static double InterpCurve(const ResponseCurve& c);

// 0x4EBD90 - базовый конструктор CarVBase. Матрица позы приходит по значению;
// порядок аргументов у базового и полного (0x4D2810) конструкторов разный.
// Обнуления, копии gIdentityMatrix и конструкторы подобъектов делает
// mem-init-список из объявлений членов.
CarVBase::CarVBase(BlockBase* room, Matrix pose, int32 techId) {
    // Оба Filter::Init - первые аллоцирующие действия конструктора, до AddTimer.
    mFilterEngineAccel.Init(FilterKernelParabola, 0.5f, nullptr, 0.0f);
    mFilterEngineTach.Init(FilterKernelCosine, 0.7f, nullptr, 0.0f);

    // Машину создали вне комнаты: только диагностика, конструирование идёт дальше.
    if (room == nullptr) {
        char buf[0x18C];
        sprintf(buf,
            "\n%s (_Car_V::_Car_V()) !!!room==NULL!!! pos=%6.3f %6.3f %6.3f "
            "\nViewer- %6.3f %6.3f %6.3f",
            gTechData[techId].mResourcePrefix,
            pose.pos.x,
            pose.pos.y,
            pose.pos.z,
            gCameraPos.x,
            gCameraPos.y,
            gCameraPos.z);
        WriteLogError(buf);
    }

    mStepPrevTime    = static_cast<float>(GetGameTickCount());
    mStepElapsedTime = 0.0f;

    // Локальная копия всей записи техпараметров: дальше тело читает её, а не
    // глобальную таблицу.
    const TechData td = gTechData[techId];

    mTechId           = techId;
    m_fMass           = td.mMass;
    mAngScale         = td.mInertia;
    mLocalAngVelScale = gUnitVector / mAngScale;

    // Обе матрицы уже identity после mem-init-списка и перезаписываются повторно.
    mMatrix    = gIdentityMatrix;
    mInvMatrix = gIdentityMatrix;

    // Инверсия матрицы центра масс узла техники: в ней ниже пересчитываются точки
    // подвески из техданных.
    const Matrix nodeInv = gVehicleNodes[mTechId].mCenterMassMatrix.GetInverse();

    mWheelsCount = gTechData[mTechId].mNumWheels;
    // Полуприцепам добавляется колесо; варнинг срабатывает уже при 8 (валидном
    // максимуме для массивов [8]), а клампа нет: значение пишется как есть.
    if (mTechId >= gTechClassFirstSemiTrailers && mTechId < gTechClassFirstTrailers) {
        const int32 w = mWheelsCount + 1;
        mWheelsCount  = w;
        if (w >= 8) {
            char buf[0xC0];
            snprintf(buf, sizeof(buf), "_Car_V_STR with %d wheels when MAX_W=%d", w, 8);
            WriteLogError(buf);
        }
    }
    mCurrentWheelsCount = mWheelsCount;

    // Геометрия колёс из техданных, всегда восемь итераций (mWheelsCount тут не
    // участвует).
    for (int32 i = 0; i < 8; ++i) {
        // 4/3 хода подвески: 4.0f - float, треть - double, одно округление во float.
        mSuspSpringRestLen[i] = static_cast<float>(td.mSuspension[i] * 4.0f * (1.0 / 3.0));
        mSuspTravelMax[i]     = td.mSuspension[i];
        mSuspSpringK[i]       = td.mKs[i];

        // Точка подвески в системе центра масс узла
        mWheelBasePos[i] = nodeInv.TransformPoint(td.mRs[i]);

        // Опускание точки на радиус колеса плюс 3/4 хода подвески
        const float h     = static_cast<float>(0.75f * static_cast<double>(mSuspTravelMax[i]) + td.mWheelRadius);
        mWheelLocalPos[i] = mWheelBasePos[i] - gWorldUp * h;

        mSuspDampC[i] = td.mCs[i];
    }

    // Проверка знаков колёсной базы шестиколёсника только пишет в лог и
    // конструирование продолжается с заведомо неверной геометрией; у
    // не-шестиколёсных машин проверки нет. Полярности сравнений чередуются.
    if (mWheelsCount == 6) {
        const Vector3* const bp = mWheelBasePos;
        // Множитель 0.2 - double
        const double gapY0 = std::fabs(static_cast<double>(bp[1].y) - bp[0].y);
        const double gapY2 = std::fabs(static_cast<double>(bp[3].y) - bp[2].y);
        const double gapY4 = std::fabs(static_cast<double>(bp[5].y) - bp[4].y);
        if (!(bp[0].y >= 0.0f) || !(bp[1].y >= 0.0f) || bp[2].y > 0.0f || bp[3].y > 0.0f || bp[4].y > 0.0f || bp[5].y > 0.0f || bp[0].x > 0.0f || !(bp[1].x >= 0.0f) || bp[2].x > 0.0f || !(bp[3].x >= 0.0f) || bp[4].x > 0.0f || !(bp[5].x >= 0.0f) || !(std::fabs(static_cast<double>(bp[0].y)) * 0.2 >= gapY0) || !(std::fabs(static_cast<double>(bp[2].y)) * 0.2 >= gapY2) || !(std::fabs(static_cast<double>(bp[4].y)) * 0.2 >= gapY4)) {
            WriteLogError("prepare for made_fsm6 error.");
        }
    }

    // Гравитация и масса-взвешенная опора седла.
    mGravityForce   = gWorldUp * -9.8f;
    saddleMassCoeff = mGravityForce * m_fMass;

    mApparentGravityNormal = static_cast<float>(std::fabs(static_cast<double>(mGravityForce.z)));

    // Кривая момента вращения (множители 0.15/0.25/1.4 - double).
    mRotMomentumCurve.mUpgradeMode = ResponseCurve::kUpgradeKeepCursor;
    mRotMomentumCurve.SetSegment(0,
        static_cast<float>(static_cast<double>(td.mMaxRotMomentum) * 0.15),
        td.mMaxRotMomentum,
        1.0f);
    mRotMomentumCurve.SetSegment(1,
        static_cast<float>(static_cast<double>(td.mMaxRotMomentum) * 0.25),
        static_cast<float>(static_cast<double>(td.mMaxRotMomentum) * 1.4),
        1.0f);

    // Кривая топлива: второй сегмент - удвоение обоих узлов сложением.
    mFuelCurve.mUpgradeMode = ResponseCurve::kUpgradeKeepValue;
    mFuelCurve.SetSegment(0, 0.0f, td.mFuelTank, td.mFuelTimeEndurance);
    mFuelCurve.SetSegment(1, 0.0f, static_cast<float>(static_cast<double>(td.mFuelTank) + td.mFuelTank), static_cast<float>(static_cast<double>(td.mFuelTimeEndurance) + td.mFuelTimeEndurance));

    // Планировщик случайных отказов: обратная ссылка и четыре таймера по 300
    // секунд, виды 0..3.
    mFailureTimers.mOwner = this;
    mFailureTimers.AddTimer(300.0f, kFailureWheel);
    mFailureTimers.AddTimer(300.0f, kFailureEngine);
    mFailureTimers.AddTimer(300.0f, kFailureDriveMode);
    mFailureTimers.AddTimer(300.0f, kFailureDrive);

    SetMassAndBody(td.mMass, &gVehicleNodes[mTechId].mCenterMassMatrix, &td.mInertia);

    mAirPressCoeff      = td.mAirPressCoeff;
    mAirResistCoeff     = td.mAirResistCoeff;
    mAirSideResistCoeff = td.mAirSideResistCoeff;
    mAeroCenterOffset   = gWorldUp;

    // Габарит колёсной базы по всем восьми точкам; начальные значения +-100.
    float minX = 100.0f;
    float maxX = -100.0f;
    float minY = 100.0f;
    float maxY = -100.0f;
    for (int32 i = 0; i < 8; ++i) {
        if (!(mWheelBasePos[i].x >= minX)) {
            minX = mWheelBasePos[i].x;
        }
        if (mWheelBasePos[i].x > maxX) {
            maxX = mWheelBasePos[i].x;
        }
        if (!(mWheelBasePos[i].y >= minY)) {
            minY = mWheelBasePos[i].y;
        }
        if (!(maxY >= mWheelBasePos[i].y)) {
            maxY = mWheelBasePos[i].y;
        }
    }

    // Аэродинамика от габарита. Ширина и площадь округляются во float, но дальше
    // в цепочку идут значения в double; 0.5 и 1.2 - double, 0.1 и 0.33333334 - float.
    const double widthD = static_cast<double>(maxX) - minX;
    const float width   = static_cast<float>(widthD);
    const double areaD  = widthD * widthD * 0.5 * 1.2;
    const float area    = static_cast<float>(areaD);
    mAirResistCoeff     = static_cast<float>(areaD * mAirResistCoeff);

    const double lenD   = static_cast<double>(maxY) - minY;
    mAirSideResistCoeff = static_cast<float>(lenD * area / width * mAirSideResistCoeff);

    const double k    = lenD * 0.1f + static_cast<double>(width) * 0.33333334f;
    mAeroCenterOffset = gWorldUp * static_cast<float>(k);

    mColSweepRadius = 1.6f;
    mSaddleOffset   = td.mWheelRadius;
    for (int32 i = 0; i < 8; ++i) {
        mSuspRefHeight[i] = mSaddleOffset;
        mWheelRadius1[i]  = td.mWheelRadius1;
        const double blen = mWheelBasePos[i].Length();
        mWheelBaseLen[i]  = static_cast<float>(blen);
        if (blen > mColSweepRadius) {
            mColSweepRadius = static_cast<float>(blen);
        }
    }

    // Колёсная база: у машин с 4+ колёсами полусумма диагоналей, у трёхколёсных -
    // ребро 0-1.
    if (mWheelsCount >= 4) {
        // Длина второй диагонали округляется во float, первой - остаётся в double.
        const float diag13 = static_cast<float>((mWheelBasePos[1] - mWheelBasePos[3]).Length());
        mWheelbase         = static_cast<float>(
            ((mWheelBasePos[0] - mWheelBasePos[2]).Length() + diag13) * 0.5f);

        mRearAxleDist = static_cast<float>(std::fabs(static_cast<double>(mWheelBasePos[2].y)));

        if (mWheelsCount == 6) {
            const float diag15 = static_cast<float>((mWheelBasePos[1] - mWheelBasePos[5]).Length());
            mWheelbase         = static_cast<float>(
                ((mWheelBasePos[0] - mWheelBasePos[4]).Length() + diag15) * 0.5f);
            mRearAxleDist = static_cast<float>(std::fabs(static_cast<double>(mWheelBasePos[4].y)));
        }
    } else {
        mWheelbase = static_cast<float>((mWheelBasePos[0] - mWheelBasePos[1]).Length());
    }

    for (int32 i = 0; i < 8; ++i) {
        mWheelDriven[i]       = td.mDrivingWheels[i];
        mWheelContactValid[i] = td.mTouchingRoadWheels[i];
        mWheelSteered[i]      = td.mSteeringWheels[i];
    }

    mGearIndex      = kGearNeutral;
    mTargetGear     = -1;
    mIsAutoGearbox  = 1;
    m_dwGearsCount  = td.mGearsCount;
    mTechGearsCount = td.mGearsCount;
    mRearAxleCoeff  = td.mRearAxleCoeff;
    // Предел включительный, верхнего клампа по размеру m_aGearsData[14] нет;
    // счётчик усекается до 16 бит. Реверс и передачи лежат в TechData одним
    // непрерывным массивом float.
    if (m_dwGearsCount >= 0) {
        int32 g = 0;
        do {
            m_aGearsData[g] = static_cast<float>(
                static_cast<double>((&td.mReverseTransCoeff)[g]) * mRearAxleCoeff);
            g = static_cast<int16>(g + 1);
        } while (g <= m_dwGearsCount);
    }

    mEngineRpm       = 0.0f;
    mRedlineRpm      = td.mTachWithMaxPower;
    mEngineDragCoeff = td.mEngineDragCoeff;
    mDragThrottleCurve.SetSegment(0, 0.0f, 0.0f, 0.0f);
    mDragThrottleCurve.SetSegment(1,
        static_cast<float>(static_cast<double>(mEngineDragCoeff) * 0.25),
        static_cast<float>(static_cast<double>(mEngineDragCoeff) + mEngineDragCoeff),
        0.0f);

    mTorqueScaleCurve.SetSegment(0, 1.0f, 1.0f, 1.0f);
    mTorqueScaleCurve.SetSegment(1, 0.8f, 0.8f, 1.0f);

    mEngineTorque     = 0.0f;
    mTachSlipFactor   = 1.0f;
    mShiftTimeNeutral = 0.1f;
    mShiftTimeManual  = 0.5f;
    mShiftTimeAuto    = 0.005f;
    mStallCheckTime   = static_cast<float>(GetGameTickCount());
    mStallCheckDelay  = 0.5f;
    mShiftStartTime   = 0.0f;
    mShiftPending     = 0;

    mBrakeDamageCurve.SetSegment(0, 0.1f, 1.0f, 60.0f);
    mBrakeDamageCurve.SetSegment(1, 0.5f, 1.0f, 120.0f);
    mWheelSpinCurve.SetSegment(0, 0.0f, 1.0f, 10.0f);
    mWheelSpinCurve.SetSegment(1, 0.0f, 1.0f, 20.0f);
    mMaterialCurve.SetSegment(0, 0.6f, 1.0f, 30000.0f);
    mMaterialCurve.SetSegment(1, 0.8f, 1.0f, 60000.0f);
    mMaterialCurve.SetSegment(2, 0.8f, 1.0f, 60000.0f);

    mStuckFlag = 0;
    mRoomBlock = room;
    mPoseRoot  = room;
    mRoomHint  = static_cast<BlockRoom*>(room);
    mMatrix    = pose;

    // Проба грунта под точкой спавна: отрезок от pos+2*up до pos-3*up.
    ColPoint cp;
    cp.mSegStart = mMatrix.pos + gWorldUp * 2.0f;
    cp.mSegEnd   = mMatrix.pos - gWorldUp * 3.0f;

    int32 hit;
    if (mCabState.mUseRoadTrace != 0) {
        hit = TraceRoadCollision(static_cast<BlockContainer*>(room), kColQueryGeometry, cp);
    } else {
        hit = room->ProcessColPoint(kColQueryGeometry, cp);
        if ((hit & kColHitRoom) && cp.mRoomBlock == nullptr) {
            mStuckFlag = 1;
            WriteLogError("CarV::CarV() NotFoundedRoom");
        }
    }
    if (hit & kColHit) {
        // Поставить кузов на найденную поверхность
        const double lift = (static_cast<double>(mSaddleOffset) - mWheelBasePos[0].z) + 0.75f * static_cast<double>(mSuspTravelMax[0]);
        mMatrix.pos       = cp.mHitPoint + cp.mHitNormal * static_cast<float>(lift);
    }

    mCameraMatrix  = mMatrix;
    mPrevMatrix    = mMatrix;
    mInvMatrix     = mMatrix.GetInverse();
    mPrevInvMatrix = mInvMatrix;
    m_vTopVector   = gZeroVector;

    // Раскладка колёс по позе: нормаль контакта вверх, ход подвески в 3/4
    // максимума, мировые позиции колёс и снимок контакта.
    const Vector3 upAxis {0.0f, 0.0f, 1.0f};
    for (int32 i = 0; i < 8; ++i) {
        mWheels[i].mContactNormal = upAxis;
        m_vTopVector += mWheels[i].mContactNormal;

        mSuspTravel[i]     = 0.75f * mSuspTravelMax[i];
        mPrevSuspTravel[i] = mSuspTravel[i];
        mSuspTravelCopy[i] = mSuspTravel[i];

        // Точка контакта = поза * mWheelBasePos[i], опущенная на ход подвески
        const float hc           = mSuspTravel[i] + mSaddleOffset;
        const Vector3& bp        = mWheelBasePos[i];
        mWheels[i].mContactPoint = mMatrix.TransformPoint(bp) - gWorldUp * hc;

        mWheels[i].mHasContact     = 1;
        mWheels[i].mContactPending = 0;
        mWheelsSnapshot[i]         = mWheels[i];

        // Мировая позиция колеса: точка базы, опущенная на опорную высоту плюс
        // ход, и переведённая позой
        const float hw        = mSuspRefHeight[i] + mSuspTravel[i];
        mWheelWorldPos[i]     = mMatrix.TransformPoint(bp - gWorldUp * hw);
        mPrevWheelWorldPos[i] = mWheelWorldPos[i];

        mWheelAirborne[i]                   = 0;
        mWheelSkidVel[i]                    = 0.0f;
        mWheelSkidAccum[i]                  = 0.0f;
        mWheelSkidAccumCopy[i]              = 0.0f;
        mWheelProbeCache[i].mHitShapeParams = nullptr;
    }

    // Максимум хода подвески по первым четырём колёсам (турнир из трёх
    // сравнений, каждое со своей полярностью).
    const float* const peakHi = (!(mSuspTravelCopy[2] >= mSuspTravelCopy[3]))
                                    ? &mSuspTravelCopy[3]
                                    : &mSuspTravelCopy[2];
    const float* const peakLo = (!(mSuspTravelCopy[0] >= mSuspTravelCopy[1]))
                                    ? &mSuspTravelCopy[1]
                                    : &mSuspTravelCopy[0];
    mSuspTravelPeak           = (!(*peakLo >= *peakHi)) ? *peakHi : *peakLo;

    m_vTopVector.Normalize();
    mMovingZVector = m_vTopVector;

    for (int32 i = 0; i < 8; ++i) {
        mDamageBase.mSuspRefHeight[i] = mSuspRefHeight[i];
        mDamageBase.mWheelRadius1[i]  = mWheelRadius1[i];
    }
    mDamageBase.mGearsCount       = m_dwGearsCount;
    mDamageBase.mShiftTimeManual  = mShiftTimeManual;
    mDamageBase.mShiftTimeAuto    = mShiftTimeAuto;
    mDamageBase.mShiftTimeNeutral = mShiftTimeNeutral;
    mCoplanarThreshEdge0          = mSuspDampC[7];

    CalcWheelWeights();

    for (int32 i = 0; i < mWheelsCount; i = static_cast<int16>(i + 1)) {
        const double load                  = -(static_cast<double>(mGravityForce.z) * mWheelWeights[i] * m_fMass);
        mWheelLoad[i]                      = static_cast<float>(load);
        mWheelBrakeForceMax[i]             = static_cast<float>(load * 1.5);
        mDamageBase.mWheelBrakeForceMax[i] = mWheelBrakeForceMax[i];
    }

    for (int32 i = 0; i < mWheelsCount; i = static_cast<int16>(i + 1)) {
        const double t = static_cast<double>(mSuspTravelMax[i]) - std::fabs(static_cast<double>(mWheelLoad[i]) / mSuspSpringK[i]);
        mSuspTravel[i] = static_cast<float>(t);
        if (!(t >= 0.0f)) {
            mSuspTravel[i] = 0.0f;
        } else if (t > mSuspTravelMax[i]) {
            mSuspTravel[i] = mSuspTravelMax[i];
        }
    }

    mVelocity           = Vector3 {};
    mSteerLateralDir    = Vector3 {};
    mAngVelocityLocal   = Vector3 {};
    mSteerAngularDir    = Vector3 {};
    mRotationVelocity   = Vector3 {};
    mLateralForce       = Vector3 {};
    mTractionForceAccum = Vector3 {};
    mCgSpeedFromRear    = 0.0f;
    mCgSpeedFromFront   = 0.0f;
    mSpeed              = 0.0f;
    mPlanarSpeed        = 0.0f;

    // Мировой "вперёд" в осях кузова (только поворот, без переноса).
    mScreenForwardLocal = mMatrix.TransformDir(gWorldFront);

    SetVelocity(&gZeroVector);
    SetAngularVelocity(&gZeroVector);
    mMaterialTravelAccum = 0.0;
    mCabState.Reset();

    mPrevNoKbd              = 0;
    mThrottlePressStartTime = static_cast<float>(GetGameTickCount());
    mBrakePressStartTime    = static_cast<float>(GetGameTickCount());
    mSpawnTime              = static_cast<float>(GetGameTickCount());

    mSteerInput            = 0.0f;
    mBrake                 = 0.0f;
    mThrottle              = 0.05f;
    mSteerEngaged          = 0;
    mWheelNormalForceCoeff = mSaddleOffset;
    mSaddleOverload        = 0;
    mEngLoadSoundFlag      = 0;
    mWheelVaporLevel       = kWheelVaporNone;
    mCurrentMaterialTravel = 0.0;

    for (int32 i = 0; i < 8; ++i) {
        mWheelSkidState[i] = 0;
        // Толщина колеса: первые два - передние, остальные - задние
        mWheelWidth[i] = (i / 2 != 0) ? td.mRearWheelThickness : td.mFrontWheelThickness;
    }

    mCurrentShiftDir           = 0;
    mCurrentThrottle           = 0.0f;
    mCurrentEngineRpmRaw       = 0.0f;
    mCurrentEngineRpm          = 0.0f;
    mCurrentGearIndex          = kGearNeutral;
    mTimeSinceSpawn            = 0.0f;
    mCurrentBrake              = 0.0f;
    mIsHandbrakeOn             = 0;
    mCurrentEngineState        = kEngineOff;
    mEngineState               = kEngineOff;
    mCurrentGearboxDamageLevel = 0;
    mActiveWheelsMask          = 0;
    mCurrentSteerIndex         = 0;
    mEngStateTimerA            = 0.5f;
    mEngStateTimerB            = 0.0f;

    for (int32 i = 0; i < 8; ++i) {
        mWheelGrip[i]        = 0.5f;
        mCurrentWheelGrip[i] = 0.5f;
    }
    mAvgContactGrip = 0.5f;

    mSteerTan          = 0.0f;
    mSteerAngle        = 0.0f;
    mBodySlipAngle     = 0.0f;
    mFrontAvgSlip      = 0.0f;
    mSinSteerMinusSlip = 0.0f;
    mSinBodySlip       = 0.0f;
    mSinSteer          = 0.0f;

    for (int32 i = 0; i < 8; ++i) {
        // KingRand двигает общий поток случайных чисел - вызов обязателен каждой итерации.
        mWheelSpinAngle[i]        = static_cast<float>(KingRand() * 9.817476875e-05);
        mWheelSpinVel[i]          = 0.0f;
        mCurrentWheelSpinAngle[i] = mWheelSpinAngle[i];
        mWheelSlipAngle[i]        = 0.0f;
        mCurrentWheelSlipAngle[i] = 0.0f;
        mWheelLongSlip[i]         = 1.0f;
        mWheelLateralSlip[i]      = 0.0f;
    }

    // mPlanarVelocity/mForwardVector/mForwardSpeed здесь ещё начальные.
    for (int32 i = 0; i < 8; ++i) {
        mWheelContactVelocity[i] = mPlanarVelocity;
        mWheelContactSpeed[i]    = mForwardSpeed;
        mWheelRollSpeed[i]       = mForwardSpeed;
        mWheelVelocityDir[i]     = mForwardVector;
        mWheelHeadingSigned[i]   = mForwardVector;
        mWheelHeading[i]         = mForwardVector;

        const Vector3 c       = mMovingZVector.Cross(mWheelHeadingSigned[i]);
        mWheelSideForceDir[i] = c;
        mWheelLateralAxis[i]  = c;

        mWheelLateralSlip[i] = 0.0f;
        mWheelLongSlip[i]    = 1.0f;
        mWheelSlipAngle[i]   = 0.0f;
        mWheelLoadGrip[i] =
            static_cast<float>(static_cast<double>(mWheelGrip[i]) * mWheelLoad[i]);
    }

    // Поза переразложена через позицию и углы Эйлера и собрана обратно.
    dPosition dpos;
    mMatrix.GetPosAndRot(&dpos.x, &dpos.y, &dpos.z, &dpos.rX, &dpos.rY, &dpos.rZ);
    mMatrix = Matrix::FromPosAndRot(dpos.x, dpos.y, dpos.z, dpos.rX, dpos.rY, dpos.rZ);

    mSteerRotMatrix = gIdentityMatrix;

    // Таблица распада параметров.
    for (int32 i = 0; i < 27; ++i) {
        mMaterialDecayTable[i].mValue      = 0;
        mMaterialDecayTable[i].mFraction   = 0.0f;
        mMaterialDecayTable[i].mRate       = 0.016666668f;
        mMaterialDecayTable[i].mLowerBound = 0;
        mMaterialDecayTable[i].mSource     = 1;
    }
    for (int32 i = 0; i < 8; ++i) {
        mMaterialDecayTable[kDecayDrivetrain + i].mSource     = 2;
        mMaterialDecayTable[kDecayDrivetrain + i].mLowerBound = -2;
        mMaterialDecayTable[kDecayWheels + i].mSource         = 3;
        mMaterialDecayTable[kDecayWheels + i].mRate           = 0.05f;
    }
    mMaterialDecayTable[kDecayDriveMode].mRate      = 0.011111111f;
    mMaterialDecayTable[kDecayDriveMode].mSource    = 2;
    mMaterialDecayTable[kDecayEngine].mRate         = 0.016666668f;
    mMaterialDecayTable[kDecayEngine].mSource       = 3;
    mMaterialDecayTable[kDecaySteering].mSource     = 3;
    mMaterialDecayTable[kDecaySteering].mLowerBound = -3;
    for (int32 i = 0; i < 8; ++i) {
        mMaterialDecayTable[kDecayDrive + i].mSource = 1;
    }

    ProjectVelocityAndBasis();
    SetVelocity(&gZeroVector);
    SetAngularVelocity(&gZeroVector);
    SetPose(2, mRoomBlock, &mCameraMatrix);

    // Проникновение кузова вдоль нормали контакта первого колеса
    if (mWheels[0].mHasContact != 0) {
        mRideHeight = (mMatrix.pos - mWheels[0].mContactPoint).Dot(mWheels[0].mContactNormal);
    }

    // Центроид точек контакта: делитель фиксированный 0.25, а слагаемых mWheelsCount.
    mContactCentroid = gZeroVector;
    for (int32 i = 0; i < mWheelsCount; i = static_cast<int16>(i + 1)) {
        mContactCentroid += mWheels[i].mContactPoint;
    }
    mContactCentroid *= 0.25f;

    mSaddleTangentCoeff = 1000.0f;
    mSaddleAngularCoeff = 100.0f;
    mSaddleTangentForce = gZeroVector;
    mSaddleAngularForce = gZeroVector;
    mDriveForceSum      = gZeroVector;
    mDriveTorqueSum     = gZeroVector;
    mVehinState         = kVehinStateSimple;
    mSolverPhaseCounter = 0;

    SetupSolverState(1);
    SnapshotFrameState(&dpos);

    mMineHitId         = 0;
    mMineImpulse       = gZeroVector;
    mTirePunctureEvent = 0;
    mBreakdownEvent    = 0;
    for (int32 i = 0; i < 8; ++i) {
        mWheelDeflating[i]        = 0;
        mWheelDeflateStartTime[i] = 0.0f;
    }
    mPhysicsSkipLatch = 0;
}

// 0x4FF800 - mIsAutoGearbox = (value == 1); возвращает тот же флаг.
int CarVBase::SetAutoGearbox(int value) {
    int result     = (value == 1);
    mIsAutoGearbox = result;
    return result;
}

// 0x4FF820. Порядок: два целых стора, затем таймер, затем обороты и фильтр.
void CarVBase::setNeutralGearBox() {
    mGearIndex      = kGearNeutral;
    mShiftPending   = 0;
    mStallCheckTime = (float)GetGameTickCount();

    // Удвоение записано сложением
    const double product = (double)mThrottle * (double)mRedlineRpm;
    const double doubled = product + product;
    // В фильтр уходит ровно то значение, что легло в mEngineRpm
    mEngineRpm = (float)doubled;
    mFilterEngineTach.AddVal(mEngineRpm, "set_NeutralGearBox:filterEngineTach");
    mEngineRpm = (float)mFilterEngineTach.Calculate();
}

// 0x4E2950 - "вектор сломан": компонента вне [-t, t] либо NaN. Тесты "c > t"
// NaN не ловят, а тесты "t < c" записаны как !(t >= c) и NaN ловят.
int Check_V(const Vector3* v, float t) {
    float x = v->x;
    float y = v->y;
    float z = v->z;
    return x > t || y > t || z > t || !(t >= x) || !(t >= y) || !(t >= z) || -x > t || -y > t || -z > t || -t > x || -t > y || -t > z;
}

// 0x4E28C1 - проверка по XY: локальная копия с z = 0, Check_V по ней; при
// нарушении в err.log (WriteLogError) уходит строка с исходными x/y/z вектора.
int Check_V_len(const Vector3* v, const char* tag, float t) {
    Vector3 vxy {v->x, v->y, 0.0f};
    int result = Check_V(&vxy, t);
    if (result) {
        char buf[1000];
        sprintf(buf, "%s\nCheck_V: lenVxy>%f \nV=%f %f %f", tag, t, v->x, v->y, v->z);
        WriteLogError(buf);
    }
    return result;
}

// 0x4F05C0. Константы: скачок > 5.0, скорость < 1.0, длина проекции <= 0.001.
// Промежуточные значения - double.
void CarVBase::UpdateVelocityDerived() {
    double speed = mVelocity.Length();
    // speed = NaN тоже гасит силы сцепки
    if (std::fabs((double)mSpeed - speed) > 5.0 || !(speed >= 1.0)) {
        mSaddleTangentForce = gZeroVector;
        mSaddleAngularForce = gZeroVector;
    }
    mSpeed = (float)speed;

    // mPlanarVelocity = mMovingZVector x (mVelocity x mMovingZVector) - компонента
    // скорости, перпендикулярная up-вектору.
    mPlanarVelocity = mMovingZVector.Cross(mVelocity.Cross(mMovingZVector));

    double len2  = mPlanarVelocity.Length();
    mPlanarSpeed = (float)len2;

    // проекция mPlanarVelocity на правый вектор кузова + её масштаб этого вектора.
    mForwardSpeed    = mPlanarVelocity.Dot(mForwardVector);
    mForwardVelocity = mForwardVector * mForwardSpeed;

    if (len2 > 0.001) {
        mMoveDirection = mPlanarVelocity / (float)len2;
    } else {
        mMoveDirection = mForwardVector;
    }
}

// 0x4F07B0 - зафиксировать снимки "текущих" скоростей и per-wheel данных.
// Возврат вызыватели игнорируют.
float* CarVBase::ApplyVelocities() {
    mCurrentVelocity        = mVelocity;
    mCurrentPlanarVelocity  = mPlanarVelocity;
    mCurrentForwardVelocity = mForwardVelocity;
    mCurrentSpeed           = mSpeed;
    mCurrentPlanarSpeed     = mPlanarSpeed;
    mCurrentForwardSpeed    = mForwardSpeed;
    mCurrentMaterialTravel  = mMaterialTravelAccum;
    float* result           = nullptr;
    if (mWheelsCount > 0) {
        for (int i = 0; i < mWheelsCount; ++i) {
            mCurrentWheelGrip[i] = mWheelGrip[i];
        }
        result = &mCurrentWheelGrip[mWheelsCount];
    }
    return result;
}

// 0x4F1E60 - задать линейную скорость. Check_V_len - варнинг о разлёте (>100).
float* CarVBase::SetVelocity(Vector3* v) {
    Check_V_len(v, "_Car_V::set_V", 100.0f);
    mVelocity = *v;
    UpdateVelocityDerived();
    return ApplyVelocities();
}

// 0x4F1F80 - задать угловую скорость.
void CarVBase::SetAngularVelocity(Vector3* v) {
    mAngVelocityLocal = *v;
    mRotationVelocity = mMatrix.TransformDir(mAngVelocityLocal * mAngScale);
    ApplyRotVelocities();
}

// --- Распределение весов колёс (wheelPos - позиции колёс, weights - веса-выход,
//     по float на колесо) ---

// 0x4EF2A0 - 3 колеса.
static float* WheelWeights3(Vector3* wheelPos, float* weights) {
    double y               = wheelPos[0].y;
    double rearY           = wheelPos[2].y;
    double frontPairWeight = rearY / (rearY - y) * 0.5;
    weights[0]             = (float)frontPairWeight;
    weights[1]             = (float)frontPairWeight;
    weights[2]             = (float)(y / (y - rearY));
    return weights;
}

// 0x4EF2D0 - 4 колеса.
static float* WheelWeights4(Vector3* wheelPos, float* weights) {
    double y               = wheelPos[0].y;
    double rearY           = wheelPos[2].y;
    double frontPairWeight = rearY / (rearY - y) * 0.5;
    weights[0]             = (float)frontPairWeight;
    weights[1]             = (float)frontPairWeight;
    double rearPairWeight  = y / (y - rearY) * 0.5;
    weights[3]             = (float)rearPairWeight;
    weights[2]             = (float)rearPairWeight;
    return weights;
}

// 0x4EF310 - 5 колёс.
static float* WheelWeights5(Vector3* wheelPos, float* weights) {
    double y          = wheelPos[4].y;
    float pairYSum    = wheelPos[2].y + wheelPos[0].y;
    double invSpan    = 1.0 / (pairYSum - (y + y));
    float invSpanF    = (float)invSpan;
    double pairWeight = -(y * invSpan) * 0.5;
    weights[0]        = (float)pairWeight;
    weights[1]        = (float)pairWeight;
    weights[2]        = (float)pairWeight;
    weights[3]        = (float)pairWeight;
    weights[4]        = pairYSum * invSpanF;
    return weights;
}

// 0x4EF360 - 6 колёс.
static float* WheelWeights6(Vector3* wheelPos, float* weights) {
    double y               = wheelPos[0].y;
    float rearYSum         = wheelPos[4].y + wheelPos[2].y;
    double invSpan         = 1.0 / (rearYSum - (y + y));
    float invSpanF         = (float)invSpan;
    double frontPairWeight = rearYSum * invSpanF * 0.5;
    weights[0]             = (float)frontPairWeight;
    weights[1]             = (float)frontPairWeight;
    double rearWeight      = -(y * invSpan) * 0.5;
    weights[2]             = (float)rearWeight;
    weights[3]             = (float)rearWeight;
    weights[4]             = (float)rearWeight;
    weights[5]             = (float)rearWeight;
    return weights;
}

// 0x4EF3C0 - N колёс (общий): вес_i = (произведение плеч |dir x pos_j|, j != i) /
// сумма. dir = направление (-saddle в локале), wheelPos = позиции колёс, weights = веса-выход.
static float* WheelWeightsN(Vector3* dir, Vector3* wheelPos, float* weights, int numW) {
    float armProduct[8];
    float armLen[8];
    for (int i = 0; i < numW; ++i) {
        armLen[i] = (float)dir->Cross(wheelPos[i]).Length();
    }
    double productSum = 0.0;
    for (int i = 0; i < numW; ++i) {
        double prod = 1.0;
        for (int j = 0; j < numW; ++j) {
            double f = (j == i) ? 1.0 : (double)armLen[j];
            prod     = f * prod;
        }
        armProduct[i] = (float)prod;
        productSum    = productSum + armProduct[i];
    }
    float invSum = (float)(1.0 / productSum);
    for (int i = 0; i < numW; ++i) {
        weights[i] = invSum * armProduct[i];
    }
    return weights + numW;
}

// 0x4EF510. dir (-saddle в локале) считается всегда, но нужен только N-колёсной
// ветке. Меньше трёх колёс идёт в 3-колёсную формулу.
float* CarVBase::CalcWheelWeights() {
    int numW    = mWheelsCount;
    Vector3 dir = mInvMatrix.TransformDir(-gWorldUp);
    float* result;
    switch (numW) {
        case 0:
        case 1:
        case 2: {
            char buf[200];
            sprintf(buf,
                "made_fsm: NUM_W=%d(<3) numberTech=%d \ntechfile=%s section=%s section_tech=%s \nnode=%s",
                numW,
                mTechId,
                gTechData[mTechId].mTechFile,
                gTechData[mTechId].mSection,
                gTechData[mTechId].mSectionTech,
                gTechData[mTechId].mCarNode);
            WriteLogError(buf);
        }
        // fall through - <3 колёс использует 3-колёсную формулу
        case 3:
            result = WheelWeights3(mWheelBasePos, mWheelWeights);
            break;
        case 4:
            result = WheelWeights4(mWheelBasePos, mWheelWeights);
            break;
        case 5:
            result = WheelWeights5(mWheelBasePos, mWheelWeights);
            break;
        case 6:
            result = WheelWeights6(mWheelBasePos, mWheelWeights);
            break;
        default:
            result = WheelWeightsN(&dir, mWheelLocalPos, mWheelWeights, numW);
            break;
    }
    return result;
}

// 0x4F0E80
int CarVBase::ApplyPoseMatrix(BlockBase* root, Matrix* pose) {
    mMatrix    = *pose;
    mInvMatrix = mMatrix.GetInverse();

    mAngVelocityLocal = mInvMatrix.TransformDir(mRotationVelocity) / mAngScale;

    mPoseRoot = root;
    CalcWheelWeights();

    for (int i = 0; i < mWheelsCount; ++i) {
        mWheelWorldPos[i]        = mMatrix.TransformPoint(mWheelLocalPos[i]);
        mWheelForceAccum[i]      = gZeroVector;
        mWheelTractionForce[i]   = 0;
        mWheelRollResistCoeff[i] = 0.01f;
        mWheelGrip[i]            = 0.5f;
        mWheelLoad[i]            = (float)((double)mWheelWeights[i] * m_fMass * 10.0);
    }
    return mWheelsCount;
}

// 0x4F1050 - то же, что ApplyPoseMatrix, без CalcWheelWeights и без mWheelLoad.
void CarVBase::ApplyPoseNoWeights(BlockBase* root, Matrix* pose) {
    mMatrix    = *pose;
    mInvMatrix = mMatrix.GetInverse();

    mAngVelocityLocal = mInvMatrix.TransformDir(mRotationVelocity) / mAngScale;

    mPoseRoot = root;

    for (int i = 0; i < mWheelsCount; ++i) {
        mWheelWorldPos[i]        = mMatrix.TransformPoint(mWheelLocalPos[i]);
        mWheelForceAccum[i]      = gZeroVector;
        mWheelTractionForce[i]   = 0.0f;
        mWheelRollResistCoeff[i] = 0.01f;
        mWheelGrip[i]            = 0.5f;
    }
}

// 0x4F81C0 - принять новую позу в состояние солвера. База принимается заново
// только когда счётчик итераций перевалил за число суб-шагов (сравнение
// знаковое). Инвертируется mMatrix (поза кузова), а не только что посчитанная
// mWorkingPose.
void CarVBase::CommitPoseToSolver(BlockBase* root, Matrix* pose) {
    if (mSolverState.mIterCounter > mSolverState.mSubstepCount) {
        ApplyPoseNoWeights(root, pose);
    }

    mSolverState.mWorkingPose    = *pose * mSolverState.mInvPoseWheel0;
    mSolverState.mWorkingInvPose = mMatrix.GetInverse();

    mSolverState.mWorldAngVel = mSolverState.mWorkingInvPose.TransformDir(mSolverState.mRotVelocity);
    mSolverState.mLocalAngVel = mSolverState.mWorldAngVel / mAngScale;
}

// 0x4E6402 - вырожденный случай (отрезок короче 0.001): проекция start на
// плоскость (planePoint, normal): out = start - dot(normal, start-planePoint)*normal.
Vector3 ProjectPointOntoPlane(const Vector3& planePoint, const Vector3& normal, const Vector3& start) {
    Vector3 d = start - planePoint;
    float s   = normal.Dot(d);
    return start - normal * s;
}

// 0x4E645E - точка пересечения отрезка [segStart, segEnd] с плоскостью
// (planePoint, normal). При вырожденном отрезке (|dir| < 0.001) - проекция.
// Масштаб t усекается до float.
Vector3 IntersectSegmentPlane(const Vector3& planePoint, const Vector3& normal, const Vector3& segStart, const Vector3& segEnd) {
    Vector3 dir = segEnd - segStart;
    float len   = (float)dir.Length();
    if (len >= 0.001) {
        dir       = dir / len;
        Vector3 w = planePoint - segStart;
        double t  = normal.DotD(w) / normal.DotD(dir);
        return segStart + dir * (float)t;
    }
    return ProjectPointOntoPlane(planePoint, normal, segStart);
}

// --- Отклик поверхности/материала под колесом ---

// 0x4EB670
static double InterpCurve(const ResponseCurve& c) {
    return c.Interp();
}

// 0x4E65A2 - параметр пересечения луча (origin вдоль dir) с плоскостью (planePt,
// normal): t = dot(normal, planePt - origin) / dot(normal, dir); out = origin +
// dir * (float)t. Полный double t отдаётся через outT.
static Vector3 IntersectRayPlaneParam(const Vector3& planePt, const Vector3& normal, const Vector3& origin, const Vector3& dir, double& outT) {
    Vector3 w = planePt - origin;
    outT      = normal.DotD(w) / normal.DotD(dir);
    return origin + dir * (float)outT;
}

// 0x502300 - попадает ли отрезок [ptA..ptB] в ориентированную выпуклую зону
// (лужа/грязь), заданную 4 углами corner[4]. Строит рёбра E[i] (нормированные;
// E[2..3] = -E[0..1]), боковые нормали N[i] = RotationZ(90) * E[i] (N[2..3] = -N[0..1]);
// зона = пересечение 4 полупространств dot(N[i], p - corner[i]) < 0. Попадание,
// если (1) любая конечная точка внутри всех 4 плоскостей, или (2) отрезок
// пересекает боковую грань в её пределах [0, L[i]] по проекции на ребро.
// Единственный вызыватель - WheelSurfaceResponse.
static int WheelInPuddleZone(const Vector3* corner, const Vector3& ptA, const Vector3& ptB) {
    Matrix M = Matrix::RotationZ(1.5707964f);
    Vector3 E[4];
    float L[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    for (int i = 0; i < 4; ++i) {
        if (i < 2) {
            E[i] = corner[i + 1] - corner[i];
            L[i] = (float)E[i].Length();
            if (L[i] != 0.0f)
                E[i] = E[i] * (1.0f / L[i]);
        } else {
            E[i] = -E[i - 2];
            L[i] = L[i - 2];
        }
    }
    Vector3 N[4];
    for (int i = 0; i < 4; ++i) {
        if (i < 2)
            N[i] = M.TransformPoint(E[i]);
        else
            N[i] = -N[i - 2];
    }
    // Обе конечные точки: внутри всех 4 боковых плоскостей (dot < 0)?
    bool insideA = true;
    for (int i = 0; i < 4; ++i) {
        double s = N[i].Dot(ptA - corner[i]);
        insideA  = insideA && (s < 0.0);
    }
    if (insideA)
        return 1;
    bool insideB = true;
    for (int i = 0; i < 4; ++i) {
        double s = N[i].Dot(ptB - corner[i]);
        insideB  = insideB && (s < 0.0);
    }
    if (insideB)
        return 1;
    // Пересечение отрезка с 4 боковыми плоскостями.
    Vector3 dir  = ptB - ptA;
    float segLen = (float)dir.Length();
    if (segLen == 0.0f)
        return 0;
    dir = dir * (float)(1.0 / segLen); // нормализация направления
    int result[4];
    for (int i = 0; i < 4; ++i) {
        double t;
        Vector3 ipt = IntersectRayPlaneParam(corner[i], N[i], ptA, dir, t);
        int flag    = (t >= 0.0 && t <= (double)segLen) ? 1 : 0;
        if (flag) {
            // Проекция точки пересечения на ребро должна лежать в [0, L[i]].
            double s = E[i].Dot(ipt - corner[i]);
            if (s < 0.0 || s > (double)L[i])
                flag = 0;
        }
        result[i] = flag;
    }
    return result[0] || result[1] || result[2] || result[3];
}

// 0x503A30. Поиск комнаты для точки пробы колеса вдоль отрезка
// [mPrevMatrix.pos -> *worldPt] по комнате-подсказке mRoomHint.
int CarVBase::ProbeWheelRoom(Vector3* worldPt, BlockRoom** outRoom) {
    ColPoint q;
    q.mMatrix   = kIdentityMatrix;
    q.mSegStart = mPrevMatrix.pos;
    q.mSegEnd   = *worldPt;
    q.mHitOwner = nullptr;
    q.mRadius   = 0.0f;

    BlockRoom* hint = mRoomHint;
    if (!hint) {
        *outRoom = hint; // = nullptr
        return 1;
    }

    int r           = hint->ProcessColPoint(0, q);
    BlockRoom* room = q.mRoomBlock;
    if ((r & kColHitRoom) != 0 && !q.mRoomBlock) {
        mStuckFlag = 1; // комната найдена, но конкретный блок пуст -> застревание
        room       = hint;
    }

    if ((r & kColHit) != kColHit) { // нет геометрического попадания
        *outRoom = (r & kColHitRoom) ? room : hint;
        return 1;
    }

    // Геометрическое попадание: комната + перезапись точки контактом.
    *outRoom = (r & kColHitRoom) ? room : hint;
    *worldPt = q.mHitPoint;
    return 0;
}

// 0x503B50. Plane-fallback: усреднить контакты валидных колёс в опорную плоскость
// и синтезировать ColPoint-результат через IntersectSegmentPlane.
int CarVBase::PlaneFallbackColPoint(ColPoint* out) {
    Vector3 pos[8]; // позиции контактов валидных колёс
    Vector3 nrm[8]; // нормали контактов
    int idx[8];     // индексы валидных колёс (первый - шаблон ColPoint)
    int validCount = 0;

    for (int i = 0; i < mWheelsCount; ++i) {
        if (mWheelContactValid[i] && mWheels[i].mHasContact) {
            idx[validCount] = i;
            pos[validCount] = mWheels[i].mContactPoint;
            nrm[validCount] = mWheels[i].mContactNormal;
            ++validCount;
        }
    }
    if (!validCount) {
        return 0;
    }

    Vector3 avgPos = gZeroVector;
    Vector3 avgNrm = gZeroVector;
    if (validCount == 1) {
        avgPos = pos[0];
        avgNrm = nrm[0];
    } else {
        for (int j = 0; j < validCount; ++j) {
            avgPos += pos[j];
            avgNrm += nrm[j];
        }
        float inv = (float)validCount;
        avgPos    = avgPos / inv;
        avgNrm    = avgNrm / inv;
    }

    // Шаблон результата: сохранённый ColPoint первого валидного колеса, иначе identity.
    int first = idx[0];
    if (mWheels[first].mStoredHit.mHitShapeParams) {
        *out = mWheels[first].mStoredHit;
    } else {
        out->mHitShapeParams    = nullptr;
        out->mHitShapeData      = nullptr;
        out->mRadius            = 0.0f;
        out->mMatrix            = kIdentityMatrix;
        out->mHitFaceId         = 0;
        out->mHitOwner          = nullptr;
        out->mQueryObject       = nullptr;
        out->mRoomTransition[0] = 0;
    }

    // Пересечение сегмента запроса out с опорной плоскостью (avgPos, avgNrm).
    out->mHitPoint  = IntersectSegmentPlane(avgPos, avgNrm, out->mSegStart, out->mSegEnd);
    out->mHitNormal = avgNrm;
    return 1;
}

// --- Тяга/сила колеса по material-id ---

// 0x5073C0 - кривая сопротивления качению: speed/(speed+20) * (speed+6) /
// (2*(speed+3)) * coeff; знаменатель = (speed+3)+(speed+3).
double RollingResistanceCurve(float speed, float coeff) {
    return (double)speed / ((double)speed + 20.0) * ((double)speed + 6.0) / (((double)speed + 3.0) + ((double)speed + 3.0)) * coeff;
}

// 0x503590. Тяга/сила колеса по material-id.
void CarVBase::PerWheelTraction(ColPoint* hit, int wheelIdx, int materialOverride) {
    const int wheel = wheelIdx;

    mWheelTractionForce[wheel] = 0.0f;
    mWheelForceAccum[wheel]    = gZeroVector;

    const ShapeParams* sp = hit->mHitShapeParams;
    if (!sp) {
        return;
    }

    // Скорость проскальзывания колеса (кламп сверху 10; NaN не клампится).
    float slipSpeed = mWheelContactSpeed[wheel];
    if (slipSpeed > 10.0f) {
        slipSpeed = 10.0f;
    }

    const float L    = mWheelRollSpeed[wheel];
    const float W    = mWheelLoad[wheel];
    const float S    = mWheelRollResistCoeff[wheel]; // 0.01
    const float U    = mWheelGrip[wheel];            // кап (0.5)
    const float mass = m_fMass;
    const int atStop = mWheelAirborne[wheel];        // колесо на упоре подвески

    const int material = materialOverride ? materialOverride : sp->mParam;

    switch (material) {
        case 1:
        case 8:
            if (!atStop) {
                double resistForce         = RollingResistanceCurve(L, S) * W;
                mWheelTractionForce[wheel] = (float)(-resistForce);
            }
            break;

        case 2:
            if (!atStop) {
                double resistBase          = (double)L / ((double)L + 10.0) * S * W;
                double stopThreshold       = GetClampedFrameDt() * resistBase * 32.0 / mass + 0.01;
                double resistForce         = ((double)slipSpeed > stopThreshold) ? resistBase
                                                                                 : ((double)slipSpeed / stopThreshold) * ((double)slipSpeed / stopThreshold) * resistBase;
                mWheelTractionForce[wheel] = (float)(-resistForce);
            }
            break;

        case 6:
        case 10:
        case 11:
            if (!atStop) {
                double resistBase          = (double)L / ((double)L + 20.0) * S * W;
                double stopThreshold       = GetClampedFrameDt() * resistBase * 32.0 / mass + 0.01;
                double resistForce         = ((double)slipSpeed > stopThreshold) ? resistBase
                                                                                 : ((double)slipSpeed / stopThreshold) * ((double)slipSpeed / stopThreshold) * resistBase;
                mWheelTractionForce[wheel] = (float)(-resistForce);
            }
            break;

        case 3:
            if (!atStop) {
                double resistBase          = (double)S * W * ((double)slipSpeed + 5.0) * 0.2;
                double stopThreshold       = GetClampedFrameDt() * resistBase * 32.0 / mass; // без +0.01
                double resistForce         = ((double)slipSpeed > stopThreshold) ? resistBase
                                                                                 : ((double)slipSpeed / stopThreshold) * ((double)slipSpeed / stopThreshold) * resistBase;
                mWheelTractionForce[wheel] = (float)(-resistForce);
            }
            break;

        case 4:
        case 7:
        case 9: {
            double rollResist = 0.0;
            if (!atStop) {
                double rollCoeff      = (double)L / ((double)L + 20.0) * S;
                double cappedResist   = (rollCoeff > U) ? (double)W * U : rollCoeff * W; // NaN -> rollCoeff*W
                double cappedBase     = cappedResist;
                double stopThreshold4 = GetClampedFrameDt() * cappedBase * 32.0 / mass + 0.01;
                rollResist            = ((double)slipSpeed > stopThreshold4) ? cappedBase
                                                                             : ((double)slipSpeed / stopThreshold4) * ((double)slipSpeed / stopThreshold4) * cappedBase;
            }
            double sinkDepth = 0.5;
            if (4u * (uint32)sp->mValueCount > 8u && sp->mValues) {
                sinkDepth = ((double)FloatFromBits(sp->mValues[2]) - hit->mHitPoint.z) * 0.5;
            }
            double term                = sinkDepth * ((double)L * L / ((double)L + 20.0) * mWheelNormalForceCoeff) * 15000.0;
            mWheelTractionForce[wheel] = (float)(-(term + rollResist));
            break;
        }

        case 12:
            if (!atStop) {
                double resistForce         = std::sqrt((double)slipSpeed) * ((double)S * W);
                mWheelTractionForce[wheel] = (float)(-resistForce);
            }
            break;

        case 13:
            if (!atStop) {
                const MaterialDecayRec& rec = WheelDamageRec(wheel);
                if (!mWheelDeflating[wheel] && rec.mValue != rec.mSource) {
                    mTirePunctureEvent            = 1;
                    mWheelDeflating[wheel]        = 1;
                    mWheelDeflateStartTime[wheel] = (float)(GetGameTickCount() - 2.0 * (double)rec.mFraction);
                }
                double resistForce         = std::sqrt((double)slipSpeed) * ((double)S * W);
                mWheelTractionForce[wheel] = (float)(-resistForce);
            }
            break;

        default:
            break;
    }

    // Сила тяги = скаляр mWheelTractionForce вдоль направления колеса, в аккумулятор mWheelForceAccum.
    const Vector3& dir = mWheelVelocityDir[wheel];
    mWheelForceAccum[wheel] += dir * mWheelTractionForce[wheel];

    // Анти-компонент по записи повреждения колеса (WheelDamageRec) при mSuspRefHeight > 0.
    const MaterialDecayRec& rec = WheelDamageRec(wheel);
    if (rec.mValue != 0 && mSuspRefHeight[wheel] > 0.0f) {
        double damageDrag = (double)W * L * 5.0 / ((double)L + 5.0) * ((double)rec.mValue / (double)rec.mSource);
        mWheelForceAccum[wheel] -= dir * (float)damageDrag;
    }
}

// --- Проба земли под колесом ---

// 0x4E25F6 - отладочный логгер warn.log
static void ProbeTraceLog(const char* s) {
    WriteLogString(s);
}

// Разнос точки контакта колеса к краю пятна (полтолщины колеса вдоль мировой оси X).
// Чётные колёса добавляют смещение, нечётные вычитают.
static void SpreadContactPatch(CarVBase* car, ColPoint& q, int wheelIdx) {
    if (wheelIdx > 5) {
        return;
    }
    const Matrix& M    = car->mMatrix;
    const TechData& td = gTechData[car->mTechId];
    float thick        = (wheelIdx <= 1) ? td.mFrontWheelThickness : td.mRearWheelThickness;
    float h            = thick * 0.5f;
    const Vector3 t    = M.TransformDir(gWorldRight * h);

    if ((wheelIdx & 1) == 0) {
        q.mHitPoint = q.mHitPoint + t;
    } else {
        q.mHitPoint = q.mHitPoint - t;
    }
}

bool CarVBase::IsWheelSkidding(int32 w) const {
    constexpr double kSkidSlipAngle = 0.174533; // 10 градусов
    return (mWheelSliding[w] != 0 && std::fabs(static_cast<double>(mWheelSlipAngle[w])) > kSkidSlipAngle) || mWheelSlipFlag[w] != 0;
}

// 0x502810. Отклик поверхности/материала под колесом.
// Возврат - эффективный material-id (13 при попадании в лужу, иначе sp->mParam).
int CarVBase::WheelSurfaceResponse(ColPoint* hit, int wheelIdx) {
    const int w             = wheelIdx;
    const float skidAccumIn = mWheelSkidAccum[w]; // скид-аккумулятор на входе (кэш)
    mWheelForceAccum[w]     = gZeroVector;
    mWheelTractionForce[w]  = 0.0f;
    mWheelSkidState[w]      = 0;
    ShapeParams* sp         = hit->mHitShapeParams;
    if (!sp) {
        return 0;
    }

    float slipSpeed = mWheelContactSpeed[w]; // модуль проскальзывания (кламп 10)
    if (slipSpeed > 10.0f) {
        slipSpeed = 10.0f;
    }
    const float frameDt      = (float)GetClampedFrameDt();
    const float longSlipAbs  = (float)std::fabs((double)mWheelLongSlip[w]);
    const float latSlipAbs   = (float)std::fabs((double)mWheelLateralSlip[w]);
    mWheelRollResistCoeff[w] = 0.01f;
    mWheelGrip[w]            = (gSurfaceCfgFlag == 1) ? 0.3f : 0.5f;
    int materialId           = sp->mParam; // material id (возврат)

    // Зоны луж: если снимок контакта колеса валиден - тест по всем зонам.
    if (mWheelsSnapshot[w].mHasContact != 0) {
        Vector3 ptA = mWheelsSnapshot[w].mContactPoint;
        Vector3 ptB = hit->mHitPoint;
        int cnt     = mCabState.mPuddleCount;
        for (int j = 0; j < cnt; ++j) {
            if (WheelInPuddleZone(mCabState.mPuddleCorners[j], ptA, ptB)) {
                materialId = 13;
            }
        }
    }

    // Обновить коэф. из ShapeParams (второе чтение) + скид-след + интеграция
    // аккумуляторов - общий хвост для материалов 1/5/8.
    auto sharedSurfaceBlock = [&]() {
        unsigned vc             = (unsigned)(4 * sp->mValueCount);
        const int32* surfCoeffs = nullptr;
        if (vc >= 8) {
            if (sp->mParam == 8) {
                if (vc == 16) {
                    surfCoeffs = sp->mValues + 2;
                }
            } else {
                surfCoeffs = sp->mValues;
            }
            if (surfCoeffs) {
                mWheelGrip[w]            = FloatFromBits(surfCoeffs[0]);
                mWheelRollResistCoeff[w] = FloatFromBits(surfCoeffs[1]);
                if (gSurfaceCfgFlag == 1) {
                    mWheelGrip[w] = (float)((double)mWheelGrip[w] * 0.6);
                }
            }
        }
        if (mCabState.mIsPlayerDriven && IsWheelSkidding(w) && !mWheelAirborne[w]) {
            mWheelSkidState[w] = 2;
        }
        float skidVelCap, skidSpan;
        int mode = mCabState.mSurfaceMode;
        if (mode == 2) {
            skidVelCap = (float)((double)slipSpeed * 0.003);
            skidSpan   = (float)((double)mSuspTravelMax[w] * 0.05);
        } else if (mode == 1) {
            skidVelCap = (float)((double)slipSpeed * 0.03);
            skidSpan   = (float)((double)mSuspTravelMax[w] * 0.1);
        } else {
            skidSpan   = (float)((double)mSuspTravelMax[w] * 0.2);
            skidVelCap = slipSpeed;
        }
        float skidRatio  = (float)(std::fabs((double)skidAccumIn) / skidSpan);
        mWheelSkidVel[w] = (float)((1.0 - (double)skidRatio) * mWheelSkidVel[w]);
        int r            = KingRand();
        mWheelSkidVel[w] = (float)(((double)r * 0.000030518509 - ((double)skidAccumIn + skidSpan) / ((double)skidSpan + skidSpan)) * (std::sqrt((double)skidRatio) * 0.9 + 0.1) * (0.1 / ((double)frameDt + 0.01) * slipSpeed / ((double)slipSpeed + 10.0)) + mWheelSkidVel[w]);
        if (mWheelSkidVel[w] > skidVelCap)
            mWheelSkidVel[w] = skidVelCap;
        if (-skidVelCap > mWheelSkidVel[w])
            mWheelSkidVel[w] = -skidVelCap;
        mWheelSkidAccum[w] = (float)((double)frameDt * mWheelSkidVel[w] + mWheelSkidAccum[w]);
        if (mWheelSkidAccum[w] > 0.02f)
            mWheelSkidAccum[w] = 0.02f;
        if (mWheelSkidAccum[w] < -0.02f)
            mWheelSkidAccum[w] = -0.02f;
    };

    if (sp->mFlags == 1) {
        const int mat = sp->mParam; // материал для switch/индексов (может != materialId)
        if (materialId > 0 && materialId <= 13) {
            mWheelRollResistCoeff[w] = (float)((double)latSlipAbs * gMaterialCoeff[mat + 14] + (double)longSlipAbs * gMaterialCoeff[mat]);
            int idx                  = mat + 14 * gSurfaceCfgFlag + 28 * mMaterialCurve.mIndex;
            mWheelGrip[w]            = gMaterialTable[idx];
        }
        switch (mat) {
            case 1:
            case 5:
                sharedSurfaceBlock();
                break;

            case 2: // грязь/мягкая поверхность
                if (InterpCurve(mMaterialCurve) == 2.0) {
                    mWheelRollResistCoeff[w] = (float)((double)mWheelRollResistCoeff[w] * 0.6666666666666666);
                }
                if (4 * sp->mValueCount == 8) {
                    mWheelGrip[w]            = FloatFromBits(sp->mValues[0]);
                    mWheelRollResistCoeff[w] = FloatFromBits(sp->mValues[1]);
                }
                if (!mWheelAirborne[w]) {
                    bool c = IsWheelSkidding(w);
                    if (mCabState.mIsPlayerDriven && c)
                        mWheelSkidState[w] = 1;
                    if (mCabState.mIsPlayerDriven && c && !mWheelAirborne[w])
                        mWheelSkidState[w] = 2;
                    float skidVelCap, skidSpan;
                    int mode = mCabState.mSurfaceMode;
                    if (mode == 2) {
                        skidVelCap = (float)((double)slipSpeed * 0.05);
                        skidSpan   = (float)((double)mSuspTravelMax[w] * 0.05);
                    } else if (mode == 1) {
                        skidVelCap = (float)((double)slipSpeed * 0.1);
                        skidSpan   = (float)((double)mSuspTravelMax[w] * 0.2);
                    } else {
                        skidVelCap = (float)((double)slipSpeed * 0.5);
                        skidSpan   = (float)((double)mSuspTravelMax[w] * 0.5);
                    }
                    float skidRatio  = (float)(std::fabs((double)skidAccumIn) / skidSpan);
                    mWheelSkidVel[w] = (float)((1.0 - (double)skidRatio) * mWheelSkidVel[w]);
                    int r            = KingRand();
                    double rateBase  = 0.1 / ((double)frameDt + 0.01) * slipSpeed;
                    mWheelSkidVel[w] = (float)(((double)r * 0.000030518509 - ((double)skidAccumIn + skidSpan) / ((double)skidSpan + skidSpan)) * (std::sqrt((double)skidRatio) * 0.9 + 0.1) * ((rateBase + rateBase) / ((double)slipSpeed + 10.0)) + mWheelSkidVel[w]);
                    if (mWheelSkidVel[w] > skidVelCap)
                        mWheelSkidVel[w] = skidVelCap;
                    if (-skidVelCap > mWheelSkidVel[w])
                        mWheelSkidVel[w] = -skidVelCap;
                    mWheelSkidAccum[w] = (float)((double)frameDt * mWheelSkidVel[w] + mWheelSkidAccum[w]);
                    if (mWheelSkidAccum[w] > 0.1f)
                        mWheelSkidAccum[w] = 0.1f;
                    if (mWheelSkidAccum[w] < -0.1f)
                        mWheelSkidAccum[w] = -0.1f;
                }
                break;

            case 3: // твёрдая/мокрая (асфальт)
                if (4 * sp->mValueCount == 8) {
                    mWheelGrip[w]            = FloatFromBits(sp->mValues[0]);
                    mWheelRollResistCoeff[w] = FloatFromBits(sp->mValues[1]);
                }
                if (!mWheelAirborne[w]) {
                    bool c = (mWheelSliding[w] != 0 && std::fabs((double)mWheelLateralSlip[w]) > 0.2) || mWheelSlipFlag[w] != 0;
                    if (mCabState.mIsPlayerDriven && c)
                        mWheelSkidState[w] = 1;
                    if (mCabState.mIsPlayerDriven && c && !mWheelAirborne[w])
                        mWheelSkidState[w] = 2;
                }
                break;

            case 4: // трава/песок
            case 7:
            case 9:
                if (!mWheelAirborne[w]) {
                    if (4 * sp->mValueCount == 8) {
                        mWheelGrip[w]            = FloatFromBits(sp->mValues[0]);
                        mWheelRollResistCoeff[w] = FloatFromBits(sp->mValues[1]);
                    }
                    float skidSpan, skidVelCap;
                    if (mat == 9) {
                        skidSpan   = 0.050000001f;
                        skidVelCap = 2.0f;
                    } else {
                        skidSpan   = 0.30000001f;
                        skidVelCap = 10.0f;
                    }
                    float skidRatio  = (float)(std::fabs((double)skidAccumIn) / skidSpan);
                    mWheelSkidVel[w] = (float)((1.0 - (double)skidRatio) * mWheelSkidVel[w]);
                    int r            = KingRand();
                    mWheelSkidVel[w] = (float)(((double)r * 0.000030518509 - ((double)skidAccumIn + skidSpan) / ((double)skidSpan + skidSpan)) * ((double)slipSpeed * 5.0 / ((double)slipSpeed + 10.0)) * ((double)skidRatio * 0.9 + 0.1) + mWheelSkidVel[w]);
                    if (mWheelSkidVel[w] > skidVelCap)
                        mWheelSkidVel[w] = skidVelCap;
                    if (-skidVelCap > mWheelSkidVel[w])
                        mWheelSkidVel[w] = -skidVelCap;
                    mWheelSkidAccum[w] = (float)((double)frameDt * mWheelSkidVel[w] + mWheelSkidAccum[w]);
                    if (mWheelSkidAccum[w] > skidSpan)
                        mWheelSkidAccum[w] = skidSpan;
                    if (-skidSpan > mWheelSkidAccum[w])
                        mWheelSkidAccum[w] = -skidSpan;
                }
                break;

            case 6: // лёд/очень скользко
            case 10:
            case 11:
                if (4 * sp->mValueCount == 8) {
                    mWheelGrip[w]            = FloatFromBits(sp->mValues[0]);
                    mWheelRollResistCoeff[w] = FloatFromBits(sp->mValues[1]);
                }
                if (!mWheelAirborne[w]) {
                    float skidRatio  = (float)(std::fabs((double)skidAccumIn) * 4.999999925494195);
                    mWheelSkidVel[w] = (float)((1.0 - (double)skidRatio) * mWheelSkidVel[w]);
                    int r            = KingRand();
                    mWheelSkidVel[w] = (float)(((double)r * 0.000030518509 - ((double)skidAccumIn + 0.2) * 2.5) * ((double)slipSpeed / ((double)slipSpeed + 10.0)) * (std::sqrt((double)skidRatio) * 0.9 + 0.1) + mWheelSkidVel[w]);
                    if (mWheelSkidVel[w] > 10.0f)
                        mWheelSkidVel[w] = 10.0f;
                    if (mWheelSkidVel[w] < -10.0f)
                        mWheelSkidVel[w] = -10.0f;
                    mWheelSkidAccum[w] = (float)((double)frameDt * mWheelSkidVel[w] + mWheelSkidAccum[w]);
                    if (mWheelSkidAccum[w] > 0.30000001f)
                        mWheelSkidAccum[w] = 0.30000001f;
                    if (mWheelSkidAccum[w] < -0.30000001f)
                        mWheelSkidAccum[w] = -0.30000001f;
                }
                break;

            case 8: // наезд на мину: запись попадания + частица + общий хвост
                if (!mWheelAirborne[w]) {
                    bool doEmit;
                    if (mCabState.mIsPlayerDriven) {
                        doEmit = true;
                    } else {
                        // Чем ближе бот к игроку, тем реже он подрывается; ближе 15 - никогда
                        double thr = 15.0 / ((GetPlayerReferencePos() - mMatrix.pos).Length() + 0.1);
                        doEmit     = (double)KingRand() * 0.000030518509 > thr;
                    }
                    if (doEmit) {
                        mMineHitId   = 1;
                        mMineImpulse = hit->mHitNormal * 4000.0f;
                        mMineHitPos  = hit->mHitPoint;
                        if (4 * sp->mValueCount >= 4) {
                            mMineHitId = sp->mValues[0];
                        }
                        if (4 * sp->mValueCount >= 8) {
                            mMineImpulse = hit->mHitNormal * FloatFromBits(sp->mValues[1]);
                        }
                        // Масштаб импульса мины массой (in place), затем /dt.
                        float scaleMass      = (float)((double)m_fMass * 0.00039999999);
                        mMineImpulse         = mMineImpulse * scaleMass;
                        Vector3 mineForce    = mMineImpulse / frameDt;
                        Vector3 mineHitLocal = mInvMatrix.TransformPoint(mMineHitPos);
                        mCabState.AddExtForce(mineHitLocal, mineForce, gZeroVector);
                    }
                }
                sharedSurfaceBlock();
                break;

            default:
                break;
        }
    }

    // Хвост: масштаб коэф. сцепления кривой отклика + режим, копия аккумулятора.
    double grip   = InterpCurve(mMaterialCurve) * (double)mWheelGrip[w] * (double)gSurfaceRespMul;
    mWheelGrip[w] = (float)grip;
    int mode      = mCabState.mSurfaceMode;
    int rp        = sp->mParam;
    if (mode == 2 && (rp == 1 || rp == 5)) {
        mWheelGrip[w] = (float)(grip * 1.5 + 0.3);
    } else if (mode != 0) {
        mWheelGrip[w] = (float)(grip * 1.1 + 0.1);
    }
    mWheelSkidAccumCopy[w] = mWheelSkidAccum[w];
    return materialId;
}

// 0x503EC0. Ядро пробы земли под колесом.
int CarVBase::ProbeWheelGround(int queryOnly, Vector3* worldPtIn, BlockContainer* root, int wheelIdx) {
    const int wheel = wheelIdx;
    WheelContact& w = mWheels[wheel];
    const Matrix& M = mMatrix;

    Vector3 probePt = *worldPtIn; // рабочая копия точки пробы
    ColPoint q;
    double startTime = GameTimeMs();

    // Направление пробы = седловые оси в мировой ориентации кузова.
    const Vector3 probeDir = M.TransformDir(gWorldUp);

    // Корень поиска: если не задан - искать комнату для смещённой седлом точки.
    if (!root) {
        Vector3 worldPt = probePt + gWorldUp;
        BlockRoom* room = nullptr;
        if (!ProbeWheelRoom(&worldPt, &room)) {
            w.mProbeRoot                 = nullptr;
            w.mHasContact                = 0;
            w.mContactPending            = 0;
            w.mStoredHit.mHitShapeParams = nullptr;
            w.mContactPoint              = probePt;
            w.mContactNormal             = probePt;
            ++gProbeIterCount;
            gProbeAccumTime += GameTimeMs() - startTime;
            return 2; // вне мира
        }
        root = room;  // неявный upcast BlockRoom* -> BlockContainer*
    }

    if (mStuckFlag) { // застревание (комната потеряна)
        ++gProbeIterCount;
        gProbeAccumTime += GameTimeMs() - startTime;
        return 0;
    }

    int i;
    for (i = 1; i <= 3; ++i) {
        q.mMatrix          = kIdentityMatrix;
        double sp          = std::sqrt((double)mSpeed);
        float probeHalfLen = (float)((sp * GetClampedFrameDt() + mSuspRefHeight[wheel]) * (double)(i * i) + 1.0);
        q.mHitOwner        = nullptr;
        q.mRadius          = 0.0f;

        // Седловый отрезок пробы, расширяющийся с итерацией.
        const Vector3 s = probeDir * probeHalfLen;
        q.mSegStart     = probePt + s;
        q.mSegEnd       = probePt - s;
        q.mQueryObject  = mCabState.mQueryOwner;
        q.mRoomBlock    = mCabState.mUseRoomHint != 0 ? static_cast<BlockRoom*>(root) : nullptr;

        int flags;
        if (!mWheelContactValid[wheel]) {
            flags = PlaneFallbackColPoint(&q);                      // plane-fallback колеса
        } else if (!mCabState.mUseRoadTrace) {
            flags = root->ProcessColPoint(kColQueryGeometry, q);    // прямой запрос по корню (слот 13)
        } else {
            flags = TraceRoadCollision(root, kColQueryGeometry, q); // дорожная + статическая трасса
            if (flags & kColHit) {
                if (gConfTraceRoad > 1) {
                    char b[300];
                    sprintf(b, "\n %d road", wheel);
                    ProbeTraceLog(b);
                }
            } else {
                flags = TraceObjCollision(root, kColQueryGeometry, q);
                if (flags & kColHit) {
                    if (gConfTraceRoad > 1) {
                        char b[300];
                        sprintf(b, "\n %d wall", wheel);
                        ProbeTraceLog(b);
                    }
                    if (!q.mHitShapeParams)
                        q.mHitShapeParams = gDefaultObjShapeParams;
                }
            }
            if ((flags & kColHit) && gConfTraceRoad > 1) {
                char b[300];
                if (q.mHitShapeParams) {
                    sprintf(b, " %d-%d", q.mHitShapeParams->mFlags, q.mHitShapeParams->mParam);
                    ProbeTraceLog(b);
                }
                sprintf(b, " %f %f %f", q.mHitPoint.x, q.mHitPoint.y, q.mHitPoint.z);
                ProbeTraceLog(b);
            }
        }

        if ((flags & kColHit) == kColHit) {
            // Геометрическое попадание. Дебаунс: коммит только если колесо уже было
            // в контакте (иначе взвести mContactPending и вернуть 0 - контакт на следующем кадре).
            if (w.mHasContact != 0 || w.mContactPending != 0) {
                w.mProbeRoot      = root;
                w.mStoredHit      = q;
                w.mContactPoint   = q.mHitPoint;
                w.mHasContact     = 1;
                w.mContactPending = 0;
                w.mContactNormal  = q.mHitNormal;
                if (!queryOnly) {
                    SpreadContactPatch(this, q, wheel);        // разнос пятна по толщине колеса
                    int mat = WheelSurfaceResponse(&q, wheel); // surface-эффекты (отдаёт material-id)
                    PerWheelTraction(&q, wheel, mat);
                }
                mWheelProbeCache[wheel] = q; // кэш последней пробы
                gProbeIterCount += i;
                gProbeAccumTime += GameTimeMs() - startTime;
                return 1;
            }
            w.mContactPending = 1;
            gProbeAccumTime += GameTimeMs() - startTime;
            return 0;
        }
        // Промах - следующая (расширенная) итерация.
    }

    // 3 промаха подряд.
    if (w.mHasContact == 0 || w.mContactPending != 0) {
        // Нет валидного прошлого контакта - очистить запись.
        w.mProbeRoot                 = nullptr;
        w.mContactPoint              = gZeroVector;
        w.mContactNormal             = gZeroVector;
        w.mHasContact                = 0;
        w.mContactPending            = 0;
        w.mStoredHit.mHitShapeParams = nullptr;
        gProbeIterCount += i - 1;
        gProbeAccumTime += GameTimeMs() - startTime;
        return 0;
    }

    // Проекция пробы на плоскость прошлого контакта колеса.
    Vector3 hit      = IntersectSegmentPlane(w.mContactPoint, w.mContactNormal, probePt + probeDir, probePt - probeDir);
    const Vector3 d  = probePt - hit;
    double offsetLen = d.Length();
    const Vector3& n = w.mContactNormal;
    double dot1      = n.Dot(d);
    double dot2      = n.Dot(probeDir);
    if (dot1 > 0.0 && dot2 > 0.0 && !(offsetLen >= (double)mSuspTravelMax[wheel] + mSuspRefHeight[wheel])) {
        w.mProbeRoot      = root;
        w.mContactPoint   = hit;
        w.mHasContact     = 1;
        w.mContactPending = 1;
        gProbeIterCount += i - 1;
        gProbeAccumTime += GameTimeMs() - startTime;
        return 1;
    }

    // Плоскость не подошла - очистить контакт.
    w.mProbeRoot                 = nullptr;
    w.mHasContact                = 0;
    w.mContactPending            = 0;
    w.mStoredHit.mHitShapeParams = nullptr;
    gProbeIterCount += i - 1;
    gProbeAccumTime += GameTimeMs() - startTime;
    return 0;
}

// 0x4F2030. Проба контакта подвески по колёсам. Кламп нижней границы mSuspTravel
// записан как !(x >= 0): NaN тоже клампится в 0.
int CarVBase::ProcessWheelSuspension(int reset, const Vector3* planePoint, const Vector3* axis) {
    m_vTopVector   = *axis;
    mMovingZVector = *axis;

    for (int i = 0; i < mWheelsCount; ++i) {
        // Поверхность под колесом на прежнем месте принадлежит участку карты, который могут выгрузить раньше
        // первой пробы на новом, а брызги и сцепление берут поверхность из этого кэша
        mWheelProbeCache[i].mHitShapeParams = nullptr;
        if (reset) {
            mWheelForceAccum[i]      = gZeroVector;
            mWheelTractionForce[i]   = 0;
            mWheelRollResistCoeff[i] = 0.01f;
            mWheelGrip[i]            = 0.5f;
        }

        // Верхняя/нижняя седловые точки колеса: локальная позиция колеса
        // +/- up*100, трансформированная матрицей позы.
        const Vector3 s     = gWorldUp * 100.0f;
        const Vector3 upper = mMatrix.TransformPoint(mWheelBasePos[i] + s);
        const Vector3 lower = mMatrix.TransformPoint(mWheelBasePos[i] - s);

        // Нормаль седловой оси и её сонаправленность с axis.
        Vector3 nrm = (lower - upper).Normalized();
        double d    = nrm.Dot(*axis);

        if (std::fabs(d) >= 0.001000000047497451) { // NaN -> else (нет контакта)
            // Контакт: точка = пересечение седлового отрезка с опорной плоскостью.
            mWheels[i].mContactPoint              = IntersectSegmentPlane(*planePoint, *axis, upper, lower);
            mWheels[i].mHasContact                = 1;
            mWheels[i].mContactNormal             = *axis;
            mWheels[i].mContactPending            = 0;
            mWheels[i].mStoredHit.mHitShapeParams = nullptr;
            mWheels[i].mProbeRoot                 = 0;

            mWheelWorldPos[i] = mWheels[i].mContactPoint;
            mWheelLocalPos[i] = mInvMatrix.TransformPoint(mWheelWorldPos[i]);                 // локальная позиция контакта

            mSuspTravel[i]    = mWheelBasePos[i].z - mSuspRefHeight[i] - mWheelLocalPos[i].z; // ход подвески
            mWheelAirborne[i] = 0;
            if (!(mSuspTravel[i] >= 0.0f)) {                                                  // NaN -> кламп
                mSuspTravel[i] = 0.0f;
            }
            if (mSuspTravel[i] > (double)mSuspTravelMax[i]) {
                mSuspTravel[i]    = mSuspTravelMax[i];
                mWheelAirborne[i] = 1; // колесо на верхнем упоре
            }
        } else {
            // Нет контакта: колесо обнуляется, снимок, ход = максимум.
            mWheels[i].mHasContact                = 0;
            mWheels[i].mContactPending            = 0;
            mWheels[i].mContactPoint              = gZeroVector;
            mWheels[i].mContactNormal             = gZeroVector;
            mWheels[i].mStoredHit.mHitShapeParams = nullptr;
            mWheels[i].mProbeRoot                 = 0;
            mWheelsSnapshot[i]                    = mWheels[i];
            mWheelAirborne[i]                     = 1;
            mSuspTravel[i]                        = mSuspTravelMax[i];
            mWheelWorldPos[i]                     = mWheels[i].mContactPoint;
            mPrevWheelWorldPos[i]                 = mWheels[i].mContactPoint;
        }
    }
    return mWheelsCount;
}

// 0x4F0890
void CarVBase::DeriveBodyFrame() {
    mInvMatrix = mMatrix.GetInverse();

    // mRotationVelocity -> локаль кузова, затем / mAngScale.
    mAngVelocityLocal = mInvMatrix.TransformDir(mRotationVelocity) / mAngScale;

    mScreenForwardLocal = mMatrix.TransformDir(gWorldFront);

    // mForwardVector = (mMovingZVector x mScreenForwardLocal) x mMovingZVector, нормализовать.
    mForwardVector = mMovingZVector.Cross(mScreenForwardLocal).Cross(mMovingZVector);
    mForwardVector.Normalize();
}

// 0x4F0A80. Снимок текущей позы/колёс/КПП на следующий кадр.
int CarVBase::SnapshotPose(dPosition* pose) {
    mCurrentMatrix    = mMatrix;
    mCurrentInvMatrix = mInvMatrix;
    mCurrentPoseRoot  = mPoseRoot;
    mCurrentEulerX    = (float)pose->rX;
    mCurrentEulerY    = (float)pose->rY;
    mCurrentEulerZ    = (float)pose->rZ;

    mApparentGravityLocal = mInvMatrix.TransformDir(mApparentGravity);

    for (int i = 0; i < mWheelsCount; ++i) {
        mCurrentWheelWorldPos[i] = mWheelWorldPos[i]; // мировые позиции колёс
        mCurrentWheelBasePos[i]  = mWheelBasePos[i];  // позиции для распределения весов
    }

    mCurrentThrottle     = mThrottle;
    mCurrentBrake        = mBrake;
    mCurrentGearIndex    = mGearIndex;
    mCurrentEngineRpmRaw = mEngineRpm; // без клампа
    mCurrentEngineRpm    = mEngineRpm;
    if (mEngineRpm > gTechData[mTechId].mTachScaleX) {
        mCurrentEngineRpm = gTechData[mTechId].mTachScaleX; // кламп оборотов к красной зоне
    }
    mCurrentRedlineRpm         = mRedlineRpm;
    mCurrentEngineState        = mEngineState;
    mCurrentGearboxDamageLevel = GearboxDamageLevel();
    mActiveWheelsMask          = 0;

    int result = 0;
    if (mWheelsCount <= 0) {
        result             = SteerIndex();
        mCurrentSteerIndex = result;
    } else {
        for (int i = 0; i < mWheelsCount; ++i) {
            result = (WheelDamageRec(i).mValue != 0) << i;
            mActiveWheelsMask |= result;
        }
        mCurrentSteerIndex = SteerIndex();
    }
    return result;
}

// 0x4F0CB0. Реортонормализация позы через разложение в углы Эйлера
// и пересборку, затем снимок состояния.
int CarVBase::ReorthonormalizePose() {
    dPosition pose;
    mMatrix.GetPosAndRot(&pose.x, &pose.y, &pose.z, &pose.rX, &pose.rY, &pose.rZ);
    mMatrix = Matrix::FromPosAndRot(pose.x, pose.y, pose.z, pose.rX, pose.rY, pose.rZ);
    return SnapshotPose(&pose);
}

// 0x4FC9C0. Отрицательный или больший 3 state - ничего (сравнение беззнаковое).
void CarVBase::SetVehinState(int state, BlockBase* block, Matrix* pose, Vector3* vel, Vector3* angVel) {
    switch (state) {
        case kVehinStateOff:
            mVehinState = kVehinStateOff;
            break;
        case kVehinStateSimple:
            mVehinState = kVehinStateSimple;
            break;
        case kVehinStateSolverAlt:
        case kVehinStateSolver:
            // 0x4F12D0 - разместить физику в позе: коллиз-проба по седловому
            // отрезку, применение позы, подвеска, колёса. mode всегда 2.
            SetPose(2, block, pose);
            SetVelocity(vel);
            SetAngularVelocity(angVel);
            mVehinState = state;
            break;
        default:
            break;
    }
}

// 0x4FCA40. Поле пишется до размещения физики.
void CarVBase::ChangeVehinState(int32 state, BlockBase* root, Matrix* pose, Vector3* vel, Vector3* angVel) {
    if (state == kVehinStateOff) {
        mVehinState = kVehinStateOff;
        return;
    }
    if (state < 0 || state > 3 || mVehinState == state) {
        return;
    }
    mVehinState = state;
    SetPose(2, root, pose);
    SetVelocity(vel);
    SetAngularVelocity(angVel);
}

// --- Пост-цикл ProcessWheels - rigid-plane проверка колёс ---

// 0x5067E0 - компланарна ли пара колёс ребра edge. Рёбра quad: 0=(0,2),
// 1=(0,1), 2=(1,3), 3=(2,3). Условие: оба колеса в контакте, нормали
// сонаправлены (dot > 0.999), и |расстояние вне плоскости| < коэф*порог.
// Нормаль для проверки расстояния у ребра 0 берётся от колеса b, у рёбер 1-3 - от
// колеса a; пороги рёбер 1-3 читаются из mAngScale.x/y/z (та же память, что
// techScaleVectorI). Меньше 4 колёс -> тривиально компланарно (1).
int CarVBase::IsWheelPairCoplanar(int edge) {
    if (mWheelsCount < 4) {
        return 1;
    }
    int a, b, nrm; // nrm - индекс колеса, чья нормаль идёт в дист-проверку
    float thresh;
    switch (edge) {
        case 0:
            a      = 0;
            b      = 2;
            nrm    = 2;
            thresh = mCoplanarThreshEdge0;
            break; // нормаль колеса b!
        case 1:
            a      = 0;
            b      = 1;
            nrm    = 0;
            thresh = mAngScale.x;
            break;
        case 2:
            a      = 1;
            b      = 3;
            nrm    = 1;
            thresh = mAngScale.y;
            break;
        case 3:
            a      = 2;
            b      = 3;
            nrm    = 2;
            thresh = mAngScale.z;
            break;
        default:
            return 0;
    }
    const WheelContact& wa = mWheels[a];
    const WheelContact& wb = mWheels[b];
    double align           = wa.mContactNormal.Dot(wb.mContactNormal);
    if (!wa.mHasContact || !wb.mHasContact || align <= 0.999) {
        return 0;
    }
    const Vector3& n = mWheels[nrm].mContactNormal;
    double dist      = std::fabs(n.Dot(wa.mContactPoint - wb.mContactPoint));
    return (double)gCoplanarThreshCoeff * thresh > dist ? 1 : 0;
}

// 0x506AF0 - пересчёт флагов компланарности 4 рёбер колёс + агрегат (все 4 ребра ->
// жёсткая опора). Возврат вызыватели игнорируют. Все 4 IsWheelPairCoplanar
// вызываются безусловно, затем && по сохранённым флагам.
int CarVBase::UpdateWheelPlaneFlags() {
    mWheelEdgeCoplanar[0] = IsWheelPairCoplanar(0);
    mWheelEdgeCoplanar[1] = IsWheelPairCoplanar(1);
    mWheelEdgeCoplanar[2] = IsWheelPairCoplanar(2);
    mWheelEdgeCoplanar[3] = IsWheelPairCoplanar(3);
    if (mWheelEdgeCoplanar[0] && mWheelEdgeCoplanar[1] &&
        mWheelEdgeCoplanar[2] && mWheelEdgeCoplanar[3]) {
        mWheelsCoplanar = 1;
        return 1;
    }
    mWheelsCoplanar = 0;
    return 0;
}

// 0x5062A0 - нормаль опорной плоскости mMovingZVector из 4 контактов колёс.
// Кросс-нормали 4 треугольников (cand0-2 = b x a, cand3 = a x b). Вырожденные
// контакты защищены флагами mHasContact + Normalized (нулевой при длине < порога).
// Возврат вызыватели игнорируют.
Vector3* CarVBase::UpdateMovingPlaneNormal(int requireContacts) {
    if (mWheelsCount != 4) {
        mMovingZVector = m_vTopVector;
        return &mMovingZVector;
    }
    // Ранний выход: шасси уже жёстко лежит на плоскости.
    uint8 planeFlag = mAirborneFlags2[1]; // шасси на плоскости
    if ((planeFlag && (!requireContacts || mSuspTravelPeak >= 1.0)) || mWheelsCoplanar) {
        mMovingZVector = m_vTopVector;
        return &mMovingZVector;
    }

    const Vector3& p0 = mWheels[0].mContactPoint;
    const Vector3& p1 = mWheels[1].mContactPoint;
    const Vector3& p2 = mWheels[2].mContactPoint;
    const Vector3& p3 = mWheels[3].mContactPoint;

    Vector3 cand[4] {};
    bool valid[4];
    valid[0] = mWheels[0].mHasContact && mWheels[1].mHasContact && mWheels[2].mHasContact;
    if (valid[0]) {
        cand[0] = (p2 - p0).Cross(p1 - p0);
    }
    valid[1] = mWheels[0].mHasContact && mWheels[1].mHasContact && mWheels[3].mHasContact;
    if (valid[1]) {
        cand[1] = (p0 - p1).Cross(p3 - p1);
    }
    valid[2] = mWheels[0].mHasContact && mWheels[2].mHasContact && mWheels[3].mHasContact;
    if (valid[2]) {
        cand[2] = (p3 - p2).Cross(p0 - p2);
    }
    valid[3] = mWheels[1].mHasContact && mWheels[2].mHasContact && mWheels[3].mHasContact;
    if (valid[3]) {
        cand[3] = (p1 - p3).Cross(p2 - p3);
    }

    Vector3 acc    = gZeroVector;
    int validCount = 0;
    for (int i = 0; i < mWheelsCount; ++i) {
        if (valid[i]) {
            acc = acc + cand[i].Normalized();
            ++validCount;
        }
    }

    if (!requireContacts || validCount) {
        mMovingZVector = acc.Normalized();
    } else {
        mMovingZVector = m_vTopVector;
    }
    return &mMovingZVector;
}

// 0x5049C0 - гравитация + перенос нагрузки на седло прицепа. Возврат вызыватель игнорирует.
int CarVBase::UpdateSaddleGravity() {
    // Поиск колеса со сцепкой прицепа: дескриптор формы контакта
    // mStoredHit.mHitShapeParams (type==1, subtype 7 или 4). hitchIdx ==
    // mWheelsCount, если сцепка не найдена.
    int hitchIdx = 0;
    if (mWheelsCount > 0) {
        for (; hitchIdx < mWheelsCount; ++hitchIdx) {
            const ShapeParams* desc = mWheels[hitchIdx].mStoredHit.mHitShapeParams;
            if (desc && desc->mFlags == 1 && (desc->mParam == 7 || desc->mParam == 4)) {
                break;
            }
        }
    }

    // Точка седла (среднее позиций колёс 0 и 2, опущенное вдоль up), её world-z.
    float sh            = gSuspTravelFraction * mSuspTravelMax[0] + mSaddleOffset;
    const Vector3 local = (mWheelBasePos[0] + mWheelBasePos[2]) * 0.5f - gWorldUp * sh;
    float saddleZ       = mMatrix.TransformPoint(local).z;

    const Vector3 grav = -gWorldUp * 9.8000002f;

    if (hitchIdx == mWheelsCount || saddleZ >= 0.0) {
        // Обычная гравитация (сцепки нет или седло над землёй).
        mSaddleSinkDepth    = 0.0f;
        mSaddleLoadActive   = 0;
        mGravityForce       = grav;
        mGravityForceCopy   = grav;
        mSaddleTangentForce = mVelocity * 0.0f; // угловые вклады обнулены (0*v: NaN сохраняется)
        mSaddleAngularForce = mAngVelocityLocal * 0.0f;
    } else {
        // Седло погружено под землю: демпфированная гравитация + силы сцепки.
        float depth = std::fabs(saddleZ);
        float k     = depth * 0.5f;
        if (k >= 0.0f) {
            if (k > 1.0f) {
                k = 1.0f;
            }
        } else {
            k = 0.0f;
        }
        float damp          = 1.0f - k * 0.8f;
        Vector3 dgrav       = grav * damp;
        bool isPlayerDriven = (mCabState.mIsPlayerDriven == 1);
        mGravityForce       = dgrav;
        mGravityForceCopy   = dgrav;
        mSaddleLoadActive   = 1;
        mSaddleSinkDepth    = depth;
        if (isPlayerDriven && depth > 3.0) {
            mSaddleOverload = 1;
        }
        float velScale      = -(mSpeed * mSaddleTangentCoeff * k);
        mSaddleTangentForce = mVelocity * velScale;
        float angScale      = -(k * mSaddleAngularCoeff);
        mSaddleAngularForce = mAngVelocityLocal * angScale;
    }
    return 0;
}

// 0x504DC0 - оркестратор пробы земли по всем колёсам. Возврат - число
// колёс в контакте.
int CarVBase::ProcessWheels_() {
    m_vTopVector     = gZeroVector;
    mAvgContactGrip  = 0.0f;
    int contactCount = 0;

    if (gConfTraceRoad > 1) {
        char Str[100];
        sprintf(Str, "\n%s getGround for Pos=%f %f %f NUM_W=%d", gTechData[mTechId].mResourcePrefix, mMatrix.pos.x, mMatrix.pos.y, mMatrix.pos.z, mWheelsCount);
        ProbeTraceLog(Str);
    }

    for (int i = 0; i < mWheelsCount; ++i) {
        mWheelForceAccum[i] = gZeroVector; // обнуление аккумулятора тяги колеса

        // Седловая точка колеса в локале кузова -> мир.
        Vector3 worldPt = mMatrix.TransformPoint(mWheelBasePos[i] - gWorldUp * mSuspRefHeight[i]);

        int hit = ProbeWheelGround(0, &worldPt, nullptr, i);
        if (mStuckFlag) { // застревание -> ранний выход
            return 0;
        }

        if (hit == 1) {
            WheelContact& wc = mWheels[i];
            // Позиция контакта колеса = точка контакта + mWheelSkidAccum[i] * нормаль.
            // mWheelSkidAccum[i] - скид-аккумулятор колеса из WheelSurfaceResponse.
            mWheelWorldPos[i] = wc.mContactPoint + wc.mContactNormal * mWheelSkidAccum[i];
            m_vTopVector += wc.mContactNormal;
            ++contactCount;
            mAvgContactGrip   = mAvgContactGrip + mWheelGrip[i];
            mWheelLocalPos[i] = mInvMatrix.TransformPoint(mWheelWorldPos[i]); // обратно в локаль

            float travel       = mWheelBasePos[i].z - mSuspRefHeight[i] - mWheelLocalPos[i].z;
            mSuspTravelCopy[i] = travel;
            mSuspTravel[i]     = travel;
            if (travel > mSuspTravelMax[i]) {
                mSuspTravel[i]    = mSuspTravelMax[i]; // кламп до макс. хода, флаг упора
                mWheelAirborne[i] = 1;
            } else {
                if (!(travel >= 0.0f)) { // кламп снизу (NaN -> 0)
                    mSuspTravel[i] = 0.0f;
                }
                if (!((double)mWheelLoad[i] >= 0.001) && mWheelAirborne[i] == 0) {
                    mWheelLoad[i] = (float)(std::fabs((double)wc.mContactNormal.z) * (double)m_fMass * 2.45);
                }
                mWheelAirborne[i] = 0;
            }
        } else {
            // Промах: "дальняя" позиция на 1000 вниз по up кузова
            const Vector3 farOffset = gWorldUp * 1000.0f;
            mWheelWorldPos[i]       = worldPt - mMatrix.TransformDir(farOffset);
            mWheelLocalPos[i]       = mWheelBasePos[i] - farOffset;
            mSuspTravelCopy[i]      = 1000.0f;
            mSuspTravel[i]          = mSuspTravelMax[i];
            mWheelAirborne[i]       = 1;
            mWheelLoad[i]           = 0.0f;
        }
    }

    // mSuspTravelPeak = максимум хода первых 4 колёс
    float* pHi      = (!(mSuspTravelCopy[2] >= mSuspTravelCopy[3])) ? &mSuspTravelCopy[3] : &mSuspTravelCopy[2];
    float* pLo      = (!(mSuspTravelCopy[0] >= mSuspTravelCopy[1])) ? &mSuspTravelCopy[1] : &mSuspTravelCopy[0];
    float* pMax     = (*pLo >= *pHi) ? pLo : pHi;
    mSuspTravelPeak = *pMax;

    if (contactCount != 0) {
        m_vTopVector.Normalize();
        mAvgContactGrip = (float)((double)mAvgContactGrip / (double)contactCount);
    } else {
        m_vTopVector = gWorldUp;
    }
    UpdateSaddleGravity();
    UpdateWheelPlaneFlags();

    // Упакованные байт-флаги осей колёс (сонаправленность контактов по осям).
    int wheels   = mWheelsCount;
    int16* flags = mWheelAirborne;
    uint8* b4    = mAirborneFlags;
    uint8* b8    = mAirborneFlags2;
    uint8 oddSideFlag;
    if (wheels == 6) {
        b4[3]       = (flags[2] && flags[3] && flags[4] && flags[5]) ? 1 : 0;
        b4[1]       = (flags[0] && flags[1]) ? 1 : 0;
        b4[2]       = (flags[0] && flags[2] && flags[4]) ? 1 : 0;
        oddSideFlag = (flags[1] && flags[3] && flags[5]) ? 1 : 0;
    } else {
        b4[3]       = (flags[2] && flags[3]) ? 1 : 0;
        b4[1]       = (flags[0] && flags[1]) ? 1 : 0;
        b4[2]       = (flags[0] && flags[2]) ? 1 : 0;
        oddSideFlag = (flags[1] && flags[3]) ? 1 : 0;
    }
    b8[0]           = oddSideFlag;
    uint8 axleFlag1 = b4[1];
    b4[0]           = 1;
    b8[1]           = (axleFlag1 || b4[2] || b4[3] || b8[0]) ? 1 : 0;
    b8[2]           = 0;
    for (int n = wheels; n > 0; --n, ++flags) {
        b8[2] = (b8[2] || *flags) ? 1 : 0;
        b4[0] = (b4[0] && *flags) ? 1 : 0;
    }

    UpdateMovingPlaneNormal(1);
    return contactCount;
}

// 0x5055C0. Разрешение контакта колёс с землёй для заданной позы
// (источник полей для CalcTippingPoseMatrix).
int CarVBase::ResolveWheelContacts(Matrix* pose) {
    Matrix inv       = pose->GetInverse();
    m_vTopVector     = gZeroVector;
    mContactCentroid = gZeroVector;
    mAvgContactGrip  = 0.0f;
    int contactCount = 0;

    // Локальные позиции проб (worldPt[i]) и mark/hit-массив (0..7 - размечено ли
    // колесо для дорогой пробы, 8..15 - результат пробы).
    Vector3 worldPt[8];
    for (int i = 0; i < 8; ++i)
        worldPt[i] = gZeroVector;
    int probeState[16] = {};

    // Мировые позиции колёс (pose * mWheelBasePos) + сброс аккумуляторов.
    for (int i = 0; i < mWheelsCount; ++i) {
        mWheelForceAccum[i]      = gZeroVector;
        mWheelTractionForce[i]   = 0;
        mWheelGrip[i]            = 0.5f;
        mWheelRollResistCoeff[i] = 0.01f;
        worldPt[i]               = pose->TransformPoint(mWheelBasePos[i]);
    }

    // Выбор двух крайних по продольной оси (mWheelBasePos.y) колёс: lo1/lo2 - два
    // нижних, hi1/hi2 - два верхних.
    int lo1 = 0, lo2 = 0, hi1 = 0, hi2 = 0;
    float loFirst = 100.0f, loSecond = 100.0f;
    float hiFirst = -100.0f, hiSecond = -100.0f;
    for (int i = 0; i < mWheelsCount; ++i) {
        float y = mWheelBasePos[i].y;
        if ((double)y <= (double)loSecond) {
            if ((double)y > (double)loFirst) {
                lo2      = i;
                loSecond = y;
            } else {
                float old = loFirst;
                loFirst   = y;
                lo2       = lo1;
                loSecond  = old;
                lo1       = i;
            }
        }
        if ((double)hiSecond <= (double)y) {
            if ((double)y < (double)hiFirst) {
                hiSecond = y;
                hi2      = i;
            } else {
                hi2      = hi1;
                hiSecond = hiFirst;
                hiFirst  = y;
                hi1      = i;
            }
        }
    }
    if (mForwardSpeed < 0.0f) {
        probeState[lo1] = 1;
        probeState[lo2] = 1;
    } else {
        probeState[hi1] = 1;
        probeState[hi2] = 1;
    }

    // Дорогая проба земли для размеченных колёс.
    for (int i = 0; i < mWheelsCount; ++i) {
        if (probeState[i])
            probeState[i + 8] = ProbeWheelGround(0, &worldPt[i], nullptr, i);
    }

    // Седловая ось в мировой ориентации позы (для проекции неразмеченных колёс).
    const Vector3 saddleDir = pose->TransformDir(gWorldUp);

    // Неразмеченным колёсам копируем ближайшее размеченное и контактное колесо
    // (кэш пробы + запись), контактную точку проецируем на его плоскость.
    for (int i = 0; i < mWheelsCount; ++i) {
        if (probeState[i])
            continue;
        float best  = 1000.0f;
        int nearest = -1;
        for (int j = 0; j < mWheelsCount; ++j) {
            if (probeState[j] && mWheels[j].mHasContact) {
                const Vector3 d = mWheelBasePos[j] - mWheelBasePos[i];
                float d2        = d.Dot(d);
                if (d2 < best) {
                    best    = d2;
                    nearest = j;
                }
            }
        }
        if (nearest >= 0) {
            mWheelProbeCache[i] = mWheelProbeCache[nearest];
            mWheels[i]          = mWheels[nearest];
            double dummy;
            mWheels[i].mContactPoint = IntersectRayPlaneParam(
                mWheels[nearest].mContactPoint, mWheels[nearest].mContactNormal, worldPt[i], saddleDir, dummy);
            probeState[i + 8] = probeState[nearest + 8];
        }
    }

    // Коммит контакта из сохранённой точки: mWheelWorldPos = mWheels.mContactPoint,
    // локальная позиция (inv * mWheelWorldPos), ход подвески. Возврат - ход.
    auto commitStored = [&](int i) -> float {
        mWheelWorldPos[i]  = mWheels[i].mContactPoint;
        mWheelLocalPos[i]  = inv.TransformPoint(mWheelWorldPos[i]);
        float travel       = mWheelBasePos[i].z - mSuspRefHeight[i] - mWheelLocalPos[i].z;
        mSuspTravelCopy[i] = travel;
        mSuspTravel[i]     = travel;
        return travel;
    };

    // Коммит контакта / перепроба / аккумуляция по колёсам.
    for (int i = 0; i < mWheelsCount; ++i) {
        int marked    = probeState[i];
        int skipProbe = (marked || !probeState[i + 8]) ? 1 : 0;

        bool doProbe  = false;
        bool doStored = false;
        if (marked && probeState[i + 8] == 1)
            doStored = true;  // размечено + контакт
        else if (skipProbe) { /* сразу к аккумуляции */
        } else if (probeState[i + 8] != 1)
            doProbe = true;   // неразмечено, вне мира
        else
            doStored = true;  // неразмечено, но контакт скопирован

        if (doStored) {
            float travel = commitStored(i);
            if (!(((double)travel >= 0.0 && (double)travel <= (double)mSuspTravelMax[i]) || skipProbe))
                doProbe = true; // ход вне диапазона и skipProbe==0 -> перепроба
        }
        if (doProbe) {
            int r             = ProbeWheelGround(0, &worldPt[i], nullptr, i);
            probeState[i + 8] = r;
            if (r)
                commitStored(i);
        }

        if (probeState[i + 8]) {
            WheelContact& wc = mWheels[i];
            m_vTopVector += wc.mContactNormal;
            mAvgContactGrip = mAvgContactGrip + mWheelGrip[i];
            mContactCentroid += mWheelWorldPos[i];
            ++contactCount;
            if (!((double)mSuspTravel[i] > (double)mSuspTravelMax[i])) { // NaN -> сюда
                if (!(mSuspTravel[i] >= 0.0f))
                    mSuspTravel[i] = 0.0f;                               // кламп снизу (NaN -> 0)
                mWheelLoad[i]     = (float)(std::fabs((double)wc.mContactNormal.z) * ((double)m_fMass / (double)mWheelsCount) * 9.800000000000001);
                mWheelAirborne[i] = 0;
            } else {
                mSuspTravel[i]    = mSuspTravelMax[i];
                mWheelAirborne[i] = 1;
            }
        } else {
            // Промах: "дальняя" позиция на 1000 вниз по up позы
            const Vector3 farOffset = gWorldUp * 1000.0f;
            mWheelWorldPos[i]       = worldPt[i] - pose->TransformDir(farOffset);
            mWheelLocalPos[i]       = mWheelBasePos[i] - farOffset;
            mSuspTravelCopy[i]      = 1000.0f;
            mSuspTravel[i]          = mSuspTravelMax[i];
            mWheelLoad[i]           = 0.0f;
            mWheelAirborne[i]       = 1;
        }
    }

    // mSuspTravelPeak = максимум хода первых 4 колёс
    float* pHi      = (!(mSuspTravelCopy[2] >= mSuspTravelCopy[3])) ? &mSuspTravelCopy[3] : &mSuspTravelCopy[2];
    float* pLo      = (!(mSuspTravelCopy[0] >= mSuspTravelCopy[1])) ? &mSuspTravelCopy[1] : &mSuspTravelCopy[0];
    float* pMax     = (*pLo >= *pHi) ? pLo : pHi;
    mSuspTravelPeak = *pMax;
    if (contactCount) {
        m_vTopVector.Normalize();
        double invCount  = 1.0 / (double)contactCount;
        float k          = (float)invCount;
        mAvgContactGrip  = (float)(invCount * (double)mAvgContactGrip);
        mContactCentroid = mContactCentroid * k;
    } else {
        m_vTopVector     = gWorldUp;
        mContactCentroid = gZeroVector;
    }

    // Компланарность рёбер 1 и 3 (рёбра 0 и 2 - из прошлого UpdateWheelPlaneFlags).
    mWheelEdgeCoplanar[1] = IsWheelPairCoplanar(1);
    mWheelEdgeCoplanar[3] = IsWheelPairCoplanar(3);
    mWheelsCoplanar       = (mWheelEdgeCoplanar[0] && mWheelEdgeCoplanar[1] &&
                          mWheelEdgeCoplanar[2] && mWheelEdgeCoplanar[3])
                                ? 1
                                : 0;

    // Упакованные байт-флаги осей колёс. Спец-ветка для 3-колёсной машины в
    // диапазоне mTechId (иначе - обычная 4-колёсная раскладка).
    int16* flags = mWheelAirborne;
    uint8* b4    = mAirborneFlags;
    uint8* b8    = mAirborneFlags2;
    uint8 oddSideFlag;
    if (mWheelsCount == 3 && mTechId >= gTechClassFirstSemiTrailers && mTechId < gTechClassFirstTrailers) {
        b4[3]       = (flags[0] && flags[1]) ? 1 : 0;
        b4[1]       = (uint8)flags[2];
        b4[2]       = (flags[0] && flags[2]) ? 1 : 0;
        oddSideFlag = (flags[1] && flags[2]) ? 1 : 0;
    } else {
        b4[3]       = (flags[2] && flags[3]) ? 1 : 0;
        b4[1]       = (flags[0] && flags[1]) ? 1 : 0;
        b4[2]       = (flags[0] && flags[2]) ? 1 : 0;
        oddSideFlag = (flags[1] && flags[3]) ? 1 : 0;
    }
    b8[0] = oddSideFlag;
    b4[0] = 1;
    b8[2] = 0;
    for (int n = 0; n < mWheelsCount; ++n) {
        b4[0] = (b4[0] && flags[n]) ? 1 : 0;
        b8[2] = (b8[2] || flags[n]) ? 1 : 0;
    }
    b8[1] = (b4[1] || b4[2] || b4[3] || b8[0]) ? 1 : 0;

    UpdateMovingPlaneNormal(0);
    return contactCount;
}

// 0x4FCAA0. Корректирующая матрица позы "укладки" кузова (body-sway) по результатам
// ResolveWheelContacts.
Matrix* CarVBase::CalcTippingPoseMatrix(Matrix* out) {
    Matrix result     = mMatrix;
    Vector3 localZ    = mMovingZVector;   // в corner-ветках - середина нормалей ребра
    Vector3 rotCenter = mContactCentroid; // grounded переопределяет на центроид базы колёс
    float dt          = (float)GetClampedFrameDt();

    // Гейт: mAirborneFlags.b0 != 0 -> позу не корректируем.
    uint8* b4 = mAirborneFlags;
    uint8* b8 = mAirborneFlags2;
    if (b4[0] == 0) {
        if (b8[2] == 0 || !(mSuspTravelPeak >= 1.0f)) {
            // Airborne: демпфер свободной ориентации
            Vector3 forceSum = mBodyForceAccum + mTractionForceAccum;
            Vector3 accel    = forceSum / m_fMass;
            Vector3 gTang    = mGravityForce - localZ * mGravityForce.z;
            Vector3 tang     = gTang - accel;
            Vector3 rej      = localZ.Cross(tang).Cross(localZ); // отбрасывание tang вдоль mMovingZ
            Vector3 rejN     = mForwardVector;
            double lenRaw    = rej.Length();                     // неокруглённая длина - для сравнений
            float len        = (float)lenRaw;
            double prod      = lenRaw * 0.0109;
            float clampLen   = (float)prod;
            if (prod > 0.0435) { // сравнение по неокруглённому, NaN не трогает
                clampLen = 0.043499999f;
            }
            if (lenRaw > 0.01) { // сравнение по неокруглённой длине
                rejN = rej / len;
            }
            float nudgeA   = (float)(mForwardVector.DotD(rejN) * (double)clampLen * 0.2);
            Vector3 tRight = mMatrix.TransformDir(gWorldRight);
            Vector3 tRej   = localZ.Cross(tRight).Cross(localZ);
            float nudgeB   = (float)(tRej.DotD(rejN) * (double)clampLen);
            float blendA   = (float)(-std::asin(std::clamp((double)mForwardVector.z, -1.0, 1.0)));
            float blendB   = (float)(-std::asin(std::clamp((double)mForwardVector.Cross(localZ).z, -1.0, 1.0)));
            float yaw      = (float)(-std::atan2((double)mScreenForwardLocal.x, (double)mScreenForwardLocal.y));

            // Разложить текущую позу; позиция и rX разложения не используются
            double dpx, dpy, dpz, drX, rY, rZ;
            mMatrix.GetPosAndRot(&dpx, &dpy, &dpz, &drX, &rY, &rZ);
            double damper   = std::pow((double)gTippingDamperBase, (double)dt * 10.0);
            double oneMinus = 1.0 - damper;
            rY              = ((double)blendA + (double)nudgeA) * oneMinus + damper * rY;
            rZ              = ((double)blendB + (double)nudgeB) * oneMinus + damper * rZ;

            Vector3 projected = ProjectPointOntoPlane(mContactCentroid, localZ, mMatrix.pos);
            Vector3 posV      = projected + localZ * mRideHeight;
            result            = Matrix::FromPosAndRot(posV.x, posV.y, posV.z, yaw, rY, rZ);
        } else {
            // Grounded: укладка вокруг ребра/угла контакта. Центроид базы колёс и
            // средний вес делятся всегда на 4, а не на mWheelsCount.
            Vector3 acc     = gZeroVector;
            float weightSum = 0.0f;
            for (int i = 0; i < mWheelsCount; ++i) {
                acc += mWheelBasePos[i] - gWorldUp * mSuspRefHeight[i];
                weightSum += mSuspSpringRestLen[i];
            }
            weightSum *= 0.25f;
            acc       = acc * 0.25f;
            rotCenter = acc;

            Vector3 axis   = gZeroVector;
            float clampMin = 0.0f;
            float clampMax = 0.0f;

            if (b4[1]) { // ребро колёс 2&3, ось = правый вектор
                clampMin = !(mSuspTravelCopy[1] >= mSuspTravelCopy[0]) ? mSuspTravelCopy[1] : mSuspTravelCopy[0];
                clampMax = !(mSuspTravelCopy[0] >= mSuspTravelCopy[1]) ? mSuspTravelCopy[1] : mSuspTravelCopy[0];
                localZ   = (mWheels[2].mContactNormal + mWheels[3].mContactNormal) * 0.5f;
                axis     = mForwardVector;
            } else if (b4[2]) { // ребро колёс 1&3, ось = cross(середина, правый)
                clampMin = !(mSuspTravelCopy[2] >= mSuspTravelCopy[0]) ? mSuspTravelCopy[2] : mSuspTravelCopy[0];
                clampMax = !(mSuspTravelCopy[0] >= mSuspTravelCopy[2]) ? mSuspTravelCopy[2] : mSuspTravelCopy[0];
                localZ   = (mWheels[1].mContactNormal + mWheels[3].mContactNormal) * 0.5f;
                axis     = localZ.Cross(mForwardVector);
            } else if (b8[0]) { // ребро колёс 0&2, ось = cross(правый, середина)
                clampMin = !(mSuspTravelCopy[3] >= mSuspTravelCopy[1]) ? mSuspTravelCopy[3] : mSuspTravelCopy[1];
                clampMax = !(mSuspTravelCopy[3] >= mSuspTravelCopy[1]) ? mSuspTravelCopy[1] : mSuspTravelCopy[3];
                localZ   = (mWheels[0].mContactNormal + mWheels[2].mContactNormal) * 0.5f;
                axis     = mForwardVector.Cross(localZ);
            } else if (b4[3]) { // ребро колёс 0&1, ось = -правый вектор
                clampMin = !(mSuspTravelCopy[3] >= mSuspTravelCopy[2]) ? mSuspTravelCopy[3] : mSuspTravelCopy[2];
                clampMax = !(mSuspTravelCopy[2] >= mSuspTravelCopy[3]) ? mSuspTravelCopy[3] : mSuspTravelCopy[2];
                axis     = -mForwardVector;
                localZ   = (mWheels[0].mContactNormal + mWheels[1].mContactNormal) * 0.5f;
            } else if (mWheelAirborne[0]) { // 3-опорная 1,2,3
                clampMin = clampMax = mSuspTravelCopy[0];
                localZ              = (mWheels[1].mContactNormal + mWheels[2].mContactNormal + mWheels[3].mContactNormal) * 0.33000001f;
                axis                = mForwardVector - mMatrix.TransformDir(gWorldRight);
            } else if (mWheelAirborne[1]) { // 3-опорная 0,2,3
                clampMin = clampMax = mSuspTravelCopy[1];
                axis                = mMatrix.TransformDir(gWorldRight) + mForwardVector;
                localZ              = (mWheels[0].mContactNormal + mWheels[2].mContactNormal + mWheels[3].mContactNormal) * 0.33000001f;
            } else if (mWheelAirborne[2]) { // 3-опорная 0,1,3
                clampMin = clampMax = mSuspTravelCopy[2];
                axis                = -mForwardVector - mMatrix.TransformDir(gWorldRight);
                localZ              = (mWheels[0].mContactNormal + mWheels[1].mContactNormal + mWheels[3].mContactNormal) * 0.33000001f;
            } else if (mWheelAirborne[3]) { // 3-опорная 0,1,2
                clampMin = clampMax = mSuspTravelCopy[3];
                axis                = -mForwardVector - mMatrix.TransformDir(gWorldRight);
                localZ              = (mWheels[1].mContactNormal + mWheels[2].mContactNormal + mWheels[0].mContactNormal) * 0.33000001f;
            }
            // Иначе - axis = 0, localZ = mMovingZVector, clampMin = clampMax = 0

            // Общий хвост
            clampMin = clampMin - weightSum;
            if (!(clampMin >= 0.0f)) {
                clampMin = 0.0f;
            } else if (clampMin > 1.0f) {
                clampMin = 1.0f;
            }
            if (!(clampMax >= 0.0f)) {
                clampMax = 0.0f;
            } else if (clampMax > 1.0f) {
                clampMax = 1.0f;
            }

            Vector3 spinAxis = localZ.Cross(axis);
            spinAxis         = mInvMatrix.TransformDir(spinAxis);

            Vector3 disp = axis * (clampMin * dt * 10.0f);
            float k      = (float)((double)dt * 0.6);
            disp         = disp - localZ * k;
            if (disp.z > 0.0f) { // NaN не трогает
                disp.z = 0.0f;
            }
            if (!(mSpeed >= 10.0f)) { // побочно правит скорость
                mVelocity = mPrevVelocity + disp;
            }
            disp = disp - localZ * k; // второй раз

            float rotStrength = gTippingRotStrength;
            if (!(mSuspTravelPeak >= 3.0f)) {
                rotStrength = rotStrength * 3.0f;
            }
            Vector3 trans = disp * dt;
            Matrix transM = Matrix::Translation(trans.x, trans.y, trans.z);
            float angle   = (float)((double)rotStrength * clampMax * dt * 3.1415926);
            Matrix rot    = Matrix::RotationAboutAxis(rotCenter.x, rotCenter.y, rotCenter.z, spinAxis, angle);
            result        = rot * mMatrix * transM;
        }
    }
    *out = result;
    return out;
}

// 0x4F12D0 - установка позы физики с коллиз-пробой.
int CarVBase::SetPose(int mode, BlockBase* root, Matrix* pose) {
    mSaddleTangentForce = gZeroVector;
    mSaddleAngularForce = gZeroVector;
    mDriveForceSum      = gZeroVector;
    mDriveTorqueSum     = gZeroVector;

    int hitResult = 0;
    // Проба коллизии по седловому отрезку [top -> bottom] вокруг pose.pos, бокс
    // расширяется v^3+1 (v=1..3), первое попадание останавливает.
    for (int v = 1;; ++v) {
        double box     = (double)(v * v * v + 1);
        Vector3 top    = pose->pos + gWorldUp * (float)box;
        Vector3 bottom = pose->pos - gWorldUp * (float)box;

        ColPoint cp;
        hitResult = ProbeCollisionSegment(mCabState.mQueryOwner, static_cast<BlockContainer*>(root), &top, &bottom, &cp);
        if (hitResult) {
            // Попадание: строим позу из точки/нормали контакта.
            Vector3 mHitPoint  = cp.mHitPoint;
            Vector3 mHitNormal = cp.mHitNormal;
            Matrix poseM       = *pose;

            if (mode == 2) {
                Matrix inv = pose->GetInverse();
                // Глубина подвески вдоль нормали; сдвиг позиции к точке контакта.
                double suspDepth     = ((double)mSaddleOffset - (double)mWheelBasePos[0].z) + (double)gSuspTravelFraction * (double)mSuspTravelMax[0];
                const Vector3 newPos = mHitPoint + mHitNormal * (float)suspDepth;
                // Ось доворота = cross(gWorldUp, нормаль в локале позы); угол = её длина.
                const Vector3 axis = gWorldUp.Cross(inv.TransformDir(mHitNormal));
                float angle        = static_cast<float>(axis.Length());
                Matrix rot         = Matrix::RotationAboutAxis(gZeroVector.x, gZeroVector.y, gZeroVector.z, axis, angle);
                poseM              = rot * (*pose);
                poseM.pos          = newPos;
            }

            ApplyPoseMatrix(root, &poseM);
            mPrevMatrix    = mMatrix;
            mPrevInvMatrix = mInvMatrix;
            mRoomHint      = static_cast<BlockRoom*>(mPoseRoot);
            ProcessWheelSuspension(1, &mHitPoint, &mHitNormal);
            if (mode == 1 || mode == 2) {
                ProcessWheels_();
            }
            break;
        }
        if (v + 1 > 3) { // все пробы промахнулись
            hitResult = 0;
            break;
        }
    }

    if (!hitResult) {
        // Промах: применяем позу как есть + подвеска по седловой оси.
        ApplyPoseMatrix(root, pose);
        mPrevMatrix    = mMatrix;
        mRoomHint      = static_cast<BlockRoom*>(mPoseRoot);
        mPrevInvMatrix = mInvMatrix;
        double s       = (double)gSuspTravelFraction * (double)mSuspTravelMax[0] + (double)mSaddleOffset - (double)mWheelBasePos[0].z;
        Vector3 seg    = mMatrix.pos - gWorldUp * (float)s;
        ProcessWheelSuspension(1, &seg, &gWorldUp);
    }

    DeriveBodyFrame();
    return ReorthonormalizePose();
}

// 0x4F1830 - укладка заданной позы на землю. Тот же расширяющийся седловой
// отрезок и поправка позы по нормали контакта, что у SetPose, но без параметра
// mode, со снимком прошлого кадра на входе, укладкой кузова
// (CalcTippingPoseMatrix) и полным хвостом снимков.
void CarVBase::SettlePoseOnGround(BlockBase* root, Matrix* pose, Vector3* unusedArg) {
    // Третий аргумент в теле не используется
    (void)unusedArg;

    SavePrevState();
    mSaddleTangentForce = gZeroVector;
    mSaddleAngularForce = gZeroVector;
    mDriveForceSum      = gZeroVector;
    mDriveTorqueSum     = gZeroVector;

    int32 hitResult = 0;
    for (int32 v = 1;; ++v) {
        // Точка и нормаль контакта зануляются каждой итерацией
        Vector3 hitPoint;
        Vector3 hitNormal;

        const float box = (float)(v * v * v + 1);
        Vector3 top     = pose->pos + gWorldUp * box;
        Vector3 bottom  = pose->pos - gWorldUp * box;

        ColPoint cp;
        hitResult = ProbeCollisionSegment(mCabState.mQueryOwner,
            static_cast<BlockContainer*>(root),
            &top,
            &bottom,
            &cp);
        if (hitResult) {
            hitPoint  = cp.mHitPoint;
            hitNormal = cp.mHitNormal;
            // Копия позы ниже целиком перекрывается произведением
            Matrix poseM = *pose;
            Matrix inv   = pose->GetInverse();

            // Глубина подвески вдоль нормали контакта.
            const double depth   = ((double)mSaddleOffset - (double)mWheelBasePos[0].z) + (double)gSuspTravelFraction * (double)mSuspTravelMax[0];
            const Vector3 newPos = hitPoint + hitNormal * (float)depth;

            // Ось доворота = cross(gWorldUp, нормаль в системе позы); угол = её длина.
            const Vector3 axis = gWorldUp.Cross(inv.TransformDir(hitNormal));
            const float angle  = (float)axis.Length();
            Matrix rot         = Matrix::RotationAboutAxis(gZeroVector.x, gZeroVector.y, gZeroVector.z, axis, angle);
            poseM              = rot * (*pose);
            poseM.pos          = newPos;

            ApplyPoseMatrix(root, &poseM);
            DeriveBodyFrame();
            ProcessWheelSuspension(1, &hitPoint, &hitNormal);
            ResolveWheelContacts(&mMatrix);

            // "Любое колесо на упоре" по колёсам 0..N-1 (при mHitchMode
            // == 2 последнее - седловое - не учитывается).
            int32 count        = mWheelsCount;
            mAirborneFlags2[2] = 0;
            if (mCabState.mHitchMode == CarVCabState::kHitchSaddleWheel) {
                --count;
            }
            if (count > 0) {
                const int16* atLimit = mWheelAirborne;
                int32 left           = count;
                do {
                    const uint8 flag = (mAirborneFlags2[2] != 0 || *atLimit != 0) ? 1 : 0;
                    ++atLimit;
                    --left;
                    mAirborneFlags2[2] = flag;
                } while (left != 0);
            }

            // Укладка кузова + переопределение комнаты по отрезку "текущая
            // позиция -> позиция уложенной позы".
            Matrix tip;
            CalcTippingPoseMatrix(&tip);
            BlockRoom* const room = ResolveRoomForBoxSegment(
                static_cast<BlockContainer*>(mPoseRoot), &mMatrix.pos, &tip.pos);
            ApplyPoseMatrix(room, &tip);
            break;
        }
        if (v + 1 > 3) { // все три пробы промахнулись
            hitResult = 0;
            break;
        }
    }

    if (!hitResult) {
        // Промах: поза как есть + подвеска по седловой оси.
        ApplyPoseMatrix(root, pose);
        const double s = (double)gSuspTravelFraction * (double)mSuspTravelMax[0] + (double)mSaddleOffset - (double)mWheelBasePos[0].z;
        Vector3 seg    = mMatrix.pos - gWorldUp * (float)s;
        ProcessWheelSuspension(1, &seg, &gWorldUp);
    }

    DeriveBodyFrame();
    ReorthonormalizePose();

    // Реортонормализация самой mMatrix: разложить в позицию + углы Эйлера и
    // собрать заново.
    dPosition p;
    mMatrix.GetPosAndRot(&p.x, &p.y, &p.z, &p.rX, &p.rY, &p.rZ);
    mMatrix = Matrix::FromPosAndRot(p.x, p.y, p.z, p.rX, p.rY, p.rZ);
    SnapshotFrameState(&p);
}

// ============================================================================
//  Per-frame интегратор Run - leaf-хелперы
// ============================================================================

// 0x4F0090 - предикат опрокидывания/крутого продольного уклона по z-компонентам
// осей кузова. !(dot >= 0.17): NaN даёт 1; fabs(...) > 0.94: NaN даёт 0.
int CarVBase::IsRollingOver() {
    return !(mMatrix.TransformDir(gWorldUp).z >= 0.17) || std::fabs((double)mMatrix.front.z) > 0.94;
}

// 0x4F00E0
int32 CarVBase::TryReleaseSaddleOverload() {
    if (mSaddleOverload != 0 && IsRollingOver() != 0) {
        return 0;
    }
    mSaddleOverload                 = 0;
    mCabState.mControlsResetPending = 1;
    return 1;
}

// 0x4F0120 - целевой угол руля по дискретному индексу. Промежуточные - double;
// порог/шаг переиспользуют gSteerLimit.
double CarVBase::CalcSteerTarget() {
    int idx = SteerIndex();
    if (!idx) {
        return (double)gSteerLimit * mSteerInput;
    }
    int a = std::abs(idx);
    if (a < SteerIndexCount() - 1) {
        double v = 0.0;
        if (a >= 1) {
            v = (idx > 0 ? (double)gSteerLimit : -(double)gSteerLimit) * 0.2;
        }
        double result = v + (double)gSteerLimit * mSteerInput;
        if (result > gSteerLimit) {
            result = gSteerLimit;
        }
        float lo = -gSteerLimit;
        if (result < lo) {
            return lo;
        }
        return result;
    }
    if (idx <= 0) {
        return -(double)gSteerLimit * 0.5;
    }
    return (double)gSteerLimit * 0.5;
}

// 0x4F04E0 - снимок состояния прошлого кадра в теневые слоты. mRoomHint <- mPoseRoot:
// корневой блок читается как комната-подсказка.
CarVBase* CarVBase::SavePrevState() {
    mPrevMatrix           = mMatrix;
    mPrevInvMatrix        = mInvMatrix;
    mRoomHint             = static_cast<BlockRoom*>(mPoseRoot);
    mPrevVelocity         = mVelocity;
    mPrevRotationVelocity = mRotationVelocity;
    int wheels            = mWheelsCount;
    for (int i = 0; i < wheels; ++i) {
        mWheelsSnapshot[i]    = mWheels[i];
        mPrevWheelWorldPos[i] = mWheelWorldPos[i];
        mPrevSuspTravel[i]    = mSuspTravel[i];
    }
    return this;
}

// 0x4F0D70 - пост-интеграция кузова + агрегация флагов упора колёс.
int CarVBase::PostIntegrateWheelFlags() {
    DeriveBodyFrame();
    UpdateVelocityDerived();
    int wheels   = mWheelsCount;
    int16* flags = mWheelAirborne;
    uint8* b4    = mAirborneFlags;
    uint8* b8    = mAirborneFlags2;
    b4[0]        = 1;
    b8[2]        = 0;
    for (int i = 0; i < wheels; ++i) {
        if (!mWheels[i].mHasContact) {
            mSuspTravel[i] = mSuspTravelMax[i];
            flags[i]       = 1;
        }
        b4[0] = (b4[0] && flags[i]) ? 1 : 0;
        b8[2] = (b8[2] || flags[i]) ? 1 : 0;
    }
    if (wheels >= 4) {
        b4[3] = (flags[2] && flags[3]) ? 1 : 0;
    }
    int result;
    if (flags[0] && flags[1]) {
        result = 1;
        b4[1]  = 1;
    } else {
        result = 0;
        b4[1]  = 0;
    }
    return result;
}

// 0x4F2520 - агрегация булевых флагов контакта колёс по группам/парам осей.
int CarVBase::AggregateContactFlags() {
    int wheels        = mWheelsCount;
    uint8* b8         = mAirborneFlags2;
    b8[3]             = 0;
    mAllWheelsContact = 1;
    for (int i = 0; i < wheels; ++i) {
        mAllWheelsContact = (mAllWheelsContact && mWheelSliding[i]) ? 1 : 0;
        b8[3]             = (b8[3] || mWheelSliding[i]) ? 1 : 0;
    }
    if (wheels >= 4) {
        mLeftPairContact  = (mWheelSliding[0] && mWheelSliding[2]) ? 1 : 0;
        mRightPairContact = (mWheelSliding[1] && mWheelSliding[3]) ? 1 : 0;
    }
    mFrontPairContact = (mWheelSliding[0] && mWheelSliding[1]) ? 1 : 0;
    if (wheels >= 4) {
        mRearPairContact = (mWheelSliding[2] && mWheelSliding[3]) ? 1 : 0;
    }
    mAllWheelsContactCopy = mAllWheelsContact;
    mFrontGroupContact    = ((mWheelSliding[0] || mWheelAirborne[0]) && (mWheelSliding[1] || mWheelAirborne[1])) ? 1 : 0;
    if (wheels >= 4) {
        mRearGroupContact = ((mWheelSliding[2] || mWheelAirborne[2]) && (mWheelSliding[3] || mWheelAirborne[3])) ? 1 : 0;
    }
    if (mFrontGroupContact) {
        mFrontGroupTimer = 0;
    }
    int result = mRearGroupContact;
    if (result) {
        mRearGroupTimer = 0;
    }
    return result;
}

// 0x4F6C00 - снимок состояния кадра в теневые слоты перед следующей интеграцией.
int CarVBase::SnapshotFrameState(dPosition* pose) {
    mCurrentMass           = m_fMass;
    mCurrentAngScale       = mAngScale;
    mCurrentIsPlayerDriven = mCabState.mIsPlayerDriven;
    SnapshotPose(pose);
    ApplyVelocities();
    ApplyRotVelocities();
    mCurrentSteerAngle    = mSteerAngle;
    mCurrentMovingZVector = mMovingZVector;
    GetClampedFrameDt(); // результат не используется
    int wheels = mWheelsCount;
    for (int i = 0; i < wheels; ++i) {
        mCurrentWheelSpinAngle[i]   = mWheelSpinAngle[i];
        mCurrentWheelSlipAngle[i]   = mWheelSlipAngle[i];
        mCurrentWheels[i]           = mWheels[i];
        mCurrentSuspTravel[i]       = mSuspTravel[i];
        mCurrentWheelAtLimit[i]     = mWheelAirborne[i];
        mCurrentWheelContactFlag[i] = (int8)mWheelSliding[i];
        mCurrentWheelSlipFlag[i]    = mWheelSlipFlag[i];
    }
    uint8* b4                 = mAirborneFlags;
    uint8* b8                 = mAirborneFlags2;
    mCurrentAnyWheelAirborne  = (int8)b8[2];
    mCurrentAllWheelsAirborne = (int8)b4[0];
    mIsBraking                = mBrake > 0.01 ? 1 : 0;
    int result                = mGearIndex;
    mIsReversing              = (mGearIndex == kGearReverse) ? 1 : 0;
    return result;
}

// ============================================================================
//  Per-frame интегратор Run - средние хелперы
// ============================================================================

// 0x4E286F - табличный синус (1-градусная сетка): индекс = (int)(rad * 180/pi),
// возврат SinTable[idx] (float -> double) или 0.0 вне [0, 360).
static double SinLookup(float rad) {
    int idx = (int)(rad * gRadToDegIndex);
    if (idx < 0 || idx >= 360) {
        return 0.0;
    }
    return gSinTable[idx];
}

// 0x4EFCA0 - проекция движения на плоскость mMovingZVector + пересборка базиса кузова.
int CarVBase::ProjectVelocityAndBasis() {
    const Vector3& mZ = mMovingZVector;

    // Проекция линейной скорости на ось движения (dot * ось).
    mVelocity = mZ * mVelocity.Dot(mZ);

    // Проекция угловой скорости перпендикулярно mMovingZVector (двойной крест).
    mRotationVelocity = mZ.Cross(mRotationVelocity).Cross(mZ);

    mLateralForce = gZeroVector;
    mSpeed        = (float)mVelocity.Length();
    mPlanarSpeed  = 0.0f;
    int wheels    = mWheelsCount;
    for (int i = 0; i < wheels; ++i) {
        mWheelSliding[i]  = 0;
        mWheelSlipFlag[i] = 0;
    }
    AggregateContactFlags();
    uint8* b4 = mAirborneFlags;
    b4[0]     = 0;
    b4[1]     = 0;
    b4[3]     = 0;

    // mScreenForwardLocal = gWorldFront в локальных осях кузова.
    mScreenForwardLocal = mMatrix.TransformDir(gWorldFront);

    // mForwardVector = normalize((mZ x mScreenForwardLocal) x mZ).
    mForwardVector = mZ.Cross(mScreenForwardLocal).Cross(mZ);
    mForwardVector.Normalize();

    mSpeed = (float)mVelocity.Length();

    // mPlanarVelocity = mMovingZVector x (mVelocity x mMovingZVector).
    mPlanarVelocity = mZ.Cross(mVelocity.Cross(mZ));

    double len   = mPlanarVelocity.Length();
    mPlanarSpeed = (float)len;
    // При len <= 0.01 и при NaN берётся копирование: NaN не должен попасть в
    // деление и в mMoveDirection (источник осей mWheelHeadingSigned/mWheelVelocityDir).
    if (!(len > 0.01)) {
        mMoveDirection = mForwardVector;
    } else {
        mMoveDirection = mPlanarVelocity / (float)len;
    }

    double dot9      = mPlanarVelocity.DotD(mForwardVector);
    float dc8        = (float)dot9;
    mForwardSpeed    = dc8;
    mForwardVelocity = mForwardVector * dc8;
    mApparentGravity = mGravityForce;
    return 0;
}

// 0x5019C0 - повреждение подвески + выбор набора передаточных.
int CarVBase::WheelDamageAndDrivetrain() {
    int wheels = mWheelsCount;
    for (int i = 0; i < wheels; ++i) {
        const MaterialDecayRec& rec = WheelDamageRec(i);
        int state                   = rec.mValue;
        if (state == rec.mSource) {
            mSuspRefHeight[i] = mDamageBase.mWheelRadius1[i];
        } else if (state == 2) {
            float a           = (float)((double)mWheelSpinAngle[i] + 1.570796326795);
            float w           = (float)(WrapAnglePi(a) + 3.14159265359);
            mSuspRefHeight[i] = (float)((SinLookup(w) * ((double)mDamageBase.mSuspRefHeight[i] - mDamageBase.mWheelRadius1[i]) + mDamageBase.mSuspRefHeight[i] + mDamageBase.mWheelRadius1[i]) * 0.5);
        } else if (state == 1) {
            float a           = (float)((double)mWheelSpinAngle[i] + 1.570796326795);
            float w           = (float)(WrapAnglePi(a) + 3.14159265359);
            mSuspRefHeight[i] = (float)((SinLookup(w) * ((double)mDamageBase.mSuspRefHeight[i] - mDamageBase.mWheelRadius1[i]) + mDamageBase.mWheelRadius1[i]) * 0.25 + (double)mDamageBase.mSuspRefHeight[i] * 0.75);
        } else {
            mSuspRefHeight[i] = mDamageBase.mSuspRefHeight[i];
        }
    }
    for (int i = 0; i < wheels; ++i) {
        double c = InterpCurve(mBrakeDamageCurve) * (double)mDamageBase.mWheelBrakeForceMax[i];
        if (DriveDamageRec(i).mValue) {
            mWheelBrakeForceMax[i] = (float)(c * 0.2);
        } else {
            mWheelBrakeForceMax[i] = (float)c;
        }
    }
    int mode = GearboxDamageLevel();
    if (mode == 2) {
        int g          = mDamageBase.mGearsCount - 3;
        m_dwGearsCount = g;
        if (g < 1) {
            m_dwGearsCount = 1;
        }
        mShiftTimeManual  = (float)((double)mDamageBase.mShiftTimeManual * 5.0);
        mShiftTimeAuto    = (float)((double)mDamageBase.mShiftTimeAuto * 5.0);
        mShiftTimeNeutral = (float)((double)mDamageBase.mShiftTimeNeutral * 5.0);
    } else if (mode == 1) {
        m_dwGearsCount    = mDamageBase.mGearsCount - 1;
        mShiftTimeManual  = mDamageBase.mShiftTimeManual + mDamageBase.mShiftTimeManual;
        mShiftTimeAuto    = mDamageBase.mShiftTimeAuto + mDamageBase.mShiftTimeAuto;
        mShiftTimeNeutral = mDamageBase.mShiftTimeNeutral + mDamageBase.mShiftTimeNeutral;
    } else {
        m_dwGearsCount    = mDamageBase.mGearsCount;
        mShiftTimeManual  = mDamageBase.mShiftTimeManual;
        mShiftTimeAuto    = mDamageBase.mShiftTimeAuto;
        mShiftTimeNeutral = mDamageBase.mShiftTimeNeutral;
    }
    return 0;
}

// 0x4EB730 / 0x4EB770
static void SetCurveFraction(ResponseCurve& c, float a) {
    c.SetFractionClamped(a);
}

static void BlendCurveDown(ResponseCurve& c, float a) {
    c.BlendFractionDown(a);
}

// 0x4F3090 - распределение крутящего момента/сил тяги по колёсам. Возврат - сумма вкладов.
float CarVBase::DistributeWheelForces() {
    (void)GetClampedFrameDt(); // результат не используется

    float brake     = mBrake;
    mIsBrakeApplied = ((double)brake > 0.1) ? 1 : 0; // порог - double 0.1 (NaN -> 0)

    // Локальные аккумуляторы по колёсам
    float wheelWeight[8];  // mWheelGrip[i] * mWheelLoad[i]
    float drivenShare[8];  // доля тяги ведущего колеса
    float torqueMag[8];    // момент повреждения со знаком
    float longSlipLoad[8]; // mWheelLongSlip[i] * wheelWeight[i]

    // Цикл A: обнуление сил + локалей.
    for (int i = 0; i < mWheelsCount; ++i) {
        mWheelSlipFlag[i]   = 0;
        mWheelForceArm[i]   = kWheelRolling;
        mWheelDriveForce[i] = gZeroVector;
        mWheelBrakeForce[i] = gZeroVector;
        wheelWeight[i]      = 0.0f;
        drivenShare[i]      = 0.0f;
        torqueMag[i]        = 0.0f;
        longSlipLoad[i]     = 0.0f;
    }

    // Цикл B: суммарный вес ведущих контактных колёс.
    float drivenWeightSum = 0.01f;
    for (int i = 0; i < mWheelsCount; ++i) {
        if (mWheelAirborne[i] == 0) {
            double w       = (double)mWheelGrip[i] * (double)mWheelLoad[i];
            wheelWeight[i] = (float)w;
            if (mWheelDriven[i] != 0) {
                drivenWeightSum = (float)(w + (double)drivenWeightSum); // накопление неокруглённого произведения
            }
        }
    }

    mAbsActive = false;
    // Цикл C: распределение сил по контактным колёсам.
    float forceSum = 0.0f;
    for (int i = 0; i < mWheelsCount; ++i) {
        if (mWheelAirborne[i] != 0) {
            continue;
        }
        if (mWheelDriven[i] != 0) {
            drivenShare[i] = (float)((double)wheelWeight[i] * (double)mEngineTorque / (double)drivenWeightSum);
        }
        float slipLoad  = (float)((double)mWheelLongSlip[i] * (double)wheelWeight[i]);
        longSlipLoad[i] = slipLoad;

        if (mIsBrakeApplied != 0) {
            int s        = (mWheelLongSlip[i] >= 0.0f) ? 1 : -1;
            torqueMag[i] = (float)((double)s * (double)mWheelBrakeForceMax[i] * (double)brake);
        }

        // Знак момента по направлению тяги mWheelVelocityDir отн. mMatrix.front.
        int s2      = 1;
        double dotF = mMatrix.front.Dot(mWheelVelocityDir[i]);
        if (!(dotF >= 0.0)) { // dotF < 0 или NaN -> инвертировать
            torqueMag[i] = -torqueMag[i];
            s2           = -1;
        }

        double diff = (double)drivenShare[i] - (double)torqueMag[i];

        // ABS: тормоз сильнее сцепления колеса держится на доле сцепления, колесо катится и
        // сохраняет боковые силы
        if (mCabState.mAbsFitted != 0 && std::fabs(diff) > std::fabs((double)slipLoad) &&
            std::fabs((double)torqueMag[i]) > std::fabs((double)drivenShare[i]) && std::fabs((double)mForwardSpeed) > gAbsSettings.minSpeed) {
            diff       = std::copysign(gAbsSettings.gripShare * std::fabs((double)slipLoad), diff);
            mAbsActive = true;
        }

        if (std::fabs((double)slipLoad) >= std::fabs(diff)) {
            // SIMPLE: |slipLoad| >= |diff|.
            if (std::fabs((double)drivenShare[i]) >= std::fabs((double)torqueMag[i])) {
                drivenShare[i] = (float)diff;
                torqueMag[i]   = 0.0f;
            } else {
                drivenShare[i] = 0.0f;
                torqueMag[i]   = (float)(-((double)s2 * diff));
            }
            // mWheelBrakeForce[i] = -torqueMag[i] * mWheelHeadingSigned[i].
            mWheelBrakeForce[i] = -mWheelHeadingSigned[i] * torqueMag[i];
            // mWheelDriveForce[i] = +/-drivenShare[i] * mWheelHeadingSigned[i] по знаку dot(mForwardVector, mWheelHeadingSigned[i]).
            double dotR = mForwardVector.Dot(mWheelHeadingSigned[i]);
            float ds    = drivenShare[i];
            if (dotR > 0.0) {
                mWheelDriveForce[i] = mWheelHeadingSigned[i] * ds;
            } else {
                mWheelDriveForce[i] = mWheelHeadingSigned[i] * -ds;
            }
            forceSum = (float)((double)std::fabs((double)torqueMag[i]) + (double)forceSum);
        } else {
            // COMPLEX: |slipLoad| < |diff|.
            if (std::fabs((double)drivenShare[i]) >= std::fabs((double)torqueMag[i])) {
                mWheelForceArm[i] = kWheelSpinning;
                mWheelSliding[i]  = 1;
                // Затухание сохранённой боковой силы прошлого кадра
                mWheelSideForce[i]      = mWheelSideForce[i] * 0.1f;
                mWheelCorneringForce[i] = mWheelCorneringForce[i] * 0.1f;
                float w                 = wheelWeight[i];
                if (!(drivenShare[i] > 0.0f)) { // drivenShare <= 0 или NaN
                    mWheelDriveForce[i] = mWheelHeading[i] * -w;
                    mWheelSlipFlag[i]   = -1;
                } else {
                    mWheelDriveForce[i] = mWheelHeading[i] * w;
                    mWheelSlipFlag[i]   = 1;
                }
                forceSum = (float)((double)forceSum + (double)torqueMag[i]); // += со знаком (без fabs)
                continue;
            }
            // |drivenShare| < |torqueMag|: колесо скользит.
            mWheelForceArm[i] = kWheelLocked;
            if (std::fabs((double)mForwardSpeed) > 1.0) {
                mWheelSliding[i]  = 1;
                mWheelSlipFlag[i] = -1;
            }
            if (mWheelContactSpeed[i] >= 1.0f) {
                mWheelBrakeForce[i] = mWheelVelocityDir[i] * -wheelWeight[i];
            } else {
                float f             = (float)(-((double)mWheelContactSpeed[i] * (double)wheelWeight[i]));
                mWheelBrakeForce[i] = mWheelVelocityDir[i] * f;
            }
            mWheelSideForce[i]      = gZeroVector;
            mWheelCorneringForce[i] = gZeroVector;
            mWheelSpinVel[i]        = 0.0f;
            forceSum                = (float)((double)std::fabs((double)longSlipLoad[i]) + (double)forceSum);
        }
    }

    AggregateContactFlags();
    return forceSum;
}

// 0x4F3680 - интеграция вращения/угла колёс.
void CarVBase::WheelSpinIntegrate() {
    float dt    = static_cast<float>(GetClampedFrameDt());
    double damp = std::pow(0.9, (double)dt * 10.0); // pow(0.9, dt*10) - затухание спина

    // loop1: угловая скорость каждого колеса.
    for (int i = 0; i < mWheelsCount; ++i) {
        double dot = mWheelHeading[i].Dot(mWheelContactVelocity[i]);
        float spin = (float)(-(dot / (double)mSuspRefHeight[i] * (double)dt));

        if (mWheelAirborne[i] == 0) {
            // колесо свободно (не на упоре): спин от контактной скорости.
            if (std::fabs((double)spin) > 25.13274122872) { // > 8pi -> кламп (NaN -> ветка else)
                mWheelSpinVel[i] = (float)25.13274122872;
            } else {
                mWheelSpinVel[i] = (float)WrapAnglePi(spin);
            }
        } else {
            // колесо на упоре: спин от привода/затухания (свободный спин отброшен).
            if (mWheelDriven[i] != 0 && mGearIndex != kGearNeutral) {
                // #1: ведущее колесо - тяга через передаточное текущей передачи.
                float v          = (float)((double)dt * (double)mEngineRpm / (double)m_aGearsData[mGearIndex]);
                mWheelSpinVel[i] = v;
                mWheelSpinVel[i] = (float)WrapAnglePi(v);
            } else {
                // #2: затухание существующего спина.
                float v          = (float)(damp * (double)mWheelSpinVel[i]);
                mWheelSpinVel[i] = v;
                mWheelSpinVel[i] = (float)WrapAnglePi(v);
            }
        }
    }

    // Распределение крутящего момента по колёсам. Возврат = скалярный вклад двигателя.
    float torque = DistributeWheelForces();

    // loop2: тормозной момент проскальзывающих колёс + интеграл угла.
    for (int i = 0; i < mWheelsCount; ++i) {
        if (mWheelSlipFlag[i] != 0) {
            int sign         = (mGearIndex != kGearReverse) ? 1 : -1;
            double inner     = (double)mEngineRpm * 6.0 / (double)mRedlineRpm / (double)mSuspRefHeight[i] * (double)dt;
            float v          = (float)((-std::fabs((double)mWheelSpinVel[i]) - inner) * (double)sign);
            mWheelSpinVel[i] = v;
            mWheelSpinVel[i] = (float)WrapAnglePi(v);
        }
        mWheelSpinVel[i]   = (float)WrapAnglePi(mWheelSpinVel[i]);
        mWheelSpinAngle[i] = (float)WrapAnglePi(mWheelSpinAngle[i]);
        float angle        = (float)((double)mWheelSpinAngle[i] + (double)mWheelSpinVel[i]);
        mWheelSpinAngle[i] = (float)WrapAnglePi(angle);
    }

    // Хвост: эффект вращения в кривые отклика.
    if (mIsBrakeApplied != 0) {
        double absSpeed  = std::fabs((double)mForwardSpeed);
        float brakeBlend = (float)((double)torque / ((double)m_fMass * 10.0) * absSpeed / (absSpeed + 5.0) * (double)dt);
        BlendCurveDown(mBrakeDamageCurve, brakeBlend);
        BlendCurveDown(mWheelSpinCurve, brakeBlend);
        if (!(InterpCurve(mWheelSpinCurve) > 0.0f)) {
            SetCurveFraction(mBrakeDamageCurve, 0.0f);
        }
    } else {
        float v = (float)((double)dt * -5.0);
        BlendCurveDown(mWheelSpinCurve, v);
    }
}

// 0x4F4DF0 - боковая (side-slip) фрикционная кривая колеса (case 7, единственный
// используемый): absSlip = |slipAngle|, absLoad = |loadParam|; r = 5/(absLoad+5);
// denom = r*r*0.2 + absSlip; return absSlip^2/denom^2 * 7/(absSlip+6).
static double TireLateralFrictionCurve(float slipAngle, float loadParam) {
    double absSlip = std::fabs((double)slipAngle);
    double absLoad = std::fabs((double)loadParam);
    double r       = 5.0 / (absLoad + 5.0);
    double denom   = r * r * 0.2 + absSlip;
    return absSlip * absSlip / (denom * denom) * 7.0 / (absSlip + 6.0);
}

// 0x4F4FF0 - первичный расчёт сил трения колёс; на перевороте здесь обрывается цепочка NaN.
int CarVBase::MakeFrictionForces(float* wheelLoadAbs) {
    // Локальные массивы по колёсам
    float loadAbs[8]; // |wheelLoadAbs[i]|, затем переиспользуется под клэмп-ratio (цикл 2)
    float mag[8];     // величина боковой/тяговой силы по колесу

    for (int i = 0; i < mWheelsCount; ++i) {
        loadAbs[i] = (float)std::fabs((double)wheelLoadAbs[i]);
    }
    mFrontGroupTimer = 1;
    mRearGroupTimer  = 1;
    for (int i = 0; i < 8; ++i) {
        mag[i] = 0.0f;
    }
    // mWheelLoadGrip[i] = mWheelGrip[i] * |wheelLoadAbs[i]| (нагрузка * сцепление).
    for (int i = 0; i < mWheelsCount; ++i) {
        mWheelLoadGrip[i] = mWheelGrip[i] * loadAbs[i];
    }

    // --- Цикл 1: боковая (side-slip) сила -> mWheelSideForce[i]. ---
    for (int i = 0; i < mWheelsCount; ++i) {
        float f;
        if (mWheelAirborne[i] != 0) {
            f = 0.0f; // колесо на упоре
        } else {
            float loadParam = (float)std::fabs((double)mCgSpeedFromFront);
            float slipAngle = (float)std::fabs((double)mWheelSlipAngle[i]);
            double cf       = TireLateralFrictionCurve(slipAngle, loadParam) * (double)mWheelLoadGrip[i];
            // arcar_ini != 0 (mIsRealisticHandling == 0) -> половина
            f = (mCabState.mIsRealisticHandling == 0) ? (float)(cf * (double)gTireLateralGripScale) : (float)cf;
            if (!(mWheelContactSpeed[i] >= 1.0f)) { // slip < 1 или NaN
                f = f * mWheelContactSpeed[i];
            }
        }
        // mWheelSideForce[i] = f * mWheelSideForceDir[i] (гейт f=0 проваливается сюда: 0*NaN=NaN).
        mWheelSideForce[i] = mWheelSideForceDir[i] * f;
        // Скид-флаг: |mWheelLateralSlip[i]| > 0.26 && mWheelContactSpeed[i] > 0.5 (ordered, NaN -> 0).
        mWheelSliding[i] = (std::fabs((double)mWheelLateralSlip[i]) > 0.26 && (double)mWheelContactSpeed[i] > 0.5) ? 1 : 0;
    }

    AggregateContactFlags();
    if (mFrontGroupContact != 0) {
        mFrontGroupTimer = 0;
    }

    // --- Величины тяги steeredTraction/unsteeredTraction (аэро/нормировка) + зануление аккумуляторов. ---
    int wheelCount       = mWheelsCount;
    double A             = (double)mCgSpeedFromFront * (double)mCgSpeedFromFront * (double)mSinBodySlip * (double)m_fMass / (double)mRearAxleDist;
    mTractionForceAccum  = gZeroVector; // аккумулятор силы тяги
    mLateralForce        = gZeroVector;
    mTractionTorqueAccum = gZeroVector; // аккумулятор момента тяги
    double B             = (double)mSinSteerMinusSlip * (double)mCgSpeedFromRear * (double)mCgSpeedFromRear * (double)m_fMass / (double)mRearAxleDist;
    double ratio;
    if (!(std::fabs((double)mSinSteer) > 0.01)) { // |mSinSteer| <= 0.01 или NaN
        ratio = (double)mRearAxleDist / (double)mWheelbase;
    } else {
        ratio = (double)mSinBodySlip / (double)mSinSteer;
    }
    double steeredTraction   = A * ratio;
    double unsteeredTraction = (double)(float)ratio * B; // ratio округляется до float перед умножением
    if (wheelCount == 6) {
        unsteeredTraction = unsteeredTraction * 0.5;
    }
    if (wheelCount == 8) {
        steeredTraction = steeredTraction * 0.5;
    }

    // --- Цикл 2: friction-circle кламп величины тяги к mWheelLoadGrip[i]. ---
    for (int i = 0; i < wheelCount; ++i) {
        if (mWheelAirborne[i] != 0) {
            continue;
        }
        double m   = mWheelSteered[i] ? steeredTraction : unsteeredTraction;
        mag[i]     = (float)m;
        loadAbs[i] = 1.0f;                                               // клэмп-ratio дальше не читается
        if (!((double)mWheelLoadGrip[i] >= std::fabs((double)mag[i]))) { // mWheelLoadGrip < |mag| или NaN
            loadAbs[i] = (float)((double)mWheelLoadGrip[i] / std::fabs((double)mag[i]));
            // знак по mag[i]: <=0 или NaN -> -mWheelLoadGrip[i], иначе +mWheelLoadGrip[i].
            mag[i] = (!(mag[i] > 0.0f)) ? -mWheelLoadGrip[i] : mWheelLoadGrip[i];
        }
    }

    // --- Цикл 3: продольная сила тяги mWheelCorneringForce[i] + аккумуляция силы/момента. ---
    for (int i = 0; i < mWheelsCount; ++i) {
        mWheelCorneringForce[i] = gZeroVector;
        if (mWheelAirborne[i] == 0 && mWheelSlipFlag[i] == 0) {
            mWheelCorneringForce[i] = mWheelLateralAxis[i] * mag[i];
            // dot(mWheelCorneringForce[i], mWheelSideForce[i]) <= 0 (или NaN) -> занулить тягу.
            double dotDS = mWheelCorneringForce[i].Dot(mWheelSideForce[i]);
            if (!(dotDS > 0.0)) {
                mWheelCorneringForce[i] = gZeroVector;
            } else {
                double sideAlongAxis = mWheelLateralAxis[i].Dot(mWheelSideForce[i]);
                float loadParam      = (float)std::fabs((double)mCgSpeedFromFront);
                float slipAngle      = (float)std::fabs((double)mWheelSlipAngle[i]);
                double dotBF         = mWheelLateralAxis[i].Dot(mWheelCorneringForce[i]);
                double frictionLimit = TireLateralFrictionCurve(slipAngle, loadParam) * dotBF;
                double cornerMag     = frictionLimit - sideAlongAxis;
                if (mWheelSliding[i] != 0 || !(std::fabs(frictionLimit) >= std::fabs(sideAlongAxis))) {
                    cornerMag = 0.0; // контакт или |frictionLimit| < |sideAlongAxis| (или NaN)
                }
                mWheelCorneringForce[i] = mWheelLateralAxis[i] * (float)cornerMag;
            }
        }
        mTractionForceAccum += mWheelCorneringForce[i];
        mTractionTorqueAccum += mWheelLocalPos[i].Cross(mInvMatrix.TransformDir(mWheelCorneringForce[i]));
        Check_V_len(&mWheelSideForce[i], "make_frs#2", m_fMass * 1000.0f);
    }

    return AggregateContactFlags();
}

// 0x4F2700 - кинематические векторы колёс. Угол увода клампится перед asin, NaN не проходит.
int CarVBase::UpdateWheelKinematics(Matrix* extMatrix, Matrix* pose, Matrix* invPose, Vector3* planarVel, Vector3* rotVel, float fwdSpeed, Vector3* fwdVector) {
    int result = mWheelsCount;
    if (mVehinState > kVehinStateSimple) {
        // --- Ветка размещения/reset: оси из контактных нормалей колёс. ---
        // localAngVel = GetScaled(mInvMatrix * mRotationVelocity, mLocalAngVelScale) - лок. угл. скорость.
        Vector3 av          = invPose->TransformDir(*rotVel);
        Vector3 localAngVel = av * mLocalAngVelScale;
        for (int i = 0; i < mWheelsCount; ++i) {
            const Vector3& n = mWheels[i].mContactNormal;
            const Vector3& r = mWheelLocalPos[i];
            // nLocal = mInvMatrix * mContactNormal; проекция normalDot; масштаб.
            Vector3 nLocal   = invPose->TransformDir(n);
            double normalDot = nLocal.DotD(localAngVel);
            Vector3 aScaled  = nLocal * (float)normalDot;
            // Скорость качения в контактной плоскости -> mWheelContactVelocity[i].
            Vector3 c1               = aScaled.Cross(r);
            Vector3 rollDir          = pose->TransformDir(c1);
            Vector3 rollCross        = n.Cross(rollDir);
            Vector3 rollInPlane      = rollCross.Cross(n);
            mWheelContactVelocity[i] = rollInPlane + *planarVel;
            double len               = mWheelContactVelocity[i].Length();
            mWheelContactSpeed[i]    = (float)len;
            mWheelRollSpeed[i]       = (float)(len * (double)n.z);
            if (!((double)mWheelContactSpeed[i] > 0.001)) { // len <= 0.001 или NaN
                mWheelVelocityDir[i] = *fwdVector;          // вырожденный -> mForwardVector
            } else {
                mWheelVelocityDir[i] = mWheelContactVelocity[i] / mWheelContactSpeed[i];
            }
            // Боковая ось mWheelHeadingSigned[i] из mForwardVector (fwdVector).
            if (mWheelSteered[i] != 0) {
                if (!(mWheelBasePos[i].y > 0.0f)) { // <= 0 или NaN -> управляемое
                    Matrix rot             = Matrix::RotationAboutAxis(gZeroVector.x, gZeroVector.y, gZeroVector.z, mMovingZVector, -mSteerAngle);
                    mWheelHeadingSigned[i] = rot.TransformDir(*fwdVector);
                } else {
                    mWheelHeadingSigned[i] = extMatrix->TransformDir(*fwdVector); // внешняя матрица
                }
            } else {
                mWheelHeadingSigned[i] = *fwdVector; // прямая копия
            }
            mWheelHeading[i]     = mWheelHeadingSigned[i];
            mWheelLateralAxis[i] = mMovingZVector.Cross(mWheelHeading[i]);
            // Знак оси по dot с направлением тяги.
            if (!(mWheelHeadingSigned[i].DotD(mWheelVelocityDir[i]) >= 0.0)) { // <0 или NaN
                mWheelHeadingSigned[i] = -mWheelHeadingSigned[i];
            }
            mWheelSideForceDir[i] = mMovingZVector.Cross(mWheelHeadingSigned[i]);
            Vector3 slipCross     = mWheelVelocityDir[i].Cross(mWheelHeadingSigned[i]);
            mWheelLateralSlip[i]  = slipCross.Dot(mMovingZVector);
            mWheelLongSlip[i]     = mWheelHeadingSigned[i].Dot(mWheelVelocityDir[i]);
            // Кламп угла увода перед asin: верхняя граница упорядоченная, нижняя ловит NaN
            if (mWheelLateralSlip[i] > 1.0f) {
                mWheelLateralSlip[i] = 1.0f;
            }
            if (!(mWheelLateralSlip[i] >= -1.0f)) {
                mWheelLateralSlip[i] = -1.0f;
            }
            if (!(mWheelLateralSlip[i] >= 0.0f)) { // <0 или NaN -> инвертировать mWheelSideForceDir
                mWheelSideForceDir[i] = -mWheelSideForceDir[i];
            }
            mWheelSlipAngle[i] = (float)std::asin((double)mWheelLateralSlip[i]);
            mWheelLoadGrip[i]  = mWheelLoad[i] * mWheelGrip[i];
        }
    } else {
        // --- Обычная езда (mVehinState<=1): оси из mForwardVector напрямую. ---
        int sign           = (!(fwdSpeed > 0.0f)) ? -1 : 1; // fwdSpeed <= 0 или NaN -> -1
        double s           = (double)sign;
        double signedSpeed = s * (double)fwdSpeed;
        for (int i = 0; i < mWheelsCount; ++i) {
            const Vector3& n         = mWheels[i].mContactNormal;
            Vector3 sRight           = *fwdVector * (float)s;
            mWheelContactVelocity[i] = *planarVel;
            mWheelContactSpeed[i]    = (float)signedSpeed;
            mWheelRollSpeed[i]       = (float)(signedSpeed * (double)n.z);
            mWheelVelocityDir[i]     = sRight;
            mWheelHeadingSigned[i]   = sRight;
            mWheelHeading[i]         = *fwdVector;
            mWheelLateralAxis[i]     = mMovingZVector.Cross(mWheelHeading[i]);
            mWheelSideForceDir[i]    = mMovingZVector.Cross(mWheelHeadingSigned[i]);
            mWheelLateralSlip[i]     = 0.0f;
            mWheelLongSlip[i]        = 1.0f;
            mWheelSlipAngle[i]       = 0.0f;
            mWheelLoadGrip[i]        = mWheelGrip[i] * mWheelLoad[i];
        }
    }
    return result; // возврат вызыватели игнорируют
}

// 0x4F26C0 - тонкий фасад над UpdateWheelKinematics (матрицы/векторы this).
int CarVBase::UpdateWheelKinematicsFacade(Matrix* extMatrix) {
    return UpdateWheelKinematics(extMatrix, &mMatrix, &mInvMatrix, &mPlanarVelocity, &mRotationVelocity, mForwardSpeed, &mForwardVector);
}

// 0x507520 - драйвтрейн к x: ((ratio * mRearAxleCoeff) * x) / mWheelRadius.
// mReverseTransCoeff и mGearTransCoeff[14] читаются как единый массив 15 float
// (gear 0 = реверс, 1..14 = передачи).
double TechDriveForce(int techId, float x, int gear) {
    const TechData& td = gTechData[techId];
    return (double)(&td.mReverseTransCoeff)[gear] * td.mRearAxleCoeff * x / td.mWheelRadius;
}

// 0x4FF1E0 - предсказанный RPM двигателя для передачи gear.
double CarVBase::PredictedRpmAtGear(int gear) {
    if (gear == 1) { // нейтраль -> 0
        return 0.0;
    }
    float gearRatio  = m_aGearsData[gear];
    int n            = 0;
    double radiusSum = 0.0;
    for (int i = 0; i < mWheelsCount; i++) {
        if (mWheelDriven[i] != 0 && mWheelAirborne[i] == 0) {
            radiusSum += mSaddleOffset; // в engine-контексте - радиус колеса
            n++;
        }
    }
    if (n == 0) {
        return 0.0;
    }
    // mForwardSpeed - база скорости; 0.15915494309189535 = 1/(2*pi)
    double rpm = (double)mForwardSpeed / (radiusSum / n) * (double)gearRatio * 0.15915494309189535;
    double flr = (double)mRedlineRpm * 0.05;
    return (rpm >= flr) ? rpm : flr; // NaN и меньше floor -> floor
}

bool CarVBase::DrivenWheelsAirborne() const {
    int driven = 0;
    for (int i = 0; i < mWheelsCount; i++) {
        if (mWheelDriven[i] != 0) {
            if (mWheelAirborne[i] == 0) {
                return false;
            }
            driven++;
        }
    }
    return driven > 0;
}

// 0x4FF600 - драйвтрейн-сила для передачи gear.
double CarVBase::DriveForceAtGear(float x, int gear) {
    return TechDriveForce(mTechId, x, gear);
}

// 0x4FF5E0 - драйвтрейн-сила для текущей передачи mGearIndex.
double CarVBase::DriveForceCurGear(float x) {
    return DriveForceAtGear(x, mGearIndex);
}

// 0x4FF620 - аргумент gear игнорируется, берётся mGearIndex.
double CarVBase::DriveForceAtGearArg(float x, int /*gearUnused*/) {
    return DriveForceAtGear(x, mGearIndex);
}

// 0x4FF5C0 - текущая передача через DriveForceAtGearArg.
double CarVBase::DriveForceCurGear2(float x) {
    return DriveForceAtGearArg(x, mGearIndex);
}

// 0x4FF6A0 - сумма mWheelLoad[i]*mWheelGrip[i] по ведущим контактным колёсам.
double CarVBase::SumDrivenWheelGrip() {
    double sum = 0.0;
    for (int i = 0; i < mWheelsCount; i++) {
        if (mWheelDriven[i] != 0 && mWheelAirborne[i] == 0) {
            sum += (double)mWheelLoad[i] * mWheelGrip[i];
        }
    }
    return sum;
}

// ============================================================================
//  Математика двигателя/КПП
// ============================================================================

// 0x507410 - форма кривой крутящего момента двигателя. rpm - обороты, redlineRpm -
// красная зона, scaleNum/scaleDen - множители.
static double EngineTorqueCurveEval(float rpm, float redlineRpm, float scaleNum, float scaleDen) {
    double thr = (double)redlineRpm * 0.1;
    if (!((double)rpm >= thr)) { // rpm < thr или NaN
        rpm = (float)thr;        // нижний кламп rpm
    }
    double base = std::fabs((double)rpm - redlineRpm) / redlineRpm;
    // x = -pow(base,4) * log2(e); torque ~ 2^x
    double x      = -std::pow(base, 4.0) * 1.442695040888963407;
    double torque = std::exp2(x) * ((double)scaleNum / scaleDen);
    if (!((double)rpm >= redlineRpm)) {
        torque = std::sqrt(std::sin((double)rpm / redlineRpm * 1.5707963)) * torque; // 1.5707963 - усечённое pi/2
    }
    double lowRpmFactor = 1.0;
    if (!((double)rpm >= redlineRpm)) {
        lowRpmFactor = std::pow((double)rpm / redlineRpm, 0.2);
    }
    return lowRpmFactor * torque;
}

// 0x5073F0 - момент сопротивления двигателя = -(rpm*dragCoeff) - sqrt(brake)*(rpm*throttleDrag).
// Второй потребитель - перф-калькулятор в TechDataLoader.cpp.
double EngineDragEval(float rpm, float dragCoeff, float throttleDrag, float brake) {
    return -((double)rpm * dragCoeff) - std::sqrt((double)brake) * ((double)rpm * throttleDrag);
}

// 0x5074D0 - лерп с клампом t в [0,1]: (1-t)*valueAt0 + t*valueAt1. Первый аргумент не
// используется. Второй вызыватель - TopSpeedUnderLoad в TechDataLoader.cpp.
double ClampedLerp(int /*techIdUnused*/, float valueAt1, float valueAt0, float blend) {
    double t;
    if (!((double)blend >= 0.0)) {    // blend < 0 или NaN -> 0
        t = 0.0;
    } else if ((double)blend > 1.0) { // blend > 1 -> 1
        t = 1.0;
    } else {
        t = blend;
    }
    return (1.0 - t) * valueAt0 + t * valueAt1;
}

// 0x4FF4F0 - крутящий момент двигателя для оборотов rpm.
double CarVBase::EngineTorqueAtRpm(float rpm) {
    double torqueScale = InterpCurve(mTorqueScaleCurve);
    double rotMomentum = InterpCurve(mRotMomentumCurve);
    return EngineTorqueCurveEval(rpm, mRedlineRpm, (float)rotMomentum, (float)torqueScale);
}

// 0x4FF470 - момент сопротивления/торможения двигателя для rpm.
double CarVBase::EngineDragAtRpm(float rpm) {
    float brake  = mBrake;
    double curve = InterpCurve(mDragThrottleCurve);
    return EngineDragEval(rpm, mEngineDragCoeff, (float)curve, brake);
}

// 0x4FF530 - момент двигателя для текущих оборотов.
double CarVBase::EngineTorqueCurRpm() {
    return EngineTorqueAtRpm(mEngineRpm);
}

// 0x4FF540 - момент на колесе: лерп сопротивление<->момент по сцеплению clutch.
double CarVBase::EngineTorqueBlended(float rpm, float clutch) {
    float torque = (float)EngineTorqueAtRpm(rpm);
    float drag   = (float)EngineDragAtRpm(rpm);
    return ClampedLerp(mTechId, torque, drag, clutch);
}

// 0x4FF590 - отношение сопротивления к чистому моменту: -(B/(A-B)), A - момент,
// B - сопротивление. При A == B - деление на ноль.
double CarVBase::EngineDragTorqueRatio(float rpm) {
    float A  = (float)EngineTorqueAtRpm(rpm);
    double B = EngineDragAtRpm(rpm);
    return -(B / ((double)A - B));
}

// 0x4FF6F0 - коэффициент ограничения сцепления (clutch cap) в [0, 0.9]. Деления от
// нуля и NaN не защищены.
double CarVBase::ClutchCapRatio() {
    if (mGearIndex == kGearNeutral) {
        return 1.0;
    }
    if (!((double)mEngineRpm >= 1.0)) { // mEngineRpm < 1 или NaN -> 1
        return 1.0;
    }
    float S         = (float)EngineTorqueCurRpm();
    float B         = (float)EngineDragAtRpm(mEngineRpm);
    float x         = (float)DriveForceCurGear(S);
    float dragForce = (float)DriveForceCurGear(B);
    double gripSum  = SumDrivenWheelGrip();
    if (!(std::fabs((double)x) >= gripSum)) { // |x| < gripSum -> 1
        return 1.0;
    }
    if (gripSum == 0.0) {
        return 1.0;
    }
    double capRaw;
    if (mGearIndex != kGearReverse) {
        capRaw = (gripSum - dragForce) / ((double)x - dragForce);
    } else {
        capRaw = (std::fabs((double)dragForce) + gripSum) / std::fabs((double)x - dragForce);
    }
    double r = capRaw * 0.9;
    if (r > 0.9) {
        return 0.9f;
    }
    if (!(r >= 0.0)) { // r < 0 или NaN -> 0
        return 0.0;
    }
    return r;
}

// 0x4FF2A0 - коррекция тахометра: целевые обороты по режиму, сглаживание через
// mFilterEngineTach -> mEngineRpm.
void CarVBase::CorrectTach(float* target) {
    double sum        = 0.0; // аккумулятор сцепления слип-колёс
    int atLimitCount  = 0;
    int drivenCount   = 0;
    int slipCount     = 0;
    int slipCountSnap = 0;
    for (int i = 0; i < mWheelsCount; i++) {
        if (mWheelDriven[i] != 0) {
            ++drivenCount;
            if (mWheelAirborne[i] != 0) {
                ++atLimitCount;
            }
            if (mWheelSlipFlag[i] != 0) {
                sum += (double)mWheelGrip[i];
                ++slipCount;
            }
        }
    }
    slipCountSnap = slipCount;

    float clutch    = mThrottle;
    float redline   = mRedlineRpm;
    float targetRpm = *target;
    mTachSlipFactor = 1.0f;
    if (mGearIndex == kGearNeutral || atLimitCount == drivenCount) { // нейтраль или все ведущие на упоре
        targetRpm = (float)((double)clutch * redline * 3.0);
    } else if (slipCount == drivenCount && slipCount != 0) {         // все ведущие проскальзывают
        double avg = sum / (double)slipCountSnap;                    // целочисленный делитель
        if (avg > 1.0) {
            avg = 1.0;
        } else if (!(avg >= 0.0)) { // avg < 0 или NaN
            avg = 0.0;
        }
        targetRpm = (float)((1.0 - avg + avg) * 3.0 * clutch * redline);
    } else if (*target >= 0.0) {
        if ((double)redline * 0.5 > *target) {
            double loadFrac   = (double)*target / redline;
            loadFrac          = loadFrac + loadFrac;
            double clutchPart = (double)clutch * redline * (1.0 - loadFrac);
            targetRpm         = (float)(clutchPart + clutchPart + loadFrac * *target);
            mTachSlipFactor   = (float)((1.0 - loadFrac) * 0.3 + loadFrac);
        }
    } else { // *target < 0
        double clutchRpm = (double)clutch * redline;
        mTachSlipFactor  = 0.3f;
        targetRpm        = (float)(clutchRpm * 3.0);
    }
    double lower = (double)redline * 0.05;
    if (!((double)targetRpm >= lower)) {
        targetRpm = (float)lower;
    }
    mFilterEngineTach.AddVal(targetRpm, "correct_tach:filterEngineTach");
    mEngineRpm = (float)mFilterEngineTach.Calculate();
}

// ============================================================================
//  Скорости из техданных (для AI-вождения)
// ============================================================================

// 0x507560 - сила сопротивления движению на скорости speed.
double ResistanceForce(int techId, float speed, float mass) {
    const TechData& td    = gTechData[techId];
    double roll           = RollingResistanceCurve(speed, 0.1f) * mass * 10.0;
    double airPressFactor = (double)speed * td.mAirPressCoeff * 0.033;
    if (airPressFactor > 1.0) { // NaN не клампится
        airPressFactor = 1.0;
    }
    return (double)speed * td.mAirResistCoeff * speed + (airPressFactor + 1.0) * roll;
}

// 0x5075E0 - максимальная скорость на передаче gear.
double GearTopSpeed(int techId, int gear, float mass, float* outRpm) {
    const TechData& td = gTechData[techId];
    if (gear < 0 || gear >= 15) { // сравнение знаковое
        *outRpm = 0.0f;
        return 0.0f;
    }
    float trans = (&td.mReverseTransCoeff)[gear]; // единый массив 15 float
    // NaN в техданных проходит проверку на ноль (в данных не бывает)
    if (trans == 0.0f || td.mRearAxleCoeff == 0.0f) {
        *outRpm = 0.0f;
        return 0.0f;
    }
    float tach = td.mTachWithMaxPower;
    float best = 0.0f;
    // м/с на единицу rpm: rwheel*2pi/|rear_axle*trans|
    float perRpm = (float)((double)td.mWheelRadius * 6.2831852 / std::fabs((double)td.mRearAxleCoeff * trans));
    float rpm    = (float)((double)tach * 0.5);
    float rpmMax = tach * 3.0f;
    if (!((double)rpm >= (double)rpmMax)) { // вход при rpm < rpmMax (NaN тоже)
        for (;;) {
            float speed  = rpm * perRpm;    // и аргумент, и кандидат best
            float resist = (float)ResistanceForce(techId, speed, mass);
            float x      = (float)EngineTorqueCurveEval(rpm, tach, td.mMaxRotMomentum, 1.0f);
            if ((double)resist > std::fabs(TechDriveForce(techId, x, gear))) {
                break;
            }
            if (speed > best) {
                best = speed;
            }
            double next = (double)tach * 0.1 + rpm;
            rpm         = (float)next;
            if ((double)next >= (double)rpmMax) { // выход при упорядоченном >=, NaN крутит дальше
                break;
            }
        }
    }
    if (!((double)tach * 0.6 > (double)rpm)) {
        *outRpm = rpm;
        return best;
    }
    *outRpm = 0.0f;
    return 0.0f;
}

// 0x5077A0 - максимум GearTopSpeed по передачам 2..mGearsCount.
double BestGearTopSpeed(int techId, float mass, int32* outGear, float* outRpm) {
    const TechData& td = gTechData[techId];
    int32 bestGear     = 0;
    float best         = 0.0f;
    float bestRpm      = 0.0f;
    for (int gear = 2; gear <= td.mGearsCount; gear++) { // предел перечитывается каждый виток
        float rpm;
        double v = GearTopSpeed(techId, gear, mass, &rpm);
        if (v > (double)best) {
            bestGear = gear;
            best     = (float)v;
            bestRpm  = rpm;
        }
    }
    *outGear = bestGear;
    *outRpm  = bestRpm;
    return best;
}

// 0x4FF670 - опорная максимальная скорость машины.
double CarVBase::RefSpeed() {
    int32 gear;
    float rpm;
    return BestGearTopSpeed(mTechId, m_fMass, &gear, &rpm);
}

// 0x4FF640 - обороты уходят в слот собственного аргумента и выбрасываются.
double CarVBase::GearTopSpeedAt(int32 gear) {
    float rpm;
    return GearTopSpeed(mTechId, gear, m_fMass, &rpm);
}

// 0x4F2FF0 - доля доступного сцепления в [0, 1].
double CarVBase::TractionRatio() {
    if (mVehinState == kVehinStateSimple) {
        return 1.0;
    }
    float best = 1.0f;
    for (int i = 0; i < mWheelsCount; i++) { // 0xDD4
        if (mWheelAirborne[i] != 0) {        // колесо на упоре
            continue;
        }
        float mag = (float)std::fabs((double)mWheelLoad[i] * mWheelGrip[i] * mWheelLongSlip[i]);
        double v  = 1.0;
        if (mWheelBrakeForceMax[i] > mag) { // NaN -> 1.0
            v = (double)mag / mWheelBrakeForceMax[i];
        }
        if ((double)best > v) {
            best = (float)v;
        }
    }
    return best;
}

// 0x4D7540 - поза кузова mMatrix по значению.
Matrix CarVBase::GetPose() {
    return mMatrix;
}

// ============================================================================
//  Руление AI. 1.2732395664542882 - на 1 ULP выше точного 4/pi.
// ============================================================================

// 0x4D7560 - команда руления AI.
void CarVBase::SetAiSteerCommand(double angle) {
    double v = angle * 1.2732395664542882; // ~4/pi
    if (v > 1.0) {
        v = 1.0;
    } else if (!(v >= -1.0)) { // v < -1 или NaN
        v = -1.0;
    }
    if (mCabState.mAbsSteerAssist == 0 && mCurrentPlanarSpeed >= 10.0f) {
        double speed = mCurrentPlanarSpeed;
        if (RefSpeed() * 0.7 > speed) {
            // Полоса [10, 0.7*RefSpeed): линейный ужим 1 -> 0.5. RefSpeed зовётся второй раз.
            double t      = ((double)mCurrentPlanarSpeed - 10.0f) * 0.5;
            double scaled = (1.0 - t / (RefSpeed() * 0.7 - 10.0)) * v;
            if (!(scaled >= -0.4)) { // < -0.4 или NaN
                v = -0.4;
            } else if (scaled > 0.4) {
                v = 0.4;
            } else {
                v = scaled;
            }
        } else {                   // speed >= 0.7*RefSpeed (или NaN): жёсткий ужим *0.5
            double half = v * 0.5;
            if (!(half >= -0.4)) { // те же клампы, NaN -> -0.4
                v = -0.4;
            } else if (half > 0.4) {
                v = 0.4;
            } else {
                v = half;
            }
        }
    }
    if (!(mCurrentForwardSpeed >= 0.0f)) { // < 0 или NaN -> флип
        v = -v;
    }
    mCabState.mSteerCenterSmoothed = (float)v;
}

// 0x4EEA10 - опорная точка последнего колеса (оба индекса - mWheelsCount - 1).
void CarVBase::SetupSaddleWheel(int32 quick) {
    if (mCabState.mHitchMode != CarVCabState::kHitchSaddleWheel) {
        return;
    }
    const int32 last = mWheelsCount - 1;
    if (quick != 0) {
        mWheelBasePos[last].z = mWheelBasePos[0].z;
        return;
    }

    const Vector3& saddle = gTechData[mTechId].mTopSaddle;
    const Matrix& inv     = mCabState.mBodyMatrixInv;
    const Vector3 p       = inv.TransformPoint(saddle);
    mWheelBasePos[last].x = p.x;
    mWheelBasePos[last].y = p.y;
    // Точка сцепки поднята на 0.9 над опорой первого колеса
    mWheelBasePos[last].z = (float)((double)mWheelBasePos[0].z + 0.9);
}

// 0x4EEB60
void CarVBase::SetSaddleAxleLoadMode(float load) {
    mCabState.mHitchMode = CarVCabState::kHitchSaddleLoad;
    SetExtraAxleLoad(load);
}

// 0x4EE990
void CarVBase::SetupSaddleWheelMode() {
    mCabState.mHitchMode  = CarVCabState::kHitchSaddleWheel;
    const int32 numWheels = gTechData[mTechId].mNumWheels;
    mWheelsCount          = numWheels + 1;
    mCurrentWheelsCount   = numWheels + 1;
    if (mWheelsCount >= 8) {
        char text[0x12C];
        std::snprintf(text, sizeof(text), "Attempt attach SemiTrailer with %d wheels when MAX_W=%d", numWheels, 8);
        WriteLogError(text);
    }
    SetupSaddleWheel(0);
}

// 0x4F1210
int32 CarVBase::LevelPoseForCoupling() {
    if (mSaddleOverload == 0) {
        return 1;
    }
    double px;
    double py;
    double pz;
    double rx;
    double ry;
    double rz;
    mMatrix.GetPosAndRot(&px, &py, &pz, &rx, &ry, &rz);
    Matrix pose = Matrix::FromPosAndRot(px, py, pz, rx, 0.0, 0.0);
    SetPose(2, mPoseRoot, &pose);
    TryReleaseSaddleOverload();
    return 0;
}

// 0x4F7F90
void CarVBase::SetSolverLocalAngVel(float x, float y, float z) {
    CarVSolverState& s = mSolverState;
    s.mLocalAngVel.x   = x;
    s.mLocalAngVel.y   = y;
    s.mLocalAngVel.z   = z;
    s.mWorldAngVel     = s.mLocalAngVel * mAngScale;

    s.mRotVelocity = s.mWorkingPose.TransformDir(s.mWorldAngVel);
}

// 0x4EEB80 - перераспределение нагрузки с добавкой.
void CarVBase::SetExtraAxleLoad(float load) {
    CalcWheelWeights();
    const float mass      = m_fMass;
    mCabState.mSaddleLoad = load;

    saddleMassCoeff = -gWorldUp * mass * 9.8000002f;

    for (int32 i = 0; i < mWheelsCount; ++i) {
        // Добавка складывается с fabs в double, а не с уже сохранённой копией
        const double raw = std::fabs((double)mWheelWeights[i] * saddleMassCoeff.z);
        float w          = (float)raw;
        if (i > 1) {
            w = (float)((double)mCabState.mSaddleLoad / (double)(mWheelsCount - 2) + raw);
        }
        const double t         = (double)mSuspSpringRestLen[i] - (double)gSuspTravelFraction * mSuspTravelMax[i];
        mSuspSpringK[i]        = (float)((double)w / ((t / mSuspSpringRestLen[i] + 1.0f) * t));
        mSuspDampC[i]          = w;
        mWheelBrakeForceMax[i] = (float)((double)w * 1.5);
    }
}

// 0x4EECB0 - снять седельное состояние при расцепке. Режим читается до зануления
// mSaddleLoad, а обнуляется после развилки: на ветке 2 SetupSaddleWheel ещё видит
// mHitchMode == kHitchSaddleWheel. Ветка 2 проваливается в тело ветки 4, остальные
// значения проходят мимо обеих.
void CarVBase::ResetHitchState() {
    mCabState.mSaddleLoad = 0.0f;

    switch (mCabState.mHitchMode) {
        case CarVCabState::kHitchSaddleLoad:
            SetExtraAxleLoad(0.0f);
            break;
        case CarVCabState::kHitchSaddleWheel:
            SetupSaddleWheel(1);
            [[fallthrough]];
        case CarVCabState::kHitchThrottleOnly:
            mCabState.mBrakeKey   = 1;
            mCabState.mBrakeInput = 1.0f;
            break;
        default:
            break;
    }

    mCabState.mHitchMode     = CarVCabState::kHitchNone;
    mCabState.mBodyMatrixInv = gIdentityMatrix;
}

// 0x4EE5D0 - принять новые массу/матрицу кузова/тензор инерции.
void CarVBase::SetMassAndBody(float mass, const Matrix* bodyMatrix, const Vector3* inertia) {
    m_fMass           = mass;
    mAngScale         = *inertia;
    mLocalAngVelScale = gUnitVector / mAngScale;

    const Matrix inv         = bodyMatrix->GetInverse();
    mCabState.mBodyMatrixInv = inv;

    for (int32 i = 0; i < mWheelsCount; ++i) {
        mWheelBasePos[i] = inv.TransformPoint(gTechData[mTechId].mRs[i]);

        if (i == mWheelsCount - 1 && mCabState.mHitchMode == CarVCabState::kHitchSaddleWheel) {
            SetupSaddleWheel(0);
        }

        mWheelBaseLen[i]         = (float)mWheelBasePos[i].Length();
        mWheelBasePosSnapshot[i] = mWheelBasePos[i];
        mWheelBaseLenSnapshot[i] = mWheelBaseLen[i];

        mWheelLocalPos[i] = mWheelBasePos[i] - gWorldUp * 0.4f;
    }

    mRearAxleDist = (float)std::fabs((double)mWheelBasePos[2].y);
    if (mWheelsCount == 6) {
        mRearAxleDist = (float)std::fabs((double)mWheelBasePos[4].y);
    }

    mRideHeight      = (float)(((double)mSaddleOffset - mWheelBasePos[0].z) + (double)gSuspTravelFraction * mSuspTravelMax[0]);
    mCurrentMass     = m_fMass;
    mCurrentAngScale = mAngScale;

    CalcWheelWeights();

    saddleMassCoeff = -gWorldUp * m_fMass * 9.8000002f;

    for (int32 i = 0; i < mWheelsCount; ++i) {
        // fabs остаётся в double, в деление идёт неокруглённое значение
        const double w         = std::fabs((double)mWheelWeights[i] * saddleMassCoeff.z);
        const float wf         = (float)w;
        const double t         = (double)mSuspSpringRestLen[i] - (double)gSuspTravelFraction * mSuspTravelMax[i];
        mSuspSpringK[i]        = (float)(w / ((t / mSuspSpringRestLen[i] + 1.0f) * t));
        mSuspDampC[i]          = wf;
        mWheelBrakeForceMax[i] = (float)((double)wf * 1.5);
    }

    if (mCabState.mHitchMode == CarVCabState::kHitchSaddleLoad) {
        SetExtraAxleLoad(mCabState.mSaddleLoad);
    }
}

// ============================================================================
//  0x4FF890 - покадровое обновление двигателя/КПП. 0.6f - порог свежего спавна,
//  gEngineStopFadeTime = 2.98f.
// ============================================================================

// Мировая позиция эмиттера звука двигателя: точка (mWheelLocalPos[i] + gWorldUp*h)
// трансформируется через mMatrix.
static Vector3 EngineEmitterWorldPos(const Matrix& m, float h, const Vector3& wl) {
    return m.TransformPoint(gWorldUp * h + wl);
}

void CarVBase::make_inner_EngineGearboxUpdate() {
    float& brake           = mBrake;
    float& throttle        = mThrottle;
    int16& shiftCmd        = mCabState.mShiftCommand; // регистр команды сдвига
    const float flt_674410 = 0.6f;

    // Сброс тормоза + гейт "только что заспавнен"
    brake = 0.0f;
    if (!((double)mTimeSinceSpawn >= (double)flt_674410)) { // mTimeSinceSpawn < 0.6 или NaN
        throttle   = 0.05f;
        mGearIndex = kGearNeutral;
    }
    double tick         = GetGameTickCount();
    float now           = (float)tick;
    float brakeHeldTime = (float)(tick - (double)mBrakePressStartTime); // время с отпускания тормоза

    // Расчёт тормоза mBrake по состоянию ввода
    int digitalInput; // флаг режима ввода
    if (mCabState.mBrakeKey || mCabState.mThrottleKey || !mCabState.mAnalogPedals) {
        digitalInput = 1;
        brake        = 0.0f; // повторный стор
        int16 sub    = mCabState.mBrakeKey;
        if (sub == 1) {
            brake = (float)(((double)brakeHeldTime + 0.001) / ((double)brakeHeldTime + 1.0));
        } else if (sub == 2) {
            brake = (float)(((double)brakeHeldTime + 0.001) / ((double)brakeHeldTime + 0.1));
        }
    } else {
        digitalInput = 0;
        if (mCabState.mHandbrakeFsm < CarVCabState::kHandbrakeOn) {
            if ((double)mCabState.mBrakeInput >= 0.0 && (double)mCabState.mBrakeInput <= 1.0) {
                brake = mCabState.mBrakeInput;
            }
        } else {
            brake = 1.0f;
        }
    }

    // --- гейт mBrake <= 0.001 / иначе позиции эмиттеров звука ---
    if (!((double)brake > 0.001)) { // brake <= 0.001 или NaN
        mBrakePressStartTime = now;
    } else if ((double)mForwardSpeed > 0.5 && (double)brake > 0.5 && mWheelAirborne[0] == 0 && mWheelAirborne[1] == 0) {
        mWheelVaporLevel     = (InterpCurve(mWheelSpinCurve) > 0.0) ? kWheelVaporNormal : kWheelVaporStrong;
        mEngineSoundEmitterA = EngineEmitterWorldPos(mMatrix, mSuspRefHeight[0], mWheelLocalPos[0]);
        mEngineSoundEmitterB = EngineEmitterWorldPos(mMatrix, mSuspRefHeight[1], mWheelLocalPos[1]);
    }

    // --- гейт двигателя ---
    if (!mCabState.mHasEngine) { // двигатель выключен
        mEngineState = kEngineOff;
        goto LABEL_207;
    }
    if (mEngineState != kEngineRunning) {
        mEngineTorque = 0.0f;
        mEngineRpm    = 0.0f;
        mFilterEngineTach.AddVal(0.0f, "make_inner:filterEngineTach#3");
        mEngineRpm        = (float)mFilterEngineTach.Calculate();
        mEngLoadSoundFlag = 0;
        mGearIndex        = kGearNeutral;
        goto LABEL_207;
    }

    // ===== Основное обновление (mEngineState == kEngineRunning) =====
    {
        float throttleHeldTime = (float)((double)now - (double)mThrottlePressStartTime); // время с "газ отпущен"
        float rpm              = (float)PredictedRpmAtGear(mGearIndex);
        CorrectTach(&rpm);
        float clutchCap = (float)ClutchCapRatio();

        // --- расчёт газа mThrottle ---
        if (digitalInput) {
            throttle  = (float)(int)(mCabState.mThrottleKey > 0 ? 1 : 0); // fild
            int16 f14 = mCabState.mThrottleKey;
            if (f14 > 1) {
                throttle = (float)((double)throttleHeldTime / ((double)throttleHeldTime + 0.2) * (double)throttle);
            } else if (f14 == 1) {
                throttle           = (float)((double)throttleHeldTime * 0.85 / ((double)throttleHeldTime + 0.6) * (double)throttle);
                float throttleCopy = throttle;
                double throttleCap = (double)clutchCap * 0.9;
                if ((double)throttleCopy > throttleCap) {
                    throttle = (float)throttleCap;
                }
            } else { // f14 <= 0
                mThrottlePressStartTime = now;
            }
        } else { // digitalInput == 0
            if ((double)mCabState.mThrottleInput >= 0.0) {
                throttle = ((double)mCabState.mThrottleInput > 1.0) ? 1.0f : mCabState.mThrottleInput;
            } else {
                throttle = 0.0f;              // mThrottleInput < 0 или NaN
            }
            if (!((double)throttle >= 0.1)) { // throttle < 0.1 или NaN
                mThrottlePressStartTime = now;
            }
            bool gripLimit = mCabState.mAbsTractionLimit != 0 || (gClutchConfigFlag != 0 && mCabState.mIsPlayerDriven != 0);
            if (mCabState.mIsPlayerDriven != 0 && mCabState.mThrottleLimit != CarVCabState::ThrottleLimit::Default) {
                gripLimit = mCabState.mThrottleLimit == CarVCabState::ThrottleLimit::Grip;
            }
            if (gripLimit && mCabState.mNoKbd == 0) {
                double throttleCap = (double)clutchCap * 0.9;
                if ((double)throttle > throttleCap) {
                    throttle = (float)throttleCap;
                }
            }
        }

        // --- idle-floor газа + downshift-to-neutral ---
        if (mGearIndex == kGearReverse || mGearIndex == kGearFirst) { // 0x4FFE3C
            double absPlanarSpeed = std::fabs((double)mPlanarSpeed);
            double creepBoost;
            if (absPlanarSpeed >= 1.3888888359069735) {
                creepBoost = 0.0;
            } else {
                creepBoost = (1.3888888359069735 - absPlanarSpeed) * 0.7200000274658152;
            }
            double idleThrottle = EngineDragTorqueRatio(mEngineRpm) + creepBoost * 0.2;
            if (mGearIndex == kGearFirst && idleThrottle > (double)throttle && !(std::fabs((double)mPlanarSpeed) >= 2.0)) {
                throttle = (float)idleThrottle;
            }
            if (mGearIndex == kGearReverse) {
                double reverseIdleThrottle = idleThrottle * 0.2;
                if (!((double)throttle >= reverseIdleThrottle) && !(std::fabs((double)mPlanarSpeed) >= 2.0)) {
                    throttle = (float)reverseIdleThrottle;
                }
            }
        } else {
            if (!((double)throttle >= 0.05)) { // throttle < 0.05 или NaN
                throttle = 0.05f;
            }
            if ((mGearIndex == kGearFirst || mGearIndex == kGearReverse) && !((double)throttle >= 0.1) // throttle < 0.1 или NaN
                && !(std::fabs((double)mForwardSpeed) >= 1.0)                                          // |mForwardSpeed| < 1.0 или NaN
                && (!digitalInput || !mCabState.mThrottleKey)) {
                shiftCmd = CarVCabState::kShiftNeutral;
            }
        }

        // --- throttleActive: газ/передача активны ---
        int throttleActive;
        if (digitalInput) {
            throttleActive = (mCabState.mThrottleKey > 0) ? 1 : 0;
        } else {
            throttleActive = ((double)mCabState.mThrottleInput > 0.1) ? 1 : 0; // NaN -> 0
        }

        // --- ручная пре-логика shiftCmd (только mIsAutoGearbox) ---
        if (mIsAutoGearbox && mGearIndex > kGearReverse) {
            int shiftPending = mShiftPending;
            if (!(shiftPending && !shiftCmd)) { // не (pending && shiftCmd==0)
                if (shiftCmd == CarVCabState::kShiftDown) {
                    shiftCmd = CarVCabState::kShiftReverse;
                }
                if (!throttleActive && shiftCmd != CarVCabState::kShiftReverse && mGearIndex != kGearFirst) {
                    shiftCmd = CarVCabState::kShiftNone;
                }
                int16 cmd = shiftCmd;
                if ((cmd == CarVCabState::kShiftUp || cmd == CarVCabState::kShiftDrive) && (mGearIndex > kGearNeutral || (cmd == CarVCabState::kShiftDrive && shiftPending && mTargetGear > kGearNeutral))) {
                    shiftCmd = CarVCabState::kShiftNone;
                } else if (cmd == CarVCabState::kShiftReverse) {
                    if (mGearIndex != kGearNeutral) {
                        goto LABEL_108;
                    }
                    if (shiftPending && !mTargetGear) {
                        shiftCmd = CarVCabState::kShiftNone;
                    }
                }
                if (mGearIndex == kGearNeutral) {
                    if (!shiftPending && mCabState.mSeatMode == 2) {
                        if (throttleActive) {
                            int16 cmdAtNeutral = shiftCmd;
                            if (cmdAtNeutral != CarVCabState::kShiftReverse && cmdAtNeutral != CarVCabState::kShiftNeutral) {
                                shiftCmd = CarVCabState::kShiftUp;
                            }
                        }
                    }
                    goto LABEL_129;
                }
            } else {
                goto LABEL_129;
            }
        } else {
            // mIsAutoGearbox == 0 или mGearIndex <= 0: в обход авто-поиска LABEL_108
            // (он только для ручного режима).
            goto LABEL_129;
        }

    LABEL_108:
        // В воздухе обороты по ведущим колёсам не видны (PredictedRpmAtGear даёт 0): без газа
        // поиск ушёл бы в нейтраль, из которой выводит только газ. Передача держится до касания.
        if (shiftCmd == CarVCabState::kShiftNone && !DrivenWheelsAirborne()) {
            float curTorque     = (float)EngineTorqueAtRpm(rpm);
            float curDriveForce = (float)DriveForceCurGear(curTorque);
            if (!((double)mRedlineRpm * 0.2 > std::fabs((double)rpm))  // redline*0.2 <= |rpm| или NaN
                || ((double)throttle >= 0.1 && !((double)brake > 0.1)) // throttle>=0.1 && brake<=0.1
                || (digitalInput && mCabState.mThrottleKey)) {
                int downFrom = mGearIndex;
                if (downFrom > 2) { // downshift search (0x5000CA)
                    float bestForce = 0.0f;
                    double thr      = (double)curDriveForce * 1.2;
                    for (int gear = downFrom - 1; gear >= 2; --gear) {
                        float rpmG    = (float)PredictedRpmAtGear(gear);
                        float torqueG = (float)EngineTorqueAtRpm(rpmG);
                        double force  = DriveForceAtGear(torqueG, gear);
                        if (force > thr && bestForce < force) {
                            bestForce = static_cast<float>(force);
                            shiftCmd  = (int16)(gear + CarVCabState::kShiftToGear);
                        }
                    }
                }
                int upFrom     = mGearIndex;
                int gearsCount = m_dwGearsCount;
                if (upFrom < gearsCount) { // upshift search
                    float bestForce = 0.0f;
                    double thr      = (double)curDriveForce * 1.2;
                    for (int gear = upFrom + 1; gear <= gearsCount; ++gear) {
                        float rpmG    = (float)PredictedRpmAtGear(gear);
                        float torqueG = (float)EngineTorqueAtRpm(rpmG);
                        double force  = DriveForceAtGear(torqueG, gear);
                        if (force > thr && bestForce < force) {
                            bestForce = static_cast<float>(force);
                            shiftCmd  = (int16)(gear + CarVCabState::kShiftToGear);
                        }
                    }
                }
            } else {
                shiftCmd = CarVCabState::kShiftNeutral;
            }
        }

    LABEL_129:
        if (!mIsAutoGearbox) {
            int16 cmd = shiftCmd;
            if ((cmd == CarVCabState::kShiftUp && mGearIndex < m_dwGearsCount) || (cmd == CarVCabState::kShiftDown && mGearIndex > kGearReverse)) {
                float curTorque     = (float)EngineTorqueCurRpm();
                float curDriveForce = (float)DriveForceCurGear(curTorque);
                if (shiftCmd <= 0) { // downshift
                    float bestForce = 0.0f;
                    for (int i = mGearIndex - 1; i > 0; --i) {
                        if (i != 1) {
                            float rpmG    = (float)PredictedRpmAtGear(i);
                            float torqueG = (float)EngineTorqueAtRpm(rpmG);
                            double force  = DriveForceAtGear(torqueG, i);
                            if (force > (double)curDriveForce * 1.1 && bestForce < force) {
                                bestForce = static_cast<float>(force);
                                shiftCmd  = (int16)(i + CarVCabState::kShiftToGear);
                            }
                        }
                    }
                } else { // upshift
                    float bestForce = 0.0f;
                    for (int gear = mGearIndex + 1; gear <= m_dwGearsCount; ++gear) {
                        if (gear != 1) {
                            float rpmG    = (float)PredictedRpmAtGear(gear);
                            float torqueG = (float)EngineTorqueAtRpm(rpmG);
                            double force  = DriveForceAtGear(torqueG, gear);
                            if (force > (double)curDriveForce * 1.1 && bestForce < force) {
                                bestForce = static_cast<float>(force);
                                shiftCmd  = (int16)(gear + CarVCabState::kShiftToGear);
                            }
                        }
                    }
                }
            }
        }

        // --- диспетчер команды shiftCmd ---
        {
            int16 cmd = shiftCmd;
            if (!cmd) {
                goto LABEL_177;
            }
            int targetChanged = 0;
            if (cmd == CarVCabState::kShiftNeutral) {
                if (mTargetGear != kGearNeutral && mGearIndex != kGearNeutral) {
                    mTargetGear   = kGearNeutral;
                    targetChanged = 1;
                }
                goto LABEL_172;
            }
            if (cmd == CarVCabState::kShiftFirst) {
                if (mGearIndex == kGearFirst) {
                    goto LABEL_172;
                }
                goto LABEL_155;
            }
            if (cmd > CarVCabState::kShiftFirst && cmd < m_dwGearsCount + CarVCabState::kShiftFirst) {
                int gear = cmd - CarVCabState::kShiftToGear;
                if (mGearIndex != gear && mTargetGear != gear) {
                    mTargetGear   = gear;
                    targetChanged = 1;
                }
                goto LABEL_172;
            }
            // cmd < 22 && != 21, либо cmd >= gears+22:
            if (cmd == CarVCabState::kShiftDrive) {
                if (mGearIndex >= kGearFirst) {
                    goto LABEL_172;
                }
                goto LABEL_155; // mGearIndex < kGearFirst -> target=kGearFirst
            }
            if (cmd == CarVCabState::kShiftReverse) {
                if (mGearIndex != kGearReverse && mTargetGear != kGearReverse) {
                    mTargetGear   = kGearReverse;
                    targetChanged = 1;
                }
                goto LABEL_172;
            }
            // Прочие значения shiftCmd:
            if (!mShiftPending) {
                targetChanged = 1;
                mTargetGear   = mGearIndex;
            }
            mTargetGear += cmd;
            goto LABEL_172;

        LABEL_155:
            if (mTargetGear != kGearFirst) {
                mTargetGear   = kGearFirst;
                targetChanged = 1;
            }
            // fall to LABEL_172

        LABEL_172: {
            int targetGear = mTargetGear;
            if (targetGear <= -1 || targetGear >= m_dwGearsCount + 1) {
                mTargetGear = mGearIndex;
            } else if (targetChanged) {
                mShiftPending   = cmd;
                mShiftStartTime = now;
                mShiftStartRpm  = mEngineRpm; // снимок оборотов на старте сдвига
            }
        }
        }

    LABEL_177: {
        int pendingShift = mShiftPending;
        mCurrentShiftDir = 0;
        if (pendingShift) {
            float shiftDuration;
            if (mTargetGear == kGearNeutral) {
                shiftDuration = mShiftTimeNeutral;
            } else if (mIsAutoGearbox) {
                shiftDuration = mShiftTimeAuto;
            } else {
                shiftDuration = mShiftTimeManual;
            }
            double shiftElapsed = (double)now - (double)mShiftStartTime;
            if (!(shiftElapsed > (double)shiftDuration)) { // shiftElapsed <= shiftDuration или NaN -> интерполяция
                double ratio = shiftElapsed / (double)shiftDuration;
                float newRpm = (float)((1.0 - ratio) * (double)mShiftStartRpm + ratio * (double)mRedlineRpm);
                mEngineRpm   = newRpm;
                mFilterEngineTach.AddVal(newRpm, "make_inner:filterEngineTach#2");
                double calc      = mFilterEngineTach.Calculate();
                int shiftDir     = mShiftPending;
                mGearIndex       = kGearNeutral; // на время сдвига
                mEngineRpm       = (float)calc;
                mCurrentShiftDir = shiftDir;
            } else {
                int gearsCount = m_dwGearsCount;
                mGearIndex     = mTargetGear;
                if (mTargetGear > gearsCount) {
                    mGearIndex = gearsCount;
                }
                if (mGearIndex < 0) {
                    mGearIndex = 0;
                }
                double throttleRpm = (double)mRedlineRpm * (double)throttle;
                mShiftPending      = 0;
                mShiftStartTime    = 0;
                mStallCheckTime    = now;
                float engRpm       = (float)(throttleRpm + throttleRpm);
                mEngineRpm         = engRpm;
                mFilterEngineTach.AddVal(engRpm, "make_inner:filterEngineTach#1");
                mEngineRpm  = (float)mFilterEngineTach.Calculate();
                mTargetGear = -1;
            }
        }
    }

        // --- крутящий момент на колесе + fuel-cut ---
        {
            double blended = EngineTorqueBlended(mEngineRpm, throttle);
            mEngineTorque  = (float)DriveForceCurGear2((float)blended);
            if ((double)now - (double)mStallCheckTime >= (double)mStallCheckDelay) {
                if (!mIsAutoGearbox && mGearIndex != kGearNeutral && (double)mRedlineRpm * 0.1 > (double)mEngineRpm) {
                    mCabState.mStartStallCmd = CarVCabState::kStartStallStop;
                }
                mStallCheckTime = 0.0f;
            }
        }

        // --- флаг звука нагрузки + расход топлива + стейт-машина зажигания ---
        mEngLoadSoundFlag = 0;
        if (!((double)now - (double)mThrottlePressStartTime >= 2.0) // < 2.0 или NaN
            && !((double)mForwardSpeed >= 10.0)                     // < 10.0 или NaN
            && (double)throttle > 0.5) {
            mEngLoadSoundFlag = 1;
        }
        float dt = (float)GetClampedFrameDt();
        if (mCabState.mConsumesFuel != 0) { // расход топлива
            double fuelUse = InterpCurve(mTorqueScaleCurve) * (std::fabs((double)mEngineRpm) * (double)throttle / (double)mRedlineRpm) * (double)dt;
            BlendCurveDown(mFuelCurve, (float)fuelUse);
        }
        double fuel = InterpCurve(mFuelCurve);
        if (fuel > 0.0) { // двигатель работает
            mEngineState = kEngineRunning;
        } else {          // заглох
            mEngineTorque     = 0.0f;
            mEngLoadSoundFlag = 0;
            mEngineState      = kEngineStopping;
        }
    } // конец основного блока

LABEL_207:
    mFilterEngineAccel.AddVal(mEngineTorque, "make_inner:filterEngineAccel#1");
    mEngineTorque = (float)mFilterEngineAccel.Calculate();
    if (mEngineState == kEngineRunning && mCabState.mStartStallCmd == CarVCabState::kStartStallStop && !((double)flt_674410 * 4.0 >= (double)now - (double)mEngStateTimerA)) { // < diff или NaN
        mEngineState = kEngineStopping;
    }

    // --- финальная стейт-машина двигателя ---
    if (mEngineState == kEngineStopping) {
        float diff = (float)((double)now - (double)mEngStateTimerB);
        if ((double)gEngineStopFadeTime - GetClampedFrameDt() >= (double)diff) {
            goto LABEL_214;
        }
        mEngineState = kEngineOff;
        goto LABEL_214;
    }
    // mEngineState != kEngineStopping:
    mEngStateTimerB = now;
    {
        int f7c = mCabState.mStartStallCmd;
        if (f7c == CarVCabState::kStartStallStart) {
            mEngineState = kEngineStarting;
        } else if (mEngineState == kEngineOff) {
            mEngStateTimerA = now;
        }
        if (mEngineState != kEngineStarting) {
            goto LABEL_214;
        }
        // mEngineState == kEngineStarting:
        if (!((double)flt_674410 >= (double)now - (double)mEngStateTimerA) // flt_674410 < diff или NaN
            && mCabState.mIsPlayerDriven == 1 && f7c == 0) {
            goto LABEL_START_RUN;
        }
        if (mCabState.mIsPlayerDriven != 0) {
            goto LABEL_214;
        }
    LABEL_START_RUN:
        if (InterpCurve(mFuelCurve) > 0.0) {
            mEngineState = kEngineRunning;
        } else {
            mEngineState = kEngineOff;
        }
    }

LABEL_214:
    mCabState.mStartStallCmd = 0;
}

// ============================================================================
//  0x5008E0 - обновление руля на суб-шаге + обновление двигателя/КПП.
//  gSteeringTuning 2.0f / 0.66f.
// ============================================================================
void CarVBase::UpdateSteering() {
    float& steer = mSteerInput;
    float dt     = (float)GetClampedFrameDt();

    // авто-центр: нет нажатий L/R и ввод не с клавиатуры (mCabState.mAnalogSteering != 0)
    int autoCenter = (!mCabState.mSteerLeftPressed && !mCabState.mSteerRightPressed && mCabState.mAnalogSteering);
    int netDir     = (int)mCabState.mSteerLeftPressed - (int)mCabState.mSteerRightPressed;

    // смена источника ввода при активной сцепке/гейте -> сброс таймеров руления
    if ((uint8)mCabState.mNoKbd != mPrevNoKbd && (mCabState.mIsPlayerDriven || mCabState.mAbsSteerAssist)) {
        mCabState.mSteerTimerB = GetGameTickCount() - (double)dt;
        mCabState.mSteerTimerA = GetGameTickCount() - (double)dt;
    }

    // коэф. сглаживания damping по mCabState.mSteerDamp (настройка [0..1])
    float damping;
    if ((double)mCabState.mSteerDamp >= 0.05) {
        if ((double)mCabState.mSteerDamp <= 0.95) {
            damping = (float)pow((1.0 - (double)mCabState.mSteerDamp) * 0.99 + 0.01,
                (double)dt * 10.0);
        } else {
            damping = 0.1f;
        }
    } else {
        damping = 1.0f;
    }

    if (autoCenter) {
        // сглаживание "центрального" значения mSteerCenterSmoothed и подтяжка руля к нему
        double center                  = ((double)mCabState.mSteerRate + (double)mCabState.mSteerRate + 0.2) * (double)mCabState.mSteerCenterSmoothed;
        mCabState.mSteerCenterSmoothed = (float)center;
        if (center > 1.0) {
            mCabState.mSteerCenterSmoothed = 1.0f;
        }
        if (!(mCabState.mSteerCenterSmoothed >= -1.0f)) {
            mCabState.mSteerCenterSmoothed = -1.0f;
        }
        if (mCabState.mSteerCenterSmoothed > 1.0f) {
            mCabState.mSteerCenterSmoothed = 1.0f;
        }
        if (!(mCabState.mSteerCenterSmoothed >= -1.0f)) {
            mCabState.mSteerCenterSmoothed = -1.0f;
        }
        if (mSteerEngaged) {
            double blended = ((double)mCabState.mSteerCenterSmoothed - (double)steer) * (1.0 - (double)damping) + (double)steer;
            steer          = (float)blended;
            if ((double)dt * 0.5 > fabs(blended - (double)mCabState.mSteerCenterSmoothed)) {
                mSteerEngaged = 0;
            }
        } else {
            steer = mCabState.mSteerCenterSmoothed;
        }
    } else {
        double absSpeed  = fabs((double)mForwardSpeed);
        mSteerEngaged    = 1;
        float steerLimit = (float)(20.0 / (absSpeed + 20.0));
        if (mCabState.mIsPlayerDriven != 0 && mCabState.mNoKbd == 0) { // машина игрока && ввод с клавиатуры
            double limitRaw;
            if (absSpeed >= 0.1) {
                double num = (double)mAvgContactGrip * (double)mApparentGravityNormal * (double)mWheelbase;
                limitRaw   = atan2(num / ((double)mSpeed * (double)mSpeed), 1.0) * 1.5;
            } else {
                limitRaw = 1.0;
            }
            steerLimit = (float)limitRaw;
            if (limitRaw > 1.0) {
                steerLimit = 1.0f;
            }
        }
        if (mCabState.mNoKbd) { // noKbd (AI/не клавиатура)
            steerLimit      = 1.0f;
            gSteeringTuning = 2.0f;
        } else {
            gSteeringTuning = 0.66f;
        }

        uint8 steerL = mCabState.mSteerLeftPressed;
        if (steerL != 1 || mCabState.mSteerRightPressed != 1) { // не оба нажаты
            if (steerL) {
                // руль влево: интеграция к +steerLimit (таймер mCabState.mSteerTimerA)
                double A         = GetGameTickCount() - mCabState.mSteerTimerA + 0.2;
                double B         = 1.0 / (fabs((double)mForwardSpeed) * 0.25 + 1.0);
                double steerStep = A * B * (double)mCabState.mSteerRate * (double)dt * 20.0 * (double)gSteeringTuning;
                if (steer >= 0.0f) {
                    if (mCabState.mNoKbd || (double)dt + (double)steerLimit >= (double)steer) {
                        double stepped = steerStep + (double)steer;
                        steer          = (float)stepped;
                        if (stepped > (double)steerLimit) {
                            steer = steerLimit;
                        }
                    } else {
                        if (steer > 1.0f) {
                            steer = 1.0f;
                        }
                        double relaxed = (double)steer - (double)dt;
                        steer          = (float)relaxed;
                        if (relaxed > (double)steerLimit - (double)dt && !(relaxed >= (double)steerLimit)) {
                            steer = steerLimit;
                        }
                    }
                } else { // steer < 0 (или NaN)
                    double dampedSteer = (double)damping * (double)steer;
                    double decayed     = fabs(dampedSteer) * (double)dt + dampedSteer;
                    steer              = (float)decayed;
                    if (decayed > 0.0) {
                        steer = 0.0f;
                    }
                    double stepped = steerStep + (double)steer;
                    steer          = (float)stepped;
                    if (stepped > (double)steerLimit) {
                        steer = steerLimit;
                    }
                }
            } else if (mCabState.mSteerRightPressed) {
                // руль вправо: зеркало (таймер mCabState.mSteerTimerB, знак -steerLimit)
                double A         = GetGameTickCount() - mCabState.mSteerTimerB + 0.2;
                double B         = 1.0 / (fabs((double)mForwardSpeed) * 0.25 + 1.0);
                double steerStep = A * B * (double)mCabState.mSteerRate * (double)dt * 20.0 * (double)gSteeringTuning;
                if (!(steer > 0.0f)) {
                    float negLimit = -steerLimit;
                    if (mCabState.mNoKbd || !(-(double)steerLimit - (double)dt > (double)steer)) {
                        double stepped = (double)steer - steerStep;
                        steer          = (float)stepped;
                        if (!(stepped >= (double)negLimit)) {
                            steer = negLimit;
                        }
                    } else {
                        if (!(steer >= -1.0f)) {
                            steer = -1.0f;
                        }
                        double relaxed = (double)dt + (double)steer;
                        steer          = (float)relaxed;
                        if (!(relaxed >= (double)dt - (double)steerLimit) && relaxed > (double)negLimit) {
                            steer = negLimit;
                        }
                    }
                } else { // steer > 0
                    double dampedSteer = (double)damping * (double)steer;
                    double decayed     = dampedSteer - fabs(dampedSteer) * (double)dt;
                    steer              = (float)decayed;
                    if (!(decayed >= 0.0)) {
                        steer = 0.0f;
                    }
                    double stepped = (double)steer - steerStep;
                    steer          = (float)stepped;
                    float negLimit = -steerLimit;
                    if (!(stepped >= (double)negLimit)) {
                        steer = negLimit;
                    }
                }
            } else {
                steer = (float)((double)damping * (double)steer); // оба отпущены - затухание
            }
        }
    }

    // снимки угла руля + таймеров по направлению нажатия
    if (netDir <= 0) {
        mCabState.mSteerTimerA = GetGameTickCount();
    }
    if (netDir >= 0) {
        mCabState.mSteerTimerB = GetGameTickCount();
    }

    // FSM руления mCabState.mSteerFsm (0/1/2/3) + сохранение prevNoKbd
    bool field1Azero = (mCabState.mHandbrakeKey == 0);
    mPrevNoKbd       = (uint8)mCabState.mNoKbd;
    int16 fsm        = mCabState.mHandbrakeFsm;
    if (field1Azero) {
        if (fsm == CarVCabState::kHandbrakeReleasing) {
            mCabState.mHandbrakeFsm = CarVCabState::kHandbrakeOff;
        } else if (fsm == CarVCabState::kHandbrakeEngaging) {
            mCabState.mHandbrakeFsm = CarVCabState::kHandbrakeOn;
        }
    } else if (fsm) {
        if (fsm == CarVCabState::kHandbrakeOn) {
            mCabState.mHandbrakeFsm = CarVCabState::kHandbrakeReleasing;
        }
    } else {
        mCabState.mHandbrakeFsm = CarVCabState::kHandbrakeEngaging;
    }
    if (mCabState.mHandbrakeFsm < CarVCabState::kHandbrakeOn) {
        mIsHandbrakeOn = 0;
    } else {
        mCabState.mBrakeKey = 1;
        mIsHandbrakeOn      = 1;
    }

    make_inner_EngineGearboxUpdate();

    mCabState.mShiftCommand = CarVCabState::kShiftNone;
    mMineHitId              = 0;
    mMineImpulse            = gZeroVector;
    mTirePunctureEvent      = 0;
}

// ============================================================================
//  0x4FDD10 - главный покадровый интегратор физики Car_V (17 фаз): аккумулятор
//  сил -> интегратор скорости/позы -> коллизия/укладка -> снимки.
// ============================================================================
int CarVBase::run1() {
    uint8* b4         = mAirborneFlags;
    uint8* b8         = mAirborneFlags2;
    const Vector3& mZ = mMovingZVector;

    // --- Ф0: вход / тайминг ---
    Check_V_len(&mVelocity, "_Car_V::run1 #1", 150.0f);
    float dt        = (float)GetClampedFrameDt();
    mTimeSinceSpawn = (float)(GetGameTickCount() - (double)mSpawnTime);
    WheelDamageAndDrivetrain();
    UpdateSteering();

    // --- Ф1: сброс аккумуляторов + масса-взвешенная опора седла ---
    mTirePunctureEvent = 0;
    mMineHitId         = 0;
    mMineImpulse       = gZeroVector;
    mBreakdownEvent    = 0;
    float mass         = m_fMass;
    saddleMassCoeff    = mGravityForce * mass;
    for (int i = 0; i < mWheelsCount; ++i) {
        mWheelSkidAccum[i]     = 0.0f;
        mWheelSkidAccumCopy[i] = 0.0f;
        mWheelSkidVel[i]       = 0.0f;
    }

    // --- Ф2: сброс кабины при взводе флага события ---
    if (mCabState.mControlsResetPending) {
        mSaddleOverload                 = 0;
        mCabState.mControlsResetPending = 0;
        mCabState.mSteerCenterSmoothed  = 0.0f;
        mSteerInput                     = 0.0f;
        mSteerInput                     = 0.0f; // повторная запись
        mBrake                          = 0.0f;
        mThrottle                       = 0.05f;
        mSteerEngaged                   = 0;
        mCabState.Reset();
    }

    // --- Ф3: снимки прошлого кадра + пост-интеграция; локальные позиции колёс ---
    SavePrevState();
    PostIntegrateWheelFlags();
    for (int i = 0; i < mWheelsCount; ++i) {
        mWheelLoadGrip[i]  = 0.0f;
        mWheelSideForce[i] = gZeroVector;
        mWheelLocalPos[i]  = mInvMatrix.TransformPoint(mWheelWorldPos[i]);
        mWheelSliding[i]   = 0;
    }

    // --- Ф4: mMovingZVector в локальные оси + целевой угол руля ---
    mMovingZLocal    = mInvMatrix.TransformDir(mZ);
    float steerAngle = (float)CalcSteerTarget();
    mSteerAngle      = steerAngle;
    Matrix steerRot  = Matrix::RotationZ(steerAngle);
    UpdateWheelKinematicsFacade(&steerRot);
    AggregateContactFlags();

    // --- Ф5: центробежная/боковая сила ---
    // sideFactor и sideMag остаются в double до использования; sinSteer (float-копия) -
    // только для знакового сравнения; fabs берётся от неокруглённого sin.
    double sinD        = std::sin((double)mSteerAngle);
    float sinSteer     = (float)sinD;
    double sideFactorD = b4[1] ? 0.0 : std::fabs(sinD) / mWheelbase;
    float latAbs       = (float)std::fabs((double)mForwardSpeed);
    double sideMagD    = sideFactorD * latAbs;
    float sideMag      = (float)sideMagD;
    float sideMag2     = (float)(sideMagD * latAbs);
    float sideSign     = 1.0f;
    int sinPos         = (sinSteer > 0.0f) ? 1 : 0;
    double frontDot    = mMoveDirection.Dot(mScreenForwardLocal);
    int dotPos         = (frontDot > 0.0) ? 1 : 0;
    if (sinPos != dotPos) {
        sideSign = -1.0f;
    }
    double lateralMag = sideFactorD * ((double)sideSign * mPlanarSpeed);
    mLateralForce     = mZ * (float)lateralMag;
    // mTractionForceAccum = cross(mMovingZVector, mMoveDirection) * (sideSign*mass*sideMag2),
    // повёрнутый матрицей руля steerRot
    float forceMag      = (float)(((double)sideSign * m_fMass) * sideMag2);
    mTractionForceAccum = steerRot.TransformDir(mZ.Cross(mMoveDirection) * forceMag);
    WheelSpinIntegrate();

    // --- Ф6: внешние точечные силы; particleVelSum кормит Ф9 ---
    Vector3 particleVelSum = gZeroVector;
    for (int i = 0; i < mCabState.mExtForceCount; ++i) {
        particleVelSum += mCabState.mExtForces[i];
    }
    mBodyForceAccum  = gZeroVector;
    mBodyTorqueAccum = gZeroVector;

    // --- Ф7: силы/моменты колёс -> mBodyForceAccum; флаг anyAtLimit ---
    int anyAtLimit = 0;
    for (int i = 0; i < mWheelsCount; ++i) {
        if (anyAtLimit || mWheelAirborne[i]) {
            anyAtLimit = 1;
        }
        Vector3 wforce = gZeroVector;
        Vector3 wextra = gZeroVector;
        if (!mWheelAirborne[i]) {
            wforce = mWheelBrakeForce[i];
            wextra = mWheelForceAccum[i];
        }
        mBodyForceAccum += wextra + wforce;
        if (!mWheelAirborne[i]) {
            const Vector3& cn = mWheels[i].mContactNormal;
            const Vector3& df = mWheelDriveForce[i];
            // mWheelDriveForceOnGround = cross(cross(cn, mWheelDriveForce), cn)
            mWheelDriveForceOnGround[i] = cn.Cross(df).Cross(cn);
            mBodyForceAccum += mWheelDriveForceOnGround[i];
        }
    }

    // --- Ф8: сумма сил -> опорное ускорение mApparentGravity; гравитационная компонента ---
    mApparentGravity = mGravityForce - (mTractionForceAccum + mBodyForceAccum) / m_fMass;
    Vector3 gravComp = mGravityForce;
    if (!anyAtLimit) {
        // Компонента вдоль mZ целиком плюс половина касательной
        const Vector3& g = mGravityForce;
        gravComp         = mZ * g.Dot(mZ) + mZ.Cross(g).Cross(mZ) * 0.5f;
    }

    // --- Ф9: интеграл линейной скорости ---
    const float bodyMass = (float)((double)mCabState.mTrailerMass + m_fMass);
    mVelocity += (gravComp + mBodyForceAccum / bodyMass + particleVelSum / m_fMass) * dt;
    Check_V_len(&mVelocity, "_Car_V::run1 #2", 150.0f);

    // --- Ф10: mSpeed + слип + тормоз-проекция ---
    if (!anyAtLimit || !b4[1] || !b4[3]) {
        // mVelocity = cross(cross(mMovingZVector, mVelocity), mMovingZVector)
        mVelocity        = mZ.Cross(mVelocity).Cross(mZ);
        const Vector3& v = mVelocity;
        double len       = mVelocity.Length();
        mSpeed           = (float)len;
        float peak       = 0.0f;
        if (b4[2] || b8[0]) {
            for (int i = 0; i < mWheelsCount; ++i) {
                if (!(peak >= mSuspTravelCopy[i])) { // NaN -> peak = copy
                    peak = mSuspTravelCopy[i];
                }
            }
        } else {
            peak = (float)((double)mSuspSpringRestLen[0] * 0.5);
        }
        if (!(mZ.z >= 0.8) || peak > (float)((double)mSuspSpringRestLen[0] * 4.0)) {
            mSpeed = (float)mVelocity.Length();
        } else {
            // продольная скорость вдоль mForwardVector со знаком по направлению
            double dotR  = v.Dot(mForwardVector);
            double lsign = (dotR > 0.0) ? 1.0 : -1.0;
            mVelocity    = mForwardVector * (float)(len * lsign);
        }
        Check_V_len(&mVelocity, "_Car_V::run1 #3", 150.0f);
        if (mIsBrakeApplied && (!(mPlanarSpeed >= 0.1) || !(mVelocity.DotD(mPrevVelocity) >= 0.0))) {
            ProjectVelocityAndBasis();
            mBodyForceAccum = gZeroVector;
        }
    }

    // --- Ф11: матрица вращения кузова ---
    Matrix rotMat;
    if (b4[1]) {
        // вращение из локальной угловой скорости
        rotMat = Matrix::RotationZ(dt * mAngVelocityLocal.z) * Matrix::RotationX(dt * mAngVelocityLocal.x) * Matrix::RotationY(dt * mAngVelocityLocal.y);
    } else {
        // угловая скорость из боковой силы
        mAngVelocityLocal = mInvMatrix.TransformDir(mLateralForce);
        mRotationVelocity = mMatrix.TransformDir(mAngVelocityLocal * mAngScale);
        float ang         = (float)(((double)sideSign * sideMag) * dt);
        rotMat            = Matrix::RotationZ(ang);
    }
    if (gRun1ExtraTilt) {
        rotMat = rotMat * Matrix::RotationX(0.17453292f); // ~10 градусов
    }

    // --- Ф12: интеграл позы ---
    Matrix trans = Matrix::Translation(dt * mVelocity.x, dt * mVelocity.y, dt * mVelocity.z);
    mMatrix      = (rotMat * mMatrix) * trans;

    // --- Ф13: front/right векторы кузова ---
    mScreenForwardLocal = mMatrix.TransformDir(gWorldFront);
    mForwardVector      = mMovingZVector.Cross(mScreenForwardLocal).Cross(mMovingZVector).Normalized();

    // --- Ф14: коллизия колёс + матрица укладки кузова ---
    ResolveWheelContacts(&mMatrix);
    Matrix tipping;
    CalcTippingPoseMatrix(&tipping);
    mMatrix = tipping;

    // --- Ф15: обратная матрица + локальная угловая скорость ---
    mInvMatrix        = mMatrix.GetInverse();
    mAngVelocityLocal = mInvMatrix.TransformDir(mRotationVelocity) / mAngScale;
    std::memset(mWheelImpulseLog, 0, sizeof(mWheelImpulseLog)); // телеметрия импульсов колёс
    mSuspOvertravelLog = 0;                                     // телеметрия + индекс суб-шага
    mSubStepIndex      = 0;

    // --- Ф16: поза/комната/эффекты ---
    dPosition pose;
    mMatrix.GetPosAndRot(&pose.x, &pose.y, &pose.z, &pose.rX, &pose.rY, &pose.rZ);
    ColPoint cp;
    if (ProbeSegmentForRoom(mRoomHint, &mPrevMatrix.pos, &mMatrix.pos, &cp)) {
        mPoseRoot = cp.mRoomBlock;
    }
    PostIntegrateWheelFlags();
    SnapshotFrameState(&pose);

    // --- Ф17: предикат опрокидывания + финал ---
    if (IsRollingOver()) {
        for (int i = 0; i < mWheelsCount; ++i) {
            mSuspTravel[i] = mSuspTravelMax[i];
        }
        mSaddleOverload = 1;
        // Возврат вызыватель (RunPhysicsStep) игнорирует
        return mWheelsCount;
    }
    for (int i = 0; i < mCabState.mExtForceCount; ++i) {
        mCabState.mExtForces[i] = gZeroVector;
    }
    mCabState.mExtForceCount = 0;
    return Check_V_len(&mVelocity, "_Car_V::run1 #4", 150.0f);
}

// ============================================================================
//  Диспетчер физики Car_V - финализатор суб-шага + диспетчер солвера
// ============================================================================

// 0x4F68F0 - финализатор физического суб-шага: своя реортонормировка позы и
// аккумулятор дистанции материала. Аккумулятор берёт double-длину, BlendCurveDown -
// float-длину кадра.
void CarVBase::FinalizeStep() {
    // Реортонормировка mMatrix через разложение в позицию+углы Эйлера и пересборку
    // (pose далее переиспользуется для SnapshotFrameState).
    dPosition pose;
    mMatrix.GetPosAndRot(&pose.x, &pose.y, &pose.z, &pose.rX, &pose.rY, &pose.rZ);
    mMatrix = Matrix::FromPosAndRot(pose.x, pose.y, pose.z, pose.rX, pose.rY, pose.rZ);

    // Комната сегмента вдоль пройденного отрезка (mPrevMatrix.pos -> mMatrix.pos);
    // найденная комната cp.mRoomBlock -> mPoseRoot.
    ColPoint cp;
    if (ProbeSegmentForRoom(mRoomHint, &mPrevMatrix.pos, &mMatrix.pos, &cp)) {
        mPoseRoot = cp.mRoomBlock;
    }

    // Накопление горизонтальной (перп. mMovingZVector) дистанции кадра через двойной
    // крест cross(cross(mMovingZ, delta), mMovingZ) и её длину; затухание кривой отклика
    // материала на пройденную за кадр дистанцию.
    if (!mAirborneFlags[0]) {
        const Vector3& mZ   = mMovingZVector;
        const Vector3 delta = mMatrix.pos - mPrevMatrix.pos;
        double len          = mZ.Cross(delta).Cross(mZ).Length();
        mMaterialTravelAccum += len;                // накопитель по неокруглённой длине
        BlendCurveDown(mMaterialCurve, (float)len); // затухание на float-длину кадра
    }

    PostIntegrateWheelFlags();
    SnapshotFrameState(&pose);

    if (IsRollingOver()) {
        // Опрокидывание: сброс хода подвески всех колёс к максимуму + флаг перегруза.
        for (int i = 0; i < mWheelsCount; ++i) {
            mSuspTravel[i] = mSuspTravelMax[i];
        }
        mSaddleOverload = 1;
    } else {
        // Сброс внешних сил и моментов (mExtForces/mExtDampForces,
        // mExtTorques/mExtDampTorques) и их счётчиков.
        for (int i = 0; i < mCabState.mExtForceCount; ++i) {
            mCabState.mExtForces[i]     = gZeroVector;
            mCabState.mExtDampForces[i] = gZeroVector;
        }
        for (int i = 0; i < mCabState.mExtTorqueCount; ++i) {
            mCabState.mExtTorques[i]     = gZeroVector;
            mCabState.mExtDampTorques[i] = gZeroVector;
        }
        mCabState.mExtForceCount  = 0;
        mCabState.mExtTorqueCount = 0;
    }
}

// 0x4FC940 - диспетчер итерации импульсного солвера по mVehinState.
int CarVBase::SolverIterationDispatch() {
    if (mVehinState == kVehinStateSolverAlt) {
        return SolverIterationStep(0);
    }
    if (mVehinState == kVehinStateSolver) {
        return SolverIterationStep(1);
    }
    return 0;
}

// 0x4F7410 - продюсер mSolverState (predictor итеративного суб-шагового солвера).
void CarVBase::SetupSolverState(int multiSubstep) {
    CarVSolverState& s = mSolverState;

    // Опорные позы от снимка предыдущего кадра: translator к колесу[0], инверсии, рабочая поза.
    s.mPoseWheel0         = Matrix::Translation(mPrevWheelWorldPos[0].x,
        mPrevWheelWorldPos[0].y,
        mPrevWheelWorldPos[0].z);
    s.mInvPoseWheel0      = s.mPoseWheel0.GetInverse();
    s.mWorkingPose        = mPrevMatrix * s.mInvPoseWheel0;
    s.mWorkingPoseScratch = s.mWorkingPose; // повторное умножение даёт тот же результат
    s.mWorkingInvPose     = s.mWorkingPose.GetInverse();

    // Скорости из снимка прошлого кадра.
    s.mLinVelocity = mPrevVelocity;
    s.mRotVelocity = mPrevRotationVelocity;

    // Угл.скорость: mWorkingInvPose * mPrevRotationVelocity -> /mAngScale.
    s.mWorldAngVel = s.mWorkingInvPose.TransformDir(mPrevRotationVelocity);
    s.mLocalAngVel = s.mWorldAngVel / mAngScale;

    // Зануления / снимки силовых аккумуляторов.
    s.mSuspForceAccum     = gZeroVector;
    s.mFrictionForceAccum = gZeroVector;
    s.mBodyForceSnapshot  = mBodyForceAccum;
    s.mTorqueSnapshot     = mBodyTorqueAccum;

    // mSuspTravel[i] = снимок хода подвески прошлого кадра.
    for (int i = 0; i < mWheelsCount; ++i) {
        s.mSuspTravel[i] = mPrevSuspTravel[i];
    }

    // Позиции колёс относительно колеса[0] (через mInvPoseWheel0, TransformPoint).
    // B - от текущих mWheelWorldPos, A - от снимка mPrevWheelWorldPos.
    for (int i = 0; i < mWheelsCount; ++i) {
        s.mWheelWorldPosB[i] = s.mInvPoseWheel0.TransformPoint(mWheelWorldPos[i]);
        s.mWheelWorldPosA[i] = s.mInvPoseWheel0.TransformPoint(mPrevWheelWorldPos[i]);
    }

    // Тайминг суб-шагов. N = floor(dt*33.333)+1, либо floor(dt*100)+1 при
    // (сцепка && mass<2500) || surfaceMode. dt суб-шага = dt/N.
    double dt       = GetClampedFrameDt();
    s.mFrameDt      = (float)dt;
    s.mSubstepCount = (int)(floor(dt * 33.33333333333334) + 1.0);
    if ((mCabState.mIsPlayerDriven != 0 && !(m_fMass >= 2500.0f)) || mCabState.mSurfaceMode != 0) {
        s.mSubstepCount = (int)(floor((double)s.mFrameDt * 100.0) + 1.0);
    }
    double n         = (double)s.mSubstepCount;
    s.mSubstepCountF = (float)n;
    double dtSub     = (double)s.mFrameDt / n;
    s.mSubstepDtAng  = (float)dtSub;
    s.mSubstepDtLin  = (float)dtSub;
    if (multiSubstep == 0) {
        // Из ctor: один суб-шаг (полный dt), кроме rigid-случаев упора колёс, где dt угловой = полный.
        float fullDt    = s.mFrameDt;
        int wc          = mWheelsCount;
        s.mSubstepCount = 1;
        s.mSubstepDtLin = fullDt;
        if (wc == 4 && ((mWheelAirborne[0] && mWheelAirborne[2]) || (mWheelAirborne[1] && mWheelAirborne[3]))) {
            s.mSubstepDtAng = fullDt;
        }
        if (wc == 2 && (mWheelAirborne[0] || mWheelAirborne[1])) {
            s.mSubstepDtAng = fullDt;
        }
    }

    // На малой планарной скорости с активным двигателем - пере-оценка mPlanarSpeed из
    // двойного креста (mMovingZ x mLinVel) x mMovingZ. mIntegratedTime зануляется всегда.
    s.mIntegratedTime = 0.0f;
    if (!(mPlanarSpeed >= 0.1) && mIsBrakeApplied != 0) { // NaN уводит в переоценку
        const Vector3& mz = mMovingZVector;
        mPlanarSpeed      = (float)mz.Cross(s.mLinVelocity).Cross(mz).Length();
        s.mPrevVelMag     = (float)s.mLinVelocity.Length();
    }

    // mMovingZ в локальных осях интегр.позы (mWorkingInvPose, только поворот).
    s.mMovingZLocal = s.mWorkingInvPose.TransformDir(mMovingZVector);

    s.mSaddleWeightForce = saddleMassCoeff;

    // Аэродинамика.
    s.mIncrRotMatrix = Matrix();

    // Есть ли колесо не на упоре (свободное) - гейт лобового сопротивления.
    int anyFree = 0;
    for (int i = 0; i < mWheelsCount; ++i) {
        if (anyFree || !mWheelAirborne[i]) {
            anyFree = 1;
        }
    }
    double press       = anyFree ? (double)mAirPressCoeff * mPlanarSpeed * 0.033 : 0.0;
    float pressClamped = (float)press;
    if (press > 1.0) {
        pressClamped = 1.0f;
    }

    // Относительная скорость воздуха = ветер - скорость машины; её направление и выравнивание с mForwardVector.
    Vector3 relVel = mCabState.mWindVelocity - mVelocity;
    double relLen  = relVel.Length();
    float relLenF  = (float)relLen;
    Vector3 relDir = relVel;
    if (relLen != 0.0) {
        relDir = relDir / relLenF;
    }
    float align = (float)fabs(mForwardVector.DotD(relDir));

    // Сила аэро-прижима вдоль -gWorldUp в осях рабочей позы: pressDir * (pressClamped*mass*10).
    Vector3 pressDir         = s.mWorkingPose.TransformDir(-gWorldUp);
    double pressMag          = (double)pressClamped * m_fMass * 10.0;
    const Vector3 pressForce = pressDir * (float)pressMag;

    // Квадратичный drag: relVel*|relVel|, блендинг бок/лоб сопротивления по выравниванию align.
    double resist           = (1.0 - (double)align) * mAirSideResistCoeff + (double)align * mAirResistCoeff;
    const Vector3 dragForce = relVel * relLenF * (float)resist;

    // Итог: mAeroForce = drag + press; mAeroMoment = mAeroCenterOffset x dragLocal (drag в осях mWorkingInvPose).
    s.mAeroForce      = dragForce + pressForce;
    Vector3 dragLocal = s.mWorkingInvPose.TransformDir(dragForce);
    s.mAeroMoment     = mAeroCenterOffset.Cross(dragLocal);
    s.mIterCounter    = 1;
}

// 0x4FB500 - коммит позы суб-шага: интегрирует инкрементальное вращение и
// трансляцию в рабочую позу, пересчитывает локальные оси (при skipOrientDamper == 0 -
// реортонормировка/демпфер ориентации) и коммитит результат в
// mMatrix/mVelocity/mAngVelocityLocal/mRotationVelocity + по колёсам.
int CarVBase::form_position1(int skipOrientDamper) {
    CarVSolverState& s = mSolverState;

    // --- Фаза 1: интеграция суб-шага (пока индекс суб-шага < число суб-шагов) ---
    if (mSubStepIndex < s.mSubstepCount) {
        // Midpoint угл.скорость -> инкрементальное вращение (ось = midAngVel, угол = |midAngVel*dt|).
        Vector3 midAngVel   = s.mLocalAngVel - s.mAngVelDelta * 0.5f;
        Vector3 rotVec      = midAngVel * s.mSubstepDtLin;
        float angle         = (float)rotVec.Length();
        s.mIncrRotMatrix    = Matrix::RotationAboutAxis(gZeroVector.x, gZeroVector.y, gZeroVector.z, midAngVel, angle);
        const Vector3 trans = s.mLinVelocity * s.mSubstepDtLin;
        Matrix transM       = Matrix::Translation(trans.x, trans.y, trans.z);
        s.mWorkingPose      = s.mIncrRotMatrix * s.mWorkingPoseScratch * transM;
        s.mWorkingInvPose   = s.mWorkingPose.GetInverse();
        // Пересчёт локальных осей от новой позы.
        s.mMovingZLocal = s.mWorkingInvPose.TransformDir(mMovingZVector);
        s.mWorldAngVel  = s.mWorkingInvPose.TransformDir(s.mRotVelocity);
        s.mLocalAngVel  = s.mWorldAngVel / mAngScale;
    }

    // --- Фаза 2: реортонормировка/демпфер ориентации (единственный вызыватель
    // RunPhysicsStep передаёт skipOrientDamper = 1, ветка не исполняется) ---
    if (skipOrientDamper == 0) {
        int freeCount = 0; // число колёс не на упоре (mWheelAirborne==0)
        for (int i = 0; i < mWheelsCount; ++i) {
            if (!mWheelAirborne[i]) {
                ++freeCount;
            }
        }
        if (freeCount > 1) {
            double normalSpeed = s.mLinVelocity.DotD(mMovingZVector);
            if (fabs(normalSpeed) > 0.1) {
                int sign       = (normalSpeed > 0.0) ? 1 : -1; // знак из целого, без NaN
                float signF    = (float)sign;
                Vector3 c1     = mMovingZVector.Cross(s.mLinVelocity);
                Vector3 c2     = c1.Cross(mMovingZVector);
                s.mLinVelocity = mMovingZVector * (0.1f * signF) + c2;
            }
            Vector3 fwd     = s.mWorkingPose.TransformDir(gWorldFront);
            Vector3 cr1     = mMovingZVector.Cross(fwd);
            Vector3 cr2     = cr1.Cross(mMovingZVector);
            Vector3 upLocal = s.mWorkingPose.TransformDir(gWorldUp);
            if (upLocal.z > 0.6) { // демпфер только при ~вертикали
                dPosition pose;
                s.mWorkingPose.GetPosAndRot(&pose.x, &pose.y, &pose.z, &pose.rX, &pose.rY, &pose.rZ);
                pose.rX         = WrapAnglePi(static_cast<float>(pose.rX));
                double yaw      = atan2(-cr2.x, cr2.y);
                int sign2       = (cr2.DotD(gWorldUp) > 0.0) ? -1 : 1;
                double damp     = pow(0.5, (double)s.mFrameDt * 10.0);
                double oneMinus = 1.0 - damp;
                pose.rX         = oneMinus * yaw + damp * pose.rX;
                pose.rY         = acos(mMovingZVector.z) * (double)sign2 * oneMinus + damp * pose.rY; // acos без клампа
                pose.rZ         = damp * pose.rZ;
                s.mWorkingPose  = Matrix::FromPosAndRot(pose.x, pose.y, pose.z, pose.rX, pose.rY, pose.rZ);
            }
        }
    }

    // --- Фаза 3: коммит результата суб-шага в поля Car_V (всегда) ---
    mVelocity  = s.mLinVelocity;
    mMatrix    = s.mWorkingPose * s.mPoseWheel0;
    mInvMatrix = mMatrix.GetInverse();
    // Локальное угл.ускорение = (пред.mAngVelocityLocal - mLocalAngVel) / dt.
    mLocalAngAccel    = (mAngVelocityLocal - s.mLocalAngVel) / (float)GetClampedFrameDt();
    mAngVelocityLocal = s.mLocalAngVel;
    mRotationVelocity = s.mRotVelocity;
    for (int i = 0; i < mWheelsCount; ++i) {
        mSuspTravel[i]    = s.mSuspTravel[i];
        mWheelWorldPos[i] = s.mPoseWheel0.TransformPoint(s.mWheelContactPoint[i]);
        float sf          = (float)fabs(s.mSuspSpringForce[i]);
        mWheelLoad[i]     = mWheelAirborne[i] ? 0.0f : sf;
        mWheelWeights[i]  = (float)((double)sf / ((double)mApparentGravityNormal * m_fMass));
    }
    return mWheelsCount; // возврат вызыватель игнорирует
}

// ============================================================================
//  Leaf-хелперы суб-шагового интегратора IntegrateStep (и SolverIterationStep)
// ============================================================================

// 0x4F01F0 - геометрия руления Аккермана.
void CarVBase::UpdateSteerGeometry() {
    double slip        = std::atan2(std::tan((double)mSteerAngle) * ((double)mRearAxleDist / (double)mWheelbase), 1.0);
    mBodySlipAngle     = (float)slip;
    mSinSteer          = (float)std::sin((double)mSteerAngle);
    mSinBodySlip       = (float)std::sin(slip);
    mSinSteerMinusSlip = (float)std::sin((double)mSteerAngle - slip);
}

// 0x4F0240 - отклик руления (моменты увода + направления боковой/угл. силы).
void CarVBase::UpdateSteerResponse() {
    float slipAngle = mBodySlipAngle;
    float cosSlip   = (float)std::cos((double)slipAngle);
    double t0       = std::cos((double)mSteerAngle) * mWheelContactVelocity[0].DotD(mWheelHeading[0]);
    float d2        = mWheelContactVelocity[2].Dot(mWheelHeading[2]);
    double frontSpeed, rearSpeedD;
    if (!(cosSlip > 0.001)) { // иначе предел *1000
        frontSpeed = t0 * 1000.0;
        rearSpeedD = (double)d2 * 1000.0;
    } else {
        double inv = 1.0 / cosSlip;
        float invf = (float)inv;
        frontSpeed = t0 * inv;
        rearSpeedD = (double)invf * d2; // делитель уже округлён во float
    }
    float rearSpeed = (float)rearSpeedD;
    // min-abs отношение: rearSpeedD берётся при |rearSpeed| <= |frontSpeed| и при NaN
    float minSpeed    = (float)(!(std::fabs((double)rearSpeed) > std::fabs(frontSpeed)) ? rearSpeedD : frontSpeed);
    mCgSpeedFromFront = (float)frontSpeed;
    mCgSpeedFromRear  = rearSpeed;
    // mSteerLateralDir = RotationZ(slip)*mForwardVector * minSpeed.
    mSteerLateralDir = Matrix::RotationZ(slipAngle).TransformDir(mForwardVector) * minSpeed;
    // mSteerAngularDir = mInvMatrix * (sin(steer)*(minSpeed/mWheelbase)*mMovingZVector).
    double s8        = std::sin((double)mSteerAngle) * ((double)minSpeed / (double)mWheelbase);
    mSteerAngularDir = mInvMatrix.TransformDir(mMovingZVector * (float)s8);
}

// 0x4F04A0 - средний угол увода передней пары.
double CarVBase::FrontAvgSlip() {
    return ((double)mWheelSlipAngle[1] + mWheelSlipAngle[0]) * 0.5;
}

double CarVBase::RearAvgSlip() {
    return ((double)mWheelSlipAngle[3] + mWheelSlipAngle[2]) * 0.5;
}

// 0x4F3980 - сумма сил/моментов подвески по колёсам (два аккумулятора).
void CarVBase::SumSuspensionForces(Vector3* forceOut, Vector3* torqueOut) {
    *forceOut  = gZeroVector;
    *torqueOut = gZeroVector;
    if (mCabState.mIsRealisticHandling) {
        for (int i = 0; i < mWheelsCount; ++i) {
            Vector3 f0 {}, f1 {}, f2 {};
            if (mWheelAirborne[i] == 0) {
                f0 = mWheelForceAccum[i];
                f1 = mWheelSideForce[i];
                f2 = mWheelBrakeForce[i];
            }
            *forceOut += (f0 + f2) + f1;
            Vector3 t2         = mInvMatrix.TransformDir(f2);
            Vector3 t1         = mInvMatrix.TransformDir(f1);
            Vector3 t0         = mInvMatrix.TransformDir(f0);
            const Vector3& arm = mWheelLocalPos[i];
            // Третий кросс - arm x t0
            Vector3 tq = (arm.Cross(t2) + arm.Cross(t1)) + arm.Cross(t0);
            *torqueOut = *torqueOut + tq;
        }
    } else {
        for (int i = 0; i < mWheelsCount; ++i) {
            Vector3 f0 {}, f1 {}, f2 {};
            if (mWheelAirborne[i] == 0) {
                f0 = mWheelBrakeForce[i];
                f1 = mWheelSideForce[i];
                f2 = mWheelForceAccum[i];
            }
            *forceOut = *forceOut + ((f0 + f2) + f1);
            // момент += cross(mWheelLocalPos[i], mInvMatrix*f0)
            *torqueOut = *torqueOut + mWheelLocalPos[i].Cross(mInvMatrix.TransformDir(f0));
        }
        Vector3 secondAcc = gZeroVector;
        for (int i = 0; i < mWheelsCount; ++i) {
            Vector3 f {};
            if (mWheelAirborne[i] == 0) {
                f = mWheelSideForce[i];
            }
            f         = mInvMatrix.TransformDir(f);
            secondAcc = secondAcc + mWheelLocalPos[i].Cross(f);
        }
        float grip2 = gTireLateralGripScale * gTireLateralGripScale;
        *torqueOut  = *torqueOut + secondAcc / grip2;
    }
}

// 0x501830 - запись распада материала: параметр записи деградирует до доли frac от исходного.
void CarVBase::RecordMaterialDecay(uint32 idx, float frac) {
    if (mCabState.mMaterialRecEnable && (int)idx >= 0 && (int)idx < 27 && frac >= 0.0f && frac <= 1.0f) {
        MaterialDecayRec& rec = mMaterialDecayTable[idx];
        rec.mValue            = (int)((double)rec.mSource * frac);
        rec.mFraction         = frac;
    }
}

// 0x501540
void CarVBase::GetStateSnapshot(CarVWearState* out) const {
    for (int32 i = 0; i < 27; ++i) {
        out->mDecayFractions[i] = mMaterialDecayTable[i].mFraction;
    }
    out->mMaterialTravel    = static_cast<float>(mMaterialTravelAccum);
    out->mRotMomentumCurve  = static_cast<float>(mRotMomentumCurve.GetFraction());
    out->mFuelCurve         = static_cast<float>(mFuelCurve.GetFraction());
    out->mMaterialCurve     = static_cast<float>(mMaterialCurve.GetFraction());
    out->mBrakeDamageCurve  = static_cast<float>(mBrakeDamageCurve.GetFraction());
    out->mWheelSpinCurve    = static_cast<float>(mWheelSpinCurve.GetFraction());
    out->mTorqueScaleCurve  = static_cast<float>(mTorqueScaleCurve.GetFraction());
    out->mDragThrottleCurve = static_cast<float>(mDragThrottleCurve.GetFraction());
}

// 0x5016C0
void CarVBase::SetStateSnapshot(const CarVWearState* state) {
    for (int32 i = 0; i < 27; ++i) {
        RecordMaterialDecay(i, state->mDecayFractions[i]);
    }
    mMaterialTravelAccum = state->mMaterialTravel;
    mRotMomentumCurve.SetFractionClamped(state->mRotMomentumCurve);
    mFuelCurve.SetFractionClamped(state->mFuelCurve);
    mMaterialCurve.SetFractionClamped(state->mMaterialCurve);
    mBrakeDamageCurve.SetFractionClamped(state->mBrakeDamageCurve);
    mWheelSpinCurve.SetFractionClamped(state->mWheelSpinCurve);
    mTorqueScaleCurve.SetFractionClamped(state->mTorqueScaleCurve);
    mDragThrottleCurve.SetFractionClamped(state->mDragThrottleCurve);
}

// 0x5017C0
void CarVBase::ResetStateSnapshot(CarVWearState* out) {
    for (float& fraction : out->mDecayFractions) {
        fraction = 0.0f;
    }
    out->mMaterialTravel    = 0.0f;
    out->mRotMomentumCurve  = 1.0f;
    out->mFuelCurve         = 1.0f;
    out->mMaterialCurve     = 1.0f;
    out->mBrakeDamageCurve  = 1.0f;
    out->mWheelSpinCurve    = 1.0f;
    out->mTorqueScaleCurve  = 1.0f;
    out->mDragThrottleCurve = 1.0f;
}

// 0x501900. Сравнения idx/значений знаковые. Единственная точка округления - стор
// mFraction во float.
void CarVBase::StepDamageLevel(int idx) {
    if (!mCabState.mMaterialRecEnable) {
        return;
    }
    if (idx < 0 || idx >= 27) {
        return;
    }
    MaterialDecayRec& rec = mMaterialDecayTable[idx];
    int cur               = rec.mValue;
    if (cur >= 0) {
        int v = cur + 1;
        if (v > rec.mSource) {
            v = rec.mSource;
        }
        rec.mValue    = v;
        rec.mFraction = (float)((double)v / (double)rec.mSource); // mSource == 0 не проверяется
        return;
    }
    int v = cur - 1;
    if (v < rec.mLowerBound) {
        v = rec.mLowerBound;
    }
    rec.mValue = v;
    int lo     = rec.mLowerBound;
    if (lo == 0) {
        rec.mFraction = 0.0f;
        return;
    }
    // Нормировка на нижнюю границу, а не на mSource
    rec.mFraction = (float)((double)v / (double)lo);
}

// ===========================================================================
//  Расходчики бюджета ремонта/повреждения. RepairDecayRecord и такой же расходчик
//  над VehicleWearRecord (MovingBox::mWearRecords) написаны над разными типами
//  записи; расхождения между ними помечены поимённо - выравнивать их нельзя.
//
//  *budget - остаток "ресурса". Положительный бюджет чинит (гонит mFraction к
//  нулю), отрицательный ломает (гонит к +-1). Возврат 1 = бюджет израсходован
//  полностью, 0 = запись закрыта, бюджет ещё остался.
//
//  NaN: проверки "== 0" пропускают несравнимое; "*budget > 0" уводит NaN в ветку
//  повреждения; нижний кламп после вычитания ловит NaN, верхний - нет.
//  Произведение weight * mFraction используется в двух копиях: ремонтная ветка
//  сравнивает с нулём округлённую до float, ломающая - полную. Обновлённый
//  mFraction клампится по неокруглённому значению.
// ===========================================================================

// 0x501C20 - запись распада параметра машины.
int32 CarVBase::RepairDecayRecord(int32 index, float* budget, float weight) {
    if (!(*budget < 0.0f) && !(*budget > 0.0f)) {
        return 0;
    }
    if (index < 0 || index >= 27) {
        return 0;
    }
    MaterialDecayRec& rec = mMaterialDecayTable[index];

    if (!(weight < 0.0f) && !(weight > 0.0f)) {
        rec.mFraction = 0.0f;
        rec.mValue    = 0;
        return 1;
    }

    const double product = (double)weight * (double)rec.mFraction;
    const float cost     = (float)product;

    if (*budget > 0.0f) {
        const double absProduct = std::fabs(product);
        if (absProduct > *budget) {
            if (cost > 0.0f) { // округлённая копия
                const double v = (double)rec.mFraction - (double)*budget / (double)weight;
                rec.mFraction  = (float)v;
                if (!(v >= 0.0)) { // NaN тоже сюда
                    rec.mFraction = 0.0f;
                }
            } else {
                const double v = (double)*budget / (double)weight + (double)rec.mFraction;
                rec.mFraction  = (float)v;
                if (v > 0.0) {
                    rec.mFraction = 0.0f;
                }
            }
            rec.mValue = (int32)((double)rec.mSource * (double)rec.mFraction);
            *budget    = 0.0f;
        } else {
            *budget       = (float)((double)*budget - absProduct);
            rec.mFraction = 0.0f;
            rec.mValue    = 0;
            return 0;
        }
        // Ремонтная ветка клампа 3..10 не делает: она уходит в *budget = 0;
        // return 1, минуя проверку индекса.
    } else {
        // Ветка повреждения: остаток ёмкости записи в единицах бюджета.
        const double capacity = (1.0 - std::fabs((double)rec.mFraction)) * (double)weight;
        if (std::fabs((double)*budget) < capacity) {
            // Здесь строгое product < 0, у расходчика над VehicleWearRecord -
            // product <= 0: на product == 0 тела уходят в разные ветки.
            if (!(product < 0.0)) { // полная точность
                const double v = (double)rec.mFraction - (double)*budget / (double)weight;
                rec.mFraction  = (float)v;
                if (v > 1.0) {
                    rec.mFraction = 1.0f;
                }
            } else {
                const double v = (double)*budget / (double)weight + (double)rec.mFraction;
                rec.mFraction  = (float)v;
                if (v < -1.0) {
                    rec.mFraction = -1.0f;
                }
            }
            rec.mValue = (int32)((double)rec.mSource * (double)rec.mFraction);

            // Кламп mValue снизу для записей 3..10 (колёсная группа).
            if (index >= 3 && index < 11) {
                const int32 floorValue = rec.mSource - 2;
                if (rec.mValue >= floorValue) {
                    rec.mValue    = floorValue;
                    rec.mFraction = (float)((double)floorValue / (double)rec.mSource);
                    return 1;
                }
            }
            *budget = 0.0f;
            return 1;
        }

        *budget       = (float)((double)*budget + std::fabs(capacity));
        rec.mValue    = rec.mSource;
        rec.mFraction = (product > 0.0) ? 1.0f : -1.0f;

        // Кламп 3..10 стоит и здесь, но сравнение mValue == mSource - 2 идёт уже
        // после mValue = mSource и истинным быть не может - ветка мертва.
        if (index >= 3 && index < 11) {
            const int32 floorValue = rec.mSource - 2;
            if (rec.mValue == floorValue) {
                rec.mValue    = floorValue;
                rec.mFraction = (float)((double)floorValue / (double)rec.mSource);
            }
        }
        return 0;
    }

    return 1;
}

// ===========================================================================
//  0x501EC0 - откатить запись ровно на одну дискретную ступень mValue:
//    * шаг = mFraction - mValue/mSource, а при полном значении (mValue == mSource)
//      берётся mSource-1 - иначе шаг вышел бы нулевым;
//    * цена шага - |шаг| * weight; при нехватке бюджета запись двигается ровно на
//      то, что бюджет позволяет (*budget / weight), бюджет обнуляется, возврат 0;
//    * при достатке бюджета цена вычитается, возврат 1 = ступень пройдена.
//  Возврат инверсен RepairDecayRecord: единственный вызыватель на этом строит своё "И".
//  Индекс не проверяется, mSource == 0 даёт деление на ноль.
//  NaN: проверки "== 0" пропускают несравнимое; "mFraction < 0" ловит NaN; при
//  "цена > бюджета" несравнимое уходит в ветку "хватило"; NaN-шаг идёт в ветку
//  "шаг <= 0"; нижний кламп ловит NaN, верхний - нет.
//  Сравнение новой доли с нулём идёт по неокруглённому значению, а mValue
//  считается по округлённому полю.
// ===========================================================================
int32 CarVBase::RepairDecayStep(int32 index, float* budget, float weight) {
    if (!(*budget < 0.0f) && !(*budget > 0.0f)) {
        return 0;
    }

    MaterialDecayRec& rec = mMaterialDecayTable[index];

    if (!(weight < 0.0f) && !(weight > 0.0f)) {
        rec.mFraction = 0.0f;
        rec.mValue    = 0;
        return 1;
    }

    if (!(rec.mFraction >= 0.0f)) { // NaN тоже сюда
        return 0;
    }

    // Снимок до правок: при полном значении ступень берётся на единицу ниже.
    int32 stepValue = rec.mValue;
    if (rec.mValue == rec.mSource) {
        --stepValue;
    }

    // Целочисленные операнды
    const double step = (double)rec.mFraction - (double)stepValue / (double)rec.mSource;
    const double cost = std::fabs(step) * (double)weight;

    if (cost > *budget) {
        // Бюджета не хватает: двигаем долю на то, что он покрывает.
        const double reach = (double)*budget / (double)weight;
        if (step > 0.0) { // полная точность шага
            const double v = (double)rec.mFraction - reach;
            rec.mFraction  = (float)v;
            if (!(v >= 0.0)) { // NaN тоже сюда
                rec.mFraction = 0.0f;
            }
        } else {
            const double v = reach + (double)rec.mFraction;
            rec.mFraction  = (float)v;
            if (v > 0.0) {
                rec.mFraction = 0.0f;
            }
        }
        rec.mValue = (int32)((double)rec.mSource * (double)rec.mFraction);
        *budget    = 0.0f;
        return 0;
    }

    // Бюджета хватило: списываем цену и проходим ступень целиком.
    *budget = (float)((double)*budget - cost);

    const double v = (double)rec.mFraction - step;
    rec.mFraction  = (float)v;
    if (!(v >= 0.0)) { // NaN тоже сюда
        rec.mFraction = 0.0f;
    }
    rec.mValue = (int32)((double)rec.mSource * (double)rec.mFraction);
    return 1;
}

// 0x5018A0
void CarVBase::SetDamageLevel(int idx, int val) {
    if (!mCabState.mMaterialRecEnable) {
        return;
    }
    if (idx < 0 || idx >= 27) {
        return;
    }
    MaterialDecayRec& rec = mMaterialDecayTable[idx];
    if (rec.mSource < val) {
        return;
    }
    if (rec.mLowerBound > val) {
        return;
    }
    rec.mValue    = val;
    rec.mFraction = (float)((double)val / (double)rec.mSource); // mSource == 0 не проверяется
}

// 0x500F80 - накопление повреждения от удара по одному колесу: запись [3+wheel] -
// само колесо, [11+wheel] - привод (двусторонняя, знак шага берётся из текущего
// mValue), [19+wheel] - ресурс привода. Все три доли считаются в double и
// роняются во float один раз: сравнение с границей идёт по неокруглённому
// значению, обратный пересчёт mValue - по округлённому. Клампы асимметричны: у
// колеса и ресурса только верхняя граница, у привода - верхняя и нижняя, причём
// NaN верхний кламп пропускает, а нижний ловит.
static void AccumWheelDamage(MaterialDecayRec* table, int32 wheel, float amount) {
    MaterialDecayRec& tyre = table[3 + wheel];
    double w               = (double)amount * tyre.mRate + tyre.mFraction;
    tyre.mFraction         = (float)w;
    if (w > 1.0) { // NaN сюда не попадает
        tyre.mFraction = 1.0f;
    }
    tyre.mValue = (int)((double)tyre.mSource * tyre.mFraction);

    // Знак шага привода: при нулевом mValue берётся -1.0
    MaterialDecayRec& drive = table[11 + wheel];
    double sign             = drive.mValue ? (double)(drive.mValue > 0 ? 1 : -1) : -1.0f;
    double d                = sign * drive.mRate * amount + drive.mFraction;
    drive.mFraction         = (float)d;
    if (d > 1.0) {
        drive.mFraction = 1.0f;
    } else if (!(d >= -1.0f)) { // NaN уходит сюда, в -1
        drive.mFraction = -1.0f;
    }
    drive.mValue = (int)((double)drive.mSource * drive.mFraction);

    MaterialDecayRec& wear = table[19 + wheel];
    double e               = (double)amount * wear.mRate + wear.mFraction;
    wear.mFraction         = (float)e;
    if (e > 1.0) {
        wear.mFraction = 1.0f;
    }
    wear.mValue = (int)((double)wear.mSource * wear.mFraction);
}

// 0x5010A0
void CarVBase::ApplyCollisionDamage(const Vector3* hitLocal, const Vector3* dir, float impulse) {
    if (!mCabState.mMaterialRecEnable) {
        return;
    }
    if (!(impulse >= 2.0f)) { // NaN тоже выходит
        return;
    }
    if (!(std::fabs((double)hitLocal->y) >= hitLocal->z) && !(std::fabs((double)hitLocal->x) >= hitLocal->z)) {
        return;
    }

    float amount = (float)((double)impulse - 1.0f);
    float absX   = (float)std::fabs((double)hitLocal->x);

    // gWorldUp в осях кузова.
    const Vector3 axis = mMatrix.TransformDir(gWorldUp);

    Vector3 n   = dir->Normalized();
    double dot  = n.DotD(axis);
    float align = (float)dot; // сравнение идёт по неокруглённому
    if (!(dot >= 0.0f)) {     // NaN санируется в ноль
        align = 0.0f;
    }

    for (int32 i = 0; i < gTechData[mTechId].mNumWheels; ++i) {
        double d2 = (mWheelBasePos[i] - *hitLocal).LengthSq();
        float d2f = (float)d2; // сравнение ниже - по неокруглённому d2
        if (!(d2 >= 5.0)) {
            AccumWheelDamage(mMaterialDecayTable, i, (float)((double)amount * 0.5 / ((double)d2f + 0.5) * align));
            // Сильный удар снизу рядом с колесом у машины со сцепкой сбивает
            // дискретный индекс руля (запись 2) с вероятностью, растущей от
            // силы удара.
            if (mCabState.mIsPlayerDriven && !(d2f >= 4.0f) && !(hitLocal->z >= 0.0f) && amount > 5.0f) { // NaN санируется
                int r = KingRand();
                if ((32000.0f - (double)amount * 10000.0f) < (double)r) {
                    if (mMaterialDecayTable[kDecaySteering].mValue) {
                        StepDamageLevel(kDecaySteering);
                    } else {
                        SetDamageLevel(kDecaySteering, KingRand() <= 16000 ? -1 : 1);
                    }
                }
            }
        }
    }

    if (!(absX >= (double)hitLocal->y * 0.36)) {
        // Боковой удар: запись 0 подтягивается к следующей ступени (num/mSource),
        // а не просто копится, и переход на ступень 2/3 роняет кривую момента.
        float cand = (float)((double)amount * mMaterialDecayTable[kDecayEngine].mRate + mMaterialDecayTable[kDecayEngine].mFraction);
        int oldVal = mMaterialDecayTable[kDecayEngine].mValue;
        int src    = mMaterialDecayTable[kDecayEngine].mSource;
        int num    = src;
        if (oldVal < src) {
            num = oldVal + 1;
        }
        double srcD  = (double)src;
        double ratio = (double)num / srcD; // mSource == 0 не проверяется
        double v     = ((double)cand > ratio) ? ratio * 1.0001 : (double)cand;
        if (v > 1.0) {
            v = 1.0;
        }
        mMaterialDecayTable[kDecayEngine].mFraction = (float)v; // дальше идёт неокруглённое v
        int newVal                                  = (int)(srcD * v);
        if (oldVal != newVal) {
            if (newVal == 2) {
                BlendCurveDown(mRotMomentumCurve, 0.5f);
            } else if (newVal == 3) {
                BlendCurveDown(mRotMomentumCurve, 0.8f);
            }
        }
        double s1                                      = (double)amount * mMaterialDecayTable[kDecayDriveMode].mRate + mMaterialDecayTable[kDecayDriveMode].mFraction;
        mMaterialDecayTable[kDecayEngine].mValue       = newVal;
        mMaterialDecayTable[kDecayDriveMode].mFraction = (float)s1;
        if (s1 > 1.0) {
            mMaterialDecayTable[kDecayDriveMode].mFraction = 1.0f;
        }
    } else {
        // Лобовой удар. Почти лобовой (|x| >= y*1.75) выходит, не пересчитав mValue
        // записи 1: финальный стор ниже достижим только с двух других путей.
        if (absX >= (double)hitLocal->y * 1.75) {
            return;
        }
        double h                                    = (double)amount * 0.5;
        double engineFrac                           = h * mMaterialDecayTable[kDecayEngine].mRate + mMaterialDecayTable[kDecayEngine].mFraction;
        mMaterialDecayTable[kDecayEngine].mFraction = (float)engineFrac;
        if (engineFrac > 1.0) {
            mMaterialDecayTable[kDecayEngine].mFraction = 1.0f;
        }
        mMaterialDecayTable[kDecayEngine].mValue = (int)((double)mMaterialDecayTable[kDecayEngine].mSource * mMaterialDecayTable[kDecayEngine].mFraction);
        // Множитель записи 1 здесь квадратичен по h
        double driveFrac                               = h * (h * (double)mMaterialDecayTable[kDecayDriveMode].mRate) + mMaterialDecayTable[kDecayDriveMode].mFraction;
        mMaterialDecayTable[kDecayDriveMode].mFraction = (float)driveFrac;
        if (driveFrac > 1.0) {
            mMaterialDecayTable[kDecayDriveMode].mFraction = 1.0f;
        }
    }
    mMaterialDecayTable[kDecayDriveMode].mValue = (int)((double)mMaterialDecayTable[kDecayDriveMode].mSource * mMaterialDecayTable[kDecayDriveMode].mFraction);
}

// 0x4EBC70. Записи таблицы адресуются динамическим индексом; индексы совпадают с
// WheelDamageRec/DriveDamageRec (3 + колесо и 19 + колесо).
int CarVBase::TriggerRandomFailure(int kind) {
    switch (kind) {
        case kFailureWheel: {
            int idx = KingRand() % 2 + kDecayWheels; // повреждение колеса 0 или 1
            // Порог у этой ветки на единицу ниже, чем у прочих
            if (mMaterialDecayTable[idx].mValue >= mMaterialDecayTable[idx].mSource - 1) {
                return 2;
            }
            StepDamageLevel(idx);
            return 1;
        }
        case kFailureEngine:
            if (mMaterialDecayTable[kDecayEngine].mValue >= mMaterialDecayTable[kDecayEngine].mSource) {
                return 2;
            }
            StepDamageLevel(kDecayEngine);
            return 1;
        case kFailureDriveMode:
            if (mMaterialDecayTable[kDecayDriveMode].mValue >= mMaterialDecayTable[kDecayDriveMode].mSource) {
                return 2;
            }
            StepDamageLevel(kDecayDriveMode);
            return 1;
        case kFailureDrive: {
            int idx = KingRand() % mWheelsCount + kDecayDrive; // повреждение привода; mWheelsCount == 0 не проверяется
            if (mMaterialDecayTable[idx].mValue >= mMaterialDecayTable[idx].mSource) {
                return 2;
            }
            StepDamageLevel(idx);
            return 1;
        }
        default:
            return 0;
    }
}

// 0x4EF6B0 - сброс движения при near-stop.
void CarVBase::ResetNearStopMotion() {
    mVelocity           = gZeroVector;
    mPrevVelocity       = gZeroVector;
    mSteerLateralDir    = gZeroVector;
    mPlanarVelocity     = gZeroVector;
    mSpeed              = 0.0f;
    mPlanarSpeed        = 0.0f;
    mSaddleTangentForce = gZeroVector;
    mBodyForceAccum     = gZeroVector;
    mDriveForceSum      = gZeroVector;
    mMoveDirection      = mForwardVector;
    // proj читает уже занулённый mPlanarVelocity и всегда равен 0
    double proj      = mPlanarVelocity.DotD(mForwardVector);
    mForwardSpeed    = 0.0f;
    mForwardVelocity = mForwardVector * (float)proj;
    mApparentGravity = mGravityForce;
}

// 0x4EF850 - пересборка базиса при малом вращении (анти-спин). От
// ProjectVelocityAndBasis отличается только головой.
void CarVBase::UpdateAntiSpinBasis() {
    if (mVehinState) {
        mAngVelocityLocal.z = 0.0f;
        mRotationVelocity   = mMatrix.TransformDir(mAngVelocityLocal * mAngScale);
    } else {
        mAngVelocityLocal = gZeroVector;
        mRotationVelocity = gZeroVector;
    }
    mPrevRotationVelocity = mRotationVelocity;
    mLateralForce         = gZeroVector;
    mSteerAngularDir      = gZeroVector;
    mSaddleAngularForce   = gZeroVector;
    mBodyTorqueAccum      = gZeroVector;

    // mScreenForwardLocal = gWorldFront в локале кузова.
    mScreenForwardLocal = mMatrix.TransformDir(gWorldFront);

    const Vector3& mZ = mMovingZVector;
    // mForwardVector = normalize((mZ x mScreenForwardLocal) x mZ)
    mForwardVector = mZ.Cross(mScreenForwardLocal).Cross(mZ);
    mForwardVector.Normalize();

    mSpeed = (float)mVelocity.Length();

    // mPlanarVelocity = mMovingZVector x (mVelocity x mMovingZVector).
    mPlanarVelocity = mZ.Cross(mVelocity.Cross(mZ));

    double len   = mPlanarVelocity.Length();
    mPlanarSpeed = (float)len;
    if (!(len > 0.01)) { // копия при len <= 0.01 или NaN (NaN не должен уйти в деление)
        mMoveDirection = mForwardVector;
    } else {
        mMoveDirection = mPlanarVelocity / (float)len;
    }

    float dc8        = mPlanarVelocity.Dot(mForwardVector);
    mForwardSpeed    = dc8;
    mForwardVelocity = mForwardVector * dc8;
}

// 0x4F41A0 - кламп аэро-сил.
void CarVBase::ClampAeroDragForces(Vector3* dragForce, Vector3* dragTorque, Vector3* linVel, const Vector3& angVel, float dt) {
    // Проекция v на ось ax = (v·ax)*ax.
    auto projectOnto = [](const Vector3& v, const Vector3& ax) -> Vector3 {
        return ax * v.Dot(ax);
    };

    // --- Часть 1: раскладка силы торможения dragForce по осям mPlanarVelocity(linVel) ---
    if (!mAirborneFlags[0]) {
        bool speedGate = !(linVel->LengthSq() > 0.0); // == 0 или unordered
        if (speedGate && (double)m_fMass * m_fMass * 0.1 > mDriveForceSum.DotD(mDriveForceSum)) {
            *dragForce = gZeroVector;
            ResetNearStopMotion();
            *linVel = gZeroVector;
        } else {
            float invMass  = (float)(1.0 / m_fMass);
            double step    = (double)invMass * dt;
            float stepF    = (float)step;
            Vector3 axis   = mSteerLateralDir.Normalized();
            Vector3 sideN  = mMovingZVector.Cross(axis).Normalized();
            Vector3 up3    = sideN.Cross(axis);
            Vector3 velA   = projectOnto(mVelocity, axis);
            Vector3 velB   = projectOnto(mVelocity, sideN);
            Vector3 velC   = projectOnto(mVelocity, up3);
            Vector3 forceA = projectOnto(*dragForce, axis);
            Vector3 forceB = projectOnto(*dragForce, sideN);
            Vector3 forceC = projectOnto(*dragForce, up3);
            Vector3 clampA = velA + forceA * stepF;
            Vector3 clampB = velB + forceB * stepF;
            Vector3 clampC = velC + forceC * stepF;
            if (!(clampA.DotD(velA) >= 0.0)) { // гейт A
                double num = velA.DotD(axis);
                forceA     = forceA * (float)(num / (num - clampA.DotD(axis)));
            }
            if (!(clampB.DotD(velB) >= 0.0)) { // гейт B
                double num = velB.DotD(sideN);
                forceB     = forceB * (float)(num / (num - clampB.DotD(sideN)));
            }
            if (!(clampC.DotD(velC) >= 0.0)) { // гейт C
                double num = velC.DotD(up3);
                forceC     = forceC * (float)(num / (num - clampC.DotD(up3)));
            }
            *dragForce = (forceB + forceA) + forceC;
        }
    }

    // --- Часть 2: раскладка момента dragTorque по осям угл.скорости angVel ---
    if (!mAirborneFlags[0]) {
        // Проекции части 2 округляют скаляр dot во float перед масштабированием
        auto projectOntoF = [](const Vector3& v, const Vector3& ax) -> Vector3 {
            return ax * ax.Dot(v);
        };
        const Vector3 av = mInvMatrix.TransformDir(angVel);
        // Опорная ось = mSteerAngularDir масштаб mAngScale, либо gWorldUp при малой длине
        Vector3 base = mSteerAngularDir;
        if (!(mSteerAngularDir.Length() >= 0.001)) {
            base = gWorldUp;
        }
        Vector3 tAxis  = (base * mAngScale).Normalized();
        Vector3 side2N = gWorldFront.Cross(tAxis).Normalized();
        Vector3 up2    = tAxis.Cross(side2N);
        Vector3 avA    = projectOntoF(av, tAxis);
        Vector3 avB    = projectOntoF(av, side2N);
        Vector3 avC    = projectOntoF(av, up2);
        Vector3 tqA    = projectOntoF(*dragTorque, tAxis);
        Vector3 tqB    = projectOntoF(*dragTorque, side2N);
        Vector3 tqC    = projectOntoF(*dragTorque, up2);
        Vector3 predA  = avA + tqA * dt;
        Vector3 predB  = avB + tqB * dt;
        Vector3 predC  = avC + tqC * dt;
        float normA    = avA.Dot(avA);
        double d29     = predA.DotD(avA);                                // полная точность
        if (-(double)normA * 0.25 > d29 && d29 > (double)normA * -9.0) { // оба сравнения упорядоченные
            double x = std::fabs((double)mSinSteer) * mPlanarSpeed;
            double k = !(x > 0.1) ? (-1.0 / dt) : (-1.4 / dt);
            tqA      = avA * (float)k;
        }
        if (!(linVel->DotD(*linVel) >= 1.0)) { // |linVel|^2 < 1.0
            if (!(predB.DotD(avB) >= 0.0)) {   // predB . avB < 0
                float num = side2N.Dot(avB);
                tqB       = tqB * (float)((double)num / ((double)num - side2N.DotD(predB)));
            }
            if (!(predC.DotD(avC) >= 0.0)) { // predC . avC < 0
                float num = up2.Dot(avC);
                tqC       = tqC * (float)((double)num / ((double)num - up2.DotD(predC)));
            }
        }
        *dragTorque = (tqA + tqB) + tqC;
    }
}

// ============================================================================
//  Суб-шаговый интегратор-предиктор Car_V и выход из переворота
// ============================================================================

// 0x506B70 - разрешение проникновения при перевороте/перегрузке.
int CarVBase::ResolveRolloverPenetration() {
    ColPoint cp;
    cp.mMatrix = Matrix();
    // Оригинальная дельта хода = mMatrix.pos - mPrevMatrix.pos (сохраняется для коррекции).
    const Vector3 origDelta = mMatrix.pos - mPrevMatrix.pos;
    Vector3 delta           = origDelta;   // обновляется каждой итерацией отражения
    Vector3 startPos        = mMatrix.pos; // неизменная стартовая позиция
    cp.mSegStart            = mMatrix.pos;
    cp.mSegEnd              = origDelta + startPos;
    cp.mHitOwner            = nullptr;
    cp.mRadius              = mColSweepRadius;

    Vector3 lastSegEnd; // последний конец сегмента
    int iter       = 0;
    int lastResult = 0;
    while (true) {
        BlockRoom* room = mRoomHint;
        int r           = room->ProcessColPoint(kColQueryGeometry | kColQuerySweep, cp);
        lastResult      = r;
        if ((r & kColHitRoom) && !cp.mRoomBlock) {
            mStuckFlag    = 1;
            cp.mRoomBlock = room;
        }
        if ((r & kColHit) != kColHit) {
            break; // нет геометрического попадания -> фиксация
        }
        // Отражение движения вдоль поверхности удара.
        // push-out: нормаль * длина дельты * iter * 0.25
        const Vector3 pushOut = cp.mHitNormal * (float)(delta.Length() * iter * 0.25);
        // скольжение: cross(cross(hitNormal, delta), hitNormal)
        const Vector3 slidePerp = cp.mHitNormal.Cross(delta).Cross(cp.mHitNormal);
        delta                   = slidePerp + pushOut; // новая дельта = скольжение + push-out
        cp.mSegStart            = startPos;
        lastSegEnd              = startPos + delta;
        cp.mSegEnd              = lastSegEnd;
        if (++iter >= 3) {
            // Три отражения без выхода -> отмена: сброс позиции в предыдущую.
            mMatrix.pos = mPrevMatrix.pos;
            mInvMatrix  = mMatrix.GetInverse();
            return 0;
        }
    }
    // Выход из цикла: геометрического попадания нет -> фиксация новой позиции.
    mMatrix.pos        = startPos + delta;  // pos += delta
    Vector3 correction = delta - origDelta; // накопленная коррекция хода
    // При промахе на первой итерации цикл отражения не выполнялся: lastSegEnd остаётся
    // нулевым, и в mPrevMatrix.pos уходит ноль (correction == 0). Следующий кадр его
    // перезаписывает - эффект лишь на кадр застревания.
    mPrevMatrix.pos = lastSegEnd + correction;
    mInvMatrix      = mMatrix.GetInverse();
    mPrevInvMatrix  = mPrevMatrix.GetInverse();
    if (lastResult & kColHitRoom) {
        mPoseRoot = cp.mRoomBlock;
    }
    return 1;
}

// 0x4F58B0 - суб-шаговый интегратор-предиктор физики. Возврат: -1 (перегрузка/
// переворот), 0 (после раннего выхода), 1 (интеграция выполнена).
int CarVBase::IntegrateStep() {
    float dt          = (float)GetClampedFrameDt();
    const Vector3& mZ = mMovingZVector;

    // --- I0: тайминг + тик списка затухающих эффектов ---
    float tick       = (float)GetGameTickCount();
    mStepElapsedTime = tick - mStepPrevTime;
    mBreakdownEvent  = 0;
    if (mCabState.mEffectDecayActive) {
        mFailureTimers.Tick();
    }

    // --- I0b: распад материала колёс по латчу события (луж/грунта) ---
    mTimeSinceSpawn    = (float)(GetGameTickCount() - (double)mSpawnTime);
    mTirePunctureEvent = 0;
    mMineHitId         = 0;
    mMineImpulse       = gZeroVector;
    for (int i = 0; i < 8; ++i) {
        if (mWheelDeflating[i]) {
            if (2.0f + mWheelDeflateStartTime[i] <= tick) {
                mWheelDeflating[i] = 0;
                RecordMaterialDecay(i + 3, 1.0f);
            } else {
                float frac = (tick - mWheelDeflateStartTime[i]) / 2.0f;
                RecordMaterialDecay(i + 3, frac);
            }
        }
    }

    // --- I1: драйвтрейн + руление; ранний выход при перегрузке седла ---
    WheelDamageAndDrivetrain();
    UpdateSteering();
    if (mSaddleOverload && !mCabState.mControlsResetPending) {
        return -1;
    }

    // --- I1b: масса-взвешенная опора седла + сброс кабины при взводе флага ---
    float mass      = m_fMass;
    saddleMassCoeff = mGravityForce * mass;
    if (mCabState.mControlsResetPending) {
        mSaddleOverload                 = 0;
        mCabState.mControlsResetPending = 0;
        mCabState.mSteerCenterSmoothed  = 0.0f;
        mSteerInput                     = 0.0f;
        mSteerInput                     = 0.0f; // повторная запись
        mBrake                          = 0.0f;
        mThrottle                       = 0.05f;
        mSteerEngaged                   = 0;
        mCabState.Reset();
    }

    // --- I2: снимки прошлого кадра + пост-интеграция флагов ---
    SavePrevState();
    PostIntegrateWheelFlags();

    // --- I3: локальные позиции колёс + сброс поколёсных аккумуляторов ---
    for (int i = 0; i < mWheelsCount; ++i) {
        mWheelLoadGrip[i]  = 0.0f;
        mWheelSideForce[i] = gZeroVector;
        mWheelLocalPos[i]  = mInvMatrix.TransformPoint(mWheelWorldPos[i]);
        mWheelSliding[i]   = 0;
    }

    // --- I4: mMovingZVector в локальные оси + целевой руль + геометрия руления ---
    mMovingZLocal    = mInvMatrix.TransformDir(mZ);
    float steerAngle = (float)CalcSteerTarget();
    mSteerAngle      = steerAngle;
    UpdateSteerGeometry();

    // --- I5: матрица руля + кинематика колёс + отклик + трение + спин ---
    mSteerRotMatrix = Matrix::RotationAboutAxis(gZeroVector.x, gZeroVector.y, gZeroVector.z, mMovingZVector, steerAngle);
    UpdateWheelKinematicsFacade(&mSteerRotMatrix);
    AggregateContactFlags();
    UpdateSteerResponse();
    mSteerTan = 100000.0f; // sentinel
    if (std::fabs((double)mSteerAngle - 1.5707963) > 0.01) {
        mSteerTan = (float)(std::sin((double)mSteerAngle) / std::cos((double)mSteerAngle));
    }
    MakeFrictionForces(mWheelLoad);
    mFrontAvgSlip = (float)FrontAvgSlip();
    mRearAvgSlip  = (float)RearAvgSlip();
    WheelSpinIntegrate();

    // --- I6: аэродинамика (аккум сил/моментов подвески + аэро-кламп) + анти-спин ---
    Vector3 dragForce  = gZeroVector;
    Vector3 dragTorque = gZeroVector;
    SumSuspensionForces(&dragForce, &dragTorque);
    double subN = std::floor((double)mSolverState.mFrameDt * 33.33333333333334);
    float subDt = (float)((double)dt / (subN + 1.0)); // dt суб-шага = полный dt / число суб-шагов
    ClampAeroDragForces(&dragForce, &dragTorque, &mPlanarVelocity, mRotationVelocity, subDt);
    if (!mAirborneFlags[0]) {
        Vector3 slipVecSum = gZeroVector;
        float slipSpeedSum = 0.0f;
        for (int i = 0; i < mWheelsCount; ++i) {
            slipSpeedSum += mWheelContactSpeed[i];
            slipVecSum += mWheelContactVelocity[i];
        }
        float slipVecLen = (float)slipVecSum.Length();
        // Порог 0.5; NaN проходит в ветку
        if (mIsBrakeApplied && !(mPlanarSpeed >= 0.5)) {
            dragForce = gZeroVector;
            ResetNearStopMotion();
        }
        if (!(slipVecLen + slipVecLen >= slipSpeedSum) && !(std::fabs(mAngVelocityLocal.z) >= 0.5)) {
            dragTorque = gZeroVector;
            UpdateAntiSpinBasis();
        }
    }

    // --- I7: проекция тяги на плоскость контакта -> mWheelDriveForceOnGround (безусловно все колёса) ---
    for (int i = 0; i < mWheelsCount; ++i) {
        const Vector3& cn           = mWheels[i].mContactNormal;
        mWheelDriveForceOnGround[i] = cn.Cross(mWheelDriveForce[i]).Cross(cn);
    }

    // --- I8a: аккумулятор силы mDriveForceSum + момента mDriveTorqueSum из mWheelDriveForceOnGround ---
    mDriveForceSum  = gZeroVector;
    mDriveTorqueSum = gZeroVector;
    for (int i = 0; i < mWheelsCount; ++i) {
        mDriveForceSum += mWheelDriveForceOnGround[i];
        // момент = cross(mWheelLocalPos[i], mInvMatrix * mWheelDriveForceOnGround[i])
        mDriveTorqueSum += mWheelLocalPos[i].Cross(mInvMatrix.TransformDir(mWheelDriveForceOnGround[i]));
    }

    // --- I8b: полная сила/момент кузова, опорное ускорение, точка поворота ---
    mBodyForceAccum  = ((dragForce + mDriveForceSum) + mSaddleTangentForce) + mTractionForceAccum;
    mBodyTorqueAccum = ((dragTorque + mDriveTorqueSum) + mSaddleAngularForce) + mTractionTorqueAccum;
    mApparentGravity = mGravityForce - mBodyForceAccum / m_fMass;
    // mApparentGravityNormal = -(mApparentGravity . mMovingZVector)
    const float gravAlong  = (-mApparentGravity).Dot(mZ);
    mApparentGravityNormal = gravAlong;
    mGravResidualAlongZ    = mZ * gravAlong;
    mBodyRotPivot          = gZeroVector;
    if (mRearGroupContact && !mFrontGroupContact) {
        mBodyRotPivot = (mWheelBasePos[0] + mWheelBasePos[1]) * 0.5f;
    }
    mBodyRotPivot.z = 0.0f; // безусловное зануление

    // --- I9: интеграл линейной + угловой скорости ---
    mTotalBodyForce = saddleMassCoeff + mBodyForceAccum;
    mVelocity += mBodyForceAccum / m_fMass * dt;
    mTotalTorque = mBodyTorqueAccum;
    // torque*dt + локальная угл. скорость (mInvMatrix*mRotationVelocity)
    const Vector3 angComb = mTotalTorque * dt + mInvMatrix.TransformDir(mRotationVelocity);
    mRotationVelocity     = mMatrix.TransformDir(angComb);
    mAngVelocityLocal     = angComb / mAngScale;

    // --- I10: предикат переворота -> recovery raycast и abort ---
    if (IsRollingOver()) {
        mSaddleOverload = 1;
        ResolveRolloverPenetration();
        return -1;
    }

    // --- I11: интеграция ориентации (yaw + наклон) и позиции ---
    // локальный moving-z
    const Vector3 mzL = mInvMatrix.TransformDir(mZ);
    float proj        = mAngVelocityLocal.Dot(mzL);
    Vector3 yawAxis   = mzL * proj;
    float yawAngle    = (float)(yawAxis * dt).Length();
    mYawRotMatrix     = Matrix::RotationAboutAxis(mBodyRotPivot.x, mBodyRotPivot.y, mBodyRotPivot.z, yawAxis, yawAngle);
    mMatrix           = mYawRotMatrix * mMatrix;
    Vector3 velDt     = mVelocity * dt;
    mMatrix           = mMatrix * Matrix::Translation(velDt.x, velDt.y, velDt.z);
    mInvMatrix        = mMatrix.GetInverse();
    mAngVelocityLocal = mInvMatrix.TransformDir(mRotationVelocity) * mLocalAngVelScale;
    ProcessWheels_();
    std::memset(mWheelImpulseLog, 0, sizeof(mWheelImpulseLog));
    mSuspOvertravelLog = 0;
    mSubStepIndex      = 0;
    return 1;
}

// --- Сеттер угловой скорости солвера ---

// 0x4F7EC0. mRotVelocity = (x,y,z); mWorldAngVel - поворот mWorkingInvPose,
// применённый к mRotVelocity; mLocalAngVel = mWorldAngVel ./ mAngScale.
void CarVBase::SetSolverRotVelocity(float x, float y, float z) {
    CarVSolverState& s = mSolverState;
    s.mRotVelocity     = Vector3 {x, y, z};
    s.mWorldAngVel     = s.mWorkingInvPose.TransformDir(s.mRotVelocity);
    s.mLocalAngVel     = s.mWorldAngVel / mAngScale;
}

// --- Листья SolverIterationStep: интегратор скорости, контакт-геометрия,
//     импульсный солвер столкновения ---

// 0x4FABB0 - интегратор скорости предиктора суб-шага.
void CarVBase::IntegrateSolverVelocity(const Vector3* linAccel, const Vector3* angAccel) {
    CarVSolverState& s = mSolverState;
    const Vector3& mZ  = mMovingZVector;

    // --- линейная интеграция: mLinVelocity += linAccel * mSubstepDtLin ---
    float dtLin = s.mSubstepDtLin;
    s.mLinVelocity += *linAccel * dtLin;

    // планарная скорость = |(mZ x lv) x mZ|
    const Vector3& lv = s.mLinVelocity;
    double planarLen  = mZ.Cross(lv).Cross(mZ).Length();
    mPlanarSpeed      = (float)planarLen; // сравнение ниже - по неокруглённой длине

    // Near-stop snap: схлопнуть скорость к компоненте вдоль mMovingZ (NaN уводит в skip).
    if ((double)s.mFrameDt * 5.0 > planarLen && mIsBrakeApplied && !mAirborneFlags2[2]) {
        s.mLinVelocity = mZ * lv.Dot(mZ);
    }

    // --- угловая интеграция: mWorldAngVel += (angAccel * mSubstepDtAng) .* mAngScale ---
    float dtAng = s.mSubstepDtAng;
    s.mWorldAngVel += *angAccel * dtAng * mAngScale;

    // Локальная угл.скорость = mWorldAngVel / mAngScale (покомпонентно); дельта - по
    // старому mLocalAngVel (сперва дельта, потом перезапись).
    Vector3 newLocalAngVel = s.mWorldAngVel / mAngScale;
    s.mAngVelDelta         = newLocalAngVel - s.mLocalAngVel;
    s.mLocalAngVel         = newLocalAngVel;
    s.mRotVelocity         = s.mWorkingPose.TransformDir(s.mWorldAngVel);
}

// 0x4FBE60 - геометрия контакта колеса (клип пробы к плоскости/сегменту).
int CarVBase::ResolveWheelContactPoint(Vector3* outPoint, Vector3* outNormal, const Matrix* pose, const Vector3* segA, const Vector3* segB, int wheel) {
    const Vector3& wl = mWheelBasePos[wheel];

    // Мировая точка контакта и точка "далеко вниз" (wl - gWorldUp*1000) в мире.
    const Vector3 cpWorld  = pose->TransformPoint(wl);
    const Vector3 farWorld = pose->TransformPoint(wl - gWorldUp * 1000.0f);

    Vector3 probeDir   = (farWorld - cpWorld).Normalized();
    Vector3 snapNormal = mWheelsSnapshot[wheel].mContactNormal;
    Vector3 curNormal  = mWheels[wheel].mContactNormal;

    Vector3 seg = *segB - *segA;
    double lenD = seg.Length(); // длина в double (тест невырожденности)
    float lenF  = (float)lenD;  // float-копия: делитель и клип-пороги

    // Опорная нормаль плоскости клипа. ordered '>=' -> NaN уводит в вырожденную ветку.
    Vector3 clipDir;
    if (lenD >= 0.001) {
        seg     = seg / lenF; // нормализованный сегмент
        clipDir = seg.Cross(snapNormal).Cross(seg).Normalized();
    } else {
        // Вырожденный сегмент: направление = нормализ. смещение точки контакта за кадр,
        // clipDir = усреднённая контактная нормаль.
        Vector3 disp = mWheels[wheel].mContactPoint - mWheelsSnapshot[wheel].mContactPoint;
        seg          = disp.Normalized();
        clipDir      = (curNormal + snapNormal) * 0.5f;
    }

    // Тест невырожденности проекции пробы на clipDir. ordered '>='.
    double d = std::fabs(probeDir.DotD(clipDir));
    if (d >= 0.001) {
        // --- пересечение пробы с плоскостью clipDir, клип к сегменту ---
        *outNormal = clipDir;
        double t   = clipDir.DotD(*segB - cpWorld) / clipDir.DotD(probeDir);
        *outPoint  = cpWorld + probeDir * (float)t;

        // Пересчёт точки с fallback-нормалью: refPt-cpWorld -> t -> проба.
        auto clipFallback = [&](const Vector3& normal, const Vector3& refPt) -> int {
            *outNormal = normal;
            double den = normal.DotD(probeDir);
            if (!(std::fabs(den) >= 0.001)) { // |dot|<0.001 или NaN -> точка = cpWorld
                *outPoint = cpWorld;
                return 1;
            }
            *outPoint = cpWorld + probeDir * (float)(normal.DotD(refPt - cpWorld) / den);
            return probeDir.DotD(normal) < 0.0 ? 1 : 0;
        };

        double proj = seg.DotD(*segB - *outPoint);
        if (proj < 0.0) { // за segB -> snapNormal (proj<0<=lenF, curNormal-ветка мертва)
            return clipFallback(snapNormal, *segB);
        }
        if (proj > (double)lenF) { // за segA -> curNormal
            return clipFallback(curNormal, *segA);
        }
        return probeDir.DotD(clipDir) < 0.0 ? 1 : 0; // в сегменте -> нормаль clipDir
    }

    // --- clipDir вырождена: рёберный клип к вершинам сегмента ---
    double sq = clipDir.LengthSq();
    if (sq >= 0.001) { // clipDir не ноль -> точка = segA, нормаль = clipDir
        *outPoint  = *segA;
        *outNormal = clipDir;
        return 1;
    }

    Vector3 avgNormal = (snapNormal + curNormal) / 2.0f;
    if ((double)lenF >= 0.001) {
        // seg нормализован; выбор вершины по знаку проекций cpWorld относительно концов сегмента.
        bool beforeA = (cpWorld - *segA).DotD(seg) < 0.0;
        bool beyondB = (cpWorld - *segB).DotD(seg) > 0.0;
        if (!beyondB && !beforeA) {
            *outPoint = cpWorld;
        } else if (beforeA && beyondB) {
            *outPoint = *segA;
        } else {
            *outPoint = *segB;
        }
    } else {
        *outPoint = *segA;
    }
    *outNormal = avgNormal;
    return 1;
}

// 0x4E79EF - мягкий кламп магнитуды вектора (импульс/скорость столкновения):
// |v| <= 5 без изменений; 5 < |v| <= 35 сжатие ((|v|-5)*0.5+5); |v| > 35 кламп к 20.
void ClampCollisionVelocity(Vector3* v) {
    float len = (float)v->Length();
    if (!(len > 35.0f)) { // |v|<=35 или NaN -> компрессия
        if (len > 5.0f) { // 5<|v|<=35
            float m = (len - 5.0f) * 0.5f + 5.0f;
            *v      = *v * m / len;
        }
    } else { // |v|>35 -> кламп к 20 = (35-5)*0.5+5
        *v = *v * (20.0f / len);
    }
}

// 0x4E7BED - импульсный солвер столкновения твёрдого тела. По точке контакта
// colPoint/нормали colNormal, позе тела bodyM/инверсии invBodyM, массе/упругости/трению
// и скорости linVel + угл.скорости angVel считает новую линейную outLinVel и угловую
// outAngVel скорость. Разделяющееся (normalVel > 0) - выход без изменений; сближение
// с малой касательной -> нормальный удар (bounce), с большой -> касательный импульс
// (дискриминант квадратичного солвера всегда 0 -> оба корня = quadB/quadA).
void PerformSmoothCollision(const Vector3* colPoint, const Vector3* colNormal, const Matrix* bodyM, const Matrix* invBodyM, float mass, float bounce, float friction, const Vector3* linVel, const Vector3* angVel, const Vector3* invInertia, Vector3* outLinVel, Vector3* outAngVel) {
    // --- подготовка (плечо контакта, локальные оси, реактивная составляющая угл.момента) ---
    Vector3 arm          = *colPoint - bodyM->pos;
    float armLen         = (float)std::sqrt(arm.DotD(arm));
    Vector3 armN         = arm / armLen;
    Vector3 armLocal     = invBodyM->TransformDir(armN);
    Vector3 normLocal    = invBodyM->TransformDir(*colNormal);
    Vector3 tanRef       = colNormal->Cross(armN);
    Vector3 linLocal     = invBodyM->TransformDir(*linVel);
    Vector3 linTangent   = normLocal.Cross(linLocal).Cross(normLocal); // cross(cross(normLocal, linLocal), normLocal)
    Vector3 tanAxis      = invBodyM->TransformDir(tanRef.Normalized());
    Vector3 scaledAngVel = *angVel * *invInertia;                      // покомпонентное умножение
    Vector3 angAlongTan  = tanAxis * scaledAngVel.Dot(tanAxis);
    Vector3 angReactive  = scaledAngVel - angAlongTan;                 // реактивный угл.момент

    *outLinVel = *linVel;                                              // предустановка выходов = вход (сохраняются при разделении/провалах гейтов)
    *outAngVel = *angVel;

    // относительная скорость точки контакта вдоль нормали
    Vector3 contactVel = bodyM->TransformDir(angVel->Cross(armLocal) * armLen);
    contactVel         = *linVel + contactVel;
    float normalVel    = contactVel.Dot(*colNormal);

    if (!(normalVel > 0.0f)) {           // сближение (normalVel<=0 или NaN)
        float tanLen = (float)tanRef.Length();
        if (!(armLen * 0.02 > tanLen)) { // касательная велика -> касательный импульс
            float linNormal     = linLocal.Dot(normLocal);
            float angTanDot     = angAlongTan.Dot(tanAxis);
            float armCrossLen   = (float)armLocal.Cross(normLocal).Length();
            float leverMass     = mass * armLen * armCrossLen;
            float halfMass      = mass * 0.5f;
            float impulseTerm   = linNormal * leverMass + angTanDot;
            float invInertiaTan = (float)(tanAxis.DotD(tanAxis / *invInertia) * 0.5); // dot*0.5 в double, одно округление во float
            if (invInertiaTan > 0.0f) {
                float quadB         = leverMass * impulseTerm * invInertiaTan;
                float quadA         = invInertiaTan * leverMass * leverMass + halfMass;
                float root          = quadB / quadA; // дискриминант всегда 0 -> оба корня равны
                float angImpulse    = impulseTerm - root * leverMass;
                float normalImpulse = (root - linNormal) * mass;
                if (normalImpulse > 0.0f) { // подрезка реактивного момента трением
                    float reactScale    = (float)angReactive.Length();
                    float frictionLimit = normalImpulse * friction;
                    if (!(frictionLimit >= reactScale)) {
                        if (reactScale != 0.0f) {
                            reactScale = (reactScale - frictionLimit) / reactScale;
                        }
                    } else {
                        reactScale = 0.0f;
                    }
                    angReactive *= reactScale;
                }
                Vector3 newLinVel     = bodyM->TransformDir(normLocal * root + linTangent);
                Vector3 newAngVel     = (tanAxis * angImpulse + angReactive) / *invInertia;
                Vector3 newContactVel = newLinVel + bodyM->TransformDir(newAngVel.Cross(armLocal) * armLen);
                float newNormalVel    = newContactVel.Dot(*colNormal);
                if (!(newNormalVel >= 0.0f)) { // коррекция, чтобы нормальная компонента не расталкивала
                    newLinVel = newLinVel - *colNormal * (newNormalVel - 0.01f);
                }
                ClampCollisionVelocity(&newAngVel);
                *outLinVel = newLinVel;
                *outAngVel = newAngVel;
            }
            // invInertiaTan <= 0: выходы остаются = вход
        } else { // нормальный удар (малая касательная)
            float normalSpeed   = linVel->Dot(*colNormal);
            float bouncedSpeed  = -bounce * normalSpeed;
            Vector3 tangentVel  = colNormal->Cross(*linVel).Cross(*colNormal);
            *outLinVel          = *colNormal * bouncedSpeed + tangentVel;
            float normalImpulse = (bouncedSpeed - normalSpeed) * mass;
            if (normalImpulse > 0.0f) {
                float reactScale    = (float)angReactive.Length();
                float frictionLimit = normalImpulse * friction;
                if (!(frictionLimit > reactScale)) {
                    reactScale = (reactScale - frictionLimit) / reactScale;
                } else {
                    reactScale = 0.0f;
                }
                angReactive *= reactScale;
                *outAngVel = (angAlongTan + angReactive) / *invInertia;
            }
            // normalImpulse<=0: outAngVel остаётся = вход
        }
    }
    // normalVel>0: разделяющееся столкновение - выходы остаются = вход
}

// ============================================================================
//  0x4F82F0 - одна итерация импульсного суб-шагового солвера подвески/контактов
//  поверх mSolverState.
// ============================================================================
int CarVBase::SolverIterationStep(int /*placementMode - телом не используется*/) {
    CarVSolverState& s = mSolverState;

    // Локальные массивы по колёсам
    Vector3 colNorm[8]      = {};   // мировая нормаль контакта (out ResolveWheelContactPoint)
    Vector3 normLocal[8]    = {};   // нормаль в локале рабочей позы
    Vector3 clipDir[8]      = {};   // боковая ось трения = cross(cross(n, upT), n) (мир)
    Vector3 clipDirLocal[8] = {};   // она же в локале
    float springF[8];               // сила пружины (пишется в каждой живой ветке)
    float damperF[8];               // сила демпфера
    float springN[8] = {};          // пружина, спроецированная на cos нормали
    float dampN[8]   = {};          // демпфер * cos
    float cosN[8];                  // dot(нормаль, upT)
    float sinN[8];                  // sin(acos(cosN))
    float totalF[8];                // пружина + демпфер (с клампом снизу)
    float fricScale[8];             // множитель фрикционного момента, всегда 0
    Vector3 accumVec = gZeroVector; // out SumSuspensionForces (сила) / позже - cab-аккумулятор
    Vector3 axisVec  = gZeroVector; // out SumSuspensionForces (момент) / позже - upT/ось момента

    // ------------------------------------------------------------------
    // S0 (только со 2-й итерации): полный refresh сил.
    // ------------------------------------------------------------------
    if (s.mIterCounter > 1) {
        // Планарная скорость предиктора: planarVel = mz x (v x mz).
        const Vector3& mz = mMovingZVector;
        Vector3 planarVel = mz.Cross(s.mLinVelocity.Cross(mz));
        // Правый вектор рабочей позы: rightVec = norm(mz x ((fwd*pose) x mz)).
        Vector3 rightVec = mz.Cross(s.mWorkingPose.TransformDir(gWorldFront).Cross(mz));
        rightVec.Normalize();
        float fwdSpeed = rightVec.Dot(planarVel);

        UpdateWheelKinematics(&mSteerRotMatrix, &s.mWorkingPose, &s.mWorkingInvPose, &planarVel, &s.mRotVelocity, fwdSpeed, &rightVec);
        UpdateSteerResponse();

        // Источник нагрузок для трения: fabs(пружин) при surfaceMode/материале 1, иначе прямые.
        float wheelLoadAbs[8];
        float* loadSrc;
        if (mCabState.mSurfaceMode || mMaterialCurve.mIndex == 1) {
            for (int i = 0; i < mWheelsCount; ++i) {
                wheelLoadAbs[i] = (float)fabs((double)s.mSuspSpringForce[i]);
            }
            loadSrc = wheelLoadAbs;
        } else {
            loadSrc = s.mSuspSpringForce;
        }
        MakeFrictionForces(loadSrc);
        DistributeWheelForces();

        // Сброс аккумулятора/скаляра тяги + PerWheelTraction по контактным не-упёртым колёсам.
        for (int i = 0; i < mWheelsCount; ++i) {
            mWheelForceAccum[i]    = gZeroVector;
            mWheelTractionForce[i] = 0.0f;
            if (mWheels[i].mHasContact && !mWheelAirborne[i]) {
                PerWheelTraction(&mWheelProbeCache[i], i, 0);
            }
        }

        SumSuspensionForces(&accumVec, &axisVec);
        ClampAeroDragForces(&accumVec, &axisVec, &planarVel, s.mRotVelocity, s.mSubstepDtAng);

        mDriveForceSum  = gZeroVector;
        mDriveTorqueSum = gZeroVector;
        // Проекция силы тяги на плоскость контакта + момент вокруг локальной позиции колеса.
        Vector3 projDrive[8] = {};
        for (int i = 0; i < mWheelsCount; ++i) {
            const Vector3& n = mWheels[i].mContactNormal;
            projDrive[i]     = n.Cross(mWheelDriveForce[i]).Cross(n);
            mDriveForceSum += projDrive[i];
            // Момент вокруг локальной позиции колеса (сила в локаль кузова)
            mDriveTorqueSum += mWheelLocalPos[i].Cross(mInvMatrix.TransformDir(projDrive[i]));
        }

        // Суммарная сила и момент кузова.
        mBodyForceAccum      = ((accumVec + mDriveForceSum) + mSaddleTangentForce) + mTractionForceAccum;
        mBodyTorqueAccum     = ((axisVec + mDriveTorqueSum) + mSaddleAngularForce) + mTractionTorqueAccum;
        s.mBodyForceSnapshot = mBodyForceAccum;
        s.mTorqueSnapshot    = mBodyTorqueAccum;
    }

    // ------------------------------------------------------------------
    // S1: интеграция инкрементального поворота/трансляции позы + пересчёт локальных осей.
    // ------------------------------------------------------------------
    Vector3 contactOff = {}; // вынос точки колеса от контакта (мир)
    s.mIntegratedTime  = s.mSubstepDtLin + s.mIntegratedTime;
    {
        Vector3 midAngVel     = s.mLocalAngVel - s.mAngVelDelta * 0.5f;
        Vector3 rotVec        = midAngVel * s.mSubstepDtLin;
        float angle           = (float)rotVec.Length();
        s.mIncrRotMatrix      = Matrix::RotationAboutAxis(gZeroVector.x, gZeroVector.y, gZeroVector.z, midAngVel, angle);
        const Vector3 trans   = s.mLinVelocity * s.mSubstepDtLin;
        Matrix transM         = Matrix::Translation(trans.x, trans.y, trans.z);
        s.mWorkingPoseScratch = s.mWorkingPose;
        s.mWorkingPose        = s.mIncrRotMatrix * s.mWorkingPoseScratch * transM;
        s.mWorkingInvPose     = s.mWorkingPose.GetInverse();
        s.mMovingZLocal       = s.mWorkingInvPose.TransformDir(mMovingZVector);
        s.mWorldAngVel        = s.mWorkingInvPose.TransformDir(s.mRotVelocity);
        s.mLocalAngVel        = s.mWorldAngVel / mAngScale;
    }
    // upT (axisVec) = gWorldUp, повёрнутый рабочей позой.
    axisVec = s.mWorkingPose.TransformDir(gWorldUp);

    // ------------------------------------------------------------------
    // S2: контакт по колёсам + пружина/демпфер/выталкивание.
    // ------------------------------------------------------------------
    for (int i = 0; i < mWheelsCount; ++i) {
        s.mPrevSuspTravel[i]  = s.mSuspTravel[i];
        s.mSuspSpringForce[i] = 0.0f;
        damperF[i]            = 0.0f;
        springN[i]            = 0.0f;
        dampN[i]              = 0.0f;
        // Мировая позиция колеса при полной разгрузке: restWorld = pose*(mWheelBasePos - refHeight*worldUp).
        const Matrix& P         = s.mWorkingPose;
        const Vector3 restWorld = P.TransformPoint(mWheelBasePos[i] - gWorldUp * mSuspRefHeight[i]);

        // Контакт: только если контакт есть и в текущем, и в снимке прошлого кадра.
        float travel; // знаковое расстояние колеса от точки контакта вдоль upT
        int resolved = 0;
        if (mWheels[i].mHasContact && mWheelsSnapshot[i].mHasContact) {
            resolved = ResolveWheelContactPoint(&s.mWheelContactPoint[i], &colNorm[i], &s.mWorkingPose, &s.mWheelWorldPosA[i], &s.mWheelWorldPosB[i], i);
        }
        if (resolved) {
            contactOff = restWorld - s.mWheelContactPoint[i];
            travel     = (float)contactOff.Length();
            if (!(contactOff.DotD(axisVec) >= 0.0)) {
                travel = -travel; // ниже опорной плоскости (NaN тоже)
            }
        } else {
            // Промах: "дальняя" точка на 10 максимальных ходов вниз; нормаль нулевая.
            travel                  = (float)((double)mSuspTravelMax[i] * 10.0);
            s.mWheelContactPoint[i] = restWorld - P.TransformPoint(gWorldUp * travel);
            contactOff              = gZeroVector;
        }
        // Нормаль в локаль + косинус/синус к upT (косинус - в double: дальше acos без клампа).
        {
            const Vector3& n = colNorm[i];
            normLocal[i]     = s.mWorkingInvPose.TransformDir(n);
            cosN[i]          = n.Dot(axisVec);
            double ac        = acos((double)cosN[i]); // без клампа
            sinN[i]          = (float)sin(ac);
        }

        if (!(travel > mSuspTravelMax[i])) {    // NaN -> в не-упорную ветку
            if (mWheels[i].mHasContact && mWheelsSnapshot[i].mHasContact) {
                bool below = !(travel >= 0.0f); // travel < 0 или NaN
                bool deep;
                if (below && !mCabState.mSurfaceMode) {
                    deep = true;
                } else if (!mCabState.mSurfaceMode) {
                    deep = false;
                } else {
                    deep = (-(double)mSuspTravelMax[i] > (double)travel);
                } // NaN -> normal
                if (!deep) {
                    // --- Нормальная подвеска: нелинейная пружина + демпфер ---
                    mWheelAirborne[i]     = 0;
                    s.mSuspTravel[i]      = travel;
                    double deflection     = (double)mSuspSpringRestLen[i] - travel; // прогиб от опоры
                    double overNorm       = ((double)travel - mSuspTravelMax[i]) / ((double)mSuspTravelMax[i] * 0.1);
                    double gaussExp       = -(overNorm * overNorm) * 1.442695040888963407;
                    double springForce    = (1.0 - std::exp2(gaussExp)) * ((fabs(deflection) / mSuspSpringRestLen[i] + 1.0) * mSuspSpringK[i] * deflection);
                    springF[i]            = (float)springForce;
                    s.mSuspSpringForce[i] = (float)springForce;
                    double travelDelta    = (double)s.mSuspTravel[i] - s.mPrevSuspTravel[i]; // скорость сжатия
                    float cmpVel          = (float)(travelDelta / s.mSubstepDtLin);
                    float dampVelNorm     = (float)((double)cmpVel / gSuspDampVelRef);
                    if (!(travelDelta > 0.0)) { // отбой (или NaN)
                        float reboundF    = (float)(-((double)cmpVel / gSuspReboundVelRef * mSuspDampC[i]));
                        damperF[i]        = reboundF;
                        double reboundCap = (double)springF[i] * 0.95;
                        if ((double)reboundF > reboundCap) {
                            damperF[i] = (float)reboundCap;
                        } // NaN держит reboundF
                    } else { // сжатие
                        double compressF;
                        if (!(dampVelNorm > 0.5)) {
                            compressF = (double)mSuspDampC[i] * dampVelNorm * -0.5;
                        } else {
                            compressF = -((double)dampVelNorm * mSuspDampC[i] * dampVelNorm);
                        }
                        damperF[i]     = (float)compressF;
                        double minDamp = -springForce; // от неокруглённого springForce
                        if (minDamp > (double)damperF[i]) {
                            damperF[i] = (float)minDamp;
                        }
                    }
                } else {
                    // --- Глубокое проникание: выталкивание позы + импульс ---
                    if (i == 0) {
                        mSuspOvertravelLog = (int)((double)travel * 100.0 + mSuspOvertravelLog);
                    } else if (i == 1) {
                        mSuspOvertravelLog = (int)((double)mSuspOvertravelLog - (double)travel * 100.0);
                    }
                    s.mSuspTravel[i] = 0.0f;
                    double pushDist  = -(double)travel;
                    contactOff       = colNorm[i] * (float)pushDist;
                    // Делитель здесь mSubstepDtAng (не Lin), знак минус.
                    double stiffness      = (fabs((double)mSuspSpringRestLen[i]) / mSuspSpringRestLen[i] + 1.0) * mSuspSpringK[i];
                    springF[i]            = (float)(stiffness * mSuspSpringRestLen[i]);
                    s.mSuspSpringForce[i] = (float)(stiffness * mSuspSpringRestLen[i]);
                    const Vector3 push    = gWorldUp * (float)pushDist;
                    s.mWorkingPose        = Matrix::Translation(push.x, push.y, push.z) * s.mWorkingPose;
                    s.mWorkingInvPose     = s.mWorkingPose.GetInverse();
                    mSubStepIndex         = s.mIterCounter;
                    Vector3 savedLin      = s.mLinVelocity;
                    PerformSmoothCollision(&s.mWheelContactPoint[i], &colNorm[i], &s.mWorkingPose, &s.mWorkingInvPose, m_fMass, 0.5f, 0.0f, &s.mLinVelocity, &s.mLocalAngVel, &mAngScale, &s.mLinVelocity, &s.mLocalAngVel);
                    s.mWorldAngVel = s.mLocalAngVel * mAngScale;
                    // mRotVelocity = pose*(мировая угл.скорость).
                    s.mRotVelocity      = s.mWorkingPose.TransformDir(s.mWorldAngVel);
                    mWheelImpulseLog[i] = (int)(colNorm[i].DotD(s.mLinVelocity - savedLin) * m_fMass + (double)mWheelImpulseLog[i]);
                    mWheelAirborne[i]   = 0;
                }
                goto LABEL_82;
            }
        }
        // --- Колесо на упоре (travel > max либо нет пары контактов) ---
        mWheelAirborne[i] = 1;
        if ((mCabState.mSurfaceMode || mMaterialCurve.mIndex == 1) && !((double)travel >= (double)mSuspTravelMax[i] + mSuspTravelMax[i]) // NaN -> внутрь
            && mWheels[i].mHasContact && mWheelsSnapshot[i].mHasContact) {
            s.mSuspTravel[i]   = travel;
            double overNorm    = ((double)travel - mSuspTravelMax[i]) / ((double)mSuspTravelMax[i] * 0.1);
            double gaussExp    = -(overNorm * overNorm) * 1.442695040888963407;
            double gaussFactor = 1.0 - std::exp2(gaussExp);
            double springForce;
            if (mCabState.mSurfaceMode) {
                springForce = fabs(-(double)travel) * (-(double)travel - travel) / mSuspTravelMax[i] * mSuspSpringK[i];
            } else {
                double stopForce = ((double)mSuspTravelMax[i] - travel - (double)mSuspTravelMax[i] * 0.3) * mSuspSpringK[i];
                springForce      = stopForce + stopForce;
            }
            springF[i]            = (float)springForce;
            double scaledSpring   = gaussFactor * springF[i]; // множитель на округлённую до float силу
            springF[i]            = (float)scaledSpring;
            s.mSuspSpringForce[i] = (float)scaledSpring;
            // Скорость точки контакта: wb.y*avl.x - avl.y*wb.x + linVel.z.
            const Vector3& wbp = mWheelBasePos[i];
            double contactVelZ = (double)wbp.y * s.mLocalAngVel.x - (double)s.mLocalAngVel.y * wbp.x + s.mLinVelocity.z;
            float contactVelZF = (float)contactVelZ;
            float dampVelNorm  = (float)(contactVelZ / (double)gSuspDampVelRef);
            if (!(contactVelZ > 0.0)) { // отбой (или NaN)
                float reboundF    = (float)(-((double)contactVelZF / gSuspReboundVelRef * mSuspDampC[i]));
                damperF[i]        = reboundF;
                double reboundCap = fabs((double)springF[i]) * 0.95;
                if (!((double)reboundF > reboundCap)) {
                    mWheelAirborne[i] = 0;
                } else {
                    damperF[i]        = (float)reboundCap;
                    mWheelAirborne[i] = 0;
                }
            } else { // сжатие
                double compressF;
                if (!(dampVelNorm > 0.5)) {
                    compressF = (double)mSuspDampC[i] * dampVelNorm * -0.5;
                } else {
                    compressF = -((double)dampVelNorm * mSuspDampC[i] * dampVelNorm);
                }
                damperF[i]     = (float)compressF;
                double minDamp = -fabs(scaledSpring);
                if (!((double)damperF[i] >= minDamp)) { // клампим (NaN тоже)
                    damperF[i] = (float)minDamp;
                }
                mWheelAirborne[i] = 0;
            }
        }
        // Ход = максимум.
        s.mSuspTravel[i] = mSuspTravelMax[i];

    LABEL_82:
        // Суммарная сила стойки + проекции на нормаль.
        {
            double strutForce = (double)s.mSuspSpringForce[i] + damperF[i];
            totalF[i]         = (float)strutForce;
            if (!mCabState.mSurfaceMode && !mMaterialCurve.mIndex && !(strutForce >= 0.0)) {
                totalF[i] = 0.0f;
            }
            double springAlongN = (double)s.mSuspSpringForce[i] * cosN[i];
            springN[i]          = (float)springAlongN;
            fricScale[i]        = 0.0f; // множитель трения всегда 0
            double dampAlongN   = (double)cosN[i] * damperF[i];
            dampN[i]            = (float)dampAlongN;
            // Флаг контакта: нормальная составляющая не удерживает боковую.
            if (fabs((double)sinN[i]) > 0.000001 && !((dampAlongN + springAlongN) * mWheelGrip[i] >= (double)sinN[i] * totalF[i])) {
                mWheelSliding[i] = 1;
            }
            // Боковая ось трения: cross(cross(n, upT), n) + в локаль.
            const Vector3& n = colNorm[i];
            clipDir[i]       = n.Cross(axisVec).Cross(n);
            clipDirLocal[i]  = s.mWorkingInvPose.TransformDir(clipDir[i]);
        }
    }

    // ------------------------------------------------------------------
    // S3: аккумуляция сил стоек + флаги упора.
    // ------------------------------------------------------------------
    s.mSuspForceAccum     = gZeroVector;
    s.mFrictionForceAccum = gZeroVector;
    mAirborneFlags2[2]    = 0; // "любое колесо упёрто"
    mAirborneFlags[0]     = 1; // "все колёса упёрты"
    for (int i = 0; i < mWheelsCount; ++i) {
        mAirborneFlags2[2] = (mAirborneFlags2[2] || mWheelAirborne[i]) ? 1 : 0;
        mAirborneFlags[0]  = (mAirborneFlags[0] && mWheelAirborne[i]) ? 1 : 0;
        s.mSuspForceAccum += colNorm[i] * (dampN[i] + springN[i]);
        s.mFrictionForceAccum += clipDir[i] * fricScale[i]; // fricScale всегда 0 - вклад нулевой
    }
    // Снимок силы кадра поворачивается инкрементальной матрицей.
    s.mBodyForceSnapshot = s.mIncrRotMatrix.TransformDir(s.mBodyForceSnapshot);
    // mNetForce = (стойки + трение + седло) + снимок + аэро.
    s.mNetForce = ((s.mSuspForceAccum + s.mFrictionForceAccum + s.mSaddleWeightForce) + s.mBodyForceSnapshot) + s.mAeroForce;

    // ------------------------------------------------------------------
    // S4: внешние точечные силы/моменты + демпфер угловой скорости вдоль оси
    // демпфирующих сил.
    // ------------------------------------------------------------------
    Vector3 ringF1  = gZeroVector;
    Vector3 ringF2  = gZeroVector;
    Vector3 ringTq1 = gZeroVector;
    accumVec        = gZeroVector; // сумма cross(точка, локальная демпф. сила) + mExtDampTorques
    for (int k = 0; k < mCabState.mExtForceCount; ++k) {
        const Vector3& pv = mCabState.mExtForces[k];
        const Vector3& pc = mCabState.mExtDampForces[k];
        const Vector3& pp = mCabState.mExtForcePoints[k];
        ringF1 += pv;
        ringF2 += pc;
        ringTq1 += pp.Cross(s.mWorkingInvPose.TransformDir(pv));
        accumVec += pp.Cross(s.mWorkingInvPose.TransformDir(pc));
    }
    for (int k = 0; k < mCabState.mExtTorqueCount; ++k) {
        ringTq1 += mCabState.mExtTorques[k];
        accumVec += mCabState.mExtDampTorques[k];
    }
    if (mCabState.mExtForceCount || mCabState.mExtTorqueCount) {
        Vector3 axisRaw = accumVec;
        Vector3 axis    = axisRaw.Normalized();
        axisVec         = axis * s.mWorldAngVel.Dot(axis);
        Vector3 res;
        if (!(axis.DotD(axisVec) > 0.0)) {
            const Vector3 nxt = axisRaw * s.mSubstepDtAng + axisVec;
            if (!(nxt.DotD(axisVec) >= 0.0)) {
                res = axisVec * (float)(-1.0 / (double)s.mSubstepDtAng);
            } else {
                res = axisRaw;
            }
        } else {
            res = gZeroVector;
        }
        accumVec = res;
    }

    // ------------------------------------------------------------------
    // S5: сборка моментов + двухступенчатый гейт разворота.
    // ------------------------------------------------------------------
    s.mNetForce += ringF2 + ringF1;
    s.mNetForceSnapshot    = s.mNetForce;
    s.mSuspTorqueAccum     = gZeroVector;
    s.mFrictionTorqueAccum = gZeroVector;
    s.mLongTorqueAccum     = gZeroVector;
    for (int i = 0; i < mWheelsCount; ++i) {
        // Точка контакта в локаль; сила пружины вдоль локальной нормали.
        const Vector3 lcp  = s.mWorkingInvPose.TransformPoint(s.mWheelContactPoint[i]);
        const Vector3 fLoc = normLocal[i] * springN[i];
        s.mSuspTorqueAccum += lcp.Cross(fLoc);
        s.mFrictionTorqueAccum += mWheelBasePos[i].Cross(gWorldUp * dampN[i]);
        s.mLongTorqueAccum += lcp.Cross(clipDirLocal[i] * fricScale[i]); // множитель 0 - вклад нулевой
    }
    // Гейт демпфера момента: не дать шагу развернуть угл.скорость вдоль оси суммарного момента.
    {
        Vector3 tq0       = (s.mAeroMoment + s.mFrictionTorqueAccum) + accumVec;
        s.mTorqueAccum    = tq0;
        axisVec           = tq0;
        Vector3 dir       = axisVec.Normalized();
        Vector3 sum1      = (s.mSuspTorqueAccum + s.mLongTorqueAccum) + ringTq1;
        Vector3 pred      = s.mWorldAngVel + sum1 * s.mSubstepDtAng;
        float predAlong   = pred.Dot(dir);
        Vector3 predAxial = dir * predAlong;
        Vector3 res;
        if (!(axisVec.DotD(predAxial) > 0.0)) {
            Vector3 nxt = predAxial + axisVec * s.mSubstepDtAng; // ScalarScale + ScalarSum
            if (!(nxt.DotD(predAxial) >= 0.0)) {
                float invNegDt = -1.0f / s.mSubstepDtAng;
                res            = predAxial * invNegDt;
            } else {
                res = axisVec;
            }
        } else {
            res = gZeroVector;
        }
        s.mTorqueAccum = res;
        s.mTorqueAccum = s.mTorqueAccum + s.mTorqueSnapshot;
        Vector3 sum2   = (s.mSuspTorqueAccum + s.mLongTorqueAccum) + ringTq1;
        s.mNetTorque   = sum2 + s.mTorqueAccum;
    }

    // ------------------------------------------------------------------
    // S6: интеграция скоростей + счётчик итераций.
    // ------------------------------------------------------------------
    if (mCabState.mHitchMode == CarVCabState::kHitchNone) {
        Vector3 linAccel = s.mNetForce / m_fMass;
        Vector3 angAccel = s.mNetTorque / mAngScale;
        IntegrateSolverVelocity(&linAccel, &angAccel);
    }
    int next       = s.mIterCounter + 1;
    s.mIterCounter = next;
    return (next <= s.mSubstepCount) ? 1 : 0;
}

// 0x4FEFB0 - стейт-машина mSolverPhaseCounter одного вызова физики.
int CarVBase::RunPhysicsStep() {
    if (mCabState.mSkipPhysicsOnce) {
        mCabState.mSkipPhysicsOnce = 0;
        return 0;
    }
    if (!gSubstepSolverEnabled || mVehinState <= kVehinStateSimple) {
        run1();
        mSolverPhaseCounter = 0;
        return 0;
    }
    if (mSolverPhaseCounter == 0) {
        int r                            = IntegrateStep();
        mSolverState.mSolverPhase0Result = r;
        if (r == -1) {
            return 0; // счётчик остаётся 0 - следующий вызов повторит IntegrateStep
        }
        if (r != 0) {
            SetupSolverState(1);
        }
        return ++mSolverPhaseCounter;
    }
    if (mSolverPhaseCounter < 0) {
        form_position1(1);
        FinalizeStep();
        mSolverPhaseCounter = 0;
        return 0;
    }
    if (mSolverState.mSolverPhase0Result) {
        if (SolverIterationDispatch()) {
            return ++mSolverPhaseCounter;
        }
        mSolverPhaseCounter = -1;
        return -1; // != 0: цикл суб-шагов продолжится, следующий вызов финализирует
    }
    // phase0Result == 0 (IntegrateStep вернул 0, SetupSolverState не звался):
    // укладка позы без итераций солвера.
    mLocalAngAccel = gZeroVector;
    Matrix pose;
    CalcTippingPoseMatrix(&pose);
    mMatrix    = pose;
    mInvMatrix = mMatrix.GetInverse();
    // rotVel в локаль.
    mAngVelocityLocal = mInvMatrix.TransformDir(mRotationVelocity) / mAngScale;
    CalcWheelWeights();
    for (int i = 0; i < mWheelsCount; ++i) {
        if (mWheelAirborne[i]) {
            mWheelLoad[i] = 0.0f;
        } else {
            mWheelLoad[i] = (float)((double)mWheelWeights[i] * m_fMass * 10.0);
        }
    }
    mSolverPhaseCounter = 0; // дважды: до и после FinalizeStep
    FinalizeStep();
    mSolverPhaseCounter = 0;
    return 0;
}

// 0x4FEF70 - обёртка кадра: skip-гейт + fixed-timestep цикл суб-шагов.
void CarVBase::Run() {
    int skip          = mCabState.mSkipPhysicsOnce;
    mPhysicsSkipLatch = skip; // защёлкивается и при 0, и при 1
    if (skip) {
        mCabState.mSkipPhysicsOnce = 0;
        return;
    }
    while (RunPhysicsStep() != 0) {
    }
}

// 0x4EED10. Три и пять колёс - готовые формулы. Иначе, с записью в лог, - баланс
// моментов по трём опорам в плоскости, повёрнутой так, что dir становится
// вертикалью; заполнена только опора седла, две другие остаются нулевыми.
float CarVBase::GetSemiTrailerSaddleLoad(const Vector3* dir) {
    Vector3 support[3];
    Vector3 local[3];
    const Vector3 planePoint = gZeroVector;
    const Vector3 n          = dir->Normalized();
    local[0]                 = mCabState.mBodyMatrixInv.TransformPoint(gTechData[mTechId].mTopSaddle);
    if (mWheelsCount == 3) {
        const double y0 = mWheelBasePos[0].y;
        return (float)(y0 * m_fMass * 9.8f / (y0 - local[0].y));
    }
    if (mWheelsCount == 5) {
        const double front = (double)mWheelBasePos[0].y + mWheelBasePos[2].y;
        return (float)(front * (1.0 / (front - ((double)mWheelBasePos[4].y + mWheelBasePos[4].y))) * m_fMass * 9.8);
    }

    char text[200];
    std::sprintf(text, "_Car_V::getSemiTrailerSaddleLoad():\n NUM_W==%d %s", mWheelsCount - 1, " but not 1 or 3");
    WriteLogError(text);

    // Аргумент asin без клампа, в double
    const Vector3 axis   = gWorldUp.Cross(n);
    const float angle    = (float)std::asin(axis.Length());
    const Matrix toPlane = Matrix::RotationAboutAxis(gZeroVector.x, gZeroVector.y, gZeroVector.z, axis, angle).GetInverse();
    for (int32 i = 0; i < 3; ++i) {
        local[i]   = ProjectPointOntoPlane(planePoint, n, local[i]);
        support[i] = toPlane.TransformDir(local[i]);
    }

    const float x0     = support[0].x;
    const float y0     = support[0].y;
    const float x1     = support[1].x;
    const float y1     = support[1].y;
    const float x2     = support[2].x;
    const float y2     = support[2].y;
    const float dy1    = y0 - y1;
    const float dx2    = x0 - x2;
    const double dx1   = (double)x0 - x1;
    const float dy2    = y0 - y2;
    const double det   = (double)dx2 * dy1 - (double)dy2 * dx1;
    const float noLoad = 0.0f;
    float result       = 0.0f;
    if (std::fabs(det) > 0.0001) {
        const float load1 = (float)(((double)y0 * x1 - (double)x0 * y1) * m_fMass * -9.8f / det);
        double load2;
        if (std::fabs(dx1) > 0.0001) {
            load2 = -(((double)dx2 * load1 - (double)x0 * m_fMass * -9.8f) / dx1);
        } else if (std::fabs((double)y1 - y0) > 0.0001) {
            load2 = -(((double)dy2 * load1 - (double)y0 * m_fMass * -9.8f) / dy1);
        } else {
            WriteLogError("getSemiTrailerLoad():r1==r2.(0)");
            load2 = noLoad;
        }
        result = (float)(((double)m_fMass * 9.8f - load2) - load1);
        return result;
    }
    if (!(std::fabs(dx1) >= 0.0001) && !(std::fabs(dy1) >= 0.0001)) {
        WriteLogError("getSemiTrailerLoad():r1==r2.(1)");
        return result;
    }
    if (!(std::fabs(dx2) >= 0.0001) && !(std::fabs(dy2) >= 0.0001)) {
        WriteLogError("getSemiTrailerLoad():r1==r3");
        return result;
    }
    if (!(std::fabs(dx1) >= 0.0001) && !(std::fabs((double)x1 - x2) >= 0.0001)) {
        WriteLogError("getSemiTrailerLoad():r1x==r2x==r3x");
        return result;
    }
    if (!(std::fabs(dy1) >= 0.0001) && !(std::fabs((double)y1 - y2) >= 0.0001)) {
        WriteLogError("getSemiTrailerLoad():r1y==r2y==r3y");
    }
    return result;
}

// 0x4F1EB0. Компоненты w читаются из уже записанной копии mRotationVelocity.
void CarVBase::SetWorldAngularVelocity(const Vector3* worldAngVel) {
    mRotationVelocity = *worldAngVel;
    mAngVelocityLocal = mInvMatrix.TransformDir(mRotationVelocity) / mAngScale;
    ApplyRotVelocities();
}

// 0x4FAE40 - суб-шаг предиктора при взведённом mSaddleOverload.
void CarVBase::RunSaddleOverloadSubstep(float dt) {
    // --- рабочее состояние суб-шага из снимков прошлого ---
    mSolverState.mPoseWheel0     = gIdentityMatrix;
    mSolverState.mInvPoseWheel0  = gIdentityMatrix;
    mSolverState.mLinVelocity    = mPrevVelocity;
    mSolverState.mWorkingInvPose = mPrevInvMatrix;
    mSolverState.mWorkingPose    = mPrevMatrix;

    // Аккумулятор силы стартует масса-взвешенной опорой седла, аккумулятор момента -
    // gZeroVector.
    Vector3 forceAcc  = saddleMassCoeff;
    Vector3 torqueAcc = gZeroVector;

    // --- внешние точечные силы (сила + момент); счётчик перечитывается каждую итерацию ---
    for (int32 i = 0; i < mCabState.mExtForceCount; ++i) {
        const Vector3& pPos = mCabState.mExtForcePoints[i];
        const Vector3& pVel = mCabState.mExtForces[i];
        const Vector3& pCol = mCabState.mExtDampForces[i];

        forceAcc += pCol + pVel;
        // Момент: cross(mExtForcePoints[i], сила в кадре рабочей обратной позы)
        torqueAcc += pPos.Cross(mSolverState.mWorkingInvPose.TransformDir(pVel));
    }

    // --- внешние моменты ---
    for (int32 i = 0; i < mCabState.mExtTorqueCount; ++i) {
        torqueAcc += mCabState.mExtTorques[i] + mCabState.mExtDampTorques[i]; // тот же аккумулятор момента
    }

    // --- линейная скорость ---
    const float invMassDt = (float)((double)dt / (double)m_fMass);
    mSolverState.mLinVelocity += forceAcc * invMassDt;

    // --- mWorldAngVel = обратная поза * mRotationVelocity + момент*dt
    mSolverState.mWorldAngVel = mSolverState.mWorkingInvPose.TransformDir(mRotationVelocity);
    mSolverState.mWorldAngVel += torqueAcc * dt;
    mSolverState.mLocalAngVel = mSolverState.mWorldAngVel / mAngScale;

    // --- mRotVelocity = рабочая поза * mWorldAngVel ---
    mSolverState.mRotVelocity = mSolverState.mWorkingPose.TransformDir(mSolverState.mWorldAngVel);

    // --- середина интервала по угловой скорости ---
    const Vector3 midAngVel = mSolverState.mLocalAngVel - mSolverState.mAngVelDelta * 0.5f;

    // --- инкрементальный поворот суб-шага: ось - немасштабированная midAngVel, угол -
    //     длина той же величины, умноженной на dt. Точка поворота - gZeroVector.
    const Vector3 scaledAngVel  = midAngVel * dt;
    const float rotAngle        = (float)scaledAngVel.Length();
    mSolverState.mIncrRotMatrix = Matrix::RotationAboutAxis(
        gZeroVector.x, gZeroVector.y, gZeroVector.z, midAngVel, rotAngle);

    // --- продвижение рабочей позы и её инверсия ---
    const Vector3 dpos               = mSolverState.mLinVelocity * dt;
    const Matrix step                = Matrix::Translation(dpos.x, dpos.y, dpos.z);
    mSolverState.mWorkingPoseScratch = mSolverState.mWorkingPose;
    mSolverState.mWorkingPose =
        (mSolverState.mIncrRotMatrix * mSolverState.mWorkingPoseScratch) * step;
    mSolverState.mWorkingInvPose = mSolverState.mWorkingPose.GetInverse();

    // --- производные от новой обратной позы ---
    mSolverState.mMovingZLocal = mSolverState.mWorkingInvPose.TransformDir(mMovingZVector);
    mSolverState.mWorldAngVel  = mSolverState.mWorkingInvPose.TransformDir(mSolverState.mRotVelocity);
    mSolverState.mLocalAngVel  = mSolverState.mWorldAngVel / mAngScale;
    mSolverState.mAngVelDelta  = gZeroVector;

    // --- коммит скоростей, позы и комнаты ---
    SetVelocity(&mSolverState.mLinVelocity);
    SetWorldAngularVelocity(&mSolverState.mRotVelocity);
    mMatrix = mSolverState.mWorkingPose;

    // Гейт - любой ненулевой результат, а не только бит 2
    ColPoint cp;
    if (ProbeSegmentForRoom(mRoomHint, &mPrevMatrix.pos, &mMatrix.pos, &cp) != 0) {
        mPoseRoot = cp.mRoomBlock;
    }
    ReorthonormalizePose();
    ApplyVelocities();
    ApplyRotVelocities();
}
