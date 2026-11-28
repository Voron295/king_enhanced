#pragma once
#include "core/common.h"
#include "game/blocks/collision/ColPoint.h"

class BlockBase;
class BlockContainer;
class BlockRoom;
class Vector3;

// Коллиз-запросы к сцене: перевод результата в пространство запроса, поиск служебных
// поддеревьев ("road"/"dynamical"/"obj") с кэшем, оркестраторы трассировки по дереву блоков
// и обёртки над ними

// 0x4E5738 - точку переводит полным трансформом, нормаль - только поворотом
void TransformHitToQuerySpace(ColPoint& q);

// 0x4E5D17 / 0x4E5E00 / 0x4E5E6E - поиск служебных поддеревьев с кэшем: имя дерева без
// первых 4 символов с префиксом "road" / "dynamical" / "obj"
BlockBase* FindRoadCollisionBlock(BlockContainer* tree);
BlockBase* FindDynamicalBlock(BlockContainer* tree);
BlockBase* FindObjCollisionBlock(BlockContainer* tree);
// 0x4E5F48 - сбросить все три кэша последнего найденного поддерева
void ResetCollisionTreeCaches();

// 0x4E6027 - резолв комнаты для отрезка. Возврат mRoomBlock, если найдена
BlockRoom* ResolveRoomForSegment(BlockContainer* root, float radius, const Vector3& segStart, const Vector3& segEnd);

// 0x4E60F9 - оркестратор коллиз-запроса (road + dynamical + комната). kColHit - геометрическое
// попадание, kColHitRoom - найдена комната
int TraceRoadCollision(BlockContainer* root, int colFlags, ColPoint& q);

// 0x4E62DE - то же для статических объектов (стены, здания), поддерево "obj"
int TraceObjCollision(BlockContainer* root, int colFlags, ColPoint& q);

// 0x4E66C1 - седловая коллиз-проба вдоль отрезка [top -> bottom]; owner - владелец запроса
// (self-ignore), root - корень поиска. Возврат - было ли геометрическое попадание (kColHit)
int ProbeCollisionSegment(void* owner, BlockContainer* root, const Vector3* top, const Vector3* bottom, ColPoint* out);

// 0x4E6871 - та же проба без владельца
int ProbeSceneSegment(BlockContainer* root, const Vector3* top, const Vector3* bottom, ColPoint* out);

// 0x4E67E9 - проба без владельца, отдающая точку и нормаль попадания. При промахе
// outPoint/outNormal не трогаются: вызыватели кладут туда значения по умолчанию до вызова
int ProbeSceneSegmentHit(BlockContainer* root, const Vector3* top, const Vector3* bottom, Vector3* outPoint, Vector3* outNormal);

// 0x4E6A8F - то же по поддереву статических объектов "obj"; возврат 1/0, при промахе
// outPoint/outNormal не трогаются
int ProbeObjSegmentHit(BlockContainer* root, const Vector3* top, const Vector3* bottom, Vector3* outPoint, Vector3* outNormal);

// 0x4E5BC2 - запрос по отрезку прямо на корне; возврат - битовая маска (kColHitRoom - найдена комната)
int ProbeSegmentForRoom(BlockContainer* root, const Vector3* top, const Vector3* bottom, ColPoint* out);

// 0x4E5C95 - комната для отрезка с гейтом по строке перехода. outTransition - буфер >= 256 байт:
// непустая строка - отрезок упёрся в переход, вызыватель обязан пропустить кадр.
// При непустом буфере на входе сразу возвращается root
BlockRoom* FindRoomForSegment(BlockContainer* root, Vector3* top, Vector3* bottom, char* outTransition);

// 0x4E7516 - sphere sweep радиусом radius по отрезку [start -> end] (при radius <= 0 - raycast),
// owner - self-ignore. Возврат - маска ProcessColPoint; при попадании точка и нормаль
// переведены в пространство запроса
int ProbeSweptSegment(BlockBase* root, void* owner, float radius, const Vector3* start, const Vector3* end, ColPoint* out);

// 0x4E7606 - ProbeSweptSegment со своим ColPoint. При попадании (kColHit)
// наружу уходят точка и нормаль, при промахе приёмники не трогаются.
int ProbeSweptSegmentHit(BlockBase* root, void* owner, float radius, const Vector3* start, const Vector3* end, Vector3* outPoint, Vector3* outNormal);

// 0x4E5A04 - sphere sweep радиусом radius по [start -> end] всегда с kColQueryGeometry |
// kColQuerySweep, owner - self-ignore; при попадании точка и нормаль переведены в пространство
// запроса. Возврат - маска ProcessColPoint
int ProbeSphereSweep(void* owner, BlockBase* root, const Vector3* start, const Vector3* end, ColPoint* out, float radius);
