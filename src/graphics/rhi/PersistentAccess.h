#pragma once
#include "graphics/rhi/Device.h"
#include "graphics/rhi/PersistentRing.h"

namespace rhi {

struct PersistentMemory {
    uint8* mData {};
    uint32 mStorageSize {};
    // != 0 - кольцо констант из кусков такого размера
    uint32 mSlotSize {};
};

// Прямой доступ к постоянно отображённым буферам бэкенда в обход MapBuffer: для
// обёртки, которая ведёт кольца сама. Не часть Device
class PersistentAccess {
public:
    // false - буфер пишется только через MapBuffer
    virtual bool GetPersistentMemory(Buffer buffer, PersistentMemory* memory) = 0;
    // Кусок кольца констант, привязываемый к слотам. У колец вершин и индексов
    // смещение приходит с отрисовкой, для них вызов ничего не делает
    virtual void SetRingOffset(Buffer buffer, uint32 offset) = 0;
    // Ожидание видеокарты перед записью поверх данных, которые она может читать:
    // PreviousFrame - конец кадра до последнего Present, AllWork - всё отданное
    virtual void WaitForGpu(PersistentRing::Wait wait) = 0;

protected:
    ~PersistentAccess() = default;
};

// Бэкенд без обёрток; persistent (если не nullptr) - доступ к его буферам,
// nullptr у бэкенда без постоянного отображения
Device* CreateBackendDevice(Backend backend, PersistentAccess** persistent);

} // namespace rhi
