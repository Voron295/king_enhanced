#include "DoubleLinkedNode.h"

#include "io/GameFile.h"

// 0x5D2230 - this не используется: создаёт новый узел и вычитывает его из файла
DoubleLinkedNode* DoubleLinkedNode::CreateFromFile(FILE* f) {
    DoubleLinkedNode* node = new DoubleLinkedNode;
    node->ReadChainFromFile(f);
    return node;
}

// Маркер записи цепочки в файле
static const int32 kChainMarker = 0xFFFE;

// 0x5D2150 - маркер 0xFFFE, затем два флага по 4 байта: был ли сосед вперёд и назад.
// Возврат - результат последнего fwrite
int DoubleLinkedNode::WriteChainToFile(FILE* f) {
    WriteShortToFile(kChainMarker, f);
    uint32 raw = mNext ? 1u : 0u;
    fwrite(&raw, 4, 1, f);
    raw = mPrev ? 1u : 0u;
    return static_cast<int>(fwrite(&raw, 4, 1, f));
}

// 0x5D21A0. ReadShortFromFile расширяет знак, и маркер 0xFFFE из файла не совпадает с kChainMarker:
// на файле от WriteChainToFile чтение всегда кончается "Illegal format" и exit(0).
// Ненулевой dword даёт в поле-указателе литерал 1 (флаг "сосед был"); возврат - последний прочитанный dword
int DoubleLinkedNode::ReadChainFromFile(FILE* f) {
    if (ReadShortFromFile(f) != kChainMarker) {
        puts("Illegal format\n");
        exit(0);
    }
    uint32 raw = 0;
    fread(&raw, 4, 1, f);
    mNext = reinterpret_cast<DoubleLinkedNode*>(static_cast<uintptr_t>(raw != 0 ? 1 : 0));
    fread(&raw, 4, 1, f);
    mPrev = reinterpret_cast<DoubleLinkedNode*>(static_cast<uintptr_t>(raw != 0 ? 1 : 0));
    return static_cast<int>(raw);
}

// 0x5D2270
int DoubleLinkedNode::Write(FILE* f) {
    return WriteChainToFile(f);
}

void DoubleLinkedNode::Remove() {
    if (mPrev)
        mPrev->mNext = mNext;
    if (mNext)
        mNext->mPrev = mPrev;
    mPrev = nullptr;
    mNext = nullptr;
}

DoubleLinkedNode* DoubleLinkedNode::InsertAfter(DoubleLinkedNode* after) {
    auto result = after->mNext;
    mPrev       = after;
    mNext       = result;

    if (result) {
        result->mPrev = this;
    }
    after->mNext = this;
    return result;
}
