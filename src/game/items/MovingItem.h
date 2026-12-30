#pragma once
#include "core/DoubleLinkedNode.h"
#include "core/SelfListItem.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/items/NetItem.h"
#include "math/Matrix.h"

#include <stddef.h>

class BlockBase;
class BlockContainer;
class BlockSpace;
class BlockCollisionShape;
class ModuleRegistry;
class TheGame;
struct ContactCollector;

// Движущийся предмет с физическим состоянием (0xDF0). Второе множественное
// наследование ветки: подобъект SelfListItem на +0x178 - звено реестра
// gMovingBoxRegistry. Три vtable: Task-сторона 0x650544 (56 слотов), блочная
// 0x6504F8 (19 слотов) и ListItem-сторона 0x6504F4 (1 слот).
// От MovingItem напрямую, минуя MovingBox, строятся придорожные предметы без бокса
// (TrashItem), поэтому поле 0xDF0 и выше принадлежит наследникам.
// 0x6F6590 - блок счётчиков отрисовки кадра (44 dword до 0x6F6640); возвращает
// ячейку по её адресу в king.exe. Внутри блока - время отрисовки текущего и
// прошлого кадра
uint32* DrawStatCell(uint32 address);
extern double& gFrameDrawTime;     // 0x6F65D8
extern double& gFrameDrawTimePrev; // 0x6F65E0

class MovingItem : public NetItem, public SelfListItem {
public:
    // Значения mShapeKind
    enum : int32 {
        kShapeBall = 1,
        kShapeBox  = 2
    };

    // Биты mContactFlags и его копий mHadContact / mSyncedContactFlags
    enum : int32 {
        kContactHit         = 1, // под-шаг обработал столкновение
        kContactReceivedHit = 2, // удар принят от другого предмета
        kContactAnchor      = 4  // удар о гнущийся объект с якорем
    };

    // Биты mStepContactKinds: виды контактов, обработанных за шаг
    enum : int32 {
        kStepContactAny    = 1,
        kStepContactAnchor = 4,
        kStepContactItem   = 8,
        kStepContactWall   = 0x10
    };

    // Биты mBoxFlags
    enum : int32 {
        kBoxAutoDetail    = 1,    // детализация столкновений выбирается по дистанции до машины игрока
        kBoxSettleAtRest  = 2,    // остановившийся предмет сажается на опору и засыпает
        kBoxGuestCollides = 4,    // гость считает столкновения сам рядом с машинами зрителя
        kBoxRestHandling  = 8,    // обработка покоя и затухание скоростей в конце шага
        kBoxKeepTilt      = 0x100 // поза на опоре не выпрямляется
    };

    // Биты mStepFlags (флаги шага, которые RunSubSteps раздаёт слотам под-шага)
    enum : int32 {
        kStepHit          = 1,
        kStepDetailMedium = 2,
        kStepDetailFull   = 4,
        kStepNoRoughHit   = 8,
        // Предмет на дороге: пробы "obj" отсекаются плоскостью полосы
        kStepOnRoad = 0x10,
        // Зона бокового предела: пробы "obj" выше mRoadObjHeightLimit отсекаются
        kStepLateralLimit = 0x20,
        // Без sharp-узлов
        kStepNoSharp = 0x40,
        kStepCopter  = 0x100,
        // Отрезки проб от центра позы к точкам бокса, а не от позы к матрице шага
        kStepFromCenter = 0x200
    };

    // Подтип сетевого сообщения предмета (второе слово пакета после сетевого id)
    enum : int32 {
        kItemMsgHit            = 1,
        kItemMsgWake           = 3,
        kItemMsgSleep          = 4,
        kItemMsgVehiclePhysics = 5,
        kItemMsgVehicleImpacts = 7,
        kItemMsgVehicleClass   = 8,
        kItemMsgVehicleMember  = 9,
        kItemMsgVehicleWear    = 11,
        kItemMsgSignFall       = 12,
        kItemMsgClusterLod     = 13,
    };

    // Старшие биты mStepContactResult
    enum : int32 {
        kContactSoft           = 0x2000000,
        kContactKindA          = 0x4000000,
        kContactHasOwnerMatrix = 0x8000000
    };

    int32 mShapeKind {};      // 0x188 - = 2 (ставит ResetBoxState)
    float mMass {};           // 0x18C - масса (techData.mMass); makeVehI берёт её
                              //         и в гейт >= 2000, и множителем тензора
    float mRadius {};         // 0x190 - радиус узла: InitPhysics кладёт сюда аргумент,
                              //         SpreadMassBlock раздаёт его в четыре слота
                              //         блока состояния 0xCC8..0xCD4
    Vector3 mInertia;         // 0x194 - тензор инерции (диагональ)
    Vector3 mVelocity;        // 0x1A0 - линейная скорость
    Vector3 mAngularVelocity; // 0x1AC - угловая скорость
    // Скорости синхронизируются одной записью: mAngularVelocity идёт сразу за mVelocity
    static constexpr uint32 kVelocitySyncSize = 2 * sizeof(Vector3);
    Vector3 mAngularMomentum;      // 0x1B8 - момент импульса L (слот 34 считает
                                   //         mAngularVelocity = (R * L) / mInertia)
    Vector3 mPrevVelocity;         // 0x1C4 - копия mVelocity прошлого кадра (слот 13)
    Vector3 mPrevAngularMomentum;  // 0x1D0 - копия mAngularMomentum прошлого кадра (слот 13)
    Vector3 mDeltaVelocity;        // 0x1DC - init0 кладёт gZeroVector
    Vector3 mDeltaAngularVelocity; // 0x1E8 - init0 кладёт gZeroVector
    Matrix mPosMatrixA;            // 0x1F4 - матрица позы (основная)
    Matrix mPrevPosMatrix;         // 0x224 - копия mPosMatrixA прошлого кадра (слот 13)
    Matrix mPosMatrixInv;          // 0x254 - обратная к mPosMatrixA (считает слот 34)
    Matrix mPrevPosMatrixInv;      // 0x284 - копия mPosMatrixInv прошлого кадра (слот 13)
    Matrix mBodyMatrixInv;         // 0x2B4 - обратная матрица кузова
                                   //         (VehicleNodes::mCenterMassMatrixInv)
    Matrix mBodyMatrix;            // 0x2E4 - прямая к mBodyMatrixInv
    Vector3 mGravity;              // 0x314 - ускорение свободного падения (-9.8f * gWorldUp)
    BlockBase* mBlockA {};         // 0x320 - блок (комната) предмета, основной
    BlockBase* mPrevBlock {};      // 0x324 - копия mBlockA прошлого кадра (слот 13)
    float mNetTargetTime {};       // 0x328 - метка времени (init0: GetGameTickCount())
    Matrix mNetTargetPose;         // 0x330 - ctor: Identity
    // Сетевой предмет догоняет свою сетевую позу без столкновений
    bool mNetCatchUp = false;
    Vector3 mNetTargetVelocity;        // 0x360 - копия mVelocity (init0)
    Vector3 mNetTargetAngularVelocity; // 0x36C - копия mAngularVelocity (init0)
    float mSpeed {};                   // 0x378 - модуль |mVelocity|: пишет слот 36,
                                       //         MakeOut1 снимает копию в mBoxSpeed
    int32 mContactFlags {};            // 0x37C - InitFromTechData обнуляет
    int32 mHadContact {};              // 0x380 - ResetBoxState обнуляет
    int32 mSyncedContactFlags {};      // 0x384 - вторая запись, которую ctor регистрирует
                                       //         в списке SyncGame+0x206C (размер 4)
    float mLastContactTime {};         // 0x388 - метка времени (init0: GetGameTickCount() - 1000)
    ColPoint mLastContact;             // 0x390 - первый ColPoint ctor'а
    // 0x46C..0x48B - имя перехода между комнатами: приёмник FindRoomForSegment (strcpy
    // из ColPoint::mRoomTransition), читают слоты 15 и 16 - непустая строка означает
    // "отрезок упёрся в переход", и слот 16 отдаёт её в AttachToContainer как имя
    // модуля. init0 гасит только первый байт. Длина не проверяется: приёмник 32 байта,
    // источник - char[0x44], длинное имя перехода затирает mGroundProbePoint.
    char mRoomTransitionName[0x48C - 0x46C] {};
    // 0x48C и 0x498 - кэш пробы земли слота 55: init0 ставит обоим
    // mPosMatrixA.pos, поднятую на 1000 вдоль gWorldUp, а слот 55 при попадании
    // кладёт сюда точку и нормаль контакта (слот 30 пишет ту же пару из mLastContact).
    Vector3 mGroundProbePoint;  // 0x48C - точка контакта с опорой
    Vector3 mGroundProbeNormal; // 0x498 - нормаль опоры
    int32 mNetMessageId {};     // 0x4A4 - init0: копия NetItem::mNextSyncId; это же
                                //         значение уходит первым полем сетевого пакета
    int32 mSleepRequested {};   // 0x4A8 - InitFromTechData обнуляет
    int32 mBoxFlags {};         // 0x4AC - биты режимов (ClearBoxFlag снимает 1/2/4/8;
                                //         ResetBoxState ставит 1|8, init0 - 4)
    int32 mIsAwake {};          // 0x4B0 - init0 обнуляет
    int32 mIsViewerAttached {}; // 0x4B4 - ResetBoxState обнуляет
    // Якорь предмета, 0x4B8..0x583. 0x4B8 - тип якоря (также mAnchorHitType), по нему
    // switch в ProcessAnchorCollision; значения вне 1..6 - якоря нет
    enum : int32 {
        kAnchorNone = 0,
        // Гнущийся столб/знак: только поворот пространства
        kAnchorSign = 1,
        // Гнущийся генератор дерева: ветка уходит в ApplyTreeBend
        kAnchorTree = 2,
        // Колонка заправки: взрыв колонки, в ProcessAnchorCollision ведёт в общий выход
        kAnchorFuelPump = 3,
        // Светофор: при сломе гасится под-блок "TL_operative"
        kAnchorTrafficLight = 4,
        // Радар: гасится сам предмет по VR-id и под-блок "RadarHeadOn"
        kAnchorRadar = 5,
        // Фонарь: гасится BlockLamp::mEmitsLight и под-блоки "FonarHeadOn"
        kAnchorLamp = 6,
    };
    int32 mAnchorType {}; // 0x4B8
    // 0x4BC - узел якоря: BlockGenerator у типа 2 (второй аргумент
    // ApplyTreeBend), у остальных типов читаются mName, mParentBlock и ставится
    // флаг Hidden.
    BlockBase* mAnchorNode {}; // 0x4BC
    // 0x4C0 - пространство сцены, которое доворачивается при ударе; nullptr - якоря нет.
    BlockSpace* mAnchorSpace {}; // 0x4C0
    // 0x4C4 - точка приложения удара в системе mCollisionPoseInv.
    Vector3 mAnchorLocalPoint; // 0x4C4
    // 0x4D0..0x583 - две C-строки подряд (имена блоков; читают типы 4 и 6), а у типа 5
    // первые четыре байта того же окна читаются как int32 - id VR-модуля радара.
    char mAnchorNames[0x584 - 0x4D0] {};
    // 0x584 - тип якоря, зафиксированный первым ударом: ProcessAnchorCollision кладёт
    // сюда mAnchorType, если поле ещё нулевое. init0 обнуляет.
    int32 mAnchorHitType {}; // 0x584
    // 0x588 - накопленная доля повреждения якоря (0..1): максимум по всем ударам от
    // (клампленный импульс / порог).
    float mAnchorDamage {};         // 0x588
    int32 mIsHitStep {};            // 0x58C - init0 обнуляет
    float mRubberCollisionCoeff {}; // 0x590 - упругость удара (techData.mRubberCollisionCoeff)
    float mSlideCollisionCoeff {};  // 0x594 - скольжение при ударе; оба приходят
                                    //         аргументами ResetBoxState
    int32 mSubStepIndex {};         // 0x598 - счётчик под-шагов: слот 32 его
                                    //         инкрементит, слот 28 отдаёт наружу
                                    //         признак "!= 0"
    int32 mStepFlags {};            // 0x59C - копия аргумента-флагов шага (слот 24)
    int32 mAltSel {};               // 0x5A0 - 0 = основной набор позы/блока, иначе альтернативный
    float mStepRotationAngle {};    // 0x5A4 - |mStepRotation| на входе в шаг (слот 24)
    float mFrameDt {};              // 0x5A8 - dt кадра: слот 24 кладёт сюда
    float mRemainingDt {};          // 0x5AC   GetClampedFrameDt одной величиной в оба
    float mStepFraction {};         // 0x5B0 - множитель шага: слоты 24 и 27 кладут 1.0f,
                                    //         а слот 23 отдаёт его вторым аргументом в слот 30
    ColPoint mStepContact;          // 0x5B8 - второй ColPoint ctor'а
    // 0x688 - результат слота 17 (маска состояния контакта): слот 27 кладёт, слот 24
    // обнуляет в начале шага. Он же признак повторного входа "MI.restry": при непустом
    // слот 28 уходит в WriteLogError и не возвращается. Слот 23 по нему выбирает ветку
    // цикла, слот 31 тестирует бит kContactSoft.
    int32 mStepContactResult {};
    // 0x68C - "предмет лежит на почти горизонтальной опоре": слоты 24 и 25 обнуляют,
    // слот 30 ставит 1 при mLastContact.mHitNormal.z > 0.7 и снятом бите 4 у
    // mContactFlags. По нему слоты 26 и 29 переключаются на альтернативный набор
    // позы/dt (mPosMatrixAlt и mRemainingDt вместо mPrevPosMatrix и mFrameDt).
    int32 mIsOnSupport {};
    // 0x690 / 0x694 - пара слагаемых порога числа под-шагов: слот 32 продолжает цикл,
    // пока ++mSubStepIndex <= mSubStepBudget + mSubStepBonus.
    int32 mSubStepBudget {};
    int32 mSubStepBonus {};
    int32 mIsWithinBudget {};             // 0x698 - "под-шаги ещё не кончились": слот 25
                                          //         кладёт сюда (mSubStepIndex <= mSubStepBudget)
    Matrix mStepPose;                     // 0x6A0 - ctor: Identity
    Matrix mStepPoseInv;                  // 0x6D0 - ctor: Identity
    Matrix mPosMatrixAlt;                 // 0x700 - матрица позы (альтернативная)
    Matrix mPosMatrixAltInv;              // 0x730 - ctor: Identity
    Matrix mSubStepStartPose;             // 0x760 - ctor: Identity
    Vector3 mStepSaddlePoint;             // 0x7CC
    Vector3 mStepStartPos;                // 0x7D8
    Vector3 mPreCollisionVelocity;        // 0x7E4
    BlockBase* mBlockAlt {};              // 0x7F0 - блок (комната), альтернативный
    BlockBase* mSubStepStartBlock {};     // 0x7F4 - второй приёмник того же блока: слоты
                                          //         24 и 25 пишут в 0x7F0 и 0x7F4 одно
                                          //         значение (mPrevBlock) подряд
    Vector3 mSubStepAngularVelocities[5]; // 0x7F8 - пять векторов (ctor: нули)
    ColPoint mSubStepContacts[5];         // 0x838 - пять ColPoint (страйд 0xD0)
    float mLastItemHitTime {};            // 0xC48 - метка времени (init0: GetGameTickCount() - 1000)
    Vector3 mStepTranslation;             // 0xC4C - ctor и init0 кладут gZeroVector
    Vector3 mStepRotation;                // 0xC58 - ctor: нули
    Matrix mCollisionPose;                // 0xC64 - ctor: Identity
    Matrix mCollisionPoseInv;             // 0xC94 - ctor: Identity (кончается вплотную к блоку
                                          //         состояния на 0xCC4)
    // 0xCC4..0xD6B - сплошной блок физического состояния, который MakeOut1 и
    // SpreadMassBlock снимают с полей выше.
    float mBoxMass {};           // 0xCC4 - копия mMass
    float mBoxRadius {};         // 0xCC8 - = mRadius
    float mBoxHalfBase {};       // 0xCCC - = mRadius (на практике 0.5f)
    float mBoxHalfLenA {};       // 0xCD0 - = mRadius, затем InitFromTechData
    float mBoxHalfLenB {};       // 0xCD4   перезаписывает обе полудлиной габарита по X
    Vector3 mBoxInertia;         // 0xCD8 - вторая копия тензора инерции (makeVehI)
    Vector3 mBoxVelocity;        // 0xCE4 - копия mVelocity
    Vector3 mBoxAngularVelocity; // 0xCF0 - копия mAngularVelocity
    Vector3 mBoxAngularMomentum; // 0xCFC - копия mAngularMomentum
    Matrix mBoxPosMatrix;        // 0xD08 - копия mPosMatrixA
    Matrix mBoxPosMatrixInv;     // 0xD38 - копия mPosMatrixInv
    BlockBase* mBoxBlock {};     // 0xD68 - копия mBlockA; InitBoxStateBlock его не трогает
    Vector3 mBoxCenter;          // 0xD6C - центр сферы столкновения в системе кузова
    Vector3 mSaddlePointLocal;   // 0xD78 - копия первой седловой точки
    float mBoxSpeed {};          // 0xD84 - копия mSpeed (MakeOut1 и слот 36)
    int32 mStepContactKinds {};  // 0xD88 - слот 21 обнуляет; иных писателей нет
    // Узлы сносит деструктор: Remove и виртуальный deleting dtor.
    DoubleLinkedNode* mRegNodes[9] {}; // 0xD8C - узлы, зарегистрированные в списке
                                       //         SyncGame+0x206C; граница не проверяется
    int32 mRegNodeCount;               // 0xDB0
    // 0xDB4 / 0xDCC - параллельная пара на шесть слотов: соседние движущиеся предметы и
    // дистанции до них (init0 кладёт 1.0e7f = "нет контакта"). Умирающий предмет
    // вычищает ссылки на себя из этих слотов у всего реестра.
    MovingItem* mNeighbours[6] {}; // 0xDB4
    float mNeighbourDistSq[6] {};  // 0xDCC

    // Занулить окно якоря 0x4BC..0x583 целиком (init0 и оба слота 27).
    void ClearAnchorWindow() {
        mAnchorNode       = nullptr;
        mAnchorSpace      = nullptr;
        mAnchorLocalPoint = Vector3 {};
        for (uint32 i = 0; i < sizeof(mAnchorNames); ++i) {
            mAnchorNames[i] = 0;
        }
    }

    // 0x57CAF0 - базы NetItem и SelfListItem, единичные матрицы и ColPoint'ы,
    // инициализация физики и регистрация двух записей в списке SyncGame+0x206C.
    // Матрицы - const-ссылки: Vehicle::Vehicle передаёт временную boxMatrix прямо из
    // своего списка инициализации.
    MovingItem(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix& boxMatrix, const Matrix& pose, float nodeRadius, int32 unusedArg, const char* name, int32 mode);

    // 0x57CFE0 - гостевой конструктор: предмет, о рождении которого объявили извне.
    // База - гостевой NetItem, обе записи уходят в SyncGame::mNetSyncRegistry; на месте
    // name у хозяина здесь netId, который уезжает в NetItem::mNetId.
    MovingItem(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix& boxMatrix, const Matrix& pose, float nodeRadius, int32 unusedArg, int32 netId, int32 mode);

private:
    // Блок член-инициализации 0x194..0xCC4, общий для обоих конструкторов.
    void InitMembers();

    // Номер из AllocMovingPriority, деструктор возвращает его в пул
    int32 mMovingPriority {};

protected:
    // 0x58E790 ("testAM") - ассерт ортонормальности: каждая ось мирового базиса
    // прогоняется через четыре матрицы - аргумент m, mPrevPosMatrix, mPosMatrixA и
    // матрицу привязанного пространства, - и квадрат длины результата обязан лежать в
    // [0.99, 1.01]. Нарушение сбрасывает в warn.log 15 строк (время, позиция камеры,
    // все четыре матрицы) и уходит в WriteLogError. Хвост - Check_V(&m->pos, 15000.0f).
    // stepIndex только печатается. Вызыватели: InitPhysics, SetPlace и
    // MovingBox::MoveItem213 (отсюда protected).
    void TestAM(const Matrix* m, const char* context, int32 stepIndex);

private:
    // Диагностическая шапка "модель / масса / комната / позиция (+ камера)" для set_V и
    // set_iW; приёмник 300 байт.
    void FormatPoseInfo(char* dest);

public:
    // 0x57D410 - освобождение слота приоритета, снос зарегистрированных узлов и
    // вычистка ссылок на себя у всех предметов реестра. Тело лежит в MovingBox.cpp
    // вместе с хелперами реестра.
    ~MovingItem() override;

    // Невиртуальная физика уровня MovingItem: тела пишут только поля этого класса и
    // живут в MovingBox.cpp рядом с хелперами реестра.

    // 0x57CF40 - привести блок состояния бокса в исходное: четыре вектора в ноль, две
    // матрицы в Identity, центр и седловая в ноль. Масса, полуразмеры и mBoxBlock не
    // трогаются.
    void InitBoxStateBlock();

    // 0x57D7E0 ("_MovingItem::init0") - инициализация физического состояния бокса:
    // радиус узла в mRadius, стартовые коэффициенты удара, дефолтная гравитация, четыре
    // матрицы позы/кузова из пары {pose, boxMatrix}, зануление полусотни полей, три
    // виртуала (слоты 55, 13, 19) + SetMassAndInertia + SpreadMassBlock.
    void InitPhysics(float nodeRadius, const Matrix* boxMatrix, const Matrix* pose, BlockBase* poseRoot);

    // 0x57DCF0 - задать массу и тензор инерции: гравитация -9.8f * gWorldUp, зануление
    // трёх векторов, масса/инерция из аргументов, Identity в обе матрицы кузова, затем
    // раздача блока 0xCC4.
    void SetMassAndInertia(float mass, float ix, float iy, float iz);

    // 0x57DFB0 - раздать в пять float'ов приёмника массу и четыре копии mRadius, затем
    // MakeOut1. Приёмник всегда this+0xCC4.
    void SpreadMassBlock(float* dest);

    // 0x57DFF0 ("make_out#1") - снимок позы, скоростей и блока в блок состояния бокса
    // 0xCC4..0xD6B.
    void MakeOut1();

    // 0x57DE40 - обратная матрица позы активного набора: при mAltSel == 0 это
    // mPosMatrixInv, иначе mPosMatrixAltInv.
    Matrix GetPoseInverse();

    // 0x57DE10 - матрица позы активного набора: при mAltSel == 0 это mPosMatrixA, иначе
    // mPosMatrixAlt.
    Matrix GetPosMatrix();

    // 0x57DE70 - блок (комната) активного набора: при mAltSel == 0 это mBlockA, иначе
    // mBlockAlt.
    BlockBase* GetBlock();

    // 0x57DEF0 / 0x57DF10 - снимок прошлого кадра: матрица позы (mPrevPosMatrix) и
    // обратная к ней (mPrevPosMatrixInv).
    Matrix GetPrevPosMatrix();
    Matrix GetPrevPosMatrixInverse();
    // 0x581790 - угловая скорость прошлого кадра:
    // L прошлого кадра (mPrevAngularMomentum), повёрнутый обратной позой прошлого кадра
    // (mPrevPosMatrixInv), поделённый на тензор инерции.
    Vector3 GetPrevAngularVelocity();

    // 0x57DE90 - матрица привязанного пространства собственного блока (BlockAnmObj::mSpace).
    Matrix GetAttachSpaceMatrix();

    // 0x581830 - взвести биты события и отметить время:
    // mContactFlags |= bits; mLastContactTime = GetGameTickCount().
    void SetEventFlags(int32 bits);

    // Контактная тень предмета в список теней кадра
    virtual void BuildContactShadow(const Vector3& cameraPos) { (void)cameraPos; }
    // Тени всех предметов реестра, стоящих в сцене
    static void BuildContactShadows(const Vector3& cameraPos);
    // Состояние экземпляра модели по состоянию предмета; раз на кадр, до обходов отрисовки
    virtual void UpdateModelState() {}
    static void UpdateModelStates();

    // Статика реестра движущихся предметов; тела в MovingBox.cpp.

    // 0x57C930 - найти предмет в реестре gMovingBoxRegistry. Возврат - тот же указатель,
    // если он в реестре, иначе nullptr.
    static MovingItem* FindInRegistry(MovingItem* item);

    // 0x57C960 - тот же поиск с гейтом на nullptr.
    static MovingItem* ValidateRegistryPtr(MovingItem* item);

    // Последний контакт mLastContact - с другим движущимся предметом реестра.
    bool HasItemContact();
    // То же, и нормаль контакта не опорная (не сверху и не снизу).
    bool HasLateralItemContact();
    // Убрать из mStepTranslation ход внутрь соседей, задетых под-шагами этого шага.
    void ExcludeStepIntoItemContacts();
    // Точка, к которой прикладывается гладкий удар о мир по mLastContact.
    Vector3 WallResponsePoint() const;

    // Предмет стоит на колёсах с подвеской (машина под Car_V): опору держат колёса.
    void SetOnWheelSuspension(bool value) { mOnWheelSuspension = value; }
    bool IsOnWheelSuspension() const { return mOnWheelSuspension; }

private:
    bool mOnWheelSuspension = false;

public:
    // 0x57C980 - раздать сетевые id сессии: gInetMsgIdBase = netIdBase, обнулить
    // gMovingNetMsgCounter и поставить gTreeBoxFactory = CreateHostTreeBox.
    static void InitNetIds(int16 netIdBase);

    // 0x57CA00 - сброс реестра на конец сессии: карта занятых слотов приоритета (0x12C)
    // в ноль, голова реестра в ноль, счётчик приоритета в 0x64.
    static void ResetRegistry();

    // Перед удалением модуля: предметы реестра, чей блок уже висит в другом модуле, а комнаты
    // физики (mBlockA, mPrevBlock, mBoxBlock) ещё в удаляемом, переносятся в комнату своего блока.
    static void MoveRoomsOutOfModule(const GameModule* module);
    // Перед удалением модуля: предметы, чей блок висит в нём, а запись реестра числится за другим модулем,
    // записываются за удаляемым и выгружаются вместе с ним.
    static void MoveRecordsToModule(const GameModule* module, ModuleRegistry* registry);

    // Виртуалы. Порядок объявления = порядок слотов: MSVC дописывает новые виртуалы в
    // таблицу первой базы, поэтому Task-сторона получается [0..7 Task] [8 TaskTouch]
    // [9 ItemBase] [10,11 ItemNode] [12..55 здесь].

    // Слот 5, 0x580D50. Пер-кадровый тик предмета: при взведённой паре
    // mSleepRequested/mContactFlags объявляет о себе слотом 51 и засыпает, иначе
    // зануляет mDeltaVelocity/mDeltaAngularVelocity/mContactFlags, дёргает слот 19 и
    // держит задачу активной. Хвост под gPrintSlave - диагностика "run" + две матрицы в
    // warn-лог.
    void OnPhysics() override;

    // Блочный слот 12, 0x57D500. Хвост под gConfBolvanShow > 1 - отладочный прицел (ini
    // "bolvan_show" даёт 0/1, значения 2/3 ставит Viewer::ProcessPlayerInput с клавиатуры).
    int Render(int renderFlags, Renderer* renderer) override;
    void Collect(int renderFlags, RenderCollector& collector) override;
    void RenderOverlay(Renderer* renderer) override;
    // Отладочный оверлей включён: метки gConfBolvanShow, журнал gPrintSlave
    virtual bool HasDebugOverlay() const;
    // Отладочные метки gConfBolvanShow поверх кадра
    virtual void DrawDebugMarkers(Renderer* renderer);
    // Позиция модели в warn-лог при отрисовке (gPrintSlave)
    void LogShow();

    // Слот 12, 0x57E0C0. Запрос коллизии отрезком "поза прошлого кадра -> поза текущая"
    // по блоку прошлого кадра (mPrevBlock): ColPoint с радиусом mRadius и обратной
    // ссылкой на себя, слот 13 блока с colFlags = kColQueryGeometry | kColQuerySweep; по
    // битам результата либо ставит задачу на удаление, либо возвращает точку и
    // нормаль из системы попавшего блока в систему запроса.
    virtual int TraceMoveSegment(ColPoint* ctx);
    // Слот 13, 0x57DF30. Снимок "предыдущего" состояния кадра: mPosMatrixA,
    // mPosMatrixInv, mVelocity, mAngularMomentum, mBlockA -> их mPrev*-копии.
    virtual void SavePrevState();
    // Слот 14, 0x580C60 ("_MovingItem::make_new_Pos"). mVelocity += dt*mGravity, затем
    // mStepTranslation = dt*mVelocity и mStepRotation = dt*mAngularVelocity, финиш -
    // Check_V_len(&mVelocity, ..., 150.0f). Возврат не используется.
    virtual int MakeNewPos();
    // Слот 15, 0x580F70. Досадить предмет в комнату по отрезку: mBodyMatrixInv *
    // mPosMatrixA -> FindRoomForSegment, при промахе Destroy, затем слот 16. Возврат
    // пробрасывает SetPoseSafe.
    virtual int PlaceInRoom();
    // Слот 16, 0x580F00 ("set_place#1"). Принять новую матрицу места: TestAM, дальше
    // ветка по строке mRoomTransitionName либо BlockSpace::MultiplyMatrix; room уходит в
    // ItemBase::mRootBlock.
    virtual int SetPlace(Matrix* m, BlockBase* room);
    // Слот 17, 0x585CB0 - диспетчер веток разрешения контакта. Вызыватель - слот 27:
    // &mStepPose, &mStepFraction, локальная проекция контакта и &mStepContact;
    // проекцию он не читает.
    virtual int ResolveContact(Matrix* stepMatrix, float* fraction, float* projection, ColPoint* col, int32 flags);
    // Слот 18, 0x52D990 - копия src в результат; stepPoseInv/hitNormal/hitPoint
    // база не читает.
    virtual Matrix FitPoseToContact(const Matrix* src, const Matrix* stepPoseInv, const Vector3* hitNormal, const Vector3* hitPoint);
    // Слот 19, 0x587A50. Отсортированный топ-6 ближайших соседей реестра в
    // mNeighbours/mNeighbourDistSq (стартовая дистанция 100000.0f); исключается только
    // сам предмет.
    virtual void UpdateNeighbours();
    // Слот 20, 0x581B20. Гейт шага: слот 21 -> слот 23, ветка по NetItem::mIsGuest
    // (слот 35 либо слот 22), зануляет mDeltaVelocity/mDeltaAngularVelocity. Второй
    // аргумент - сырые 4 байта: слот 21 пишет в него биты, слот 22 получает их как float
    // (и не читает).
    virtual int RunStep(int32 dtBits, int32 flags);
    // Слот 21, 0x581C00. mStepContactKinds = 0, mHadContact = mContactFlags,
    // mContactFlags &= ~5, возврат 1.
    virtual int PrepareStep(int32 dtBits, int32* flags);
    // Слот 22, 0x581C30 ("MItem::Move_3"). Затухание |V| и |W| через pow(0.97, 2*dt) с
    // записью слотами 36/37, финиш - слот 35. dt берётся из GetClampedFrameDt, аргумент
    // не читается.
    virtual int Move3(float dt);
    // Слот 23, 0x5842A0. Драйвер под-шагов: слот 24, затем цикл {25, 26(1.0f), 27, далее
    // по mStepContactResult: либо 28, либо 30/31/32}, на выходе слот 33; в конце
    // mAltSel = 0. Возврат - out-слот, который заполняют слоты 24/25/28/33.
    virtual int RunSubSteps(int32 flags);
    // Слот 24, 0x5820C0. "Начать шаг": *out = 0, гейт по mIsHitStep, |mStepRotation| ->
    // mStepRotationAngle, GetClampedFrameDt -> mFrameDt/mRemainingDt, выбор качества по
    // порогам, снимок матриц прошлого кадра в матрицы шага, зануление
    // mPreCollisionVelocity/mSubStepAngularVelocities и точек/нормалей mSubStepContacts.
    virtual int BeginStep(int32 flags, int32* out);
    // Слот 25, 0x5823E0. "Закончить шаг": *out = 0, mIsWithinBudget, копия
    // mPosMatrixAlt -> mSubStepStartPose, перенос mSaddlePointLocal матрицей mStepPose
    // (полный трансформ) в mStepSaddlePoint и копия mStepPose.pos в mStepStartPos.
    virtual void EndStep(int32* out);
    // Слот 26, 0x582520 ("MoveItem_2_1_set_newM#1"). Матрица шага: трансляция V*dt и
    // поворот вокруг mStepRotation на mStepRotationAngle*mStepFraction -> mStepPose,
    // обратная -> mStepPoseInv, финиш - Check_V_len(15000.0f). dt кладётся в
    // mStepFraction, и угол читает множитель из поля. При mIsOnSupport шаг
    // пристраивается к mPosMatrixAlt, иначе к mPrevPosMatrix.
    virtual void SetNewM(float dt);
    // Слот 27, 0x582740 ("MoveItem_2_1_3"). Доводка позиции шага до точки касания вдоль
    // нормали контакта mStepContact и сброс окна якоря; финиш - Check_V_len и слот 17,
    // чей результат уезжает в mStepContactResult.
    virtual void MoveItem213(int32 flags);
    // Слот 28, 0x5828A0 ("_MovingItem::MoveItem_2_2"). *out = (mSubStepIndex != 0); при
    // непустом mStepContactResult - WriteLogError и без возврата.
    virtual int MoveItem22(int32* out);
    // Слот 29, 0x583CC0. mStepRotation = mAngularVelocity * speed, mStepRotationAngle =
    // |mStepRotation|, mStepTranslation = mVelocity * speed; speed - mRemainingDt либо
    // mFrameDt по mIsOnSupport.
    virtual void ComputeStepDelta();
    // Слот 30, 0x582BB0 ("Item::MoveItem_2_3"). Главный шаг интегрирования: матрица
    // позы, коллизия (слот 55), нормализация, диагностика, разбор упора, финиш слотами
    // 36/37.
    virtual void MoveItem23(int32 flags, float dt);
    // Слот 31, 0x583BB0. Импульс за под-шаг (mVelocity - mPreCollisionVelocity) * mMass,
    // затем слоты 41 и 29.
    virtual void ApplySubStepImpulse(int32 flags);
    // Слот 32, 0x583FB0. Продолжение цикла под-шагов: ++mSubStepIndex <= mSubStepBudget
    // + mSubStepBonus (знаковое сравнение, возврат 0/1).
    virtual int StepContinues();
    // Слот 33, 0x583FE0. Завершение шага: при исчерпанном бюджете под-шагов поза
    // откатывается на mPrevPosMatrix и *out = 1; иначе FindRoomForSegment -> mBlockA
    // (при промахе Destroy), mSpeed = |V| и поза = mStepPose. Далее mPosMatrixInv =
    // обратная, mAngularVelocity = (mPosMatrixInv * mAngularMomentum) / mInertia с двумя
    // клампами длины (> 35 -> ровно 20; > 5 -> 5 + половина избытка), при сработавшем
    // клампе - пересбор mAngularMomentum, затем слот 38, зануление
    // mDeltaVelocity/mDeltaAngularVelocity/mIsHitStep и MakeOut1. *out пишется только в
    // первой ветке. Порядок слагаемых в произведении здесь другой, чем у слота 34.
    virtual void FinishStep(int32* out);
    // Слот 34, 0x580FE0 ("set_Pos"). Принять комнату и позу: ортонормировать матрицу,
    // mPosMatrixInv = обратная, mAngularVelocity = (mPosMatrixInv * mAngularMomentum) /
    // mInertia, обновить копии в блоке состояния бокса.
    virtual void SetPos(void* room, const Matrix* pose);
    // Слот 35, 0x5811B0 - принять позу с санитарной проверкой высоты.
    virtual int32 SetPoseSafe(void* room, Matrix* pose);
    // Слот 36, 0x581220 ("_MovingItem::set_V"). Принять линейную скорость с валидацией
    // Check_V_len(150.0f); context - строка диагностики (nullptr допустим). Хвостом
    // mSpeed = mBoxSpeed = |mVelocity|.
    virtual void SetV(const Vector3* v, const char* context);
    // Слот 37, 0x5813B0 ("_MovingItem::set_iW"). Угловая скорость с трёхступенчатой
    // санацией: Check_V(10.0f) чист - просто присвоить; иначе Check_V(10000.0f) чист -
    // принять направление длиной 10.0f; иначе только запись в лог, поле не меняется.
    // Хвост: mAngularMomentum = mPosMatrixA * (mAngularVelocity .* mInertia) и копии в
    // блок состояния бокса. В формате лога два %s на три аргумента: строка позы в
    // сообщение не попадает.
    virtual void SetIW(const Vector3* w, const char* context);
    // Слот 38, 0x581650 ("_MovingItem::set_wMP"). Принять момент импульса:
    // mAngularMomentum = *w, mAngularVelocity = (mPosMatrixInv * mAngularMomentum) /
    // mInertia, Check_V_len(50.0f), копии в блок состояния бокса. В формате лога "/n"
    // вместо перевода строки и один %s на два аргумента.
    virtual void SetWMP(const Vector3* w, const char* context);
    // Слот 39, 0x52B640 - сеттер mIsViewerAttached.
    virtual void SetViewerAttachedFlag(int32 v);
    // Слот 40, 0x5E1690 - уведомление о контакте (mLastContact либо mStepContact). У
    // базы пустое тело.
    virtual void OnContact(ColPoint* contact);

    // 0x586D80 ("Item::slave_run") - шаг предмета, чьё состояние приходит по сети
    // (mIsGuest != 0): поза следует за пространством блока, у соседей плавно
    // подтягивается к сетевой цели mNetTargetPose.
    void SlaveRun();
    // 0x5867C0 - доводка сетевого предмета (mIsGuest != 0) после приёма событий кадра:
    // при воспроизведении записи либо сдвиге позы больше 0.01 запоминает сетевую цель
    // mNetTargetPose, время и скорости, затем перевзводит скорости слотами 36/37 и при
    // mContactFlags/mHadContact - досадку в комнату (слот 15). Вызыватель -
    // TheGame::UpdateForegroundStage.
    void RunAfterSRMIEvents();
    // Слот 41, 0x5C3910 - у базы пустое тело.
    virtual void ApplyImpulse(Vector3* dir, Vector3* impulse);
    // Слот 42, 0x586450 ("_MovingBox::receiveHit#2/#3"). Приём удара в полной форме
    // (скорости приходят снаружи): будит задачу и объявляет о себе слотом 52,
    // подбрасывает предмет вверх на |velocity|*0.2 + 0.05, взводит бит 2 в
    // mContactFlags, пишет точку и обратную нормаль контакта в mLastContact, принимает
    // скорости слотами 36/37, масштабирует их на force в mStepTranslation/mStepRotation
    // и финиширует слотами 20 и 40. poseMatrix не читается (отправитель кладёт туда
    // Matrix*). От короткой формы отличается: подброс не клампится, mHadContact не
    // пишется, mLastItemHitTime ставится после слота 40.
    virtual void ReceiveHit(ColPoint* col, MovingItem* other, float force, Matrix* poseMatrix, Vector3* velocity, Vector3* angVelocity);
    // Слот 43, 0x5861C0 ("_MovingBox::receiveHit #1"). Короткая форма приёма удара
    // (скорости предмет считает сам): подброс вверх клампится на 0.5, а между записью
    // контакта и масштабированием скоростей стоит слот 41 с импульсом
    // (mVelocity - mPrevVelocity) * mMass.
    virtual void ReceiveHitLocal(ColPoint* col, MovingItem* other, float force);
    // Слот 44, 0x585F50. Сетевой приёмник удара: разбирает пакет в локальный ColPoint,
    // матрицу позы и два вектора, ищет отправителя в gMovingBoxRegistry по msg[0] и
    // зовёт слот 42.
    virtual void OnNetHit(void* msg);
    // Слот 45, 0x586670. Если у соседа mIsGuest == 0 - зовёт его слот 48, передавая себя
    // первым аргументом.
    virtual void NotifyItem(MovingItem* other, int32 param);
    // Слот 46, 0x5866B0. Рассылка блока 0x10 байт всем игрокам: {2, kind, netId, param}
    // - netId на +8, тогда как приёмник ProcessMovingItemNetMessage ищет предмет по
    // payload[+0]. Такой пакет до предмета не доходит.
    virtual void SendNetNotify(int32 kind, int32 param);
    // Слот 47, 0x586760. По msg[+8] ищет узел в реестре и зовёт свой слот 48 с найденным
    // узлом и msg[+0xC]. По сети недостижим: пакеты SendNetNotify теряются, а слот 49 этот
    // подтип не диспатчит.
    virtual void OnNetNotify(void* msg);
    // Слот 48, 0x5866A0 - пустое тело.
    virtual void OnNotify(MovingItem* sender, int32 param);
    // Слот 49, 0x586C60. Сверяет netId (расхождение только пишется в лог), switch по
    // типу: 1 -> слот 44, 3 -> слот 54, 4 -> слот 53, 12 -> ReceiveSignFall. Возврат 1 -
    // сообщение обработано, 0 - нет.
    virtual int ReceiveNetMessage(void* msg);
    // 0x586BC0 - принять матрицу пространства-знака из сетевого пакета (имя блока +
    // матрица за его нулём).
    void ReceiveSignFall(const char* data);
    // Слот 50, 0x585D20. "Нанести удар другому": если цель считает свою физику сама
    // (mIsGuest == 0), её вектор шага масштабируется на force и дальше идёт слот 43;
    // иначе состояние удара уезжает в сеть записью 0x128 (MovingItemHitRecord); приёмник
    // - слот 44, читает ту же запись со сдвигом 8.
    virtual void SendHit(MovingItem* target, ColPoint* col, float force);
    // Слот 51, 0x586100. При mIsGuest != 0 ничего не делает; иначе шлёт блок 8 байт
    // {mNetMessageId, 4} (приёмник - слот 53).
    virtual void SendNetSleep();
    // Слот 52, 0x586060. Шлёт блок 8 байт {mNetMessageId, 3} (приёмник - слот 54).
    virtual void SendNetWake();
    // Слоты 53 и 54, 0x5861A0 - одно тело: пробуждение задачи под гейтом mIsAwake.
    // Слотов два, потому что слот 49 диспатчит на них разные типы сообщений.
    virtual void OnNetSleep();
    virtual void OnNetWake();
    // Слот 55, 0x5828E0. Вертикальная проба земли под предметом с кэшем: если точка
    // прошлого контакта mGroundProbePoint ещё близка к текущей позиции - отдаёт прошлую
    // нормаль, иначе трассирует отрезки вниз и при попадании обновляет обе ячейки.
    // Возврат - нормаль опоры.
    virtual Vector3 ProbeGroundBelow();

    // 0x587BE0 - вычистить ссылки на умирающий предмет dying из шести контактных
    // слотов mNeighbours этого предмета.
    void ClearBoxReference(MovingItem* dying);
    // 0x587DB0 - отметить попадание в sharp-узел.
    int32 MarkSharpNodeHit(int32 idLow, int32 idHigh, int32 mode, BlockSpace* space, BlockCollisionShape* node, const Vector3* contactPoint, const int32* valuesTail);

    // 0x588020 ("AnmCol") - реакция заякоренного объекта сцены на удар по mAnchorType.
    // При ненулевом возврате "гладкий" удар о стену не зовётся; 1 отдаётся, только когда
    // объект сломан и импульс превысил порог слома.
    int32 ProcessAnchorCollision();
    // 0x586AD0 - разослать всем игрокам блок {netId, 12, имя\0, матрица 0x30}.
    void SendSignFallNetMessage(const char* name, const Matrix* pose);
};

// 0x586D20 - третий обработчик цепочки слота 53 TheGame::ProcessNetMessage: пакеты с
// msgId == gInetMsgIdBase раздаются движущимся предметам по первому dword payload'а
// (поиск по реестру, доставка - слот 49). Возврат: 1 - предмет найден, 0 - иначе.
int32 ProcessMovingItemNetMessage(int32 msgId, char* data);

// 0x4E7208 - проба отрезком: при radius > 0 заметаемой сферой по дороге, затем по
// статике "obj"; иначе сегментом по дороге, затем по "obj". Возврат - результат
// первого попавшего запроса либо последнего.
int32 ProbeSegmentOrSweep(BlockBase* root, MovingItem* owner, float radius, const Vector3* from, const Vector3* to, ColPoint* out);

// 0x5E1940 - матрица пространства, только если блок - пространство; иначе буфер не
// трогается.
void SpaceGetMatrixIfSpace(BlockSpace* space, Matrix* out);

// Три ветки слота 17 - свободные функции с self-параметром; возврат - маска.
// 0x584340 - ветка "бит 4". Сегментный запрос коллизии от позы центра
// масс к её новому положению; при попадании масштабирует долю шага
// (*fraction *= sqrt(|до контакта|^2 / |весь отрезок|^2), кламп на 1.0) и кладёт в
// *projection проекцию (точка контакта - конец отрезка) на нормаль контакта.
// Возврат: 1 - контакт, 2 - вырожденный отрезок (*fraction = 0), 0 - контакта нет.
int MovingItemResolvePointContact(MovingItem* self, Matrix* stepMatrix, float* fraction, float* projection, ColPoint* col);
// 0x585520 - ветка "бит 2"; общая для предмета и бокса. Четыре пробы по очереди
// (сферой по дорожной коллизии, по соседним движущимся предметам, сферой второго
// радиуса по статике "obj", затем sharp-узлы) - первая сработавшая даёт код 1/2/3/4.
int MovingItemResolveSegmentContact(MovingItem* self, Matrix* stepMatrix, float* fraction, float* projection, ColPoint* col, int32 flags);
// 0x58B0C0 - ветка по умолчанию у бокса (ни бита 4, ни бита 2). Три прохода-сборщика
// в общий ContactCollector, выбор ближайшего контакта и заполнение ColPoint. Возврат -
// маска 3/8/4 плюс биты 0x2000000/0x4000000/0x8000000.
int MovingBoxResolveContactFull(MovingItem* self, Matrix* stepMatrix, float* fraction, float* projection, ColPoint* col, int32 flags);
// 0x5850D0 - проба sharp-узлов комнаты (столбы/деревья) на пути шага: запрос вокруг
// мирового центра бокса, затем по каждой вершине полилинии - тест "внутри радиуса
// шага" и запись контакта в out. Зовут и бокс, и база. Возврат: сумма результатов
// проб; если хоть одна вершина ушла в MarkSharpNodeHit - та же сумма со знаком минус.
int MovingItemResolveSharpContacts(MovingItem* self, Matrix* stepMatrix, ContactCollector* out);
// 0x4E539C - сегментный запрос на блоке (слот 13, colFlags = kColQueryGeometry, радиус 0); пустой блок - 0.
int32 QuerySegmentOnBlock(BlockBase* block, const Vector3* from, const Vector3* to, ColPoint* q);
// 0x4E6618 - сегментный запрос от предмета owner (слот 13, colFlags = kColQueryGeometry); 1 - попадание.
int32 QueryItemSegmentContact(MovingItem* owner, BlockBase* room, const Vector3* from, const Vector3* to, ColPoint* col);
// 0x584BF0 ("try_SharpSphere_col_Node_arr") - контакт с узлом-сферой в сборщик out;
// mode - множитель признака попадания в mOwner.
int32 AddSharpContactSphere(const Vector3* world, const Vector3* local, float radius, ContactCollector* out, MovingItem* self, int32 mode);

// 0x6F655C - голова реестра-списка движущихся предметов.
extern ListItem* gMovingBoxRegistry;
