#pragma once
#include "core/DoubleLinkedNode.h"
#include "core/common.h"
#include "math/Matrix.h"

#include <cstddef>
#include <type_traits>

// 0x651798 - базовая часть дороги, самостоятельно не создаётся
class RoomRoadBase {
public:
    // 0x5BCE70 - освобождает только два массива точек: сначала mPointParams, затем mPointMatrices
    virtual ~RoomRoadBase();

    int32 mPointCount {};      // число точек осевой линии
    Matrix* mPointMatrices {}; // [mPointCount] - identity, позиция точки в pos
    float* mPointParams {};    // [mPointCount] - порядковый номер точки (параметр вдоль пути)
};

// Дорога комнаты. Строится в BlockContainer::LoadChildren из way-блока (тип Block13, имя "way*",
// данные типа 7 - массив Vector3-точек осевой линии). Потребитель - TV-камера
// (TaskTvCamera::GetRoadCameraPos, режимы 3/4): поиск ближайшей дороги и точки на ней
class RoomRoad : public RoomRoadBase, public DoubleLinkedNode {
public:
    double* mCumulativeLengths {}; // [mPointCount - 1] - нарастающая длина дуги от начала
    int32 mFlags {};               // маска типа/группы дороги (фильтр поиска, сверка при стыковке)
    int32 mWidth {};               // ширина дороги, усечена до int
    int32 mStartLinkCount {};      // число стыкующихся дорог у стартового конца
    int32 mEndLinkCount {};        // число стыкующихся дорог у конечного конца
    RoomRoad* mStartLinks[10] {};  // соседи у стартового конца (порог стыковки 1.0)
    RoomRoad* mEndLinks[10] {};    // соседи у конечного конца

    // 0x5BCEF0 - освобождает только собственный массив. Дороги не удаляются нигде (утечка)
    ~RoomRoad() override;

    // 0x5BCBF0 - инициализация из данных way-блока: аллокации массивов и кумулятивные длины
    RoomRoad* InitFromWayBlock(int32 pointCount, Vector3* points, int32 flags, double width);

    // 0x5BCF70 - следующая дорога в списке комнаты
    RoomRoad* GetNext();

    void SetPointMatrix(int32 index, const Matrix& src); // 0x5BC2B0
    void SetPointParam(int32 index, double value);       // 0x5BC2E0

    // 0x5BC3C0 - знаковое расстояние от точки запроса до сегмента segIndex (знак - сторона от оси); расстояние
    // в плоскости XY, проекция в 3D. segIndex на выходе: без изменений - проекция внутри сегмента;
    // -1 - segIndex - точка перед началом или за концом; -1 - индекс вне диапазона
    double DistanceToSegment(const Matrix& query, int32& segIndex, Vector3* outPoint);

    // 0x5BC300 - ближайший к точке запроса сегмент (перебор всех): индекс с той же знаковой кодировкой,
    // outDist - знаковая дистанция
    int32 GetNearestSegment(const Matrix& query, double& outDist, Vector3* outPoint);

    // 0x5BC7F0 - касательная дороги в сегменте segIndex: интерполяция направлений текущего и следующего
    // сегмента; на последнем продолжает в стыкующуюся дорогу с теми же mFlags (только mEndLinks)
    Vector3* GetDirection(Vector3& outDir, const Matrix& query, int32 segIndex);

    // 0x5BCF80 - стыковка концов двух дорог: 4 комбинации first/last, порог 1.0 (3D-дистанция).
    // Границы массивов на 10 связей не проверяются
    void LinkEndpoints(RoomRoad* other);
};

// Callback-фильтр FindNearestRoad: вызывается для первой дороги списка, результат заменяет маску поиска
typedef int32 (*RoadFilterCallback)(RoomRoad* firstRoad);

// Список дорог комнаты: голова двусвязного списка RoomRoad. Деструктора нет: дороги
// списка не удаляются
struct RoadList {
    RoomRoad* mFirst {};

    // 0x5BD1F0 - вставляет дорогу в хвост списка, попутно стыкуя её концы с каждой существующей
    void AddRoad(RoomRoad* road);

    // 0x5BD260 - ближайшая к точке запроса дорога: сначала (mFlags & mask) != 0, затем mFlags == 0, затем
    // первая дорога; точка за концом дороги (outSegIndex < 0) - поиск по цепочке стыковок
    RoomRoad* FindNearestRoad(const Matrix& query, double& outDist, int32& outSegIndex, Vector3* outPoint, int32 mask, RoadFilterCallback filter);
};

static_assert(std::is_trivially_destructible<RoadList>::value,
    "RoadList обязан остаться тривиально разрушаемым: ~BlockRoom не обходит список");
