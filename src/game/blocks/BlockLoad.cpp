#include "BlockLoad.h"

#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockCullGroup.h"
#include "game/blocks/BlockEffectGroup.h"
#include "game/blocks/BlockEnv.h"
#include "game/blocks/BlockGenerator.h"
#include "game/blocks/BlockGlow.h"
#include "game/blocks/BlockLamp.h"
#include "game/blocks/BlockLod.h"
#include "game/blocks/BlockLodFade.h"
#include "game/blocks/BlockRef.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/BlockRoomDesc.h"
#include "game/blocks/BlockSortedContainer.h"
#include "game/blocks/BlockSound.h"
#include "game/blocks/BlockSpace.h"
#include "game/blocks/BlockSprite.h"
#include "game/blocks/BlockSpriteLod.h"
#include "game/blocks/BlockStaticContainer.h"
#include "game/blocks/collision/BlockBspNode.h"
#include "game/blocks/collision/BlockCollision.h"
#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/blocks/model/BlockModel6.h"
#include "game/blocks/model/BlockModel7.h"
#include "game/blocks/model/ModelElement.h"
#include "game/world/NamedResourceStorage.h"
#include "io/GameFile.h"

#include <cstring>

// Буфер имени текущего блока; для типов 0/1 наружу отдаётся указатель именно на него
static char gB3dBlockName[68] = {}; // 0x723A24

// 0x5EF7E0
BlockBase* LoadBlock(FILE* f, GameModule* module, int32* outFileType, void* data1, void* data2, char** outName) {
    *outFileType = -1;
    ReadNameFromFile(gB3dBlockName, f);
    const char* name = gB3dBlockName;

    int32 fileType = ReadIntFromFile(f);

    BlockBase* block = nullptr;
    switch (static_cast<FileBlockType>(fileType)) {
        case FileBlockType::Base:
        case FileBlockType::Base1:
            // Блок не создается: наружу отдаются тип и имя (LoadB3D разбирает сам)
            *outFileType = fileType;
            *outName     = gB3dBlockName;
            return nullptr;

        case FileBlockType::Container2:
            block = new BlockBspNode(name);
            break;
        case FileBlockType::Container3:
            block = new BlockSortedContainer(name);
            break;
        case FileBlockType::ContainerStatic:
            block = new BlockStaticContainer(name);
            break;

        case FileBlockType::Container5: {
            // Ветвление по префиксу имени; env/lamp читаются прямыми
            // (невиртуальными) CreateFromFile, минуя общий хвост
            if (!strncmp(name, "env", 3)) {
                BlockEnv* env = new BlockEnv(name);
                env->mModule  = module;
                if (name[0]) {
                    gNamedResourceStorage.AddResource(name, env);
                }
                return env->CreateFromFile(f, data1, data2) ? env : nullptr;
            }
            if (!strncmp(name, "lamp", 4)) {
                BlockLamp* lamp = new BlockLamp(name);
                lamp->mModule   = module;
                lamp->mFromFile = true;
                if (name[0]) {
                    gNamedResourceStorage.AddResource(name, lamp);
                }
                return lamp->CreateFromFile(f, data1, data2) ? lamp : nullptr;
            }
            block = new BlockEffectGroup(name);
            break;
        }

        case FileBlockType::Container6:
            block = new BlockModel6(name, 0);
            break;
        case FileBlockType::Container36:
            block = new BlockModel6(name, 1);
            break;
        case FileBlockType::Container7:
            block = new BlockModel7(name, 0);
            break;
        case FileBlockType::Container37:
            block = new BlockModel7(name, 1);
            break;
        case FileBlockType::ModelElement:
            block = new ModelElement(name, 0);
            break;
        case FileBlockType::ModelElement35:
            block = new ModelElement(name, 1);
            break;

        // LOD-объемы: аргумент - вид объема (ShapeData::mType)
        case FileBlockType::ContainerLod9:
        case FileBlockType::ContainerLod22:
            block = new BlockLod(name, ShapeData::kShapePlane);
            break;
        case FileBlockType::ContainerLod10:
            block = new BlockLod(name, ShapeData::kShapeSphere);
            break;
        case FileBlockType::ContainerLod11:
            block = new BlockLod(name, ShapeData::kShapeCylinder);
            break;

        // Примитивы коллизии: аргумент - подтип (ShapeData::mType)
        case FileBlockType::Block12:
            block = new BlockCollisionShape(name, ShapeData::kShapePlane);
            break;
        case FileBlockType::Block13:
            block = new BlockCollisionShape(name, ShapeData::kShapeNone);
            break;
        case FileBlockType::Block14:
            block = new BlockCollisionShape(name, ShapeData::kShapeSphere);
            break;
        case FileBlockType::Block15:
            block = new BlockCollisionShape(name, ShapeData::kShapeSphereOutside);
            break;
        case FileBlockType::Block16:
            block = new BlockCollisionShape(name, ShapeData::kShapeCylinder);
            break;
        case FileBlockType::Block17:
            block = new BlockCollisionShape(name, ShapeData::kShapeCylinderOutside);
            break;
        case FileBlockType::Block20:
            block = new BlockCollisionShape(name, ShapeData::kShapePolyline); // way-пути
            break;
        case FileBlockType::Block23:
            block = new BlockCollisionShape(name, ShapeData::kShapeFaces);
            break;

        case FileBlockType::AnmObj: {
            BlockAnmObj* anmObj = new BlockAnmObj(name);
            anmObj->mFromFile   = true;
            block               = anmObj;
            break;
        }
        case FileBlockType::Room:
            // Тип 19 читается через общий виртуальный ReadFromFile (в отличие от 41)
            block = new BlockRoom(name);
            break;
        case FileBlockType::Ref:
            block = new BlockRef(name);
            break;
        case FileBlockType::Space:
            block = new BlockSpace(name);
            break;
        case FileBlockType::Sound25:
            block = new BlockSound(name);
            break;
        case FileBlockType::CullGroup26:
            block = new BlockCullGroup(name);
            break;
        case FileBlockType::Sprite:
            block = new BlockSprite(name);
            break;
        case FileBlockType::Glow28:
            block = new BlockGlow(name);
            break;
        case FileBlockType::LodFade29:
            block = new BlockLodFade(name);
            break;
        case FileBlockType::RoomDesc:
            block = new BlockRoomDesc(name);
            break;
        case FileBlockType::SpriteLod31:
            block = new BlockSpriteLod(name);
            break;
        case FileBlockType::ContainerLamp: {
            BlockLamp* lamp = new BlockLamp(name);
            lamp->mFromFile = true;
            block           = lamp;
            break;
        }
        case FileBlockType::Collision:
            block = new BlockCollision(name);
            break;
        case FileBlockType::ContainerEnv:
            block = new BlockEnv(name);
            break;
        case FileBlockType::BlockGenerator:
            block = new BlockGenerator(name);
            break;

        case FileBlockType::BlockRoom: {
            // Тип 41: комната читается прямым (невиртуальным) LoadFromFile
            BlockRoom* room = new BlockRoom(name);
            room->mModule   = module;
            if (name[0]) {
                gNamedResourceStorage.AddResource(name, room);
            }
            return room->LoadFromFile(f, data1, data2) ? room : nullptr;
        }

        default:
            // Типов 32 и 38 нет
            return nullptr;
    }

    // Общий хвост. При ошибке ReadFromFile блок не удаляется
    block->mModule = module;
    if (name[0]) {
        gNamedResourceStorage.AddResource(name, block);
    }
    return block->ReadFromFile(f, data1, data2) ? block : nullptr;
}
