#pragma once
#include "game/blocks/ModelInstanceState.h"
#include "game/items/MovingItem.h"

#include <stddef.h>

class BlockContainer;
class BlockRoom;
class TheGame;
struct VehicleWearRecord;

// 0x4E5C47 - комната, в которой лежит отрезок [top, bottom]: проба
// ProbeSegmentForRoom, при промахе возвращается сам root.
BlockRoom* ResolveRoomForBoxSegment(BlockContainer* root, const Vector3* top, const Vector3* bottom);

// 0x4E54B5 - сегментный запрос прямо на блоке (слот 13, colFlags = kColQueryGeometry)
// с владельцем; пустой блок - 0.
int32 QueryOwnedSegmentOnBlock(MovingItem* owner, BlockBase* block, const Vector3* from, const Vector3* to, ColPoint* q);

// Запись плоскости столкновения (0x1C): нормаль + дистанция + точка.
struct ColPlane {
    Vector3 mNormal; // +0x00 - нормаль плоскости
    float mDist {};  // +0x0C - дистанция вдоль нормали
    Vector3 mPoint;  // +0x10 - -mDist * mNormal

    // 0x58B490 - обнулить запись.
    void Reset();
};

// Движущийся предмет с геометрией бокса (0x2538): точки и плоскости столкновения,
// основания лучей-проб, габаритный AABB в системе кузова, запросы коллизии и пара
// массива износа. Собственных виртуалов три (слоты 56/57/58); таблицы: Task-сторона
// 0x650718 (59 слотов), блочная 0x6506CC (19), ListItem-сторона 0x6506C8 (1).
// Наследники: подобъект Vehicle и придорожные объекты (TrashBox и потомки).
// Vehicle переопределяет слоты 0, 5, 12, 14, 35, 36, 37, 38, 39, 41, 49, 58,
// придорожный бокс - 0, 5, 41, 49: там виртуальный и квалифицированный вызовы дают
// разные тела.
// Поле mName есть и у Task-ветки (+0x00), и у блочной (+0x100), поэтому обращение к нему
// без указания ветви неоднозначно. Третье звено - ListItem
// (+0x17C) реестра движущихся предметов: к нему через static_cast<SelfListItem*>(this).
class MovingBox : public MovingItem {
public:
    // Значения mBoxKind
    enum : int32 {
        kBoxKindGeneric = 0,
        kBoxKindTrash   = 1,
        kBoxKindVehicle = 2,
        kBoxKindTree    = 3
    };

    // Значения mColPointKinds. Колёсные точки AddColPnts стоят у внешнего низа шин;
    // биты 1 и 2 вида уходят в маску контакта как kContactKindA и kContactSoft
    enum : int32 {
        kColPointKindCorner = 0,
        kColPointKindWheel  = 3
    };

    // Значения mPointWalkMode
    enum : int32 {
        kWalkColPoints  = 0,
        kWalkRayCorners = 1
    };

    // Значения mBoxCollisionDetail и mBoxDetailRequest. Значение 1 встречается, но его
    // смысл не установлен
    enum : int32 {
        kBoxDetailNone = 0,
        // Коллизия сферой вокруг центра бокса
        kBoxDetailBall = 2,
        // Коллизия по точкам столкновения бокса
        kBoxDetailBox = 3
    };

    // 0xDF0 - первое поле бокса. ResetBoxState кладёт kBoxKindGeneric, наследник
    // уточняет (kBoxKindTrash, kBoxKindVehicle, kBoxKindTree).
    int32 mBoxKind {};
    int32 mColPointCount {};  // 0xDF4 - число точек столкновения (кап 20)
    int32 mRayCornerCount {}; // 0xDF8 - число оснований лучей (кап 4)
    // Три поля итератора NextBoxPoint:
    int32 mColPointCursor {};       // 0xDFC - курсор по mColPoints (режим 0)
    int32 mRayCornerCursor {};      // 0xE00 - курсор по mObstacleRayCorners (режим 1)
    int32 mPointWalkMode {};        // 0xE04 - режим обхода: kWalkColPoints - точки столкновения,
                                    //         kWalkRayCorners - основания лучей, иначе стоп
    Vector3 mColPoints[20];         // 0xE08 - точки столкновения в системе кузова
    Vector3 mObstacleRayCorners[4]; // 0xEF8 - лок. основания лучей ProbeObstacles:
                                    //         [0]/[1] перед (лево/право), [2]/[3] зад
    int32 mRayCornerFlags[4] {};    // 0xF28 - = 1 у каждого добавленного основания
    int32 mColPointKinds[20] {};    // 0xF38 - вид точки (kColPointKindCorner/kColPointKindWheel)
    int32 mBoxCollisionDetail {};   // 0xF88 - детализация коллизии бокса
    int32 mBoxDetailRequest {};     // 0xF8C - запрошенная детализация/команда
    int32 mForceColPointWalk {};    // 0xF90 - InitFromTechData обнуляет
    // 0xF94 - mColPlanes в системе кузова (UpdateBoxBounds): нормаль - только поворотом,
    // точка - полным трансформом, дистанция - скалярным произведением.
    ColPlane mColPlanesBody[20]; // 0xF94
    ColPlane mColPlanes[20];     // 0x11C4 - плоскости столкновения (SetColPlane)
    // AABB точек бокса в системе кузова (UpdateBoxBounds по mColPoints +
    // mObstacleRayCorners). Порядок хранения: min/max по X, max/min по Y, max/min по Z.
    float mBoxMinX {};        // 0x13F4
    float mBoxMaxX {};        // 0x13F8
    float mBoxMaxY {};        // 0x13FC
    float mBoxMinY {};        // 0x1400
    float mBoxMaxZ {};        // 0x1404
    float mBoxMinZ {};        // 0x1408
    int32 mColPlaneCount {};  // 0x140C - число заполненных mColPlanes
    int32 mColPlaneCursor {}; // 0x1410 - ResetBoxState обнуляет
    float mMinPlaneDist {};   // 0x1414 - минимум (-mDist) по плоскостям в системе
                              //          кузова; стартует 10000.0f при непустом
                              //          наборе и 0 при пустом (UpdateBoxBounds)
    // 0x1418..0x1447 - плоскость полосы для пробы "obj" (биты 0x10 / 0x20 флагов
    // слота 17). Пишут Vehicle::UpdateEnvStatusFlags_ и OnShapeZone; у придорожных
    // боксов биты не взводятся.
    float mRoadHalfWidth {};      // 0x1418 - полуширина дороги (порог mRoadHalfWidth - 0.5)
    float mRoadObjHeightLimit {}; // 0x141C - предел по боковой оси
    Vector3 mRoadPoint;           // 0x1420 - точка на дороге
    Vector3 mRoadSideNormal;      // 0x142C - боковая нормаль (world-up x направление дороги)
    Vector3 mRoadDir;             // 0x1438 - нормированное направление дороги
    int32 mIsRoadTwoWay {};       // 0x1444 - != 0: расстояния берутся по модулю
    // 0x14E8 - запрос коллизии на каждую из 20 точек бокса. ResetBoxState ставит каждому
    // "промах": mHitPoint = -1000 * gWorldUp, mHitNormal = gWorldUp, остальное 0.
    ColPoint mColQueries[20]; // 0x14E8
    // 0x2528 - напарник по сцепке: ставят Tractor::AttachTrailer и Trailer::AttachTractor,
    // обнуляет расцепка; UpdateNeighbours исключает его из списка ближайших соседей.
    MovingItem* mHitchPartner {}; // 0x2528
    // Пара "массив износа": ctor и слот 57 зануляют, деструктор освобождает массив
    // под гейтом счётчика.
    int32 mWearRecordCount {};          // 0x252C
    VehicleWearRecord* mWearRecords {}; // 0x2530
    // Списки блоков-ключей модели у этого предмета
    ModelInstanceState mModelState;

    // 0x58B550 - база MovingItem, обнуление геометрии бокса, ColPlane::Reset по обоим
    // массивам плоскостей, конструирование mColQueries и ResetBoxState.
    // mode - режим привязки к узлу: 1 = "по объекту", иначе прямая привязка к контейнеру.
    MovingBox(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix& boxMatrix, const Matrix& pose, float nodeRadius, int32 a8, float rubber, float slide, const char* name, int32 mode);

    // 0x58B6C0 - гостевой конструктор: предмет, о рождении которого объявили извне
    // (сетевой пир либо реплей). Общее с хозяйским тело - InitBoxGeometry; база
    // строит гостевой NetItem, записи уходят в SyncGame::mNetSyncRegistry. На месте
    // name у хозяина здесь netId, который доезжает до NetItem::mNetId.
    MovingBox(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix& boxMatrix, const Matrix& pose, float nodeRadius, int32 a8, float rubber, float slide, int32 netId, int32 mode);

private:
    // Общее тело обоих конструкторов
    void InitBoxGeometry(float rubber, float slide);

public:
    // 0x58B810 - освобождение массива износа.
    ~MovingBox() override;

    // 0x58D250 - пересчёт производной геометрии бокса. Две независимые половины:
    //  (1) каждая mColPlanes[i] переводится в систему кузова (mBodyMatrixInv) и
    //      кладётся в mColPlanesBody[i]; попутно mMinPlaneDist = минимум (-mDist);
    //  (2) AABB по mColPoints + mObstacleRayCorners -> mBoxMinX..mBoxMinZ.
    void UpdateBoxBounds();

    // 0x58B860 - сброс состояния бокса: флаги, счётчики, векторы, коэффициенты удара,
    // 20 "промахнувшихся" запросов коллизии, полуразмеры из mRadius и пара массива износа.
    void ResetBoxState(float rubber, float slide);

    // 0x58D090 - выдать следующую точку бокса и сдвинуть курсор; 0 = обход закончен
    // (курсор при этом сбрасывается). Режим задаёт mPointWalkMode: 0 - mColPoints,
    // 1 - mObstacleRayCorners с пропуском записей, у которых mRayCornerFlags[i] == 0.
    int32 NextBoxPoint(Vector3* out);
    int32 NextBoxPointColPoint_(Vector3* out);  // 0x58D0C0 - ветка режима 0
    int32 NextBoxPointRayCorner_(Vector3* out); // 0x58D110 - ветка режима 1

    // 0x58D190 - выдать следующую плоскость mColPlanesBody (курсор mColPlaneCursor);
    // 0 = обход закончен, курсор сброшен.
    int32 NextColPlaneBody(ColPlane* out);

    // Пересечение двух предметов по форме mShapeKind (1 - сфера, 2 - бокс).
    // depth - глубина проникновения (у сфер не пишется).
    // 0x592960 - поза и обратная для b берутся из него самого.
    static int32 OverlapWithItem(MovingItem* a, const Matrix* aPose, const Matrix* aInv, MovingItem* b, float* depth);
    // 0x592870 - развилка по паре форм.
    static int32 OverlapByShape(MovingItem* a, const Matrix* aPose, const Matrix* aInv, MovingItem* b, const Matrix* bPose, const Matrix* bInv, float* depth);
    // 0x591BD0 - бокс против бокса: точки каждого против плоскостей другого.
    static int32 OverlapBoxBox(MovingBox* a, const Matrix* aPose, const Matrix* aInv, MovingBox* b, const Matrix* bPose, const Matrix* bInv, float* depth);
    // 0x5922F0 - сфера против сферы.
    static int32 OverlapSphereSphere(MovingItem* a, const Matrix* aPose, const Matrix* aInv, MovingItem* b, const Matrix* bPose, const Matrix* bInv, float* depth);
    // 0x592470 - бокс против сферы.
    static int32 OverlapBoxSphere(MovingBox* box, const Matrix* boxPose, const Matrix* boxInv, MovingItem* sphere, const Matrix* spherePose, const Matrix* sphereInv, float* depth);
    // 0x592270 - бокс против бокса в текущих позах обоих.
    static int32 OverlapBoxesAtPose(MovingBox* a, MovingBox* b, float* depth);

    // 0x58D1F0 - копия mColPlanesBody[index]; 0 при индексе вне диапазона.
    int32 GetColPlaneBody(ColPlane* out, int32 index);
    // 0x589E50 - отрезок (мировая система) не отсечён целиком ни одной
    // гранью габарита mBoxMin/Max в плоскости XY кузова, расширенного на 0.01.
    int32 SegmentNearBoxXY(const Vector3* from, const Vector3* to);
    // 0x591AF0 - отрезок [from, to] входит в оболочку mColPlanesBody, расширенную на
    // eps: col получает точку и нормаль плоскости входа в мировой системе.
    static int32 CheckSegmentInBox(const Vector3* from, const Vector3* to, MovingBox* box, ColPoint* col, float eps);

    // Мягкое выталкивание из перекрытия с соседями-боксами: сдвиг своей позы mPosMatrixA
    // на долю глубины, без изменения скорости и без захода в мир. Зовёт Move3.
    void ShiftOutOfNeighbourOverlap();
    // Поза сдвинута выталкиванием в текущем Move3 - её надо раздать подобъектам
    // и при пустом mContactFlags.
    bool IsOverlapShifted() const { return mOverlapShifted; }

    // 0x58F500. Первый сосед из mNeighbours, которого касаются точки бокса,
    // иначе nullptr; пустой слот обрывает обход.
    MovingItem* FindTouchingNeighbour();
    // 0x58F420. p (мировая система) лежит по внутреннюю сторону всех
    // mColPlanesBody.
    int32 IsPointInsideColPlanesBody(const Vector3* p);

    // 0x58F180 - поставить бит режима в mBoxFlags. Знает только 1, 2 и 8: режим 4
    // (который ClearBoxFlag снимает) не ставится. Возврат - новое значение поля (или
    // mode, если он не из набора).
    int SetBoxFlag(int mode);

    // 0x590B40 - посадить бокс на землю: при непустом mColPlaneCount трассирует
    // вертикальный отрезок [pos + 5*gWorldUp, pos - 100*gWorldUp] и при попадании
    // зовёт свой слот 56 с точкой и нормалью контакта. Возврат - результат пробы
    // (0, если mColPlaneCount пуст).
    int DropOnGround(int32 flag);

    // 0x58F1D0 - снять бит режима в mBoxFlags (только 1/2/4/8); возврат -
    // новое значение поля (или mode, если он не из набора).
    int ClearBoxFlag(int mode);
    // 0x58F230 - flag < 2 -> mBoxCollisionDetail,
    // иначе mBoxDetailRequest (с ассертом при flag>3).
    void SetBoxCollisionDetail(uint32 flag);
    // 0x58F270 - установить режим бокса: 0..2 -> mBoxCollisionDetail; 3 -> пульс в
    // mBoxDetailRequest (запись 3, затем 0). Возврат = mode.
    uint32 SetBoxMode(uint32 mode);
    // 0x5904C0 - по дистанции до камеры
    // запросить детализацию 3 и применить отложенный запрос 2/3, когда бокс
    // выталкивается из контактов (3) или не пересекается с соседями (2).
    void CheckBoxModes();
    // 0x58C180 - новая позиция и
    // скорость за кадр; stepBlend смешивает время удара с dt кадра.
    void MakeNewBoxPos(float stepBlend);
    // 0x591600 - износ зоны zone на amount. Уровень зоны
    // изменился - ++*changed (и ++*completed, если зона добита до максимума),
    // возврат 1; иначе 0.
    int32 ApplyWearDamage(int32 zone, float amount, int32* changed, int32* completed);
    // 0x58CF00 - сменить режим обхода mPointWalkMode. Переход в
    // режим 0 сперва выталкивает бокс из самого глубокого контакта (до трёх
    // раз); не вышло - поза откатывается и режим остаётся прежним.
    void TrySetPointWalkMode(int32 mode);

private:
    // Бокс умеет выталкиваться сам: свой, не в сцепке, с оболочкой и детализацией по точкам.
    bool CanShiftOutOfOverlap();
    // Сосед в этом кадре вытолкнется и сам: может и не спит.
    bool ShiftsOutOfOverlapItself();
    // Отрезки точек оболочки от pose на delta задевают мир.
    bool OverlapShiftHitsWorld(const Matrix& pose, const Vector3& delta);

    bool mOverlapShifted = false;

    // 0x58F2C0 - первый сосед, чья сфера пересекает бокс.
    MovingItem* FindOverlappingNeighbour();
    // 0x5929C0 - контакт точек бокса с наибольшей
    // проекцией на нормаль; 0 - контактов нет.
    int32 FindDeepestContact(ColPoint* out, float* depth);

public:
    // 0x58CE20 - добавить точку геометрии бокса.
    // corner == 0: точка столкновения в mColPoints (кап 20) + вид в mColPointKinds;
    // corner != 0: основание луча в mObstacleRayCorners (кап 4), флаг = 1, kind не
    // используется. Возврат - новый счётчик, 0 при переполнении.
    int AddBoxPoint(int corner, const Vector3* pt, int kind);

    // 0x58CED0 - пометить активными все основания лучей: mRayCornerFlags[i] = 1 для
    // i < mRayCornerCount. Ёмкость 4 не проверяется. Возврат - счётчик итераций.
    int32 MarkAllRayCorners();

    // 0x58D230 - пустая.
    void Sub58D230() {}

    // 0x58B4F0 - заполнить запись mColPlanes[i] из четвёрки {nx, ny, nz, d} техданных:
    // нормаль, дистанция и точка -d*нормаль.
    static void SetColPlane(ColPlane& slot, const float* plane);

    // Виртуалы: слоты 0..55 приходят от MovingItem, здесь собственные слоты 56..58 и
    // переопределения. Порядок объявления новых виртуалов = порядок слотов.
    int ResolveContact(Matrix* stepMatrix, float* a2, float* a3, ColPoint* col,
        int32 flags) override;                                                                                   // слот 17, 0x58DF90
    Matrix FitPoseToContact(const Matrix* src, const Matrix* a3, const Vector3* a4, const Vector3* a5) override; // слот 18, 0x58D710
    // Слот 19, 0x591460. Отсортированный топ-6 ближайших соседей по gMovingBoxRegistry:
    // дистанция от mPosMatrixA.pos до мирового центра сферы соседа, стартовое значение
    // 100000.0f. Напарник по сцепке mHitchPartner в соседи не попадает.
    void UpdateNeighbours() override;
    // Слот 20, 0x58FB40 - форвардер в базу.
    int RunStep(int32 a1, int32 a2) override;
    // Слот 21, 0x58FB60. При непустом mBoxCollisionDetail только раздаёт биты 2/4 в *a2 и
    // отдаёт 1; при пустом - пересобирает позу (поворот вокруг mStepRotation на
    // |mStepRotation| + трансляция mStepTranslation, приложенные к mPrevPosMatrix),
    // обратную к ней, угловую скорость из момента импульса и комнату по отрезку
    // "прошлая поза -> текущая", финиш - MakeOut1 и возврат 0.
    int PrepareStep(int32 a1, int32* a2) override;
    // Слот 22, 0x58FD90 - аргумент не читается. Возврат - mContactFlags.
    int Move3(float dt) override;
    // Слот 27, 0x58E230 ("MoveItem_2_1_3 #2"). Доводка позиции шага до точки касания
    // mStepContact и сброс окна якоря; финиш - TestAM и слот 17, чей результат уезжает
    // в mStepContactResult. От версии базы отличается тремя вещами: порог выталкивания
    // выбирает switch по mStepContactResult (1 -> mBoxHalfBase, 2 и 4 -> mBoxHalfLenB,
    // 3 -> mBoxHalfLenA), ветка 1 после выталкивания пересобирает матрицу шага (обратная
    // в mStepPoseInv + слот 18), а ветка 3 при почти горизонтальной нормали толкает по её
    // горизонтальной проекции с порогом, растянутым на наклон. Перед switch'ем зовётся
    // MarkAllRayCorners.
    void MoveItem213(int32 flags) override;
    // Слот 41, 0x591680. Гейт: NetItem::mIsGuest == 0, пара массива износа не пуста,
    // |impulse| / mMass >= 2.0f; дальше вычисления без результата - в объект тело не пишет.
    void ApplyImpulse(Vector3* dir, Vector3* impulse) override;
    // Слот 50, 0x58E210 - форвардер в базу.
    void SendHit(MovingItem* target, ColPoint* col, float force) override;
    // Слот 55, 0x58FB20 - форвардер в базу.
    Vector3 ProbeGroundBelow() override;
    // Блочный слот 12, 0x590CC0. Хвост под gConfBolvanShow == 2 - отладочные метки бокса.
    int Render(int renderFlags, Renderer* renderer) override;

    // --- собственные слоты MovingBox ---

    // Слот 56, 0x5907B0. Посадка бокса в точку контакта: гейт по mColPlaneCount, при
    // flag != 0 строит ориентацию (cross + asin + InitMatrix), затем слот 18, поиск
    // комнаты по отрезку (при промахе Destroy) и слот 35.
    virtual void PlaceOnContact(Vector3* pos, Vector3* dir, int32 flag);
    // Слот 57, 0x58BA30 - обнулить пару массива износа.
    virtual void ClearWearRecords();
    // Слот 58, 0x590C80 - записи износа в состояние экземпляра: блоку "Damage<зона>Key" - номер
    // списка, равный текущему уровню повреждения зоны.
    virtual void ApplyWearRecords();
    const ModelInstanceState* GetModelState() const override { return &mModelState; }
    void UpdateModelState() override { ApplyWearRecords(); }
};
