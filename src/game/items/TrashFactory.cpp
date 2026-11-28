#include "game/items/TrashFactory.h"

#include "core/GameApp.h"
#include "core/Log.h" // WriteLogError
#include "core/StringHelpers.h"
#include "game/blocks/BlockBase.h"
#include "game/blocks/BlockContainer.h"       // anmObj->mName в диагностиках
#include "game/items/MovingItem.h"            // общая база трёх классов: слоты 36/37
#include "game/items/TrashBox.h"              // ветка С боксом
#include "game/items/TrashBoxWear.h"          // ветка С боксом и износом
#include "game/items/TrashItemAnm.h"          // ветка без бокса
#include "game/vehicle/VehicleGlobals.h"      // gViewProvider, gCreatingVehicleVrId
#include "game/vehicle/copter/CopterSpawn.h"  // gTrashBoxPrevLoadCb - прежнее звено
#include "game/vehicle/tech/TechDataLoader.h" // gTechAddClassFirst, gTechDataAddCount
#include "game/vrstate/VrStateMod.h"
#include "game/vrstate/VrStateObj.h"          // запись реестра модулей
#include "net/InetMessage.h"
#include "net/NetSession.h"
#include "ui/Locale.h"
#include "ui/hud/HudDraw.h"
#include "ui/menu/MenuEndGame.h"
#include "ui/menu/ingame/InGameMenu.h"

#include <cstdio>

namespace {

#pragma pack(push, 1)
struct NetRaceScoreRecord {
    uint8 mPlayerIndex;
    int32 mScore;
};
#pragma pack(pop)

// 0x576600 - колбэк mSpawnCallback: очки за снесённый предмет в счёт локального
// игрока. До 1000 - сообщение со счётом, иначе экран итогов 3 и пакеты 0x3B9 (счёт)
// и 0x3B8 (3 байта той же записи с mPlayerIndex = 3).
void AddTrashHitScore(Vehicle* /*veh*/, double score) {
    const int32 idx = gNetSession.mLocalPlayerIndex;
    gNetRaceResults[idx] += score;
    NetRaceScoreRecord rec;
    // NaN уходит в ветку сообщения
    if (!(gNetRaceResults[idx] >= 1000.0)) {
        char text[64];
        FormatDataText(text, GetLocaleString(kStrYourSum), (int32)(int64)gNetRaceResults[idx]);
        ShowSomeMessageToPlayer(text);
        InetMessage msg;
        rec.mPlayerIndex = static_cast<uint8>(idx);
        rec.mScore       = (int32)(int64)gNetRaceResults[idx];
        msg.AddDataBlock(kNetMsgRaceScore, &rec, 5);
        SendMessageToAllPlayers(msg.GetData(), msg.GetDataLength());
        return;
    }

    gMenuEndGame->Open(MenuEndGame::kResultNetRestart);
    {
        InetMessage msg;
        rec.mPlayerIndex = static_cast<uint8>(idx);
        rec.mScore       = (int32)(int64)gNetRaceResults[idx];
        msg.AddDataBlock(kNetMsgRaceScore, &rec, 5);
        SendMessageToAllPlayers(msg.GetData(), msg.GetDataLength());
    }
    InetMessage msg;
    rec.mPlayerIndex = 3;
    msg.AddDataBlock(kNetMsgEndGame, &rec, 3);
    SendMessageToAllPlayers(msg.GetData(), msg.GetDataLength());
}

} // namespace

// 0x52EAE0. Сравнения знаковые: отрицательные и нулевые номера дают 0.
int32 GetNumberTechFromAO(int32 aoNumberTech) {
    if (aoNumberTech > 0) {
        if (aoNumberTech <= 30) {
            return gTechAddClassFirst[0] + aoNumberTech - 1;
        }
        if (aoNumberTech <= 40) {
            return gTechAddClassFirst[1] + aoNumberTech - 31;
        }
        if (aoNumberTech <= 50) {
            return gTechAddClassFirst[2] + aoNumberTech - 41;
        }
        if (aoNumberTech <= 60) {
            return gTechAddClassFirst[3] + aoNumberTech - 51;
        }
        if (aoNumberTech <= 80) {
            return gTechAddClassFirst[4] + aoNumberTech - 61;
        }
        if (aoNumberTech <= 90) {
            return gTechAddClassFirst[5] + aoNumberTech - 81;
        }
    }
    return 0;
}

// 0x52EA30
int32 GetAONumberFromTech(int32 techIndex) {
    if (techIndex >= gTechAddClassFirst[0] && techIndex < gTechAddClassFirst[1]) {
        return techIndex - gTechAddClassFirst[0] + 1;
    }
    if (techIndex >= gTechAddClassFirst[1] && techIndex < gTechAddClassFirst[2]) {
        return techIndex - gTechAddClassFirst[1] + 31;
    }
    if (techIndex >= gTechAddClassFirst[2] && techIndex < gTechAddClassFirst[3]) {
        return techIndex - gTechAddClassFirst[2] + 41;
    }
    if (techIndex >= gTechAddClassFirst[3] && techIndex < gTechAddClassFirst[4]) {
        return techIndex - gTechAddClassFirst[3] + 51;
    }
    if (techIndex >= gTechAddClassFirst[4] && techIndex < gTechAddClassFirst[5]) {
        return techIndex - gTechAddClassFirst[4] + 61;
    }
    if (techIndex >= gTechAddClassFirst[5] && techIndex < gTechAddClassFirst[6]) {
        return techIndex - gTechAddClassFirst[5] + 81;
    }
    return 0;
}

// 0x4E1FB0. Вторая диагностика печатается, когда класс не найден или new вернул nullptr.
void* CreateHostTrash(TheGame* game, BlockBase* poseRoot, BlockContainer* anmObj, const Matrix* pose, int32 aoNumberTech, int32 subNum, int32 atNode) {
    void* result           = nullptr;
    const int32 numberTech = GetNumberTechFromAO(aoNumberTech);

    if (numberTech < 0 || numberTech >= gTechDataAddCount) {
        char str[100];
        std::sprintf(str, "createHostTrash #1: AOnumberTech(=%d)->numberTech(=%d) of anmobj(%s) ", aoNumberTech, numberTech, anmObj->mName);
        WriteLogError(str);
    }

    if (numberTech >= gTechAddClassFirst[0] && numberTech < gTechAddClassFirst[3]) {
        // Придорожный объект С боксом (бочки, столбы, знаки).
        if (atNode == 1) {
            result = new TrashBox(game, anmObj, numberTech, subNum, 1);
        } else {
            result = new TrashBox(game, poseRoot, anmObj, pose, numberTech, subNum, 0);
        }
    } else if (numberTech == gTechAddClassFirst[3]) {
        // Придорожный предмет без бокса.
        if (atNode == 1) {
            result = new TrashItemAnm(game, anmObj, numberTech, subNum, 1, AddTrashHitScore);
        } else {
            result = new TrashItemAnm(game, poseRoot, anmObj, pose, numberTech, subNum, 0, AddTrashHitScore);
        }
    } else if (numberTech >= gTechAddClassFirst[4] && numberTech < gTechAddClassFirst[5]) {
        // Наследник TrashBox с износом, та же раскладка 0x2550.
        if (atNode == 1) {
            result = new TrashBoxWear(game, anmObj, numberTech, subNum, 1);
        } else {
            result = new TrashBoxWear(game, poseRoot, anmObj, pose, numberTech, subNum, 0);
        }
    }

    if (!result) {
        char dest[100];
        std::sprintf(dest, "createHostTrash #2: SubType(=%d) (subNum=%d) of anmobj(s=%s) ", numberTech, subNum, anmObj->mName);
        WriteLogError(dest);
    }
    return result;
}

// 0x4E2260. netId идёт предпоследним аргументом ctor'а (перед mode), у ветки без
// бокса - перед mode и колбэком.
void* CreateGuestTrash(TheGame* game, BlockBase* poseRoot, BlockContainer* anmObj, const Matrix* pose, int32 aoNumberTech, int32 subNum, int32 netId, int32 atNode) {
    void* result           = nullptr;
    const int32 numberTech = GetNumberTechFromAO(aoNumberTech);

    if (numberTech < 0 || numberTech >= gTechDataAddCount) {
        char str[100];
        std::sprintf(str, "createGuestTrash #1: AOnumberTech(=%d)->numberTech(=%d) of anmobj(%s) ", aoNumberTech, numberTech, anmObj->mName);
        WriteLogError(str);
    }

    if (atNode == 1) {
        if (numberTech >= gTechAddClassFirst[0] && numberTech < gTechAddClassFirst[3]) {
            result = new TrashBox(game, anmObj, numberTech, subNum, netId, 1);
        } else if (numberTech == gTechAddClassFirst[3]) {
            result = new TrashItemAnm(game, anmObj, numberTech, subNum, netId, 1, AddTrashHitScore);
        } else if (numberTech >= gTechAddClassFirst[4] && numberTech < gTechAddClassFirst[5]) {
            result = new TrashBoxWear(game, anmObj, numberTech, subNum, netId, 1);
        }
    } else if (atNode == 0) {
        if (numberTech >= gTechAddClassFirst[0] && numberTech < gTechAddClassFirst[3]) {
            result = new TrashBox(game, poseRoot, anmObj, pose, numberTech, subNum, netId, 0);
        } else if (numberTech == gTechAddClassFirst[3]) {
            result = new TrashItemAnm(game, poseRoot, anmObj, pose, numberTech, subNum, netId, 0, AddTrashHitScore);
        } else if (numberTech >= gTechAddClassFirst[4] && numberTech < gTechAddClassFirst[5]) {
            result = new TrashBoxWear(game, poseRoot, anmObj, pose, numberTech, subNum, netId, 0);
        }
    }

    if (!result) {
        char dest[100];
        std::sprintf(dest, "createGuestTrash #2: SubType(=%d) (subNum=%d) of anmobj(s=%s) ", numberTech, subNum, anmObj->mName);
        WriteLogError(dest);
    }
    return result;
}

// 0x52EB60. Гейт класса записи - знаковое mId / 100000 == 2, то есть mId в
// [200000, 299999]; вертолёты (класс 3) уже забрало прежнее звено. NaN в скоростях
// проходит проверку (объект создаётся). Результат фабрики не проверяется на nullptr.
int TrashBoxLoadTB(VrStateObj* rec, int flags) {
    // Цепочка колбэков реестра: прежнее звено получает запись первым, его результат
    // пробрасывается наружу.
    if (gTrashBoxPrevLoadCb) {
        const int taken = gTrashBoxPrevLoadCb(rec, flags);
        if (taken) {
            return taken;
        }
    }

    const int32 id = rec->mId;
    if (id / 100000 != 2) {
        return 0;
    }

    // Копия инициализацией: Matrix внутри записи не должна отработать своим ctor'ом.
    const TrashVrRecord vr = *static_cast<const TrashVrRecord*>(rec->mPayload);

    const int32 num     = id % 1000; // знаковый остаток
    const int32 techIdx = GetNumberTechFromAO(vr.mAoNumberTech);

    BlockBase* const room = BlockContainer::FindBlockByName(nullptr, vr.mRoomName);
    BlockBase* const node = BlockContainer::FindBlockByName(nullptr, vr.mNodeName);

    if (!room || !node || techIdx < 0 || techIdx >= gTechDataAddCount || vr.mVelocity.Length() > 1000.0f || vr.mAngularVelocity.Length() > 100.0f) {
        char roomMsg[100];
        char objMsg[100];
        char typeMsg[100];
        char velMsg[100];
        char message[500];

        std::sprintf(objMsg, "\nobj_name=\"%s\" obj=%0X", vr.mNodeName, static_cast<uint32>(reinterpret_cast<uintptr_t>(node)));
        std::sprintf(roomMsg, "\nroom_name=\"%s\" room=%0X", vr.mRoomName, static_cast<uint32>(reinterpret_cast<uintptr_t>(room)));
        // Печатается именно gTechDataAddCount + 1.
        std::sprintf(typeMsg, "\ntype=%d numberTech=%d num=%d max_trashbox=%d", 2, techIdx, num, gTechDataAddCount + 1);
        std::sprintf(velMsg, "\nV=[%f %f %f] (?>1000)  W=[%f %f %f] (?>100)", vr.mVelocity.x, vr.mVelocity.y, vr.mVelocity.z, vr.mAngularVelocity.x, vr.mAngularVelocity.y, vr.mAngularVelocity.z);
        std::sprintf(message, "_TrashBox_loadTB():%s%s%s%s", objMsg, roomMsg, typeMsg, velMsg);
        WriteLogError(message);
        const char* const reason = !room ? "room not found" : !node                                       ? "model block not found"
                                                          : (techIdx < 0 || techIdx >= gTechDataAddCount) ? "unknown tech"
                                                                                                          : "velocity out of range";
        DebugLogOnce("trash: object %d \"%.31s\" in \"%.31s\" (module %s) not created - %s", id, vr.mNodeName, vr.mRoomName, rec->mModule ? rec->mModule->mName : "-", reason);
        return 0;
    }

    // Бит 0 = "строить объект"; без него запись просто помечается обработанной.
    if (!(flags & 1)) {
        return 1;
    }

    gCreatingVehicleVrId = rec->mId;

    // atNode = 0 у обеих фабрик. poseRoot - блок по mRoomName, anmObj - по mNodeName.
    MovingItem* const obj = static_cast<MovingItem*>(
        vr.mGuest ? CreateGuestTrash(gViewProvider, room, static_cast<BlockContainer*>(node), &vr.mPose, vr.mAoNumberTech, num, vr.mNetId, 0)
                  : CreateHostTrash(gViewProvider, room, static_cast<BlockContainer*>(node), &vr.mPose, vr.mAoNumberTech, num, 0));

    // Читатель поля - слот 10 ItemNode.
    obj->mVrIndex = rec->mId;
    obj->SetV(&vr.mVelocity, nullptr);
    obj->SetIW(&vr.mAngularVelocity, nullptr);
    if (vr.mActivate) {
        obj->Activate(1);
    }
    rec->mSpawned = obj;
    return 1;
}

// 0x52EE10 - звено mUnloadCb для записей класса 2: найти в реестре порождённый
// объект (по mSpawned либо по id = subNum + 1000 * (AO-номер + 200)) и удалить его.
int TrashBoxUnloadTB(VrStateObj* rec, int flags) {
    if (gTrashBoxPrevUnloadCb) {
        const int taken = gTrashBoxPrevUnloadCb(rec, flags);
        if (taken) {
            return taken;
        }
    }

    if (rec->mId / 100000 != 2) {
        return 0;
    }

    for (ListItem* link = gMovingBoxRegistry; link;) {
        SelfListItem* const node = static_cast<SelfListItem*>(link);
        if (!node) {
            break;
        }
        MovingItem* const item = static_cast<MovingItem*>(node);
        if (item->mShapeKind == MovingItem::kShapeBox && static_cast<MovingBox*>(item)->mBoxKind == MovingBox::kBoxKindTrash) {
            TrashBox* const box = static_cast<TrashBox*>(item);
            if (rec->mSpawned == item || box->mSubNum + 1000 * (GetAONumberFromTech(box->mTechId) + 200) == rec->mId) {
                delete item;
                return 1;
            }
        }
        if (item->mShapeKind == MovingItem::kShapeBall) {
            TrashItem* const trash = static_cast<TrashItem*>(item);
            if (rec->mSpawned == item || trash->mSubNum + 1000 * (GetAONumberFromTech(trash->mTechId) + 200) == rec->mId) {
                delete item;
                return 1;
            }
        }
        link = node->mNext;
    }
    return 0;
}
