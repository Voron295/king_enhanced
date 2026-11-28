#pragma once
#include "core/common.h"

#include <vector>

// Типы блоков данных (AddDataBlock) игровых пакетов и записей реплея. Значения -
// часть формата реплеев и сетевого протокола
enum : int32 {
    kNetMsgItemBirth     = 0x384, // предмет родился, спавн по имени модуля
    kNetMsgJoinAnswer    = 0x385, // хост клиенту: [номер игрока][место в таблице ников либо 0xFF][ник хоста]
    kNetMsgJoinRequest   = 0x386, // клиент всем: ник
    kNetMsgItemBirthById = 0x387, // предмет родился, спавн по id
    kNetMsgItemState     = 0x388, // предмет жив либо скрыт
    kNetMsgRaceSetup     = 0x3B6, // хост всем: настройки заезда
    kNetMsgPlayerLoaded  = 0x3B7, // игрок догрузил уровень
    kNetMsgEndGame       = 0x3B8, // фаза экрана конца гонки; 6 - выход в меню
    kNetMsgRaceScore     = 0x3B9, // очки игрока в гонке
    kNetMsgRestartRace   = 0x3BA,
    kNetMsgWeather       = 0x3BB, // время суток и погода
    kNetMsgMineState     = 0x3BC,
    kNetMsgEffectAtPos   = 0x3BD, // эффект в точке (искры, осколки, дым, взрыв)
    kNetMsgVehicleSwitch = 0x3BE, // камера пересела на другую машину
    kNetMsgPlayerVehicle = 0x3BF, // vr-id машины игрока
    kNetMsgWipers        = 0x3C0,
    kNetMsgPinState      = 0x3C1, // шипы
    kNetMsgRadarState    = 0x3C2,
    kNetMsgBenzoState    = 0x3C3, // маска взорванных колонок заправки
    kNetMsgItemBase      = 0x3D4, // gInetMsgIdBase: сообщения движущихся предметов
    // Записи игроков сетевой сессии занимают диапазон kNetMsgMpPlayerFirst..kNetMsgMpPlayerLast
    kNetMsgMpPlayerFirst = 0x3DF,
    kNetMsgNewPlayer     = 0x3DF,
    kNetMsgPlayerState   = 0x3E0,
    kNetMsgServerId      = 0x3E2,
    kNetMsgMpPlayerLast  = 0x3E7,
};

// Род эффекта в блоке kNetMsgEffectAtPos (первый байт записи)
enum : uint8 {
    kNetEffectSparks      = 1,
    kNetEffectSparks2     = 2,
    kNetEffectCrashDebris = 3,
    kNetEffectDamageSmoke = 4,
    kNetEffectExhaust     = 5,
    kNetEffectVapor       = 6,
    kNetEffectSmokePlume  = 9,
    kNetEffectBlow        = 10,
};

// Сериализатор и парсер сетевых пакетов игры. Буфер message: заголовок 8 байт
// {int totalSize; int blocksCount}, далее блоки подряд; currentOffset - курсор
// чтения и записи
class InetMessage final {
public:
    // 0x602C20 - пустой пакет {totalSize = 8, blocksCount = 0}, currentOffset = 8
    InetMessage();
    // 0x602D70
    ~InetMessage() = default;

    virtual int GetBlocksCount(); // 0x602CD0 - header[1]
    virtual int GetSize();        // 0x602CC0 - header[0]

    // 0x602CE0 - сброс буфера в пустой пакет
    void Reset();

    // Тег блока - его первый байт
    enum BlockTag : uint8 {
        kPoseBlock     = 0x07,
        kIntFloatBlock = 0x2A,
        kIntPairBlock  = 0x2D,
        kDataBlock     = 0x78,
    };

    // Запись блоков; каждый возвращает новый blocksCount.
    // 0x602EC0. [7][int type][byte subType][6 float] - позиция и три угла
    // (CMatrix::GetPosAndRot)
    int AddPoseBlock(int32 type, const float* pose, uint8 subType);
    // 0x602F40. [0x2A][int type][float value]
    int AddIntFloatBlock(int32 type, double value);
    // 0x602FA0. [0x2D][int type][int value]
    int AddIntPairBlock(int32 type, int32 value);
    // 0x603000. [0x78][int type][int size][size байт data]
    int AddDataBlock(int32 type, const void* data, int32 size);

    // 0x603060 - загрузить сырой пакет [data, data + size), currentOffset = 8.
    // Пакет с битой разметкой блоков загружается пустым
    char* Init(const char* data, int32 size);
    // 0x6030D0 - тип текущего блока в *out. 0 - ok, 1 - конец, 3 - неизвестный тег,
    // 4 - за концом, 5 - пакет недокачан
    int GetBlockType(int* out);
    // 0x6031E0 - курсор на первый блок, всегда 0
    int SeekToStart() {
        currentOffset = 8;
        return 0;
    }
    // 0x6031F0 - сдвинуть курсор на следующий блок и вернуть GetBlockType
    int SeekNext();
    // Разобрать текущий блок: 0 при совпадении тега, иначе 3
    int ReadPoseBlock(int* type, float* pose, int* subType); // 0x6032E0
    int ReadIntFloatBlock(int* type, float* value);          // 0x603350
    int ReadIntPairBlock(int* type, int* value);             // 0x603390
    // 0x6033D0 - блок длиннее capacity не читается (возврат 3)
    int ReadDataBlock(int* type, char* data, int capacity, int* size);

    // Сырой пакет для отправки
    const char* GetData() const { return message.data(); }
    int GetDataLength() const { return (int)message.size(); }

private:
    // 0x603460
    void ApplyByte(uint8 b) { message.push_back((char)b); }
    // 0x47A3A0
    void ApplyDword(int32 v) {
        message.insert(message.end(), (const char*)&v, (const char*)&v + 4);
    }
    // Блоки пакета лежат в его границах и занимают его целиком
    bool IsWellFormed() const;
    // header[0] = размер, header[1] = ++blocksCount
    int FinishBlock() {
        *(int32*)message.data() = (int32)message.size();
        ++blocksCount;
        *((int32*)message.data() + 1) = blocksCount;
        return blocksCount;
    }

    std::vector<char> message;
    int32 blocksCount {};
    int32 currentOffset {};
};

// 0x602180 - сырой пакет всем остальным игрокам сессии
int SendMessageToAllPlayers(const void* data, int size);
// 0x6021A0 - сырой пакет одному игроку по его номеру в транспорте
int SendMessageToPlayer(int32 player, const void* data, int size);

// 0x67D10A - база id сетевых сообщений сессии (InitGameSessionVehicles ставит 980).
// Знаковый: отправители читают её со знаком. id канала светофоров - база + 1
inline int16 gInetMsgIdBase = 980;
