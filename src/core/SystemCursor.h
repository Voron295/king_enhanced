#pragma once
#include "core/common.h"

#include <vector>

class Mask;

namespace platform {
struct CursorImage;
}

// Курсор меню, показанный курсором системы: он идёт за мышью без задержки
// вывода кадра и уходит за окно вместе с ней. Маска переводится в пиксели окна
// с масштабом кадра в окне
class SystemCursor {
public:
    // hotX/hotY - точка маски под мышью. false - показать нечем, курсор
    // рисуется в кадре
    bool Show(Mask* mask, int32 hotX, int32 hotY);
    void Release();

private:
    std::vector<uint32> mSource;
    std::vector<uint32> mScratch;
    uint32 mSourceWidth {};
    uint32 mSourceHeight {};
    int32 mHotX {};
    int32 mHotY {};
    int32 mViewWidth {};
    int32 mViewHeight {};
    int32 mFrameWidth {};
    int32 mFrameHeight {};
    // Кэш собран, даже если курсора системы из него не вышло
    bool mBuilt {};
    platform::CursorImage* mImage {};
};

extern SystemCursor gSystemCursor;
