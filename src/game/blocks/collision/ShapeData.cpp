#include "game/blocks/collision/ShapeData.h"

#include "core/Log.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/blocks/collision/ShapeFace.h"
#include "io/GameFile.h"
#include "math/BoundSphere.h"
#include "math/EngineAxes.h"
#include "math/Plane.h"
#include "math/Vector4.h"

#include <cmath>
#include <cstdio>

// 0x5F8B80
// Payload по mType; для типа 7 mCount уже прочитан вызывающим (BlockCollisionShape::ReadFromFile)
int ShapeData::ReadFromFile(FILE* f) {
    switch (mType) {
        case kShapeSphere:
        case kShapeSphereOutside:
        case kShapePlane: {
            // Сфера (центр + радиус) или плоскость (нормаль + d)
            Vector4* d = new Vector4;
            mData      = d;
            ReadVector4FromFile(*d, f);
            break;
        }
        case kShapeCylinder:
        case kShapeCylinderOutside: {
            // Цилиндр; в файле последние два float в порядке halfLen, radius
            ShapeCylinder* d = new ShapeCylinder;
            mData            = d;
            ReadVectorFromFile(d->mCenter, f);
            ReadVectorFromFile(d->mAxis, f);
            d->mHalfLen = ReadFloatFromFile(f);
            d->mRadius  = ReadFloatFromFile(f);
            break;
        }
        case kShapeFaces: {
            // Выпуклые грани
            mCount           = ReadIntFromFile(f);
            ShapeFace* faces = new ShapeFace[mCount];
            mData            = faces;
            for (int32 i = 0; i < mCount; ++i) {
                faces[i].ReadFromFile(f);
            }
            break;
        }
        case kShapePolyline: {
            // Полилиния (mCount точек); подряд идущие дубликаты логируются
            Vector3* pts = new Vector3[mCount];
            mData        = pts;
            for (int32 i = 0; i < mCount; ++i) {
                ReadVectorFromFile(pts[i], f);
                if (i > 0 && pts[i].ApproxEquals(pts[i - 1])) {
                    char msg[120];
                    sprintf(msg, "Point is equivalent in sequence %f %f %f", pts[i].x, pts[i].y, pts[i].z);
                    LogError(msg);
                }
            }
            break;
        }
        default:
            break;
    }
    return 1;
}

namespace {

// Векторные примитивы с фиксированными формулами и порядком суммирования - важно для повторяемости
// float-арифметики коллизий; normalize обнуляет вектор короче 1e-5
inline double VDot(const Vector3& a, const Vector3& b) {
    return a.z * b.z + a.y * b.y + a.x * b.x;
}
inline double VLen(const Vector3& v) {
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}
inline Vector3 VSub(const Vector3& a, const Vector3& b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}
inline Vector3 VAdd(const Vector3& a, const Vector3& b) {
    return {a.x + b.x, a.y + b.y, a.z + b.z};
}
inline Vector3 VScale(const Vector3& v, double s) {
    return {(float)(v.x * s), (float)(v.y * s), (float)(v.z * s)};
}
inline Vector3 VNeg(const Vector3& v) {
    return {-v.x, -v.y, -v.z};
}
inline Vector3 VCross(const Vector3& a, const Vector3& b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
inline Vector3 VNorm(const Vector3& v) {
    float len = (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    if (len >= 1e-5f) {
        return {v.x / len, v.y / len, v.z / len};
    }
    return {};
}

// Точка внутри выпуклого многоугольника грани: знак тройного произведения
// dot(cross(prev, cur), ref) для каждого ребра; ref = cross(pN-1 - c, p0 - c).
// thresh = 0.0 (заметаемая ветвь), -1e-5 (тонкий луч).
bool PointInFace(const ShapeFace* face, const Vector3& c, double thresh) {
    int count          = face->mPointCount;
    const Vector3* pts = face->mPoints;
    Vector3 ref        = VCross(VSub(pts[count - 1], c), VSub(pts[0], c));
    Vector3 prev       = VSub(pts[0], c);
    for (int i = 1; i < count; ++i) {
        Vector3 cur = VSub(pts[i], c);
        if (VDot(VCross(prev, cur), ref) < thresh) {
            return false;
        }
        prev = cur;
    }
    return true;
}

// 0x5F5300 - сегмент против плоскости одной выпуклой грани. Ветвь colFlags & kColQuerySweep - заметаемая сфера
// (плоскость сдвинута на radius), иначе тонкий луч. При попадании в тело грани: p0 = точка контакта, p1 = нормаль грани
int TestFacePlane(int colFlags, const ShapeFace* face, Vector3& p0, Vector3& p1, float radius) {
    const Vector3& n = face->mPlane.normal;
    float d          = face->mPlane.dist;
    Vector3 seg      = VSub(p1, p0);
    if (VDot(seg, n) > 1e-5) {
        return 0;
    }
    double dp0 = VDot(p0, n);
    if (colFlags & kColQuerySweep) {
        // NaN режется
        if (!(d + dp0 >= -1e-5)) {
            return 0;
        }
        if (VDot(p1, n) + d - radius > 1e-5) {
            return 0;
        }
        double denom = VDot(seg, n);
        if (fabs(denom) < 1e-5) {
            denom = (denom <= 0.0) ? -1e-5 : 1e-5;
        }
        // t хранится во float и дальше участвует float'ом в сравнениях и произведениях
        float t = (float)(-((d - radius + dp0) / denom));
        // t < 0 или NaN - промах; t > 1 - промах
        if (!(t >= 0.0f) || t > 1.0f) {
            return 0;
        }
        // Точки контакта: x-произведение не округляется до сложения, y/z округляются до float
        Vector3 contact;
        contact.x = (float)((double)seg.x * t + p0.x);
        contact.y = (float)((double)seg.y * t) + p0.y;
        contact.z = (float)((double)seg.z * t) + p0.z;
        // Тест содержания идёт по центру заметающей сферы (contact - radius*n), а не по точке на плоскости:
        // иначе множество попаданий у краёв грани едет на radius
        Vector3 center = VSub(contact, VScale(n, radius));
        if (!PointInFace(face, center, 0.0)) {
            return 0;
        }
        p1 = n;
        p0 = center;
        return 1;
    }
    // Тонкий луч
    // NaN режется
    if (!(dp0 + d >= -1e-5)) {
        return 0;
    }
    if (VDot(p1, n) + d > 1e-5) {
        return 0;
    }
    double denom = VDot(seg, n);
    double t     = (fabs(denom) >= 1e-4) ? -((dp0 + d) / denom) : 0.5;
    // t > 1.00001 - промах, t < -1e-5 или NaN - промах
    if (t > 1.00001 || !(t >= -1e-5)) {
        return 0;
    }
    // Произведения seg*t в тонкой ветви не округляются до сложения
    Vector3 contact;
    contact.x = (float)((double)seg.x * t + p0.x);
    contact.y = (float)((double)seg.y * t + p0.y);
    contact.z = (float)((double)seg.z * t + p0.z);
    // Broadphase-отсев: контакт дальше mMaxRadius от центроида грани - промах. Без него сегмент в эпсилон-полосе
    // плоскости даёт контакт на бесконечном продолжении плоскости, и численно нестабильный PointInFace
    // спорадически его пропускает (невидимая стена). NaN дистанции - тоже промах
    double cdx  = (double)contact.x - face->mCentroid.x;
    double cdy  = (double)contact.y - face->mCentroid.y;
    double cdz  = (double)contact.z - face->mCentroid.z;
    double dist = sqrt((cdx * cdx + cdy * cdy) + cdz * cdz);
    if (!(face->mMaxRadius >= dist)) {
        return 0;
    }
    if (!PointInFace(face, contact, -1e-5)) {
        return 0;
    }
    p0 = contact;
    p1 = n;
    return 1;
}

// 0x5F4AC0 - fallback заметаемой сферы для выпуклой грани: sweep против рёбер (цилиндры) и вершин (сферы).
// Зовётся только при colFlags & kColQuerySweep, когда тест плоскостей всех граней промахнулся. Нормаль ребра =
// normalize(hit - edgeDir*s) без вычитания опорной вершины
int TestFaceEdgesVerts(const ShapeFace* face, Vector3& p0, Vector3& p1, float radius) {
    const Vector3& n = face->mPlane.normal;
    float d          = face->mPlane.dist;
    Vector3 seg      = VSub(p1, p0);
    if (VDot(seg, n) > 1e-5) {
        return 0;
    }
    if (VDot(p0, n) + d < -1e-5 || VDot(p1, n) + d - radius > 1e-5) {
        return 0;
    }
    double segLen      = VLen(seg);
    Vector3 dir        = VNorm(seg);
    int count          = face->mPointCount;
    const Vector3* pts = face->mPoints;
    double radSqr      = (double)radius * radius;

    if (count > 0) {
        // Рёбра как заметаемые цилиндры
        for (int cur = 0; cur < count; ++cur) {
            int nxt      = (cur + 1 >= count) ? 0 : cur + 1;
            Vector3 edge = VNorm(VSub(pts[nxt], pts[cur]));
            double edp   = VDot(edge, dir);
            double A     = VDot(dir, dir) - edp * edp;
            Vector3 oc   = VSub(p0, pts[cur]);
            double oce   = VDot(oc, edge);
            double B     = 2.0 * (VDot(oc, dir) - oce * edp);
            double C     = VDot(oc, oc) - oce * oce - radSqr;
            if (B * B > A * C * 4.0) {
                double sq    = sqrt(B * B - A * C * 4.0);
                double denom = A + A;
                double t1    = (-B - sq) / denom;
                double t2    = (sq - B) / denom;
                double tt    = (t2 < t1) ? t2 : t1;
                if (tt >= 0.0 && tt <= segLen) {
                    Vector3 hit = VAdd(p0, VScale(dir, tt));
                    double s    = VDot(VSub(hit, pts[cur]), edge);
                    if (s >= 0.0 && VLen(VSub(pts[nxt], pts[cur])) >= s) {
                        p1 = VNorm(VSub(hit, VScale(edge, s)));
                        p0 = VSub(hit, VScale(p1, radius));
                        return 1;
                    }
                }
            }
        }
        // Вершины как заметаемые сферы
        for (int v = 0; v < count; ++v) {
            Vector3 oc = VSub(p0, pts[v]);
            double B   = 2.0 * VDot(oc, dir);
            double C   = VDot(oc, oc) - radSqr;
            if (B * B >= 4.0 * C) {
                double t = (-B - sqrt(B * B - 4.0 * C)) * 0.5;
                if (t >= 0.0 && t <= segLen) {
                    Vector3 hit = VAdd(p0, VScale(dir, t));
                    p1          = VNorm(VSub(hit, pts[v]));
                    p0          = VSub(hit, VScale(p1, radius));
                    return 1;
                }
            }
        }
    }
    return 0;
}

} // namespace

int Plane::RaySegBounds(Vector3& out, const Vector3& a, const Vector3& b) const {
    Vector3 dir  = VNorm(VSub(b, a));
    double denom = VDot(normal, dir);
    if (fabs(denom) < 1e-5) {
        return 0;
    }
    double t = -((VDot(normal, a) + dist) / denom);
    out      = VAdd(a, VScale(dir, t));
    if (out.x > a.x && out.x > b.x)
        return 2;
    if (out.x < a.x && out.x < b.x)
        return 2;
    if (out.y > a.y && out.y > b.y)
        return 2;
    if (out.y < a.y && out.y < b.y)
        return 2;
    if (out.z > a.z && out.z > b.z)
        return 2;
    if (out.z < a.z && out.z < b.z)
        return 2;
    if (out.x == a.x && out.y == a.y && out.z == a.z)
        return 2;
    if (out.x != b.x)
        return 1;
    if (out.y != b.y)
        return 1;
    if (out.z != b.z)
        return 1;
    return 2;
}

namespace {

// 0x5F5A10 - сегмент запроса против одного ребра полилинии как вертикальной стены
// (нормаль = normalize(cross(P-Q, saddleCoeff))). Геометрия проецируется в плоскость XY (z обнуляется), z контакта
// восстанавливается интерполяцией по t. Смещение плоскости v135 считается по исходному P.z, дальше P/Q - с z = 0;
// edge-fallback возвращает p0 = P или Q с z = 0. P = segStart, Q = segEnd, p0/p1 - сегмент запроса (in/out)
int TestPolylineSegment(int colFlags, const Vector3& segStart, const Vector3& segEnd, Vector3& p0, Vector3& p1, float radius) {
    float p0zRaw = p0.z;
    float p1zRaw = p1.z;
    Vector3 qp0 = p0, qp1 = p1;
    Vector3 P = segStart, Q = segEnd;
    Vector3 normal = VNorm(VCross(VSub(P, Q), gWorldUp));
    double v135    = -(normal.x * P.x + normal.z * P.z + normal.y * P.y);
    qp0.z          = 0.0f;
    qp1.z          = 0.0f;
    P.z            = 0.0f;
    Q.z            = 0.0f;

    Vector3 segDir = {qp1.x - qp0.x, qp1.y - qp0.y, 0.0f};
    if (!(VDot(segDir, normal) <= 1e-5 && VDot(normal, qp0) + v135 >= -1e-5)) {
        return 0;
    }

    if (colFlags & kColQuerySweep) {
        // Заметаемая сфера
        v135 -= radius;
        if (VDot(normal, qp1) + v135 > 1e-5) {
            return 0;
        }
        Vector3 segXY = VSub(qp1, qp0);
        double t;
        Vector3 contact;
        if (fabs(VDot(segXY, normal)) < 1e-4) {
            double k = VDot(normal, qp1) + v135 + radius;
            contact  = VSub(qp1, VScale(normal, k));
            t        = 1.0;
        } else {
            t = -((VDot(normal, qp0) + v135) / VDot(segXY, normal));
            if (t >= 1.0) {
                return 0;
            }
            Vector3 mid = VAdd(qp0, VScale(segXY, t));
            contact     = VSub(mid, VScale(normal, radius));
        }
        // Контакт внутри отрезка стены (обе конечные точки в пределах длина+radius)?
        double wallLenR = VLen(VSub(Q, P)) + radius;
        if (VLen(VSub(contact, P)) < wallLenR && VLen(VSub(contact, Q)) < wallLenR) {
            p1 = normal;
            p0 = {contact.x, contact.y, (float)((p1zRaw - p0zRaw) * t + p0zRaw)};
            return 1;
        }
        // Fallback: вертикальные рёбра стены у P и у Q (плоскость перпендикулярна
        // запросу). Нормаль плоскости = normalize(qp0 - qp1).
        Plane plane;
        plane.normal = VNorm(VSub(qp0, qp1));
        Vector3 cross;
        plane.dist = (float)-(plane.normal.x * P.x + plane.normal.y * P.y + plane.normal.z * P.z);
        if (plane.RaySegBounds(cross, qp0, qp1) && VLen(VSub(cross, P)) < radius) {
            double edgeLen = VLen(VSub(qp0, qp1));
            if (edgeLen > VLen(VSub(cross, qp0)) && edgeLen > VLen(VSub(cross, qp1)) &&
                VDot(normal, qp1) + v135 + radius > 0.0) {
                p1 = normal;
                p0 = P;
                return 1;
            }
        }
        plane.dist = (float)-(plane.normal.x * Q.x + plane.normal.y * Q.y + plane.normal.z * Q.z);
        if (plane.RaySegBounds(cross, qp0, qp1) && VLen(VSub(cross, Q)) < radius) {
            double edgeLen = VLen(VSub(qp0, qp1));
            if (edgeLen > VLen(VSub(cross, qp0)) && edgeLen > VLen(VSub(cross, qp1)) &&
                VDot(normal, qp1) + v135 + radius > 0.0) {
                p1 = normal;
                p0 = Q;
                return 1;
            }
        }
        return 0;
    }

    // Тонкий луч
    if (VDot(qp1, normal) + v135 <= 1e-5) {
        Vector3 seg2 = VSub(qp1, qp0);
        double denom = VDot(seg2, normal);
        double t     = (fabs(denom) >= 1e-4) ? -((VDot(qp0, normal) + v135) / denom) : 0.5;
        if (t >= -1e-5 && t <= 1.00001) {
            Vector3 contact = VAdd(qp0, VScale(seg2, t));
            double wallLenE = VLen(VSub(Q, P)) + 1e-5;
            if (VLen(VSub(contact, P)) <= wallLenE && VLen(VSub(contact, Q)) <= wallLenE) {
                p1 = normal;
                p0 = {contact.x, contact.y, (float)((p1zRaw - p0zRaw) * t + p0zRaw)};
                return 1;
            }
        }
    }
    return 0;
}

} // namespace

// 0x5F67B0 - ядро коллизии: свип сферы (colFlags & kColQuerySweep) либо тонкий луч против формы по mType.
// p0 = начало сегмента / выход: точка контакта; p1 = конец сегмента / выход: нормаль контакта. Выходы пишутся
// только при попадании (при промахе вход не трогается - на это опирается BlockLod, зовущий тест дважды
// со свапнутыми концами). Возврат: 0 - мимо; типы 6/7 - индекс + 1; иначе 1
int ShapeData::TestSegment(int colFlags, Vector3& p0, Vector3& p1, float radius) {
    switch (mType) {
        case kShapeNone:
            // Нет payload: нормаль = normalize(p0 - p1), всегда "попадание"
            p1 = VNorm(VSub(p0, p1));
            return 1;
        case kShapeSphere: {
            // Сфера, тест изнутри: радиус = sphere.r + sweep, ближний корень
            BoundSphere* s = (BoundSphere*)mData;
            double sweep   = (colFlags & kColQuerySweep) ? radius : 0.0;
            double R       = sweep + s->radius;
            if (p1.ApproxEquals(p0)) {
                // Вырожденный сегмент: тест конечной точки p1
                if (R + 1e-5 <= VLen(VSub(p1, s->center))) {
                    return 0;
                }
                p0 = p1;
                p1 = VNorm(VSub(p0, s->center));
                return 1;
            }
            Vector3 dir = VNorm(VSub(p1, p0));
            Vector3 oc  = VSub(p0, s->center);
            double b    = 2.0 * VDot(oc, dir);
            double c    = VDot(oc, oc) - R * R;
            if (b * b < 4.0 * c) {
                return 0;
            }
            double t = (-b - sqrt(b * b - 4.0 * c)) * 0.5;
            if (t < 0.0 || VLen(VSub(p1, p0)) < t) {
                return 0;
            }
            Vector3 hit = VAdd(p0, VScale(dir, t));
            p0          = hit;
            p1          = VNorm(VSub(hit, s->center));
            // Свип-коррекция: точку контакта переносим в центр заметающей сферы, p0 -= sweep*normal
            // (sweep = 0 для тонкого луча)
            if (colFlags & kColQuerySweep) {
                p0 = VSub(p0, VScale(p1, radius));
            }
            return 1;
        }
        case kShapeSphereOutside: {
            // Сфера, тест снаружи: радиус = sphere.r - sweep, дальний корень,
            // нормаль инвертирована (внутренняя поверхность объёма)
            BoundSphere* s = (BoundSphere*)mData;
            double sweep   = (colFlags & kColQuerySweep) ? radius : 0.0;
            double R       = s->radius - sweep;
            double thresh  = R - 1e-5;
            if (VLen(VSub(p1, s->center)) < thresh) {
                return 0;
            }
            if (p1.ApproxEquals(p0)) {
                if (VLen(VSub(p1, s->center)) <= thresh) {
                    return 0;
                }
                p0 = p1;
                p1 = VNorm(VSub(p0, s->center));
                return 1;
            }
            Vector3 dir = VNorm(VSub(p1, p0));
            Vector3 oc  = VSub(p0, s->center);
            double b    = 2.0 * VDot(oc, dir);
            double c    = VDot(oc, oc) - R * R;
            if (b * b < 4.0 * c) {
                return 0;
            }
            double t = (sqrt(b * b - 4.0 * c) - b) * 0.5;
            if (t < 0.0 || VLen(VSub(p1, p0)) < t) {
                return 0;
            }
            Vector3 hit = VAdd(p0, VScale(dir, t));
            p0          = hit;
            p1          = VNeg(VNorm(VSub(hit, s->center)));
            if (colFlags & kColQuerySweep) {
                p0 = VSub(p0, VScale(p1, radius));
            }
            return 1;
        }
        case kShapeCylinder: {
            // Цилиндр, тест изнутри: радиальный R = r + sweep, осевой H = halfLen + sweep
            ShapeCylinder* c      = (ShapeCylinder*)mData;
            const Vector3& center = c->mCenter;
            const Vector3& axis   = c->mAxis;
            double sweep          = (colFlags & kColQuerySweep) ? radius : 0.0;
            double R              = sweep + c->mRadius;
            double H              = sweep + c->mHalfLen;
            Vector3 dir           = VNorm(VSub(p1, p0));
            double dda            = VDot(dir, axis);
            double A              = VDot(dir, dir) - dda * dda;
            Vector3 oc            = VSub(p0, center);
            double oca            = VDot(oc, axis);
            double B              = 2.0 * (VDot(oc, dir) - oca * dda);
            double C              = VDot(oc, oc) - oca * oca - R * R;
            if (B * B <= 4.0 * A * C) {
                return 0;
            }
            double t         = (-B - sqrt(B * B - 4.0 * A * C)) / (2.0 * A);
            Vector3 hit      = VAdd(p0, VScale(dir, t));
            double axialDist = VDot(VSub(hit, center), axis);
            if (H <= fabs(axialDist) || t <= 0.0 || VLen(VSub(p1, p0)) <= t) {
                // Боковой корень вне торцов - тест дисков торцов
                Vector3 seg = VSub(p1, p0);
                if (fabs(VDot(seg, axis)) < 1e-4) {
                    return 0;
                }
                double s  = VDot(VSub(p0, center), axis);
                double da = VDot(dir, axis);
                double t1 = (H - s) / da;
                double t2 = (-s - H) / da;
                double chosenT;
                Vector3 capNormal;
                if (t1 >= 0.0) {
                    if (t2 <= 0.0 || t2 >= t1) {
                        chosenT   = t1;
                        capNormal = axis;
                    } else {
                        chosenT   = t2;
                        capNormal = VNeg(axis);
                    }
                } else {
                    if (t2 < 0.0) {
                        return 0;
                    }
                    chosenT   = t2;
                    capNormal = VNeg(axis);
                }
                if (VLen(VSub(p1, p0)) < chosenT) {
                    return 0;
                }
                Vector3 capHit = VAdd(p0, VScale(dir, chosenT));
                double s2      = VDot(VSub(capHit, center), axis);
                Vector3 radial = VSub(VSub(capHit, VScale(axis, s2)), center);
                if (VLen(radial) > R) {
                    return 0;
                }
                p0 = capHit;
                p1 = capNormal;
                if (colFlags & kColQuerySweep) {
                    p0 = VSub(p0, VScale(p1, radius));
                }
                return 1;
            }
            // Боковое попадание на цилиндрическую поверхность
            Vector3 axisPoint = VAdd(center, VScale(axis, axialDist));
            p0                = hit;
            p1                = VNorm(VSub(hit, axisPoint));
            if (colFlags & kColQuerySweep) {
                p0 = VSub(p0, VScale(p1, radius));
            }
            return 1;
        }
        case kShapeCylinderOutside: {
            // Цилиндр, тест снаружи: R = r - sweep, H = halfLen - sweep;
            // внутренняя стенка (дальний корень) + торцы
            ShapeCylinder* c      = (ShapeCylinder*)mData;
            const Vector3& center = c->mCenter;
            const Vector3& axis   = c->mAxis;
            double sweep          = (colFlags & kColQuerySweep) ? radius : 0.0;
            double R              = c->mRadius - sweep;
            double H              = c->mHalfLen - sweep;
            double s0             = VDot(VSub(p0, center), axis);
            if (s0 > H) {
                return 0;
            }
            double s1    = VDot(VSub(p1, center), axis);
            double ds    = s1 - s0;
            bool tryCaps = fabs(ds) > 1e-5;
            if (tryCaps && s1 > H) {
                Vector3 seg    = VSub(p1, p0);
                Vector3 capHit = VAdd(p0, VScale(seg, (H - s0) / ds));
                Vector3 radial = VSub(VSub(capHit, center), VScale(axis, s0));
                if (VLen(radial) < R) {
                    // Нормаль верхнего торца = -axis; точка = capHit - sweep*normal = capHit + sweep*axis
                    p1 = VNeg(axis);
                    p0 = VAdd(capHit, VScale(axis, sweep));
                    return 1;
                }
            }
            if (tryCaps && s1 < -H) {
                Vector3 seg    = VSub(p1, p0);
                Vector3 capHit = VAdd(p0, VScale(seg, (-H - s0) / ds));
                Vector3 radial = VSub(VSub(capHit, center), VScale(axis, s0));
                if (VLen(radial) < R) {
                    p1 = axis;
                    p0 = VSub(capHit, VScale(axis, sweep));
                    return 1;
                }
            }
            // Внутренняя боковая стенка
            Vector3 radialP1 = VSub(VSub(p1, center), VScale(axis, s1));
            if (VLen(radialP1) <= R) {
                return 0;
            }
            Vector3 dir = VNorm(VSub(p1, p0));
            double dda  = VDot(dir, axis);
            double A    = VDot(dir, dir) - dda * dda;
            if (fabs(A) < 1e-5) {
                return 0;
            }
            Vector3 oc = VSub(p0, center);
            double oca = VDot(oc, axis);
            double B   = 2.0 * (VDot(oc, dir) - oca * dda);
            double C   = VDot(oc, oc) - oca * oca - R * R;
            if (B * B < 4.0 * A * C) {
                return 0;
            }
            double t = (sqrt(B * B - 4.0 * A * C) - B) / (2.0 * A);
            if (t < 0.0 || VLen(VSub(p1, p0)) < t) {
                return 0;
            }
            Vector3 hit       = VAdd(p0, VScale(dir, t));
            double proj       = VDot(VSub(hit, center), axis);
            Vector3 radialVec = VSub(VSub(hit, center), VScale(axis, proj));
            p0                = hit;
            p1                = VNeg(VNorm(radialVec));
            if (colFlags & kColQuerySweep) {
                p0 = VSub(p0, VScale(p1, radius));
            }
            return 1;
        }
        case kShapePlane: {
            // Плоскость Vector4 (нормаль + d): луч-плоскость, сдвиг на sweep
            Plane* pl   = (Plane*)mData;
            Vector3 seg = VSub(p1, p0);
            if (VDot(seg, pl->normal) > 0.0) {
                return 0;
            }
            double denom = VDot(seg, pl->normal);
            double t;
            if (fabs(denom) >= 1e-4) {
                double sweep = (colFlags & kColQuerySweep) ? radius : 0.0;
                t            = -((VDot(p0, pl->normal) + pl->dist - sweep) / denom);
                if (t <= 0.0 || t >= 1.0) {
                    return 0;
                }
            } else {
                if (fabs(VDot(p1, pl->normal) + pl->dist) > 0.01) {
                    return 0;
                }
                t = 0.5;
            }
            p0 = VAdd(p0, VScale(seg, t));
            p1 = pl->normal;
            if (colFlags & kColQuerySweep) {
                p0 = VSub(p0, VScale(p1, radius));
            }
            return 1;
        }
        case kShapeFaces: {
            // Набор выпуклых граней: первый проход - плоскости граней; при заметаемой сфере, если все промахнулись,
            // второй проход - рёбра и вершины. Возврат = индекс грани + 1
            ShapeFace* faces = (ShapeFace*)mData;
            int idx          = 0;
            bool doEdges     = false;
            if (mCount > 0) {
                while (!TestFacePlane(colFlags, &faces[idx], p0, p1, radius)) {
                    if (++idx >= mCount) {
                        doEdges = true;
                        break;
                    }
                }
            } else {
                doEdges = true;
            }
            if (doEdges) {
                if (!(colFlags & kColQuerySweep) || mCount <= 0) {
                    return 0;
                }
                idx = 0;
                while (!TestFaceEdgesVerts(&faces[idx], p0, p1, radius)) {
                    if (++idx >= mCount) {
                        return 0;
                    }
                }
            }
            return idx + 1;
        }
        case kShapePolyline: {
            // Полилиния: тест по каждому сегменту. Возврат = индекс + 1
            Vector3* pts = (Vector3*)mData;
            int segCount = mCount - 1;
            if (segCount <= 0) {
                return 0;
            }
            int idx = 0;
            while (!TestPolylineSegment(colFlags, pts[idx], pts[idx + 1], p0, p1, radius)) {
                if (++idx >= segCount) {
                    return 0;
                }
            }
            return idx + 1;
        }
        default:
            return 0;
    }
}

// 0x5F8860 - тест точки; сравнения точные, без эпсилона. Типы 6 и 7 не обрабатываются (всегда 0)
int ShapeData::ContainsPoint(Vector3& point) {
    switch (mType) {
        case kShapeNone:
            return 1;
        case kShapeSphere:
        case kShapeSphereOutside: {
            BoundSphere* s = (BoundSphere*)mData;
            double dx      = point.x - s->center.x;
            double dy      = point.y - s->center.y;
            double dz      = point.z - s->center.z;
            double len     = sqrt(dx * dx + dy * dy + dz * dz);
            int inside     = len <= s->radius;
            return mType == kShapeSphere ? inside : !inside;
        }
        case kShapeCylinder:
        case kShapeCylinderOutside: {
            ShapeCylinder* c = (ShapeCylinder*)mData;
            double dx        = point.x - c->mCenter.x;
            double dy        = point.y - c->mCenter.y;
            double dz        = point.z - c->mCenter.z;
            double proj      = dx * c->mAxis.x + dy * c->mAxis.y + dz * c->mAxis.z;
            if (fabs(proj) > c->mHalfLen) {
                // За торцами
                return mType == kShapeCylinder ? 0 : 1;
            }
            double rx     = dx - proj * c->mAxis.x;
            double ry     = dy - proj * c->mAxis.y;
            double rz     = dz - proj * c->mAxis.z;
            double radial = sqrt(rx * rx + ry * ry + rz * rz);
            int inside    = radial <= c->mRadius;
            return mType == kShapeCylinder ? inside : !inside;
        }
        case kShapePlane: {
            Plane* p = (Plane*)mData;
            double s = p->normal.x * point.x + p->normal.y * point.y + p->normal.z * point.z + p->dist;
            return s <= 0.0 ? 0 : 1;
        }
        default:
            return 0;
    }
}

// 0x5F4A20 - освобождает payload по типу
void ShapeData::Destroy() {
    switch (mType) {
        case kShapeSphere:
        case kShapeSphereOutside:
        case kShapePlane:
            delete static_cast<Vector4*>(mData);
            break;
        case kShapeCylinder:
        case kShapeCylinderOutside:
            delete static_cast<ShapeCylinder*>(mData);
            break;
        case kShapeFaces:
            delete[] static_cast<ShapeFace*>(mData);
            break;
        case kShapePolyline:
            delete[] static_cast<Vector3*>(mData);
            break;
        default:
            break;
    }
}
