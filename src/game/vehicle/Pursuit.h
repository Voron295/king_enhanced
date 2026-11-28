#pragma once
#include "core/common.h"
#include "game/ai/PlayerId.h"

class BlockBase;
class MovingBox;
class Vector3;

// Значения kind PursuitEvent
enum : int32 {
    // Сообщение и голос полиции "остановитесь"
    kPursuitPoliceStop = 0,
    // Сообщение и голос полиции "остановитесь, или стреляем"
    kPursuitPoliceWarnShoot = 1,
    // Арест: cleanBeforeLaw и ролик
    kPursuitArrest      = 2,
    kPursuitMafiaAttack = 3,
    // Сообщение мафии "нужно поговорить"
    kPursuitMafiaTalk = 4,
};

// 0x56ACB0 - событие погони kPursuit*.
void PursuitEvent(int32 kind);

// 0x5673D0 - выстрел лучом
// from -> to из комнаты room; ignore - собственный бокс стрелка. Попадание в
// машину толкает и крутит её, сыплет искры и может поджечь; попадание в
// остальное поднимает пыль "bulletDust".
void FireBullet(BlockBase* room, const Vector3* from, const Vector3* to, MovingBox* ignore, float power);

// 0x4313D0 - штраф за превышение: degree
// списывается с наличных с баннером 16, затем сброс задания и проверка
// банкротства. Возврат всегда 0 и никем не читается.
int32 FineForSpeeding(PlayerId player, double degree);
