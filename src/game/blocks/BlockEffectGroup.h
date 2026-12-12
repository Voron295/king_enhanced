#pragma once
#include "BlockContainer.h"

// Группа эффектов и оверлеев (файловый тип 5 с обычным именем - не "env"/"lamp"; внутренний 5).
// Имена "noz*" рисуются без записи в z-буфер (прозрачные оверлеи). Рантайм создаёт её и как корневую
// группу систем частиц (TaskParticles, TaskParticleSystem)
class TaskTouch;
class BlockEffectGroup : public BlockContainer {
public:
    // Блок-прокси коллизии (имя из файла)
    BlockBase* mCollisionProxy;
    // Задача-владелец блока (TaskTouch::AttachBlock): уходит в ColPoint::mHitOwner;
    // из файла не читается
    TaskTouch* mCollisionOwner;

    BlockEffectGroup(const char* name);

    int PushBlock(BlockBase* block) override;                                                            // 0x5F3770
    int ReadFromFile(FILE* f, void* data1, void* data2) override;                                        // 0x5F37C0
    int Render(int renderFlags, Renderer* renderer) override;                                            // 0x5F3690
    void Collect(int renderFlags, RenderCollector& collector) override;
    int ProcessColPoint(int flags, ColPoint& point) override;                                            // 0x5F3820
    int PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) override; // 0x5FCBE0
    BlockBase* GetLinkedBlock() override;                                                                // 0x5F0670 - возвращает mCollisionProxy
};
