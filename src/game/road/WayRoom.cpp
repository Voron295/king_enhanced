#include "game/road/WayRoom.h"

#include "game/road/WayInternal.h"
#include "game/road/WaySegmentRecord.h"

#include <string.h>

// 0x488D20 - три double из файла -> dVector3.
static void ReadVector3FromFile(dVector3* out, FILE* File) {
    double x, y, z;
    fread(&x, 8, 1, File);
    fread(&y, 8, 1, File);
    fread(&z, 8, 1, File);
    out->x = x;
    out->y = y;
    out->z = z;
}

// 0x488DC0 - 12 double (4 вектора по 3) из файла.
static void ReadBasisFromFile(dVector3* out, FILE* File) {
    double* p = &out[0].x;
    for (int i = 0; i < 12; ++i) {
        double d;
        fread(&d, 8, 1, File);
        p[i] = d;
    }
}

// 0x488C90
WayRoomNode::WayRoomNode(const char* name, int32 flags) {
    // Имя - буфер точной ёмкости.
    mName.insert(mName.end(), name, name + strlen(name) + 1);
    mPos.x = 0.0;
    mPos.y = 0.0;
    mPos.z = 0.0;
    // Базис по умолчанию - identity (диагональ 1.0, pos = 0).
    mBasis[0].x = 1.0;
    mBasis[0].y = 0.0;
    mBasis[0].z = 0.0;
    mBasis[1].x = 0.0;
    mBasis[1].y = 1.0;
    mBasis[1].z = 0.0;
    mBasis[2].x = 0.0;
    mBasis[2].y = 0.0;
    mBasis[2].z = 1.0;
    mBasis[3].x = 0.0;
    mBasis[3].y = 0.0;
    mBasis[3].z = 0.0;
    mHasBasis   = 0;
    mFlags      = flags;
}

// 0x488780
WayRoom::WayRoom(const char* name) {
    mName.insert(mName.end(), name, name + strlen(name) + 1);
}

WayRoom::~WayRoom() {
    // Записи и узлы удаляются здесь, свои три вектора освобождают
    // member-деструкторы.
    for (WaySegmentRecord* r : mSegments) {
        delete r;
    }
    for (WayRoomNode* n : mNodes) {
        delete n;
    }
}

int WayRoom::ReadBlock(FILE* File) {
    uint32 type;
    int curOffset, blockSize;
    WayReadTypeBlock(File, &type, &curOffset, &blockSize);

    if (type == FourCC('R', 'N', 'O', 'D')) {
        // узел-анкер
        uint32 nn;
        int nnOffset, nnSize;
        WayReadTypeBlock(File, &nn, &nnOffset, &nnSize);
        char nameBuf[128] = {};
        if (nn == FourCC('N', 'N', 'A', 'M')) {
            WayReadStringChunk(File, nnSize, nameBuf);
        }
        WaySeekToNextBlock(File, nnOffset, nnSize);

        WayRoomNode* node = new WayRoomNode(nameBuf, 0);
        mNodes.push_back(node);

        while (blockSize + curOffset - ftell(File) != 0) {
            uint32 t;
            int off, sz;
            WayReadTypeBlock(File, &t, &off, &sz);
            if (t == FourCC('P', 'O', 'S', 'N')) {
                dVector3 v;
                ReadVector3FromFile(&v, File);
                mNodes.back()->mPos = v;
            } else if (t == FourCC('O', 'R', 'T', 'N')) {
                WayRoomNode* n = mNodes.back();
                ReadBasisFromFile(n->mBasis, File);
                n->mPos      = n->mBasis[3]; // 4-й вектор базиса - тоже позиция
                n->mHasBasis = 1;
            } else if (t == FourCC('F', 'L', 'A', 'G')) {
                int flag;
                fread(&flag, 4, 1, File);
                mNodes.back()->mFlags = flag;
            }
            WaySeekToNextBlock(File, off, sz);
        }
    } else if (type == FourCC('R', 'S', 'E', 'G')) {
        // сегмент
        if (blockSize + curOffset - ftell(File) != 0) {
            do {
                uint32 t;
                int off, sz;
                WayReadTypeBlock(File, &t, &off, &sz);
                if (t == FourCC('A', 'T', 'T', 'R')) {
                    int32 flags;
                    fread(&flags, 4, 1, File);
                    // Бит класса по типу записи.
                    WaySegmentRecord* rec;
                    if (flags & WaySegmentRecord::kFlagClassB) {
                        rec = new WaySegmentRecord(flags | WaySegmentRecord::kFlagClassB);
                    } else {
                        rec = new WaySegmentRecord(flags | WaySegmentRecord::kFlagClassA);
                    }
                    mSegments.push_back(rec);
                    // 8 байт -> mSideMargin, 4 байта -> mTrafficClass (последняя запись).
                    WaySegmentRecord* r = mSegments.back();
                    fread(&r->mSideMargin, 8, 1, File);
                    fread(&r->mTrafficClass, 4, 1, File);
                } else if (mSegments.empty()) {
                    // Данные сегмента до его ATTR отнести не к чему - чанк пропускается
                } else if (t == FourCC('R', 'T', 'E', 'N')) {
                    char src[1024];
                    WayReadStringChunk(File, sz, src);
                    WaySegmentRecord* r = mSegments.back();
                    r->mName.insert(r->mName.end(), src, src + strlen(src) + 1);
                } else if (t == FourCC('V', 'D', 'A', 'T')) {
                    int count;
                    fread(&count, 4, 1, File);
                    if (count > 0) {
                        for (int i = 0; i < count; ++i) {
                            dVector3 v;
                            ReadVector3FromFile(&v, File);
                            mSegments.back()->mPoints.push_back(v);
                        }
                    }
                } else if (t == FourCC('W', 'D', 'T', 'H')) {
                    while (sz + off - ftell(File) != 0) {
                        double w;
                        fread(&w, 8, 1, File);
                        mSegments.back()->mWidth.push_back(w);
                    }
                }
                WaySeekToNextBlock(File, off, sz);
            } while (blockSize + curOffset - ftell(File) != 0);
        }
    }

    WaySeekToNextBlock(File, curOffset, blockSize);
    return 0;
}
