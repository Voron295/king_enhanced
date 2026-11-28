#include "game/vehicle/Tractor.h"

#include "core/GameClock.h"
#include "core/Log.h"
#include "game/ai/Player.h"
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockBase.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRoom.h"
#include "game/items/ItemNode.h"
#include "game/items/MovingBox.h"
#include "game/vehicle/CarShowOverlay.h"
#include "game/vehicle/Trailer.h"
#include "game/vehicle/VehicleFrame.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/VehicleGuilt.h"
#include "game/vehicle/VehicleList.h"
#include "game/vehicle/VehicleRunTrace.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/tech/TechData.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"
#include "ui/menu/MenuControls.h"
#include "ui/menu/MenuHost.h"

#include <cmath>
#include <cstring>

// Тела переопределённых виртуалов тягачёвой ветки

// Инструментарий тела Tractor::RunTractorTick

namespace {

// Верхнее седло полуприцепа, сдвинутое вперёд на mShiftSaddle тягача.
inline Vector3 ShiftedTopSaddle(const TechData& techT, const TechData& techS) {
    return gWorldFront * techT.mShiftSaddle + techS.mTopSaddle;
}

} // namespace

// Смещения, на которые опираются тела этого файла
static_assert(offsetof(TechData, mLowSaddle) == 0x7D0, "TechData::mLowSaddle (0x55DE10)");
static_assert(offsetof(TechData, mTopSaddle) == 0x7DC, "TechData::mTopSaddle (0x55DE10)");
static_assert(offsetof(TechData, mShiftSaddle) == 0x800, "TechData::mShiftSaddle (0x55DE10)");

// Уставки UnTangleSemiTrailer. Писателей нет: первые три - константы (3pi/4, 10 градусов, 0.5), последние две
// остаются нулями, то есть демпфирование выключено, а блок доворота по крену недостижим
static const float gUntangleYawLimit     = 2.3561945f;  // 0x67A4B0
static const float gUntangleRollLimit    = 0.17453292f; // 0x67A4B4
static const float gUntangleYawInertiaK  = 0.5f;        // 0x67A4B8
static const float gUntangleDamping      = 0.0f;        // 0x6EF2EC
static const int32 gUntangleRollAssistOn = 0;           // 0x6EF2F0

// 0x55B680. Обе матрицы - in/out (локальные копии поз вызывателя). Сначала относительные углы пары в системе каждой
// машины: 1 - сложилась безнадёжно (рыскание > 3pi/4, тангаж или крен > pi/4), 0 без правок - углы в пределах уставок.
// Иначе рыскание, взвешенное массами, сверх 3pi/4 снимается поворотом обеих машин вокруг их седловых точек по общей
// вертикали, а скорости раскладываются вдоль этой оси относительно центра масс пары
int32 Tractor::UnTangleSemiTrailer(Matrix* tractorPose, Matrix* trailerPose) {
    Trailer* const trailer = mTrailer;

    const Matrix tractorInv = tractorPose->GetInverse();
    Matrix rel              = *trailerPose * tractorInv;
    rel.pos                 = gZeroVector;
    double px;
    double py;
    double pz;
    double rx;
    double ry;
    double rz;
    rel.GetPosAndRot(&px, &py, &pz, &rx, &ry, &rz);
    rx = WrapAnglePi((float)rx); // "UnTangleSemiTrailer#1"
    ry = WrapAnglePi((float)ry); // "#2"
    rz = WrapAnglePi((float)rz); // "#3"

    static const float sYawLimitSin = (float)std::fabs(std::sin((double)gUntangleYawLimit));
    static const float sYawLimitCos = (float)std::fabs(std::cos((double)gUntangleYawLimit));

    const double absRx = std::fabs(rx);
    if (absRx > 2.356194490192345) {
        return 1;
    }
    if (std::fabs(ry) > 0.7853981633974483) {
        return 1;
    }
    const double absRz = std::fabs(rz);
    if (absRz > 0.7853981633974483) {
        return 1;
    }
    if (gUntangleYawLimit > absRx && !(absRz >= gUntangleRollLimit)) {
        return 0;
    }

    const Matrix trailerInv = trailerPose->GetInverse();
    Matrix rel2             = *tractorPose * trailerInv;
    rel2.pos                = gZeroVector;
    double rx2;
    double ry2;
    double rz2;
    rel2.GetPosAndRot(&px, &py, &pz, &rx2, &ry2, &rz2);
    rx2 = WrapAnglePi((float)rx2); // "#4"
    ry2 = WrapAnglePi((float)ry2); // "#5"
    rz2 = WrapAnglePi((float)rz2); // "#6"

    const double absRx2 = std::fabs(rx2);
    if (absRx2 > 2.356194490192345) {
        return 1;
    }
    if (std::fabs(ry2) > 0.7853981633974483) {
        return 1;
    }
    const double absRz2 = std::fabs(rz2);
    if (absRz2 > 0.7853981633974483) {
        return 1;
    }
    // В отличие от первой пары, рыскание тоже "не >="
    if (!(absRx2 >= gUntangleYawLimit) && !(absRz2 >= gUntangleRollLimit)) {
        return 0;
    }

    MovingBox* const task        = GetTask();
    MovingBox* const trailerTask = trailer->GetTask();
    const TechData& techT        = gTechData[mTechId];
    const TechData& techS        = gTechData[trailer->mTechId];

    // Седловые точки в системах кузовов.
    const Vector3 pivotT = task->mBodyMatrixInv.TransformPoint(techT.mLowSaddle);
    const Vector3 pivotS = trailerTask->mBodyMatrixInv.TransformPoint(ShiftedTopSaddle(techT, techS));

    const float massT     = task->mBoxMass;
    const float massS     = trailerTask->mBoxMass;
    const double massSumD = (double)massS + massT;
    const float massSum   = (float)massSumD;
    const float invMass   = (float)(1.0 / massSumD);
    Matrix rotT;
    Matrix rotS;
    Matrix rollS;
    float yawMix = (float)(((double)massT * rx - (double)massS * rx2) * invMass);

    if (absRx2 > gUntangleYawLimit && !(gUntangleYawLimit >= std::fabs(yawMix))) {
        // NaN получает отрицательный предел
        const float limit = (yawMix > 0.0f) ? gUntangleYawLimit : -gUntangleYawLimit;
        yawMix            = (float)((double)yawMix - limit);

        // Общая вертикаль - мировая up в системах обеих поз, взвешенная массами.
        Vector3 axis = (tractorPose->TransformDir(gWorldUp) * massT + trailerPose->TransformDir(gWorldUp) * massS) * invMass;
        axis.Normalize();

        Vector3 inertia = trailerTask->mBoxInertia + task->mBoxInertia;

        const Vector3 axisT = tractorInv.TransformDir(axis);
        const Vector3 axisS = trailerInv.TransformDir(axis);

        // Угол тягача - от неокруглённого шага, угол полуприцепа - от шага, уже округлённого до float
        const double yawStep = (double)yawMix * invMass;
        yawMix               = (float)yawStep;
        const float angleT   = (float)(yawStep * massS * 1.1);
        rotT                 = Matrix::RotationAboutAxis(pivotT.x, pivotT.y, pivotT.z, axisT, angleT);
        const float angleS   = (float)(-((double)yawMix * massT) * 1.1);
        rotS                 = Matrix::RotationAboutAxis(pivotS.x, pivotS.y, pivotS.z, axisS, angleS);

        // Момент инерции пары по рысканию - прямоугольник габаритов: суммы
        // полуразмеров обеих машин, растянутые на (1 + |sin|/|cos| предела) / 2.
        const double halfW = ((double)techT.mBodyHalfWidth + techS.mBodyHalfWidth) * ((double)sYawLimitSin + 1.0) * 0.5;
        const double halfL = ((double)techT.mBodyHalfLength + techS.mBodyHalfLength) * ((double)sYawLimitCos + 1.0) * 0.5;
        inertia.z          = (float)((halfL * halfL + halfW * halfW) * massSum * (double)0.083333336f * gUntangleYawInertiaK);

        // Линейные скорости: вдоль оси остаётся проекция относительно центра
        // масс, поперечная часть гасится множителем демпфирования.
        Vector3 velT;
        Vector3 velS;
        mCarData->GetSolverLinVelocity(&velT);
        trailer->mCarData->GetSolverLinVelocity(&velS);
        const Vector3 momS  = velS * massS;
        const Vector3 momT  = velT * massT;
        const Vector3 velCM = (momT + momS) * invMass;
        const Vector3 dvT   = velT - velCM;
        const Vector3 dvS   = velS - velCM;

        const Vector3 projT = axis * dvT.Dot(axis);
        const Vector3 perpT = dvT - projT;
        const Vector3 projS = axis * dvS.Dot(axis);
        const Vector3 perpS = dvS - projS;

        // Угловые: в локалях машин относительно общей угловой скорости пары;
        // вдоль оси гасится, поперёк остаётся.
        Vector3 rotVelT;
        Vector3 rotVelS;
        mCarData->GetSolverRotVelocity(&rotVelT);
        trailer->mCarData->GetSolverRotVelocity(&rotVelS);
        const Vector3 rotVelSum = rotVelS + rotVelT;
        Vector3 localT;
        Vector3 localS;
        mCarData->GetSolverLocalAngVel(&localT);
        trailer->mCarData->GetSolverLocalAngVel(&localS);

        const Vector3 wCmT = tractorInv.TransformDir(rotVelSum) / inertia;
        const Vector3 wCmS = trailerInv.TransformDir(rotVelSum) / inertia;
        const Vector3 dwT  = localT - wCmT;
        const Vector3 dwS  = localS - wCmS;

        const Vector3 projWT = axisT * dwT.Dot(axisT);
        const Vector3 perpWT = dwT - projWT;
        const float dws      = dwS.Dot(axisS);
        const Vector3 projWS = axisS * dws;
        const Vector3 perpWS = dwS - projWS;

        const float k       = gUntangleDamping;
        const Vector3 newVT = (projT - perpT * k) + velCM;
        const Vector3 newVS = (projS - perpS * k) + velCM;
        const Vector3 newWT = (perpWT - projWT * k) + wCmT;
        const Vector3 newWS = (perpWS - projWS * k) + wCmS;
        mCarData->SetSolverLinVelocity(newVT.x, newVT.y, newVT.z);
        trailer->mCarData->SetSolverLinVelocity(newVS.x, newVS.y, newVS.z);
        mCarData->SetSolverLocalAngVel(newWT.x, newWT.y, newWT.z);
        trailer->mCarData->SetSolverLocalAngVel(newWS.x, newWS.y, newWS.z);
    }

    // Доворот полуприцепа по крену - за гейтом, который никто не взводит.
    if (gUntangleRollAssistOn != 0) {
        const float half = (float)((rz - rz2) * 0.5);
        Vector3 w;
        trailer->mCarData->GetSolverLocalAngVel(&w);
        const double lim     = gUntangleRollLimit * 0.5;
        const float limF     = (float)lim;
        const double absHalf = std::fabs((double)half);
        if (!(gUntangleRollLimit >= absHalf)) {
            const float angle = (float)(-(double)half * 0.5);
            rollS             = Matrix::RotationY(angle);
            if (!((double)w.y * angle >= 0.0f)) {
                w.y = (float)((double)w.y * -0.1);
                trailer->mCarData->SetSolverLocalAngVel(w.x, w.y, w.z);
            }
        } else if (absHalf > lim) {
            const float angle = (float)(((absHalf - limF) * -(double)half) / ((double)gUntangleRollLimit - limF));
            rollS             = Matrix::RotationY(angle);
        }
        if ((double)w.y * half > 0.0f) {
            const double fade = 1.0 - absHalf * 1.5 / gUntangleRollLimit;
            float fadeF       = (float)fade;
            // по неокруглённому значению
            if (!(fade >= 0.0f)) {
                fadeF = 0.0f;
            }
            w.y = (float)(GetClampedFrameDt() * fadeF * w.y * 3.0);
            trailer->mCarData->SetSolverLocalAngVel(w.x, w.y, w.z);
        }
    }

    // Умножение на единичную матрицу слева сохранено
    const Matrix newTractorPose = (Matrix() * rotT) * *tractorPose;
    const Matrix newTrailerPose = (rollS * rotS) * *trailerPose;
    *tractorPose                = newTractorPose;
    *trailerPose                = newTrailerPose;
    return 0;
}

// Модель отклика: 0 - первая система, 1 - вторая, 2 - вторая без второго тела. Писателей нет, значение 1
static const int32 gTwoBodyResponseMode = 1; // 0x67A4A8

namespace {

// 0x5574C0 - импульсный отклик пары тел, связанных в точках armA/armB. Массы - по значению; rotVel - моменты импульса
// (угловую скорость дают обратные тензоры инерции); последние четыре аргумента - out. Вырожденная система
// (|det| < 0.001 или NaN) отдаёт входные скорости без изменений
void ComputeTwoBodyCollisionResponse(float massA, float massB, const Vector3* armA, const Vector3* armB, const Vector3* linVelA, const Vector3* linVelB, const Vector3* rotVelA, const Vector3* rotVelB, const Matrix* poseA, const Matrix* poseB, const Matrix* invPoseA, const Matrix* invPoseB, const Vector3* inertiaA, const Vector3* inertiaB, Vector3* outLinVelA, Vector3* outLinVelB, Vector3* outRotVelA, Vector3* outRotVelB) {
    const Matrix tensorA    = ScaleMatrixRows(*invPoseA, *inertiaA) * *poseA;
    const Matrix tensorB    = ScaleMatrixRows(*invPoseB, *inertiaB) * *poseB;
    const Matrix invTensorA = tensorA.GetInverse();
    const Matrix invTensorB = tensorB.GetInverse();

    // Матрицы векторного произведения на плечо: строки e_i x arm, pos = 0
    Matrix skewA;
    skewA.right = gWorldRight.Cross(*armA);
    skewA.front = gWorldFront.Cross(*armA);
    skewA.up    = gWorldUp.Cross(*armA);
    Matrix skewB;
    skewB.right = gWorldRight.Cross(*armB);
    skewB.front = gWorldFront.Cross(*armB);
    skewB.up    = gWorldUp.Cross(*armB);

    const Vector3 omegaA    = invTensorA.TransformDir(*rotVelA);
    const Vector3 omegaB    = invTensorB.TransformDir(*rotVelB);
    const Vector3 pointVelA = omegaA.Cross(*armA) + *linVelA;
    const Vector3 pointVelB = omegaB.Cross(*armB) + *linVelB;

    // Общая скорость точки связи
    const Vector3 pointMomentum = pointVelA * massA + pointVelB * massB;
    const float massSumF        = (float)((double)massA + massB);
    const Vector3 commonVel     = pointMomentum / massSumF;

    const Matrix coupling = (tensorA * invTensorB) * skewB;
    const Matrix system   = SubtractMatrixRows(ScaleMatrixRows(skewA, massA), ScaleMatrixRows(coupling, massB));
    if (!(std::fabs(system.Determinant3()) >= 0.001)) {
        *outLinVelA = *linVelA;
        *outLinVelB = *linVelB;
        *outRotVelA = *rotVelA;
        *outRotVelB = *rotVelB;
        return;
    }
    const Matrix invSystem = system.GetInverse();

    const Vector3 momentum    = *linVelA * massA + *linVelB * massB;
    const Vector3 angMomentum = *rotVelA + *rotVelB;

    // Модель 0
    const Vector3 omegaSumB = invTensorB.TransformDir(angMomentum);
    const Vector3 rhs0      = (commonVel * massSumF - momentum) - omegaSumB.Cross(*armB) * massB;
    const Vector3 rotA0     = invSystem.TransformDir(rhs0);
    const Vector3 omegaB0   = omegaSumB - invTensorB.TransformDir(tensorA.TransformDir(rotA0));
    const Vector3 linVelA0  = commonVel - rotA0.Cross(*armA);
    const Vector3 linVelB0  = commonVel - omegaB0.Cross(*armB);
    const Vector3 rotVelA0  = tensorA.TransformDir(rotA0);
    const Vector3 rotVelB0  = tensorB.TransformDir(omegaB0);

    // Модель 1: третий столбец системы заменён осью плеча A, третья компонента
    // правой части - проекцией угловой скорости A на неё
    const float invMassB    = (float)(1.0 / massB);
    const Vector3 armDirA   = armA->Normalized();
    Matrix system1          = SubtractMatrixRows(ScaleMatrixRows(skewA, (float)(invMassB * massA)), (tensorA * invTensorB) * skewB);
    system1.right.z         = armDirA.x;
    system1.front.z         = armDirA.y;
    system1.up.z            = armDirA.z;
    const Matrix invSystem1 = system1.GetInverse();

    const Vector3 linVelBEst = (momentum - commonVel * massA) * invMassB;
    Vector3 rhs1             = (commonVel - linVelBEst) - invTensorB.TransformDir(angMomentum).Cross(*armB);
    rhs1.z                   = omegaA.Dot(armDirA);
    const Vector3 rotA1      = invSystem1.TransformDir(rhs1);
    const Vector3 omegaB1    = invTensorB.TransformDir(angMomentum - tensorA.TransformDir(rotA1));
    const Vector3 linVelA1   = commonVel - rotA1.Cross(*armA);
    const Vector3 linVelB1   = (momentum - linVelA1 * massA) / massB;
    const Vector3 rotVelA1   = tensorA.TransformDir(rotA1);
    const Vector3 rotVelB1   = tensorB.TransformDir(omegaB1);

    if (gTwoBodyResponseMode == 2) {
        *outLinVelA = linVelA1;
        *outLinVelB = Vector3 {};
        *outRotVelA = rotVelA1;
        *outRotVelB = Vector3 {};
    } else if (gTwoBodyResponseMode == 1) {
        *outLinVelA = linVelA1;
        *outLinVelB = linVelB1;
        *outRotVelA = rotVelA1;
        *outRotVelB = rotVelB1;
    } else {
        *outLinVelA = linVelA0;
        *outLinVelB = linVelB0;
        *outRotVelA = rotVelA0;
        *outRotVelB = rotVelB0;
    }
}

} // namespace

// 0x6EF2E8 - целочисленный гейт блока двухтелового отклика в RunCoupledTrailerPhysics. Смысл не установлен
static int32 gDword6EF2E8 = 0;

// 0x55D110 - совместный цикл под-шагов пары: оба бокса проходят протокол слотов 21..33 MovingItem поочерёдно,
// а при контакте интегрируется только одна машина - с меньшим множителем шага, - временно получая суммарную массу
// и инерцию пары. Аргументы - флаги шага; слот 21 правит их на месте
void Tractor::Move(int32 flags, int32 trailerFlags) {
    MovingBox* const task        = GetTask();
    MovingBox* const trailerTask = mTrailer->GetTask();

    trailerTask->SetBoxMode(task->mBoxCollisionDetail);

    // dt округляется до float и уходит в слот 21 сырыми битами вместо int32
    const float frameDt = (float)GetClampedFrameDt();
    int32 dtBits;
    std::memcpy(&dtBits, &frameDt, sizeof(dtBits));
    const int ready  = task->PrepareStep(dtBits, &flags);
    const int readyS = trailerTask->PrepareStep(dtBits, &trailerFlags);

    if (ready != 0 && readyS != 0) {
        int32 out  = 0;
        int32 outS = 0;
        if (!task->BeginStep(flags, &out)) {
            WriteLogError("_VEH_Tractor::Move() : !MoveItem_1()");
        }
        if (!trailerTask->BeginStep(trailerFlags, &outS)) {
            WriteLogError("_VEH_Tractor::Move() : !semitr->MoveItem_1()");
        }

        int32 more  = 1;
        int32 moreS = 1;
        while (more != 0 || moreS != 0) {
            task->EndStep(&out);
            trailerTask->EndStep(&outS);
            task->SetNewM(1.0f);
            trailerTask->SetNewM(1.0f);
            task->MoveItem213(flags);
            trailerTask->MoveItem213(trailerFlags);

            const int32 contact  = task->mStepContactResult;
            const int32 contactS = trailerTask->mStepContactResult;
            if (contact == 0 && contactS == 0) {
                more  = task->MoveItem22(&out);
                moreS = trailerTask->MoveItem22(&outS);
                continue;
            }

            mIsSaddleAligning = 1;
            const float step  = !(trailerTask->mStepFraction >= task->mStepFraction) ? trailerTask->mStepFraction : task->mStepFraction;
            bool tractorSteps;
            if (contact != 0 && contactS != 0) {
                tractorSteps = !(task->mStepFraction >= trailerTask->mStepFraction);
            } else {
                tractorSteps = (contact != 0);
            }

            if (tractorSteps) {
                trailerTask->SetNewM(step);
                // Здесь владелец контакта проверяется по реестру, у полуприцепа ниже - только на ноль
                if (MovingItem::ValidateRegistryPtr(static_cast<MovingItem*>(task->mLastContact.mHitOwner))) {
                    task->mBoxMass    = trailerTask->mMass + task->mMass;
                    task->mBoxInertia = trailerTask->mInertia + task->mInertia;
                }
                task->MoveItem23(flags, step);
                task->mBoxMass    = task->mMass;
                task->mBoxInertia = task->mInertia;
                trailerTask->ComputeStepDelta();
                task->ApplySubStepImpulse(flags);
                more  = task->StepContinues();
                moreS = 0;
            } else {
                task->SetNewM(step);
                if (trailerTask->mLastContact.mHitOwner != nullptr) {
                    trailerTask->mBoxMass    = trailerTask->mMass + task->mMass;
                    trailerTask->mBoxInertia = trailerTask->mInertia + task->mInertia;
                }
                trailerTask->MoveItem23(trailerFlags, step);
                trailerTask->mBoxMass    = trailerTask->mMass;
                trailerTask->mBoxInertia = trailerTask->mInertia;
                task->ComputeStepDelta();
                trailerTask->ApplySubStepImpulse(trailerFlags);
                more  = 0;
                moreS = trailerTask->StepContinues();
            }
        }

        task->FinishStep(&out);
        trailerTask->FinishStep(&outS);
        task->mAltSel        = 0;
        trailerTask->mAltSel = 0;
    }

    if (task->mIsGuest != 0 || trailerTask->mIsGuest != 0) {
        WriteLogError("_VEH_Tractor::Move() :this and/or semitrailer are in slavemode");
    }

    // Слот 22 получает те же 4 байта флагов как float (тело их не читает).
    float flagsAsFloat;
    std::memcpy(&flagsAsFloat, &flags, sizeof(flagsAsFloat));
    task->Move3(flagsAsFloat);
    std::memcpy(&flagsAsFloat, &trailerFlags, sizeof(flagsAsFloat));
    trailerTask->Move3(flagsAsFloat);
}

// Пересечение боксов двух машин; результат != 0 запрещает расцепку. Глубина пишется float'ом в целочисленный
// слот вызывателя
static int32 VehicleBoxIntersect(MovingBox* a, MovingBox* b, int32* out) {
    return MovingBox::OverlapBoxesAtPose(a, b, reinterpret_cast<float*>(out));
}

// --- Жизненный цикл --------------------------------------------------------

// 0x558680 - конструктор тягача: поля сцепки, затем регистрация. Масс-данные тягач, в отличие от Truck/PassCar,
// не считает
Tractor::Tractor(TheGame* game, Car_V* cv, PlayerId playerId)
    : Vehicle(game, cv, playerId, 0) {
    mIsUncoupled = 1;
    VehiclePostConstructRegister(this, cv, playerId);
}

// 0x5588C0 - снять сцепку со стороны тягача
void Tractor::ReleaseTrailer() {
    mTrailer     = nullptr;
    mIsUncoupled = 1;

    mCarData->mCabState.mExtForces[0] = gZeroVector;

    GetTask()->mHitchPartner = 0;

    mCarData->ResetHitchState();
}

// 0x5587E0 - сцепить со стороны тягача
void Tractor::AttachTrailer(Trailer* trailer) {
    mIsUncoupled             = 0;
    mTrailer                 = trailer;
    GetTask()->mHitchPartner = trailer ? trailer->GetTask() : nullptr;

    Vector3 negUp = -gWorldUp;
    // Нагрузка округляется до float
    const float saddleLoad = mTrailer->mCarData->GetSemiTrailerSaddleLoad(&negUp);
    mCarData->SetSaddleAxleLoadMode(saddleLoad);

    mHitchState                      = kHitchPulling;
    mCarData->mCabState.mTrailerMass = mTrailer->GetTask()->mBoxMass;
    mIsSaddleAligning                = 0;
}

// 0x55EF90 - годится ли пара для сцепки. 0 - да; иначе код отказа: 1 нет машины, 2 не тягач/не полуприцеп,
// 3 нет физики, 4 тягач уже сцеплен, 5 седловые точки дальше 10 м, 6 разница высот сёдел > 0.3, 7 машины
// развёрнуты друг к другу больше чем на ~78 градусов
int32 Tractor::CheckCouplingFit(Vehicle* tractor, Vehicle* trailer) {
    if (trailer == nullptr || tractor == nullptr) {
        return 1;
    }
    if (tractor->GetTowRole() != Vehicle::kTowTractor || trailer->GetTowRole() != Vehicle::kTowTrailer) {
        return 2;
    }
    if (trailer->mCarData == nullptr || tractor->mCarData == nullptr) {
        return 3;
    }
    if (static_cast<Tractor*>(tractor)->mTrailer != nullptr) {
        return 4;
    }

    MovingBox* const task        = tractor->GetTask();
    MovingBox* const trailerTask = trailer->GetTask();
    const TechData& techT        = gTechData[tractor->mTechId];
    const TechData& techS        = gTechData[trailer->mTechId];

    // Все промежуточные точки - float
    const Vector3 lowBody  = task->mBodyMatrixInv.TransformPoint(techT.mLowSaddle);
    const Vector3 lowWorld = task->GetPosMatrix().TransformPoint(lowBody);
    const Vector3 topBody  = trailerTask->mBodyMatrixInv.TransformPoint(ShiftedTopSaddle(techT, techS));
    const Vector3 topWorld = trailerTask->GetPosMatrix().TransformPoint(topBody);
    const Vector3 miss     = lowWorld - topWorld;
    if (miss.DotD(miss) > 100.0f) {
        return 5;
    }

    const float topZ  = (float)(trailerTask->mBodyMatrixInv.TransformPoint(techS.mTopSaddle).z - trailer->mSupportPoint.z);
    const double lowZ = (double)task->mBodyMatrixInv.TransformPoint(techT.mLowSaddle).z - tractor->mSupportPoint.z;
    if (std::fabs(topZ - lowZ) > 0.3) {
        return 6;
    }

    const Vector3 frontT = task->GetPosMatrix().TransformDir(gWorldFront);
    const Vector3 frontS = trailerTask->GetPosMatrix().TransformDir(gWorldFront);
    if (!(frontT.DotD(frontS) >= 0.2)) {
        return 7;
    }
    return 0;
}

// 0x55F580 - сцепить пару: повторная проверка CheckCouplingFit, взаимные ссылки, при крене полуприцепа
// (up.z < 0.7) выровнять его по курсу, при place посадить его седлом на седло тягача с нулевыми скоростями,
// обеим машинам vehin-состояние 3. Возврат 1 - сцеплено, 0 - проверка не прошла
int32 Tractor::CoupleSemiTrailer(Vehicle* tractorVeh, Vehicle* trailerVeh, int32 place) {
    if (CheckCouplingFit(tractorVeh, trailerVeh) != 0) {
        return 0;
    }
    Tractor* const tractor       = static_cast<Tractor*>(tractorVeh);
    Trailer* const trailer       = static_cast<Trailer*>(trailerVeh);
    MovingBox* const task        = tractor->GetTask();
    MovingBox* const trailerTask = trailer->GetTask();

    trailer->AttachTractor(tractor);
    tractor->AttachTrailer(trailer);

    const TechData& techT = gTechData[tractor->mTechId];
    const Vector3 lowBody = task->mBodyMatrixInv.TransformPoint(techT.mLowSaddle);

    const TechData& techS = gTechData[trailer->mTechId];
    const Vector3 topBody = trailerTask->mBodyMatrixInv.TransformPoint(ShiftedTopSaddle(techT, techS));

    const Matrix tractorPose = task->GetPosMatrix();
    Matrix trailerPose       = trailerTask->GetPosMatrix();

    if (!(trailerPose.up.z >= 0.7)) {
        const Vector3 front = trailerPose.TransformDir(gWorldFront);
        // asin без клампа
        const float pitch = (float)std::asin((double)trailerPose.front.z);
        double px;
        double py;
        double pz;
        double rx;
        double ry;
        double rz;
        trailerPose.GetPosAndRot(&px, &py, &pz, &rx, &ry, &rz);
        trailerPose = Matrix::FromPosAndRot(px, py, pz, -std::atan2((double)front.x, (double)front.y), pitch, 0.0);
        trailer->DistributePoseNoCarData(trailerTask->GetBlock(), &trailerPose);
    }

    if (place != 0) {
        const Vector3 lowWorld = tractorPose.TransformPoint(lowBody);
        const Vector3 topWorld = trailerPose.TransformPoint(topBody);
        const Vector3 delta    = lowWorld - topWorld;
        Matrix newPose         = trailerPose * Matrix::Translation(delta.x, delta.y, delta.z);

        BlockBase* room = ResolveRoomForBoxSegment(
            static_cast<BlockContainer*>(trailerTask->GetBlock()), &trailerPose.pos, &newPose.pos);
        if (room == nullptr) {
            room = trailerTask->GetBlock();
            trailerTask->CreateNode(1);
        }
        trailer->DistributePoseNoCarData(room, &newPose);
        trailerTask->SetIW(&gZeroVector, nullptr);
        trailerTask->SetV(&gZeroVector, nullptr);
    }

    tractor->mCarData->SetVehinStateRaw(CarVBase::kVehinStateSolver);
    trailer->mCarData->SetVehinStateRaw(CarVBase::kVehinStateSolver);
    // Словные копии флагов ввода
    trailer->mCarData->mCabState.mAnalogPedals   = tractor->mCarData->mCabState.mAnalogPedals;
    trailer->mCarData->mCabState.mAnalogSteering = tractor->mCarData->mCabState.mAnalogSteering;
    return 1;
}

// 0x55F470 - подцепить к тягачу первый подходящий полуприцеп из списка машин. 0 - сцепили (результат
// CoupleSemiTrailer не проверяется), иначе код отказа: 1-4 по тягачу, 8 пустой список, либо код CheckCouplingFit
// последнего полуприцепа (1, если полуприцепов нет)
int32 Tractor::AttachSemiTrailer(Vehicle* tractor, int32 place) {
    if (tractor == nullptr) {
        return 1;
    }
    if (tractor->GetTowRole() != Vehicle::kTowTractor) {
        return 2;
    }
    if (tractor->mCarData == nullptr) {
        return 3;
    }
    if (static_cast<Tractor*>(tractor)->mTrailer != nullptr) {
        return 4;
    }
    if (gVehicleListHead == nullptr) {
        return 8;
    }

    int32 result     = 1;
    Vehicle* trailer = nullptr;
    for (ListItem* link = gVehicleListHead; link; link = link->mNext) {
        Vehicle* const veh = VehicleFromLink(link);
        if (veh->GetTowRole() == Vehicle::kTowTrailer) {
            result = CheckCouplingFit(tractor, veh);
            if (result == 0) {
                trailer = veh;
                break;
            }
        }
    }
    if (trailer == nullptr) {
        return result;
    }

    if (trailer->mCarData->mSaddleOverload != 0) {
        trailer->mCarData->LevelPoseForCoupling();
        trailer->mCarData->Run();
        trailer->UpdateEnvAndLights();
    }
    CoupleSemiTrailer(tractor, trailer, place);
    return 0;
}

// 0x4D26A0 - деструктор: та же дерегистрация, что у Truck, затем расцепка полуприцепа
Tractor::~Tractor() {
    VehiclePreDestructUnregister(this);
    if (mTrailer) {
        mTrailer->ReleaseTractor();
    }
    mTrailer = nullptr;
}

// --- Главная ветка ---

// 0x604060 - слот 1
int Tractor::GetTowRole() {
    return kTowTractor;
}

// Зеркала семейства износа - слоты 2..17, 20 и 21. Вызов себя квалифицирован (Vehicle::X), иначе рекурсия;
// вызов полуприцепа - виртуальный. У геттеров (слоты 9..15, 21) своё значение округляется до float до сложения
// со значением прицепа. Порядок: слоты 2..8 и 16 - сначала себя, слот 20 - сначала прицеп; слот 17 прицеп не
// опрашивает, слот 21 зовёт тело прицепа напрямую

// 0x55E1A0 - слот 2.
int Tractor::RestoreWearBody(float& budget) {
    int result = Vehicle::RestoreWearBody(budget);
    if (mTrailer) {
        result = mTrailer->RestoreWearBody(budget);
    }
    return result;
}
// 0x55E1D0 - слот 3.
int Tractor::RestoreWearSteering(float& budget) {
    int result = Vehicle::RestoreWearSteering(budget);
    if (mTrailer) {
        result = mTrailer->RestoreWearSteering(budget);
    }
    return result;
}
// 0x55E200 - слот 4.
int Tractor::RestoreWearWheels(float& budget) {
    int result = Vehicle::RestoreWearWheels(budget);
    if (mTrailer) {
        result = mTrailer->RestoreWearWheels(budget);
    }
    return result;
}
// 0x55E230 - слот 5
int Tractor::RestoreWearDrivetrain(float& budget) {
    int result = Vehicle::RestoreWearDrivetrain(budget);
    if (mTrailer) {
        result = mTrailer->RestoreWearDrivetrain(budget);
    }
    return result;
}
// 0x55E260 - слот 6.
int Tractor::RestoreWearDriveMode(float& budget) {
    int result = Vehicle::RestoreWearDriveMode(budget);
    if (mTrailer) {
        result = mTrailer->RestoreWearDriveMode(budget);
    }
    return result;
}
// 0x55E290 - слот 7.
int Tractor::RestoreWearEngine(float& budget) {
    int result = Vehicle::RestoreWearEngine(budget);
    if (mTrailer) {
        result = mTrailer->RestoreWearEngine(budget);
    }
    return result;
}
// 0x55E2C0 - слот 8.
int Tractor::RestoreWearAllZones(float& budget) {
    int result = Vehicle::RestoreWearAllZones(budget);
    if (mTrailer) {
        result = mTrailer->RestoreWearAllZones(budget);
    }
    return result;
}

// 0x55E2F0 - слот 9. Своё значение округляется до float до сложения
double Tractor::GetWearBody() {
    const float own = static_cast<float>(Vehicle::GetWearBody());
    if (mTrailer) {
        return mTrailer->GetWearBody() + own;
    }
    return own;
}
// 0x55E320 - слот 10.
double Tractor::GetWearSteering() {
    const float own = static_cast<float>(Vehicle::GetWearSteering());
    if (mTrailer) {
        return mTrailer->GetWearSteering() + own;
    }
    return own;
}
// 0x55E350 - слот 11.
double Tractor::GetWearWheels() {
    const float own = static_cast<float>(Vehicle::GetWearWheels());
    if (mTrailer) {
        return mTrailer->GetWearWheels() + own;
    }
    return own;
}
// 0x55E380 - слот 12.
double Tractor::GetWearDrivetrain() {
    const float own = static_cast<float>(Vehicle::GetWearDrivetrain());
    if (mTrailer) {
        return mTrailer->GetWearDrivetrain() + own;
    }
    return own;
}
// 0x55E3B0 - слот 13.
double Tractor::GetWearDriveMode() {
    const float own = static_cast<float>(Vehicle::GetWearDriveMode());
    if (mTrailer) {
        return mTrailer->GetWearDriveMode() + own;
    }
    return own;
}
// 0x55E3E0 - слот 14.
double Tractor::GetWearEngine() {
    const float own = static_cast<float>(Vehicle::GetWearEngine());
    if (mTrailer) {
        return mTrailer->GetWearEngine() + own;
    }
    return own;
}
// 0x55E410 - слот 15.
double Tractor::GetWearAllZones() {
    const float own = static_cast<float>(Vehicle::GetWearAllZones());
    if (mTrailer) {
        return mTrailer->GetWearAllZones() + own;
    }
    return own;
}

// 0x55E440 - слот 16: целочисленная сумма
int Tractor::GetTotalDamageLevel() {
    int total = Vehicle::GetTotalDamageLevel();
    if (mTrailer) {
        total += mTrailer->GetTotalDamageLevel();
    }
    return total;
}
// 0x55E470 - слот 17: полуприцеп не опрашивается
int Tractor::IsFrontDamaged() {
    return Vehicle::IsFrontDamaged();
}

// 0x55DE10 - слот 19: раздать позу себе, затем поставить полуприцеп на седло. Нижнее седло тягача переводится
// в систему его кузова, верхнее седло полуприцепа (плюс shiftSaddle тягача вдоль gWorldFront) - в систему кузова
// полуприцепа, и полуприцеп получает позу тягача, сдвинутую на разность этих двух кузовных точек: тогда его
// верхнее седло садится ровно на нижнее седло тягача
void Tractor::PlaceAtPose(void* room, const Matrix* pose, int32 mode) {
    if (mode == 2) {
        Vehicle::DistributePose(room, pose);
    } else {
        Vehicle::DistributePoseNoCarData(room, pose);
    }

    Trailer* const trailer = mTrailer;
    if (!trailer) {
        return;
    }

    MovingBox* const task        = GetTask();
    MovingBox* const trailerTask = trailer->GetTask();

    const Matrix tractorPose = task->GetPosMatrix();
    const Matrix trailerPose = trailerTask->GetPosMatrix();

    // --- нижнее седло тягача в системе его кузова ---
    const TechData& techT       = gTechData[mTechId];
    const Vector3 lowSaddleBody = task->mBodyMatrixInv.TransformPoint(techT.mLowSaddle);

    // --- верхнее седло полуприцепа в системе его кузова; shiftSaddle - у тягача, topSaddle - у полуприцепа ---
    const TechData& techS       = gTechData[trailer->mTechId];
    const Vector3 topSaddleBody = trailerTask->mBodyMatrixInv.TransformPoint(ShiftedTopSaddle(techT, techS));

    // --- разность кузовных точек ---
    const Vector3 delta = lowSaddleBody - topSaddleBody;

    // --- Translation(delta) * поза тягача ---
    // Не const: MovingItem::SetPoseSafe правит высоту на месте
    Matrix newPose = Matrix::Translation(delta.x, delta.y, delta.z) * tractorPose;

    // --- комната для отрезка "текущая поза полуприцепа -> новая" ---
    BlockBase* room2 = ResolveRoomForBoxSegment(
        static_cast<BlockContainer*>(trailerTask->GetBlock()), &trailerPose.pos, &newPose.pos);
    if (!room2) {
        room2 = trailerTask->GetBlock();
        // В ветке ошибки CreateNode зовётся у задачи тягача, хотя комната бралась у полуприцепа
        task->CreateNode(1);
    }
    trailer->DistributePoseNoCarData(room2, &newPose);
}
// 0x55E170 - слот 20: сперва прицеп, потом себя
void Tractor::RestoreAllWear(float fraction) {
    if (mTrailer) {
        mTrailer->RestoreAllWear(fraction);
    }
    Vehicle::RestoreAllWear(fraction);
}
// 0x55E480 - слот 21: тело полуприцепа зовётся напрямую, не через слот 21
double Tractor::GetTotalWear() {
    const float own = static_cast<float>(Vehicle::GetTotalWear());
    if (mTrailer) {
        return mTrailer->Vehicle::GetTotalWear() + own;
    }
    return own;
}

// 0x55E4B0 / 0x55E4E0 - слоты 23/24: сперва полуприцеп через vtable, потом своё тело напрямую
void Tractor::SetVelocity(Vector3* v) {
    if (mTrailer) {
        mTrailer->SetVelocity(v);
    }
    Vehicle::SetVelocity(v);
}
void Tractor::SetAngularVelocity(Vector3* w) {
    if (mTrailer) {
        mTrailer->SetAngularVelocity(w);
    }
    Vehicle::SetAngularVelocity(w);
}
// 0x55E510 / 0x55E530 - слоты 25/26: своё тело, затем тот же слот полуприцепа
void Tractor::LeaveCabView() {
    Vehicle::LeaveCabView();
    if (mTrailer) {
        mTrailer->LeaveCabView();
    }
}
void Tractor::EnterCabView() {
    Vehicle::EnterCabView();
    if (mTrailer) {
        mTrailer->EnterCabView();
    }
}
// 0x55E550 - слот 27: своё тело, затем слот 27 полуприцепа.
void Tractor::SetViewerAttached(int32 attached) {
    Vehicle::SetViewerAttached(attached);
    if (mTrailer) {
        mTrailer->SetViewerAttached(attached);
    }
}
// 0x55E590 - слот 28: своё тело, затем слот 28 полуприцепа
void Tractor::SetVehinStateRaw(int32 state) {
    Vehicle::SetVehinStateRaw(state);
    if (mTrailer) {
        mTrailer->SetVehinStateRaw(state);
    }
}

namespace {

// Хвост слотов 32/31/38/39/40 тягача: нагрузка на седло, снятая с Car_V полуприцепа по направлению -gWorldUp,
// кладётся добавочной осевой нагрузкой в Car_V тягача. Оба mCarData разыменовываются без проверки
void ApplySaddleAxleLoad(Tractor* tractor, Trailer* trailer) {
    Vector3 negUp = -gWorldUp;

    const float saddleLoad = trailer->mCarData->GetSemiTrailerSaddleLoad(&negUp);
    tractor->mCarData->SetExtraAxleLoad(saddleLoad);
}

} // namespace

// 0x55E660 - слот 31: слот 33 у себя, при непустом полуприцепе слот 31 у него, затем общий хвост нагрузки
// на седло. Оба вызова виртуальные. Возврат не читает никто
int Tractor::SetupMassData() {
    ClearCargoLoad();
    if (mTrailer == nullptr) {
        return 0;
    }
    mTrailer->SetupMassData();
    ApplySaddleAxleLoad(this, mTrailer);
    return 0;
}
// 0x55E5C0 - слот 32: тот же каркас на трёх float-аргументах, полуприцепу они передаются без изменений
void Tractor::SetMassData(float mass, float height, float square) {
    ClearCargoLoad();
    if (mTrailer == nullptr) {
        return;
    }
    mTrailer->SetMassData(mass, height, square);
    ApplySaddleAxleLoad(this, mTrailer);
}
// 0x55E6F0 - слот 33: сперва прицеп через vtable, потом своё тело напрямую
void Tractor::ClearCargoLoad() {
    if (mTrailer) {
        mTrailer->ClearCargoLoad();
    }
    Vehicle::ClearCargoLoad();
}

// Слоты 34..37 - то же значение у полуприцепа; своё значение не участвует. Без прицепа - 0.0f (у базы фолбэки
// слотов 34/35 - -1.0f)
float Tractor::GetCargoPickLoadCur() const {
    if (mTrailer) {
        return mTrailer->GetCargoPickLoadCur();
    }
    return 0.0f;
}
float Tractor::GetCargoVolumeCapacity() const {
    if (mTrailer) {
        return mTrailer->GetCargoVolumeCapacity();
    }
    return 0.0f;
}
float Tractor::GetCargoMass() const {
    if (mTrailer) {
        return mTrailer->GetCargoMass();
    }
    return 0.0f;
}
float Tractor::GetCargoVolume() const {
    if (mTrailer) {
        return mTrailer->GetCargoVolume();
    }
    return 0.0f;
}

// 0x55E790 / 0x55E840 - слоты 38/39. Перенос целиком отдаётся полуприцепу (виртуальный вызов), свой груз
// тягач не трогает
int32 Tractor::ApplyCargoTransfer(float* pA, float* pB) {
    if (mTrailer == nullptr) {
        return 0;
    }
    const int32 limited = mTrailer->ApplyCargoTransfer(pA, pB);
    ApplySaddleAxleLoad(this, mTrailer);
    return limited;
}
int32 Tractor::ApplyCargoTransferAdd(float* pA, float* pB) {
    if (mTrailer == nullptr) {
        return 0;
    }
    const int32 limited = mTrailer->ApplyCargoTransferAdd(pA, pB);
    ApplySaddleAxleLoad(this, mTrailer);
    return limited;
}
// 0x55E8F0 - слот 40
int32 Tractor::ApplyCargoUnloadFraction(float fraction, float* pB, float* pC) {
    if (mTrailer == nullptr) {
        return 0;
    }
    mTrailer->ApplyCargoUnloadFraction(fraction, pB, pC);
    ApplySaddleAxleLoad(this, mTrailer);
    return 0;
}
// 0x55E990 - слот 41: слот 36 полуприцепа, удвоенный
float Tractor::GetTrainCargoWeight() {
    if (mTrailer == nullptr) {
        return 0.0f;
    }
    const float own = mTrailer->GetCargoMass();
    return own + own;
}
// 0x55E9B0 / 0x55E9E0 / 0x55EA10 - слоты 42/43/44: последний бюджет половинится, уходит в свой слот 38/39/40
// через vtable, а остаток возвращается удвоенным
int32 Tractor::ApplyTrainCargoTransfer(float* pA, float* pB) {
    float half          = (float)((double)*pB * 0.5f);
    const int32 limited = ApplyCargoTransfer(pA, &half);
    *pB                 = half + half;
    return limited;
}
int32 Tractor::ApplyTrainCargoTransferAdd(float* pA, float* pB) {
    float half          = (float)((double)*pB * 0.5f);
    const int32 limited = ApplyCargoTransferAdd(pA, &half);
    *pB                 = half + half;
    return limited;
}
int32 Tractor::ApplyTrainCargoUnloadFraction(float fraction, float* pB, float* pC) {
    float half          = (float)((double)*pC * 0.5f);
    const int32 limited = ApplyCargoUnloadFraction(fraction, pB, &half);
    *pC                 = half + half;
    return limited;
}
// 0x55EA50 - слот 46: слот 46 полуприцепа
float Tractor::GetCargoReservedSnapshotValue() {
    if (mTrailer) {
        return mTrailer->GetCargoReservedSnapshotValue();
    }
    return 0.0f;
}

// --- Task-сторона ---

// 0x558920 - раздать полуприцепу водительский ввод тягача: восемь полей cab-состояния Car_V и два поля
// уровня Vehicle, а при взведённом автомате сцепки погасить газ полуприцепа. Оба mCarData разыменовываются
// без проверки
void Tractor::MirrorCabInputToTrailer() {
    if (mTrailer == nullptr) {
        return;
    }
    CarVCabState& dst       = mTrailer->mCarData->mCabState;
    const CarVCabState& src = mCarData->mCabState;

    dst.mUseRoomHint   = src.mUseRoomHint;
    dst.mBrakeInput    = src.mBrakeInput;
    dst.mThrottleInput = src.mThrottleInput;
    dst.mThrottleKey   = src.mThrottleKey;
    dst.mBrakeKey      = src.mBrakeKey;
    dst.mSeatMode      = src.mSeatMode;
    dst.mHandbrakeKey  = src.mHandbrakeKey;
    dst.mHandbrakeFsm  = src.mHandbrakeFsm;

    mTrailer->mIsReverseLightOn = mIsReverseLightOn;
    mTrailer->mIsMarkerLightsOn = mIsMarkerLightsOn;

    // Автомат сцепки взведён - тормоз полуприцепа отпущен.
    if (mHitchState != kHitchSeated) {
        dst.mBrakeKey   = 0;
        dst.mBrakeInput = 0.0f;
    }
}

// 0x55D5A0 - покадровый тик сцепки (Task-слот 5 тягача), "_VEH_Tractor::run()"

void Tractor::RunTractorTick() {
    MovingBox* const task = GetTask();

    // --- полуприцепа нет - обычный тик машины ---
    // Vehicle::Process квалифицирован, иначе рекурсия
    if (mTrailer == nullptr) {
        Vehicle::Process();
        mNetVehIn.mFlags &= ~NetVehIn::kFlagHasTrailerCoupled;
        return;
    }

    Trailer* const trailer = mTrailer;
    mNetVehIn.mFlags |= NetVehIn::kFlagHasTrailerCoupled;
    MirrorCabInputToTrailer();

    // stepValue служит трижды: код возврата ветки vehin (или единица), out-параметр пробы пересечения боксов,
    // out-параметр UpdateEnvStatusFlags полуприцепа. Начальная единица нужна: при mVehinState вне {1, 3} она доживает
    // до автомата сцепки и взводит его
    int32 stepValue = 1;

    // --- тройной гейт блока геометрии седла ---
    if (mIsSaddleAligning != 0 && task->mIsViewerAttached == 0 && mCarData->mVehinState == CarVBase::kVehinStateSimple) {
        // Нижнее седло тягача и верхнее седло полуприцепа (сдвиг mShiftSaddle - у тягача) в мире
        const TechData& techT        = gTechData[mTechId];
        const TechData& techS        = gTechData[trailer->mTechId];
        MovingBox* const trailerTask = static_cast<MovingBox*>(trailer);
        const Vector3 lowBody        = task->mBodyMatrixInv.TransformPoint(techT.mLowSaddle);
        const Vector3 topBody        = trailerTask->mBodyMatrixInv.TransformPoint(ShiftedTopSaddle(techT, techS));
        const Vector3 lowWorld       = task->mPosMatrixA.TransformPoint(lowBody);
        const Matrix trailerPose     = trailerTask->GetPosMatrix();
        const Vector3 topWorld       = trailerPose.TransformPoint(topBody);
        const double distSq          = (lowWorld - topWorld).LengthSq();

        // Сравнение с double 0.01; NaN уходит в ветку 1
        int32 vehinState;
        if (!(distSq >= 0.01)) {
            mIsSaddleAligning = 0;
            vehinState        = CarVBase::kVehinStateSimple;
        } else {
            vehinState = CarVBase::kVehinStateSolver;
        }
        mCarData->SetVehinStateRaw(vehinState);
    }

    // --- раздача vehin-состояния полуприцепу ---
    trailer->mCarData->SetVehinStateRaw(mCarData->mVehinState);
    const int32 vehin = mCarData->mVehinState;
    if (vehin == CarVBase::kVehinStateSimple) {
        stepValue = PlaceTrailerOnSaddle();
    } else if (vehin == CarVBase::kVehinStateSolver) {
        stepValue = RunCoupledTrailerPhysics();
    }

    // --- автомат сцепки ---
    if (mHitchState == kHitchSeated && stepValue != 0) {
        mHitchState = kHitchReleaseRequested;
    }
    if (mHitchState == kHitchReleaseRequested) {
        mHitchState = kHitchReleasing;
        // Снимок скоростей обеих машин - его вернут при расцепке.
        mSavedVelocity             = task->mVelocity;
        mSavedAngVelocity          = task->mAngularVelocity;
        MovingBox* const tTask     = static_cast<MovingBox*>(trailer);
        trailer->mSavedVelocity    = tTask->mVelocity;
        trailer->mSavedAngVelocity = tTask->mAngularVelocity;
        trailer->mCarData->SetupSaddleWheel(1);
    }

    trailer->mCarData->mIsReversing = mCarData->mIsReversing;
    // В этом кадре полуприцеп расцеплен: блок расцепки пропускает ассерт res1 != res2 и досчёт ниже. Тягач и уже
    // отцепленный полуприцеп дали бы разные res, а ассерт фатален
    bool detached = false;
    // Сравнение знаковое: начальное -1 сюда не проходит
    if (mHitchState > kHitchSeated) {
        // --- вторая геометрическая проба и расцепка ---
        MovingBox* const trailerTask = static_cast<MovingBox*>(mTrailer);
        stepValue                    = 0;
        const int32 boxOverlap       = VehicleBoxIntersect(task, trailerTask, &stepValue);
        const bool noOverlap         = (boxOverlap == 0);

        const TechData& techT        = gTechData[mTechId];
        const TechData& techS        = gTechData[trailer->mTechId];
        const Vector3 saddleLocal    = trailerTask->mBodyMatrixInv.TransformPoint(ShiftedTopSaddle(techT, techS));
        const Vector3 tractorSaddleW = task->mPosMatrixA.TransformPoint(task->mBodyMatrixInv.TransformPoint(techT.mLowSaddle));
        const Matrix trailerPose     = trailerTask->GetPosMatrix();
        const Vector3 trailerSaddleW = trailerPose.TransformPoint(saddleLocal);
        const double len             = (tractorSaddleW - trailerSaddleW).Length();

        // Расцепка только при строго большем, NaN остаётся на безопасной стороне ("не расцеплять")
        if (noOverlap && len > 3.0f) {
            // --- расцепка ---
            UpdateEnvAndLights();
            // Task-слоты 36/37 через фактический vptr объекта
            task->SetV(&mSavedVelocity, nullptr);
            task->SetIW(&mSavedAngVelocity, nullptr);
            trailerTask->SetV(&trailer->mSavedVelocity, nullptr);
            trailerTask->SetIW(&trailer->mSavedAngVelocity, nullptr);
            trailer->UpdateEnvAndLights();
            trailer->ReleaseTractor();
            trailer->LeaveCabView(); // главный слот 25
            ReleaseTrailer();
            detached = true;
        }
    }

    // --- ассерт согласованности и досчёт ---
    // tractorFlags не инициализируется: значение целиком задаёт UpdateEnvStatusFlags
    if (!detached) {
        int32 tractorFlags;
        const int32 res1 = UpdateEnvStatusFlags(&tractorFlags);
        const int32 res2 = trailer->UpdateEnvStatusFlags(&stepValue);
        if (res1 != res2) {
            // WriteLogError не возвращается: ассерт фатален
            WriteLogError("_VEH_Tractor::run(): res1!=res2");
        }
        if (res1 != 0) {
            Move(tractorFlags, stepValue);
            UpdateLightsAndState();
            trailer->UpdateLightsAndState();
        }
    }

    // --- хвост: тени и блики ---
    if (mVisibleInFrame != 0) {
        DrawShadowAndLightFlares();
        mVisibleInFrame = 0;
        // После расцепки mTrailer уже обнулён: перечитывание поля и проверка на ноль обязательны, кэшированный указатель
        // нарисовал бы тени у отцепленного полуприцепа
        Trailer* const again = mTrailer;
        if (again != nullptr) {
            again->DrawShadowAndLightFlares();
        }
    }
}

// 0x5589C0 - жёсткая посадка полуприцепа на седло (ветка vehin-состояния 1), без ветвлений
int32 Tractor::PlaceTrailerOnSaddle() {
    Trailer* const trailer       = mTrailer;
    MovingBox* const task        = GetTask();
    MovingBox* const trailerTask = trailer->GetTask();

    // --- вектор рассогласования седловых точек ---
    const TechData& techT        = gTechData[mTechId];
    const TechData& techS        = gTechData[trailer->mTechId];
    const Vector3 lowSaddleLocal = task->mBodyMatrixInv.TransformPoint(techT.mLowSaddle);
    Vector3 saddleMiss           = trailerTask->mBodyMatrixInv.TransformPoint(ShiftedTopSaddle(techT, techS));
    // Длина округляется до float
    const float saddleDist = (float)saddleMiss.Length();

    // --- масса бокса полуприцепа -> добавка к массе тягача ---
    mCarData->mCabState.mTrailerMass = trailerTask->mBoxMass;

    // --- кадр физики самого тягача ---
    mCarData->Run();
    // Скорости тягача становятся скоростями полуприцепа.
    trailer->mCarData->SetVelocity(&mCarData->mCurrentVelocity);
    trailer->mCarData->SetAngularVelocity(&mCarData->mCurrentRotationVelocity);

    // --- развести взаимно проникшие машины ---
    // Обе позы - локальные копии снимков прошлого кадра, тело правит их на месте
    Matrix tractorPose = mCarData->mCurrentMatrix;
    Matrix trailerPose = trailer->mCarData->mCurrentMatrix;
    // Результат не используется
    UnTangleSemiTrailer(&tractorPose, &trailerPose);

    // --- седловая точка тягача в мире (по разведённой позе) ---
    const Vector3 saddleWorld = tractorPose.TransformPoint(lowSaddleLocal);

    // Та же точка в системе прошлой позы полуприцепа
    const Vector3 saddleLocal = trailer->mCarData->mCurrentInvMatrix.TransformPoint(saddleWorld);
    const Vector3 target      = saddleLocal.Normalized() * saddleDist;

    const Vector3 missDir    = saddleMiss.Normalized();
    const Vector3 delta      = saddleLocal - target;
    const Vector3 worldDelta = trailer->mCarData->mCurrentMatrix.TransformDir(delta);
    const Vector3 targetDir  = target.Normalized();

    // Ось доворота и угол = asin длины креста
    const Vector3 axis  = missDir.Cross(targetDir);
    const float axisLen = (float)axis.Length();
    // Деление на ноль не проверяется
    const Vector3 axisN = axis / axisLen;
    const float angle   = (float)std::asin((double)axisLen);

    Matrix rot     = Matrix::RotationAboutAxis(gZeroVector.x, gZeroVector.y, gZeroVector.z, axisN, angle);
    Matrix newPose = rot * trailer->mCarData->mCurrentMatrix;
    // Сдвигается только pos-строка
    newPose.pos += worldDelta;

    // Результат отбрасывается (GetBlock - чистый геттер)
    (void)task->GetBlock();
    BlockRoom* const room = ResolveRoomForBoxSegment(
        static_cast<BlockContainer*>(trailerTask->GetBlock()),
        &trailerTask->mBoxPosMatrix.pos,
        &newPose.pos);
    trailer->mCarData->SettlePoseOnGround(room, &newPose, &saddleMiss);
    return 0;
}

// Task-слоты 36/37/38, общие с Trailer: форвардеры в базовое тело на том же this
void Tractor::SetV(const Vector3* v, const char* context) {
    Vehicle::SetV(v, context);
}
void Tractor::SetIW(const Vector3* w, const char* context) {
    Vehicle::SetIW(w, context);
}
void Tractor::SetWMP(const Vector3* w, const char* context) {
    Vehicle::SetWMP(w, context);
}

// --- Task-слоты 5/10 и блочный 12 ---

// 0x4D2710 - Task-слот 5 тягача
void Tractor::Process() {
    // Сперва 0, затем (если машина за игроком) его флаги
    uint32 flags = 0;
    if (mPlayerId != gPlayersPool.end()) {
        flags = GetPlayerFlags(mPlayerId);
    }
    if (Vehicle_Run(this, &flags) == 0) {
        return;
    }
    RunTrace("_Vehicle::run tractor\n");
    RunTractorTick();
    RunTrace("_Vehicle::run end\n");
    VehicleUpdateGuiltAndPosition(this, &flags);
}
// 0x4D0F70 - слот 10, общее тело Truck/PassCar/Tractor
void Tractor::AttachToContainer(void* container, const char* moduleName) {
    if (gMenuControls->GetMultiplayerMode() != 0 && gMenuHost->GetRaceType() == MenuHost::kRaceTBall) {
        ItemNode::AttachToContainer(container, moduleName);
        return;
    }

    PlayerData playerData;
    GetPlayerData(mPlayerId, &playerData);

    if (gMenuControls->GetRecordPlayState() > kRecordOn || playerData.mRole == kRoleHuman) {
        ItemNode::AttachToContainer(container, moduleName);
        return;
    }

    static_cast<BlockBase*>(container)->PushBlock(static_cast<BlockAnmObj*>(this));
}
// 0x4D11C0 - слот 12, общее тело Truck/PassCar/Tractor
int Tractor::Render(int renderFlags, Renderer* renderer) {
    DrawCarShowOverlay(this, renderer);
    return Vehicle::Render(renderFlags, renderer);
}

// 0x558EB0 - физика связанной пары "тягач + полуприцеп" (vehin-состояние 3). Особенности: при полном кольце
// внешних сил AddExtForce/AddExtTorque возвращают 0, и возврат безусловно берётся как индекс; часть делений
// не защищена от нуля; унарный минус сохраняет знак нуля
int32 Tractor::RunCoupledTrailerPhysics() {
    Trailer* const S       = mTrailer; // не меняется на всём протяжении
    MovingBox* const taskT = GetTask();
    MovingBox* const taskS = S->GetTask();

    // === P0 - седловая геометрия обеих машин ===
    // Нижнее седло тягача и верхнее седло полуприцепа (сдвиг mShiftSaddle - у тягача) в системах их кузовов
    const TechData& techT      = gTechData[mTechId];
    const TechData& techS      = gTechData[S->mTechId];
    const Vector3 saddleLocalT = taskT->mBodyMatrixInv.TransformPoint(techT.mLowSaddle);
    const Vector3 saddleLocalS = taskS->mBodyMatrixInv.TransformPoint(ShiftedTopSaddle(techT, techS));

    int32 physStateT  = (mCarData->mSaddleOverload == 0) ? 1 : 0;
    int32 physStateS  = (S->mCarData->mSaddleOverload == 0) ? 1 : 0;
    const float massT = taskT->mBoxMass;
    const float massS = taskS->mBoxMass;

    Matrix frameT = gIdentityMatrix;
    Matrix frameS = gIdentityMatrix;

    // Унарный минус, а не 0 - x
    const Vector3 negUp = -gWorldUp;

    const Vector3 inertiaT = taskT->mBoxInertia;
    const Vector3 inertiaS = taskS->mBoxInertia;

    // Шесть векторов - аргументы и выходы двухтелового отклика в P6
    Vector3 rotVelOutT, rotVelOutS, rotVelInT, linVelInS, rotVelInS, linVelInT;
    rotVelOutT = rotVelOutS = rotVelInT = linVelInS = rotVelInS = linVelInT = Vector3();

    const Vector3 negUpCopy = negUp;
    const float saddleLoad  = S->mCarData->GetSemiTrailerSaddleLoad(&negUpCopy);

    // Гейт возврата; сравнение знаковое, начальное -1 сюда не проходит
    int32 result;
    if (physStateT != 0 && physStateS != 0) {
        result = 0;
        if (mHitchState > kHitchSeated) {
            result = 1;
        }
    } else {
        result = 1;
    }

    // Четыре слота внешних сил и моментов сцепки; возвраты используются как индексы колец, при полном кольце это ноль
    const int32 forceSlotT  = mCarData->mCabState.AddExtForce(saddleLocalT, gZeroVector, gZeroVector);
    const int32 forceSlotS  = S->mCarData->mCabState.AddExtForce(saddleLocalS, gZeroVector, gZeroVector);
    const int32 torqueSlotT = mCarData->mCabState.AddExtTorque(gZeroVector, gZeroVector);
    const int32 torqueSlotS = S->mCarData->mCabState.AddExtTorque(gZeroVector, gZeroVector);

    // Цикл суб-шагов
    for (;;) {
        // --- гейт цикла ---
        if (physStateT == 0 && physStateS == 0) {
            break;
        }

        // === P1 - контактные кадры обеих машин ===
        Matrix poseBufT;
        frameT = *mCarData->GetSolverWheel0Pose(&poseBufT);
        Matrix poseBufS;
        frameS = *S->mCarData->GetSolverWheel0Pose(&poseBufS);
        Matrix invFrameT;
        mCarData->GetSolverWheel0InvPose(&invFrameT);
        Matrix invFrameS;
        S->mCarData->GetSolverWheel0InvPose(&invFrameS);

        // Плечи сцепки в мировых осях, точки сцепки и зазор между ними.
        const Vector3 hitchArmT = frameT.TransformDir(saddleLocalT);
        const Vector3 hitchArmS = frameS.TransformDir(saddleLocalS);
        const Vector3 hitchT    = hitchArmT + frameT.pos;
        const Vector3 hitchS    = hitchArmS + frameS.pos;
        const Vector3 saddleGap = hitchT - hitchS;

        Vector3 linVelT;
        mCarData->GetSolverLinVelocity(&linVelT);
        Vector3 linVelS; // линейная скорость полуприцепа
        S->mCarData->GetSolverLinVelocity(&linVelS);

        Vector3 angBufT;
        const Vector3 angT = frameT.TransformDir(*mCarData->GetSolverLocalAngVel(&angBufT));
        Vector3 angBufS;
        const Vector3 angS = frameS.TransformDir(*S->mCarData->GetSolverLocalAngVel(&angBufS));

        // Скорости точек сцепки и относительная скорость в точке контакта.
        const Vector3 pointVelT = angT.Cross(hitchArmT) + linVelT;
        const Vector3 pointVelS = angS.Cross(hitchArmS) + linVelS;
        const Vector3 relVel    = pointVelT - pointVelS;

        Vector3 gapDir = saddleGap;

        // Сравнение идёт с неокруглённой длиной
        const double lenDelta = saddleGap.Length();
        const float gapLen    = (float)lenDelta;
        // NaN уходит мимо нормализации
        if (lenDelta > 0.0f) {
            gapDir = saddleGap / gapLen;
        }

        // Развилка "связь седла" (P2) / "свободный режим" (P3)
        const bool goFree = (result != 0) || (mHitchState == kHitchPulling);

        float magnitude = 0.0f;
        Vector3 impulseS, impulseT, freeForce, saddleForceT, armDirT, armDirS;
        Vector3 springForce, impulseDirT, impulseDirS, frontRef, dampImpulse, twistTorque, dampTorque;

        if (!goFree) {
            // === P2 - расчёт связи седла ===
            const double massTerm =
                std::sqrt(((double)massS * massT) / ((double)massS + massT));
            magnitude              = (float)massTerm;
            const float springGain = (float)(massTerm * 5000.0f);

            // Сравнение идёт с округлённым gapLen; sqrt при > 0.2f
            double k = gapLen;
            if (gapLen > 0.2f) {
                k = std::sqrt((double)gapLen * 0.2f);
            }
            k *= springGain;
            springForce = gapDir * (float)k;

            if (mHitchState == kHitchPulling) {
                springForce *= 0.2f;
                // NaN сбрасывает автомат сцепки. Константа - double 0.5, не 0.5f
                if (!(gapLen >= 0.5)) {
                    mHitchState = kHitchSeated;
                }
            }

            frontRef                 = gWorldFront;
            const Vector3 relImpulse = relVel * (magnitude * 1000.0f);

            const float approach = relVel.Dot(saddleGap);
            dampImpulse          = relImpulse;
            if (approach > 0.0f) {
                dampImpulse *= 2.0f;
            }
            // Ветка при !(gapLen >= 0.2f)
            if (!(gapLen >= 0.2f)) {
                dampImpulse *= (float)std::sqrt((double)gapLen * 5.0f);
            }

            magnitude = (float)dampImpulse.Length();
            // Длина springForce вычисляется и отбрасывается
            (void)springForce.Length();
            const double twice = (double)springGain + springGain;
            if (!(twice >= magnitude)) {
                dampImpulse *= (float)(twice / magnitude);
            }
            // Результат геттера отбрасывается
            (void)mCarData->GetSolverSubstepDtAng();
            impulseT = dampImpulse;
            impulseS = dampImpulse;

            // Весь блок ниже только при !(gapLen >= 0.1f)
            if (!(gapLen >= 0.1f)) {
                const double relSq = relVel.LengthSq();
                // Константа - double 9.0
                if (relSq > 9.0) {
                    // --- половина тягача ---
                    magnitude   = (float)impulseT.Length();
                    impulseDirT = gZeroVector;
                    if ((double)magnitude > 0.0f) {
                        impulseDirT = impulseT / magnitude;
                    }
                    armDirT               = (frameT.pos - hitchT).Normalized();
                    const double torqueSq = impulseDirT.Cross(armDirT).LengthSq();
                    // При !(sq >= 0.25), double
                    if (!(torqueSq >= 0.25)) {
                        if (armDirT.Dot(impulseT) > 0.0) {
                            impulseT = armDirT * magnitude;
                        } else {
                            impulseT = armDirT * -magnitude;
                        }
                    }

                    // --- половина полуприцепа ---
                    magnitude   = (float)impulseS.Length();
                    impulseDirS = gZeroVector;
                    if ((double)magnitude > 0.0f) {
                        impulseDirS = impulseS / magnitude;
                    }
                    armDirS                = (frameS.pos - hitchS).Normalized();
                    const double torqueSqS = impulseDirS.Cross(armDirS).LengthSq();
                    if (!(torqueSqS >= 0.25)) {
                        if (armDirS.Dot(impulseS) > 0.0) {
                            impulseS = armDirS * magnitude;
                        } else {
                            impulseS = armDirS * -magnitude;
                        }
                    }
                }
            }

            Vector3 saddleForceS = frontRef + springForce;
            saddleForceT         = -saddleForceS;

            if (mHitchState == kHitchPulling) {
                const Vector3 leanForce  = frontRef * (float)(1.2 - frameS.front.z);
                const Vector3 springImpS = springForce + impulseS;
                const Vector3 pullForceS = springImpS + leanForce;
                saddleForceS             = pullForceS;
                const Vector3 springImpT = springForce + impulseT;
                saddleForceT             = -springImpT; // унарный минус
            }

            twistTorque = gZeroVector;
            dampTorque  = gZeroVector;

            Vector3 frontCross = frameT.front.Cross(frameS.front);
            const double crLen = frontCross.Length();
            // Константа 0.5340707511102649
            if (crLen > 0.5340707511102649) {
                const double num =
                    (((double)inertiaS.z * inertiaT.z) * (crLen - 0.5340707511102649)) * crLen * 10.0;
                const float s = (float)(num / ((double)inertiaS.z + inertiaT.z));
                twistTorque   = frontCross * s;
            }

            // --- раздача в кольца внешних сил ---
            Vector3 angBufT2;
            const float yawRateT = mCarData->GetSolverLocalAngVel(&angBufT2)->y;
            Vector3 angBufS2;
            // Разность не округляется до float
            const double dOmega =
                (double)S->mCarData->GetSolverLocalAngVel(&angBufS2)->y - yawRateT;
            const double angNum   = (((double)inertiaS.y * inertiaT.y) * dOmega) * 10.0f;
            const float yawTorque = (float)(angNum / ((double)inertiaS.y + inertiaT.y));

            mCarData->mCabState.mExtForces[forceSlotT]        = saddleForceT;
            mCarData->mCabState.mExtDampForces[forceSlotT]    = -impulseT;
            S->mCarData->mCabState.mExtForces[forceSlotS]     = saddleForceS;
            S->mCarData->mCabState.mExtDampForces[forceSlotS] = impulseS;

            const Vector3 yawTorqueT                     = gWorldFront * yawTorque;
            const Vector3 twistLocalT                    = invFrameT.TransformDir(twistTorque);
            mCarData->mCabState.mExtTorques[torqueSlotT] = twistLocalT + yawTorqueT;

            const Vector3 yawTorqueS                        = gWorldFront * (-yawTorque);
            const Vector3 negTwist                          = -twistTorque;
            const Vector3 twistLocalS                       = invFrameS.TransformDir(negTwist);
            S->mCarData->mCabState.mExtTorques[torqueSlotS] = twistLocalS + yawTorqueS;

            // dampTorque к этому месту нулевой, поэтому обе строки кладут ноль
            mCarData->mCabState.mExtDampTorques[torqueSlotT]    = invFrameT.TransformDir(dampTorque);
            S->mCarData->mCabState.mExtDampTorques[torqueSlotS] = invFrameS.TransformDir(-dampTorque);

            // Сравнение с округлённым gapLen; влияет на возврат всей функции
            if (gapLen > 5.0f) {
                result = 1;
            }
        } else {
            // === P3 - свободный / расцепленный режим ===
            const double relLen = relVel.Length();
            // len / (len + 1.0f)
            const float relSpeedFactor = (float)(relLen / (relLen + 1.0f));
            // 1.0 - front.z
            double v = 1.0 - frameS.front.z;
            if (!(v >= 1.0f)) {
                v = v * v * v;
            }

            freeForce = gZeroVector;
            if (mHitchState == kHitchPulling) {
                double t = (frameS.up.z > 0.0f) ? (double)frameS.up.z : (double)0.0f;
                if (gapLen > 0.0f) {
                    t = t * (((double)saddleGap.z * 0.3) / gapLen + 1.0);
                }
                const double kk = ((((double)gapLen + 0.5) * t) * v) * saddleLoad * 1.1 /
                                  ((double)gapLen + 1.0f);
                freeForce -= frameT.TransformDir(gWorldUp * (float)kk);

                const double massTerm2 =
                    std::sqrt(((double)massS * massT) / ((double)massS + massT)) * -150.0f;
                freeForce += relVel * (float)massTerm2 - gapDir * saddleLoad * 3.0f;

                // !(gapLen >= 0.5) сбрасывает автомат сцепки
                if (!(gapLen >= 0.5)) {
                    mHitchState = kHitchSeated;
                }
            } else {
                const Vector3 driveDir = gWorldFront * 1.5f - gWorldUp * (float)v;
                freeForce += frameT.TransformDir(driveDir * (float)(saddleLoad * 1.2));

                const double damp = 1.0 - (double)relSpeedFactor * relSpeedFactor;
                freeForce         = freeForce * (float)damp;
            }

            mCarData->mCabState.mExtForces[forceSlotT]    = freeForce;
            S->mCarData->mCabState.mExtForces[forceSlotS] = -freeForce;
        }

        // === P4 - продвижение суб-шага ===
        if (physStateT != 0) {
            physStateT = mCarData->RunPhysicsStep();
        } else if (mCarData->mSaddleOverload != 0) {
            // dt берётся у второй машины пары
            mCarData->RunSaddleOverloadSubstep(S->mCarData->GetSolverSubstepDtAng());
        }
        if (physStateS != 0) {
            physStateS = S->mCarData->RunPhysicsStep();
        } else if (S->mCarData->mSaddleOverload != 0) {
            S->mCarData->RunSaddleOverloadSubstep(mCarData->GetSolverSubstepDtAng());
        }

        // === P5 - интеграция скоростей ===
        const bool freeBranch = (result != 0) || (mHitchState == kHitchPulling);
        const bool bothSettled =
            (physStateT > 1 || physStateT == -1) && (physStateS > 1 || physStateS == -1);

        if (freeBranch || bothSettled) {
            Vector3 tmp;
            Vector3 linAccT = *mCarData->GetSolverNetForce(&tmp) / massT;
            Vector3 tmp2;
            Vector3 linAccS = *S->mCarData->GetSolverNetForce(&tmp2) / massS;
            Vector3 tmp3;
            Vector3 angAccT = *mCarData->GetSolverNetTorque(&tmp3) / inertiaT;
            Vector3 tmp4;
            Vector3 angAccS = *S->mCarData->GetSolverNetTorque(&tmp4) / inertiaS;
            mCarData->IntegrateSolverVelocity(&linAccT, &angAccT);
            S->mCarData->IntegrateSolverVelocity(&linAccS, &angAccS);
            if (freeBranch && result != 0) {
                result = 1;
                continue;
            }
        }

        // === P6 - пересборка контакта и двухтеловой отклик ===
        bool skipResponse = false;
        if (mCarData->mSaddleOverload != 0 || S->mCarData->mSaddleOverload != 0) {
            result = 1;
            continue;
        }
        result = 0;
        if (mHitchState == kHitchPulling || gDword6EF2E8 == 0 || !bothSettled) {
            skipResponse = true;
        }
        if (!skipResponse) {
            Matrix poseBufT2;
            frameT = *mCarData->GetSolverWheel0Pose(&poseBufT2);
            Matrix poseBufS2;
            frameS = *S->mCarData->GetSolverWheel0Pose(&poseBufS2);
            Matrix invBufT;
            invFrameT = *mCarData->GetSolverWheel0InvPose(&invBufT);
            Matrix invBufS;
            invFrameS = *S->mCarData->GetSolverWheel0InvPose(&invBufS);

            // Здесь плечи считает MulMatrixDir с другим порядком сложений, чем в P1 - не сливать
            const Vector3 armT = frameT.TransformDir(saddleLocalT);
            const Vector3 armS = frameS.TransformDir(saddleLocalS);

            Vector3 velBufT;
            linVelInT = *mCarData->GetSolverLinVelocity(&velBufT);
            Vector3 velBufS;
            linVelInS = *S->mCarData->GetSolverLinVelocity(&velBufS);
            Vector3 rotBufT;
            rotVelInT = *mCarData->GetSolverRotVelocity(&rotBufT);
            Vector3 rotBufS;
            rotVelInS = *S->mCarData->GetSolverRotVelocity(&rotBufS);

            ComputeTwoBodyCollisionResponse(massT, massS, &armT, &armS, &linVelInT, &linVelInS, &rotVelInT, &rotVelInS, &frameT, &frameS, &invFrameT, &invFrameS, &inertiaT, &inertiaS, &linVelT, &linVelS, &rotVelOutT, &rotVelOutS);

            mCarData->SetSolverLinVelocity(linVelT.x, linVelT.y, linVelT.z);
            mCarData->SetSolverRotVelocity(rotVelOutT.x, rotVelOutT.y, rotVelOutT.z);
            S->mCarData->SetSolverLinVelocity(linVelS.x, linVelS.y, linVelS.z);
            S->mCarData->SetSolverRotVelocity(rotVelOutS.x, rotVelOutS.y, rotVelOutS.z);
        }

        // === P7 - хвост суб-шага ===
        if (physStateT == 0 && physStateS == 0) {
            continue;
        }
        Matrix newPoseT;
        mCarData->GetSolverWheel0Pose(&newPoseT);
        Matrix newPoseS;
        S->mCarData->GetSolverWheel0Pose(&newPoseS);
        result = (UnTangleSemiTrailer(&newPoseT, &newPoseS) != 0) ? 1 : 0;
        CommitCoupledSubstepPose(&newPoseT, &newPoseS);
    }

    return (result != 0) ? 1 : 0;
}

// 0x55B520 - хвост суб-шага сцепки
void Tractor::CommitCoupledSubstepPose(Matrix* tractorPose, Matrix* trailerPose) {
    Trailer* S = mTrailer;

    // Отрезок идёт от позиции кузова (Car_V::mMatrix.pos) к позиции колеса 0 в новой позе; корень поиска -
    // Car_V::mPoseRoot. ResolveRoomForBoxSegment при промахе отдаёт сам корень, поэтому ноль означает "корень был
    // нулевым либо найденная комната пуста"
    Matrix bodyPose  = mCarData->mMatrix;
    BlockBase* roomT = ResolveRoomForBoxSegment(
        static_cast<BlockContainer*>(mCarData->mPoseRoot), &bodyPose.pos, &tractorPose->pos);
    bodyPose         = S->mCarData->mMatrix;
    BlockBase* roomS = ResolveRoomForBoxSegment(
        static_cast<BlockContainer*>(S->mCarData->mPoseRoot), &bodyPose.pos, &trailerPose->pos);

    // Сперва полуприцеп, потом тягач; mPoseRoot читается до вызова слота 7
    if (roomS == nullptr) {
        roomS = S->mCarData->mPoseRoot;
        S->CreateNode(1); // слот 7 Task-стороны, виртуально
    }
    if (roomT == nullptr) {
        roomT = mCarData->mPoseRoot;
        CreateNode(1);
    }

    // Тягач
    if (mCarData->mSaddleOverload != 0) {
        SetVehinMode(kVehinCarVLinkExpl);
        mInPose = *tractorPose;
    } else {
        SetVehinMode(kVehinCarV);
        mCarData->CommitPoseToSolver(roomT, tractorPose);
    }

    // Полуприцеп
    if (S->mCarData->mSaddleOverload != 0) {
        S->SetVehinMode(kVehinCarVLinkExpl);
        S->mInPose = *trailerPose;
    } else {
        S->SetVehinMode(kVehinCarV);
        S->mCarData->CommitPoseToSolver(roomS, trailerPose);
    }
}
