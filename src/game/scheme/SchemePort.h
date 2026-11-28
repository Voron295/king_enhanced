#pragma once
#include "core/common.h"
#include "game/scheme/SchemeItem.h"

// 0x64C068 - SchemePort: абстрактная база input/output-порта Scheme-VM (тег 11).
// Из порта лексер тянет текст .sch-конфигов, в него печатают write/display
// эвалуатора. Наследник в проекте один - SchemeFilePort; диспатч идёт по
// фактической vtable объекта.
class SchemePort : public SchemeItem {
public:
    virtual int TypeTag() { return kSchemeTagPort; }  // 0x4AC200
    virtual const char* ToString() { return "Port"; } // 0x4AC210

    virtual int Close()           = 0;                // закрыть файл; возврат - код fclose
    virtual int NextChar()        = 0;                // взять символ; -1 = EOF
    virtual int PeekChar()        = 0;                // подсмотреть символ; -1 = EOF
    virtual int WriteChar(char c) = 0;                // возврат - код putc
    virtual int IsCharReady()     = 0;                // заглушка -> -1
    virtual int IsEof()           = 0;                // EOF/ошибка чтения
    virtual int IsNotOpen()       = 0;                // файл не открыт
};
