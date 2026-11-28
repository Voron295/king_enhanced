#pragma once
#include "core/common.h"
#include "math/Vector3.h"

class TheGame;
class Terrain;
class TerrainDetailChunkLayer;

// Grid-слой растительности: кадровый раскладчик инстансов по двум сеткам вокруг
// камеры (ближняя 250 - "kust" ниже отметки 457, дальняя 750 - деревья выше) с
// сэмплированием высоты, нормали и veg-таблиц террейна, плюс до 10 маркеров крутых склонов
class TerrainDetailGridLayer {
public:
    Terrain* mTerrain;
    TheGame* mTheGame;     // камера кадра
    void* mMarkers[10] {}; // TerrainSharpMarker*
    int32 mMarkerCount {}; // активных маркеров (0..10)

    // 0x619900
    TerrainDetailGridLayer(TheGame* game, Terrain* terrain);
    TerrainDetailGridLayer(const TerrainDetailGridLayer&)            = delete;
    TerrainDetailGridLayer& operator=(const TerrainDetailGridLayer&) = delete;
    // 0x619B60
    ~TerrainDetailGridLayer();

    // 0x619BB0 - кадровый раскладчик: обход клеток обеих сеток вокруг камеры,
    // эмиссия билбордов в чанк-слои (массив {слой1..слой5, nullptr}), управление
    // маркерами склонов
    void Driver(TerrainDetailChunkLayer** chunkLayers);

private:
    // 0x619930 - создать маркеры во всех пустых слотах; сбрасывает mMarkerCount в 0,
    // на что опирается цикл скрытия
    void CreateMarkers();
    // 0x619AE0 - привязать все маркеры к блоку комнаты room_aa_000/room_tr_000
    void BindMarkers();
};
