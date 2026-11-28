#include "game/scheme/SchemeFilePort.h"

#include "game/scheme/SchemeError.h"
#include "io/FilePath.h"
#include "io/GameFile.h"

#include <new>
#include <string.h>

// SchemeFilePort - файловый Port Scheme-VM: буфер rdeque<char>, ran3-ГСЧ и SDTE-дешифровка.

// Посев ran3 (вычитательный генератор Кнута без MBIG-wrap): table[54] = seed,
// 54 итерации перестановки idx = (21*n)%55, затем 4 прохода "разогрева"
// table[j] -= table[(j+31)%55], курсоры inext = 0 / inextp = 31.
static void Ran3Seed(SchemeRan3* r, int32 seed) {
    memset(r->mTable, 0, 55 * sizeof(int32));
    r->mTable[54] = seed;
    int32 mj      = seed;
    int32 mk      = 1;
    uint32 v5     = 0;
    for (uint32 i = 0; i < 0x46E; i += 0x15) {
        uint32 idx     = v5 % 55;
        r->mTable[idx] = mk;
        int32 t        = mj - mk;
        v5             = i + 0x15;
        mj             = r->mTable[idx]; // = только что записанный mk
        mk             = t;
    }
    for (int pass = 0; pass < 4; ++pass) {
        for (uint32 j = 0; j < 55; ++j) {
            r->mTable[j] -= r->mTable[(j + 31) % 55];
        }
    }
    r->mInext  = 0;
    r->mInextp = 31;
}

// 0x4B5690 - прочитать 4 байта заголовка в буфер; если это "SDTE" - пометить файл
// зашифрованным, снять магию из буфера и пересеять ran3 (seed 23728). Пустой fread -> EOF.
int SchemeFilePort::ProbeHeader() {
    char buf[4];
    int n = (int)fread(buf, 1, 4, mFile);
    if (n == 0) {
        mStatus |= kStatusEof;
        return 0;
    }
    mReadDeque.push_back(buf, buf + n);
    if (n == 4 && memcmp(buf, "SDTE", 4) == 0) {
        mEncrypted = 1;
        for (int i = 0; i < 4; ++i) { // снять магию из буфера
            mReadDeque.pop_front();
        }
        Ran3Seed(&mRan3, 23728);
    }
    return 0;
}

// 0x4B5BE0 - ran3 (seed 161803398) + fopen + чтение заголовка при чтении.
// Оба флага проверяются независимо и оба пишут mFile: при flags == 3 остаётся
// дескриптор "rb", а файл "wb" не закрывается.
SchemeFilePort::SchemeFilePort(const char* filename, char flags) {
    Ran3Seed(&mRan3, 161803398);
    if (flags & kOpenWrite) {
        mFile = FilePath::OpenFile(filename, "wb");
    }
    if (flags & kOpenRead) {
        mFile = FilePath::OpenFile(filename, "rb");
    }
    if (mFile) {
        if (flags & kOpenRead) {
            ProbeHeader();
        }
    } else {
        mOpenErr |= kOpenErrFailed;
    }
}

// 0x4B5D60 - закрыть файл (если владеет) и освободить буфер.
SchemeFilePort::~SchemeFilePort() {
    if (mStatus & kStatusOwnsFile) {
        Close();
    }
}

// 0x4B5670 - закрыть файл. Возврат: код fclose при открытом файле, иначе 0.
int SchemeFilePort::Close() {
    if (mFile) {
        int r = fclose(mFile);
        mFile = 0;
        return r;
    }
    return 0;
}

// Долить порцию в буфер, если он пуст: fread 4КБ, при SDTE каждый байт XOR-ится
// ran3-кейстримом (inext/inextp += 1 mod 55, table[inext] -= table[inextp],
// байт ^= table[inext]); пустой fread -> mStatus |= kStatusEof.
void SchemeFilePort::FillIfEmpty() {
    if (!mReadDeque.empty()) {
        return;
    }
    char buf[4096];
    int n = (int)fread(buf, 1, 0x1000, mFile);
    if (mEncrypted) {
        SchemeRan3* r = &mRan3;
        for (int k = 0; k < n; ++k) {
            int ni     = (r->mInext + 1) % 55;
            int np     = (r->mInextp + 1) % 55;
            r->mInext  = ni;
            r->mInextp = np;
            r->mTable[ni] -= r->mTable[np];
            buf[k] = (char)(buf[k] ^ (uint8)r->mTable[ni]);
        }
    }
    if (n) {
        mReadDeque.push_back(buf, buf + n);
    } else {
        mStatus |= kStatusEof;
    }
}

// 0x4B5820 - считать один символ. -1 = EOF.
int SchemeFilePort::NextChar() {
    FillIfEmpty();
    if (mReadDeque.empty()) {
        return -1;
    }
    return (uint8)mReadDeque.pop_front();
}

// 0x4B5970 - подсмотреть символ без извлечения. -1 = EOF.
int SchemeFilePort::PeekChar() {
    FillIfEmpty();
    if (mReadDeque.empty()) {
        return -1;
    }
    return (uint8)mReadDeque.front();
}

// 0x4B5A90 - записать символ в файл. mFile на null не проверяется: запись в порт,
// который не открылся, падает.
int SchemeFilePort::WriteChar(char c) {
    return fputc(c, mFile);
}

// 0x4B5A60 - заглушка, всегда -1.
int SchemeFilePort::IsCharReady() {
    return -1;
}

// 0x4B5A70 - EOF/ошибка чтения.
int SchemeFilePort::IsEof() {
    return mStatus & kStatusEof;
}

// 0x4B5A80 - файл не открыт / ошибка открытия.
int SchemeFilePort::IsNotOpen() {
    return mOpenErr;
}

// Открытие порта: new -> проверка тега Port -> handle{obj, 0, 11}. ctx игнорируется.
static SchemeValue OpenPortCore(const char* filename, char flags) {
    SchemeItem* obj = new SchemeFilePort(filename, flags);
    return SchemePortPtr(obj);
}

// 0x455DD0
SchemeValue Scheme_OpenInputPort(void* ctx, const char* filename, int* pFlags) {
    (void)ctx;
    return OpenPortCore(filename, (char)*pFlags);
}

// 0x455EC0
SchemeValue Scheme_OpenInputPort2(void* ctx, const char* filename, int* pFlags) {
    (void)ctx;
    return OpenPortCore(filename, (char)*pFlags);
}
