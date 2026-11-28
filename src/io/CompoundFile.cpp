#include "io/CompoundFile.h"

#include "io/CfbStorage.h"
#include "io/FilePath.h"

#include <stdio.h>

namespace {

const uint32 kFreeSect    = 0xFFFFFFFF;
const uint32 kEndOfChain  = 0xFFFFFFFE;
const uint32 kFatSect     = 0xFFFFFFFD;
const uint32 kDifSect     = 0xFFFFFFFC;
const uint32 kNoStream    = 0xFFFFFFFF;
const uint8 kSignature[8] = {0xD0, 0xCF, 0x11, 0xE0, 0xA1, 0xB1, 0x1A, 0xE1};

const uint32 kSectorSize     = 512;
const uint32 kMiniSectorSize = 64;
const uint32 kMiniCutoff     = 4096;
const uint32 kDirEntrySize   = 128;
const uint32 kHeaderDifat    = 109;
const uint32 kMaxNesting     = 64;

uint16 Get16(const uint8* p) {
    return static_cast<uint16>(p[0] | (p[1] << 8));
}

uint32 Get32(const uint8* p) {
    return static_cast<uint32>(p[0]) | (static_cast<uint32>(p[1]) << 8) | (static_cast<uint32>(p[2]) << 16) | (static_cast<uint32>(p[3]) << 24);
}

uint64 Get64(const uint8* p) {
    return Get32(p) | (static_cast<uint64>(Get32(p + 4)) << 32);
}

void Put16(uint8* p, uint16 v) {
    p[0] = static_cast<uint8>(v);
    p[1] = static_cast<uint8>(v >> 8);
}

void Put32(uint8* p, uint32 v) {
    for (uint32 i = 0; i < 4; i++) {
        p[i] = static_cast<uint8>(v >> (i * 8));
    }
}

void Put64(uint8* p, uint64 v) {
    Put32(p, static_cast<uint32>(v));
    Put32(p + 4, static_cast<uint32>(v >> 32));
}

uint32 DivUp(uint64 value, uint32 unit) {
    return static_cast<uint32>((value + unit - 1) / unit);
}

struct RawEntry {
    std::u16string mName;
    uint8 mType {};
    uint32 mLeft {};
    uint32 mRight {};
    uint32 mChild {};
    uint8 mClsid[16] {};
    uint32 mStateBits {};
    uint64 mCreated {};
    uint64 mModified {};
    uint32 mStart {};
    uint64 mSize {};
};

class CfbReader {
public:
    explicit CfbReader(const std::vector<uint8>& image)
        : mImage(image) {}

    std::shared_ptr<CfbEntry> Run() {
        if (!ReadHeader() || !ReadFat() || !ReadDirectory() || !ReadMini()) {
            return nullptr;
        }
        auto root   = std::make_shared<CfbEntry>();
        RawEntry& r = mEntries[0];
        if (r.mType != static_cast<uint8>(CfbType::Root)) {
            return nullptr;
        }
        FillCommon(*root, r);
        root->mType = CfbType::Root;
        mVisited.assign(mEntries.size(), false);
        mVisited[0] = true;
        if (!ReadChildren(*root, r.mChild, 0)) {
            return nullptr;
        }
        return root;
    }

private:
    bool ReadHeader() {
        if (mImage.size() < kSectorSize || memcmp(mImage.data(), kSignature, 8) != 0) {
            return false;
        }
        const uint8* h = mImage.data();
        uint16 shift   = Get16(h + 0x1E);
        if ((shift != 9 && shift != 12) || Get16(h + 0x20) != 6) {
            return false;
        }
        mSectorSize = 1u << shift;
        if (mImage.size() < mSectorSize) {
            return false;
        }
        mSectorCount = DivUp(mImage.size() - mSectorSize, mSectorSize);
        mMiniCutoff  = Get32(h + 0x38);
        if (mMiniCutoff == 0) {
            return false;
        }
        return true;
    }

    const uint8* Header() const { return mImage.data(); }

    // Хвост сектора за концом файла дополняется нулями
    bool ReadSector(uint32 sid, uint8* out) const {
        if (sid >= mSectorCount) {
            return false;
        }
        size_t offset = (static_cast<size_t>(sid) + 1) * mSectorSize;
        size_t avail  = mImage.size() - offset;
        size_t count  = avail < mSectorSize ? avail : mSectorSize;
        memcpy(out, mImage.data() + offset, count);
        if (count < mSectorSize) {
            memset(out + count, 0, mSectorSize - count);
        }
        return true;
    }

    bool ReadFat() {
        uint32 fatCount = Get32(Header() + 0x2C);
        if (fatCount > mSectorCount) {
            return false;
        }
        std::vector<uint32> fatSectors;
        for (uint32 i = 0; i < kHeaderDifat && fatSectors.size() < fatCount; i++) {
            fatSectors.push_back(Get32(Header() + 0x4C + i * 4));
        }
        uint32 perSector = mSectorSize / 4;
        std::vector<uint8> sector(mSectorSize);
        uint32 difat = Get32(Header() + 0x44);
        uint32 steps = 0;
        while (fatSectors.size() < fatCount && difat != kEndOfChain && difat != kFreeSect) {
            if (++steps > mSectorCount || !ReadSector(difat, sector.data())) {
                return false;
            }
            for (uint32 i = 0; i + 1 < perSector && fatSectors.size() < fatCount; i++) {
                fatSectors.push_back(Get32(sector.data() + i * 4));
            }
            difat = Get32(sector.data() + (perSector - 1) * 4);
        }
        if (fatSectors.size() < fatCount) {
            return false;
        }
        mFat.reserve(static_cast<size_t>(fatCount) * perSector);
        for (uint32 sid : fatSectors) {
            if (!ReadSector(sid, sector.data())) {
                return false;
            }
            for (uint32 i = 0; i < perSector; i++) {
                mFat.push_back(Get32(sector.data() + i * 4));
            }
        }
        return true;
    }

    // Не больше maxSectors секторов цепочки; цикл ловится по длине
    bool Chain(uint32 start, uint32 maxSectors, std::vector<uint32>& out) const {
        out.clear();
        uint32 sid = start;
        while (sid != kEndOfChain && out.size() < maxSectors) {
            if (sid >= mFat.size() || sid >= mSectorCount || out.size() >= mSectorCount) {
                return false;
            }
            out.push_back(sid);
            sid = mFat[sid];
        }
        return true;
    }

    bool ReadBig(uint32 start, uint64 size, std::vector<uint8>& out) const {
        uint64 needed = (size + mSectorSize - 1) / mSectorSize;
        if (needed > mSectorCount) {
            return false;
        }
        std::vector<uint32> chain;
        if (!Chain(start, static_cast<uint32>(needed), chain) || chain.size() < needed) {
            return false;
        }
        out.resize(static_cast<size_t>(needed) * mSectorSize);
        for (size_t i = 0; i < chain.size(); i++) {
            ReadSector(chain[i], out.data() + i * mSectorSize);
        }
        out.resize(static_cast<size_t>(size));
        return true;
    }

    // Весь поток до конца цепочки (каталог, miniFAT)
    bool ReadWhole(uint32 start, std::vector<uint8>& out) const {
        std::vector<uint32> chain;
        if (!Chain(start, mSectorCount, chain)) {
            return false;
        }
        out.resize(chain.size() * mSectorSize);
        for (size_t i = 0; i < chain.size(); i++) {
            ReadSector(chain[i], out.data() + i * mSectorSize);
        }
        return true;
    }

    bool ReadDirectory() {
        std::vector<uint8> dir;
        if (!ReadWhole(Get32(Header() + 0x30), dir)) {
            return false;
        }
        uint32 count = static_cast<uint32>(dir.size() / kDirEntrySize);
        if (count == 0) {
            return false;
        }
        bool v3 = mSectorSize == kSectorSize;
        mEntries.resize(count);
        for (uint32 i = 0; i < count; i++) {
            const uint8* p = dir.data() + i * kDirEntrySize;
            RawEntry& e    = mEntries[i];
            uint16 nameLen = Get16(p + 0x40);
            uint32 chars   = nameLen >= 2 ? nameLen / 2 - 1 : 0;
            if (chars > 31) {
                chars = 31;
            }
            for (uint32 c = 0; c < chars; c++) {
                char16_t ch = static_cast<char16_t>(Get16(p + c * 2));
                if (ch == 0) {
                    break;
                }
                e.mName.push_back(ch);
            }
            e.mType  = p[0x42];
            e.mLeft  = Get32(p + 0x44);
            e.mRight = Get32(p + 0x48);
            e.mChild = Get32(p + 0x4C);
            memcpy(e.mClsid, p + 0x50, 16);
            e.mStateBits = Get32(p + 0x60);
            e.mCreated   = Get64(p + 0x64);
            e.mModified  = Get64(p + 0x6C);
            e.mStart     = Get32(p + 0x74);
            // в версии 3 старшая половина размера может быть мусором
            e.mSize = v3 ? Get32(p + 0x78) : Get64(p + 0x78);
        }
        return true;
    }

    bool ReadMini() {
        const RawEntry& root = mEntries[0];
        if (root.mSize > 0 && !ReadBig(root.mStart, root.mSize, mMiniStream)) {
            return false;
        }
        std::vector<uint8> raw;
        uint32 first = Get32(Header() + 0x3C);
        if (first != kEndOfChain && first != kFreeSect) {
            if (!ReadWhole(first, raw)) {
                return false;
            }
        }
        mMiniFat.resize(raw.size() / 4);
        for (size_t i = 0; i < mMiniFat.size(); i++) {
            mMiniFat[i] = Get32(raw.data() + i * 4);
        }
        return true;
    }

    bool ReadMiniStream(uint32 start, uint64 size, std::vector<uint8>& out) const {
        uint64 needed = (size + kMiniSectorSize - 1) / kMiniSectorSize;
        uint64 total  = mMiniStream.size() / kMiniSectorSize;
        if (needed > total) {
            return false;
        }
        out.resize(static_cast<size_t>(size));
        uint32 sid = start;
        for (uint64 i = 0; i < needed; i++) {
            if (sid >= mMiniFat.size() || sid >= total) {
                return false;
            }
            size_t offset = static_cast<size_t>(i) * kMiniSectorSize;
            size_t count  = out.size() - offset < kMiniSectorSize ? out.size() - offset : kMiniSectorSize;
            memcpy(out.data() + offset, mMiniStream.data() + static_cast<size_t>(sid) * kMiniSectorSize, count);
            sid = mMiniFat[sid];
        }
        return true;
    }

    static void FillCommon(CfbEntry& entry, const RawEntry& raw) {
        entry.mName = raw.mName;
        memcpy(entry.mClsid, raw.mClsid, 16);
        entry.mStateBits = raw.mStateBits;
        entry.mCreated   = raw.mCreated;
        entry.mModified  = raw.mModified;
    }

    // Обход дерева братьев по возрастанию: левое поддерево, узел, правое
    bool ReadChildren(CfbEntry& parent, uint32 top, uint32 nesting) {
        if (nesting > kMaxNesting) {
            return false;
        }
        std::vector<uint32> stack;
        uint32 id = top;
        while (id != kNoStream || !stack.empty()) {
            while (id != kNoStream) {
                if (id >= mEntries.size() || mVisited[id]) {
                    return false;
                }
                mVisited[id] = true;
                stack.push_back(id);
                id = mEntries[id].mLeft;
            }
            uint32 node = stack.back();
            stack.pop_back();
            if (!AddChild(parent, node, nesting)) {
                return false;
            }
            id = mEntries[node].mRight;
        }
        return true;
    }

    bool AddChild(CfbEntry& parent, uint32 id, uint32 nesting) {
        const RawEntry& raw = mEntries[id];
        auto entry          = std::make_shared<CfbEntry>();
        FillCommon(*entry, raw);
        if (raw.mType == static_cast<uint8>(CfbType::Storage)) {
            entry->mType = CfbType::Storage;
            if (!ReadChildren(*entry, raw.mChild, nesting + 1)) {
                return false;
            }
        } else if (raw.mType == static_cast<uint8>(CfbType::Stream)) {
            entry->mType = CfbType::Stream;
            if (raw.mSize > 0) {
                bool ok = raw.mSize < mMiniCutoff ? ReadMiniStream(raw.mStart, raw.mSize, entry->mData) : ReadBig(raw.mStart, raw.mSize, entry->mData);
                if (!ok) {
                    return false;
                }
            }
        } else {
            return false;
        }
        parent.mChildren.push_back(std::move(entry));
        return true;
    }

    const std::vector<uint8>& mImage;
    uint32 mSectorSize  = kSectorSize;
    uint32 mSectorCount = 0;
    uint32 mMiniCutoff  = kMiniCutoff;
    std::vector<uint32> mFat;
    std::vector<uint32> mMiniFat;
    std::vector<uint8> mMiniStream;
    std::vector<RawEntry> mEntries;
    std::vector<bool> mVisited;
};

struct DirSlot {
    const CfbEntry* mEntry = nullptr;
    uint32 mLeft           = kNoStream;
    uint32 mRight          = kNoStream;
    uint32 mChild          = kNoStream;
    uint32 mDepth          = 0;
    bool mRed              = false;
    uint32 mStart          = 0;
    uint32 mSize           = 0;
};

class CfbWriter {
public:
    void Run(const CfbEntry& root, std::vector<uint8>& image) {
        Collect(root);
        Layout();
        Emit(image);
    }

private:
    void Collect(const CfbEntry& root) {
        mSlots.emplace_back();
        mSlots[0].mEntry = &root;
        CollectChildren(root, 0);
    }

    void CollectChildren(const CfbEntry& entry, uint32 self) {
        if (entry.mType == CfbType::Stream) {
            return;
        }
        // дети занимают подряд идущие номера, их поддеревья - дальше
        uint32 first = static_cast<uint32>(mSlots.size());
        for (size_t i = 0; i < entry.mChildren.size(); i++) {
            mSlots.emplace_back();
            mSlots.back().mEntry = entry.mChildren[i].get();
        }
        std::vector<uint32> ids(entry.mChildren.size());
        for (size_t i = 0; i < ids.size(); i++) {
            ids[i] = first + static_cast<uint32>(i);
        }
        mSlots[self].mChild = BuildTree(ids);
        for (size_t i = 0; i < entry.mChildren.size(); i++) {
            CollectChildren(*entry.mChildren[i], first + static_cast<uint32>(i));
        }
    }

    // Дерево сбалансировано по размеру поддеревьев, поэтому пустые ссылки
    // лежат на двух соседних глубинах. Узлы неполного нижнего уровня красные,
    // остальные чёрные - на любом пути одинаковое число чёрных узлов.
    uint32 BuildTree(const std::vector<uint32>& ids) {
        if (ids.empty()) {
            return kNoStream;
        }
        uint32 minNullDepth = 0xFFFFFFFF;
        uint32 top          = BuildRange(ids, 0, static_cast<uint32>(ids.size()), 0, minNullDepth);
        for (uint32 id : ids) {
            mSlots[id].mRed = mSlots[id].mDepth >= minNullDepth;
        }
        return top;
    }

    uint32 BuildRange(const std::vector<uint32>& ids, uint32 lo, uint32 hi, uint32 depth, uint32& minNullDepth) {
        if (lo >= hi) {
            if (depth < minNullDepth) {
                minNullDepth = depth;
            }
            return kNoStream;
        }
        uint32 mid              = lo + (hi - lo) / 2;
        mSlots[ids[mid]].mDepth = depth;
        uint32 left             = BuildRange(ids, lo, mid, depth + 1, minNullDepth);
        uint32 right            = BuildRange(ids, mid + 1, hi, depth + 1, minNullDepth);
        mSlots[ids[mid]].mLeft  = left;
        mSlots[ids[mid]].mRight = right;
        return ids[mid];
    }

    void Layout() {
        mMiniFat.clear();
        for (size_t i = 1; i < mSlots.size(); i++) {
            DirSlot& slot = mSlots[i];
            if (slot.mEntry->mType != CfbType::Stream) {
                continue;
            }
            uint32 size = static_cast<uint32>(slot.mEntry->mData.size());
            slot.mSize  = size;
            if (size == 0) {
                slot.mStart = kEndOfChain;
            } else if (size < kMiniCutoff) {
                uint32 start = static_cast<uint32>(mMiniFat.size());
                uint32 count = DivUp(size, kMiniSectorSize);
                for (uint32 s = 0; s < count; s++) {
                    mMiniFat.push_back(s + 1 < count ? start + s + 1 : kEndOfChain);
                }
                slot.mStart = start;
                mMiniStreams.push_back(static_cast<uint32>(i));
            } else {
                mBigStreams.push_back(static_cast<uint32>(i));
            }
        }
        uint32 miniStreamSize = static_cast<uint32>(mMiniFat.size()) * kMiniSectorSize;
        mDirSectors           = DivUp(mSlots.size() * kDirEntrySize, kSectorSize);
        mMiniFatSectors       = DivUp(mMiniFat.size() * 4, kSectorSize);
        mMiniStreamSectors    = DivUp(miniStreamSize, kSectorSize);
        uint32 data           = mDirSectors + mMiniFatSectors + mMiniStreamSectors;
        for (uint32 id : mBigStreams) {
            data += DivUp(mSlots[id].mSize, kSectorSize);
        }
        uint32 perSector = kSectorSize / 4;
        for (;;) {
            uint32 total = data + mFatSectors + mDifatSectors;
            uint32 fat   = DivUp(total, perSector);
            uint32 difat = fat > kHeaderDifat ? DivUp(fat - kHeaderDifat, perSector - 1) : 0;
            if (fat == mFatSectors && difat == mDifatSectors) {
                break;
            }
            mFatSectors   = fat;
            mDifatSectors = difat;
        }
        mTotalSectors = data + mFatSectors + mDifatSectors;
        mFat.assign(static_cast<size_t>(mFatSectors) * perSector, kFreeSect);

        uint32 next = 0;
        for (uint32 i = 0; i < mFatSectors; i++) {
            mFat[next++] = kFatSect;
        }
        mFirstDifat = mDifatSectors ? next : kEndOfChain;
        for (uint32 i = 0; i < mDifatSectors; i++) {
            mFat[next++] = kDifSect;
        }
        mFirstDir        = Allocate(next, mDirSectors);
        mFirstMiniFat    = Allocate(next, mMiniFatSectors);
        mFirstMiniStream = Allocate(next, mMiniStreamSectors);
        mSlots[0].mStart = mFirstMiniStream;
        mSlots[0].mSize  = miniStreamSize;
        for (uint32 id : mBigStreams) {
            mSlots[id].mStart = Allocate(next, DivUp(mSlots[id].mSize, kSectorSize));
        }
    }

    uint32 Allocate(uint32& next, uint32 count) {
        if (count == 0) {
            return kEndOfChain;
        }
        uint32 start = next;
        for (uint32 i = 0; i < count; i++) {
            mFat[next] = i + 1 < count ? next + 1 : kEndOfChain;
            next++;
        }
        return start;
    }

    uint8* Sector(std::vector<uint8>& image, uint32 sid) {
        return image.data() + (static_cast<size_t>(sid) + 1) * kSectorSize;
    }

    void Emit(std::vector<uint8>& image) {
        image.assign((static_cast<size_t>(mTotalSectors) + 1) * kSectorSize, 0);
        uint8* h = image.data();
        memcpy(h, kSignature, 8);
        Put16(h + 0x18, 0x003E);
        Put16(h + 0x1A, 0x0003);
        Put16(h + 0x1C, 0xFFFE);
        Put16(h + 0x1E, 9);
        Put16(h + 0x20, 6);
        Put32(h + 0x2C, mFatSectors);
        Put32(h + 0x30, mFirstDir);
        Put32(h + 0x38, kMiniCutoff);
        Put32(h + 0x3C, mFirstMiniFat);
        Put32(h + 0x40, mMiniFatSectors);
        Put32(h + 0x44, mFirstDifat);
        Put32(h + 0x48, mDifatSectors);
        for (uint32 i = 0; i < kHeaderDifat; i++) {
            Put32(h + 0x4C + i * 4, i < mFatSectors ? i : kFreeSect);
        }

        uint32 perSector = kSectorSize / 4;
        uint32 fatIndex  = kHeaderDifat;
        for (uint32 d = 0; d < mDifatSectors; d++) {
            uint8* s = Sector(image, mFatSectors + d);
            for (uint32 i = 0; i + 1 < perSector; i++) {
                Put32(s + i * 4, fatIndex < mFatSectors ? fatIndex : kFreeSect);
                fatIndex++;
            }
            Put32(s + (perSector - 1) * 4, d + 1 < mDifatSectors ? mFatSectors + d + 1 : kEndOfChain);
        }
        for (size_t i = 0; i < mFat.size(); i++) {
            Put32(Sector(image, static_cast<uint32>(i / perSector)) + (i % perSector) * 4, mFat[i]);
        }

        std::vector<uint8> dir(static_cast<size_t>(mDirSectors) * kSectorSize, 0);
        for (size_t i = 0; i < dir.size() / kDirEntrySize; i++) {
            uint8* p = dir.data() + i * kDirEntrySize;
            Put32(p + 0x44, kNoStream);
            Put32(p + 0x48, kNoStream);
            Put32(p + 0x4C, kNoStream);
            if (i >= mSlots.size()) {
                continue;
            }
            const DirSlot& slot   = mSlots[i];
            const CfbEntry& entry = *slot.mEntry;
            size_t chars          = entry.mName.size() < 31 ? entry.mName.size() : 31;
            for (size_t c = 0; c < chars; c++) {
                Put16(p + c * 2, entry.mName[c]);
            }
            Put16(p + 0x40, static_cast<uint16>((chars + 1) * 2));
            p[0x42] = static_cast<uint8>(i == 0 ? CfbType::Root : entry.mType);
            p[0x43] = slot.mRed ? 0 : 1;
            Put32(p + 0x44, slot.mLeft);
            Put32(p + 0x48, slot.mRight);
            Put32(p + 0x4C, slot.mChild);
            memcpy(p + 0x50, entry.mClsid, 16);
            Put32(p + 0x60, entry.mStateBits);
            Put64(p + 0x64, i == 0 ? 0 : entry.mCreated);
            Put64(p + 0x6C, entry.mModified);
            Put32(p + 0x74, slot.mStart);
            Put64(p + 0x78, slot.mSize);
        }
        WriteChain(image, mFirstDir, dir.data(), dir.size());

        std::vector<uint8> miniFat(static_cast<size_t>(mMiniFatSectors) * kSectorSize, 0xFF);
        for (size_t i = 0; i < mMiniFat.size(); i++) {
            Put32(miniFat.data() + i * 4, mMiniFat[i]);
        }
        WriteChain(image, mFirstMiniFat, miniFat.data(), miniFat.size());

        std::vector<uint8> mini(static_cast<size_t>(mMiniStreamSectors) * kSectorSize, 0);
        for (uint32 id : mMiniStreams) {
            const std::vector<uint8>& data = mSlots[id].mEntry->mData;
            memcpy(mini.data() + static_cast<size_t>(mSlots[id].mStart) * kMiniSectorSize, data.data(), data.size());
        }
        WriteChain(image, mFirstMiniStream, mini.data(), mini.size());

        for (uint32 id : mBigStreams) {
            const std::vector<uint8>& data = mSlots[id].mEntry->mData;
            WriteChain(image, mSlots[id].mStart, data.data(), data.size());
        }
    }

    // Все цепочки раскладываются подряд
    void WriteChain(std::vector<uint8>& image, uint32 start, const uint8* data, size_t size) {
        if (size > 0) {
            memcpy(Sector(image, start), data, size);
        }
    }

    std::vector<DirSlot> mSlots;
    std::vector<uint32> mMiniFat;
    std::vector<uint32> mFat;
    std::vector<uint32> mMiniStreams;
    std::vector<uint32> mBigStreams;
    uint32 mDirSectors        = 0;
    uint32 mMiniFatSectors    = 0;
    uint32 mMiniStreamSectors = 0;
    uint32 mFatSectors        = 0;
    uint32 mDifatSectors      = 0;
    uint32 mTotalSectors      = 0;
    uint32 mFirstDifat        = kEndOfChain;
    uint32 mFirstDir          = kEndOfChain;
    uint32 mFirstMiniFat      = kEndOfChain;
    uint32 mFirstMiniStream   = kEndOfChain;
};

bool ReadFile(const char* path, std::vector<uint8>& out) {
    FILE* f = FilePath::OpenFile(path, "rb");
    if (!f) {
        return false;
    }
    bool ok   = fseek(f, 0, SEEK_END) == 0;
    long size = ok ? ftell(f) : -1;
    ok        = ok && size >= 0 && fseek(f, 0, SEEK_SET) == 0;
    if (ok) {
        out.resize(static_cast<size_t>(size));
        ok = out.empty() || fread(out.data(), 1, out.size(), f) == out.size();
    }
    fclose(f);
    return ok;
}

bool CanWrite(const char* path) {
    FILE* f = FilePath::OpenFile(path, "r+b");
    if (!f) {
        return false;
    }
    fclose(f);
    return true;
}

} // namespace

CompoundFile::CompoundFile(const char* path, bool writable, std::shared_ptr<CfbEntry> root)
    : mPath(path), mWritable(writable), mRoot(std::move(root)) {
}

CompoundFile::~CompoundFile() {
    if (mDirty) {
        Flush();
    }
}

std::shared_ptr<CfbEntry> CompoundFile::Parse(const std::vector<uint8>& image) {
    CfbReader reader(image);
    return reader.Run();
}

void CompoundFile::Serialize(const CfbEntry& root, std::vector<uint8>& image) {
    CfbWriter writer;
    writer.Run(root, image);
}

std::unique_ptr<CfbStorage> CompoundFile::Open(const char* path, bool writable) {
    std::vector<uint8> image;
    if (!path || !ReadFile(path, image) || (writable && !CanWrite(path))) {
        return nullptr;
    }
    std::shared_ptr<CfbEntry> root = Parse(image);
    if (!root) {
        return nullptr;
    }
    std::shared_ptr<CompoundFile> file(new CompoundFile(path, writable, root));
    return std::make_unique<CfbStorage>(file, root);
}

std::unique_ptr<CfbStorage> CompoundFile::Create(const char* path) {
    if (!path) {
        return nullptr;
    }
    auto root   = std::make_shared<CfbEntry>();
    root->mName = u"Root Entry";
    root->mType = CfbType::Root;
    std::shared_ptr<CompoundFile> file(new CompoundFile(path, true, root));
    file->mDirty = true;
    if (!file->Flush()) {
        file->mDirty = false;
        return nullptr;
    }
    return std::make_unique<CfbStorage>(file, root);
}

bool CompoundFile::Flush() {
    if (!mDirty) {
        return true;
    }
    if (!mWritable) {
        return false;
    }
    std::vector<uint8> image;
    Serialize(*mRoot, image);
    std::string temp = mPath + ".tmp";
    FILE* f          = FilePath::OpenFile(temp.c_str(), "wb");
    if (!f) {
        return false;
    }
    bool ok = fwrite(image.data(), 1, image.size(), f) == image.size();
    ok      = fflush(f) == 0 && ok;
    ok      = fclose(f) == 0 && ok;
    if (!ok || !FilePath::RenameFile(temp.c_str(), mPath.c_str())) {
        FilePath::RemoveFile(temp.c_str());
        return false;
    }
    mDirty = false;
    return true;
}
