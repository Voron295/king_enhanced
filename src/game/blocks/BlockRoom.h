#pragma once
#include "BlockContainer.h"

struct RoadList; // game/world/RoomRoad.h

// Класс комнаты; обслуживает два файловых типа блоков:
// - 19 (Room): читается виртуальным ReadFromFile
// - 41 (BlockRoom): читается явным LoadFromFile с регистрацией в gNamedResourceStorage
class BlockRoom : public BlockContainer {
    friend class BlockContainer; // LoadChildren пишет mRoads напрямую

private:
    RoadList* mRoads {}; // лениво создается при загрузке way-блоков
    BoundSphere mContentBounds {};

public:
    // Маркер кадра портального прохода - BlockRoomDesc::PreRender
    // пишет сюда номер кадра, защищаясь от повторного входа в комнату
    int32 mPortalFrameMarker {};

    RoadList* GetRoads() const { return mRoads; }

    BlockRoom(const char* name);
    ~BlockRoom() override;                                                                               // 0x5FCC30

    int PushBlock(BlockBase* block) override;                                                            // 0x5FCA60
    int ReadFromFile(FILE* f, void* data1, void* data2) override;                                        // 0x5FC990 - файловый тип 19
    int Render(int renderFlags, Renderer* renderer) override;                                            // 0x5FCB10
    void Collect(int renderFlags, RenderCollector& collector) override;
    int ProcessColPoint(int flags, ColPoint& point) override;                                            // 0x5FCC90
    int PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) override; // 0x5FCBE0

    // Не виртуальный: диспетчер загрузки вызывает его явно для файлового типа 41
    int LoadFromFile(FILE* f, void* data1, void* data2); // 0x5FC9C0

    // Сфера статических блоков комнаты в мире; радиус 0 - их нет или среди них
    // есть блоки на подвижных пространствах (Model6, ContainerStatic), комната
    // тогда рисуется всегда. Без машин и прочих объектов, попавших в комнату во
    // время игры, и без блоков на пространствах-аниматорах (BlockAnmObj): их сферы
    // локальные. Считается при загрузке модуля, до его связывания (в фоновой подгрузке - в
    // потоке загрузки): подвижность блока узнаётся по имени пространства в файле. Сбор
    // видов её только читает
    void ComputeContentBounds();
    const BoundSphere& GetContentBounds() const { return mContentBounds; }
};
