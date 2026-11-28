#include "net/InetDataRead.h"

#include "core/GameHeap.h"        // gPoolFreeLists
#include "core/Log.h"
#include "game/ai/AiWorldStart.h" // скаляры мира и гонки из блока "GLBL"
#include "game/ai/Player.h"
#include "game/ai/Present.h"
#include "game/ai/PresentSpawn.h"    // RegisterPresent
#include "game/config/GameCnfLoad.h" // gDealerStocks - витрины дилеров
#include "game/core/Ran3.h"          // gAiRan3 - таблица ГСЧ едет в сохранение целиком
#include "game/economy/AiCompany.h"
#include "game/economy/AiTown.h"
#include "game/economy/Ambush.h"
#include "game/economy/DeliveryOrder.h"
#include "game/economy/Obstacle.h"
#include "game/economy/Parking.h"
#include "game/economy/PeriodicJob.h" // GetAiGameTime
#include "game/economy/VehicleOrders.h"
#include "game/road/RoadGlobals.h"
#include "game/road/WayRegistry.h"
#include "game/world/WorldLoad.h" // gRacePlayerCallback
#include "io/CfbStorage.h"
#include "io/CfbStream.h"

#include <cstdio>
#include <stddef.h>

// 0x491040. Аргументы (data, outTag, outPayload, outSize), хотя в потоке size идёт
// раньше payload
int32 InetExtractTypeAndOffset(char** data, int32* outTag, char** outPayload, int32* outSize) {
    char* p = *data;

    *outTag = *reinterpret_cast<const int32*>(p);
    p += 4;
    *data = p;

    *outSize = *reinterpret_cast<const int32*>(p);
    p += 4;
    *data = p;

    *outPayload = *data;
    return 0;
}

// 0x491070
int32 InetSeekReceived(char** data, char* payload, int32 size) {
    *data = payload + ((size + 3) & ~3);
    return 0;
}

// 0x47A2A0. Длина читается одним dword'ом, байты кладутся по одному
void InetReadString(char** data, std::vector<char>* dest) {
    const uint32 len = InetReadCount(data, 1);

    dest->clear();
    dest->reserve(len);

    for (uint32 i = len; i != 0; --i) {
        char c = *(*data)++;
        dest->push_back(c);
    }
}

// Разбор записи презента из блоба состояния мира

// Теги под-блоков
static const int32 kTagPRNT = InetMakeTag('P', 'R', 'N', 'T');
static const int32 kTagORDR = InetMakeTag('O', 'R', 'D', 'R');
static const int32 kTagVHCL = InetMakeTag('V', 'H', 'C', 'L');

// 0x480A40
void InetRebaseSavedTime(double* stamp) {
    const int32* const bits = reinterpret_cast<const int32*>(stamp);
    if (bits[0] == -1 && bits[1] == 0x7FEFFFFF) {
        return; // часовой DBL_MAX - отметки нет
    }
    *stamp = (GetAiGameTime() - gSavedGameTimeBase) + *stamp;
}

// Под-блок "ORDR" - груз контейнера. Порядок потока не совпадает с порядком полей,
// и после восьмибайтовой стоимости пропускаются ещё 8 байт потока
static TownOrder* ReadContainerCargo(char** data) {
    TownOrder* const cargo = new TownOrder;
    cargo->mMerchId        = -1;
    cargo->mMerch2Id       = -1;
    cargo->mMerchSwapped   = -1;
    cargo->mDestTownId     = -1;
    cargo->mExpireTime     = 0.0;
    cargo->mBaseValue      = 0.0; // 0.0

    InetReadRaw(data, &cargo->mMerchId);
    InetReadRaw(data, &cargo->mMerch2Id);
    InetReadRaw(data, &cargo->mDestTownId);
    InetReadRaw(data, &cargo->mExpireTime);
    InetReadRaw(data, &cargo->mBaseValue);    // 8 байт побитово
    *data += 8;                               // ещё 8 байт потока пропускаются
    InetReadRaw(data, &cargo->mMerchSwapped); // последним в потоке
    return cargo;
}

// Под-блок "VHCL" - блок заказов презента; старый блок удаляется целиком
static void ReplacePresentOrders(Present* p, char** data) {
    delete p->mOrders;
    p->mOrders = new VehicleOrders(VehicleId());
    p->mOrders->ReadInetData(data);
}

// 0x481EC0
int32 InetProcessReceivedPRSS(char** data) {
    int32 tag  = 0;
    char* body = nullptr;
    int32 size = 0;
    InetExtractTypeAndOffset(data, &tag, &body, &size);

    if (tag != kTagPRNT) {
        return InetSeekReceived(data, body, size);
    }

    Present* const p = new Present();

    // Шапка записи; порядок потока, а не полей
    InetReadRaw(data, &p->mFlags);
    InetReadRaw(data, &p->mReservedA);
    InetReadRaw(data, &p->mReservedB);
    InetReadRaw(data, &p->mNodeId);
    InetReadRaw(data, &p->mVrId);
    // Три double подряд в dVector3 презента: то же тело чтения, что у AiAverager
    InetReadAiAverager(data, reinterpret_cast<AiAverager*>(&p->mPos));
    // Семь чтений позиции, 32 байта, порядок потока
    InetReadPositionId(data, &p->mPosId);
    InetReadRaw(data, &p->mSpawnTime);       // 8 байт побитово
    InetReadRaw(data, &p->mDroppedByPlayer); // один байт
    // Дальше хвост записи не выровнен
    InetReadRaw(data, &p->mTrashBoxId);

    InetRebaseSavedTime(&p->mSpawnTime);

    // Условие цикла - != 0: курсор, перепрыгнувший конец блока (испорченное
    // сохранение), не завершит цикл никогда - загрузка зависает
    while (body + size - *data != 0) {
        int32 subTag  = 0;
        char* subBody = nullptr;
        int32 subSize = 0;
        InetExtractTypeAndOffset(data, &subTag, &subBody, &subSize);

        if (subTag == kTagORDR) {
            p->mCargo = ReadContainerCargo(data);

        } else if (subTag == kTagVHCL) {
            ReplacePresentOrders(p, data);
        }

        InetSeekReceived(data, subBody, subSize);
    }

    // Дедлайн и время создания каждого заказа - те же абсолютные отметки сохранения
    if (p->mOrders != nullptr) {
        for (DeliveryOrder& order : p->mOrders->mOrders) {
            InetRebaseSavedTime(&order.mDeadline);
            InetRebaseSavedTime(&order.mCreateTime);
        }
    }

    // Регистрация в реестре и уведомление сессии, как при спавне презентов
    PresentId handle = RegisterPresent(p);
    PresentId copy   = handle;
    gRacePlayerCallback(copy.node(), kPresentEventSpawn);

    return InetSeekReceived(data, body, size);
}

// ai_svld.cpp - загрузка состояния мира из сохранения

// Теги блоба состояния мира: верхний ярус (диспетчер) и ярус записи - разные теги.
// "PLRS" содержит записи "PLYR", "TWNS" - записи "TOWN" с вложенными точками
// "TNDE", "RDDD" - "ROAD", "AMBS" - "AMBU", "OBSS" - "OBST"
static const int32 kInetTagTOTL = InetMakeTag('T', 'O', 'T', 'L');
static const int32 kInetTagGLBL = InetMakeTag('G', 'L', 'B', 'L');
static const int32 kInetTagPLRS = InetMakeTag('P', 'L', 'R', 'S');
static const int32 kInetTagTWNS = InetMakeTag('T', 'W', 'N', 'S');
static const int32 kInetTagPRSS = InetMakeTag('P', 'R', 'S', 'S');
static const int32 kInetTagRDDD = InetMakeTag('R', 'D', 'D', 'D');
static const int32 kInetTagAMBS = InetMakeTag('A', 'M', 'B', 'S');
static const int32 kInetTagOBSS = InetMakeTag('O', 'B', 'S', 'S');

static const int32 kInetTagPLYR = InetMakeTag('P', 'L', 'Y', 'R');
static const int32 kInetTagTOWN = InetMakeTag('T', 'O', 'W', 'N');
static const int32 kInetTagTNDE = InetMakeTag('T', 'N', 'D', 'E');
static const int32 kInetTagROAD = InetMakeTag('R', 'O', 'A', 'D');
static const int32 kInetTagAMBU = InetMakeTag('A', 'M', 'B', 'U');
static const int32 kInetTagOBST = InetMakeTag('O', 'B', 'S', 'T');

// 0x483C00 - линейный поиск города по имени; не нашлось - last
static AI_Town** FindTownByName(AI_Town** first, AI_Town** last, const char* name) {
    for (; first != last; ++first) {
        // Пустое либо нулевое имя города пропускается
        const char* s = (*first)->mName.data();
        if ((*first)->mName.empty() || !s) {
            continue;
        }
        if (strcmp(s, name) == 0) {
            break;
        }
    }
    return first;
}

// 0x483FB0
void AiSvldApplyModuleTrigger(int32 moduleId, const std::vector<char>& triggerKey, bool active) {
    if (moduleId == -1) {
        return;
    }
    const std::vector<char>& moduleName = GetWayModule(moduleId)->mName;
    UpdateSwitch(moduleName.empty() ? nullptr : moduleName.data(), triggerKey.data(), active ? 1 : 0);
}

// 0x68D6F0 - версия, прочитанная из сохранения
static int32 gSavedGameVersion = 0;

// Размеры, с которыми мир заводит gSpawnCursors и gCompanyLogoSlots
static const size_t kSpawnCursorCount     = 12;
static const size_t kCompanyLogoSlotCount = 8;

// 0x480EF0 - разбор блока "GLBL". Обе проверки версии фатальны (severity 100):
// перепутанный dword шапки виден как выход из игры со строкой "This game was saved
// by an older, incompatible version". Порядок потока и порядок глобалов совпадают
static void InetProcessReceivedGLBL(InetReadSubBlock* block, char** data) {
    // Шапка: версия формата и CRC дорожной сети
    InetReadRaw(data, &gSavedGameVersion);
    if (gSavedGameVersion != gInetSaveVersion) {
        PrintAimsLog(0, 100, kAiSvldFile, kAiSvldId, 92, "This game was saved by an older, incompatible version of the program", gPoolFreeListsText, gPoolFreeListsText);
    }

    // CRC только сравнивается, в глобал не кладётся
    uint32 savedWayCrc = 0;
    InetReadRaw(data, &savedWayCrc);
    if (savedWayCrc != gWayCrc) {
        PrintAimsLog(1, 100, kAiSvldFile, kAiSvldId, 104, "This game was saved by an older, incompatible version of the program", gPoolFreeListsText, gPoolFreeListsText);
    }

    // Восемь отметок и скаляров времени подряд, каждая 8 байт побитово
    InetReadRaw(data, &gSavedGameTimeBase); // база шкалы сохранения
    InetReadRaw(data, &gPrevTickTime);
    InetReadRaw(data, &gCurTickTime);
    InetReadRaw(data, &gLastOrderLoadTime);
    InetReadRaw(data, &gRaceCountdownStart);
    InetReadRaw(data, &gDouble68D1B0);
    InetReadRaw(data, &gSessionStartTime);
    InetReadRaw(data, &gRaceEndTime);

    // Состояние ГСЧ AI: 55 элементов таблицы. Индексы mInext/mInextp из сохранения
    // не восстанавливаются
    for (int32* p = gAiRan3.mTable; p != gAiRan3.mTable + 55; ++p) {
        InetReadRaw(data, p);
    }
    // 4 байта потока пропускаются: писатель кладёт туда ноль на месте mInext
    *data += 4;

    // Round-robin курсоры спавна
    const uint32 spawnCount = InetReadCount(data, 4);
    gSpawnCursors.clear();
    gSpawnCursors.reserve(spawnCount);
    for (uint32 i = spawnCount; i != 0; --i) {
        int32 cursor = 0;
        InetReadRaw(data, &cursor);
        gSpawnCursors.push_back(cursor);
    }
    // Курсор есть у каждого из 12 типов техники, сколько бы их ни было в сейве
    gSpawnCursors.resize(kSpawnCursorCount);

    InetReadRaw(data, &gNodeNameCounter);         // 4 байта
    InetReadRaw(data, &gMainPlayerSmoothedSpeed); // 8 байт побитово
    InetReadRaw(data, &gCompetitionArrivals);     // 4 байта
    // Один байт; дальше хвост блока не выровнен
    InetReadRaw(data, &gByte68D188);
    InetReadRaw(data, &gRaceState); // 4 байта

    // Флаги занятости слотов реестра личностей
    const uint32 slotCount = InetReadCount(data, 4);
    gCompanyLogoSlots.clear();
    gCompanyLogoSlots.reserve(slotCount);
    for (uint32 i = slotCount; i != 0; --i) {
        int32 flag = 0;
        InetReadRaw(data, &flag);
        gCompanyLogoSlots.push_back(flag);
    }
    // Слотов логотипов всегда 8, сколько бы их ни было в сейве
    gCompanyLogoSlots.resize(kCompanyLogoSlotCount);

    InetReadRaw(data, &gRaceCountdownSeconds); // 8 байт побитово
    InetReadRaw(data, &gMarketLeaderBar);      // 8 байт побитово

    // Шесть отметок переводятся в текущую шкалу; gSavedGameTimeBase и gDouble68D1B0
    // в этот список не входят
    InetRebaseSavedTime(&gPrevTickTime);
    InetRebaseSavedTime(&gCurTickTime);
    InetRebaseSavedTime(&gLastOrderLoadTime);
    InetRebaseSavedTime(&gRaceCountdownStart);
    InetRebaseSavedTime(&gSessionStartTime);
    InetRebaseSavedTime(&gRaceEndTime);

    // Три опциональных поля новых версий формата, каждое под своей проверкой конца
    // под-блока; писатель пишет все три
    if (block->hasMoreData()) {
        InetReadRaw(data, &gCompetitionQuota);
    }
    if (block->hasMoreData()) {
        InetReadRaw(data, &gDword68D180);
    }
    if (block->hasMoreData()) {
        InetReadRaw(data, &gObstaclesNextTime); // 8 байт побитово
        InetRebaseSavedTime(&gObstaclesNextTime);
    }
}

// 0x4812C0 - запись игрока ("PLYR"): заведение записи, пересчёт абсолютных
// отметок времени в текущую шкалу и вставка в пул. Имя новой записи -
// gPoolFreeListsText, а не пустая строка: он читается пустым, только пока
// первый байт массива голов пулового free-list равен нулю
static int32 InetProcessReceivedPLRS(char** data) {
    InetReadSubBlock block(data);
    if (block.tag() == kInetTagPLYR) {
        AI_Player* const player =
            InitNewPlayerByName(const_cast<char*>(gPoolFreeListsText));
        player->ProcessVehData(data);

        InetRebaseSavedTime(&player->mRaceStartTime);
        InetRebaseSavedTime(&player->mHoldUntilTime);

        for (AiRec08& stamp : player->mLicenceExpiries) {
            InetRebaseSavedTime(&stamp.mExpiryTime);
        }

        // Дедлайн и время создания каждого заказа обеих машин - те же абсолютные
        // отметки сохранения
        if (player->mTractorOrders != nullptr) {
            for (DeliveryOrder& order : player->mTractorOrders->mOrders) {
                InetRebaseSavedTime(&order.mDeadline);
                InetRebaseSavedTime(&order.mCreateTime);
            }
        }
        if (player->mTrailerOrders != nullptr) {
            for (DeliveryOrder& order : player->mTrailerOrders->mOrders) {
                InetRebaseSavedTime(&order.mDeadline);
                InetRebaseSavedTime(&order.mCreateTime);
            }
        }

        // Счётчики спавна; возвращённый хендл не нужен
        RegisterPlayer(player);
    }
    // Возврат - константный ноль
    return 0;
}

// 0x481720 - запись города ("TOWN"): имя города, затем цикл по его точкам ("TNDE"),
// каждая несёт индекс точки и один заказ доски. Город не нашёлся - предупреждение
// и запись пропускается; заказ с индексом точки вне города отбрасывается
static int32 InetProcessReceivedTWNS(char** data) {
    InetReadSubBlock block(data);
    if (block.tag() == kInetTagTOWN) {
        std::vector<char> name;
        InetReadString(data, &name);

        AI_Town** const townsEnd = gTowns.data() + gTowns.size();
        AI_Town** const town     = FindTownByName(gTowns.data(), townsEnd, name.data());
        if (town == townsEnd) {
            PrintAimsLog(0, 256, kAiSvldFile, kAiSvldId, 244, "Can not find town", name.data(), gPoolFreeListsText);
            return 0;
        }

        while (block.hasMoreData()) {
            InetReadSubBlock node(data);
            if (node.tag() != kInetTagTNDE) {
                continue;
            }

            int32 nodeIndex = 0;
            InetReadRaw(data, &nodeIndex);

            TownOrder* const order = new TownOrder;
            order->mMerchId        = -1;
            order->mMerch2Id       = -1;
            order->mMerchSwapped   = -1;
            order->mDestTownId     = -1;
            order->mExpireTime     = 0.0;
            order->mBaseValue      = 0.0;

            // Порядок потока не совпадает с порядком полей, и после восьмибайтовой
            // стоимости пропускаются ещё 8 байт потока - как у "ORDR"
            InetReadRaw(data, &order->mMerchId);
            InetReadRaw(data, &order->mMerch2Id);
            InetReadRaw(data, &order->mDestTownId);
            InetReadRaw(data, &order->mExpireTime);   // 8 байт побитово
            InetReadRaw(data, &order->mBaseValue);    // 8 байт побитово
            *data += 8;                               // ещё 8 байт потока пропускаются
            InetReadRaw(data, &order->mMerchSwapped); // последним в потоке

            if (order->mMerchId == -1) {
                PrintAimsLog(0, 200, kAiSvldFile, kAiSvldId, 256, "Internal error 05381", gPoolFreeListsText, gPoolFreeListsText);
                WriteDebugWarning("additional: ", order->mMerchSwapped);
                WriteDebugWarning("additional: ", order->mMerch2Id);
            }

            InetRebaseSavedTime(&order->mExpireTime);

            if (static_cast<uint32>(nodeIndex) >= (*town)->mNodes.size()) {
                delete order;
                continue;
            }

            // Первый свободный из двух слотов доски; оба заняты - заказ молча
            // затирает второй
            TownNode& slot = (*town)->mNodes[static_cast<size_t>(nodeIndex)];
            if (slot.mOrders[0] == nullptr) {
                slot.mOrders[0] = order;
            } else {
                slot.mOrders[1] = order;
            }
        }
    }
    return 0;
}

// 0x482460 - запись дороги ("ROAD"): имя дороги, затем её флаги. Дорога не
// нашлась - предупреждение, запись пропускается
static int32 InetProcessReceivedRDDD(char** data) {
    InetReadSubBlock block(data);
    if (block.tag() == kInetTagROAD) {
        std::vector<char> name;
        InetReadString(data, &name);

        dRoad** road       = gRoads.data();
        dRoad** const last = gRoads.data() + gRoads.size();
        for (; road != last; ++road) {
            const char* const s = (*road)->mName.empty() ? nullptr : (*road)->mName.data();
            if (s == nullptr) {
                continue;
            }
            if (strcmp(s, name.data()) == 0) {
                break;
            }
        }
        if (road == last) {
            PrintAimsLog(0, 256, kAiSvldFile, kAiSvldId, 418, "Can not find road", name.data(), gPoolFreeListsText);
            return 0;
        }

        int32 flags = 0;
        InetReadRaw(data, &flags);
        (*road)->mFlags = flags;
    }
    return 0;
}

// 0x482840 - запись засады ("AMBU"): имя-ключ, кубик кадра, флаг "взведена" и
// строка, которую пишет activateAmbush вместе с пойманным игроком. Засада не
// нашлась - предупреждение, запись пропускается
static int32 InetProcessReceivedAMBS(char** data) {
    InetReadSubBlock block(data);
    if (block.tag() == kInetTagAMBU) {
        std::vector<char> name;
        InetReadString(data, &name);

        AI_Ambush** ambush     = gAmbushes.data();
        AI_Ambush** const last = gAmbushes.data() + gAmbushes.size();
        for (; ambush != last; ++ambush) {
            if (CompareObjectName((*ambush)->mKeyText, name.data())) {
                break;
            }
        }
        if (ambush == last) {
            PrintAimsLog(0, 256, kAiSvldFile, kAiSvldId, 464, "Can not find ambush", name.data(), gPoolFreeListsText);
            return 0;
        }

        InetReadRaw(data, &(*ambush)->mMayTrigger); // один байт
        InetReadRaw(data, &(*ambush)->mActive);     // один байт
        InetReadString(data, &(*ambush)->mPlayerName);
    }
    return 0;
}

// 0x482B90 - запись завала ("OBST"): имя-ключ и флаг "выставлен", после чего завал
// переигрывается на модуле уровня. Завал не нашёлся - предупреждение, запись пропускается
static int32 InetProcessReceivedOBSS(char** data) {
    InetReadSubBlock block(data);
    if (block.tag() == kInetTagOBST) {
        std::vector<char> name;
        InetReadString(data, &name);

        Obstacle** obstacle   = gObstacles.data();
        Obstacle** const last = gObstacles.data() + gObstacles.size();
        for (; obstacle != last; ++obstacle) {
            const char* const s =
                (*obstacle)->mKeyText.empty() ? nullptr : (*obstacle)->mKeyText.data();
            if (s == nullptr) {
                continue;
            }
            if (strcmp(s, name.data()) == 0) {
                break;
            }
        }
        if (obstacle == last) {
            PrintAimsLog(0, 256, kAiSvldFile, kAiSvldId, 503, "Can not find obstacle", name.data(), gPoolFreeListsText);
            return 0;
        }

        InetReadRaw(data, &(*obstacle)->mActive); // один байт
        AiSvldApplyModuleTrigger((*obstacle)->mModuleId, (*obstacle)->mTriggerKey, (*obstacle)->mActive != 0);
    }
    return 0;
}

// 0x482E10
int32 InetProcessReceived(char* data) {
    InetReadSubBlock total(&data);
    if (total.tag() == kInetTagTOTL) {
        while (total.hasMoreData()) {
            InetReadSubBlock block(&data);
            const int32 tag = block.tag();
            if (tag == kInetTagGLBL) {
                InetProcessReceivedGLBL(&block, &data);
            } else if (tag == kInetTagPLRS) {
                while (block.hasMoreData()) {
                    InetProcessReceivedPLRS(&data);
                }
            } else if (tag == kInetTagTWNS) {
                while (block.hasMoreData()) {
                    InetProcessReceivedTWNS(&data);
                }
            } else if (tag == kInetTagPRSS) {
                while (block.hasMoreData()) {
                    InetProcessReceivedPRSS(&data);
                }
            } else if (tag == kInetTagRDDD) {
                while (block.hasMoreData()) {
                    InetProcessReceivedRDDD(&data);
                }
            } else if (tag == kInetTagAMBS) {
                while (block.hasMoreData()) {
                    InetProcessReceivedAMBS(&data);
                }
            } else if (tag == kInetTagOBSS) {
                while (block.hasMoreData()) {
                    InetProcessReceivedOBSS(&data);
                }
            }
        }
    }
    // Возврат - константный ноль
    return 0;
}

// Хвостовые фиксапы загрузки. Хендл игрока (PlayerId) - итератор пула, в файл его
// не записать, поэтому ридеры кладут в каждую ссылку на игрока пару {end(); имя},
// а фиксапы ищут по имени живую запись: работники и наниматель фирмы, точки
// маршрута заказов обеих машин игрока и каждого презента, пойманный засадой

// 0x460A30 - линейный поиск записи по имени в [first, last); пустое имя и нулевой
// data() пропускаются. Не нашлось - last
PlayerId AiFindPlayerByName(PlayerId first, PlayerId last, const char* name) {
    for (; first != last; ++first) {
        const char* const s = first->mName.data();
        if (first->mName.empty() || s == nullptr) {
            continue;
        }
        if (strcmp(s, name) == 0) {
            break;
        }
    }
    return first;
}

// 0x477950 - перепривязать ссылку на игрока по имени. Имя из одного байта (NUL)
// и пустое уходят в end() без поиска. Не нашлось - предупреждение и end(): ссылка
// молча теряется
static void AiPlayResolvePlayerRef(PlayerId* player, std::vector<char>* name) {
    if (name->size() <= 1) {
        *player = gPlayersPool.end();
        return;
    }

    const PlayerId found =
        AiFindPlayerByName(gPlayersPool.begin(), gPlayersPool.end(), name->data());
    if (found == gPlayersPool.end()) {
        PrintAimsLog(0, 256, kAiPlayFile, kAiPlayId, 1640, "Player not found: ", name->data(), gPoolFreeListsText);
        *player = gPlayersPool.end();
        return;
    }
    *player = found;
}

// Точки маршрута всех заказов одной машины
static void AiPlayFixupOrderWaypoints(VehicleOrders* orders) {
    if (orders == nullptr) {
        return;
    }
    for (DeliveryOrder& order : orders->mOrders) {
        for (Waypoint& waypoint : order.mWaypoints) {
            AiPlayResolvePlayerRef(&waypoint.mPlayer, &waypoint.mName);
        }
    }
}

// 0x477A00 - все ссылки на игроков внутри одной записи: работники фирмы,
// наниматель, точки маршрута заказов обеих машин. mCrewCursor ставится между
// циклом по работникам и перепривязкой нанимателя
static void AiPlayFixupPlayerRefs(AI_Player* ai) {
    for (CompanyMember& member : ai->mCrew) {
        AiPlayResolvePlayerRef(&member.mPlayer, &member.mSavedName);
    }

    ai->mCrewCursor = ai->mCrew.data();
    AiPlayResolvePlayerRef(&ai->mEmployer, &ai->mSavedEmployerName);

    AiPlayFixupOrderWaypoints(ai->mTractorOrders);
    AiPlayFixupOrderWaypoints(ai->mTrailerOrders);
}

// 0x477AD0 - обход пула игроков
static void AiSvldFixupPlayers() {
    for (PlayerId it = gPlayersPool.begin(); it != gPlayersPool.end(); ++it) {
        AiPlayFixupPlayerRefs(&*it);
    }
}

// 0x478C60 - обход реестра презентов: у каждого чинятся точки маршрута его заказов
static void AiSvldFixupList() {
    for (PresentList::iterator it = gPresents.begin(); it != gPresents.end(); ++it) {
        AiPlayFixupOrderWaypoints((*it)->mOrders);
    }
}

// 0x478CA0 - обход вектора засад: у каждой чинится пойманный игрок
static void AiSvldFixupAmbushes() {
    for (AI_Ambush* ambush : gAmbushes) {
        AiPlayResolvePlayerRef(&ambush->mPlayer, &ambush->mPlayerName);
    }
}

// 0x4830C0 - пост-загрузочный фиксап: (1) сбрасывает счётчики выставленных машин у
// трёх витрин дилеров; (2) обходит пул игроков - зачисляет участников соревнования
// и гонки, а записи родов 0x100 (машина на продажу) и 0x101 (машина в аренду)
// привязывает обратно к точкам парковок по mParkingId/mParkingPointId;
// (3) пересчитывает пять счётчиков презентов по роду и ставит биты занятости узлам
// дорожной сети. Порядок gParkings задаёт rsort до загрузки

static const char* const kInvalidIdText = "Invalid id";

// Проверка индекса парковки для родов 0x100 и 0x101; второй ассерт фатальный
static void AiSvldCheckParkingId(int32 parkingId, int32 lineNoParking, int32 lineBadIndex) {
    if (parkingId == -1) {
        PrintAimsLog(0, 256, kAiSvldFile, kAiSvldId, lineNoParking, "Internal error 9534", gPoolFreeListsText, gPoolFreeListsText);
    }
    if (parkingId < 0 || static_cast<uint32>(parkingId) >= gParkings.size()) {
        sprintf(gAimsIntIdScratch, "(%d)", parkingId);
        PrintAimsLog(33, 100, kAiSvldFile, kAiSvldId, lineBadIndex, kInvalidIdText, "ParkingId", gAimsIntIdScratch);
    }
}

// Проверка индекса точки парковки для родов 0x100 и 0x101: сравнение беззнаковое,
// отрицательный индекс тоже ловится. Лог только предупреждает, поэтому результат
// обязан проверяться
static bool AiSvldCheckParkingPoint(const ParkingData* parking, int32 pointId, int32 line) {
    const uint32 pointCount = static_cast<uint32>(parking->mPoints.size());
    if (pointCount <= static_cast<uint32>(pointId)) {
        PrintAimsLog(0, 256, kAiSvldFile, kAiSvldId, line, "Internal error 9535", gPoolFreeListsText, gPoolFreeListsText);
        return false;
    }
    return true;
}

static void AiSvldPostLoadFixup() {
    // Сбросить "сколько сейчас выставлено" у всех трёх витрин дилеров
    for (int32 i = 0; i < 3; ++i) {
        gDealerStocks[i].mOnSale = 0;
    }

    gRentedVehicleCount = 0;
    gDword68D1AC        = 0;

    for (PlayerId it = gPlayersPool.begin(); it != gPlayersPool.end(); ++it) {
        AI_Player& ai = *it;

        // Участник соревнования: флаг пережил сохранение, реестр - нет
        if (ai.mIsCompetitor != 0) {
            MarkPlayerAsCompetitor(it);
        }

        // Род 0x100: машина на продажу
        if (ai.mActivity == AI_Player::kActivityOnSale) {
            const int32 parkingId = ai.mParkingId;
            AiSvldCheckParkingId(parkingId, 653, 654);

            ParkingData* const parking = gParkings[static_cast<size_t>(parkingId)];
            ++parking->mOccupiedCount;

            // Точка парковки снова знает, кто на ней стоит; без точки запись
            // остаётся на витрине новых машин
            uint32 pointFlags = 0;
            if (AiSvldCheckParkingPoint(parking, ai.mParkingPointId, 656)) {
                ParkingPoint& point = parking->mPoints[static_cast<size_t>(ai.mParkingPointId)];
                point.mPlayer       = it;
                point.mFlags |= ParkingPoint::kFlagForSale;
                pointFlags = static_cast<uint32>(point.mFlags);
            }

            // Витрина выбирается по флагам ТОЧКИ
            if ((pointFlags & ParkingPoint::kFlagStolenLot) != 0) {
                ai.mOwnerRecord = &gDealerStocks[kDealerStockStolen];
            } else if ((pointFlags & ParkingPoint::kFlagUsedLot) != 0) {
                ai.mOwnerRecord = &gDealerStocks[kDealerStockUsed];
            } else {
                ai.mOwnerRecord = &gDealerStocks[kDealerStockNew];
            }
            ++ai.mOwnerRecord->mOnSale;
        }

        // Род 0x101: машина в аренду
        if (ai.mActivity == AI_Player::kActivityForHire) {
            ++gRentedVehicleCount;
            const int32 parkingId = ai.mParkingId;
            AiSvldCheckParkingId(parkingId, 676, 677);

            ParkingData* const parking = gParkings[static_cast<size_t>(parkingId)];
            ++parking->mOccupiedCount;

            if (AiSvldCheckParkingPoint(parking, ai.mParkingPointId, 679)) {
                ParkingPoint& point = parking->mPoints[static_cast<size_t>(ai.mParkingPointId)];
                point.mPlayer       = it;
                point.mFlags |= ParkingPoint::kFlagForHire;
            }
            // Витрины дилеров арендных машин не касаются - mOwnerRecord у них
            // остаётся тем, что пришёл из сейва.
        }

        // Род 5: участник гонки
        if (ai.mActivity == AI_Player::kActivityRacing) {
            MarkPlayerAsRacer(it);
        }

        // Непустая бригада = ещё одна фирма в мире.
        if (!ai.mCrew.empty()) {
            ++gDword68D1AC;
        }
    }

    // Пересчёт презентов: пять счётчиков по роду и биты занятости узлов
    gPresentCountFuel         = 0;
    gPresentCountSemitrailers = 0;
    gPresentCountContainers   = 0;
    gPresentCountMissions     = 0;
    gPresentCountParked       = 0;

    for (PresentId it = gPresents.begin(); it != gPresents.end(); ++it) {
        Present* const present = *it;

        if (present->mNodeId >= 0 && static_cast<size_t>(present->mNodeId) < gNodes.size()) {
            gNodes[static_cast<size_t>(present->mNodeId)]->mFlags |= dNode::kFlagOccupied;
        }

        // Род презента - Present::kKindMask; значения вне списка не считаются нигде
        switch (present->mFlags & Present::kKindMask) {
            case Present::kFuel:
                ++gPresentCountFuel;
                break;
            case Present::kSemitrailer:
                ++gPresentCountSemitrailers;
                break;
            case Present::kCargo:
                ++gPresentCountContainers;
                break;
            case Present::kSemitrailer | Present::kCargo:
                ++gPresentCountMissions;
                break;
            case Present::kParked:
                ++gPresentCountParked;
                break;
            default:
                break;
        }
    }
}

// 0x420250 - два сообщения VR-личности о появлении игрока
static void AiSvldBroadcastSpawn(PlayerId player) {
    VrPlayerMessage(player, kVrMsgSpawn, nullptr);
    VrPlayerMessage(player, kVrMsgJumpToCheckpoint, nullptr);
}

// 0x4836C0 - рассылка spawn-сообщений по всем игрокам пула. Запись с ненулевым
// байтом field_318 - фатальный ассерт
static void AiSvldSpawnPlayers() {
    for (PlayerId it = gPlayersPool.begin(); it != gPlayersPool.end(); ++it) {
        if (it->mIsVrRegistered != 0) {
            PrintAimsLog(0, 100, kAiSvldFile, kAiSvldId, 741, "Internal error 08457", gPoolFreeListsText, gPoolFreeListsText);
            continue;
        }
        AiSvldBroadcastSpawn(it);
    }
}

// Конец разбираемого потока сохранения; вне разбора - nullptr
static const char* gInetReadEnd = nullptr;

uint32 InetReadCount(char** data, uint32 elemBytes) {
    int32 count;
    InetReadRaw(data, &count);
    bool valid = count >= 0;
    if (valid && gInetReadEnd) {
        const ptrdiff_t left = gInetReadEnd - *data;
        valid                = left >= 0 && static_cast<uint32>(count) <= static_cast<uint32>(left) / elemBytes;
    }
    if (!valid) {
        PrintAimsLog(0, 100, kAiSvldFile, kAiSvldId, 0, "Game load error: bad element count", gPoolFreeListsText, gPoolFreeListsText);
    }
    return static_cast<uint32>(count);
}

// 0x483970
void LoadGameStateFromStorage(CfbStorage* storage) {
    char* buffer     = nullptr;
    uint32 readCount = 0;
    {
        std::unique_ptr<CfbStream> stream = storage->OpenStream("XAI");
        if (!stream) {
            PrintAimsLog(0, 1, kAiSvldFile, kAiSvldId, 794, "Can not open stream", gPoolFreeListsText, gPoolFreeListsText);
        }
        const uint32 size = stream->Size();
        buffer            = new char[size];
        readCount         = stream->Read(buffer, size);
    }

    gInetReadEnd = buffer + readCount;
    InetProcessReceived(buffer);
    gInetReadEnd = nullptr;
    delete[] buffer;

    AiSvldFixupPlayers();
    AiSvldFixupList();
    AiSvldFixupAmbushes();
    AiSvldPostLoadFixup();
    AiSvldSpawnPlayers();
}
