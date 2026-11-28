#pragma once
#include "core/DoubleLinkedNode.h"

class BlockRoom;
class Cluster;

class OvlRoom : public DoubleLinkedNode {
public:
    BlockRoom* mRoomBlock {};
    // Палитровая битовая маска комнаты (не имя). Загрузчик OverlayModule
    // выбрасывает строку имени комнаты и кладёт сюда аккумулятор
    // (1<<paletteIdx)|... по строкам PLM. В рендере ovl-узла эта маска
    // накладывается на OverlayModule::mActivePaletteMask (&=).
    int mPaletteMask {};
    Cluster* mCluster {};
    int mBackFileId {};
};
