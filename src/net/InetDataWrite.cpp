#include "net/InetDataWrite.h"

#include "core/GameHeap.h"              // gPoolFreeLists
#include "game/ai/AiWorldStart.h"       // отметки времени тика, состояние гонки
#include "game/ai/DsstData.h"           // DsstData::WriteInetData - под-блок "DSST"
#include "game/ai/Player.h"             // AI_Player / gPlayersPool / PrintAimsLog / gSpawnCursors
#include "game/ai/PlayerGuilt.h"        // PlayerGuilt::WriteInetData - под-блок "GILT"
#include "game/ai/PlayerId.h"           // PlayerId - хендл записи игрока
#include "game/ai/Present.h"            // Present / TownOrder / gPresents
#include "game/core/Ran3.h"             // gAiRan3 - состояние ГСЧ AI
#include "game/economy/AiCompany.h"     // gDouble68D1B0
#include "game/economy/AiTown.h"        // AI_Town / TownNode / TownOrder / gTowns
#include "game/economy/Ambush.h"        // AI_Ambush / gAmbushes
#include "game/economy/Obstacle.h"      // Obstacle / gObstacles
#include "game/economy/PeriodicJob.h"   // GetAiGameTime / gObstaclesNextTime
#include "game/economy/VehicleOrders.h" // VehicleOrders::WriteInetData
#include "game/road/Road.h"             // dRoad / gNodeNameCounter
#include "game/road/RoadGlobals.h"      // gRoads
#include "io/CfbStorage.h"
#include "io/CfbStream.h"
#include "net/InetDataRead.h"

// Источник байт заглушки размера под-блока и выравнивающего паддинга; писателей
// нет, в потоке всегда нули
static uint32 gSubBlockFillSource = 0;

// 0x491090. Тег без завершающего NUL, затем заглушка размера; *outOffset -
// смещение сразу после тега. Возврат всегда 0
int32 InetAddSubBlockTypeString(std::vector<char>* out, const char* tag, int32* outOffset) {
    out->insert(out->end(), tag, tag + 4);
    *outOffset = static_cast<int32>(out->size());

    const uint32 fill = gSubBlockFillSource;
    InetWriteRaw(*out, fill);
    return 0;
}

// 0x4910E0. size = (_Mylast - _Myfirst) - offset - 4 - длина полезной части
// под-блока - вписывается поверх заглушки; если size не кратен 4, в конец потока
// дописывается (4 - size % 4) байт. Возврат всегда 0
int32 InetWriteSubBlockSize(std::vector<char>* out, int32* offset) {
    const int32 off                              = *offset;
    const int32 size                             = static_cast<int32>(out->size()) - off - 4;
    *reinterpret_cast<int32*>(out->data() + off) = size;

    const int32 rem = size & 3;
    if (rem != 0) {
        const uint32 fill   = gSubBlockFillSource;
        const char* const p = reinterpret_cast<const char*>(&fill);
        out->insert(out->end(), p, p + (4 - rem));
    }
    return 0;
}

// ai_svld.cpp, запись сохранения - зеркало чтения: тег в тег, поле в поле,
// ширина в ширину

// Запись состояния игрока: каждое поле читает AI_Player::ProcessVehData (ветка
// "SBLK"); порядок потока много где не совпадает с порядком полей записи.
// Под-блоки "NBLK" и "PLYX" пишет сетевая пара WriteMpState, в сохранении их нет

// Мелкие под-писатели записи игрока

// 0x471A40 - маршрутный hop: в потоке 10 байт. Порядок не совпадает с порядком
// полей: сперва WORD флагов, потом id узла. Дорога пишется своим mId, а читатель
// по нему индексирует gRoads: mId совпадает с позицией в реестре
static void InetWriteHop(std::vector<char>& out, const Hop& hop) {
    InetWriteRaw(out, hop.mFlags);  // 2 байта
    InetWriteRaw(out, hop.mNodeId); // 4 байта

    if (hop.mRoad != nullptr) {
        InetWriteRaw(out, hop.mRoad->mId);
    } else {
        const int32 noRoad = -1;
        InetWriteRaw(out, noRoad);
    }
}

// 0x471D30 - отметка одним восьмибайтовым куском
static void InetWriteAiRec08(std::vector<char>& out, const AiRec08& rec) {
    InetWriteBytes(out, &rec.mExpiryTime, 8);
}

// 0x474790 - пять double фильтра, 40 байт
static void InetWriteAiFilter(std::vector<char>& out, const AiFilter& filter) {
    InetWriteRaw(out, filter.mGain);
    InetWriteRaw(out, filter.mFeedback1);
    InetWriteRaw(out, filter.mFeedback2);
    InetWriteRaw(out, filter.mStateA);
    InetWriteRaw(out, filter.mStateB);
}

// 0x4748D0 - три double усреднителя, 24 байта
static void InetWriteAiAverager(std::vector<char>& out, const AiAverager& avg) {
    InetWriteRaw(out, avg.mWeightNew);
    InetWriteRaw(out, avg.mWeightOld);
    InetWriteRaw(out, avg.mValue);
}

// 0x4749A0 - четыре dVector3 подряд, 96 байт
static void InetWriteVrMatrix(std::vector<char>& out, const dVector3* rows) {
    for (int32 row = 0; row < 4; ++row) {
        InetWriteRaw(out, rows[row].x);
        InetWriteRaw(out, rows[row].y);
        InetWriteRaw(out, rows[row].z);
    }
}

// 0x476BE0 - наёмный работник. Писатель берёт имя живого хендла mPlayer, а
// читатель кладёт строку в field_04 элемента; в хендл её превращает
// пост-загрузочный фиксап. Хендл end() даёт в потоке пустую строку
static void InetWriteCrewMember(std::vector<char>& out, const CompanyMember& member) {
    if (member.mPlayer == gPlayersPool.end()) {
        const int32 emptyLength = 0;
        InetWriteRaw(out, emptyLength);
        return;
    }
    InetWriteString(out, member.mPlayer->mName);
}

// 0x479D80 - строка в потоке; это InetWriteString

// 0x475E70
void AI_Player::WriteVehData(std::vector<char>& out) {
    // Имя записи - сырые байты вектора вместе с завершающим NUL
    InetWriteBytes(out, mName.data(), mName.size());

    InetSubBlock plyd(out, "PLYD");

    // "PVEH" / "SVEH": два блока техники, каждый под своей проверкой
    if (mTractorOrders != nullptr) {
        InetSubBlock pveh(out, "PVEH");
        mTractorOrders->WriteInetData(&out);
    }
    if (mTrailerOrders != nullptr) {
        InetSubBlock sveh(out, "SVEH");
        mTrailerOrders->WriteInetData(&out);
    }

    // "DSST": вектор целей маршрута
    {
        InetSubBlock dsst(out, "DSST");

        const int32 count = static_cast<int32>(mDests.size());
        InetWriteRaw(out, count);
        for (int32 i = 0; i < count; ++i) {
            mDests[static_cast<size_t>(i)].WriteInetData(&out);
        }
    }

    // "SBLK": собственно состояние записи
    {
        InetSubBlock sblk(out, "SBLK");

        InetWriteRaw(out, mRole);
        InetWriteRaw(out, mFlags);
        InetWriteRaw(out, mActivity);
        InetWriteRaw(out, mHoldUntilTime); // 8 байт побитово

        // Позиция - в порядке потока, тем же порядком, что во всём формате
        InetWritePositionId(out, mPosition); // 32 байта

        InetWriteRaw(out, mVrId);            // читатель зовёт SetVrId
        InetWriteRaw(out, mParkingId);
        InetWriteRaw(out, mParkingPointId);
        InetWriteRaw(out, mTargetTownId);
        InetWriteRaw(out, mTargetTownNodeIdx);
        InetWriteRaw(out, mMoney); // 8 байт побитово
        // Вложенный под-блок "GILT"
        mGuilt.WriteInetData(&out);

        InetWriteString(out, mDisplayName); // имя VR-личности

        // 24 байта без поля у оригинала: три double, оригинал пишет нули и пропускает их при чтении.
        // В первом - отметка ролика о лицензиях, остальные - нули. Без них съедет весь хвост под-блока
        const double licenceMovieMark = mLicenceMovieShown ? kLicenceMovieShownMark : kLicenceMovieNotShownMark;
        const double deadZero         = 0.0;
        InetWriteRaw(out, licenceMovieMark);
        InetWriteRaw(out, deadZero);
        InetWriteRaw(out, deadZero);

        InetWriteRaw(out, mPrevPosX);
        InetWriteRaw(out, mPrevPosY);
        InetWriteRaw(out, mPrevPosZ);
        InetWriteRaw(out, mPositionCoords.x); // кэш координат тягача
        InetWriteRaw(out, mPositionCoords.y);
        InetWriteRaw(out, mPositionCoords.z);
        InetWriteRaw(out, mSmoothedSpeed);     // 8 байт
        InetWriteRaw(out, mIsCompetitor);      // один байт
        InetWriteRaw(out, mAdvancement);       // 8 невыровненных
        InetWriteRaw(out, mIsMainPlayerAhead); // один байт
        // Дальше хвост под-блока не выровнен: два одиночных байта выше сдвинули поток
        InetWriteRaw(out, mOwnerStationId);
        InetWriteRaw(out, mGridIndex);

        { // маршрут: счётчик и count записей по 10 байт
            const int32 hopCount = static_cast<int32>(mHops.size());
            InetWriteRaw(out, hopCount);
            for (int32 i = 0; i < hopCount; ++i) {
                InetWriteHop(out, mHops[static_cast<size_t>(i)]);
            }
        }

        InetWriteRaw(out, mRaceSubstage);
        InetWriteRaw(out, mRaceStartTime);   // 8 байт
        InetWriteRaw(out, mRaceElapsedTime); // 8 байт

        {                                    // вектор (страйд 8)
            const int32 rec08Count = static_cast<int32>(mLicenceExpiries.size());
            InetWriteRaw(out, rec08Count);
            for (int32 i = 0; i < rec08Count; ++i) {
                InetWriteAiRec08(out, mLicenceExpiries[static_cast<size_t>(i)]);
            }
        }

        InetWriteRaw(out, mSlotIndex);

        { // вектор наёмных работников (страйд 0x10)
            const int32 crewCount = static_cast<int32>(mCrew.size());
            InetWriteRaw(out, crewCount);
            for (int32 i = 0; i < crewCount; ++i) {
                InetWriteCrewMember(out, mCrew[static_cast<size_t>(i)]);
            }
        }

        // Имя работодателя: пишется имя по живому хендлу, а читается в field_AC
        if (mEmployer == gPlayersPool.end()) {
            const int32 emptyLength = 0;
            InetWriteRaw(out, emptyLength);
        } else {
            InetWriteString(out, mEmployer->mName);
        }

        InetWriteRaw(out, mAdvanceBalance);           // 8 байт
        InetWriteAiFilter(out, mSmoothedSpeedFilter); // 40 байт

        // Четыре поля уходят в поток второй раз (эти два и пара mRaceStartTime/
        // mRaceElapsedTime ниже): читатель так же читает их дважды
        InetWriteRaw(out, mIsCompetitor);      // повторно
        InetWriteRaw(out, mIsMainPlayerAhead); // повторно
        InetWriteRaw(out, mAdvancementJumpToggle);
        InetWriteRaw(out, mCompetitionSize);   // 4 невыровненных
        InetWriteRaw(out, mCompetitionPlace);
        InetWriteRaw(out, mWinStreak);
        InetWriteRaw(out, mEmployeeProfit); // 8 байт
        InetWriteVrMatrix(out, &mVrRight);  // 96 байт

        {                                   // второй вектор Hop
            const int32 hopCount2 = static_cast<int32>(mNavRoute.size());
            InetWriteRaw(out, hopCount2);
            for (int32 i = 0; i < hopCount2; ++i) {
                InetWriteHop(out, mNavRoute[static_cast<size_t>(i)]);
            }
        }

        InetWriteRaw(out, mNavSign);
        InetWriteAiAverager(out, mEarningsAverager); // 24 байта
        InetWriteRaw(out, mPeriodEarnings);
        InetWriteRaw(out, mRatingShare);
        InetWriteRaw(out, mLeaderAnnounced); // один байт
        InetWriteRaw(out, mUnusedSavedByte); // один байт
        InetWriteRaw(out, mRaceStartTime);   // повторно
        InetWriteRaw(out, mRaceElapsedTime); // повторно

        // Вторая позиция - тот же порядок потока
        InetWritePositionId(out, mNavPosition); // 32 байта

        InetWriteRaw(out, mPayRate);            // 8 байт
        InetWriteRaw(out, mVrIdentitySlot);     // читатель зовёт RefVrSlot
    }

    // "RBOX": два блока по три double и хвостовой dword
    {
        InetSubBlock rbox(out, "RBOX");
        // Каждая тройка одним куском
        InetWriteBytes(out, &mRoadBoxMinX, 24);
        InetWriteBytes(out, &mRoadBoxMaxX, 24);
        InetWriteRaw(out, mRoadBoxRoadId);
    }
}

// 0x475820
void AI_Player::WriteMpFullState(std::vector<char>& out) {
    InetWriteBytes(out, mName.data(), mName.size());
    {
        InetSubBlock plyd(out, "PLYD");
        {
            InetSubBlock dsst(out, "DSST");
            const int32 count = static_cast<int32>(mDests.size());
            InetWriteRaw(out, count);
            for (int32 i = 0; i < count; ++i) {
                mDests[static_cast<size_t>(i)].WriteInetData(&out);
            }
        }
        {
            InetSubBlock nblk(out, "NBLK");
            InetWriteRaw(out, mRole);
            InetWriteRaw(out, mFlags);
            InetWriteRaw(out, mActivity);
            InetWritePositionId(out, mPosition);
            // Четыре double этого блока едут в поток как float
            InetWriteRaw(out, static_cast<float>(mSmoothedSpeed));
            InetWriteRaw(out, static_cast<float>(mAdvancement));
            InetWriteRaw(out, mIsMainPlayerAhead);
            InetWriteRaw(out, mOwnerStationId);
            InetWriteRaw(out, mGridIndex);

            const int32 hopCount = static_cast<int32>(mHops.size());
            InetWriteRaw(out, hopCount);
            for (int32 i = 0; i < hopCount; ++i) {
                InetWriteHop(out, mHops[static_cast<size_t>(i)]);
            }

            InetWriteRaw(out, mRaceSubstage);
            InetWriteRaw(out, static_cast<float>(mRaceStartTime));
            InetWriteRaw(out, static_cast<float>(mRaceElapsedTime));
        }
    }

    // Снимок того, что ушло полным блоком: по нему WriteMpState выбирает форму
    mNeedsFullMpState = 0;
    mLastSentFlags    = static_cast<int32>(mFlags);
    mLastSentActivity = mActivity;
}

// 0x475C20
void AI_Player::WriteMpState(std::vector<char>& out) {
    if (mNeedsFullMpState != 0 || mLastSentFlags != static_cast<int32>(mFlags) || mLastSentActivity != mActivity) {
        WriteMpFullState(out);
        return;
    }

    InetWriteBytes(out, mName.data(), mName.size());

    // Поля позиции идут младшими 16 битами, два хвостовых счётчика - младшим байтом
    InetSubBlock plyx(out, "PLYX");
    InetWriteRaw(out, mFlags);
    InetWriteRaw(out, static_cast<int16>(mPosition.mDirFlags));
    InetWriteRaw(out, static_cast<int16>(mPosition.mNodeId.mId));
    InetWriteRaw(out, static_cast<int16>(mPosition.mRoadId));
    InetWriteRaw(out, static_cast<float>(mPosition.mT));
    InetWriteRaw(out, static_cast<int16>(mPosition.mVectorId));
    InetWriteRaw(out, static_cast<int16>(mPosition.mSegmentId));
    InetWriteRaw(out, static_cast<int16>(mPosition.mHopIndex));
    InetWriteRaw(out, static_cast<float>(mSmoothedSpeed));
    InetWriteRaw(out, static_cast<float>(mAdvancement));
    InetWriteRaw(out, mIsMainPlayerAhead);
    InetWriteRaw(out, static_cast<uint8>(mGridIndex));
    InetWriteRaw(out, static_cast<uint8>(mRaceSubstage));
}

// 0x480A70 - скалярное состояние мира. Сначала текущее игровое время кладётся в
// gSavedGameTimeBase, затем глобал пишется в поток: в сохранении все времена
// абсолютные, а база - момент сохранения
static void InetAddGLBL(std::vector<char>& out) {
    InetSubBlock blk(out, "GLBL");

    gSavedGameTimeBase = GetAiGameTime();

    // Шапка: версия формата и CRC дорожной сети
    InetWriteRaw(out, gInetSaveVersion); // 4 байта
    InetWriteRaw(out, gWayCrc);          // 4 байта

    // Восемь отметок и скаляров времени подряд, каждая 8 байт побитово
    InetWriteRaw(out, gSavedGameTimeBase); // база шкалы сохранения
    InetWriteRaw(out, gPrevTickTime);
    InetWriteRaw(out, gCurTickTime);
    InetWriteRaw(out, gLastOrderLoadTime);
    InetWriteRaw(out, gRaceCountdownStart);
    InetWriteRaw(out, gDouble68D1B0);
    InetWriteRaw(out, gSessionStartTime);
    InetWriteRaw(out, gRaceEndTime);

    // Состояние ГСЧ AI: 55 элементов таблицы
    for (const int32* p = gAiRan3.mTable; p != gAiRan3.mTable + 55; ++p) {
        InetWriteRaw(out, *p);
    }
    // Слот под mInext: пишется ноль, читатель эти 4 байта пропускает
    const int32 ran3IndexPlaceholder = 0;
    InetWriteRaw(out, ran3IndexPlaceholder);

    // Round-robin курсоры спавна
    const int32 spawnCount = static_cast<int32>(gSpawnCursors.size());
    InetWriteRaw(out, spawnCount);
    for (int32 i = 0; i < spawnCount; ++i) {
        InetWriteRaw(out, gSpawnCursors[static_cast<size_t>(i)]);
    }

    InetWriteRaw(out, gNodeNameCounter);         // 4 байта
    InetWriteRaw(out, gMainPlayerSmoothedSpeed); // 8 байт побитово
    InetWriteRaw(out, gCompetitionArrivals);     // 4 байта
    // Один байт; дальше хвост блока не выровнен
    InetWriteRaw(out, gByte68D188);
    InetWriteRaw(out, gRaceState); // 4 байта

    // Флаги занятости слотов реестра личностей
    const int32 slotCount = static_cast<int32>(gCompanyLogoSlots.size());
    InetWriteRaw(out, slotCount);
    for (int32 i = 0; i < slotCount; ++i) {
        InetWriteRaw(out, gCompanyLogoSlots[static_cast<size_t>(i)]);
    }

    InetWriteRaw(out, gRaceCountdownSeconds); // 8 байт побитово
    InetWriteRaw(out, gMarketLeaderBar);      // 8 байт побитово

    // Три поля, которые читатель берёт под проверкой конца под-блока (совместимость
    // со старыми сохранениями)
    InetWriteRaw(out, gCompetitionQuota);  // 4 байта
    InetWriteRaw(out, gDword68D180);       // 4 байта
    InetWriteRaw(out, gObstaclesNextTime); // 8 байт побитово
}

// 0x481250 - запись игрока ("PLYR")
static void InetAddPlayerRecord(std::vector<char>& out, AI_Player* player) {
    InetSubBlock blk(out, "PLYR");
    player->WriteVehData(out);
}

// 0x481430 - все записи пула игроков
static void InetAddPLRS(std::vector<char>& out) {
    InetSubBlock blk(out, "PLRS");
    for (PlayerId it = gPlayersPool.begin(); it != gPlayersPool.end(); ++it) {
        InetAddPlayerRecord(out, &*it);
    }
}

// Восемь байт, которые читатель заказа пропускает
static const char kSkippedBytes[8] = {};

// 0x4814D0 - запись города ("TOWN"): имя города, затем по одному под-блоку "TNDE"
// на каждый занятый слот доски каждой точки. Порядок потока не совпадает с порядком
// полей заказа, а между стоимостью и третьим id груза стоят восемь мёртвых байт.
// Индекс точки - её позиция в mNodes
static void InetAddTownRecord(std::vector<char>& out, AI_Town* town) {
    InetSubBlock blk(out, "TOWN");
    InetWriteString(out, town->mName);

    int32 nodeIndex = 0;
    for (TownNode& node : town->mNodes) {
        // Два слота доски, в порядке [0], [1]
        for (int32 slot = 0; slot < 2; ++slot) {
            TownOrder* const order = node.mOrders[slot];
            if (order == nullptr) {
                continue;
            }

            InetSubBlock rec(out, "TNDE");
            InetWriteRaw(out, nodeIndex); // позиция точки в mNodes
            InetWriteRaw(out, order->mMerchId);
            InetWriteRaw(out, order->mMerch2Id);
            InetWriteRaw(out, order->mDestTownId);
            InetWriteRaw(out, order->mExpireTime);   // 8 байт побитово
            InetWriteRaw(out, order->mBaseValue);    // 8 байт побитово
            InetWriteBytes(out, kSkippedBytes, sizeof(kSkippedBytes));
            InetWriteRaw(out, order->mMerchSwapped); // последним
        }
        ++nodeIndex;
    }
}

// 0x481A30
static void InetAddTWNS(std::vector<char>& out) {
    InetSubBlock blk(out, "TWNS");
    for (AI_Town* town : gTowns) {
        InetAddTownRecord(out, town);
    }
}

// 0x481AC0 - три double подряд (координаты презента)
static void InetAddThreeDoubles(std::vector<char>& out, const double* p) {
    InetWriteRaw(out, p[0]);
    InetWriteRaw(out, p[1]);
    InetWriteRaw(out, p[2]);
}

// 0x481B30 - запись презента ("PRNT") с необязательными под-блоками "ORDR" (груз
// контейнера) и "VHCL" (блок заказов полуприцепа). Порядок потока не совпадает с
// порядком полей; после mDroppedByPlayer хвост не выровнен
static void InetAddPresentRecord(std::vector<char>& out, Present* present) {
    InetSubBlock blk(out, "PRNT");

    InetWriteRaw(out, present->mFlags);
    InetWriteRaw(out, present->mReservedA);
    InetWriteRaw(out, present->mReservedB);
    InetWriteRaw(out, present->mNodeId);
    InetWriteRaw(out, present->mVrId);
    InetAddThreeDoubles(out, &present->mPos.x);   // 24 байта
    InetWritePositionId(out, present->mPosId);    // 32 байта
    InetWriteRaw(out, present->mSpawnTime);       // 8 байт побитово
    InetWriteRaw(out, present->mDroppedByPlayer); // один байт
    InetWriteRaw(out, present->mTrashBoxId);

    if (present->mCargo != nullptr) {
        InetSubBlock ordr(out, "ORDR");
        TownOrder* const cargo = present->mCargo;

        InetWriteRaw(out, cargo->mMerchId);
        InetWriteRaw(out, cargo->mMerch2Id);
        InetWriteRaw(out, cargo->mDestTownId);
        // mExpireTime - один восьмибайтовый кусок
        InetWriteBytes(out, &cargo->mExpireTime, 8);
        InetWriteRaw(out, cargo->mBaseValue);    // 8 байт побитово
        InetWriteBytes(out, kSkippedBytes, sizeof(kSkippedBytes));
        InetWriteRaw(out, cargo->mMerchSwapped); // последним
    }

    if (present->mOrders != nullptr) {
        InetSubBlock vhcl(out, "VHCL");
        present->mOrders->WriteInetData(&out);
    }
}

// 0x4822F0
static void InetAddPRSS(std::vector<char>& out) {
    InetSubBlock blk(out, "PRSS");
    for (PresentId it = gPresents.begin(); it != gPresents.end(); ++it) {
        InetAddPresentRecord(out, *it);
    }
}

// 0x482380 - запись дороги ("ROAD"): имя дороги и её флаги
static void InetAddRoadRecord(std::vector<char>& out, dRoad* road) {
    InetSubBlock blk(out, "ROAD");
    InetWriteString(out, road->mName);
    InetWriteRaw(out, road->mFlags); // 4 байта
}

// 0x482630
static void InetAddRDDD(std::vector<char>& out) {
    InetSubBlock blk(out, "RDDD");
    for (dRoad* road : gRoads) {
        InetAddRoadRecord(out, road);
    }
}

// 0x4826C0 - запись засады ("AMBU"): имя-ключ, кубик кадра, флаг "взведена" и имя
// пойманного игрока. Писатель берёт имя живого хендла mPlayer, читатель кладёт
// строку в mPlayerName; хендл end() даёт пустую строку
static void InetAddAmbushRecord(std::vector<char>& out, AI_Ambush* ambush) {
    InetSubBlock blk(out, "AMBU");
    InetWriteString(out, ambush->mKeyText);
    InetWriteRaw(out, ambush->mMayTrigger); // один байт
    InetWriteRaw(out, ambush->mActive);     // один байт

    if (ambush->mPlayer == gPlayersPool.end()) {
        const int32 emptyLength = 0;
        InetWriteRaw(out, emptyLength);
    } else {
        InetWriteString(out, ambush->mPlayer->mName);
    }
}

// 0x482A20
static void InetAddAMBS(std::vector<char>& out) {
    InetSubBlock blk(out, "AMBS");
    for (AI_Ambush* ambush : gAmbushes) {
        InetAddAmbushRecord(out, ambush);
    }
}

// 0x482AB0 - запись завала ("OBST"): имя-ключ и флаг "выставлен"
static void InetAddObstacleRecord(std::vector<char>& out, Obstacle* obstacle) {
    InetSubBlock blk(out, "OBST");
    InetWriteString(out, obstacle->mKeyText);
    InetWriteRaw(out, obstacle->mActive); // один байт
}

// 0x482D80
static void InetAddOBSS(std::vector<char>& out) {
    InetSubBlock blk(out, "OBSS");
    for (Obstacle* obstacle : gObstacles) {
        InetAddObstacleRecord(out, obstacle);
    }
}

// 0x483740
void SaveGameStateToStorage(CfbStorage* storage) {
    std::unique_ptr<CfbStream> stream = storage->CreateStream("XAI");
    if (!stream) {
        PrintAimsLog(0, 1, kAiSvldFile, kAiSvldId, 756, "Can not create stream", gPoolFreeListsText, gPoolFreeListsText);
    }

    {
        std::vector<char> buffer;
        buffer.reserve(0x40000);

        {
            InetSubBlock total(buffer, "TOTL");
            InetAddGLBL(buffer);
            InetAddPLRS(buffer);
            InetAddTWNS(buffer);
            InetAddPRSS(buffer);
            InetAddRDDD(buffer);
            InetAddAMBS(buffer);
            InetAddOBSS(buffer);
        }

        const uint32 size = static_cast<uint32>(buffer.size());
        if (stream->Write(buffer.data(), size) != size) {
            PrintAimsLog(0, 256, kAiSvldFile, kAiSvldId, 775, "Saving failed", gPoolFreeListsText, gPoolFreeListsText);
        }
    }
}
