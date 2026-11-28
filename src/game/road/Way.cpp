#include "game/road/Way.h"

#include "game/road/RoadSegment.h"
#include "game/road/WayInternal.h"
#include "io/FilePath.h"
#include "io/GameFile.h"

#include <string.h>

// 0x4889B0
Way::Way() {
    mRooms.emplace_back("$$$DefaultRoom");

    // clear + вставка строки с NUL (для пустого вектора = точная копия).
    static const char kDefaultRoute[] = "DEFAULT_ROUTE";
    mRouteName.insert(mRouteName.end(), kDefaultRoute, kDefaultRoute + sizeof(kDefaultRoute));
}

void Way::ReadGromEntry(FILE* File) {
    uint32 type;
    int curOffset, blockSize;
    WayReadTypeBlock(File, &type, &curOffset, &blockSize);

    if (type == FourCC('G', 'R', 'O', 'M')) {
        uint32 rn;
        int rnOffset, rnSize;
        WayReadTypeBlock(File, &rn, &rnOffset, &rnSize);
        char nameBuf[128] = {};
        if (rn == FourCC('R', 'N', 'A', 'M')) {
            WayReadStringChunk(File, rnSize, nameBuf);
        }
        WaySeekToNextBlock(File, rnOffset, rnSize);

        // Сегменты/узлы читаются в только что добавленную комнату.
        WayRoom& room = mRooms.emplace_back(nameBuf);
        while (blockSize + curOffset - ftell(File) != 0) {
            room.ReadBlock(File);
        }
    }

    WaySeekToNextBlock(File, curOffset, blockSize);
}

int Way::LoadFromFile(FILE* File) {
    uint32 type;
    int curOffset, wtwrSize;
    WayReadTypeBlock(File, &type, &curOffset, &wtwrSize);

    if (type == FourCC('W', 'T', 'W', 'R')) {
        while (wtwrSize + curOffset - ftell(File) != 0) {
            uint32 t;
            int off, sz;
            WayReadTypeBlock(File, &t, &off, &sz);
            if (t == FourCC('M', 'N', 'A', 'M')) {
                char src[1024];
                WayReadStringChunk(File, sz, src);
                mModuleName.insert(mModuleName.end(), src, src + strlen(src) + 1);
            } else if (t == FourCC('G', 'D', 'A', 'T')) {
                while (sz + off - ftell(File) != 0) {
                    ReadGromEntry(File);
                }
            }
            WaySeekToNextBlock(File, off, sz);
        }
    } else if (type == FourCC('G', 'D', 'A', 'T')) {
        while (wtwrSize + curOffset - ftell(File) != 0) {
            ReadGromEntry(File);
        }
    }

    WaySeekToNextBlock(File, curOffset, wtwrSize);
    return 0;
}

int Way::LoadFromFilename(char* filename) {
    FILE* f = FilePath::OpenFile(filename, "rb");
    if (!f) {
        return -1;
    }
    int r = LoadFromFile(f);
    fclose(f);
    return r;
}
