#pragma once
#include "core/common.h"
#include "game/road/Road.h" // PositionId

#include <vector>

class CfbStorage;

// 0x483FB0. Переключить в модуле уровня ключ записи obstacle/ambush/people;
// moduleId == -1 - записи модуль не назначен
void AiSvldApplyModuleTrigger(int32 moduleId, const std::vector<char>& triggerKey, bool active);

// Чтение состояния игры из потока байт одним курсором char** data. Тот же формат
// читается при загрузке сохранения и при приёме сетевого пакета. Ошибка в ширине
// любого поля сдвигает весь хвост под-блока; числовые поля переносятся побитово

// Прочитать ровно sizeof(T) байт из потока и сдвинуть курсор. Хвост потока не
// выровнен, поэтому копия через memcpy
template <typename T>
inline void InetReadRaw(char** data, T* dest) {
    memcpy(dest, *data, sizeof(T));
    *data += sizeof(T);
}

// Единственная числовая конверсия формата: float из потока расширяется в
// double-поле записи. Не путать с InetReadRaw<double>: одно и то же поле AI_Player
// едет в поток то 8 байтами ("SBLK"), то 4 ("NBLK"/"PLYX")
inline void InetReadFloatAsDouble(char** data, double* dest) {
    float src;
    memcpy(&src, *data, sizeof(float));
    *data += sizeof(float);
    *dest = src;
}

// Позиция на дорожной сети из потока: 7 чтений, 32 байта без паддинга. Порядок не
// совпадает с порядком полей: сперва mDirFlags, потом mNodeId, третьим mRoadId
inline void InetReadPositionId(char** data, PositionId* pos) {
    InetReadRaw(data, &pos->mDirFlags);
    InetReadRaw(data, &pos->mNodeId);
    InetReadRaw(data, &pos->mRoadId);
    InetReadRaw(data, &pos->mT);
    InetReadRaw(data, &pos->mVectorId);
    InetReadRaw(data, &pos->mSegmentId);
    InetReadRaw(data, &pos->mHopIndex);
}

// Тег под-блока - четыре байта без NUL, сравниваются одним little-endian dword
constexpr int32 InetMakeTag(char a, char b, char c, char d) {
    return static_cast<int32>(static_cast<uint32>(static_cast<uint8>(a)) | (static_cast<uint32>(static_cast<uint8>(b)) << 8) | (static_cast<uint32>(static_cast<uint8>(c)) << 16) | (static_cast<uint32>(static_cast<uint8>(d)) << 24));
}

// 0x491040 - снять заголовок под-блока {char tag[4] без NUL; int32 size}, где size -
// длина полезной части. Курсор сдвигается на 8, *outPayload - позиция сразу за
// заголовком. Возврат всегда 0
int32 InetExtractTypeAndOffset(char** data, int32* outTag, char** outPayload, int32* outSize);

// 0x491070 - перепрыгнуть под-блок целиком: *data = payload + ((size + 3) & ~3).
// Возврат всегда 0
int32 InetSeekReceived(char** data, char* payload, int32 size);

// RAII-обёртка под-блока на чтение. Деструктор перепрыгивает под-блок по
// заголовку независимо от того, сколько прочитало тело: рассинхрон ширины полей
// внутри под-блока портит значения, но не сдвигает хвост потока
class InetReadSubBlock {
public:
    explicit InetReadSubBlock(char** data)
        : mData(data) {
        InetExtractTypeAndOffset(mData, &mTag, &mPayload, &mSize);
    }

    ~InetReadSubBlock() {
        InetSeekReceived(mData, mPayload, mSize);
    }

    int32 tag() const { return mTag; }

    // Курсор ещё не дошёл до конца полезной части под-блока
    bool hasMoreData() const { return mPayload + mSize != *mData; }

private:
    InetReadSubBlock(const InetReadSubBlock&);
    InetReadSubBlock& operator=(const InetReadSubBlock&);

    char** mData;
    char* mPayload {};
    int32 mSize {};
    int32 mTag {};
};

// 0x47A2A0 - прочитать строку в байтовый вектор: 4 байта длины, затем столько же
// байт. Ёмкость выделяется точно под длину; длина вне потока фатальна
void InetReadString(char** data, std::vector<char>* dest);

// 0x460A30 - запись с именем name в [first, last); не нашлась - last
PlayerId AiFindPlayerByName(PlayerId first, PlayerId last, const char* name);

// 0x46EB40 - прочитать невыровненный dword по курсору, не сдвигая его
inline int32 InetPeekUnaligned32(char* const* slot) {
    return *reinterpret_cast<const int32*>(*slot);
}

// 0x68D6E8 - отметка игрового времени из сохранения: пишет AddGLBL перед записью
// блока "GLBL" и InetProcessReceivedGLBL при чтении (побитовая копия 8 байт).
// Читает InetRebaseSavedTime
inline double gSavedGameTimeBase = 0.0; // 0x68D6E8

// 0x66FD64 - магия формата сохранения (0x82345637)
inline const int32 gInetSaveVersion = -2110499273;

// Счётчик элементов вектора из потока сохранения. elemBytes - сколько байт потока
// занимает один элемент как минимум. Отрицательный счётчик или счётчик больше
// остатка потока завершает игру с ошибкой загрузки
uint32 InetReadCount(char** data, uint32 elemBytes);

// Координаты ассертов модуля ai_svld.cpp
inline const char* const kAiSvldFile = "C:\\Nek\\Vrappl\\Gi\\Htai\\ai_svld.cpp";
inline const char* const kAiSvldId   = "$Id: ai_svld.cpp 2001/9/10 17:11:42";

// 0x480A40 - перевести абсолютную отметку времени из шкалы сохранения в шкалу игры:
//     if (!(lo == -1 && hi == 0x7FEFFFFF))            // часовой DBL_MAX
//         *stamp = (GetAiGameTime() - gSavedGameTimeBase) + *stamp;
// Часовой сравнивается побитово: у не-числа сравнение с плавающей дало бы другой
// ответ. Порядок сложения значим
void InetRebaseSavedTime(double* stamp);

// 0x481EC0 - разбор одной записи презента ("PRNT") из блоба состояния мира при
// загрузке сохранения. Возврат всегда 0
int32 InetProcessReceivedPRSS(char** data);

// 0x482E10 - диспетчер тегов блоба состояния мира из потока "XAI" сохранения:
// внешний под-блок "TOTL", внутри цикл по под-блокам; "GLBL" - один вызов с самим
// дескриптором под-блока, остальные шесть - цикл до конца под-блока. Возврат всегда 0
int32 InetProcessReceived(char* data);

// 0x483970 - загрузка состояния мира из сохранения: прочитать поток "XAI" целиком,
// отдать InetProcessReceived и запустить пять хвостовых фиксапов. Неудачный
// OpenStream - лог severity 1, завершающий игру
void LoadGameStateFromStorage(CfbStorage* storage);
