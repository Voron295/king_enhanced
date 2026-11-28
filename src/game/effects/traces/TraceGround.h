#pragma once
#include "core/common.h"
#include "math/Vector3.h"

struct TraceGroundRef;

// Проекция вершины следа на землю: вершина квада знает только (x, y), а Z берётся из
// привязки к геометрии, сохранённой в момент контакта колеса (TraceGroundRef)

// Сентинел "земли нет", сравнивается на точное равенство
static const float kTraceNoGround = 9999.900390625f;

// NaN трактуется как "земли нет" наравне с сентинелом
inline bool TraceGroundHit(float z) {
    return z < kTraceNoGround || z > kTraceNoGround;
}

// 0x4BE020 - высота земли под точкой по паре привязок: g1 - свежая (mGround1),
// g0 - предыдущая (mGround0); если один источник дал промах, пробуется второй.
// Возврат - сентинел, если земли нет
float TraceSampleGroundPair(float x, float y, const TraceGroundRef* g1, const TraceGroundRef* g0);

// 0x4BE3D0 - высота по одной привязке: тип 5 - бесконечная плоскость, тип 6 - веер
// треугольников грани ShapeFace; прочие типы - сентинел
float TraceSampleGroundRef(float x, float y, const TraceGroundRef* ref);

// 0x4BE1F0 - плоскостной (XY) тест "точка внутри треугольника" по трём знаковым произведениям
int PointInTriangle2D(float px, float py, const Vector3* tri);
