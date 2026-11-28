#pragma once
#include "core/common.h"
#include "core/rdeque.h"
#include "game/scheme/SchemePort.h"
#include "game/scheme/SchemeValue.h"

#include <stdio.h>

// SchemeFilePort - файловый input/output-Port Scheme-VM (тег 11), источник
// символьного потока для лексера конфигов (.sch). Внутри: FILE*, буфер
// rdeque<char> (порции 4КБ читаются по требованию, извлекаются с фронта) и
// ran3-ГСЧ для XOR-дешифровки SDTE-зашифрованных файлов. EOF - in-band -1.

// Состояние ran3 (вычитательный генератор Кнута): 55-int таблица + два курсора.
struct SchemeRan3 {
    int32 mTable[55];
    int32 mInext;
    int32 mInextp;
};

class SchemeFilePort : public SchemePort {
public:
    // 0x4B5BE0 - flags: bit0 = чтение ("rb"), bit1 = запись ("wb").
    SchemeFilePort(const char* filename, char flags);

    // 0x4B5D60 - закрыть файл, если владеет, и освободить буфер.
    ~SchemeFilePort();

    virtual int Close();           // 0x4B5670
    virtual int NextChar();        // 0x4B5820
    virtual int PeekChar();        // 0x4B5970
    virtual int WriteChar(char c); // 0x4B5A90
    virtual int IsCharReady();     // 0x4B5A60 - всегда -1
    virtual int IsEof();           // 0x4B5A70
    virtual int IsNotOpen();       // 0x4B5A80

    // Флаги открытия (аргумент flags конструктора)
    enum : int32 {
        kOpenRead  = 0x1, // "rb"
        kOpenWrite = 0x2, // "wb"
    };
    // Биты mStatus
    enum : int32 {
        kStatusOwnsFile = 0x1, // файл закрывает деструктор
        kStatusEof      = 0x2, // EOF или ошибка чтения
    };
    // Биты mOpenErr
    enum : int32 {
        kOpenErrFailed = 0x1, // fopen не удался
    };

    FILE* mFile {};
    int mStatus {kStatusOwnsFile};
    int mOpenErr {};
    rdeque<char> mReadDeque; // буфер прочитанных символов (порции 4КБ)
    uint8 mEncrypted {};     // файл зашифрован (SDTE)
    SchemeRan3 mRan3 {};

private:
    // 0x4B5690 - вызывается только из конструктора.
    int ProbeHeader();
    // Долить порцию в буфер, если он пуст (общая часть NextChar/PeekChar).
    void FillIfEmpty();
};

// Открытие порта: new SchemeFilePort -> проверка тега Port -> handle. ctx игнорируется.
// flags: bit0 = чтение ("rb"), bit1 = запись ("wb").
SchemeValue Scheme_OpenInputPort(void* ctx, const char* filename, int* pFlags);
SchemeValue Scheme_OpenInputPort2(void* ctx, const char* filename, int* pFlags);
