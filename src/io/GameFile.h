#pragma once
#include "core/common.h"
#include "math/BoundSphere.h"
#include "math/Matrix.h" // ReadMatrixFromFile пишет поля right/front/up/pos
#include "math/Plane.h"
#include "math/Vector4.h"

#include <cstdio>
#include <cstdlib>
#include <cstring> // memcpy - перенос слота в float, strchr

// Файловый IO. Ошибки чтения не проверяются - EOF ломает последовательность
// маркеров 333/555/444 и ловится проверками выше.

class GfxSurface;
// 0x5E99B0 - сохранить поверхность в уже открытый FILE* в формате TGA.
void WriteScreenshot(GfxSurface* surface, FILE* file);

// -------------------------------------------------------------------------
// Чтение сырых данных
// -------------------------------------------------------------------------

// 0x5EC050 - чтение строки .res-файла: байты до нулевого (не до перевода строки)
// либо до EOF; терминатор пишется всегда. В буфер попадает не больше size - 1 байт,
// остаток строки дочитывается и отбрасывается, чтобы следующая строка начиналась
// с начала записи.
inline void fgets0(char* buf, size_t size, FILE* f) {
    char* const last = buf + size - 1;
    int32 c          = fgetc(f);
    if (static_cast<uint8>(c) != 0) {
        while (!feof(f)) {
            if (buf < last) {
                *buf++ = static_cast<char>(c);
            }
            c = fgetc(f);
            if (static_cast<uint8>(c) == 0) {
                break;
            }
        }
    }
    *buf = '\0';
}

// Строка текстового файла через fgets; хвост строки длиннее буфера пропускается
// до '\n', а не разбирается следующей строкой.
inline char* fgetsLine(char* buf, int32 size, FILE* f) {
    char* result = fgets(buf, size, f);
    if (result && !strchr(buf, '\n')) {
        int32 c;
        do {
            c = fgetc(f);
        } while (c != '\n' && c != EOF);
    }
    return result;
}

// -------------------------------------------------------------------------
// Примитивы разбора .b3d
// -------------------------------------------------------------------------

// Буфером fread служит переменная, засеянная указателем FILE*: при неудачном чтении
// наружу уходит сам указатель (целиком, младшим словом или как float).

// 0x5AB070 - читает 2 байта со знаковым расширением: слово 0xFFFE приходит как -2.
// На этом расширении держится проверка маркера в DoubleLinkedNode::ReadChainFromFile.
inline int32 ReadShortFromFile(FILE* f) {
    uint32 slot = static_cast<uint32>(reinterpret_cast<uintptr_t>(f));
    fread(&slot, 2, 1, f);
    return static_cast<int16>(slot & 0xFFFF);
}

// 0x5AB090 - пишет short: сначала младший байт, затем старший (сдвиг арифметический).
inline int32 WriteShortToFile(int32 value, FILE* f) {
    fputc(value, f);
    return fputc(value >> 8, f);
}

// 0x5AB0E0 - пишет int двумя словами, младшее вперёд (сдвиг арифметический).
inline int32 WriteIntToFile(int32 value, FILE* f) {
    WriteShortToFile(value, f);
    return WriteShortToFile(value >> 16, f);
}

// 0x5AB0C0 - то же, что ReadShortFromFile, но возврат - всё значение.
inline int32 ReadIntFromFile(FILE* f) {
    uint32 slot = static_cast<uint32>(reinterpret_cast<uintptr_t>(f));
    fread(&slot, 4, 1, f);
    return static_cast<int32>(slot);
}

// 0x5AB110 - читает 4-байтовый float.
inline float ReadFloatFromFile(FILE* f) {
    uint32 slot = static_cast<uint32>(reinterpret_cast<uintptr_t>(f));
    fread(&slot, 4, 1, f);
    float v;
    memcpy(&v, &slot, sizeof(v));
    return v;
}

// Поле имени в .b3d - 32 байта.
inline constexpr size_t kB3dNameSize = 0x20;

// Имя из .b3d: нуль внутри поля в файле не гарантирован, поэтому последний байт поля
// всегда становится терминатором - имя помещается в 32-байтовые поля классов.
template <size_t N>
inline void ReadNameFromFile(char (&buf)[N], FILE* f) {
    static_assert(N >= kB3dNameSize);
    if (fread(buf, kB3dNameSize, 1, f) != 1) {
        buf[0] = '\0';
    }
    buf[kB3dNameSize - 1] = '\0';
}

// 0x5AB710 - три ReadFloatFromFile подряд в x/y/z.
inline void ReadVectorFromFile(Vector3& v, FILE* f) {
    v.x = ReadFloatFromFile(f);
    v.y = ReadFloatFromFile(f);
    v.z = ReadFloatFromFile(f);
}

// 0x5AB990 - четыре ReadVectorFromFile подряд по +0x00/+0x0C/+0x18/+0x24
// (right, front, up, pos).
inline void ReadMatrixFromFile(Matrix& m, FILE* f) {
    ReadVectorFromFile(m.right, f);
    ReadVectorFromFile(m.front, f);
    ReadVectorFromFile(m.up, f);
    ReadVectorFromFile(m.pos, f);
}

// 0x5E5670 - 4 float
inline void ReadVector4FromFile(Vector4& v, FILE* f) {
    v.x = ReadFloatFromFile(f);
    v.y = ReadFloatFromFile(f);
    v.z = ReadFloatFromFile(f);
    v.w = ReadFloatFromFile(f);
}

inline void ReadVector4FromFile(BoundSphere& sphere, FILE* f) {
    ReadVectorFromFile(sphere.center, f);
    sphere.radius = ReadFloatFromFile(f);
}

inline void ReadVector4FromFile(Plane& plane, FILE* f) {
    ReadVectorFromFile(plane.normal, f);
    plane.dist = ReadFloatFromFile(f);
}

// -------------------------------------------------------------------------
// Разбор текстовых строк
// -------------------------------------------------------------------------

// 0x5AB130 - однопараметровый strtok: разбивает *ptr на месте по пробелам/табам,
// продвигает *ptr за токен, возвращает начало токена (или nullptr при NULL/упоре в
// управляющий символ < ' '). Состояние - в самом указателе. Сравнения беззнаковые,
// чтобы символы >= 0x80 считались частью токена. Используют загрузчики .b3d/.res.
inline char* GameStrtok(char** ptr) {
    char* p = *ptr;
    if (!p) {
        return nullptr;
    }
    while (*p == ' ' || *p == '\t') {
        ++p;
    }
    if ((uint8)*p < ' ') { // первый значащий символ - управляющий
        *ptr = nullptr;
        return nullptr;
    }
    char* result = p;
    if ((uint8)*p > ' ') { // продвигаемся по телу токена
        uint8 c;
        do {
            c = (uint8) * ++p;
        } while (c > ' ');
    }
    if (*p == ' ' || *p == '\t') { // токен упёрся в пробел/таб
        *p        = 0;
        uint8 nxt = (uint8)p[1];
        *ptr      = (nxt >= ' ' || nxt == '\t') ? p + 1 : nullptr;
    } else { // упор в управляющий символ - конец строки
        *ptr = nullptr;
        *p   = 0;
    }
    return result;
}
