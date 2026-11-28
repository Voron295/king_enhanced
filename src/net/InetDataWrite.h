#pragma once
#include "core/common.h"
#include "game/road/Road.h" // PositionId

#include <vector>

class CfbStorage;

// Запись состояния игры в поток байт std::vector<char>. Тот же формат служит
// сохранению (поток "XAI" файла сохранения) и сетевой игре. Каждое поле, которое
// пишет AddXXX, читает ProcessReceivedXXX: формат идёт сплошным курсором, и
// расхождение ширины любого поля сдвигает весь хвост под-блока

// Дописать ровно sizeof(T) байт значения в конец потока; копия битовая (double -
// 8 байт без числовой конверсии)
template <typename T>
inline void InetWriteRaw(std::vector<char>& out, const T& value) {
    const char* const p = reinterpret_cast<const char*>(&value);
    out.insert(out.end(), p, p + sizeof(T));
}

// Дописать сырой диапазон байт: пару соседних полей одним куском или мёртвые
// восемь байт у InetSubBlock
inline void InetWriteBytes(std::vector<char>& out, const void* src, size_t count) {
    const char* const p = static_cast<const char*>(src);
    out.insert(out.end(), p, p + count);
}

// Позиция на дорожной сети в потоке: 7 записей, 32 байта без паддинга. Порядок не
// совпадает с порядком полей: сперва mDirFlags, потом mNodeId, третьим mRoadId
inline void InetWritePositionId(std::vector<char>& out, const PositionId& pos) {
    InetWriteRaw(out, pos.mDirFlags);
    InetWriteRaw(out, pos.mNodeId);
    InetWriteRaw(out, pos.mRoadId);
    InetWriteRaw(out, pos.mT);
    InetWriteRaw(out, pos.mVectorId);
    InetWriteRaw(out, pos.mSegmentId);
    InetWriteRaw(out, pos.mHopIndex);
}

// Строка в потоке: 4 байта длины, затем столько же байт. Строки игры хранятся
// вместе с завершающим NUL, поэтому длина - size(), то есть длина + 1
inline void InetWriteString(std::vector<char>& out, const std::vector<char>& str) {
    const int32 length = static_cast<int32>(str.size());
    InetWriteRaw(out, length);

    const uint32 count = static_cast<uint32>(str.size());
    for (uint32 i = 0; i < count; ++i) {
        const char c = str.data()[i];
        out.insert(out.end(), &c, &c + 1);
    }
}

// 0x491090 - открыть под-блок: 4 байта тега без NUL и 4 байта заглушки под размер;
// в *outOffset уходит смещение заглушки от начала потока
int32 InetAddSubBlockTypeString(std::vector<char>* out, const char* tag, int32* outOffset);

// 0x4910E0 - закрыть под-блок: вписать в заглушку размер полезной части и добить
// поток нулями до кратности 4
int32 InetWriteSubBlockSize(std::vector<char>* out, int32* offset);

// RAII-обёртка над парой выше
class InetSubBlock {
public:
    InetSubBlock(std::vector<char>& out, const char* tag)
        : mOut(&out) {
        InetAddSubBlockTypeString(mOut, tag, &mOffset);
    }

    ~InetSubBlock() {
        InetWriteSubBlockSize(mOut, &mOffset);
    }

private:
    InetSubBlock(const InetSubBlock&);
    InetSubBlock& operator=(const InetSubBlock&);

    std::vector<char>* mOut;
    int32 mOffset {};
};

// 0x483740 - создать в подхранилище одного сохранения поток "XAI" и записать в
// него весь блоб состояния мира. Неудачный CreateStream - лог severity 1,
// завершающий игру
void SaveGameStateToStorage(CfbStorage* storage);
