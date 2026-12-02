#include "game/world/Enclosure.h"

#include "game/blocks/BlockContainer.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/world/CollisionQuery.h"

#include <algorithm>
#include <cmath>

namespace {

const float kLift      = 1.0f;      // точка пробы - над центром машины
const float kRoofStart = 0.5f;      // вертикальный луч начинается над точкой
const float kRoofReach = 30.0f;     // крыша считается до этой высоты
const float kWallReach = 20.0f;     // стена считается до этого расстояния
const float kWallRise  = 0.087f;    // боковой луч поднят на 5 градусов: свой уклон дороги - не стена
const float kDiagonal  = 0.785398f; // боковые лучи: поперёк, 45 градусов вперёд и назад
const int32 kRoofRays  = 5;
const int32 kWallRays  = 3;
// Три луча крыши из пяти и два стены из трёх - уже полностью: один луч в шов или
// просвет фонаря не роняет оценку посреди тоннеля
const float kFullShare  = 0.6f;
const float kNearWall   = 8.0f;  // стена ближе - полный вес стороны
const float kFarWall    = 20.0f; // дальше - нулевой
const float kWeakSide   = 0.7f;  // улица: вес слабой стороны
const float kStrongSide = 0.3f;  // и сильной: одна стена у дороги значит мало
// Смещения вертикальных лучей: поперёк и вдоль курса, м
const float kRoofOffsets[kRoofRays][2] = {{0.0f, 0.0f}, {3.0f, 0.0f}, {-3.0f, 0.0f}, {0.0f, 5.0f}, {0.0f, -5.0f}};
const float kWallAngles[kWallRays]     = {0.0f, kDiagonal, -kDiagonal};
// Крыша ещё и так далеко впереди и позади - длинный крытый проезд: тоннель и без стен в
// досягаемости (широкий подземный проезд); мост для этого слишком узок
const float kLongRoof = 15.0f;

// Ближайшее попадание отрезка a -> b в любую из коллизий, доля длины; 1 - мимо
float Trace(BlockContainer* room, const Vector3& a, const Vector3& b) {
    const Vector3 d  = b - a;
    const float len2 = d.x * d.x + d.y * d.y + d.z * d.z;
    if (len2 <= 0.0f) {
        return 1.0f;
    }
    float best = 1.0f;
    // Проба игры по умолчанию возвращает первое пересечение отрезка, а нужно ближайшее
    const auto take = [&](const ColPoint& q) {
        const Vector3& hit = q.mHitPoint;
        const float t      = ((hit.x - a.x) * d.x + (hit.y - a.y) * d.y + (hit.z - a.z) * d.z) / len2;
        if (t >= 0.0f && t < best) {
            best = t;
        }
    };
    ColPoint q;
    q.mMatrix   = kIdentityMatrix;
    q.mSegStart = a;
    q.mSegEnd   = b;
    q.mRadius   = 0.0f;
    if (TraceRoadCollision(room, kColQueryGeometry | kColQueryNearest, q) & kColHit) {
        take(q);
    }
    ColPoint o;
    o.mMatrix   = kIdentityMatrix;
    o.mSegStart = a;
    o.mSegEnd   = b;
    o.mRadius   = 0.0f;
    if (TraceObjCollision(room, kColQueryGeometry | kColQueryNearest, o) & kColHit) {
        take(o);
    }
    return best;
}

// Поверхность видна только с лицевой стороны: свод тоннеля пробуется в обе стороны. У
// обратного луча ближайшей к a берётся последняя поверхность - одна крыша над точкой
float TraceBothWays(BlockContainer* room, const Vector3& a, const Vector3& b) {
    float t       = Trace(room, a, b);
    const float u = Trace(room, b, a);
    if (u < 1.0f && 1.0f - u < t) {
        t = 1.0f - u;
    }
    return t;
}

float Full(float share) {
    return (std::min)(share / kFullShare, 1.0f);
}

// Вес стороны по расстоянию до её стен
float NearWeight(float distance) {
    if (distance <= kNearWall) {
        return 1.0f;
    }
    if (distance >= kFarWall) {
        return 0.0f;
    }
    return (kFarWall - distance) / (kFarWall - kNearWall);
}

} // namespace

bool ProbeEnclosure(BlockBase* room, const Vector3& pos, const Vector3& front, Enclosure* out) {
    *out = {};
    if (!room) {
        return false;
    }
    BlockContainer* const tree = static_cast<BlockContainer*>(room);
    float fx                   = front.x;
    float fy                   = front.y;
    const float flat           = std::sqrt(fx * fx + fy * fy);
    if (flat < 1e-3f) {
        fx = 0.0f;
        fy = 1.0f;
    } else {
        fx /= flat;
        fy /= flat;
    }
    // Вправо от курса
    const float rx      = fy;
    const float ry      = -fx;
    const Vector3 probe = {pos.x, pos.y, pos.z + kLift};

    const auto roofAt = [&](float across, float along) {
        const float x = probe.x + rx * across + fx * along;
        const float y = probe.y + ry * across + fy * along;
        return TraceBothWays(tree, {x, y, probe.z + kRoofStart}, {x, y, probe.z + kRoofReach});
    };
    int32 roofs     = 0;
    float heightSum = 0.0f;
    for (const auto& offset : kRoofOffsets) {
        const float t = roofAt(offset[0], offset[1]);
        if (t < 1.0f) {
            ++roofs;
            heightSum += kRoofStart + t * (kRoofReach - kRoofStart);
        }
    }
    const bool longRoof = roofs == kRoofRays && roofAt(0.0f, kLongRoof) < 1.0f && roofAt(0.0f, -kLongRoof) < 1.0f;

    // Наружу: стена, обращённая к дороге, видна с дороги
    const float rayLength = kWallReach * std::sqrt(1.0f + kWallRise * kWallRise);
    int32 hits[2]         = {};
    float sideDist[2]     = {};
    for (int32 side = 0; side < 2; ++side) {
        const float sign = side ? 1.0f : -1.0f;
        for (float angle : kWallAngles) {
            const float dx    = sign * rx * std::cos(angle) + fx * std::sin(angle);
            const float dy    = sign * ry * std::cos(angle) + fy * std::sin(angle);
            const Vector3 end = {probe.x + dx * kWallReach, probe.y + dy * kWallReach, probe.z + kWallReach * kWallRise};
            const float t     = Trace(tree, probe, end);
            if (t < 1.0f) {
                ++hits[side];
                sideDist[side] += t * rayLength;
            }
        }
    }

    out->cover        = static_cast<float>(roofs) / kRoofRays;
    out->roofHeight   = roofs ? heightSum / roofs : 0.0f;
    out->left         = static_cast<float>(hits[0]) / kWallRays;
    out->right        = static_cast<float>(hits[1]) / kWallRays;
    const int32 walls = hits[0] + hits[1];
    out->wallDistance = walls ? (sideDist[0] + sideDist[1]) / walls : 0.0f;

    const float cover = Full(out->cover);
    const float left  = Full(out->left);
    const float right = Full(out->right);
    const float both  = (std::min)(left, right);
    // Длинная крыша - тоннель и без стен в досягаемости
    const float walled    = longRoof ? 1.0f : both;
    out->tunnel           = cover * walled;
    const float nearL     = hits[0] ? left * NearWeight(sideDist[0] / hits[0]) : 0.0f;
    const float nearR     = hits[1] ? right * NearWeight(sideDist[1] / hits[1]) : 0.0f;
    const float roofOnly  = cover * (1.0f - walled);
    const float wallsOnly = (1.0f - cover) * (kWeakSide * (std::min)(nearL, nearR) + kStrongSide * (std::max)(nearL, nearR));
    out->open             = (std::max)(roofOnly, wallsOnly);
    return true;
}
