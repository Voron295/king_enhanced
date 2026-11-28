#pragma once
#include "core/common.h"
#include "game/blocks/collision/ColPoint.h"
#include "math/Matrix.h"

// Пер-колёсное состояние контакта/подвески (Car_V::mWheels; ProcessWheelSuspension
// пишет контакт по колесу и целиком копирует в mWheelsSnapshot при отсутствии контакта).
struct WheelContact {
    Vector3 mContactPoint;    // точка контакта колеса (выход IntersectSegmentPlane)
    Vector3 mContactNormal;   // нормаль контакта (= *axis)
    int16 mHasContact {};     // флаг контакта (1 = есть)
    int16 mContactPending {}; // дебаунс контакта: первый hit только помечается,
                              //        коммит со второго кадра (ProbeWheelGround)
    ColPoint mStoredHit;      // сохранённый результат коллизии колеса:
                              // ProcessWheels пишет сюда полный ColPoint, plane-fallback переиспользует его как шаблон;
                              // mHitShapeParams - дескриптор формы контакта (сцепка прицепа в UpdateSaddleGravity)
    void* mProbeRoot {};      // корень поиска (BlockContainer*) пробы колеса

    // 0x4EE560 - mContactNormal = gWorldUp
    WheelContact();
};
