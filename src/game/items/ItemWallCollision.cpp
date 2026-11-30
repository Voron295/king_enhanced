#include "game/items/ItemWallCollision.h"

#include "core/GameClock.h"
#include "core/Log.h"                   // WriteLogError
#include "game/blocks/BlockAnmObj.h"    // блочный подобъект предмета (+0x100)
#include "game/blocks/BlockContainer.h" // FindBlockByName
#include "game/blocks/BlockGenerator.h" // узел якоря типа 2
#include "game/blocks/BlockLamp.h"      // mEmitsLight (+0x88)
#include "game/blocks/BlockRef.h"       // SetActiveList
#include "game/blocks/BlockRoom.h"      // возврат ResolveRoomForBoxSegment
#include "game/blocks/BlockSpace.h"     // SetBlockSpaceMatrix
#include "game/blocks/collision/ColPoint.h"
#include "game/core/TheGame.h"          // полный тип: SyncGame::SendMsgToAllPlayers
#include "game/items/ItemNode.h"        // база с блочным подобъектом на +0x100
#include "game/items/ItemWallSettings.h"
#include "game/items/Matrix4d.h"
#include "game/items/MovingBox.h"
#include "game/items/MovingItem.h"
#include "game/items/TreeBox.h"          // ApplyTreeBend
#include "game/vehicle/PhysicsSettings.h"
#include "game/vehicle/VehicleGlobals.h" // gViewProvider
#include "game/vehicle/VehicleList.h"    // VehicleFromContactItem
#include "game/vehicle/VehicleNodes.h"   // GetBlockSpaceMatrix
#include "game/vehicle/carv/Car_V.h"     // Check_V_len, PerformSmoothCollision
#include "game/vrstate/ModuleRegistry.h" // GetById для якоря типа 5
#include "game/vrstate/VrStateObj.h"     // mSpawned (+0x1C)
#include "game/world/CollisionQuery.h"   // ProbeSceneSegmentHit
#include "math/EngineAxes.h"             // gZeroVector, gWorldUp
#include "math/dVector3.h"
#include "net/InetMessage.h"             // gInetMsgIdBase
#include "ui/menu/MenuControls.h"        // gMenuControls - база реестра для якоря-радара

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace {

// Скорость скольжения, ниже которой трение не считается, м/с
constexpr float kMinSlideSpeed = 1e-5f;

// 0x4E8B81 - удар тела о неподвижную поверхность в базисе контакта (axisT, axisB, armN):
// нормальная скорость точки гасится упругостью bounce, остальное - линейная система 4x4
// на касательные компоненты линейной и угловой скорости. Возврат - outLinVel.
Vector3* PerformRoughCollision(const Matrix* bodyM, const Matrix* invBodyM, const Vector3* linVel, const Vector3* angVel, const Vector3* invInertia, const Vector3* colPoint, const Vector3* colNormal, float mass, float bounce, float spinBounce, Vector3* outLinVel, Vector3* outAngVel) {
    const Vector3 arm  = *colPoint - bodyM->pos;
    const Vector3 armN = arm.Normalized();
    Vector3 axisT      = colNormal->Cross(armN).Normalized();
    Vector3 axisB      = armN.Cross(axisT);

    const float armLen = static_cast<float>(arm.Length());
    if (!(armLen < 0.0f) && !(armLen > 0.0f)) { // ноль или NaN
        *outLinVel = *linVel;
        *outAngVel = *angVel;
    }

    const double axisTSq = axisT.DotD(axisT);
    if (!(axisTSq < 0.0) && !(axisTSq > 0.0)) {
        axisT                = armN.Cross(gWorldRight).Cross(armN).Normalized();
        const double retrySq = axisT.DotD(axisT);
        if (!(retrySq < 0.0) && !(retrySq > 0.0)) {
            axisT = armN.Cross(gWorldFront).Cross(armN).Normalized();
        }
        axisB = armN.Cross(axisT);
    }

    const float vn = linVel->Dot(armN);
    float vnNew    = static_cast<float>(-static_cast<double>(bounce) * vn);
    if (!(vn >= 0.0f)) {
        vnNew = vn;
    }

    Matrix rot = *bodyM;
    rot.pos    = gZeroVector;

    Matrix basis = gIdentityMatrix;
    basis.right  = axisT;
    basis.front  = axisB;
    basis.up     = armN;

    const Matrix invBasis    = basis.GetInverse();
    const Matrix toContact   = rot * invBasis;
    const Matrix fromContact = toContact.GetInverse();
    const Matrix inertia     = ((fromContact * ScaleMatrixRows(gIdentityMatrix, *invInertia)) * toContact).GetInverse();

    const Vector3 wContact = toContact.TransformDir(*invInertia * *angVel);
    const Vector3 vContact = invBasis.TransformDir(*linVel);

    Vector3 linSolved {0.0f, 0.0f, vnNew};

    float wzNew = static_cast<float>(wContact.z - static_cast<double>(spinBounce) * mass * (static_cast<double>(vContact.z) - linSolved.z));
    if (!(static_cast<double>(wzNew) * wContact.z > 0.0)) {
        wzNew = 0.0f;
    }
    Vector3 angSolved {0.0f, 0.0f, wzNew};

    const double armMass = static_cast<double>(armLen) * mass;
    Row4d row0, row1, row2, row3, rhs;
    row0.Set(1.0, 0.0, 0.0, armMass);
    row1.Set(0.0, 1.0, -static_cast<double>(armLen) * mass, 0.0);
    row2.Set(static_cast<double>(armLen) * inertia.right.y, static_cast<double>(armLen) * inertia.front.y, 1.0, 0.0);
    row3.Set(-static_cast<double>(armLen) * inertia.right.x, -static_cast<double>(armLen) * inertia.front.x, 0.0, 1.0);
    rhs.Set(armMass * vContact.y + wContact.x,
        wContact.y - armMass * vContact.x,
        -static_cast<double>(armLen) * inertia.up.y * wzNew,
        static_cast<double>(armLen) * inertia.up.x * wzNew);

    Matrix4d system;
    system.Init(&row0, &row1, &row2, &row3);
    const Matrix4d systemInv = Matrix4dInverse(system);

    double solution[4];
    Matrix4dTransform(solution, &systemInv, rhs.v);
    angSolved.x = static_cast<float>(solution[0]);
    angSolved.y = static_cast<float>(solution[1]);
    linSolved.x = static_cast<float>(solution[2]);
    linSolved.y = static_cast<float>(solution[3]);

    Vector3 newW       = fromContact.TransformDir(angSolved) / *invInertia;
    const Vector3 newV = basis.TransformDir(linSolved);

    // outLinVel здесь ещё не записан этим вызовом - проверяется прежнее содержимое
    if (Check_V(outLinVel, 400.0f) || Check_V(&newW, 200.0f)) {
        char checkText[200];
        std::sprintf(checkText, "  \n  CHECK(V1<400,W1<200) wV1=%f %f %f iW1_=%f %f %f", static_cast<double>(outLinVel->x), static_cast<double>(outLinVel->y), static_cast<double>(outLinVel->z), static_cast<double>(newW.x), static_cast<double>(newW.y), static_cast<double>(newW.z));

        char massText[200];
        std::sprintf(massText, "  \n  mass=%f kv=%f kw=%f iI=%f %f %f", static_cast<double>(mass), static_cast<double>(bounce), static_cast<double>(spinBounce), static_cast<double>(invInertia->x), static_cast<double>(invInertia->y), static_cast<double>(invInertia->z));

        char poseText[300];
        std::sprintf(poseText, "  \n  M= %f %f %f\n     %f %f %f\n     %f %f %f\n     %f %f %f", static_cast<double>(bodyM->right.x), static_cast<double>(bodyM->right.y), static_cast<double>(bodyM->right.z), static_cast<double>(bodyM->front.x), static_cast<double>(bodyM->front.y), static_cast<double>(bodyM->front.z), static_cast<double>(bodyM->up.x), static_cast<double>(bodyM->up.y), static_cast<double>(bodyM->up.z), static_cast<double>(bodyM->pos.x), static_cast<double>(bodyM->pos.y), static_cast<double>(bodyM->pos.z));

        char invPoseText[300];
        std::sprintf(invPoseText, "  \n  iM=%f %f %f\n     %f %f %f\n     %f %f %f\n     %f %f %f", static_cast<double>(invBodyM->right.x), static_cast<double>(invBodyM->right.y), static_cast<double>(invBodyM->right.z), static_cast<double>(invBodyM->front.x), static_cast<double>(invBodyM->front.y), static_cast<double>(invBodyM->front.z), static_cast<double>(invBodyM->up.x), static_cast<double>(invBodyM->up.y), static_cast<double>(invBodyM->up.z), static_cast<double>(invBodyM->pos.x), static_cast<double>(invBodyM->pos.y), static_cast<double>(invBodyM->pos.z));

        char velText[200];
        std::sprintf(velText, "  \n  wV0=%f %f %f iW0=%f %f %f", static_cast<double>(linVel->x), static_cast<double>(linVel->y), static_cast<double>(linVel->z), static_cast<double>(angVel->x), static_cast<double>(angVel->y), static_cast<double>(angVel->z));

        char colText[200];
        std::sprintf(colText, "  \n  colp=%f %f %f coln=%f %f %f", static_cast<double>(colPoint->x), static_cast<double>(colPoint->y), static_cast<double>(colPoint->z), static_cast<double>(colNormal->x), static_cast<double>(colNormal->y), static_cast<double>(colNormal->z));

        char msg[2000];
        std::sprintf(msg, "perform_rough_collision()  %s%s%s%s%s%s", checkText, massText, poseText, invPoseText, velText, colText);
        WriteLogError(msg);
    }

    ClampCollisionVelocity(&newW);
    *outAngVel = newW;
    *outLinVel = newV;
    return outLinVel;
}

// Кламп модуля в ResolveItemItemCollision: v = v / sqrt(lenSq) * maxLen.
void ClampItemVector(Vector3& v, double lenSq, float maxLen) {
    v = v / static_cast<float>(std::sqrt(lenSq)) * maxLen;
}

// Тело в контакте: поза, плечо и нормаль в осях тела, обратная эффективная масса
// 1/m + n.((I^-1 (r x n)) x r) по направлению импульса (dir).
struct ContactBody {
    Matrix pose;
    Matrix inv;
    Vector3 arm;
    float mass;
    Vector3 inertia;

    ContactBody(const Matrix& bodyPose, float bodyMass, const Vector3& bodyInertia, const Vector3& point)
        : pose(bodyPose), inv(bodyPose.GetInverse()), arm(inv.TransformDir(point - bodyPose.pos)), mass(bodyMass), inertia(bodyInertia) {}
    ContactBody(const MovingItem* item, const Vector3& point)
        : ContactBody(item->mCollisionPose, item->mBoxMass, item->mBoxInertia, point) {}

    // Скорость точки контакта, мировая
    Vector3 PointVelocity(const Vector3& linVel, const Vector3& angVel) const {
        return linVel + pose.TransformDir(angVel.Cross(arm));
    }
    // Угловая добавка тела на единичный импульс по направлению dir (мировому); effective - обратная масса
    Vector3 Spin(const Vector3& dir, float* effective) const {
        const Vector3 local = inv.TransformDir(dir);
        const Vector3 spin  = arm.Cross(local) / inertia;
        *effective          = 1.0f / mass + local.Dot(spin.Cross(arm));
        return spin;
    }
};

// Удар двух машин: один импульс в точке контакта на оба тела (импульс тела на теле соседа
// равен и противоположен), нормальная скорость сближения точек уходит в max(упругость *
// скорость сближения, минимальная скорость расхождения), затем кулоновское трение между
// телами по скорости скольжения точек. Нормаль направлена в первое тело.
// Возврат false: точки уже расходятся быстрее нужного или импульс не определён.
bool ApplyPairContactImpulse(MovingItem* item, const Vector3& point, const Vector3& normal, MovingItem* other) {
    if (!(item->mBoxMass > 0.0f) || !(other->mBoxMass > 0.0f)) {
        return false;
    }
    const ContactBody b1(item, point);
    const ContactBody b2(other, point);

    const Vector3 v1 = b1.PointVelocity(item->mVelocity, item->mAngularVelocity);
    const Vector3 v2 = b2.PointVelocity(other->mVelocity, other->mAngularVelocity);
    const float vn   = (v1 - v2).Dot(normal);

    const float target = std::max(-gPhysicsSettings.pairRestitution * vn, gPhysicsSettings.pairSeparationSpeed);
    if (!(vn < target)) {
        return false;
    }
    float eff1          = 0.0f;
    float eff2          = 0.0f;
    const Vector3 spin1 = b1.Spin(normal, &eff1);
    const Vector3 spin2 = b2.Spin(normal, &eff2);
    if (!(eff1 + eff2 > 0.0f)) {
        return false;
    }
    const float impulse = (target - vn) / (eff1 + eff2);

    Vector3 dLin1 = normal * (impulse / b1.mass);
    Vector3 dLin2 = normal * (-impulse / b2.mass);
    Vector3 dAng1 = spin1 * impulse;
    Vector3 dAng2 = spin2 * -impulse;

    if (gPhysicsSettings.pairFriction > 0.0f) {
        const Vector3 after1 = b1.PointVelocity(item->mVelocity + dLin1, item->mAngularVelocity + dAng1);
        const Vector3 after2 = b2.PointVelocity(other->mVelocity + dLin2, other->mAngularVelocity + dAng2);
        const Vector3 rel    = after1 - after2;
        const Vector3 slide  = rel - normal * rel.Dot(normal);
        const float slideLen = static_cast<float>(slide.Length());
        if (slideLen > kMinSlideSpeed) {
            const Vector3 dir    = slide / slideLen;
            float tEff1          = 0.0f;
            float tEff2          = 0.0f;
            const Vector3 tSpin1 = b1.Spin(dir, &tEff1);
            const Vector3 tSpin2 = b2.Spin(dir, &tEff2);
            if (tEff1 + tEff2 > 0.0f) {
                const float friction = std::min(slideLen / (tEff1 + tEff2), gPhysicsSettings.pairFriction * impulse);
                dLin1 -= dir * (friction / b1.mass);
                dLin2 += dir * (friction / b2.mass);
                dAng1 -= tSpin1 * friction;
                dAng2 += tSpin2 * friction;
            }
        }
    }
    const float sum = dLin1.x + dLin2.x + dAng1.x + dAng2.x + dLin1.y + dLin2.y + dAng1.y + dAng2.y + dLin1.z + dLin2.z + dAng1.z + dAng2.z;
    if (!std::isfinite(sum)) {
        return false;
    }

    Vector3 newV1 = item->mVelocity + dLin1;
    Vector3 newV2 = other->mVelocity + dLin2;
    Vector3 newW1 = item->mAngularVelocity + dAng1;
    Vector3 newW2 = other->mAngularVelocity + dAng2;
    ClampCollisionVelocity(&newW1);
    ClampCollisionVelocity(&newW2);
    item->SetV(&newV1, "item_item_col #1");
    item->SetIW(&newW1, "item_item_col #3");
    other->SetV(&newV2, "item_item_col #2");
    other->SetIW(&newW2, "item_item_col #4");
    return true;
}

// 0x57EA60 - удар "предмет о предмет" (item_item_col). Импульсная схема в системе
// центра масс: нормальная часть скорости обоих тел пересчитывается с упругостью
// gDefaultRubberCoeff, вращательная - через обратный тензор инерции; итог гасится,
// если суммарная кинетическая энергия выросла больше чем на 1%.
void ResolveItemItemCollision(MovingItem* item, ColPoint* col, MovingItem* other) {
    if (VehicleFromContactItem(item) != nullptr && VehicleFromContactItem(other) != nullptr) {
        // Нормаль смотрит в первое тело: (точка - центр) . n <= 0
        Vector3 n = col->mHitNormal;
        if ((col->mHitPoint - item->mCollisionPose.pos).DotD(n) > 0.0) {
            n *= -1.0f;
        }
        ApplyPairContactImpulse(item, col->mHitPoint, n, other);
        return;
    }
    const Matrix m1   = item->mCollisionPose;
    const Matrix m2   = other->mCollisionPose;
    const Matrix inv1 = m1.GetInverse();
    const Matrix inv2 = m2.GetInverse();

    const Vector3 r1 = col->mHitPoint - m1.pos;
    const Vector3 r2 = col->mHitPoint - m2.pos;
    Vector3 n        = col->mHitNormal;

    const float mass1 = item->mBoxMass;
    const float mass2 = other->mBoxMass;
    const float k     = gDefaultRubberCoeff;

    const float len1 = static_cast<float>(r1.Length());
    const float len2 = static_cast<float>(r2.Length());

    Vector3 v1          = item->mVelocity;
    Vector3 w1          = item->mAngularVelocity;
    const Vector3 iner1 = item->mBoxInertia;
    Vector3 v2          = other->mVelocity;
    Vector3 w2          = other->mAngularVelocity;
    const Vector3 iner2 = other->mBoxInertia;

    const Vector3 ww1 = m1.TransformDir(w1);
    const Vector3 ww2 = m2.TransformDir(w2);

    const double v1Sq = v1.LengthSq(); // без округления во float
    const float v2Sq  = static_cast<float>(v2.LengthSq());
    const float w1Sq  = static_cast<float>(w1.LengthSq());
    const float w2Sq  = static_cast<float>(w2.LengthSq());

    if (v1Sq > 10000.0f) {
        ClampItemVector(v1, v1Sq, 50.0f);
    }
    if (v2Sq > 10000.0f) {
        ClampItemVector(v2, v2Sq, 50.0f);
    }
    if (w1Sq > 900.0f) {
        ClampItemVector(w1, w1Sq, 10.0f);
    }
    if (w2Sq > 900.0f) {
        ClampItemVector(w2, w2Sq, 10.0f);
    }

    Check_V_len(&v1, "item_item_col V1 #-1 \n", 150.0f);
    Check_V_len(&v2, "item_item_col V2 #-2 \n", 150.0f);
    Check_V_len(&w1, "item_item_col iW1 #-1 \n", 30.0f);
    Check_V_len(&w2, "item_item_col iW2 #-2 \n", 30.0f);

    // Скорость центра масс
    const Vector3 vc = (v2 * mass2 + v1 * mass1) / (mass2 + mass1);

    v1 = v1 - vc;
    v2 = v2 - vc;

    if (r1.DotD(n) > 0.0) {
        n *= -1.0f;
    }

    const Vector3 e1 = r1 / len1;
    const Vector3 e2 = r2 / len2;

    // tangent - касательная к нормали часть скорости, axial - проекция угловой скорости
    // на плечо, ortho - её касательная к нормали часть, повёрнутая вокруг плеча
    const Vector3 tangent1 = n.Cross(v1).Cross(n);
    const Vector3 axial1   = (dVector3(e1) * ww1.DotD(e1)).ToVector3();
    const Vector3 ortho1   = e1.Cross(n.Cross(ww1).Cross(n)).Cross(e1);
    const Vector3 rest1    = (ww1 - axial1) - ortho1;

    const Vector3 tangent2 = n.Cross(v2).Cross(n);
    const Vector3 axial2   = (dVector3(e2) * ww2.DotD(e2)).ToVector3();
    const Vector3 ortho2   = e2.Cross(n.Cross(ww2).Cross(n)).Cross(e2);
    const Vector3 rest2    = (ww2 - axial2) - ortho2;

    Vector3 arm1 = n.Cross(e1);
    Vector3 arm2 = n.Cross(e2);

    const float armLen1 = static_cast<float>(arm1.Length());
    const float armLen2 = static_cast<float>(arm2.Length());

    const float vn1 = static_cast<float>((-v1).DotD(n));
    int32 sign1     = 1;
    if (!(arm1.DotD(ortho1) > 0.0)) {
        sign1 = -1;
    }
    const float spin1    = static_cast<float>(ortho1.Length() * sign1);
    const float inerAvg1 = static_cast<float>(((static_cast<double>(iner1.z) + iner1.y) + iner1.x) * 0.33);

    const float vn2 = static_cast<float>((-v2).DotD(n));
    int32 sign2     = 1;
    if (!(arm2.DotD(ortho2) > 0.0)) {
        sign2 = -1;
    }
    const float spin2    = static_cast<float>(ortho2.Length() * sign2);
    const float inerAvg2 = static_cast<float>(((static_cast<double>(iner2.z) + iner2.y) + iner2.x) * 0.33);

    Matrix tensor1 = ScaleMatrixRows(inv1, iner1) * m1;
    Matrix tensor2 = ScaleMatrixRows(inv2, iner2) * m2;
    tensor1.pos    = gZeroVector;
    tensor2.pos    = gZeroVector;

    // Ветка 1 роняет результат во float, ветка 2 держит его в double до деления.
    float arm1Inertia = inerAvg1;
    if (armLen1 > 0.001) {
        arm1 /= armLen1;
        arm1Inertia = static_cast<float>(std::fabs(tensor1.TransformDir(arm1).DotD(arm1)));
    }
    double arm2Inertia = inerAvg2;
    if (armLen2 > 0.001) {
        arm2 /= armLen2;
        arm2Inertia = std::fabs(tensor2.TransformDir(arm2).DotD(arm2));
    }

    const float lever1 = static_cast<float>(static_cast<double>(armLen1) * len1 * mass1 / arm1Inertia);
    const float lever2 = static_cast<float>(static_cast<double>(armLen2) * len2 * mass2 / arm2Inertia);

    const double massTerm = (static_cast<double>(lever2) * armLen2 + 1.0) * mass1 / mass2 + static_cast<double>(lever1) * armLen1;
    const double num      = (static_cast<double>(spin2) * armLen2 * len2 + vn2) * (static_cast<double>(k) + 1.0) +
                       (-static_cast<double>(k) - 1.0) * spin1 * armLen1 * len1 + (massTerm - k) * vn1;
    const double impulse = num / (massTerm + 1.0) * 0.2;

    const float dVn1   = static_cast<float>(impulse - vn1);
    const float vn2New = static_cast<float>(vn2 - static_cast<double>(mass1) / mass2 * dVn1);

    Vector3 newV1 = n * static_cast<float>(std::fabs(impulse)) + tangent1;
    Vector3 newV2 = (-n) * std::fabs(vn2New) + tangent2;

    const float spinGain1 = static_cast<float>(static_cast<double>(lever1) / len1 * dVn1 + spin1);
    Vector3 newW1         = inv1.TransformDir((axial1 + rest1) + arm1 * spinGain1);

    const float spinGain2 = static_cast<float>((static_cast<double>(vn2New) - vn2) * (static_cast<double>(lever2) / len2) + spin2);
    Vector3 newW2         = inv2.TransformDir((axial2 + rest2) + arm2 * spinGain2);

    newV1 += vc;
    newV2 += vc;

    // Кинетическая энергия до (снимок mBoxVelocity/mBoxAngularVelocity) и после
    const Vector3& oldV1 = item->mBoxVelocity;
    const Vector3& oldW1 = item->mBoxAngularVelocity;
    const Vector3& oldV2 = other->mBoxVelocity;
    const Vector3& oldW2 = other->mBoxAngularVelocity;

    const float energyOld1 = static_cast<float>((oldV1.DotD(oldV1) * mass1 + (iner1 * oldW1).DotD(oldW1)) * 0.5);
    const float energyOld2 = static_cast<float>((oldV2.DotD(oldV2) * mass2 + (iner2 * oldW2).DotD(oldW2)) * 0.5);
    const float energyNew1 = static_cast<float>((newV1.DotD(newV1) * mass1 + (iner1 * newW1).DotD(newW1)) * 0.5);
    const float energyOld  = energyOld2 + energyOld1;
    float ratio            = static_cast<float>(((newV2.DotD(newV2) * mass2 + (iner2 * newW2).DotD(newW2)) * 0.5 + energyNew1) / energyOld);

    if (energyOld > 0.0 && ratio > 1.01) {
        ratio = static_cast<float>(1.0 / (ratio + 0.1));
        newV1 *= ratio;
        newV2 *= ratio;
        newW1 *= ratio;
        newW2 *= ratio;
    }

    ClampCollisionVelocity(&newW1);
    ClampCollisionVelocity(&newW2);

    if (Check_V(&newV1, 150.0f) || Check_V(&newV2, 150.0f) || Check_V(&newW1, 30.0f) || Check_V(&newW2, 30.0f)) {
        char colText[1000];
        std::snprintf(colText, sizeof(colText), "col.p=%f %f %f col.n=%f %f %f \nk=%f m1=%f m2=%f", static_cast<double>(col->mHitPoint.x), static_cast<double>(col->mHitPoint.y), static_cast<double>(col->mHitPoint.z), static_cast<double>(col->mHitNormal.x), static_cast<double>(col->mHitNormal.y), static_cast<double>(col->mHitNormal.z), static_cast<double>(k), static_cast<double>(mass1), static_cast<double>(mass2));

        const float iner1Y = iner1.y;
        const float iner2Y = iner2.y;

        char text1[1000];
        std::snprintf(text1, sizeof(text1), "\n%s \nV1=%f %f %f iW1=%f %f %f \nI1=%f %f %f\nout.V1=%f %f %f out.iW1=%f %f %f \nM1=%f %f %f \n%f %f %f \n%f %f %f \n%f %f %f ", static_cast<BlockAnmObj*>(item)->mModel->mName, static_cast<double>(v1.x), static_cast<double>(v1.y), static_cast<double>(v1.z), static_cast<double>(w1.x), static_cast<double>(w1.y), static_cast<double>(w1.z), static_cast<double>(iner1.x), static_cast<double>(iner1Y), static_cast<double>(iner1.z), static_cast<double>(oldV1.x), static_cast<double>(oldV1.y), static_cast<double>(oldV1.z), static_cast<double>(oldW1.x), static_cast<double>(oldW1.y), static_cast<double>(oldW1.z), static_cast<double>(m1.right.x), static_cast<double>(m1.right.y), static_cast<double>(m1.right.z), static_cast<double>(m1.front.x), static_cast<double>(m1.front.y), static_cast<double>(m1.front.z), static_cast<double>(m1.up.x), static_cast<double>(m1.up.y), static_cast<double>(m1.up.z), static_cast<double>(m1.pos.x), static_cast<double>(m1.pos.y), static_cast<double>(m1.pos.z));

        char text2[1000];
        std::snprintf(text2, sizeof(text2), "\n%s \nV2=%f %f %f iW2=%f %f %f \nI2=%f %f %f\nout.V2 %f %f %f out.iW2=%f %f %f \nM2=%f %f %f \n%f %f %f \n%f %f %f \n%f %f %f ", static_cast<BlockAnmObj*>(other)->mModel->mName, static_cast<double>(v2.x), static_cast<double>(v2.y), static_cast<double>(v2.z), static_cast<double>(w2.x), static_cast<double>(w2.y), static_cast<double>(w2.z), static_cast<double>(iner2.x), static_cast<double>(iner2Y), static_cast<double>(iner2.z), static_cast<double>(oldV2.x), static_cast<double>(oldV2.y), static_cast<double>(oldV2.z), static_cast<double>(oldW2.x), static_cast<double>(oldW2.y), static_cast<double>(oldW2.z), static_cast<double>(m2.right.x), static_cast<double>(m2.right.y), static_cast<double>(m2.right.z), static_cast<double>(m2.front.x), static_cast<double>(m2.front.y), static_cast<double>(m2.front.z), static_cast<double>(m2.up.x), static_cast<double>(m2.up.y), static_cast<double>(m2.up.z), static_cast<double>(m2.pos.x), static_cast<double>(m2.pos.y), static_cast<double>(m2.pos.z));

        char msg[2000];
        std::snprintf(msg, sizeof(msg), "item_item_col#5 \nV1_=%f %f %f iW1_=%f %f %f \nV2_=%f %f %f iW2_=%f %f %f \n%s%s%s", static_cast<double>(newV1.x), static_cast<double>(newV1.y), static_cast<double>(newV1.z), static_cast<double>(newW1.x), static_cast<double>(newW1.y), static_cast<double>(newW1.z), static_cast<double>(newV2.x), static_cast<double>(newV2.y), static_cast<double>(newV2.z), static_cast<double>(newW2.x), static_cast<double>(newW2.y), static_cast<double>(newW2.z), colText, text1, text2);
        WriteLogError(msg);
    }

    item->SetV(&newV1, "item_item_col #1");
    item->SetIW(&newW1, "item_item_col #3");
    other->SetV(&newV2, "item_item_col #2");
    other->SetIW(&newW2, "item_item_col #4");
}

} // namespace

// 0x57E260. n = col->mHitNormal, P = col->mHitPoint + (col->mRadius + 0.001)*n;
// d = pose.pos - P; новая pose.pos = P + (n x d) x n - проекция d на плоскость
// стены. Возврат всегда 0: вызыватель результат не читает.
int32 PerformWallCollision(MovingItem* item, const ColPoint* col, Matrix* outPose) {
    GetClampedFrameDt();

    const double t = static_cast<double>(col->mRadius) + 0.001;

    const Vector3& n  = col->mHitNormal;
    const Vector3& hp = col->mHitPoint;

    Matrix pose = item->mCollisionPose;

    const Vector3 p = hp + n * static_cast<float>(t);
    pose.pos        = p + n.Cross(pose.pos - p).Cross(n);

    *outPose = pose;

    // ---- импульс: гашение нормальной составляющей mBoxVelocity ----
    const Vector3& v = item->mBoxVelocity;

    const Vector3 normalPart = n * static_cast<float>(std::fabs(v.DotD(n)));
    const Vector3 tangent    = n.Cross(v).Cross(n);

    const Vector3 scaledNormal = normalPart * item->mRubberCollisionCoeff;

    Vector3 newV = tangent + scaledNormal;

    Check_V_len(&newV, "perform_wall_collision", 150.0f);
    item->SetV(&newV, "perform_wall_collision");
    return 0;
}

// 0x580840. Обёртка над PerformRoughCollision; коэффициент упругости -
// mRubberCollisionCoeff (у гладкой версии - mSlideCollisionCoeff).
int32 PerformItemWallRoughCollision(MovingItem* item, const Vector3* colPoint, const Vector3* colNormal) {
    Matrix bodyM    = item->mCollisionPose;
    Matrix invBodyM = bodyM.GetInverse();

    Vector3 outLinVel {};
    Vector3 outAngVel {};

    const Vector3 linVel     = item->mVelocity;
    const Vector3 angVel     = item->mAngularVelocity;
    const Vector3 invInertia = item->mBoxInertia;

    const float bounce = item->mRubberCollisionCoeff;
    const float mass   = item->mBoxMass;

    PerformRoughCollision(&bodyM, &invBodyM, &linVel, &angVel, &invInertia, colPoint, colNormal, mass, bounce, 0.0f, &outLinVel, &outAngVel);

    item->SetV(&outLinVel, "perform_mi_wall_rough_collision#1");
    item->SetIW(&outAngVel, "box_wall_mi_col#2");
    return 0;
}

// 0x580980. impulse = (|d|*m + |d|*m) / m считается в double без сокращения m/m:
// при m == 0 получается NaN. Длина скольжения сравнивается с нулём неокруглённой,
// NaN обнуляет скольжение. Коэффициент - mSlideCollisionCoeff, трение - 1.0f.
// У перевёрнутого тела (ось up ниже overturnedUpZ) импульс - |d| * overturnedFriction, без деления на массу.
int32 PerformItemWallSmoothCollision(MovingItem* item, const Vector3* colPoint, const Vector3* colNormal) {
    Matrix bodyM    = item->mCollisionPose;
    Matrix invBodyM = bodyM.GetInverse();

    const float mass   = item->mBoxMass;
    const float bounce = item->mSlideCollisionCoeff;

    const Vector3 linVel     = item->mVelocity;
    const Vector3 angVel     = item->mAngularVelocity;
    const Vector3 invInertia = item->mBoxInertia;

    Vector3 outLinVel {};
    Vector3 outAngVel {};

    bool separating = false;
    PerformSmoothCollision(colPoint, colNormal, &bodyM, &invBodyM, mass, bounce, 1.0f, &linVel, &angVel, &invInertia, &outLinVel, &outAngVel, &separating);

    const Vector3& n = *colNormal;

    // Точка контакта машины расходится (решатель скоростей не тронул), а центр идёт в поверхность:
    // тело каждый под-шаг заново упирается в неё и висит. Нормальная скорость центра гасится.
    const float inward = outLinVel.Dot(n);
    if (separating && inward < 0.0f && VehicleFromContactItem(item) != nullptr) {
        outLinVel -= n * inward;
    }

    // |(n . (outLinVel - linVel))| * m * 2 / m. Вместе с трением решателя 1.0 это трение около 2:
    // машине на боку или на крыше хватает overturnedFriction, чтобы скользить вдоль стены.
    const double a = std::fabs((dVector3(outLinVel) - dVector3(linVel)).Dot(dVector3(n)));
    float impulse  = static_cast<float>((a * mass + a * mass) / mass);
    if (bodyM.up.z < gItemWallSettings.overturnedUpZ) {
        impulse = static_cast<float>(a * gItemWallSettings.overturnedFriction);
    }

    const float normalDot = outLinVel.Dot(n);
    const Vector3 tangent = n.Cross(outLinVel).Cross(n);

    // Вычитание и одно округление во float
    const double slide = tangent.Length() - impulse;
    float slideF       = static_cast<float>(slide);
    if (!(slide >= 0.0)) { // и при NaN
        slideF = 0.0f;
    }

    const Vector3 dir = tangent.Normalized();

    Vector3 newV = n * normalDot + dir * slideF;

    item->SetV(&newV, "perform_mi_wall_smooth_collision#1");
    item->SetIW(&outAngVel, "mi_wall_smooth_col#2");
    return 0;
}

// Нормальная скорость точки контакта делится между линейной и угловой скоростью тела:
// J = -(1 + e) vn / (1/m + n.((I^-1 (r x n)) x r)). Вращающееся или клюющее тело не получает
// от поверхности лишних метров в секунду линейной скорости.
bool ApplyRigidContactImpulse(const Matrix& pose, float mass, const Vector3& inertia, const Vector3& point, const Vector3& normal, float restitution, Vector3* linVel, Vector3* angVel) {
    if (!(mass > 0.0f)) {
        return false;
    }
    const ContactBody body(pose, mass, inertia, point);
    const Vector3 n      = body.inv.TransformDir(normal);
    const Vector3 v      = body.inv.TransformDir(*linVel);
    const float approach = (v + angVel->Cross(body.arm)).Dot(n);
    if (!(approach < 0.0f)) {
        return false;
    }
    float effective    = 0.0f;
    const Vector3 spin = body.Spin(normal, &effective);
    if (!(effective > 0.0f)) {
        return false;
    }
    const float impulse = -(1.0f + restitution) * approach / effective;
    const Vector3 dLin  = n * (impulse / mass);
    const Vector3 dAng  = spin * impulse;
    if (!std::isfinite(dLin.x + dLin.y + dLin.z + dAng.x + dAng.y + dAng.z)) {
        return false;
    }
    *linVel += pose.TransformDir(dLin);
    *angVel += dAng;
    ClampCollisionVelocity(angVel);
    return true;
}

// 0x581850. outDelta = a->pos - b->pos; углы поворота (*a) * (*rot) с обнулённой
// строкой pos раскладываются с перестановкой компонент (rx -> z, ry -> x, rz -> y)
// и сменой знака x - без неё поворот пойдёт вокруг другой оси.
void ExtractPoseDelta(const Matrix* a, const Matrix* b, const Matrix* rot, Vector3* outDelta, Vector3* outRot) {
    *outDelta = a->pos - b->pos;

    Matrix full = (*a) * (*rot);
    full.pos    = gZeroVector;

    // Позиция раскладки не нужна
    float tmpX = 0.0f, tmpY = 0.0f, tmpZ = 0.0f;
    full.GetPosAndRot(&tmpX, &tmpY, &tmpZ,
        &outRot->z,  // rx
        &outRot->x,  // ry
        &outRot->y); // rz
    outRot->x = -outRot->x;
}

// ===========================================================================
// 0x581E20. NextBoxPoint выдаёт до 20 точек бокса; каждая переводится матрицей m и
// проверяется на плоскость (planePoint, planeNormal). Минимум обновляется и при NaN,
// гейт пробития - по double 0.001.
int32 ProbeBoxPointsAgainstPlane(MovingBox* box, const Matrix* m, const Vector3* planePoint, const Vector3* planeNormal, float* outMin, int32* outFlags, float* outDist) {
    // Массивы лежат вплотную, а граница проверяется только после выхода из цикла: если
    // бокс отдаст больше 20 точек, 21-я ляжет в world[0].
    struct {
        Vector3 pts[20];
        Vector3 world[20];
    } buf {};

    int32 count = 0;
    int32 hits  = 0;

    *outMin = 1.0f;

    // do-while по точкам
    while (box->NextBoxPoint(&buf.pts[count]) != 0) {
        const Vector3& p = buf.pts[count];
        Vector3& w       = buf.world[count];

        w = m->TransformPoint(p);

        if (outFlags != nullptr) {
            outFlags[count] = 0;
        }

        const double d = (w - *planePoint).DotD(*planeNormal);

        if (outDist != nullptr) {
            outDist[count] = static_cast<float>(d);
        }
        if (!(d >= *outMin)) { // включая NaN
            *outMin = static_cast<float>(d);
        }
        if (!(d >= 0.001)) { // double-литерал
            if (!(d >= *outMin)) {
                *outMin = static_cast<float>(d);
            }
            ++hits;
            if (outFlags != nullptr) {
                outFlags[count] = 1;
            }
            if (outDist != nullptr) {
                outDist[count] = static_cast<float>(d);
            }
        }

        ++count;
    }

    // Добивка хвоста: {flag = 0, dist = 1.0f}. При count >= 20 пропускается.
    if (count < 20) {
        for (int32 i = count; i < 20; ++i) {
            if (outFlags != nullptr) {
                outFlags[i] = 0;
            }
            if (outDist != nullptr) {
                outDist[i] = 1.0f;
            }
        }
    }

    return hits;
}

// 0x582040. Плоскость - снимок собственного ColPoint предмета (mLastContact), гейт -
// mShapeKind == 2.
int32 ProbeBoxPointsAgainstOwnHit(MovingBox* box, const Matrix* m, float* outMin, float* outDist) {
    MovingItem* const item = static_cast<MovingItem*>(box);

    const Vector3 hitPoint  = item->mLastContact.mHitPoint;
    const Vector3 hitNormal = item->mLastContact.mHitNormal;

    if (item->mShapeKind != MovingItem::kShapeBox) {
        return 0;
    }
    return ProbeBoxPointsAgainstPlane(box, m, &hitPoint, &hitNormal, outMin, nullptr, outDist);
}

// 0x581910. Сосед - col->mHitOwner, проверенный по реестру движущихся предметов.
// Гейт: mShapeKind соседа == 2 или == 1; иначе (и при nullptr) -
// PerformItemWallSmoothCollision по собственной точке контакта. Флаг 0x8000000
// пересобирает позу соседа: mCollisionPose = (RotationAboutAxis(rot, |rot|) *
// GetPosMatrix()) * Translation(pos), где (pos, rot) - разложение col->mMatrix с
// перестановкой компонент, отмасштабированное на scale. Сила удара - dt кадра.
void ResolveItemVsItemContact(MovingItem* item, ColPoint* col, int32 flags, float scale) {
    MovingItem* const other = MovingItem::ValidateRegistryPtr(
        static_cast<MovingItem*>(col->mHitOwner));

    if (other == nullptr || (other->mShapeKind != MovingItem::kShapeBox && other->mShapeKind != MovingItem::kShapeBall)) {
        // Плоскость - собственные mHitPoint / mHitNormal
        PerformItemWallSmoothCollision(item, &col->mHitPoint, &col->mHitNormal);
        return;
    }

    if ((flags & MovingItem::kContactHasOwnerMatrix) != 0) {
        Vector3 pos {};
        Vector3 rot {};
        col->mMatrix.GetPosAndRot(&pos.x, &pos.y, &pos.z,
            &rot.z,  // rx
            &rot.x,  // ry
            &rot.y); // rz
        rot.x = -rot.x;

        rot *= scale;
        pos *= scale;

        const Matrix trans = Matrix::Translation(pos.x, pos.y, pos.z);

        Matrix pose = other->GetPosMatrix();

        const float angle = static_cast<float>(rot.Length());

        const Matrix spin = Matrix::RotationAboutAxis(gZeroVector.x, gZeroVector.y, gZeroVector.z, rot, angle);

        const Matrix step     = spin * pose;
        other->mCollisionPose = step * trans;
    }

    ResolveItemItemCollision(item, col, other);

    if (other->mShapeKind == MovingItem::kShapeBox) {
        static_cast<MovingBox*>(other)->MarkAllRayCorners();
    }

    item->SendHit(other, col, static_cast<float>(GetClampedFrameDt()));
    item->mLastItemHitTime = static_cast<float>(GetGameTickCount());
}

// 0x57E4C0 - удар шара (mShapeKind == 1 = MOVE_BOX_AS_BALL) о стену. pose - вход,
// источник GetInverse.
//   tangent = (n x v) x n            - тангенциальная составляющая скорости;
//   normalImpulse = -(n.v) * mRubberCollisionCoeff;
//   slide = |tangent| - |normalImpulse - (n.v)| * 0.1;
//   slide > 0  -> контакт скользит: ось качения axis = invPose_rot * (n x nt)
//                 (nt - орт тангенса), w = axis*(slide/mBoxHalfLenA)
//                 + (w - axis*(axis.w)) * pow(0.7, dt*10);
//   иначе      -> slide := 0, w *= pow(0.8, dt*10);
//   v = nt*slide + n*normalImpulse.
// Множитель 0.1 - double, равный (double)0.1f. slide сравнивается с нулём в double,
// а множителем идёт округлённый slideF; NaN уходит в ветку затухания. Возврат всегда 0.
int32 PerformBallWallCollision(MovingItem* item, const ColPoint* col, const Matrix* pose) {
    const Vector3& n = col->mHitNormal;
    const Vector3 v  = item->mVelocity;
    const Vector3 w  = item->mAngularVelocity;

    // Начальные значения newV/newW перезаписываются целиком до чтения.
    Vector3 newV = v;
    Vector3 newW = w;

    const Vector3 tangent = n.Cross(v).Cross(n);

    const Vector3 nt = tangent.Normalized();

    const float dt = static_cast<float>(GetClampedFrameDt());

    const float dotNV = n.Dot(v);

    const double tangentLen = tangent.Length();

    // Произведение в double, роняется во float только при записи
    const double normalImpulse =
        -(static_cast<double>(dotNV) * item->mRubberCollisionCoeff);
    const float normalImpulseF = static_cast<float>(normalImpulse);

    const double slide = tangentLen -
                         std::fabs(normalImpulse - static_cast<double>(dotNV)) *
                             static_cast<double>(0.1f); // (double)0.1f
    float slideF = static_cast<float>(slide);

    if (slide > 0.0) { // NaN уходит в else
        const Matrix invPose = pose->GetInverse();

        // Поворотная часть invPose, применённая к n x nt.
        const Vector3 axis = invPose.TransformDir(n.Cross(nt));

        const Vector3 axisPart = axis * axis.Dot(w);

        const Vector3 restW = w - axisPart;

        // Деление в double, одно округление во float
        const float angularGain =
            static_cast<float>(static_cast<double>(slideF) / item->mBoxHalfLenA);

        // Результаты не используются.
        (void)axis.DotD(axisPart);
        (void)axisPart.Length();
        const Vector3 deadScaled = item->mBoxInertia * axis;
        (void)deadScaled.DotD(axis);

        const float damp =
            static_cast<float>(std::pow(0.7, static_cast<double>(dt) * 10.0f));

        newW = axis * angularGain + restW * damp;
    } else {
        const float damp = static_cast<float>(std::pow(0.8, static_cast<double>(dt) * 10.0f));
        slideF           = 0.0f;
        newW             = w * damp;
    }

    newV = nt * slideF + n * normalImpulseF;

    Check_V_len(&newV, "perform_bwc #1", 150.0f);
    item->SetV(&newV, "perform_bwc #2");
    item->SetIW(&newW, "perform_bwc #3");
    return 0;
}

// 0x588020 "AnmCol" - реакция заякоренного объекта сцены на удар: гнущиеся столбы,
// дорожные знаки, светофоры, радары и фонари (тип - mAnchorType). Возврат 1 -
// "объект сломан и импульс погашен", 0 - ничего не произошло.
// Главная ветка (типы 1/4/5/6):
//   1) импульс точки якоря p = (v + скорость от вращения) * масса, impact = |p|;
//   2) порог 20000 (у типов 5 и 6 - 40000); impact < 5000 - выход;
//      mAnchorDamage = max(предыдущего, clamp/порог);
//   3) поза пространства (своя * родительская); из точки якоря вниз пускается
//      отрезок 4..14 м: при попадании нормаль изгиба берётся от поверхности, иначе -
//      мировая вертикаль;
//   4) угол доворота: min((impact-5000)*1.5393804/(порог-5000), acos(cos между
//      толчком и вертикалью пространства)*0.9);
//   5) если довёрнутая поза "легла" (завал набок, угол > 120 градусов, разворот
//      толчка) - объект сломан: узел прячется, при impact > breakEnergy гасится
//      скорость предмета и возврат 1; поза - RotationZ(yaw - rx) *
//      RotationAboutAxis(ось, acos(...)*0.98);
//   6) новая поза кладётся в пространство и дважды рассылается по сети (старой и
//      новой матрицей).
// Тип 2 (гнущийся генератор дерева) - гладкое столкновение + ApplyTreeBend от
// потерянного импульса.
// impact сравнивается неокруглённым, дальше по телу идёт округлённый impactF.
// 1.5393804f и 0.64961201f - float, 0.9 / 0.98 / 2.0943951 - double.
int32 MovingItem::ProcessAnchorCollision() {
    // Значение 3 и всё вне 1..6 ведёт в общий выход с нулём.
    const int32 type = mAnchorType;

    if (type == kAnchorTree) {
        // Гнущийся генератор дерева.
        const Vector3 oldV = mVelocity;

        // Плоскость - собственный ColPoint предмета
        PerformItemWallSmoothCollision(this, &mLastContact.mHitPoint, &mLastContact.mHitNormal);

        // mMass читается после столкновения
        const float mass      = mMass;
        const Vector3 impulse = (oldV - mVelocity) * mass;

        ApplyTreeBend(&impulse, static_cast<BlockGenerator*>(mAnchorNode), 0);
        return 0;
    }
    if (type != kAnchorSign && type != kAnchorTrafficLight && type != kAnchorRadar && type != kAnchorLamp) {
        return 0;
    }

    BlockBase* const node   = mAnchorNode;
    BlockSpace* const space = mAnchorSpace;

    const Vector3 local = mAnchorLocalPoint;
    // Те же четыре байта, что начинают mAnchorNames, тип 5 читает как id VR-модуля
    int32 vrId = 0;
    std::memcpy(&vrId, mAnchorNames, sizeof(vrId));

    if (space == nullptr) {
        return 0;
    }

    // Точка якоря в мире и угловая скорость (R(mCollisionPoseInv) * mAngularMomentum) / mInertia
    const Matrix& am    = mCollisionPoseInv;
    const Vector3 world = am.TransformPoint(local);
    const Vector3 omega = am.TransformDir(mAngularMomentum) / mInertia;

    // Импульс точки якоря: (v + R(mPosMatrixA) * (omega x world)) * mMass
    const Vector3 impulse = (mPosMatrixA.TransformDir(omega.Cross(world)) + mVelocity) * mMass;

    const double impact = impulse.Length();
    const float impactF = static_cast<float>(impact);

    float threshold = 20000.0f;
    if (type == kAnchorRadar || type == kAnchorLamp) {
        threshold = 40000.0f;
    }
    // Кламп только при упорядоченном >; NaN остаётся impact'ом
    double clamped = impact;
    if (impact > (double)threshold) {
        clamped = threshold;
    }

    if (mAnchorHitType == kAnchorNone) {
        mAnchorHitType = type;
    }
    if (!((double)threshold * (double)mAnchorDamage >= clamped)) {
        mAnchorDamage = static_cast<float>(clamped / (double)threshold);
    }

    // Гейт 5000: NaN тоже уходит наружу
    if (!(impact >= 5000.0f)) {
        return 0;
    }

    // Три Identity (4 x Vector3::Vector3 + `rep movsd` из IdentityMatrix)
    Matrix spaceMatrix;
    Matrix parentMatrix;
    Matrix worldMatrix;

    GetBlockSpaceMatrix(space, &spaceMatrix);

    BlockContainer* const parentBlock = space->mParentBlock;
    if (parentBlock == nullptr) {
        char msg[200];
        std::sprintf(msg, "Space[%s] has no parent. (Node[%s])", space->mName, node->mName);
        WriteLogError(msg);
    }

    if (type == kAnchorRadar) {
        // VrStateObj::mSpawned для id из окна имён; база реестра - gMenuControls.
        // Результат GetById не проверяется на nullptr.
        void* const spawned =
            gMenuControls->GetTheGame()->mModuleRegistry.GetById(vrId)->mSpawned;
        if (spawned != nullptr) {
            // Флаг Hidden блочного подобъекта ItemNode
            static_cast<BlockAnmObj*>(static_cast<ItemNode*>(spawned))
                ->SetFlag(BlockFlag::Hidden);
        }
    }

    if (type == kAnchorLamp) {
        // Окно имён - две C-строки подряд. Длина не проверяется: имя от 40 символов
        // переполняет приёмник.
        char lampName[40];
        char headName[40];
        std::strcpy(lampName, mAnchorNames);
        std::strcpy(headName, mAnchorNames + std::strlen(mAnchorNames) + 1);

        BlockBase* const lamp = BlockContainer::FindBlockByName(nullptr, lampName);
        if (lamp != nullptr) {
            static_cast<BlockLamp*>(lamp)->mEmitsLight = 0;
        }
        BlockBase* const head = BlockContainer::FindBlockByName(nullptr, headName);
        if (head != nullptr) {
            head->SetFlag(BlockFlag::Hidden);
        }
    }

    if (type == kAnchorRadar || type == kAnchorLamp) {
        // Имя родителя узла вида "e_<блок>" -> найти <блок> и переключить в нём
        // блок-ссылку "RadarHeadOn" / "FonarHeadOn" на список 1
        BlockContainer* const nodeParent = node->mParentBlock;
        if (nodeParent != nullptr && nodeParent->mName != nullptr &&
            std::strncmp(nodeParent->mName, "e_", 2) == 0) {
            // Длина не проверяется: имя от 40 символов переполняет приёмник.
            char full[40];
            std::strcpy(full, nodeParent->mName);
            if (static_cast<int32>(std::strlen(full)) > 2) {
                char stripped[40];
                std::strcpy(stripped, full + 2);
                BlockBase* const owner = BlockContainer::FindBlockByName(nullptr, stripped);
                if (owner != nullptr) {
                    BlockBase* head = nullptr;
                    if (type == kAnchorRadar) {
                        head = BlockContainer::FindBlockByName(
                            static_cast<BlockContainer*>(owner), "RadarHeadOn");
                    }
                    if (type == kAnchorLamp) {
                        head = BlockContainer::FindBlockByName(
                            static_cast<BlockContainer*>(owner), "FonarHeadOn");
                    }
                    BlockRef::SetActiveList(head, 1); // null-безопасна
                }
            }
        }
    }

    SpaceGetMatrixIfSpace(static_cast<BlockSpace*>(parentBlock), &parentMatrix);

    worldMatrix     = spaceMatrix * parentMatrix;
    worldMatrix.pos = gZeroVector;

    Vector3 normal = gWorldUp;
    Vector3 hitPoint {};

    // Нормированный импульс и его горизонтальная часть (gWorldUp x dir) x gWorldUp
    const Vector3 dir     = impulse / impactF;
    const Vector3 tangDir = normal.Cross(dir).Cross(normal).Normalized();

    // Комната для отрезка [mPosMatrixA.pos -> mLastContact.mHitPoint]
    BlockRoom* const room = ResolveRoomForBoxSegment(
        static_cast<BlockContainer*>(mBlockA), &mPosMatrixA.pos, &mLastContact.mHitPoint);

    // Отрезок пробы: старт = parentMatrix.pos + gWorldUp*4,
    // конец = старт + (tangDir - gWorldUp)*10
    Vector3 segStart = parentMatrix.pos + gWorldUp * 4.0f;
    Vector3 segEnd   = segStart + (tangDir - gWorldUp) * 10.0f;

    // При промахе outPoint/outNormal не трогаются
    if ((ProbeSceneSegmentHit(room, &segStart, &segEnd, &hitPoint, &normal) & kColHit) != 0) {
        const Vector3 h = hitPoint - parentMatrix.pos;
        normal          = h.Cross(gWorldUp).Cross(h).Normalized();
    } else {
        hitPoint = parentMatrix.pos + tangDir;
    }

    // Направление толчка: ((normal x dir) x normal), нормированное.
    const Vector3 push = normal.Cross(dir).Cross(normal).Normalized();

    // Пространство уже завалено набок - работать не с чем (NaN тоже сюда)
    if (!(worldMatrix.up.z >= 0.5f)) {
        return 0;
    }

    const Matrix invWorld = worldMatrix.GetInverse();

    // Ось качения в системе пространства
    const Vector3 axis = invWorld.TransformDir(worldMatrix.up.Cross(push).Normalized());

    // maxAngle = acos(push . worldMatrix.up) * 0.9
    const double dotPushUp = push.DotD(worldMatrix.up);
    const double maxAngle  = std::acos(dotPushUp) * 0.9;

    const double range = (double)threshold - 5000.0f;
    float angle        = static_cast<float>(((double)impactF - 5000.0f) * 1.5393804f / range);
    // breakEnergy считается до клампа угла и по неклампленному maxAngle
    const float breakEnergy = static_cast<float>((range * maxAngle) * 0.64961201f);
    if ((double)angle > maxAngle) { // NaN оставляет angle
        angle = static_cast<float>(maxAngle);
    }

    int32 broken = 0;

    // result = RotationAboutAxis(gZeroVector, axis, angle) * spaceMatrix
    Matrix result          = Matrix::RotationAboutAxis(gZeroVector.x, gZeroVector.y, gZeroVector.z, axis, angle) * spaceMatrix;
    const Matrix candidate = result * parentMatrix;

    bool breakIt = !(normal.DotD(candidate.up) >= 0.5f) || (double)angle > 2.0943951023931953;
    if (!breakIt) {
        if (!(push.DotD(candidate.up) >= 0.0)) { // NaN проходит внутрь
            if (dotPushUp > 0.0) {
                breakIt = true;
            }
        }
        if (!breakIt && !(candidate.up.z >= 0.5f)) {
            breakIt = true;
        }
    }

    if (breakIt) {
        // Объект сломан.
        node->SetFlag(BlockFlag::Hidden);

        const Vector3 b3 = normal.Cross(normal.Cross(candidate.up).Cross(normal));
        Vector3 fallDir  = parentMatrix.TransformDir(b3);

        if ((double)impactF > (double)breakEnergy) {
            const float keepF  = static_cast<float>(1.0f - (double)breakEnergy / impactF);
            const Vector3 newV = mVelocity * keepF;
            SetV(&newV, "AnmCol#1");

            const Vector3 newW = mAngularVelocity * keepF;
            SetIW(&newW, "AnmCol#2");

            broken = 1;

            if (!((double)impactF > (double)threshold)) {
                const float ratio = static_cast<float>((double)impactF / threshold);
                const float rest  = static_cast<float>(1.0f - (double)ratio);
                fallDir           = axis * ratio + fallDir * rest;
            } else {
                fallDir = axis;
            }
        }
        // fallDir дальше не читается.
        (void)fallDir;

        // atan2(p.x, p.y) со сменой знака
        const float yaw = static_cast<float>(-std::atan2((double)impulse.x,
            (double)impulse.y));

        // Нужен только rx
        float posX = 0.0f, posY = 0.0f, posZ = 0.0f;
        float rotX = 0.0f, rotY = 0.0f, rotZ = 0.0f;
        parentMatrix.GetPosAndRot(&posX, &posY, &posZ, &rotX, &rotY, &rotZ);

        // acos(push . parentMatrix.up) * 0.98
        const float fallAngle =
            static_cast<float>(std::acos(push.DotD(parentMatrix.up)) * 0.98);

        const Matrix spin = Matrix::RotationAboutAxis(gZeroVector.x, gZeroVector.y, gZeroVector.z, axis, fallAngle);
        result            = Matrix::RotationZ(static_cast<float>((double)yaw - rotX)) * spin;

        if (type == kAnchorTrafficLight) {
            // Светофор: погасить блок-ссылку "TL_operative" (список 0)
            BlockContainer* const nodeParent = node->mParentBlock;
            if (nodeParent != nullptr && nodeParent->mName != nullptr &&
                std::strncmp(nodeParent->mName, "e_", 2) == 0) {
                char full[40];
                std::strcpy(full, nodeParent->mName);
                if (static_cast<int32>(std::strlen(full)) > 2) {
                    char stripped[40];
                    std::strcpy(stripped, full + 2);
                    BlockBase* const owner =
                        BlockContainer::FindBlockByName(nullptr, stripped);
                    if (owner != nullptr) {
                        // Результат поиска проверяет на nullptr сама SetActiveList
                        BlockRef::SetActiveList(
                            BlockContainer::FindBlockByName(
                                static_cast<BlockContainer*>(owner), "TL_operative"),
                            0);
                    }
                }
            }
        }
    }

    SetBlockSpaceMatrix(space, BlockSpace::kMatrixSet, &result);
    SendSignFallNetMessage(space->mName, &spaceMatrix); // старая поза
    SendSignFallNetMessage(space->mName, &result);      // новая поза
    return broken;
}

// 0x586AD0. Блок: +0x00 netId (mNetMessageId), +0x04 подтип 12 (receiveSignFall),
// +0x08 имя с завершающим нулём, затем Matrix позы (0x30 байт); наружу уходит ровно
// strlen(name) + 9 + 0x30 байт.
void MovingItem::SendSignFallNetMessage(const char* name, const Matrix* pose) {
    InetMessage msg;

    char payload[244] {};

    const int32 netId = mNetMessageId;
    std::memcpy(payload, &netId, sizeof(netId));

    const int32 subType = kItemMsgSignFall;
    std::memcpy(payload + 4, &subType, sizeof(subType));

    const size_t nameLen = std::strlen(name);
    std::memcpy(payload + 8, name, nameLen + 1);
    std::memcpy(payload + 8 + nameLen + 1, pose, 0x30);

    const int32 size = static_cast<int32>(nameLen) + 9 + 0x30;
    msg.AddDataBlock(gInetMsgIdBase, payload, size);
    gViewProvider->SendMsgToAllPlayers(&msg);
}
