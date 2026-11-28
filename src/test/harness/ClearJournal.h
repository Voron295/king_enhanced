#pragma once
#include "core/common.h"

#include <string>
#include <vector>

// Очистки цвета за кадр. Вместе с пурпурной заливкой начала кадра показывает,
// какие пиксели кадр не перерисовал и кто их чистит
class ClearJournal {
public:
    void Add(const char* kind, int32 left, int32 top, int32 right, int32 bottom, uint32 color);
    void Reset();

    // Число очисток по путям, доля площади кадра и перечень прямоугольников
    std::string Format(uint32 frameWidth, uint32 frameHeight) const;

private:
    struct Entry {
        char mKind[4];
        int32 mLeft;
        int32 mTop;
        int32 mRight;
        int32 mBottom;
        uint32 mColor;
    };

    std::vector<Entry> mEntries;
};
