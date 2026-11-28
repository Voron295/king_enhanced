#pragma once
#include "core/common.h"
#include "game/ai/PlayerId.h"

#include <vector>

class GfxSurface;
struct LineSegment;

// Отрезок дороги на карте (0x28). Y уже перевёрнут: карта рисуется с -world.y.
struct MapSegment {
    double mX1 {};         // 0x00
    double mY1 {};         // 0x08
    double mX2 {};         // 0x10
    double mY2 {};         // 0x18
    int32 mRoadId {-1};    // 0x20
    uint16 mDiscovered {}; // 0x24 - дорога открыта и рисуется без чита

    // 0x529050 - отрезок в координатах поверхности; false - отрезок вне рамки мини-карты
    bool Project(GfxSurface* surface, double scaleX, double scaleY, double offsetX, double offsetY, int32 minimap, LineSegment& out) const;
};

// Карта заезда (0x28) - статический объект gMap; отрезки дорог с шагом 1/400
// высоты карты и её габариты.
class Map {
private:
    MapSegment* mSegments {}; // 0x00
    int32 mCount {};          // 0x04
    double mMinX {};          // 0x08
    double mMaxX {};          // 0x10
    double mMinY {};          // 0x18
    double mMaxY {};          // 0x20
    // Отрезки кадра для одной отрисовки
    std::vector<LineSegment> mLines;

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
