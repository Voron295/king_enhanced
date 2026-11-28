#pragma once
#include "core/common.h"
#include "game/scheme/SchemeValue.h"
#include "math/Vector3.h"
#include "math/dVector3.h"

#include <stddef.h>
#include <vector>

// Препятствие на дороге (обвал/размыв) - запись `obstacle` файлов ENV/mod_*.sch.
//
// Форма записи (оракул - расшифрованные mod_*.sch, tools/sch_tool):
//   ( obstacle  OBST_AB_1  REGULAR  "ab"  "FallAB1Key"  "debris_ab10"  "debris_ab11" )
//   ( obstacle  OBST_BB_1  REGULAR  "bb"  "K_CLOSE_BB0"  "debris_BB0"  "debris_BB1"
//       "<сообщение>"  "<сообщение-объезд>"  ( "pos_work_bb0"  "pos_work_bb1" ) )
// Позиционно: [1] ключ-символ, [2] пропускается целиком (в стоке всегда
// REGULAR), [3] модуль уровня, [4] имя ключа-триггера, [5]/[6] узлы завалов,
// [7]/[8] необязательные строки, [9] необязательный список узлов дорожных работ.

class Obstacle {
public:
    // mActive из всех полей пишет только конструктор, разбор его не трогает.
    Obstacle();

    // Текст ключа записи - копия имени символа [1] (сам handle лежит в mName).
    std::vector<char> mKeyText; // 0x00
    // Модуль уровня по строке [3]; init -1. Ненайденный - предупреждение
    // "Module not found: " (Ai_main.cpp:14688, severity 200).
    int32 mModuleId {-1};          // 0x0C
    std::vector<char> mTriggerKey; // 0x10 - строка [4] ("FallAB1Key")
    // Завал выставлен на дороге: 0/1, разбор не трогает. Пишет setObstacleActive
    // (он же показывает сообщение игроку и включает/убирает узлы дорожных
    // работ), читает findActiveObstacle (первый завал с ненулевым байтом).
    uint8 mActive {};  // 0x1C
    SchemeValue mName; // 0x24 - ключ записи (символ конфига)
    // Узлы двух завалов ([5] и [6]); init -1. Пустая строка оставляет -1.
    int32 mDebrisNodes[2] {-1, -1}; // 0x30
    // Дорога между парой узлов завалов; init -1, пишется только когда оба узла
    // найдены.
    int32 mRoadId {-1}; // 0x38
    // Позиция: узел, если найден ровно один; середина отрезка, если оба. При
    // непустом mWorkNodes в конце разбора её затирает позиция последнего узла работ.
    dVector3 mPos {};              // 0x40
    std::vector<char> mMessage;    // 0x58 - необязательная строка [7]
    std::vector<char> mMessageAlt; // 0x64 - необязательная строка [8]
    std::vector<int32> mWorkNodes; // 0x70 - необязательный список [9]

    // 0x404790
    ~Obstacle();
};

inline std::vector<Obstacle*> gObstacles; // 0x68CC38

// 0x411190 - разбор одной записи `obstacle`, handle потребляется. Возвращает
// новую запись; в реестр её кладёт вызыватель.
Obstacle* LoadObstacleFromScheme(SchemeValue entry);

// 0x42B600 - периодический job "ObstaclesTask" (период случайный, 600..899 с,
// перевыбирает его сам). Выставляет на дорогах новый завал вместо текущего.
void obstaclesTask();

// Снимок препятствия для карты (out getObstacleInfo); вызыватель зануляет поля.
struct ObstacleInfo {
    Vector3 mPos;         // 0x00
    uint8 mBlocksRoad {}; // 0x0C - != 0 - препятствие стоит на дороге
};

// 0x442320 - снимок препятствия id для карты: позиция и флаг "стоит на
// дороге" (выставлен, и у какого-то узла завала нет узла либо дорога без бита
// 0x20 в параметрах).
void GetObstacleInfo(int32 id, ObstacleInfo* out);

// 0x42B5C0 - снять все выставленные завалы (чит SLROADS)
void DeactivateAllObstacles();
