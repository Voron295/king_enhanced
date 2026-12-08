#pragma once
#include "BlockContainer.h"

struct RoadList; // game/world/RoomRoad.h
class OvlRoom;   // game/ovl/OvlRoom.h

// Класс комнаты; обслуживает два файловых типа блоков:
// - 19 (Room): читается виртуальным ReadFromFile
// - 41 (BlockRoom): читается явным LoadFromFile с регистрацией в gNamedResourceStorage
class BlockRoom : public BlockContainer {
    friend class BlockContainer; // LoadChildren пишет mRoads напрямую

private:
    // Ovl-узел комнаты (её палитровая маска + кластер). Ставится загрузчиком
    // OverlayModule; при рендере передаётся в Renderer::RenderOvlNode
    OvlRoom* mOvlRoom {};
    RoadList* mRoads {}; // лениво создается при загрузке way-блоков
    // Сфера статического содержимого: считается при первом запросе
    BoundSphere mContentBounds {};
    bool mContentBoundsReady {};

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
    bool CollectsChildren() const override { return true; }
    int ProcessColPoint(int flags, ColPoint& point) override;                                            // 0x5FCC90
    int PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) override; // 0x5FCBE0

    // Не виртуальный: диспетчер загрузки вызывает его явно для файлового типа 41
    int LoadFromFile(FILE* f, void* data1, void* data2); // 0x5FC9C0

    // Сфера статических блоков комнаты в мире; радиус 0 - их нет или среди них
    // есть блоки на подвижных пространствах (Model6, ContainerStatic), комната
    // тогда рисуется всегда. Без машин и прочих объектов, попавших в комнату во
    // время игры, и без блоков на пространствах-аниматорах (BlockAnmObj): их сферы
    // локальные
    const BoundSphere& GetContentBounds();

    void SetOvlRoom(OvlRoom* room) { mOvlRoom = room; }
    OvlRoom* GetOvlRoom() const { return mOvlRoom; }
};
