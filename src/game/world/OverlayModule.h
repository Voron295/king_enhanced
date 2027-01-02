#pragma once
#include "core/DoubleLinkedNode.h"

class GameModule;
class Overlay;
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
    GameModule* mResModule;

public:
    OverlayModule(const char* filename, GameModule* res, bool useCommonMem);
    // 0x5EE420 - осушает список overlay'ев
    ~OverlayModule();

    bool Allocate(bool useCommonMem);
};
