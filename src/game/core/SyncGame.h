#pragma once
#include "game/core/GameBase.h"
#include "net/InetMessage.h"
#include "net/NetSyncRegistry.h"
#include "net/NetSyncSendList.h"

#include <unordered_map>

// SyncGame - уровень L2 цепочки TheGame: синхронизация состояния мира (сеть, реплей), vtable 0x651A20.
// mSyncEnabled - гейт насоса слота 54; mReplayFile - файл .tr и для записи, и для воспроизведения.
// Формат записи .tr - поток int32: кадр {-16, 8, номер, время мс, 8} (старый вариант
// {-16, 4, номер | (время/1000) << 20, 4}); сообщение {-1, len, len байт пакета InetMessage, len};
// конец записи {-256, 4, номер, 4}
class SyncGame : public GameBase {
public:
    // ---- поля L2 ----
    InetMessage* mOutgoingMessages[1000] {};
    int mOutgoingMessageCount {};
    char* mSyncTablePath {}; // ENV/table (net.cfg) при сетевой игре
    FILE* mReplayFile {};
    int mReplayPlaying {};
    int mReplayRecording {};
    int mReplayFrameNumber {};
    int mSyncEnabled {1};
    int mSendEnabled {1};
    int mReplayStepRequest {}; // покадровый шаг на паузе: +1/-1 (MenuRecordHud)
    double mReplaySpeed {1.0};
    double mReplayTimeMs {};
    // Гостевой реестр: записи, которые приходят по сети или из реплея
    NetSyncRegistry mNetSyncRegistry;
    // Хозяйский список: записи, которые игра рассылает сама
    NetSyncSendList mNetSyncSendList;
    // Пакет кадра: блоки событий кадра, рассылается и сбрасывается насосом слота 54
    InetMessage mFramePacket;

    // 0x5C3ED0. Члены разрушаются в обратном порядке объявления
    explicit SyncGame(Rect* rect);

    // 0x5C43D0
    ~SyncGame() override;

    // 0x5C48D0 (слот 31) - очистка реестров синхронизации и база L1. Зовётся и виртуально, и квалифицированно
    // из TheGame::PreLoadGame
    void PreLoadGame() override;

    // 0x5C4900 (слот 35) - конец сессии на уровне L2: слив очереди отложенной отправки mOutgoingMessages (с конца,
    // по одному), сброс времени реплея и гейтов отправки, затем прямой вызов базового тела L1
    void OnSessionEnd() override;

    // 0x5C40F0 (слот 47) - база L1 и, при сетевом конфиге (ENV/table), разбор таблицы синхронизации: строки
    // "<id> SPACE|SWITCH <имя> [SEND]" дают записи гостевого реестра (без SEND) либо хозяйского списка
    int LoadGameModuleFromFolder(char* subFolder, char* b3dName, char* resName) override;
    // 0x5C40C0 (слот 48) - слот 47 с полным путём к ".\\" и без ресурса
    int LoadGameModuleFromCurrentDir(char* b3dName) override;
    // 0x5C42D0 (слот 51) - снос списка модулей, забыть комнату, очистить реестры синхронизации
    int UnloadModules() override;

    // 0x5C4040 (слот 53) - заглушка уровня L2
    int ProcessNetMessage(int msgId, char* data, int size) override { return 0; }

    // 0x5C4ED0 (слот 54) - покадровый насос: рассылка хозяйского списка синхронизации и метка кадра в запись
    // реплея, слив очереди отложенной отправки, приём из сети (каждый блок - в слот 55, пакет - в запись реплея).
    // Зовут TheGame::UpdateForegroundStage (каждый кадр) и TheGame::PreLoadGame (старт воспроизведения)
    int PumpMessagesAndReplay() override;
    // Шаг воспроизведения записи с интерполяцией между её кадрами; идёт до задач кадра
    void AdvanceReplay();

    // 0x5C4470 (слот 55) - применить текущий блок сообщения к гостевому реестру: 7 - поза (при applyInterp -
    // смешивание с текущей матрицей цели с коэффициентом t), 0x2D - целое (на воспроизведении у записи-предмета -
    // выгрузка её vr-объекта), 0x2A - float как double, 0x78 - сырые данные, при отказе реестра - в слот 53.
    // Возврат не читают
    int ApplyNetMessageBlock(InetMessage* msg, int32 applyInterp, float t) override;

    // 0x5C4300 - teardown подсистемы записи и реплея. Зовут ~SyncGame, экран результата гонки и роутер команд
    // паузы (рестарт)
    void ResetRecordAndReplay();

    // 0x5C35E0 - разослать собранный пакет: в сетевой игре - в сеть и, независимо, в файл записи реплея
    int32 SendMsgToAllPlayers(InetMessage* msg);

    // 0x5C4070 - поставить собранный пакет в очередь отложенной отправки. При переполнении (счётчик >= 999)
    // пакет разрушается вместо постановки; последний из 1000 слотов не используется
    void AddInetMessage(InetMessage* msg);

    // В этом кадре состояние мира уходит в сеть. Запись заезда и игра без сети
    // рассылают каждый кадр, сетевая игра - с шагом NetSession::mSendIntervalMs
    bool IsNetSendDue() const { return mNetSendDue; }
    void UpdateNetSendDue();

private:
    // Поза чужого предмета между двумя сетевыми обновлениями: {x, y, z, rZ, rY, rX}
    struct NetPoseTrack {
        float mFrom[6] {};
        float mTo[6] {};
        // Последняя выставленная поза. Между обновлениями предмет может считать
        // своё движение сам, поэтому отсчёт идёт от неё, а не от позы предмета
        float mShown[6] {};
        bool mHasShown {};
        double mStartMs {};
        double mDurationMs {};
        double mArrivalMs {};
        bool mActive {};
    };

    bool mNetSendDue      = true;
    double mNetLastSendMs = 0.0;
    std::unordered_map<int32, NetPoseTrack> mNetPoseTracks;

    // Принять сетевую позу: предмет дойдёт до неё за время, прошедшее с прошлой
    bool QueueNetPose(int32 id, const float* pose);
    // Сдвинуть чужие предметы к их последним сетевым позам
    void AdvanceNetPoses();

    // 0x5C4970 - перейти к соседней метке кадра в файле реплея (forward != 0 - вперёд, иначе назад), по пути
    // применяя встреченные сообщения. Возврат - время кадра в мс либо -1 у границы записи (позиция файла тогда
    // возвращается); номер кадра - в mReplayFrameNumber
    int32 ReplayStepFrame(int32 forward);
    // 0x5C4C10 - найти пару соседних кадров вокруг времени targetMs: возврат - время кадра слева, *nextMs - справа
    int32 ReplaySeekTime(int32 targetMs, int32* nextMs);
    // 0x5C4CF0 - прочитать одну запись-сообщение из файла реплея и прогнать все её блоки через слот 55
    void ReplayApplyMessage(int32 applyInterp, float t);
    // 0x5C4DE0 - проиграть сообщения до следующей метки кадра и прочитать её; на конце записи позиция файла
    // возвращается
    void ReplayPlayFrame(int32 applyInterp, float t);
};
