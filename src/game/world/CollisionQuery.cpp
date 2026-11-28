#include "game/world/CollisionQuery.h"

#include "core/Log.h"
#include "game/blocks/BlockBase.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/collision/ColPoint.h"
#include "math/Matrix.h"
#include "math/Vector3.h"

#include <cstdio>
#include <cstring>

// Оркестратор коллиз-запроса по дереву блоков: находит road-collision поддерево, гоняет
// ProcessColPoint по dynamical и статике дороги, резолвит комнату и рекурсивно пробует её дорогу

// Кэши последнего найденного road- и "dynamical"-поддерева
static BlockContainer* gLastRoadTree = nullptr; // 0x697510
static BlockBase* gLastRoadBlock     = nullptr; // 0x697514
static char gLastRoadTreeName[40]    = {};      // 0x697518
static BlockContainer* gLastDynTree  = nullptr; // 0x697540
static BlockBase* gLastDynBlock      = nullptr; // 0x697544
static char gLastDynTreeName[40]     = {};      // 0x697548
// Кэш "obj"-поддерева статической коллизии (стены, здания)
static BlockContainer* gLastObjTree = nullptr; // 0x697570
static BlockBase* gLastObjBlock     = nullptr; // 0x697574
static char gLastObjTreeName[40]    = {};      // 0x697578

// Сбрасывается только первый символ буфера имени
void ResetCollisionTreeCaches() {
    gLastDynTree         = nullptr;
    gLastDynBlock        = nullptr;
    gLastDynTreeName[0]  = 0;
    gLastRoadTree        = nullptr;
    gLastRoadBlock       = nullptr;
    gLastRoadTreeName[0] = 0;
    gLastObjTree         = nullptr;
    gLastObjBlock        = nullptr;
    gLastObjTreeName[0]  = 0;
}

// 0x4E5738 - перевод результата из пространства попавшего блока в пространство запроса
// через обратную накопленную матрицу: точка - полным трансформом, нормаль - только поворотом
void TransformHitToQuerySpace(ColPoint& q) {
    Matrix inv   = q.mMatrix.GetInverse();
    q.mHitPoint  = inv.TransformPoint(q.mHitPoint);
    q.mHitNormal = inv.TransformDir(q.mHitNormal);
}

// 0x4E5D17 - поиск road-collision блока: имя дерева без первых 4 символов с префиксом "road";
// кэш по (дерево, имя); strlen < 4 -> лог
BlockBase* FindRoadCollisionBlock(BlockContainer* tree) {
    const char* name = tree->mName;
    if (gLastRoadTree == tree && strcmp(gLastRoadTreeName, name) == 0) {
        return gLastRoadBlock;
    }
    if (strlen(name) < 4) {
        char msg[200];
        sprintf(msg, "get_road_collision():\n EITHER node is invalid OR "
                     "strlen(node's_name)<4 (\"%s\")",
            name);
        WriteLogError(msg);
    }
    char dest[32];
    strcpy(dest, name + 4);
    char buf[200];
    sprintf(buf, "road%s", dest);
    BlockBase* found = BlockContainer::FindBlockByName(tree, buf);
    if (found) {
        gLastRoadTree  = tree;
        gLastRoadBlock = found;
        strcpy(gLastRoadTreeName, name);
    }
    return found;
}

// 0x4E5E00 - поиск под-блока "dynamical" (динамические объекты дороги), с кэшем
BlockBase* FindDynamicalBlock(BlockContainer* tree) {
    const char* name = tree->mName;
    if (gLastDynTree == tree && strcmp(gLastDynTreeName, name) == 0) {
        return gLastDynBlock;
    }
    strcpy(gLastDynTreeName, name);
    gLastDynBlock = BlockContainer::FindBlockByName(tree, "dynamical");
    gLastDynTree  = tree;
    return gLastDynBlock;
}

// 0x4E6027 - резолв комнаты для отрезка (flags 0 при radius == 0, иначе kColQuerySweep);
// mRoomBlock при kColHitRoom
BlockRoom* ResolveRoomForSegment(BlockContainer* root, float radius, const Vector3& segStart, const Vector3& segEnd) {
    ColPoint q;
    q.mSegStart = segStart;
    q.mSegEnd   = segEnd;
    q.mRadius   = radius;
    int r       = root->ProcessColPoint(radius == 0.0f ? 0 : kColQuerySweep, q);
    return (r & kColHitRoom) ? q.mRoomBlock : nullptr;
}

// 0x4E60F9 - оркестратор коллиз-запроса. kColHit - геометрическое попадание, kColHitRoom -
// найдена комната. При промахе поддерева запрос восстанавливается из копии: convex-тесты его мутируют
int TraceRoadCollision(BlockContainer* root, int colFlags, ColPoint& q) {
    ColPoint saved = q; // копия для восстановления при промахе
    int result     = 0;

    BlockBase* road = FindRoadCollisionBlock(root);
    if (road) {
        BlockBase* dyn = FindDynamicalBlock(static_cast<BlockContainer*>(road));
        if (dyn) {
            result = dyn->ProcessColPoint(colFlags, q);
            if (result & kColHit) {
                TransformHitToQuerySpace(q);
                return result;
            }
            q = saved;
        }
        result = road->ProcessColPoint(colFlags, q);
        if (result & kColHit) {
            TransformHitToQuerySpace(q);
            return result;
        }
    }

    // Резолв комнаты и рекурсивная проба её дороги (результат помечается kColHitRoom)
    BlockRoom* room = ResolveRoomForSegment(root, q.mRadius, q.mSegStart, q.mSegEnd);
    if (!room) {
        return result;
    }
    BlockBase* road2 = FindRoadCollisionBlock(room);
    if (!road2) {
        return result;
    }
    BlockBase* dyn2 = FindDynamicalBlock(static_cast<BlockContainer*>(road2));
    if (dyn2) {
        result       = dyn2->ProcessColPoint(colFlags, q) | kColHitRoom;
        q.mRoomBlock = room;
        if (result & kColHit) {
            TransformHitToQuerySpace(q);
            return result;
        }
        q = saved;
    }
    result = road2->ProcessColPoint(colFlags, q) | kColHitRoom;
    if (result & kColHit) {
        TransformHitToQuerySpace(q);
    }
    q.mRoomBlock = room;
    return result;
}

// 0x4E5E6E - поиск obj-collision блока (статические объекты): имя дерева без первых
// 4 символов с префиксом "obj", с кэшем
BlockBase* FindObjCollisionBlock(BlockContainer* tree) {
    const char* name = tree->mName;
    if (gLastObjTree == tree && strcmp(gLastObjTreeName, name) == 0) {
        return gLastObjBlock;
    }
    if (strlen(name) < 4) {
        char msg[200];
        sprintf(msg, "get_obj_collision(): (len<4)tree_name=\"%s\"", name);
        WriteLogError(msg);
    }
    char dest[32];
    strcpy(dest, name + 4);
    char buf[200];
    sprintf(buf, "obj%s", dest);
    BlockBase* found = BlockContainer::FindBlockByName(tree, buf);
    if (found) {
        gLastObjBlock = found;
        gLastObjTree  = tree;
        strcpy(gLastObjTreeName, name);
    }
    return found;
}

// 0x4E62DE - то же для статических объектов (поддерево "obj"): при промахе - резолв комнаты
// и её obj (результат |= kColHitRoom)
int TraceObjCollision(BlockContainer* root, int colFlags, ColPoint& q) {
    ColPoint saved = q; // копия для восстановления при промахе
    int result     = 0;

    BlockBase* obj = FindObjCollisionBlock(root);
    if (obj) {
        result = obj->ProcessColPoint(colFlags, q);
        if (result & kColHit) {
            TransformHitToQuerySpace(q);
            return result;
        }
    }

    BlockRoom* room = ResolveRoomForSegment(root, q.mRadius, q.mSegStart, q.mSegEnd);
    if (room) {
        BlockBase* obj2 = FindObjCollisionBlock(room);
        if (obj2) {
            q            = saved;
            result       = obj2->ProcessColPoint(colFlags, q) | kColHitRoom;
            q.mRoomBlock = room;
            if (result & kColHit) {
                TransformHitToQuerySpace(q);
            }
        }
    }
    return result;
}

// 0x4E66C1 - седловая коллиз-проба вдоль отрезка [top -> bottom]; owner - владелец запроса
// (self-ignore), root - корень поиска. Возврат - было ли геометрическое попадание (kColHit)
int ProbeCollisionSegment(void* owner, BlockContainer* root, const Vector3* top, const Vector3* bottom, ColPoint* out) {
    out->mMatrix      = kIdentityMatrix;
    out->mSegStart    = *top;    // верхняя седловая точка
    out->mSegEnd      = *bottom; // нижняя седловая точка
    out->mRadius      = 0.0f;
    out->mHitOwner    = nullptr;
    out->mRoomBlock   = nullptr;
    out->mQueryObject = owner;
    return TraceRoadCollision(root, kColQueryGeometry, *out) & kColHit;
}

// 0x4E6871 - проба без владельца
int ProbeSceneSegment(BlockContainer* root, const Vector3* top, const Vector3* bottom, ColPoint* out) {
    return ProbeCollisionSegment(nullptr, root, top, bottom, out);
}

// 0x4E67E9 - проба без владельца с выдачей точки и нормали попадания
int ProbeSceneSegmentHit(BlockContainer* root, const Vector3* top, const Vector3* bottom, Vector3* outPoint, Vector3* outNormal) {
    ColPoint q;
    const int r = ProbeCollisionSegment(nullptr, root, top, bottom, &q);
    if (r & kColHit) {
        *outPoint  = q.mHitPoint;
        *outNormal = q.mHitNormal;
    }
    return r;
}

// 0x4E6A8F
int ProbeObjSegmentHit(BlockContainer* root, const Vector3* top, const Vector3* bottom, Vector3* outPoint, Vector3* outNormal) {
    ColPoint q;
    q.mMatrix      = kIdentityMatrix;
    q.mSegStart    = *top;
    q.mSegEnd      = *bottom;
    q.mRadius      = 0.0f;
    q.mQueryObject = nullptr;
    if ((TraceObjCollision(root, kColQueryGeometry, q) & kColHit) == 0) {
        return 0;
    }
    *outPoint  = q.mHitPoint;
    *outNormal = q.mHitNormal;
    return 1;
}

// 0x4E5BC2 - запрос по отрезку прямо на корне, без road/obj-поддеревьев, только резолв комнаты.
// В отличие от ProbeCollisionSegment mQueryObject не трогается
int ProbeSegmentForRoom(BlockContainer* root, const Vector3* top, const Vector3* bottom, ColPoint* out) {
    if (!root) {
        return 0;
    }
    out->mMatrix    = kIdentityMatrix;
    out->mSegStart  = *top;
    out->mSegEnd    = *bottom;
    out->mHitOwner  = nullptr;
    out->mRadius    = 0.0f;
    out->mRoomBlock = nullptr;
    return root->ProcessColPoint(0, *out);
}

int ProbeSweptSegment(BlockBase* root, void* owner, float radius, const Vector3* start, const Vector3* end, ColPoint* out) {
    if (!root) {
        return 0;
    }
    out->mMatrix         = kIdentityMatrix;
    out->mSegStart       = *start;
    out->mSegEnd         = *end;
    out->mQueryObject    = owner;
    out->mHitOwner       = nullptr;
    out->mRoomBlock      = nullptr;
    out->mRadius         = radius;
    out->mHitShapeParams = nullptr;
    // При radius <= 0 или NaN запрос без kColQuerySweep
    const int result = root->ProcessColPoint(radius > 0.0f ? kColQueryGeometry | kColQuerySweep : kColQueryGeometry, *out);
    if (result & kColHit) {
        TransformHitToQuerySpace(*out);
    }
    return result;
}

int ProbeSweptSegmentHit(BlockBase* root, void* owner, float radius, const Vector3* start, const Vector3* end, Vector3* outPoint, Vector3* outNormal) {
    ColPoint q;
    const int r = ProbeSweptSegment(root, owner, radius, start, end, &q);
    if (r & kColHit) {
        *outPoint  = q.mHitPoint;
        *outNormal = q.mHitNormal;
    }
    return r;
}

int ProbeSphereSweep(void* owner, BlockBase* root, const Vector3* start, const Vector3* end, ColPoint* out, float radius) {
    if (!root) {
        return 0;
    }
    out->mMatrix         = kIdentityMatrix;
    out->mSegStart       = *start;
    out->mSegEnd         = *end;
    out->mQueryObject    = owner;
    out->mHitOwner       = nullptr;
    out->mRadius         = radius;
    out->mHitShapeParams = nullptr;
    out->mRoomBlock      = nullptr;
    const int result     = root->ProcessColPoint(kColQueryGeometry | kColQuerySweep, *out);
    if (result & kColHit) {
        TransformHitToQuerySpace(*out);
    }
    return result;
}

// 0x4E5C95 - комната для отрезка с гейтом по строке перехода. Непустой outTransition на входе
// ("предыдущий запрос упёрся в переход") - сразу root. kColHitRoom - комната найдена,
// kColHitRoomTransition - отрезок пересёк переход (имя копируется наружу, комнатой остаётся root).
// Портал гасит kColHitRoomTransition сразу после записи строки, поэтому ветка не исполняется;
// живой переход дал бы имя "roomA::roomB" для приёмника mRoomTransitionName в 32 байта
BlockRoom* FindRoomForSegment(BlockContainer* root, Vector3* top, Vector3* bottom, char* outTransition) {
    if (*outTransition) {
        return static_cast<BlockRoom*>(root);
    }

    ColPoint q;
    const int r = ProbeSegmentForRoom(root, top, bottom, &q);

    if (r & kColHitRoom) {
        return q.mRoomBlock;
    }
    if (r & kColHitRoomTransition) {
        strcpy(outTransition, q.mRoomTransition);
    } else {
        *outTransition = 0;
    }
    return static_cast<BlockRoom*>(root);
}
