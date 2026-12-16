#pragma once
#include "BlockContainer.h"

class BlockSpace;

// Контейнер, привязанный к пространству (файловый тип 4, внутренний 4). Дети позиционируются матрицей
// именованного BlockSpace; отдельный именованный блок - прокси коллизии
class TaskTouch;
class BlockStaticContainer : public BlockContainer {
public:
    // Блок-прокси коллизии (второе имя из файла)
    BlockBase* mCollisionProxy;
    // Пространство-аниматор (первое имя из файла)
    BlockSpace* mAttachSpace;
    // Имя пространства задано в файле: блок подвижный ещё до связывания модуля
    bool mOnSpace {};
    // Задача-владелец блока (TaskTouch::AttachBlock): уходит в ColPoint::mHitOwner
    TaskTouch* mCollisionOwner;

    BlockStaticContainer(const char* name);

    bool GetPos(Vector3& pos) override;                                                                  // 0x5F4030
    int ReadFromFile(FILE* f, void* data1, void* data2) override;                                        // 0x5F42D0
    int Render(int renderFlags, Renderer* renderer) override;                                            // 0x5F4100
    void Collect(int renderFlags, RenderCollector& collector) override;
    int ProcessColPoint(int flags, ColPoint& point) override;                                            // 0x5F4360
    int PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) override; // 0x5F41A0
    BlockBase* GetLinkedBlock() override;                                                                // 0x5F0670 - возвращает mCollisionProxy
};
