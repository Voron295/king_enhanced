#pragma once
#include "core/common.h"
#include "game/ai/PlayerId.h" // PlayerId - псевдоним хендла игрока
#include "game/road/Road.h"   // PositionId (по значению, два поля)
#include "game/scheme/SchemeValue.h"
#include "math/dVector3.h"

#include <stddef.h>
#include <vector>

// Засада полиции/мафии - запись `ambush` файлов ENV/mod_*.sch.
//
// Форма записи (оракул - расшифрованные mod_*.sch, tools/sch_tool; 87 живых
// записей):
//   ( ambush  AMBUSH_AD_1  POLICE ()() "polamb_ad_08"  NORTH
//       ( 2322  2323 )
//       ( AMBUSH_AD_2 ))
//   ( ambush  M_AMBUSH_BB00  MAFIA "bb" ""  "mafambbb00"  WEST
//       ( 1100 1101 1102 1103 1104 1105 1106 1107 1108 1109 )())
//   ( ambush  AMBUSH_AL_3  POLICE ()() "polamb_al_27"  WEST
//       ( 2078 2079 ) ( AMBUSH_AL_4 )  85 )
// Позиционно: [1] ключ-символ, [2] род MAFIA/POLICE, [3] необязательная
// строка-модуль, [4] необязательная строка-ключ триггера, [5] имя узла,
// [6] направление (те же NORTH/SOUTH/EAST/WEST, что у `nodeevent`),
// [7] список id объектов уровня, [8] список символов-соседей,
// [9] необязательное число -> mSpeedLimit.

class AI_Ambush {
public:
    // Род засады (значение поля mKind).
    enum Kind {
        kMafia  = 1,
        kPolice = 2,
    };

    // Значения mDirection
    enum Direction {
        kNorth = 1,
        kSouth = 2,
        kEast  = 3,
        kWest  = 4,
    };

    AI_Ambush();

    // Текст ключа-символа [1]. Ключ читается дважды из одного слота: сюда -
    // как текст имени, в mName - как handle. По этому тексту ищутся соседи.
    std::vector<char> mKeyText; // 0x00
    // Модуль уровня по необязательной строке [3]; init -1. В стоке задан только
    // у мафиозных засад ("ba"/"bb"/"bd"/"bf").
    int32 mModuleId {-1}; // 0x0C
    // Ключ-триггер в модуле по необязательной строке [4]; в стоке всегда пуст.
    // Тройку {mModuleId, mTriggerKey, mActive} activateAmbush отдаёт целиком -
    // та же тройка, что у записи `obstacle`.
    std::vector<char> mTriggerKey; // 0x10
    // Засада взведена: 0/1, разбор не трогает (пишет activateAmbush).
    uint8 mActive {}; // 0x1C
    // Род засады: 1 = MAFIA, 2 = POLICE (по нему расходятся и массовое включение
    // своего рода, и выбор жертвы).
    int32 mKind {};    // 0x24
    SchemeValue mName; // 0x28 - handle ключа-символа [1]
    // Узел засады по строке [5]; init -1. Не нашёлся - фатальное сообщение
    // (Ai_main.cpp:3347, severity 1).
    int32 mNodeId {-1}; // 0x34
    dVector3 mPos {};   // 0x38 - координаты узла
    // Направление Direction
    int32 mDirection {}; // 0x50
    dVector3 mDir {};    // 0x58 - орт направления
    // Список [7]: id объектов уровня (припаркованные машины засады), которые
    // включаются/гасятся вместе с засадой. activateAmbush гоняет каждый через
    // `id % 1000` и обратно прибавляет 2000 (полиция) или 1000 (мафия), т.е.
    // в конфиге они уже лежат в готовом виде (2xxx / 1xxx).
    std::vector<int32> mObjectIds; // 0x70
    // Захваченный засадой игрок; init - gPlayersPool.end() ("никого").
    PlayerId mPlayer; // 0x7C
    // Имя захваченного игрока из сохранения; после загрузки фиксап превращает
    // его обратно в mPlayer. Очищается вместе с mPlayer.
    std::vector<char> mPlayerName; // 0x80
    // Позиция засады на дорожной сети (GetPositionIdFromV от mPos).
    PositionId mPosition; // 0x90
    // Её же копия, развёрнутая по направлению: если касательная дороги смотрит
    // против mDir, у копии взводится kPositionReversed.
    PositionId mPositionRev; // 0xB0
    // Список [8]: имена соседних засад как есть. В указатели их переводит
    // отдельный проход ResolveTownAndAmbushLinks, складывая результат в
    // mNeighbors; не нашлось - "No such ambush " (Ai_main.cpp:12598, severity 100).
    std::vector<std::vector<char>> mNeighborNames; // 0xD0
    std::vector<AI_Ambush*> mNeighbors;            // 0xDC
    // Ограничение скорости, которое засада навязывает пойманному игроку.
    // Init 1e28 - тот же "нет предела", что querySpeedLimit возвращает при
    // промахе; конфиг ставит 65 или 85.
    double mSpeedLimit {1e28}; // 0xE8
    // Кубик текущего кадра: markAmbushes ставит 1 с вероятностью 30% (ran3),
    // updateAmbushes по нему решает, проверять ли срабатывание. Init 0.
    uint8 mMayTrigger {}; // 0xF0

    // 0x404AB0
    ~AI_Ambush();
};

inline std::vector<AI_Ambush*> gAmbushes; // 0x68A990

// 0x4124D0 - разбор одной записи `ambush`, handle потребляется. Возвращает новую
// запись; в реестр её кладёт вызыватель.
AI_Ambush* LoadAmbushFromScheme(SchemeValue entry);

// Рантайм засад - два периодических job'а AI-мира (регистрирует xAiStartWorld).

// 0x42C310 - период 300 с: каждой засаде выставляет "кубик периода"
// mMayTrigger (шанс 30%; у мафии - ещё и по состоянию главного игрока).
void markAmbushes();

// 0x42C5F0 - период 1 с: по mMayTrigger взводит засаду, к которой подъезжает
// игрок, и гасит её соседей; взведённую засаду гасит, когда игрок уехал.
void updateAmbushes();

// 0x42C9E0 - предел скорости полицейского, пойманного засадой: mSpeedLimit его
// засады, иначе 1e28.
double querySpeedLimit(PlayerId player);

// 0x42C7D0 - отпустить пойманного засадой преследователя player:
// его засады гасят захват и включают свои объекты уровня, а он сам и ещё двое
// ближайших копов/мафиози (по роду засады) идут за главным игроком. Вызыватель -
// PassCar::OnPhysics.
void releaseAmbushPlayer(PlayerId player);

// 0x42BD70 / 0x42BDB0 - погасить объекты уровня всех мафиозных /
// полицейских засад. Зовут откуп от мафии и сделка с полицией.
void hideMafiaAmbushes();
void hidePoliceAmbushes();
