#include "PlayerProfile.h"

#include "MenuDriver.h"
#include "core/Log.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRoom.h"
#include "game/core/TheGame.h"
#include "game/items/MovingBox.h"
#include "game/items/TrashFactory.h" // TrashVrRecord
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h" // gTechData
#include "game/vehicle/tech/TechData.h"
#include "game/vehicle/wear/VehicleStateRecord.h"
#include "game/vehicle/wear/VehicleWearSnapshot.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/vrstate/VrStateMod.h"
#include "game/vrstate/VrStateObj.h"
#include "game/world/GameModule.h"
#include "graphics/Texture.h"
#include "ui/sprite/SpriteList.h"

#include <cstdio>
#include <cstring>

// Общий префикс путей игры, его же используют загрузчики модулей
static const char* const gSubFolder = ".\\"; // 0x671204

// 0x51BF10
std::unique_ptr<CfbStorage> OpenFileForPlayer(const char* name, int open) {
    char fileName[40];
    strcpy(fileName, gSubFolder);
    strcat(fileName, name);
    strcat(fileName, ".pl1");

    if (open != kProfileCreate) {
        return CompoundFile::Open(fileName, open != kProfileRead);
    }
    std::unique_ptr<CfbStorage> storage = CompoundFile::Create(fileName);
    if (!storage) {
        LogError("can not create Storage", nullptr);
    }
    return storage;
}

// 0x51BCC0
std::unique_ptr<CfbStream> OpenPlayerProfileSettings(int open) {
    std::unique_ptr<CfbStorage> file = OpenFileForPlayer(gMenuDriver->GetLastDriverName(), open);
    if (!file) {
        return nullptr;
    }
    return file->OpenStream("settings");
}

// 0x5131D0
std::unique_ptr<CfbStream> OpenDeviceBindingsStream(CfbStorage* file, const char* deviceName, int mode) {
    int32 index = 0;
    char streamName[32];
    char storedName[256];

    sprintf(streamName, "$dev_%03d", index);
    std::unique_ptr<CfbStream> stream = file->OpenStream(streamName);
    while (stream) {
        // Поток может оказаться короче имени - буфер всегда завершён нулём
        char readName[sizeof(storedName) + 1] = {};
        stream->Read(readName, sizeof(storedName));
        if (strcmp(readName, deviceName) == 0) {
            break;
        }
        sprintf(streamName, "$dev_%03d", ++index);
        stream = file->OpenStream(streamName);
    }

    if (mode == kBindingsWrite) {
        // найденный поток перезаписывается с начала, иначе создаётся следующий по номеру
        if (stream) {
            stream->Seek(0);
        } else {
            stream = file->CreateStream(streamName);
        }
        if (!stream) {
            LogError("can't create IStream", deviceName);
        }
        memset(storedName, 0, sizeof(storedName));
        strcpy(storedName, deviceName);
        stream->Write(storedName, sizeof(storedName));
        return stream;
    }

    if (mode == kBindingsRewrite && stream) {
        stream->Seek(0);
        memset(storedName, 0, sizeof(storedName));
        strcpy(storedName, deviceName);
        stream->Write(storedName, sizeof(storedName));
    }
    return stream;
}

// 0x51D070
void LoadSaveGamesToSpriteList(const char* driverName, SpriteList* list) {
    std::unique_ptr<CfbStorage> file = OpenFileForPlayer(driverName, kProfileRead);
    if (!file) {
        LogError(gMenuDriver->GetLastDriverName(), ".pl1 file not found");
    }

    std::unique_ptr<CfbStorage> games = file->OpenStorage("listofgames");
    if (!games) {
        return;
    }
    for (const CfbElementInfo& element : games->Enumerate()) {
        if (!element.mName.empty()) {
            list->AddRow(element.mName.c_str());
        }
    }
}

// 0x4D9140. Машины классов 100/101 по списку машины игрока: поза центра масс
// (tech-матрица * обратная матрица кузова * поза), комната по отрезку от
// позы до центра масс и снимок износа уходят в запись реестра; у машины
// игрока запись сперва перепривязывается к модулю этой комнаты. Затем боксы
// реестра движущихся предметов (kShapeBox, kBoxKindTrash) - комната и поза.
// Нулевая запись реестра у машины не проверяется.
void SyncVehiclesToStateObjects() {
    ModuleRegistry& registry = gTheGame->mModuleRegistry;
    for (Vehicle* veh = VehicleFromLink(*VehicleToLink(gViewerInstance->mAttachedVehicle)->mHeadPtr); veh;) {
        VrStateObj* const record = registry.GetById(veh->GetTask()->mVrIndex);
        const int32 vrClass      = veh->GetTask()->mVrIndex / 1000;
        if (vrClass == 100 || vrClass == 101) {
            const Matrix bodyInv       = veh->mBodyMatrixInv;
            const Matrix centre        = gTechData[veh->mTechId].mMatrix * bodyInv * veh->GetTaskPosMatrix();
            const Matrix pose          = veh->GetTaskPosMatrix();
            BlockRoom* const room      = ResolveRoomForBoxSegment(static_cast<BlockContainer*>(veh->GetTaskBlock()), &pose.pos, &centre.pos);
            const char* const roomName = room->mName;
            VehicleWearSnapshot wear;
            veh->MakeWearSnapshot(&wear);
            const bool withRoom = veh == gViewerInstance->mAttachedVehicle || veh->GetTask()->mVrIndex / 1000 == 101;
            if (veh == gViewerInstance->mAttachedVehicle) {
                char* const moduleName = room->mModule->mModuleName;
                if (strcmp(moduleName, record->mModule->mName) != 0) {
                    registry.BindAndSyncObj(moduleName, record, 0);
                }
            }
            VehicleStateRecord* const data = static_cast<VehicleStateRecord*>(record->mPayload);
            if (withRoom && roomName) {
                strncpy(data->mRoomName, roomName, sizeof(data->mRoomName));
            }
            data->mPose = centre;
            data->mWear = wear;
        }
        ListItem* const next = VehicleToLink(veh)->mNext;
        if (!next) {
            break;
        }
        veh = VehicleFromLink(next);
    }

    for (ListItem* link = gMovingBoxRegistry; link;) {
        SelfListItem* const node = static_cast<SelfListItem*>(link);
        if (!node) {
            break;
        }
        MovingItem* const item = static_cast<MovingItem*>(node);
        if (item->mShapeKind == MovingItem::kShapeBox && static_cast<MovingBox*>(item)->mBoxKind == MovingBox::kBoxKindTrash) {
            VrStateObj* const record = registry.GetById(item->mVrIndex);
            if (record) {
                const char* const blockName = item->GetBlock()->mName;
                const Matrix pose           = item->GetPosMatrix();
                if (TrashVrRecord* const data = static_cast<TrashVrRecord*>(record->mPayload)) {
                    strcpy(data->mRoomName, blockName);
                    data->mPose = pose;
                }
            }
        }
        link = node->mNext;
    }
}

// 0x51D970. Удалить сохранёнку: открыть профиль последнего водителя на
// чтение-запись, войти в подхранилище "listofgames" и снести из него элемент
// с именем saveName. Синк машин в начале для удаления лишний, но выполняется.
// Оба отказа завершают игру (LogError).
void DeleteSaveGame(const char* saveName) {
    SyncVehiclesToStateObjects();

    std::unique_ptr<CfbStorage> file = OpenFileForPlayer(gMenuDriver->GetLastDriverName(), kProfileReadWrite);
    if (!file) {
        LogError("Unable open file for player.", nullptr);
    }

    std::unique_ptr<CfbStorage> listOfGames = file->OpenStorage("listofgames");
    if (!listOfGames) {
        LogError("old version of format", nullptr);
    }

    listOfGames->DestroyElement(saveName);
}

// 0x50C380. Заголовок обнуляется целиком до чтения.
Texture* ReadSaveThumbnail(CfbStream* stream, uint8* header) {
    memset(header, 0, 100);
    stream->Read(header, 100);
    Texture* texture = new Texture(header[0], header[1], 1);
    stream->Read(texture->mImageData, header[0] * header[1]);
    return texture;
}
