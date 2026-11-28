#pragma once
#include "core/common.h"
#include "math/Vector3.h"
#include "math/dVector3.h"

#include <string.h>
#include <vector>
// PlayerId - псевдоним итератора списка записей игроков, его не объявить
// заранее, а game/ai/Player.h сам включает этот файл.
#include "game/ai/PlayerId.h"
#include "game/road/WayRegistry.h"

#include <cfloat>

// Дорожная подсистема (roads/nodes). Модель данных строит загрузчик
// Way::LoadAllFiles; здесь чтение параметров и касательных по PositionId и
// математика полилинии.
//
// Иерархия сегментов: абстрактная база dRoadSegmentBase и два наследника -
// dRoadSegment (полилиния dvector3) и dRoadSegmentB (RoadSegmentB.h, создаётся
// загрузчиком при бите 1 флагов источника; вектор полиномиальных кривых).
// vtable 0x64B62C/0x64B5C0/0x64B600.

class NodeEvent;

// Road.h - зонтик дорожной модели: идентификаторы, сегменты, дорога, узел и
// параметры точки дороги; сам заголовок держит свободные функции чтения геометрии.
#include "game/road/LocalRoadParameters.h"
#include "game/road/PositionId.h"
#include "game/road/RoadSegment.h"
#include "game/road/dNode.h"
#include "game/road/dRoad.h"

// Финальные пассы загрузки уровня; их по одному разу зовёт TheGame_LoadResourcesFromPath.

// 0x406270 - имя дороги из её номера: "$$$_road_%d".
void dRoad_InitName(dRoad* road);

// 0x406490 - то же для всех дорог сети.
void dRoad_InitNames();

// 0x68D8E0 - рабочий массив стоимостей маршрутизатора, double на узел сети
// (заливают сброс таблиц и поиск маршрута).
inline std::vector<double> gNodeRouteCosts;

// 0x484640 - сброс рабочих таблиц AI-навигации: gNodeRouteCosts заливается
// DBL_MAX по числу узлов, каждому неизолированному узлу перевыделяются обе
// `dNode::mRouteTables` (байт на узел, 0xFF), а у каждой дороги зануляется
// кэш стоимости проезда `mRouteCost`.
void ResetAiRouteTables();

// 0x4064C0 - построить `dRoom::mAdjacentRoads` каждой комнаты: сперва дороги,
// чьи сегменты лежат в комнате, затем всё, что сходится в их концевых узлах;
// в конце sort + unique.
void BuildRoomAdjacentRoads();

// Предикат "имя объекта равно строке": имя - std::vector<char> объекта (узла
// дороги или AI_Ambush из блока "AMBS" сохранённой игры). Пустое либо нулевое
// имя объекта = "не равно"; text == nullptr роняет strcmp.
inline int CompareObjectName(const std::vector<char>& name, const char* text) {
    const char* s = name.data();
    if (name.empty() || !s) {
        return 0;
    }
    return strcmp(s, text) == 0;
}

// 0x439310 - касательная дороги в double: по mRoadId/mSegmentId/mVectorId через
// GetTangentAt; mRoadId == -1 -> (0,1,0); pos.mDirFlags & kPositionReversed ->
// негирование. Валидация с фатальными ассертами printAimsLog (в норме недостижимы).
dVector3 GetRoadTangentD(PositionId pos);

// 0x439590 - float-обёртка над GetRoadTangentD со
// своей валидацией; результат усекается double->float покомпонентно.
Vector3 GetRoadTangent(PositionId pos);

// 0x435E60 - координаты позиции в double:
// узловая позиция (mNodeId != -1) - копия dNode::mPos, иначе точка полилинии
// через GetPointAt. Валидация с фатальными ассертами; state-dump не пишет.
dVector3 GetCoordinatesByPosIdD(PositionId pos);

// 0x4397F0 -
// float-обёртка над D-ядром (усечение покомпонентно) со своей валидацией и
// state-dump-трейсом.
Vector3 GetCoordinatesByPosId(PositionId pos);

// 0x435FD0 - продвинуть позицию вдоль одной дороги, съедая *offset (метры со
// знаком; точность шага 0.1). Бит kPositionReversed в pos.mDirFlags негирует
// *offset на входе и обратно на выходе. Шаги по сегментам - GetNearestVector;
// не дожёванный offset упирается в узел: mNodeId = конец дороги (offset > 0)
// либо начало (offset < 0); дожёван - mNodeId = -1, и в этой ветке обратного
// негирования offset нет. flags телом не используется.
PositionId AdvancePositionOnRoad(PositionId pos, double* offset, int flags);

struct AI_Player;
class BlockBase;
struct Hop;
class Matrix;

// Ориентация на дорожной сети: ортобазис + центр.
struct dOrientation {
    dVector3 mRight;
    dVector3 mDir;
    dVector3 mUp;
    dVector3 mCenter;
};

// 0x488150 - векторное произведение a x b в double.
dVector3 DVec3Cross(const dVector3* a, const dVector3* b);

// 0x439A50 - ортобазис из
// направления: dir нормируется, right = dir x {0,0,1}, up = right x dir
// (кроссы на ненормированном right), затем нормировка up и right.
dOrientation GetOrientationFromDir(const dVector3* center, const dVector3* dir);

// 0x439CE0 - базис в точке позиции: касательная + координаты -> FromDir.
dOrientation GetOrientationAtPos(PositionId pos);

// 0x43A9F0 -
// float-обёртка над GetOrientationAtPos: валидация позиции с ассертами
// printAimsLog и усечение 12 double в Matrix {right, front=dir, up, pos=center}.
Matrix GetOrientationMatrixAtPos(PositionId pos);

// 0x439F50 - сглаженный базис: окно до
// +-15 м (обрезается остатками пробных advance +-15.1), касательные с шагом
// 1 м, усреднение углов atan2 с разворачиванием +-pi (опора mean+0.01), Z -
// из нормированной суммы касательных. Фолбэки на GetOrientationAtPos: голова
// PlayersPool, исчерпанный маршрут, нулевое окно.
dOrientation GetOrientationSmoothedD(PlayerId player, PositionId pos);

// 0x43A710 - float-обёртка: ядро ->
// усечение 12 double в Matrix {right, front=dir, up, pos=center}.
Matrix GetOrientationSmoothed(PlayerId player, PositionId pos);

// 0x43B7E0 - продвинуть позицию вдоль маршрута
// (hops AI_Player): шаги AdvancePositionOnRoad + переходы через узлы на
// следующую/предыдущую дорогу маршрута (знак направления - исходный *offset,
// сохранённый до первого шага). sendmessage=1 - OnNodePass +
// AiPlayer_UpdatePosition (путь getOrientation шлёт 0). Особые
// исходы: ровно один hop -> узловая позиция последнего hop'а; переход на уже
// текущую дорогу -> dump ilhops.txt + *offset=0.
PositionId AdvancePositionInRoute(PlayerId playerId, AI_Player* ai, PositionId pos, double* offset, uint8 sendmessage);

// 0x43C180 - обёртка валидации над AdvancePositionInRoute.
PositionId AdvancePositionForPlayer(PlayerId playerId, PositionId pos, double* offset, uint8 sendmessage);

// 0x43AD80 - индекс
// hop'а позиции в маршруте: сперва по дороге (gRoads[mRoadId]), затем по узлу;
// всегда полный скан с начала маршрута. -1 = не найдено. hops - указатель на
// пару begin/end.
int FindPositionInHops(std::vector<Hop>* hops, PositionId pos);

// 0x480310 - PositionId начала дороги:
// {roadId, startNode->mId, t=0, vec 0, seg 0, mDirFlags=0, mHopIndex=-1}.
PositionId GetRoadPosition(int roadId);

// 0x480490 - PositionId конца
// дороги: {roadId, endNode->mId, t=1.0, vec=VectorCount-1, seg=последний,
// mDirFlags=0, mHopIndex=-1}.
PositionId GetRoadEndPosition(int roadId);

// 0x4800E0 - PositionId начала дороги от указателя dRoad*: {road->mId,
// mStartNode->mId, t=0, vec 0, seg 0,
// mDirFlags=0, mHopIndex=-1}. Валидация: скалярный ассерт NodeId (line 38) +
// дамп-ассерт при невалидных обоих id (line 39).
PositionId GetRoadStartPositionFromRoad(dRoad* road);

// 0x480210 - PositionId конца дороги от dRoad*: {road->mId, mEndNode->mId,
// t=1.0, vec=VectorCount-1
// последнего сегмента, seg=последний, mDirFlags=0, mHopIndex=-1}; дамп-ассерт
// (line 47) при невалидных обоих id или отрицательных vec/seg.
PositionId GetRoadEndPositionFromRoad(dRoad* road);

// 0x4807F0 - индекс дороги gRoads между двумя узлами (концы в любом
// порядке); не нашлась - фатальный ассерт "Can node find road connecting".
int32 FindRoadBetweenNodes(int32 nodeA, int32 nodeB);

// 0x436B70 - глобальный поиск ближайшей к точке v позиции по всем дорогам
// (фолбэк, когда hop-скан не дал результата).
PositionId GetPositionIdFromV(const dVector3* v);

// 0x437600 - float-обёртка проекции точки на дороги одной комнаты
// (Vector3 по значению -> dVector3 -> GetPositionIdInRoom).
PositionId GetPositionIdInRoomF(RoomId room, Vector3 v);

// 0x68D178 - счётчик уникальных имён узлов; общий для всех вызывателей
// вызывателями GetNewNodeName. Обнуляет ResetAllGameArrays на старте мира.
inline int32 gNodeNameCounter = 0;

// 0x4030A0 - уникальное имя узла "$$$_<prefix>_<N>" в общий скретч (счётчик
// gNodeNameCounter выше).
char* GetNewNodeName(const char* prefix);

// Проекция точки на маршрут игрока.

// 0x43DA30 - ближайшая к точке pt
// позиция на всём маршруте игрока (hops): логирующая обёртка над ядром
// findPlayerPosition (сид по approxPosition + полный скан hop'ов + фолбэк
// getPositionIdFromV + снап к узлу последнего hop'а).
PositionId FindPositionOnTrajectory(PlayerId player, const Vector3* pt);

// 0x40A760 - id текущего узла игрока по хендлу (обёртка над GetPlayerCurrentNode).
NodeId GetPlayerCurrentNodeById(PlayerId player);

// 0x43E880 - публичная установка позиции игрока
// по точке.
void SetPlayerPosition(PlayerId player, const dVector3* pos, char limited);
// 0x43EB30 - установка позиции игрока с учётом комнаты.
void SetPlayerPositionByRoom(RoomId room, PlayerId player, const dVector3* pos, char limited);
// 0x436E40 - проекция точки на сегменты комнаты; пустая комната -> пустая позиция.
PositionId GetPositionIdInRoom(RoomId room, const dVector3* v);
// 0x484A00 - дамп маршрута в текстовый файл.
void DumpHops(const std::vector<Hop>* hops, const char* filename);
// 0x457CD0 - линейный поиск hop'а по узлу; нет -> end.
Hop* FindHopByNodeId(Hop* begin, Hop* end, int nodeId);
// Ассерт "Incorrect hops sequence N" (code 0, severity 100).
void AimsIncorrectHops(int line, const char* msg);
// 0x43DED0 - свободная установка позиции записи по точке (проекция на маршрут).
void SetPlayerPositionFree(PlayerId player, const dVector3* v);

// 0x43DB80 - ближайшая к pt
// позиция в диапазоне hop'ов [a..b]: резолв/перерезолв mHopIndex через
// FindPositionInHops (+ ассерты 09623-09626 severity 1), ядро findClosest.
PositionId FindPositionOnTrajectory2(PlayerId player, const Vector3* pt, PositionId a, PositionId b);

// 0x438FE0 - параметры дороги по позиции
// (PositionId по значению). mRoadId == -1: имена/id из списков узла
// gNodes[mNodeId]. Иначе: flags/имена/id из сегмента + mRoadWidth по арк-длинам
// полилинии. Возврат всегда 0.
int GetRoadParameters(PositionId pos, LocalRoadParameters* rp);

// 0x5332F0 - блок комнаты дороги под точкой pos: позиция ищется в комнате
// roomName, при промахе и allowGlobal != 0 - по всем дорогам. Возврат: 0 - не
// нашлось, 1 - в своей комнате, 2 - глобальным поиском; *outRoom и *outPos -
// найденное.
int32 FindRoadRoomBlock(const char* roomName, const Vector3* pos, BlockBase** outRoom, PositionId* outPos, int32 allowGlobal);

// 0x5334C0 - дорога в точке pos односторонняя (флаги сегмента 4 или 8).
int32 IsOneWayRoad(PositionId pos);

// 0x445F00 - позиция pos с направлением
// одностороннего движения: флаг сегмента 8 ставит реверс, 4 снимает.
PositionId GetRightDirection(PositionId pos);

// 0x4461D0 - позиция pos с направлением
// движения по маршруту игрока к городу назначения его заказа: kPositionReversed
// берётся с первого hop'а маршрута; без игрока, заказа или маршрута -
// GetRightDirection.
PositionId GetRightDirectionPlayer(PlayerId player, PositionId pos);

// 0x42CC10 - усечённый близнец GetRoadParameters: та же развилка "узел /
// сегмент дороги" и та же валидация, но заполняет ровно два поля - mRoomId и
// mModuleId, остальных полей rp не трогает. Зовут обе фазы "в какой комнате
// игрок" (ResetPlayerRooms / UpdatePlayerRooms).
int GetRoomAndModuleByPosition(PositionId pos, LocalRoadParameters* rp);

// Фатальный ассерт "Invalid id (PositionId)" с дампом позиции в формате
// "(%d %g %d %d %x)". severity 100 завершает игру - в норме недостижим.
void AimsInvalidId(int line, const PositionId& pos);

// Вторичная проверка диапазонов позиции: для валидного mRoadId индексы
// сегмента и точки обязаны быть в границах, иначе фатальный ассерт
// "Invalid Position Id". mRoadId вне диапазона пропускает проверку.
void AssertPositionRanges(const PositionId& pos, int line);

// Дорожные замеры AI-вождения. PositionId/Matrix передаются по значению.

// 0x4CDB60 - горизонтальный юнит-вектор
// направления дороги в позиции + опционально тангаж: tang = GetRoadTangent(pos)
// (invert - негирование), *outPitch = asin(z полной нормали до обнуления z);
// затем z=0 и повторная нормализация.
Vector3 RoadDirAndPitch(PositionId pos, int invert, double* outPitch);

// 0x4CD8B0 - знаковое боковое смещение
// точки pose.pos от касательной линии дороги (плоское, z=0): перпендикулярный
// остаток delta - tang*proj, знак по кроссу с gWorldUp (NaN уходит в ветку
// негейта). player передаётся вызывателем, телом не читается. Дополнительно
// out-параметры из GetRoadParameters: *outHalfLaneWidth = rp.mRoadWidth * 0.5,
// *outSideMarginScaled = rp.mSideMargin * 10.0, *outRoadFlags = rp.mFlags.
// Из матрицы pose тело читает только pos.x/pos.y.
double RoadLateralOffset(PositionId pos, Matrix pose, PlayerId player, int invertTangent, double* outHalfLaneWidth, double* outSideMarginScaled, int* outRoadFlags);

// 0x4CDC30 - знаковая кривизна дороги
// впереди (рад на метр): advance на distAhead (reverseFlag - знак), угол между
// горизонтальными направлениями acos(clamp dot [-1,1]; NaN клампится к -1 ->
// pi), знак по кроссу с gWorldUp, делитель max(пройденная дуга, 0.1).
double RoadCurvatureAhead(PositionId pos, double distAhead, PlayerId player, int reverseFlag);

// 0x4CDDD0 - проба пути вперёд для
// целевой скорости AI: две пробы (window*0.25 и window), *outCurv =
// (4/window)*угол между горизонтальными направлениями точек 0.25-окна и
// полного окна (при |dot01|*4 < |dot12| берётся dot12*0.25), знак по кроссу
// полных касательных t0/t1 с gWorldUp; *outPitchRate = asin(dz нормалей)*
// (4/window); *outConsumed = window - |остаток|. Возврат - маска kLookahead*.
enum : int {
    kLookaheadSharpCurve = 0x1, // fabs(*outCurv) > 0.015707963000000002 (на 1 ULP больше 0.015707963)
    kLookaheadDescent    = 0x2, // читает Car_V, но LookaheadPathCurvature его не ставит
    kLookaheadPathEnds   = 0x4  // |остаток| > window*0.5: путь кончился раньше половины окна
};
int LookaheadPathCurvature(PositionId pos, PlayerId player, double* outCurv, double* outPitchRate, double* outConsumed, double window, int invert);

// 0x420B00 - периодический job AI-трафика: обойти PlayersPool и для каждой
// AI-машины рядом с игроком пересчитать полосу.
void ChangeLanes();

// 0x484620 - оба прохода сброса таблиц маршрутизатора (слоты 0 и 1)
void ResetAiRoutePasses();
