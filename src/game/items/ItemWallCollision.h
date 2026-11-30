#pragma once
#include "core/common.h"
#include "math/Matrix.h"
#include "math/Vector3.h"

class ColPoint;
class MovingBox;
class MovingItem;

// Коллизия "предмет - стена" и "предмет - предмет": поддерево MovingItem::MoveItem23.
// Все функции свободные, с явным указателем на объект.

// 0x57E260 - вытолкнуть предмет из стены и погасить нормальную составляющую
// скорости. outPose получает mCollisionPose предмета со сдвинутой строкой pos.
int32 PerformWallCollision(MovingItem* item, const ColPoint* col, Matrix* outPose);

// 0x580840 - обёртка над PerformRoughCollision.
int32 PerformItemWallRoughCollision(MovingItem* item, const Vector3* colPoint, const Vector3* colNormal);

// 0x580980 - обёртка над PerformSmoothCollision.
int32 PerformItemWallSmoothCollision(MovingItem* item, const Vector3* colPoint, const Vector3* colNormal);

// Жёсткий удар тела о неподвижную точку: один импульс по нормали, упругость restitution.
// Скорость линейная мировая, угловая - в осях тела и после удара сжимается ClampCollisionVelocity,
// inertia - диагональ тензора инерции тела.
// Возврат false: точка не сближается или импульс не определён, скорости не тронуты.
bool ApplyRigidContactImpulse(const Matrix& pose, float mass, const Vector3& inertia, const Vector3& point, const Vector3& normal, float restitution, Vector3* linVel, Vector3* angVel);

// 0x581850 - разложить относительный сдвиг двух поз: outDelta = a->pos - b->pos,
// outRot = углы (a * rot) с обнулённой строкой pos в переставленном порядке компонент.
void ExtractPoseDelta(const Matrix* a, const Matrix* b, const Matrix* rot, Vector3* outDelta, Vector3* outRot);

// 0x581E20 - прогнать все точки бокса через плоскость (planePoint, planeNormal).
// outMin (обязателен) - минимальная знаковая дистанция, стартует с 1.0f.
// outFlags (может быть nullptr) - на точку 0/1 "пробила ли плоскость".
// outDist (может быть nullptr) - знаковая дистанция на точку.
// Хвост массивов до 20 записей добивается {flag = 0, dist = 1.0f}.
// Возврат - число пробивших точек.
int32 ProbeBoxPointsAgainstPlane(MovingBox* box, const Matrix* m, const Vector3* planePoint, const Vector3* planeNormal, float* outMin, int32* outFlags, float* outDist);

// 0x582040 - то же, но плоскость берётся из собственного ColPoint предмета
// (mLastContact: mHitPoint / mHitNormal) и только при mShapeKind == 2. Иначе 0.
int32 ProbeBoxPointsAgainstOwnHit(MovingBox* box, const Matrix* m, float* outMin, float* outDist);

// 0x581910 - разрешить контакт "предмет о предмет": найти соседа по mHitOwner, при
// флаге 0x8000000 пересобрать его позу, позвать ResolveItemItemCollision и нанести
// удар слотом 50. Если сосед не найден или не физический - PerformItemWallSmoothCollision.
void ResolveItemVsItemContact(MovingItem* item, ColPoint* col, int32 flags, float scale);

// 0x57E4C0 - ветка "предмет-шар" (mShapeKind == 1 = MOVE_BOX_AS_BALL) при пустом
// mHitOwner: удар шара о стену - тангенциальное скольжение, качение и затухание
// угловой скорости через pow(0.7/0.8, dt*10). pose - вход (источник GetInverse).
int32 PerformBallWallCollision(MovingItem* item, const ColPoint* col, const Matrix* pose);
