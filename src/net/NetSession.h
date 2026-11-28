#pragma once
#include "core/common.h"

#include <vector>

// Сетевая сессия приложения: лобби поверх транспорта. Заявка клиента
// (kNetMsgJoinRequest) и ответ хоста (kNetMsgJoinAnswer) ходят игровыми пакетами
class NetSession {
public:
    // Строки списка соединений в меню сетевой игры
    enum Connection {
        kConnectionLan,     // хост ищется в локальной сети
        kConnectionAddress, // адрес хоста вводит игрок
        kConnectionCount,
    };

    int32 mCurrentPlayer = 0; // номер отправителя последнего сообщения в транспорте
    int32 mHostPlayer    = 0; // клиент: номер хоста в транспорте
    int32 mIsOn          = 0;
    enum : int32 {
        kRoleNone   = 0,
        kRoleClient = 1, // клиент принят хостом
        kRoleHost   = 2,
    };
    // Место в таблице ников, которого не дали: отказ хоста в ответе на заявку
    static constexpr uint8 kNoLobbySlot = 0xFF;

    int32 mRole             = 0;
    int32 mConnectionIndex  = 0; // выбранное соединение в меню
    int32 mLocalPlayerIndex = 0; // порядковый номер игрока: хост 0, клиенты с 1
    int32 mLobbySlot        = 0; // место в таблице ников
    // Шаг рассылки состояния мира, мс; 0 - каждый кадр
    double mSendIntervalMs              = 0.0;
    uint32 mPlayersCount                = 1;
    int (*mTryToAddPlayer)(const char*) = nullptr;

    static const char* GetConnectionName(int32 index);
    bool UsesAddress() const { return mConnectionIndex == kConnectionAddress; }

    // 0x5C3990 - address: хост для клиента; пусто - поиск в локальной сети
    void Init(const char* address);
    // 0x5C3A30
    void Destroy();
    // 0x5C3A70 - поднять хост сетевой игры; 0 - не вышло
    int InitAsHost();
    // 0x5C3C00 - шаг подключения клиентом, зовётся каждый кадр до mRole == kRoleClient;
    // отказ хоста гасит сессию (mIsOn == 0). hostName - ник хоста
    void InitAsClient(const char* nickname, char* hostName);
    // 0x5C5570 - настройки заезда от хоста: 0 - ещё нет, 2 - хост ушёл,
    // 1 - получены в buffer (не больше capacity байт)
    int ReceiveHostSettings(char* buffer, int capacity, int* size);
    // 0x5C5700 - принять заявки игроков в лобби хоста
    void AwaitForPlayers(const char* nickname);

private:
    // Ответ хоста на заявку; повторная заявка получает прежний ответ
    struct Applicant {
        int32 mPlayer;
        uint8 mIndex;
        uint8 mSlot;
    };

    // 0x5C5410
    void AnswerJoinRequest(const char* clientNick, const char* hostNick);

    std::vector<Applicant> mApplicants;
    double mLastRequestTime = 0.0;
};

inline NetSession gNetSession;
