#pragma once
#include "core/common.h"
#include "game/ai/PlayerId.h"

#include <vector>

class GfxSurface;
struct LineSegment;
struct Rect;
class Vector3;

// Отрезок дороги на карте. Y уже перевёрнут: карта рисуется с -world.y.
struct MapSegment {
    double mX1 {};
    double mY1 {};
    double mX2 {};
    double mY2 {};
    int32 mRoadId {-1};
    bool mDiscovered {}; // дорога открыта и рисуется без чита

    // 0x529050 - отрезок в координатах поверхности, обрезанный по рамке frame (nullptr - без
    // рамки); false - отрезок вне рамки
    bool Project(double scaleX, double scaleY, double offsetX, double offsetY, const Rect* frame, LineSegment& out) const;
};

// Карта заезда - статический объект gMap: отрезки дорог и габариты карты. Дорога снимается
// с шагом 1/400 высоты карты и упрощается: прямой участок - один отрезок
class Map {
private:
    std::vector<MapSegment> mSegments;
    double mMinX {};
    double mMaxX {};
    double mMinY {};
    double mMaxY {};
    // Отрезки кадра для одной отрисовки
    std::vector<LineSegment> mLines;

    // Отрезки дороги по её точкам; tolerance - наибольшее отклонение точки от отрезка
    void AddRoad(const std::vector<Vector3>& points, double tolerance, int32 roadId, bool discovered);

public:
    // 0x529120 - пересобрать карту по дорогам на старте сессии
    void Build();
    // 0x5297D0 - открыть все отрезки дороги
    void MarkRoadDiscovered(int32 roadId);
    // 0x529810 - карта на HUD; minimap - угловая мини-карта с центром на игроке, иначе на весь
    // экран
    void Draw(GfxSurface* surface, int32 minimap);
};

// 0x6CE518
extern Map gMap;
// 0x6CEDB4 - чит SLMAP: открыть всю карту и все презенты
extern int32 gCheatSlMap;

// Первый / следующий наёмник фирмы boss. Курсор обхода общий - AI_Player::mCrewCursor самого
// boss
PlayerId FirstCrewMember(PlayerId boss);
PlayerId NextCrewMember(PlayerId boss);
