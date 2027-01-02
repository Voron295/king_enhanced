#include "ui/hud/Map.h"

#include "game/ai/AiWorldStart.h" // GetNodeName
#include "game/ai/Player.h"
#include "game/ai/Present.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/economy/AiTown.h"
#include "game/economy/Obstacle.h"
#include "game/economy/OrderInfo.h"
#include "game/road/Road.h"
#include "game/road/RoadGlobals.h"
#include "game/tasks/TaskManager.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/vrstate/VrStateObj.h"
#include "game/world/WorldLoad.h"
#include "graphics/DrawTransformScope.h"
#include "graphics/GfxSurface.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"
#include "ui/Font.h"
#include "ui/Locale.h"
#include "ui/hud/HudLayout.h"
#include "ui/hud/HudMasks.h"
#include "ui/hud/HudSettings.h"
#include "ui/menu/MenuControls.h"
#include "ui/menu/MenuGraphics.h"
#include "ui/menu/ingame/MenuInGameMy.h"
#include "ui/sprite/SpriteList.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <utility>

Map gMap {}; // 0x6CE518

namespace {

// Допуск упрощения дорог в шагах их съёмки: на полной карте в 4K - четверть пикселя
const double kSimplifyTolerance = 0.05;

// Сдвиг угла иконки от её точки карты
const int32 kIconOffset = 5;

// Рамка мини-карты на поверхности, границы включаются. Растёт вправо от левого края и от
// середины высоты
Rect MapFrame(GfxSurface* surface) {
    const int32 width  = surface->mWidth;
    const int32 height = surface->mHeight;
    const int32 left   = width / 20;
    const double size  = gHudSettings.minimapSize;
    const int32 right  = left + static_cast<int32>(std::lround((width / 3 - left - left) * size));
    const double half  = (height * 0.5 - height / 4) * size;
    const int32 top    = static_cast<int32>(std::lround(height * 0.5 - half));
    return {left, top, right, height - top};
}

// 0x528FD0 - точка вне рамки мини-карты
bool IsOutsideMapFrame(GfxSurface* surface, int32 x, int32 y) {
    const Rect frame = MapFrame(surface);
    return x > frame.right || x < frame.left || y > frame.bottom || y < frame.top;
}

// Иконки и подписи рисуются в масштабе вокруг своей точки карты (x, y)
DrawTransformScope MapIconScope(GfxSurface* surface, int32 x, int32 y) {
    const Rect window = surface->GetWindowRect();
    const float scale = GetMapIconScale();
    return DrawTransformScope(scale, static_cast<int32>(std::lround((window.left + x) * (1.0f - scale))), static_cast<int32>(std::lround((window.top + y) * (1.0f - scale))));
}

// Сужает участок [from, to] отрезка до полуплоскости delta * t <= limit; false - весь
// участок за её краем
bool ClipSpan(double delta, double limit, double& from, double& to) {
    if (delta == 0.0) {
        return limit >= 0.0;
    }
    const double t = limit / delta;
    if (delta < 0.0) {
        from = std::max(from, t);
    } else {
        to = std::min(to, t);
    }
    return from <= to;
}

// Расстояние от точки до отрезка на карте
double DistanceToSegment(const Vector3& p, const Vector3& a, const Vector3& b) {
    const double abX   = static_cast<double>(b.x) - a.x;
    const double abY   = static_cast<double>(b.y) - a.y;
    const double apX   = static_cast<double>(p.x) - a.x;
    const double apY   = static_cast<double>(p.y) - a.y;
    const double lenSq = abX * abX + abY * abY;
    const double t     = lenSq > 0.0 ? std::clamp((apX * abX + apY * abY) / lenSq, 0.0, 1.0) : 0.0;
    return std::hypot(apX - abX * t, apY - abY * t);
}

void DrawLoadingBarTimes20() {
    for (int32 i = 20; i != 0; --i) {
        DrawLoadingBar();
    }
}

} // namespace

int32 gCheatSlMap = 0; // 0x6CEDB4

// 0x4774F0 - следующий наёмник фирмы boss; курсор AI_Player::mCrewCursor делит с MenuInGameMy
PlayerId NextCrewMember(PlayerId boss) {
    CompanyMember* const member = boss->mCrewCursor;
    if (member == boss->mCrew.data() + boss->mCrew.size()) {
        return gPlayersPool.end();
    }
    boss->mCrewCursor = member + 1;
    return member->mPlayer;
}

// 0x477530 - первый наёмник фирмы boss
PlayerId FirstCrewMember(PlayerId boss) {
    boss->mCrewCursor = boss->mCrew.data();
    return NextCrewMember(boss);
}

namespace {

// Номер слота текущего заказа с городом town, либо count
int32 FindOrderTown(const int32* orderTowns, int32 count, int32 town) {
    int32 slot = 0;
    while (slot < count && orderTowns[slot] != town) {
        ++slot;
    }
    return slot;
}

} // namespace

bool MapSegment::Project(double scaleX, double scaleY, double offsetX, double offsetY, const Rect* frame, LineSegment& out) const {
    const double x1 = scaleX * mX1 + offsetX;
    const double y1 = scaleY * mY1 + offsetY;
    const double dx = scaleX * mX2 + offsetX - x1;
    const double dy = scaleY * mY2 + offsetY - y1;
    double from     = 0.0;
    double to       = 1.0;
    if (frame && (!ClipSpan(-dx, x1 - frame->left, from, to) || !ClipSpan(dx, frame->right - x1, from, to) || !ClipSpan(-dy, y1 - frame->top, from, to) || !ClipSpan(dy, frame->bottom - y1, from, to))) {
        return false;
    }
    out.x1 = static_cast<float>(x1 + dx * from);
    out.y1 = static_cast<float>(y1 + dy * from);
    out.x2 = static_cast<float>(x1 + dx * to);
    out.y2 = static_cast<float>(y1 + dy * to);
    return true;
}

// Дуглас-Пекер: участок без точек дальше допуска становится одним отрезком
void Map::AddRoad(const std::vector<Vector3>& points, double tolerance, int32 roadId, bool discovered) {
    std::vector<std::pair<size_t, size_t>> spans {{0, points.size() - 1}};
    while (!spans.empty()) {
        const auto [first, last] = spans.back();
        spans.pop_back();
        double farthest = tolerance;
        size_t split    = first;
        for (size_t i = first + 1; i < last; ++i) {
            const double distance = DistanceToSegment(points[i], points[first], points[last]);
            if (distance > farthest) {
                farthest = distance;
                split    = i;
            }
        }
        if (split != first) {
            spans.emplace_back(split, last);
            spans.emplace_back(first, split);
            continue;
        }
        MapSegment segment;
        segment.mX1         = points[first].x;
        segment.mY1         = points[first].y;
        segment.mX2         = points[last].x;
        segment.mY2         = points[last].y;
        segment.mRoadId     = roadId;
        segment.mDiscovered = discovered;
        mSegments.push_back(segment);
    }
}

void Map::Build() {
    mSegments.clear();
    mMinX = 100000.0;
    mMaxX = -100000.0;
    mMinY = 100000.0;
    mMaxY = -100000.0;

    // Габариты по точкам через 100 м; начало дороги в них не входит
    for (int32 road = 0; static_cast<uint32>(road) < gRoads.size(); ++road) {
        PositionId pos = GetRoadPosition(road);
        LocalRoadParameters params;
        GetRoadParameters(pos, &params);
        double offset;
        do {
            offset    = 100.0;
            pos       = AdvancePositionOnRoad(pos, &offset, 0);
            Vector3 p = GetCoordinatesByPosId(pos);
            p.y       = -p.y;
            if (!(p.x >= mMinX)) {
                mMinX = p.x;
            }
            if (p.x > mMaxX) {
                mMaxX = p.x;
            }
            if (!(p.y >= mMinY)) {
                mMinY = p.y;
            }
            if (p.y > mMaxY) {
                mMaxY = p.y;
            }
        } while (!(offset > 1.0));
    }
    DrawLoadingBarTimes20();

    const double step = std::fabs(mMaxY - mMinY) * 0.0025;
    std::vector<Vector3> points;
    for (int32 road = 0; static_cast<uint32>(road) < gRoads.size(); ++road) {
        PositionId pos = GetRoadPosition(road);
        LocalRoadParameters params;
        GetRoadParameters(pos, &params);
        const auto addPoint = [&points, &pos] {
            Vector3 point = GetCoordinatesByPosId(pos);
            point.y       = -point.y;
            points.push_back(point);
        };
        points.clear();
        addPoint();
        double offset;
        do {
            offset = step;
            pos    = AdvancePositionOnRoad(pos, &offset, 0);
            addPoint();
        } while (!(offset > 0.1));
        AddRoad(points, step * kSimplifyTolerance, road, !(params.mFlags & dRoadSegmentBase::kFlagHidden));
    }
    // Вся карта - 60 шагов полосы загрузки
    DrawLoadingBarTimes20();
    DrawLoadingBarTimes20();
}

void Map::MarkRoadDiscovered(int32 roadId) {
    for (MapSegment& segment : mSegments) {
        if (segment.mRoadId == roadId) {
            segment.mDiscovered = true;
        }
    }
}

void Map::Draw(GfxSurface* surface, int32 minimap) {
    if (mSegments.empty()) {
        return;
    }

    // Стрелка своей машины: 24 сектора по 15 градусов
    const Matrix pose = gViewerInstance->mAttachedVehicle->GetTaskPosMatrix();
    const float ownX  = pose.pos.x;
    float ownY        = pose.pos.y;
    const Vector3 dir = pose.TransformDir(gWorldFront);
    double cosAngle   = (static_cast<double>(dir.x) * gWorldFront.x + static_cast<double>(dir.z) * gWorldFront.z) + static_cast<double>(dir.y) * gWorldFront.y;
    // NaN уходит в -1
    if (cosAngle > 1.0) {
        cosAngle = 1.0;
    } else if (!(cosAngle >= -1.0)) {
        cosAngle = -1.0;
    }
    int32 sector = static_cast<int32>(std::acos(cosAngle) * 3.8197186993628645);
    // NaN - в левую половину
    if (!(dir.x >= 0.0f)) {
        sector = 24 - sector;
    }
    const int32 heading = sector % 24;
    ownY                = -ownY;

    const int32 width  = surface->mWidth;
    const int32 height = surface->mHeight;
    double scaleX      = static_cast<double>(width - 80) / (mMaxX - mMinX);
    double scaleY      = static_cast<double>(height - 130) / (mMaxY - mMinY);
    if (minimap) {
        scaleX = scaleX + scaleX;
        scaleY = scaleY + scaleY;
    }
    // При NaN остаётся scaleX
    double scale = scaleX;
    if (scaleX > scaleY) {
        scale = scaleY;
    }
    // Уменьшенная полная карта остаётся в левом верхнем углу
    const double mapSize = minimap ? 1.0 : gHudSettings.mapSize;
    scale *= mapSize;
    double offsetX = 40.0 - scale * mMinX;
    double offsetY = 40.0 - scale * mMinY;

    const Rect frame = MapFrame(surface);
    if (minimap) {
        offsetX = static_cast<double>((frame.left + frame.right) / 2) - static_cast<double>(ownX) * scale;
        offsetY = static_cast<double>((frame.top + frame.bottom) / 2) - static_cast<double>(ownY) * scale;
    }
    mLines.clear();
    for (const MapSegment& segment : mSegments) {
        LineSegment line;
        if ((segment.mDiscovered || gCheatSlMap) && segment.Project(scale, scale, offsetX, offsetY, minimap ? &frame : nullptr, line)) {
            mLines.push_back(line);
        }
    }
    const float lineWidth = GetMapLineWidth();
    DrawThickLines(surface, mLines, lineWidth, SurfaceColor::Pixel(ConvertRGB(0, 0xFF, 0x78)));
    if (minimap) {
        // Рамка поверх дорог: их круглые концы выступают за неё на полтолщины
        const float left   = static_cast<float>(frame.left) + 0.5f;
        const float top    = static_cast<float>(frame.top) + 0.5f;
        const float right  = static_cast<float>(frame.right) + 0.5f;
        const float bottom = static_cast<float>(frame.bottom) + 0.5f;
        mLines             = {{left, top, right, top}, {right, top, right, bottom}, {right, bottom, left, bottom}, {left, bottom, left, top}};
        DrawThickLines(surface, mLines, lineWidth, SurfaceColor::Pixel(ConvertRGB(0, 120, 255)));
    }

    // Общая точка всех иконок: город без узла оставляет её от прошлой иконки
    Vector3 pos;

    // Презенты: сдвиг -5 до усечения, рамка проверяется по углу иконки
    for (PresentId it = gPresents.begin(); it != gPresents.end(); ++it) {
        PresentData present;
        GetPresentData(gPlayersPool.end(), it, &present);
        pos           = present.mMatrix.pos;
        const int32 x = static_cast<int32>(pos.x * scale + offsetX - kIconOffset);
        const int32 y = static_cast<int32>(-static_cast<double>(pos.y) * scale + offsetY - kIconOffset);
        if (minimap && IsOutsideMapFrame(surface, x, y)) {
            continue;
        }
        Mask* icon;
        if ((PresentIdGetFlags(it) & 0x40) && (PresentIdGetFlags(it) & 0x20)) {
            icon = I_trailer_msk;
        } else if ((PresentIdGetFlags(it) & 0x40) && !(PresentIdGetFlags(it) & 0x20)) {
            if (!gCheatSlMap) {
                continue;
            }
            icon = I_box_msk;
        } else {
            if (!(PresentIdGetFlags(it) & 0x10) || !gCheatSlMap) {
                continue;
            }
            icon = I_tank_msk;
        }
        const DrawTransformScope iconScope = MapIconScope(surface, x + kIconOffset, y + kIconOffset);
        DrawMask2(surface, x, y, icon, 0);
    }

    // Города текущих заказов (до двух) мигают
    int32 orderTowns[4] = {-1, -1, -1, -1};
    OrderInfo order;
    int32 orderCount = 0;
    while (orderCount < 2) {
        if (GetOrderInfo(GetCurrentPlayerId(), orderCount, &order) != 0) {
            break;
        }
        orderTowns[orderCount] = order.mDestTownIndex;
        ++orderCount;
    }
    int32 period = static_cast<int32>(0.125 / gTheGame->mGlobalRate + 0.5);
    if (period < 1) {
        period = 1;
    }
    const int32 blink    = gTheGame->mTaskManager.mTickCount / period % 6;
    const int32 blinkTri = blink > 3 ? 6 - blink : blink;

    // Города без заказа; заправки только на мини-карте
    for (int32 town = 0; static_cast<uint32>(town) < gTowns.size(); ++town) {
        GetTownCoordinates(&pos, town);
        pos.y         = -pos.y;
        const int32 x = static_cast<int32>(pos.x * scale + offsetX);
        const int32 y = static_cast<int32>(pos.y * scale + offsetY);
        if (minimap && IsOutsideMapFrame(surface, x, y)) {
            continue;
        }
        if (FindOrderTown(orderTowns, orderCount, town) < orderCount) {
            continue;
        }
        Mask* icon;
        if (gTowns[town]->mFlags & AI_Town::kFlagSellsFuel) {
            icon = I_gazhold_msk;
        } else if (gTowns[town]->mFlags & AI_Town::kFlagGasStation) {
            if (!minimap) {
                continue;
            }
            icon = I_fuel_msk[0];
        } else {
            icon = I_city_msk[0];
        }
        const DrawTransformScope iconScope = MapIconScope(surface, x, y);
        DrawMask2(surface, x - kIconOffset, y - kIconOffset, icon, 0);
    }

    for (int32 id = 0; static_cast<uint32>(id) < gObstacles.size(); ++id) {
        ObstacleInfo info;
        info.mPos        = {};
        info.mBlocksRoad = 0;
        GetObstacleInfo(id, &info);
        if (!info.mBlocksRoad) {
            continue;
        }
        pos           = info.mPos;
        const int32 x = static_cast<int32>(pos.x * scale + offsetX);
        const int32 y = static_cast<int32>(-static_cast<double>(pos.y) * scale + offsetY);
        if (!minimap || !IsOutsideMapFrame(surface, x, y)) {
            const DrawTransformScope iconScope = MapIconScope(surface, x, y);
            DrawMask2(surface, x - kIconOffset, y - kIconOffset, I_debris_msk, 0);
        }
    }

    // Финиш заезда - точка мира (-3000, -2750)
    {
        const int32 x = static_cast<int32>(offsetX - scale * 3000.0);
        const int32 y = static_cast<int32>(scale * 2750.0 + offsetY);
        if (!minimap || !IsOutsideMapFrame(surface, x, y)) {
            const DrawTransformScope iconScope = MapIconScope(surface, x, y);
            DrawMask2(surface, x - kIconOffset, y - kIconOffset, I_race_msk, 0);
            DrawMenuText(surface, x - 20, y - 5, gMatrix1Font, GetLocaleString(kStrRing), 5, 0);
        }
    }

    // СТО (только мини-карта) и стоянки
    for (int32 id = 0; static_cast<uint32>(id) < gNodes.size(); ++id) {
        if (!(gNodes[id]->mFlags & dNode::kFlagIsolated)) {
            continue;
        }
        const dVector3& nodePos = gNodes[id]->mPos;
        pos                     = {static_cast<float>(nodePos.x), static_cast<float>(nodePos.y), static_cast<float>(nodePos.z)};
        pos.y                   = -pos.y;
        const int32 x           = static_cast<int32>(pos.x * scale + offsetX);
        const int32 y           = static_cast<int32>(pos.y * scale + offsetY);
        if (minimap && IsOutsideMapFrame(surface, x, y)) {
            continue;
        }
        const DrawTransformScope iconScope = MapIconScope(surface, x, y);
        // Пустое имя узла с флагом 8 уходит в strncmp(nullptr)
        if (std::strncmp(GetNodeName(id), "mapSto", 6) == 0) {
            if (minimap) {
                DrawMask2(surface, x - kIconOffset, y - kIconOffset, I_repair_msk, 0);
            }
        } else if (std::strncmp(GetNodeName(id), "mapPark", 7) == 0) {
            DrawMask2(surface, x - kIconOffset, y - kIconOffset, I_park_msk, 0);
        }
    }

    // Отступ подписи от города растёт с иконкой и не сжимается вместе с картой
    const float labelOffset = static_cast<float>(gHudSettings.mapIconScale / mapSize);
    for (int32 town = 0; static_cast<uint32>(town) < gTowns.size(); ++town) {
        const uint32 resolution = 3 - (gMenuGraphics->GetHudMode() - 0x10) / 16;
        pos                     = GetTownNameCoordinates(town, minimap, resolution);
        Vector3 townPos         = pos;
        GetTownCoordinates(&townPos, town);
        pos           = townPos + (pos - townPos) * labelOffset;
        const int32 x = static_cast<int32>(pos.x * scale + offsetX);
        const int32 y = static_cast<int32>(-static_cast<double>(pos.y) * scale + offsetY);
        if (minimap && IsOutsideMapFrame(surface, x, y)) {
            continue;
        }
        if (gTowns[town]->mFlags & AI_Town::kFlagSellsFuel) {
            continue;
        }
        if ((gTowns[town]->mFlags & AI_Town::kFlagGasStation) && !minimap) {
            continue;
        }
        const DrawTransformScope iconScope = MapIconScope(surface, x, y);
        DrawMenuText(surface, x - 20, y - 5, gMatrix1Font, gTowns[town]->mDisplayName.data(), 5, 0);
    }

    // Игроки: в одиночной игре только отмеченные битом 0x80
    PlayerData playerData;
    for (PlayerId player = gPlayersPool.begin(); player != gPlayersPool.end(); ++player) {
        if (!gMenuControls->GetMultiplayerMode() && !(GetPlayerFlags(player) & AI_Player::kFlagCompetitor)) {
            continue;
        }
        GetPlayerData(player, &playerData);
        if (playerData.mRole == kRoleHuman && !(GetPlayerFlags(player) & AI_Player::kFlagRemoteOwned)) {
            continue;
        }
        pos = GetCoordinatesByPosId(GetPlayerPositionId(player));
        if (VrStateObj* const vr = gTheGame->mModuleRegistry.GetById(player->mVrId)) {
            if (vr->mSpawned) {
                pos = static_cast<Vehicle*>(vr->mSpawned)->GetTaskPosMatrix().pos;
            }
        }
        pos.y         = -pos.y;
        const int32 x = static_cast<int32>(pos.x * scale + offsetX);
        const int32 y = static_cast<int32>(pos.y * scale + offsetY);
        if (minimap && IsOutsideMapFrame(surface, x, y)) {
            continue;
        }
        const DrawTransformScope iconScope = MapIconScope(surface, x, y);
        if (playerData.mRole == kRoleHuman) {
            if (I_tr_myc_msk) {
                DrawMask2(surface, x - kIconOffset, y - kIconOffset, I_tr_myc_msk, 0);
            } else {
                DrawLine(surface, x, y, x + 3, y + 3, SurfaceColor::Index(4));
            }
            DrawMenuText(surface, x + 15, y, gMatrix1Font, playerData.mVrName, 5, 0);
        } else {
            if (I_tr_opp_msk) {
                DrawMask2(surface, x - kIconOffset, y - kIconOffset, I_tr_opp_msk, 0);
            } else {
                DrawLine(surface, x, y, x + 3, y + 3, SurfaceColor::Index(4));
            }
        }
    }

    // Наёмники своей фирмы; выбранный в списке меню мигает
    // Общий курсор найма не трогается: им ходят меню и фирма
    for (const CompanyMember& crew : GetCurrentPlayerId()->mCrew) {
        const PlayerId member = crew.mPlayer;
        pos                   = GetCoordinatesByPosId(GetPlayerPositionId(member));
        GetPlayerData(member, &playerData);
        pos.y         = -pos.y;
        const int32 x = static_cast<int32>(pos.x * scale + offsetX);
        const int32 y = static_cast<int32>(pos.y * scale + offsetY);
        if ((!minimap || !IsOutsideMapFrame(surface, x, y)) && I_tr_myc_msk) {
            const char* const selected = gMenuInGameMy->GetPlayerList()->GetActiveRowText();
            if (!selected || std::strcmp(selected, playerData.mVrName) != 0 || static_cast<int32>(gTheGame->mTimePassed + gTheGame->mTimePassed) % 2 != 0) {
                const DrawTransformScope iconScope = MapIconScope(surface, x, y);
                DrawMask2(surface, x - kIconOffset, y - kIconOffset, I_tr_myc_msk, 0);
            }
        }
    }

    for (int32 town = 0; static_cast<uint32>(town) < gTowns.size(); ++town) {
        GetTownCoordinates(&pos, town);
        pos.y         = -pos.y;
        const int32 x = static_cast<int32>(pos.x * scale + offsetX);
        const int32 y = static_cast<int32>(pos.y * scale + offsetY);
        if (minimap && IsOutsideMapFrame(surface, x, y)) {
            continue;
        }
        if (FindOrderTown(orderTowns, orderCount, town) >= orderCount) {
            continue;
        }
        Mask* icon;
        if (gTowns[town]->mFlags & AI_Town::kFlagSellsFuel) {
            icon = I_gazhold_msk;
        } else if (gTowns[town]->mFlags & AI_Town::kFlagGasStation) {
            icon = I_fuel_msk[blinkTri];
        } else {
            icon = I_city_msk[blinkTri];
        }
        const DrawTransformScope iconScope = MapIconScope(surface, x, y);
        DrawMask2(surface, x - kIconOffset, y - kIconOffset, icon, 0);
    }

    // Своя машина: сдвиг -5 и +15 до усечения
    offsetY                            = static_cast<double>(ownY) * scale + offsetY;
    offsetX                            = static_cast<double>(ownX) * scale + offsetX;
    const DrawTransformScope iconScope = MapIconScope(surface, static_cast<int32>(offsetX), static_cast<int32>(offsetY));
    DrawMask2(surface, static_cast<int32>(offsetX - kIconOffset), static_cast<int32>(offsetY - kIconOffset), gTruckIconMasks[heading * 6 + blink], 0);
    if (gMenuControls->GetMultiplayerMode()) {
        GetPlayerData(GetCurrentPlayerId(), &playerData);
        DrawMenuText(surface, static_cast<int32>(offsetX + 15.0), static_cast<int32>(offsetY), gMatrix1Font, playerData.mVrName, 5, 0);
    }
}
