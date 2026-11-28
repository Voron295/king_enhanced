#include "test/harness/ClearJournal.h"

#include <algorithm>
#include <cstdio>
#include <cstring>

namespace {

constexpr size_t kMaxListed = 24;

} // namespace

void ClearJournal::Add(const char* kind, int32 left, int32 top, int32 right, int32 bottom, uint32 color) {
    Entry entry {};
    strncpy(entry.mKind, kind, sizeof(entry.mKind) - 1);
    entry.mLeft   = left;
    entry.mTop    = top;
    entry.mRight  = right;
    entry.mBottom = bottom;
    entry.mColor  = color & 0xFFFFFFu;
    mEntries.push_back(entry);
}

void ClearJournal::Reset() {
    mEntries.clear();
}

std::string ClearJournal::Format(uint32 frameWidth, uint32 frameHeight) const {
    uint32 full  = 0;
    uint32 rects = 0;
    uint32 fills = 0;
    uint64 area  = 0;
    std::string list;
    for (size_t i = 0; i < mEntries.size(); ++i) {
        const Entry& entry = mEntries[i];
        if (entry.mKind[0] == 'C') {
            ++full;
        } else if (entry.mKind[0] == 'R') {
            ++fills;
        } else {
            ++rects;
        }
        const int32 l = std::max(entry.mLeft, 0);
        const int32 t = std::max(entry.mTop, 0);
        const int32 r = std::min(entry.mRight, static_cast<int32>(frameWidth));
        const int32 b = std::min(entry.mBottom, static_cast<int32>(frameHeight));
        if (r > l && b > t) {
            area += static_cast<uint64>(r - l) * static_cast<uint64>(b - t);
        }
        if (i < kMaxListed) {
            char item[96];
            snprintf(item, sizeof(item), " %s[%d,%d,%d,%d #%06X]", entry.mKind, entry.mLeft, entry.mTop, entry.mRight, entry.mBottom, entry.mColor);
            list += item;
        }
    }
    const double pixels = static_cast<double>(frameWidth) * frameHeight;
    char head[96];
    snprintf(head, sizeof(head), "C %u F %u R %u area %.1f%%", full, rects, fills, pixels > 0.0 ? 100.0 * static_cast<double>(area) / pixels : 0.0);
    return head + list;
}
