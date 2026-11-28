#pragma once
#include "core/DoubleLinkedNode.h"

class GameModule;
class Overlay;
class OvlRoom;
class Cluster;
class Renderer;

enum class OverayModuleSection : int {
    None,
    Image,
    Mask,
    Audio,
    EndOfFile,
    InvalidName1,
    InvalidName2,
    Plm,
    InvalidExtension
};

class OverlayModule {
protected:
    Overlay* mOverlayList;
    Cluster* mClusterList;
    OvlRoom* mRoomList;
    GameModule* mResModule;
    // Активная палитровая маска (стартует -1 = все биты). При рендере каждого
    // ovl-узла комнаты сужается через &= OvlRoom::mPaletteMask.
    int mActivePaletteMask;

public:
    OverlayModule(const char* filename, GameModule* res, bool useCommonMem);
    // 0x5EE420 - осушает списки overlay'ев и ovl-комнат
    ~OverlayModule();

    bool Allocate(bool useCommonMem);

    // Наложить палитровую маску комнаты (RenderOvlNode)
    void ApplyPaletteMask(int roomMask) { mActivePaletteMask &= roomMask; }
    // 0x5EE3A0 - после кадра: младший бит накопленной маски выбирает главную палитру модуля
    // и ставит её поверхности рендерера; маска сбрасывается в -1
    void ApplyActivePalette(Renderer* renderer);
};
