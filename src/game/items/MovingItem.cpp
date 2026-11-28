#include "game/items/MovingItem.h"

#include "core/GameApp.h"      // gPrintSlave - гейт диагностики Process
#include "core/GameClock.h"
#include "core/GameHeap.h"     // gPoolFreeLists - emptyString в set_V
#include "core/Log.h"          // WriteLogError, WriteWarnLog
#include "core/SelfListItem.h" // звено реестра движущихся предметов
#include "core/TruckConfig.h"
#include "game/ai/Player.h"
#include "game/blocks/BlockContainer.h"                // полный тип для static_cast корня отрезка
#include "game/blocks/BlockRoom.h"                     // возврат FindRoomForSegment
#include "game/blocks/BlockSpace.h"                    // привязанное пространство
#include "game/blocks/collision/BlockCollisionShape.h" // sharp-узлы комнаты (ResolveSharpContacts)
#include "game/core/TheGame.h"                         // полный тип: SyncGame::SendMsgToAllPlayers
#include "game/effects/blasts/TaskBlowBenzo.h"
#include "game/items/ContactCollector.h"               // стековый сборщик контактов веток слота 17
#include "game/items/ItemWallCollision.h"
#include "game/items/ItemWallSettings.h"
#include "game/items/MovingBox.h"     // ResolveRoomForBoxSegment
#include "game/items/VrItems.h"
#include "game/tasks/viewer/Viewer.h" // gViewerInstance - гейт диагностики set_V
#include "game/vehicle/PhysicsSettings.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h" // gViewProvider - адресат рассылок
#include "game/vehicle/VehicleList.h"
#include "game/vehicle/carv/Car_V.h"     // Check_V / Check_V_len (валидаторы длины)
#include "game/vrstate/ModuleRegistry.h"
#include "game/vrstate/VrStateObj.h"
#include "game/world/CollisionQuery.h" // FindRoomForSegment
#include "game/world/SharpNodeQuery.h" // QuerySharpNodesNear / DecodeSharpNode
#include "graphics/GfxSurface.h"
#include "graphics/Renderer.h"
#include "math/BoundSphere.h" // payload сферы ShapeData::mType == 1
#include "math/EngineAxes.h"
#include "math/dVector3.h"
#include "net/InetMessage.h" // gInetMsgIdBase - ключ ProcessMovingItemNetMessage
#include "ui/menu/MenuControls.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iterator>

// 0x6F65D8 / 0x6F65E0 - пара покадровых накопителей времени отрисовки (текущий кадр
// и "прошлый"), их сбрасывает ResetDrawStats. Слот 24 сравнивает с ними половину и
// три десятых dt кадра и по результату режет число под-шагов физики. ResetDrawStats
// переносит "прошлый кадр" до memset обеих ячеек, поэтому gFrameDrawTimePrev всегда 0.
alignas(8) static uint32 sDrawStats[44] = {}; // 0x6F6590

uint32* DrawStatCell(uint32 address) {
    return &sDrawStats[(address - 0x6F6590) / 4];
}

double& gFrameDrawTime     = *reinterpret_cast<double*>(DrawStatCell(0x6F65D8));
double& gFrameDrawTimePrev = *reinterpret_cast<double*>(DrawStatCell(0x6F65E0));

namespace {

// 0x67D110 - стартовый бюджет под-шагов физики.
const int32 gPhysSubStepBudget = 4;

// Наименьшая длина касательной части нормали, при которой нижнее тело стопки уходит вбок
constexpr float kPairPushMinSide = 0.1f;

// 0x6F6560 - второе слагаемое порога под-шагов; писателей нет.
const int32 gPhysSubStepBonus = 0;

// Нормаль контакта с |z| выше - опора сверху или снизу, а не боковое касание.
const float kSupportNormalZ = 0.6f;

// Удар по предмету, которым правит другая станция. Раскладка - сетевой формат:
// на месте запроса коллизии отправителя лежат 0xD0 байт, из которых приёмник
// берёт только точку и нормаль контакта.
struct MovingItemHitBody {
    int32 mSenderNetId;
    uint8 mColHead[0x34];
    Vector3 mHitPoint;
    Vector3 mHitNormal;
    uint8 mColTail[0x84];
    float mForce;
    Matrix mPose; // поза цели
    Vector3 mVelocity;
    Vector3 mAngularVelocity;
};

struct MovingItemHitRecord {
    int32 mTargetNetId;
    int32 mSubType;
    MovingItemHitBody mBody;
};

static_assert(sizeof(MovingItemHitBody) == 0x120);
static_assert(sizeof(MovingItemHitRecord) == 0x128);

} // namespace

// 0x5E1940
void SpaceGetMatrixIfSpace(BlockSpace* space, Matrix* out) {
    if (space->mType == BlockType::Space) {
        space->GetMatrix(*out);
    }
}

// 0x57DE40
Matrix MovingItem::GetPoseInverse() {
    if (mAltSel == 0) {
        return mPosMatrixInv;
    }
    return mPosMatrixAltInv;
}

// 0x57DE10
Matrix MovingItem::GetPosMatrix() {
    if (mAltSel == 0) {
        return mPosMatrixA;
    }
    return mPosMatrixAlt;
}

// 0x57DE70
BlockBase* MovingItem::GetBlock() {
    if (mAltSel == 0) {
        return mBlockA;
    }
    return mBlockAlt;
}

// 0x57DEF0 / 0x57DF10
Matrix MovingItem::GetPrevPosMatrix() {
    return mPrevPosMatrix;
}

Matrix MovingItem::GetPrevPosMatrixInverse() {
    return mPrevPosMatrixInv;
}

// 0x581790. Поворот во float, затем деление на тензор инерции.
Vector3 MovingItem::GetPrevAngularVelocity() {
    return mPrevPosMatrixInv.TransformDir(mPrevAngularMomentum) / mInertia;
}

// 0x57DE90. mSpace подобъекта блока не проверяется на nullptr.
Matrix MovingItem::GetAttachSpaceMatrix() {
    Matrix local;
    BlockSpace* const space = static_cast<BlockAnmObj*>(this)->mSpace;
    // Сырая копия BlockSpace::mMatrix без ветки по режиму mMode.
    space->CopyMatrix(&local);
    return local;
}

// 0x581830. Биты взводятся до вызова часов.
void MovingItem::SetEventFlags(int32 bits) {
    mContactFlags |= bits;
    mLastContactTime = (float)GetGameTickCount();
}

// 0x58E790 ("testAM"). Ось, повёрнутая аргументом, считается в double, остальные три
// вектора и их квадраты длины роняются во float; порядок слагаемых и группировка
// квадратов у каждой матрицы свои - числа должны совпадать с оригиналом. Верхний
// порог - упорядоченное > 1.01, нижний - !(x >= 0.99), который ловит и NaN.
// Буфер времени и буфер строки "up" - одна ячейка.
void MovingItem::TestAM(const Matrix* m, const char* context, int32 stepIndex) {
    Matrix placeNode;
    // Сырая копия пространства привязанного блока, без ветки по режиму. Ни блок, ни
    // пространство не проверяются на nullptr.
    static_cast<BlockAnmObj*>(mAttachBlock)->mSpace->CopyMatrix(&placeNode);

    char str[500];
    // В цикле - строка времени, в хвостовом блоке - строка "up" проверяемой матрицы.
    char dest[100];

    for (int32 i = 0; i < 3; ++i) {
        // Ось мирового базиса по номеру прохода.
        Vector3 axis {};
        if (i == 0) {
            axis = gWorldRight;
        } else if (i == 1) {
            axis = gWorldFront;
        } else if (i == 2) {
            axis = gWorldUp;
        }

        // Квадраты длин оси, повёрнутой проверяемой матрицей, позой прошлого
        // кадра, текущей позой и матрицей привязанного пространства.
        const double lenTest = m->TransformDir(axis).LengthSq();
        const float lenPrev  = (float)mPrevPosMatrix.TransformDir(axis).LengthSq();
        const float lenPose  = (float)mPosMatrixA.TransformDir(axis).LengthSq();
        const float lenSpace = (float)placeNode.TransformDir(axis).LengthSq();

        // Пороги - double 1.01 и 0.99.
        const bool bad = lenTest > 1.01 || !(lenTest >= 0.99) || lenPrev > 1.01 || !(lenPrev >= 0.99) || lenPose > 1.01 || !(lenPose >= 0.99) || lenSpace > 1.01 || !(lenSpace >= 0.99);
        if (!bad) {
            continue;
        }

        // Имя блока-модели привязанного узла и имя комнаты предмета.
        const char* const modelName = static_cast<BlockAnmObj*>(mAttachBlock)->mModel->mName;

        OpenWarnLog();
        GetTime(dest);
        std::snprintf(str, sizeof(str), "\n\ntestAM %s\n(%d %0X) %s \nwhile %s in room=%s", dest, stepIndex, stepIndex, context, modelName, mBlockA->mName);
        WriteWarnLogRaw(str);

        std::snprintf(str, sizeof(str), "\nViewer Pos=%6.3f %6.3f %6.3f ", gCameraPos.x, gCameraPos.y, gCameraPos.z);
        WriteWarnLogRaw(str);

        std::snprintf(str, sizeof(str), "\ntestM\n%6.3f %6.3f %6.3f", m->pos.x, m->pos.y, m->pos.z);
        WriteWarnLogRaw(str);
        std::snprintf(str, sizeof(str), "\n %6.3f %6.3f %6.3f", m->right.x, m->right.y, m->right.z);
        WriteWarnLogRaw(str);
        std::snprintf(str, sizeof(str), "\n %6.3f %6.3f %6.3f", m->front.x, m->front.y, m->front.z);
        WriteWarnLogRaw(str);
        std::snprintf(str, sizeof(str), "\n %6.3f %6.3f %6.3f", m->up.x, m->up.y, m->up.z);
        WriteWarnLogRaw(str);

        std::snprintf(str, sizeof(str), "\nM pos=%6.3f %6.3f %6.3f ", mPosMatrixA.pos.x, mPosMatrixA.pos.y, mPosMatrixA.pos.z);
        WriteWarnLogRaw(str);
        std::snprintf(str, sizeof(str), "\n %6.3f %6.3f %6.3f", mPosMatrixA.right.x, mPosMatrixA.right.y, mPosMatrixA.right.z);
        WriteWarnLogRaw(str);
        std::snprintf(str, sizeof(str), "\n %6.3f %6.3f %6.3f", mPosMatrixA.front.x, mPosMatrixA.front.y, mPosMatrixA.front.z);
        WriteWarnLogRaw(str);
        std::snprintf(str, sizeof(str), "\n %6.3f %6.3f %6.3f", mPosMatrixA.up.x, mPosMatrixA.up.y, mPosMatrixA.up.z);
        WriteWarnLogRaw(str);

        std::snprintf(str, sizeof(str), "\nplaceNode pos=%6.3f %6.3f %6.3f ", placeNode.pos.x, placeNode.pos.y, placeNode.pos.z);
        WriteWarnLogRaw(str);
        std::snprintf(str, sizeof(str), "\n %6.3f %6.3f %6.3f", placeNode.right.x, placeNode.right.y, placeNode.right.z);
        WriteWarnLogRaw(str);
        std::snprintf(str, sizeof(str), "\n %6.3f %6.3f %6.3f", placeNode.front.x, placeNode.front.y, placeNode.front.z);
        WriteWarnLogRaw(str);
        std::snprintf(str, sizeof(str), "\n %6.3f %6.3f %6.3f", placeNode.up.x, placeNode.up.y, placeNode.up.z);
        WriteWarnLogRaw(str);

        CloseWarnLogFile();

        // WriteLogError не возвращается.
        std::snprintf(str, sizeof(str), "testAM: while %s\nsee log", context);
        WriteLogError(str);
    }

    // 15000.0f - "позиция улетела".
    if (Check_V(&m->pos, 15000.0f) == 0) {
        return;
    }

    const char* const modelName = static_cast<BlockAnmObj*>(mAttachBlock)->mModel->mName;

    // Шесть кусков собираются по отдельным буферам и склеиваются одним sprintf.
    char header[100];
    char oldPosLine[100];
    char posLine[100];
    char rightLine[100];
    char frontLine[100];

    std::snprintf(header, sizeof(header), "testAM v[3] (%d %0X) %s\n%s in room=%s", stepIndex, stepIndex, context, modelName, mBlockA->mName);
    std::snprintf(oldPosLine, sizeof(oldPosLine), "\nold pos=%6.3f %6.3f %6.3f ", mPrevPosMatrix.pos.x, mPrevPosMatrix.pos.y, mPrevPosMatrix.pos.z);
    std::snprintf(posLine, sizeof(posLine), "\ntestM:\n%6.3f %6.3f %6.3f", m->pos.x, m->pos.y, m->pos.z);
    std::snprintf(rightLine, sizeof(rightLine), "\n %6.3f %6.3f %6.3f", m->right.x, m->right.y, m->right.z);
    std::snprintf(frontLine, sizeof(frontLine), "\n %6.3f %6.3f %6.3f", m->front.x, m->front.y, m->front.z);
    std::snprintf(dest, sizeof(dest), "\n %6.3f %6.3f %6.3f", m->up.x, m->up.y, m->up.z);

    std::snprintf(str, sizeof(str), "%s%s%s%s%s%s\n", header, oldPosLine, posLine, rightLine, frontLine, dest);
    WriteLogError(str);
}

// 0x580D50 (слот 5) - пер-кадровый тик предмета.
void MovingItem::Process() {
    if (mSleepRequested != 0 && mContactFlags != 0) {
        // Шаг уже отработан и событие взведено: предмет только объявляет о себе в сеть и
        // уходит - задача себя не перепланирует.
        mIsAwake = 0;
        if (mIsGuest == 0) {
            SendNetSleep(); // слот 51
        }
        return;
    }

    mDeltaVelocity        = gZeroVector;
    mDeltaAngularVelocity = gZeroVector;
    mContactFlags         = 0;
    UpdateNeighbours(); // слот 19

    mSleepRequested = 0;
    mIsAwake        = 1;
    AddNodeToManager(1);

    if (gPrintSlave == 0) {
        return;
    }

    Matrix local;
    // Ни привязанный блок, ни его пространство не проверяются на nullptr.
    static_cast<BlockAnmObj*>(mAttachBlock)->mSpace->CopyMatrix(&local);
    WriteWarnLog("run");

    // Имя берётся у блока-модели собственного BlockAnmObj.
    const char* const modelName = static_cast<BlockAnmObj*>(this)->mModel->mName;

    char dest[100];
    std::sprintf(dest, "  %s_M0 %6.3f %6.3f %6.3f ", modelName, local.pos.x, local.pos.y, local.pos.z);
    WriteWarnLog(dest);
    std::sprintf(dest, "  %s_M %6.3f %6.3f %6.3f ", modelName, mPosMatrixA.pos.x, mPosMatrixA.pos.y, mPosMatrixA.pos.z);
    WriteWarnLog(dest);
}

// 0x57D500 (блочный слот 12). Диагностика "Show" под gPrintSlave, база, затем при
// gConfBolvanShow > 1 - экранный прицел на mPosMatrixA.pos.
int MovingItem::Render(int renderFlags, Renderer* renderer) {
    if (gPrintSlave) {
        Matrix local;
        static_cast<BlockAnmObj*>(mAttachBlock)->mSpace->CopyMatrix(&local);
        WriteWarnLog("Show");
        const char* const modelName = static_cast<BlockAnmObj*>(this)->mModel->mName;
        char dest[100];
        std::sprintf(dest, "  %s_M0 %6.3f %6.3f %6.3f ", modelName, local.pos.x, local.pos.y, local.pos.z);
        WriteWarnLog(dest);
        std::sprintf(dest, "  %s_M %6.3f %6.3f %6.3f ", modelName, mPosMatrixA.pos.x, mPosMatrixA.pos.y, mPosMatrixA.pos.z);
        WriteWarnLog(dest);
    }

    const int result = BlockAnmObj::Render(renderFlags, renderer);
    if (gConfBolvanShow <= 1) {
        return result;
    }

    Renderer* const view = gViewProvider->mRenderer;
    const Matrix m       = view->mFullMatrixStack[view->mFullMatrixTop];
    const Vector3 v      = m.TransformPoint(mPosMatrixA.pos);
    // NaN глубины прицел не рисует
    if (!(v.y >= 1.0f)) {
        return result;
    }

    GfxSurface* const surface = view->mSurface;
    const int32 width         = surface->mWidth;
    const int32 height        = surface->mHeight;
    const int32 sx            = static_cast<int32>((double)v.x / v.y * width * 0.5f + width / 2);
    const int32 sy            = static_cast<int32>(height / 2 - (double)v.z / v.y * height * 0.5f);
    DrawLine(surface, sx, sy - 4, sx, sy + 4, SurfaceColor::Index(0));
    DrawLine(gViewProvider->mRenderer->mSurface, sx - 4, sy, sx + 4, sy, SurfaceColor::Index(0));
    DrawLine(gViewProvider->mRenderer->mSurface, sx - 3, sy - 3, sx + 3, sy + 3, SurfaceColor::Index(4));
    DrawLine(gViewProvider->mRenderer->mSurface, sx + 3, sy - 3, sx - 3, sy + 3, SurfaceColor::Index(4));
    return result;
}

// 0x57E0C0 (слот 12) - запрос коллизии отрезком "прошлая поза -> текущая" по блоку
// прошлого кадра.
int MovingItem::TraceMoveSegment(ColPoint* ctx) {
    ColPoint* const col = ctx;

    col->mMatrix = gIdentityMatrix;

    col->mSegStart = mPrevPosMatrix.pos; // поза прошлого кадра
    col->mSegEnd   = mPosMatrixA.pos;    // поза текущая

    col->mQueryObject    = this;
    col->mHitOwner       = nullptr;
    col->mHitShapeParams = nullptr;
    col->mRadius         = mRadius;

    // Слот 13 блочной таблицы комнаты прошлого кадра.
    const int result = mPrevBlock->ProcessColPoint(kColQueryGeometry | kColQuerySweep, *col);

    // Комната найдена; mRoomBlock проверяется после бита.
    if ((result & kColHitRoom) != 0 && col->mRoomBlock == nullptr) {
        CreateNode(1); // слот 7
    }

    // Геометрическое попадание: точку и нормаль надо вернуть из системы попавшего блока
    // обратно в систему запроса.
    if ((result & kColHit) != 0) {
        const Matrix inv        = col->mMatrix.GetInverse();
        const Vector3 hitPoint  = col->mHitPoint;
        const Vector3 hitNormal = col->mHitNormal;

        col->mHitPoint  = inv.TransformPoint(hitPoint);
        col->mHitNormal = inv.TransformDir(hitNormal);
    }
    return result;
}

// 0x57DF30 (слот 13)
void MovingItem::SavePrevState() {
    mPrevPosMatrix       = mPosMatrixA;
    mPrevPosMatrixInv    = mPosMatrixInv;
    mPrevVelocity        = mVelocity;
    mPrevAngularMomentum = mAngularMomentum;
    mPrevBlock           = mBlockA;
}

// 0x580C60 (слот 14, "_MovingItem::make_new_Pos")
int MovingItem::MakeNewPos() {
    const float dt = (float)GetClampedFrameDt();

    mVelocity += mGravity * dt;

    // Обе тройки считаются от уже обновлённой скорости.
    mStepTranslation = mVelocity * dt;
    mStepRotation    = mAngularVelocity * dt;

    // Тот же порог разлёта 150, что у set_V.
    return Check_V_len(&mVelocity, "_MovingItem::make_new_Pos", 150.0f);
}

// 0x580F70 (слот 15) - досадить предмет в комнату по отрезку "низ кузова - поза".
int MovingItem::PlaceInRoom() {
    Matrix local = mBodyMatrixInv * mPosMatrixA;

    // Отрезок идёт от позиции позы вниз к позиции кузова; приёмник имени перехода -
    // mRoomTransitionName.
    BlockBase* room = FindRoomForSegment(static_cast<BlockContainer*>(mBlockA),
        &mPosMatrixA.pos,
        &local.pos,
        mRoomTransitionName);
    if (room == nullptr) {
        // Комната читается из mBlockA до вызова слота 7.
        room = mBlockA;
        CreateNode(1); // слот 7 - переактивация задачи
    }
    return SetPlace(&local, room);
}

// 0x580F00 (слот 16, "set_place#1")
int MovingItem::SetPlace(Matrix* m, BlockBase* room) {
    TestAM(m, "set_place#1", 0);

    if (mRoomTransitionName[0] != 0) {
        // Отрезок упёрся в переход между комнатами: место не пересчитывается, блок
        // отцепляется, а имя перехода уходит в слот 10 как имя модуля.
        mAttachBlock->Remove();                          // BlockBase::Remove
        AttachToContainer(nullptr, mRoomTransitionName); // слот 10
    } else {
        // Режим 0 - "положить как есть"; пространство берётся у привязанного блока.
        static_cast<BlockAnmObj*>(mAttachBlock)->mSpace->MultiplyMatrix(m, BlockSpace::kMatrixSet);
        mAttachBlock->Remove();
        mRootBlock = room;
        AttachToContainer(room, nullptr);
    }
    // Осмысленного значения у слота 10 нет, читателя у возврата цепочки тоже.
    return 0;
}

// Ветки слота 17 уровня MovingItem и общая для обоих уровней проба sharp-узлов.
// Вырожденная ветка - !(x >= 1.0e-6) (NaN туда же), доля заменяется на 1.0f только
// при строгом "больше".

// Построители ColPoint из кластера коллизионных запросов: заготовка "единичная
// матрица + отрезок + зануления + слот 13", различаются набором зануляемых полей,
// colFlags и хвостом.

// 0x4E539C - заготовка с colFlags = kColQueryGeometry, радиус 0. Возврат - результат
// слота 13 целиком (при пустом блоке 0).
int32 QuerySegmentOnBlock(BlockBase* block, const Vector3* from, const Vector3* to, ColPoint* q) {
    if (block == nullptr) {
        return 0;
    }
    q->mMatrix         = gIdentityMatrix;
    q->mSegStart       = *from;
    q->mSegEnd         = *to;
    q->mHitOwner       = nullptr;
    q->mRoomBlock      = nullptr;
    q->mRadius         = 0.0f;
    q->mHitShapeParams = nullptr;
    return block->ProcessColPoint(kColQueryGeometry, *q);
}

namespace {

// 0x4E57AF - QuerySegmentOnBlock плюс перевод результата в систему запроса. При
// сброшенном бите 0 возвращается 0, а не исходный результат.
int32 QuerySegmentOnBlockMapped(BlockBase* block, const Vector3* from, const Vector3* to, ColPoint* q) {
    const int32 r = QuerySegmentOnBlock(block, from, to, q);
    if ((r & kColHit) == 0) {
        return 0;
    }
    TransformHitToQuerySpace(*q);
    return r;
}

// 0x4E56AA - заготовка с colFlags = kColQueryGeometry | kColQuerySweep и радиусом
// заметаемой сферы.
int32 QuerySweptSphereOnBlock(BlockBase* block, float radius, const Vector3* from, const Vector3* to, ColPoint* q) {
    if (block == nullptr) {
        return 0;
    }
    q->mMatrix         = gIdentityMatrix;
    q->mSegStart       = *from;
    q->mSegEnd         = *to;
    q->mHitOwner       = nullptr;
    q->mRoomBlock      = nullptr;
    q->mRadius         = radius;
    q->mHitShapeParams = nullptr;
    return block->ProcessColPoint(kColQueryGeometry | kColQuerySweep, *q);
}

// 0x4E5AE5 - QuerySweptSphereOnBlock плюс перевод результата. Результат отдаётся
// целиком и при промахе тоже.
int32 QuerySweptSphereMapped(BlockBase* block, const Vector3* from, const Vector3* to, ColPoint* q, float radius) {
    const int32 r = QuerySweptSphereOnBlock(block, radius, from, to, q);
    if ((r & kColHit) != 0) {
        TransformHitToQuerySpace(*q);
    }
    return r;
}

// 0x4E77EA - поля и colFlags как у QuerySweptSphereOnBlock, но перевод гейтится всем
// результатом, а не битом 0, и возврат тоже полный.
int32 QuerySweptSphereMappedAny(BlockBase* block, float radius, const Vector3* from, const Vector3* to, ColPoint* q) {
    const int32 r = QuerySweptSphereOnBlock(block, radius, from, to, q);
    if (r != 0) {
        TransformHitToQuerySpace(*q);
    }
    return r;
}

} // namespace

// 0x4E6618 - сегментный запрос коллизии: ColPoint (единичная матрица, отрезок
// from->to, mQueryObject = owner), слот 13 блока с colFlags = kColQueryGeometry.
// Возврат: 1 - попадание, 0 - нет. mHitShapeParams не зануляется, mHitOwner
// зануляется.
int32 QueryItemSegmentContact(MovingItem* owner, BlockBase* room, const Vector3* from, const Vector3* to, ColPoint* col) {
    col->mMatrix      = gIdentityMatrix;
    col->mSegStart    = *from;
    col->mSegEnd      = *to;
    col->mRadius      = 0.0f;
    col->mHitOwner    = nullptr;
    col->mRoomBlock   = nullptr;
    col->mQueryObject = owner;
    // room не проверяется на nullptr.
    if ((room->ProcessColPoint(kColQueryGeometry, *col) & kColHit) == 0) {
        return 0;
    }
    TransformHitToQuerySpace(*col);
    return 1;
}

namespace {

// 0x4E6899 - запрос заметаемой сферой радиуса radius через оркестратор дорожной
// коллизии (TraceRoadCollision, colFlags = kColQueryGeometry | kColQuerySweep).
// Возврат - результат целиком (бит 1 = найдена комната), но только при бите 0;
// иначе 0.
int32 QueryItemSweptSphere(MovingItem* owner, BlockBase* room, float radius, const Vector3* from, const Vector3* to, ColPoint* col) {
    col->mMatrix      = gIdentityMatrix;
    col->mSegStart    = *from;
    col->mSegEnd      = *to;
    col->mRadius      = radius;
    col->mHitOwner    = nullptr;
    col->mRoomBlock   = nullptr;
    col->mQueryObject = owner;
    const int32 r     = TraceRoadCollision(static_cast<BlockContainer*>(room), kColQueryGeometry | kColQuerySweep, *col);
    if ((r & kColHit) == 0) {
        return 0;
    }
    return r;
}

// 0x4E6DE1 - то же через статический оркестратор TraceObjCollision (поддерево "obj").
int32 QueryItemSweptSphere2(MovingItem* owner, BlockBase* room, float radius, const Vector3* from, const Vector3* to, ColPoint* col) {
    col->mMatrix      = gIdentityMatrix;
    col->mSegStart    = *from;
    col->mSegEnd      = *to;
    col->mRadius      = radius;
    col->mQueryObject = owner;
    col->mHitOwner    = nullptr;
    col->mRoomBlock   = nullptr;
    const int32 r     = TraceObjCollision(static_cast<BlockContainer*>(room), kColQueryGeometry | kColQuerySweep, *col);
    if ((r & kColHit) == 0) {
        return 0;
    }
    return r;
}

// 0x4E6BED - сегментный запрос по статике "obj" (TraceObjCollision, colFlags =
// kColQueryGeometry). mHitOwner и mRoomBlock не зануляются.
int32 QueryItemSegmentObj(MovingItem* owner, BlockBase* room, const Vector3* from, const Vector3* to, ColPoint* col) {
    col->mMatrix      = gIdentityMatrix;
    col->mSegStart    = *from;
    col->mSegEnd      = *to;
    col->mRadius      = 0.0f;
    col->mQueryObject = owner;
    const int32 r     = TraceObjCollision(static_cast<BlockContainer*>(room), kColQueryGeometry, *col);
    if ((r & kColHit) == 0) {
        return 0;
    }
    return r;
}

// 0x5844F0 - проба отрезка габаритом бокса.
int32 QueryItemBoxSweep(MovingItem* owner, Vector3* from, Vector3* to, Matrix* stepMatrix, ColPoint* col);

// Запись контакта с sharp-узлом в сборщик ("try_SharpPoint_col_Node_arr" и
// "try_SharpSphere_col_Node_arr"):
//   1) по mShapeKind (и mBoxCollisionDetail у боксов) выбирается способ проверки
//      отрезка world->local: запрос по собственному блочному поддереву предмета либо
//      тест сегмента против сферы вокруг седловой точки mSaddlePointLocal;
//   2) точка и нормаль кладутся в слот сборщика, нормаль - со знаком минус;
//   3) считается проекция на нормаль и доля шага sqrt(|hit-world|^2 /
//      |segEnd-world|^2) с клампом на 1.0.

// Гейт выбора ветви. mBoxCollisionDetail читается без проверки, что предмет - бокс:
// у чистого MovingItem это чтение за концом объекта.
bool SharpContactUsesBlockTree(MovingItem* self) {
    const int32 kind = self->mShapeKind;
    if (kind == MovingItem::kShapeBall) {
        return true;
    }
    return kind == MovingItem::kShapeBox && static_cast<MovingBox*>(self)->mBoxCollisionDetail == MovingBox::kBoxDetailBox;
}

// 0x5847A0 ("try_SharpPoint_col_Node_arr") - контакт с sharp-узлом без радиуса
// (nodeFlags == 0 у вызывателя).
int32 AddSharpContactPoint(const Vector3* world, const Vector3* local, ContactCollector* out, MovingItem* self) {
    ColPoint q;
    int32 hit;

    if (SharpContactUsesBlockTree(self)) {
        // Ветка "по собственному блочному поддереву".
        hit = QuerySegmentOnBlockMapped(static_cast<BlockAnmObj*>(self), world, local, &q);
    } else {
        // Ветка "сфера вокруг седловой точки": центр = поза * mSaddlePointLocal, радиус =
        // mBoxHalfLenB.
        BoundSphere sphere;

        sphere.center = self->GetPosMatrix().TransformPoint(self->mSaddlePointLocal);
        sphere.radius = self->mBoxHalfLenB;

        // Ветка 1 TestSegment mCount не читает. shape сферой не владеет.
        ShapeData shape;
        shape.mType = 1;
        shape.mData = &sphere;

        Vector3 p0 = *world; // TestSegment пишет в копии
        Vector3 p1 = *local;
        hit        = shape.TestSegment(0, p0, p1, 0.0f) != 0 ? 1 : 0;

        q.mHitPoint  = p0;
        q.mHitNormal = p1;
        q.mHitOwner  = nullptr;
    }

    if (out->mCount >= 0x3F) {
        WriteLogError("try_SharpPoint_col_Node_arr(): arr.cnt>=ARRCNT-1");
    }

    const int32 slot     = out->mCount;
    out->mOwner[slot]    = (hit & kColHit) != 0 ? 1 : 0;
    out->mFraction[slot] = 1.0f;
    if (out->mOwner[slot] == 0) {
        return 0;
    }
    out->mFraction[slot] = 0.0f;

    out->mPoints[slot]    = q.mHitPoint;
    out->mNormals[slot]   = -q.mHitNormal;
    out->mHitOwners[slot] = nullptr;

    // Проекция "точка контакта - local" на нормаль
    out->mProjection[slot] = static_cast<float>((q.mHitPoint - *local).DotD(q.mHitNormal));

    const float den = static_cast<float>((q.mSegEnd - *world).LengthSq());
    const float num = static_cast<float>((q.mHitPoint - *world).LengthSq());

    // Пропуск при строгом "больше", NaN уходит в рабочую ветку
    if (!(num > den)) {
        // Работаем при den >= 1e-5
        if (den >= 1.0e-5) {
            double ratio = static_cast<double>(num) / den;
            if (ratio > 1.0) {
                ratio = 1.0f;
            }
            out->mFraction[slot] = static_cast<float>(std::sqrt(ratio));
        }
    }

    out->mCount = slot + 1;
    return 1;
}

} // namespace

// 0x584BF0 ("try_SharpSphere_col_Node_arr") - то же с радиусом узла. mode - множитель
// признака попадания в mOwner (у вызывателей 1). Отличия от AddSharpContactPoint:
//   (1) TestSegment зовётся с colFlags = 2 (проба радиусом);
//   (2) точка, от которой считаются доля и проекция, смещена по нормали на radius
//       (центр сферы в момент касания);
//   (3) в хвосте доля меняет знак при отрицательной проекции.
int32 AddSharpContactSphere(const Vector3* world, const Vector3* local, float radius, ContactCollector* out, MovingItem* self, int32 mode) {
    ColPoint q;
    int32 hit;

    if (SharpContactUsesBlockTree(self)) {
        hit = QuerySweptSphereMappedAny(static_cast<BlockAnmObj*>(self), radius, world, local, &q);
    } else {
        BoundSphere sphere;

        sphere.center = self->GetPosMatrix().TransformPoint(self->mSaddlePointLocal);
        sphere.radius = self->mBoxHalfLenB;

        ShapeData shape;
        shape.mType = 1;
        shape.mData = &sphere;

        Vector3 p0 = *world;
        Vector3 p1 = *local;
        hit        = shape.TestSegment(kColQuerySweep, p0, p1, radius) != 0 ? 1 : 0;

        q.mHitPoint  = p0;
        q.mHitNormal = p1;
        q.mHitOwner  = nullptr;
    }

    if (out->mCount >= 0x3F) {
        WriteLogError("try_SharpSphere_col_Node_arr(): arr.cnt>=ARRCNT-1");
    }

    const int32 slot     = out->mCount;
    out->mOwner[slot]    = ((hit & kColHit) != 0 ? 1 : 0) * mode;
    out->mFraction[slot] = 1.0f;
    if (out->mOwner[slot] == 0) {
        return 0;
    }
    out->mFraction[slot] = 0.0f;

    out->mPoints[slot]    = q.mHitPoint;
    out->mNormals[slot]   = -q.mHitNormal;
    out->mHitOwners[slot] = nullptr;

    // Центр сферы в момент касания = точка контакта + нормаль * radius.
    const Vector3 center = q.mHitPoint + q.mHitNormal * radius;

    out->mProjection[slot] = static_cast<float>((center - *local).DotD(q.mHitNormal));

    const float den = static_cast<float>((q.mSegEnd - *world).LengthSq());
    const float num = static_cast<float>((center - *world).LengthSq());

    if (!(num > den)) {
        if (den >= 1.0e-5) {
            double ratio = static_cast<double>(num) / den;
            if (ratio > 1.0) {
                ratio = 1.0f;
            }
            out->mFraction[slot] = static_cast<float>(std::sqrt(ratio));
            // Знак меняется при строгом "меньше" и при NaN
            if (!(out->mProjection[slot] >= 0.0f)) {
                out->mFraction[slot] = -out->mFraction[slot];
            }
        }
    }

    out->mCount = slot + 1;
    return 1;
}

namespace {

// 0x5844F0 - проба отрезка против шести соседних движущихся предметов. from и to -
// вход-выход: в ветке "оба бокса детальные" тело перезаписывает их позицией позы и
// позицией матрицы шага до теста, и следующие витки и вызыватель работают с новыми
// значениями. Обход прерывается на первом пустом слоте. Широкая фаза считается в
// double; пара берётся в работу при "больше либо равно", NaN уходит мимо.
int32 QueryItemBoxSweep(MovingItem* owner, Vector3* from, Vector3* to, Matrix* stepMatrix, ColPoint* col) {
    const float dt = static_cast<float>(GetClampedFrameDt());

    for (int32 i = 0; i < 6; ++i) {
        MovingItem* const other = owner->mNeighbours[i];
        if (other == nullptr) {
            return 0;
        }

        const double dvx =
            static_cast<double>(other->mBoxVelocity.x) - owner->mBoxVelocity.x;
        const double dvy =
            static_cast<double>(other->mBoxVelocity.y) - owner->mBoxVelocity.y;
        const double dvz =
            static_cast<double>(other->mBoxVelocity.z) - owner->mBoxVelocity.z;
        const double reach =
            ((std::fabs(dvx) + std::fabs(dvy)) + std::fabs(dvz)) * dt + other->mBoxRadius +
            owner->mBoxRadius;
        if (!(reach * reach >= owner->mNeighbourDistSq[i])) {
            continue;
        }

        // mBoxCollisionDetail читается у любого соседа, хотя у чистого MovingItem это чтение
        // за концом объекта.
        if (other->mShapeKind != MovingItem::kShapeBox ||
            static_cast<MovingBox*>(other)->mBoxCollisionDetail != MovingBox::kBoxDetailBall) {
            // Грубая ветка: заметаемая сфера радиуса mBoxHalfLenA по блочному поддереву соседа.
            const int32 r = QuerySweptSphereMapped(static_cast<BlockAnmObj*>(other), from, to, col, owner->mBoxHalfLenA);
            if ((r & kColHit) != 0) {
                return r;
            }
            continue;
        }

        // Детальная ветка: сфера вокруг позиции позы соседа радиусом его mBoxRadius, отрезок
        // - от позиции нашей позы до позиции матрицы шага.
        BoundSphere sphere;

        Matrix otherPose = other->GetPosMatrix();
        sphere.center    = otherPose.pos;
        sphere.radius    = other->mBoxRadius;

        ShapeData shape;
        shape.mType = 1;
        shape.mData = &sphere;

        Matrix pose = owner->GetPosMatrix();

        Vector3 p0 = pose.pos;
        Vector3 p1 = stepMatrix->pos;
        *from      = pose.pos;
        *to        = stepMatrix->pos;

        if (!p1.ApproxEquals(p0)) {
            const int32 r = shape.TestSegment(kColQuerySweep, p0, p1, owner->mBoxHalfLenA);
            if (r != 0) {
                col->mHitPoint  = p0; // TestSegment пишет сюда точку контакта
                col->mHitNormal = p1; // и нормаль
                col->mHitOwner  = owner->mNeighbours[i];
                return 1;
            }
        }
    }
    return 0;
}

// Пометка задетого sharp-узла (свалить столб/дерево).
namespace {

// 0x587D90 - колбэк точечного запроса: id модуля из события 32 (заправка).
int FindFuelEventCallback(ShapeParams* params, void* arg) {
    if (params && arg && params->mFlags == 32) {
        *static_cast<int32*>(arg) = params->mParam;
    }
    return 0;
}

ItemBenzo* GetBenzo(int32 vrId) {
    return static_cast<ItemBenzo*>(gMenuControls->GetTheGame()->mModuleRegistry.GetById(vrId)->mSpawned);
}

// 0x568F90 - записать маску колонок заправки в реплей
void RecordBenzoMask(int32 vrId, int32 mask) {
    if (gMenuControls->GetRecordPlayState() == kRecordOn) {
        InetMessage msg;
        int32 payload[2];
        payload[0] = vrId;
        payload[1] = mask;
        msg.AddDataBlock(kNetMsgBenzoState, payload, static_cast<int32>(sizeof(payload)));
        gTheGame->SendMsgToAllPlayers(&msg);
    }
}

// 0x569020 - колбэк колонки pump: mode 0 - взорвана, 1 - сгорела, 2 - только запрос.
// Маска пишется в реплей и до, и после изменения.
int32 UpdateBenzoPump(int32 pump, int32 mode, ItemBenzo* benzo) {
    const int32 shift  = pump * ItemBenzo::kPumpBits;
    const int32 wasHit = (ItemBenzo::kPumpMask << shift) & benzo->mBlownMask;
    RecordBenzoMask(benzo->mVrIndex, benzo->mBlownMask);
    if (mode == 0) {
        benzo->mBlownMask |= ItemBenzo::kPumpBlown << shift;
    } else if (mode == 1) {
        benzo->mBlownMask |= ItemBenzo::kPumpBurnt << shift;
    }
    RecordBenzoMask(benzo->mVrIndex, benzo->mBlownMask);
    VrStateObj* const obj = gTheGame->mModuleRegistry.GetById(benzo->mVrIndex);
    if (obj && obj->mPayload) {
        static_cast<ItemSpawnRecord*>(obj->mPayload)->mState = benzo->mBlownMask;
    }
    return wasHit != 0 ? 1 : 0;
}

// 0x56F0B0 - взорвать колонку pump. Первый взрыв по вине машины игрока добавляет
// полицейское обвинение 6200 с нарушением "халатность" (бит 0x20).
void BlowBenzoPump(int32 vrId, int32 pump, MovingItem* culprit) {
    ItemBenzo* const benzo = GetBenzo(vrId);
    if (!benzo) {
        return;
    }
    if (benzo->mBlownMask == 0) {
        Vehicle* const vehicle = VehicleFromContactItem(culprit);
        if (vehicle && vehicle == gViewerInstance->mAttachedVehicle) {
            vehicle->mPlayerId->mGuilt.mPoliceCharge.mAmount += 6200.0;
            vehicle->mPlayerId->mGuilt.mPoliceCharge.mViolationMask |= GuiltCharge::kViolationNegligence;
        }
    }
    if ((benzo->mBlownMask & (ItemBenzo::kPumpMask << (ItemBenzo::kPumpBits * pump))) != 0) {
        return;
    }
    Matrix pose;
    benzo->GetMatrix(&pose);
    CreateTaskBlowBenzo(&pose, pump, UpdateBenzoPump, benzo);
}

} // namespace

} // namespace

// 0x56F1A0 - маска взорванных колонок заправки (по два бита на колонку), -1 без объекта.
int32 GetBenzoBlownMask(int32 vrId) {
    const ItemBenzo* const benzo = GetBenzo(vrId);
    return benzo ? benzo->mBlownMask : -1;
}

// 0x587DB0 - id узла разобран на два знаковых полуслова; дальше пространство, блок,
// последняя записанная точка контакта и хвост параметров узла.
int32 MovingItem::MarkSharpNodeHit(int32 idLow, int32 idHigh, int32 mode, BlockSpace* space, BlockCollisionShape* node, const Vector3* contactPoint, const int32* valuesTail) {
    if (idLow != 2) {
        return 0;
    }
    mAnchorType = idHigh;
    switch (idHigh) {
        case kAnchorSign:
        case kAnchorTrafficLight:
        case kAnchorRadar:
        case kAnchorLamp:
            if (space) {
                mAnchorSpace      = space;
                mAnchorNode       = node;
                mAnchorLocalPoint = *contactPoint;
                if (idHigh == kAnchorRadar) {
                    std::memcpy(mAnchorNames, valuesTail, sizeof(int32));
                } else if (idHigh == kAnchorLamp) {
                    // Хвост - две C-строки подряд.
                    const char* const names  = reinterpret_cast<const char*>(valuesTail);
                    const size_t firstLength = std::strlen(names);
                    std::strcpy(mAnchorNames, names);
                    std::strcpy(mAnchorNames + firstLength + 1, names + firstLength + 1);
                }
            }
            break;
        case kAnchorTree:
            // Якорь у коллизии ствола - генератор дерева, который её создал
            mAnchorNode = node->mSourceBlock;
            break;
        case kAnchorFuelPump: {
            // Медленный удар (и NaN) колонку не трогает
            if (!(mPrevVelocity.Length() >= 5.0f)) {
                break;
            }
            const int32 pump = valuesTail[0] & 0xFFFF;
            if (pump > 2) {
                char text[100];
                std::sprintf(text, "The number of filling station is WRONG \nparameter 2 (=%d) in struct Event ", pump);
                WriteLogError(text);
            }
            int32 vrId = -1;
            VisitShapesAtPoint(mBlockA, mPosMatrixA.pos.x, mPosMatrixA.pos.y, mPosMatrixA.pos.z, FindFuelEventCallback, &vrId);
            if (vrId == -1) {
                WriteLogError("Not found event \xB9"
                              "32 near the filling station");
                break;
            }
            const int32 blown = GetBenzoBlownMask(vrId);
            if ((blown & (ItemBenzo::kPumpMask << (ItemBenzo::kPumpBits * pump))) == 0 && pump <= 2) {
                BlowBenzoPump(vrId, pump, this);
            }
            break;
        }
        default:
            mAnchorType = kAnchorNone;
            return 0;
    }
    mContactFlags |= kContactAnchor;
    mLastContactTime = static_cast<float>(GetGameTickCount());
    return 1;
}

namespace {

// 0x4E7301 - ProbeSegmentOrSweep со своим ColPoint; при бите 0 результата наружу
// уходят точка и нормаль, иначе приёмники не трогаются.
int32 ProbeSegmentOrSweepHit(BlockBase* root, MovingItem* owner, float radius, const Vector3* from, const Vector3* to, Vector3* outPoint, Vector3* outNormal) {
    ColPoint q;
    const int32 r = ProbeSegmentOrSweep(root, owner, radius, from, to, &q);
    if ((r & kColHit) != 0) {
        *outPoint  = q.mHitPoint;
        *outNormal = q.mHitNormal;
    }
    return r;
}

} // namespace

// 0x4E7208. Выход по первому попавшему запросу; перед вторым запросом out
// откатывается к копии, снятой на входе. Заметаемая сфера только при упорядоченном
// radius > 0, NaN уходит в ветку отрезка.
int32 ProbeSegmentOrSweep(BlockBase* root, MovingItem* owner, float radius, const Vector3* from, const Vector3* to, ColPoint* out) {
    const ColPoint saved = *out;
    if (radius > 0.0) {
        const int32 r = QueryItemSweptSphere(owner, root, radius, from, to, out);
        if ((r & kColHit) != 0) {
            return r;
        }
        *out = saved;
        return QueryItemSweptSphere2(owner, root, radius, from, to, out);
    }
    const int32 r = ProbeCollisionSegment(owner, static_cast<BlockContainer*>(root), from, to, out);
    if ((r & kColHit) != 0) {
        return r;
    }
    *out = saved;
    return QueryItemSegmentObj(owner, root, from, to, out);
}

// 0x584340 (ветка "бит 4"): отрезок от позиции позы предмета до позиции матрицы шага.
int MovingItemResolvePointContact(MovingItem* self, Matrix* stepMatrix, float* fraction, float* projection, ColPoint* col) {
    BlockBase* const room = self->GetBlock();
    Matrix pose           = self->GetPosMatrix();

    const Vector3 from = pose.pos;
    const Vector3 to   = stepMatrix->pos;

    if ((QueryItemSegmentContact(self, room, &from, &to, col) & kColHit) == 0) {
        return 0;
    }

    *projection = static_cast<float>((col->mHitPoint - to).DotD(col->mHitNormal));

    const float lenSqTotal = static_cast<float>((to - from).LengthSq());
    const float lenSqHit   = static_cast<float>((col->mHitPoint - from).LengthSq());

    // Обе величины сравниваются уже уроненными во float.
    if (!(lenSqHit >= 1.0e-6) || !(lenSqTotal >= 1.0e-6)) {
        *fraction = 0.0f;
        return 2;
    }
    double ratio = static_cast<double>(lenSqHit) / lenSqTotal;
    if (ratio > 1.0) {
        ratio = 1.0f;
    }
    *fraction = static_cast<float>(std::sqrt(ratio) * *fraction);
    return 1;
}

// 0x585520 (ветка "бит 2"), общая для предмета и бокса. Отрезок строится по седловой
// точке mSaddlePointLocal: через позу (from), затем через матрицу шага (to). Длина
// отрезка контакта сравнивается неокруглённой, а в деление идёт округлённая копия.
int MovingItemResolveSegmentContact(MovingItem* self, Matrix* stepMatrix, float* fraction, float* projection, ColPoint* col, int32 flags) {
    if (self->mShapeKind != MovingItem::kShapeBox && self->mShapeKind != MovingItem::kShapeBall) {
        return 0;
    }

    Matrix pose = self->GetPosMatrix();

    const Vector3& s       = self->mSaddlePointLocal;
    Vector3 from           = pose.TransformPoint(s);
    Vector3 to             = stepMatrix->TransformPoint(s);
    const Vector3 segTotal = to - from;

    Vector3 hitVec {};

    BlockBase* room =
        ResolveRoomForBoxSegment(static_cast<BlockContainer*>(self->GetBlock()),
            &pose.pos,
            &from);
    if (room == nullptr) {
        room = self->GetBlock();
        self->CreateNode(1); // слот 7
    }

    int32 resultCode;
    if ((QueryItemSweptSphere(self, room, self->mBoxHalfBase, &from, &to, col) & kColHit) != 0) {
        // Ветка 1 - сфера радиуса mBoxHalfBase.
        resultCode       = 1;
        const Vector3 pt = col->mHitPoint + col->mHitNormal * self->mBoxHalfBase;
        *projection      = static_cast<float>((pt - to).DotD(col->mHitNormal));
        hitVec           = pt - from;
    } else if ((QueryItemBoxSweep(self, &from, &to, stepMatrix, col) & kColHit) != 0) {
        // Ветка 2 - габарит бокса, отступ mBoxHalfLenA.
        resultCode       = 2;
        const Vector3 pt = col->mHitPoint + col->mHitNormal * self->mBoxHalfLenA;
        *projection      = static_cast<float>((pt - to).DotD(col->mHitNormal));
        hitVec           = pt - from;
    } else if ((QueryItemSweptSphere2(self, room, self->mBoxHalfLenB, &from, &to, col) &
                   kColHit) != 0) {
        // Ветка 3 - сфера радиуса mBoxHalfLenB; текст ветки 2 с другим полем.
        resultCode       = 3;
        const Vector3 pt = col->mHitPoint + col->mHitNormal * self->mBoxHalfLenB;
        *projection      = static_cast<float>((pt - to).DotD(col->mHitNormal));
        hitVec           = pt - from;
    } else {
        // Ветка 4 - sharp-узлы. kStepNoSharp её выключает целиком.
        if ((flags & MovingItem::kStepNoSharp) != 0) {
            return 0;
        }
        ContactCollector cc;
        const int32 sharp = MovingItemResolveSharpContacts(self, stepMatrix, &cc);
        if (sharp == 0) {
            return sharp;
        }
        resultCode = 4;
        // Цикл не ищет ближайший: в col и hitVec остаётся последняя подходящая запись.
        for (int32 i = 0; i < cc.mCount; ++i) {
            if (cc.mOwner[i] == 0) {
                continue;
            }
            *projection = cc.mProjection[i];
            hitVec      = cc.mPoints[i] + cc.mNormals[i] * self->mBoxRadius - from;

            col->mHitOwner  = nullptr;
            col->mHitPoint  = cc.mPoints[i];
            col->mHitNormal = cc.mNormals[i];
        }
    }

    const float lenSqTotal = segTotal.Dot(segTotal);
    const double lenSqHit  = hitVec.DotD(hitVec);
    const float lenSqHitF  = static_cast<float>(lenSqHit);
    if (!(lenSqHit >= 1.0e-6) || !(lenSqTotal >= 1.0e-6)) {
        *fraction = 0.0f;
        return resultCode;
    }
    double ratio = static_cast<double>(lenSqHitF) / lenSqTotal;
    if (ratio > 1.0) {
        ratio = 1.0f;
    }
    *fraction = static_cast<float>(std::sqrt(ratio) * *fraction);
    return resultCode;
}

// 0x5850D0. Радиус запроса: dt кадра * mBoxSpeed + mBoxRadius + 2.0f. Квадрат
// дистанции мировой вершины + radius^2 сравнивается с radius^2 запроса в double.
// Локальная точка считается обратной матрицей (poseInv * stepMatrix)^-1.
int MovingItemResolveSharpContacts(MovingItem* self, Matrix* stepMatrix, ContactCollector* out) {

    const double dt = GetClampedFrameDt();
    int32 nodeCount = 0;

    const Vector3 center = stepMatrix->TransformPoint(self->mBoxCenter);
    const float queryRadius =
        static_cast<float>(dt * self->mBoxSpeed + self->mBoxRadius + 2.0f);

    BlockCollisionShape** const nodes =
        QuerySharpNodesNear(static_cast<BlockContainer*>(self->GetBlock()), center.x, center.y, center.z, queryRadius, &nodeCount);
    if (nodeCount <= 0) {
        return 0;
    }

    Matrix pose           = self->GetPosMatrix();
    Matrix poseInv        = self->GetPoseInverse();
    const Matrix full     = poseInv * *stepMatrix;
    const Matrix fullInv  = full.GetInverse();
    const double radiusSq = static_cast<double>(queryRadius) * queryRadius;

    int32 accum     = 0; // сумма возвратов проб записи контакта
    int32 markCount = 0; // сумма возвратов MarkSharpNodeHit

    for (int32 i = 0; i < nodeCount; ++i) {
        Vector3* points   = nullptr;
        int32 nodeFlags   = 0;
        double nodeRadius = 0.0;
        int32* valuesTail = nullptr;
        int32 valueCount  = 0;
        BlockSpace* space = nullptr;
        const int32 vertexCount =
            DecodeSharpNode(i, &points, &nodeFlags, &nodeRadius, &valuesTail, &valueCount, &space);
        if (vertexCount <= 0) {
            continue;
        }
        for (int32 k = 0; k < vertexCount; ++k) {
            Matrix m = gIdentityMatrix;
            if (space != nullptr) {
                SpaceGetMatrixIfSpace(space, &m);
            }
            const Vector3 world = m.TransformPoint(points[k]);
            const double total  = (world - pose.pos).LengthSq() + nodeRadius * nodeRadius;
            // Пропуск при строгом "больше", NaN уходит в рабочую ветку
            if (total > radiusSq) {
                continue;
            }

            const Vector3 local = fullInv.TransformPoint(world);

            int32 added;
            if (nodeFlags == 0) {
                added = AddSharpContactPoint(&world, &local, out, self);
            } else {
                added = AddSharpContactSphere(&world, &local, static_cast<float>(nodeRadius), out, self, 1);
            }
            if (added != 0) {
                if (valueCount != 0) {
                    const int32 idLow  = static_cast<int16>(valuesTail[0]);
                    const int32 idHigh = valuesTail[0] >> 16;
                    markCount += self->MarkSharpNodeHit(idLow, idHigh, 1, space, nodes[i], &out->mPoints[out->mCount - 1], valuesTail + 1);
                } else {
                    self->SetEventFlags(MovingItem::kContactAnchor);
                }
            }
            accum += added;
        }
    }

    if (markCount != 0) {
        return -accum;
    }
    return accum;
}

// 0x585CB0 (слот 17) - диспетчер разрешения контакта у предмета без бокса:
// mShapeKind == 1 и бит 4 - ResolvePointContact; mShapeKind == 1 без бита 4 или
// mShapeKind == 2 с битом 2 - ResolveSegmentContact; иначе 0.
int MovingItem::ResolveContact(Matrix* stepMatrix, float* fraction, float* projection, ColPoint* col, int32 flags) {
    if (mShapeKind == kShapeBall && (flags & kStepDetailFull) != 0) {
        return MovingItemResolvePointContact(this, stepMatrix, fraction, projection, col);
    }
    if (mShapeKind == kShapeBall || (mShapeKind == kShapeBox && (flags & kStepDetailMedium) != 0)) {
        return MovingItemResolveSegmentContact(this, stepMatrix, fraction, projection, col, flags);
    }
    return 0;
}

// 0x52D990 (слот 18) - копия матрицы в результат.
Matrix MovingItem::FitPoseToContact(const Matrix* src, const Matrix* stepPoseInv, const Vector3* hitNormal, const Vector3* hitPoint) {
    return *src;
}

// 0x587A50 (слот 19) - то же, что у MovingBox, без исключения напарника по сцепке.
// NaN-дистанция попадает внутрь наравне с меньшей.
void MovingItem::UpdateNeighbours() {
    // Голова реестра читается до сброса слотов.
    ListItem* link = gMovingBoxRegistry;

    const Vector3 selfPos = mPosMatrixA.pos;

    // 100000.0f - "соседа нет".
    for (int32 i = 0; i < 6; ++i) {
        mNeighbours[i]      = nullptr;
        mNeighbourDistSq[i] = 100000.0f;
    }

    while (link != nullptr) {
        SelfListItem* const node = static_cast<SelfListItem*>(link);
        if (!node) { // вырожденный хэндл даёт нулевой узел
            break;
        }
        MovingItem* const other = static_cast<MovingItem*>(node);

        if (other != this) {
            const Vector3 center = other->GetPosMatrix().TransformPoint(other->mBoxCenter);
            const double distSq  = (center - selfPos).LengthSq();

            int32 slot = 0;
            while (slot < 6) {
                if (mNeighbours[slot] == nullptr) {
                    break;
                }
                if (!(distSq >= mNeighbourDistSq[slot])) {
                    break;
                }
                ++slot;
            }
            if (slot < 6) {
                for (int32 k = 5; k > slot; --k) {
                    mNeighbours[k]      = mNeighbours[k - 1];
                    mNeighbourDistSq[k] = mNeighbourDistSq[k - 1];
                }
                mNeighbours[slot]      = other;
                mNeighbourDistSq[slot] = (float)distSq;
            }
        }

        link = node->mNext;
    }
}

// 0x581B20 (слот 20). Второй аргумент - одни и те же 4 байта для двух типов: слот 21
// получает адрес как int32*, слот 22 - значение как float (и не читает), поэтому
// они передаются побитово.
int MovingItem::RunStep(int32 dtBits, int32 flags) {
    int32 result = 0;
    if (PrepareStep(dtBits, &flags)) {
        result = RunSubSteps(flags);
    }

    if (mIsGuest != 0) {
        // Состоянием правит внешний источник: позу просто принимают заново.
        SetPoseSafe(mBlockA, &mPosMatrixA);
    } else {
        float dt;
        std::memcpy(&dt, &flags, sizeof(dt));
        Move3(dt);
    }

    mDeltaVelocity        = gZeroVector;
    mDeltaAngularVelocity = gZeroVector;
    return result;
}

// 0x581C00 (слот 21). Оба аргумента игнорируются. В mHadContact уезжает ещё
// немаскированное значение.
int MovingItem::PrepareStep(int32 dtBits, int32* flags) {
    mStepContactKinds = 0;
    mHadContact       = mContactFlags;
    mContactFlags &= ~(kContactHit | kContactAnchor);
    return 1;
}

// 0x581C30 (слот 22, "MItem::Move_3"). Аргумент не читается: dt берётся из
// GetClampedFrameDt. Обе суммы квадратов роняются во float; пороги 0.03 - NaN уходит
// в "почти стоит", пороги 1.0 / 0.25 записаны как !(x >= порог).
int MovingItem::Move3(float /*dt*/) {
    const float vLenSq = (float)mVelocity.LengthSq();
    const float wLenSq = (float)mAngularVelocity.LengthSq();

    if ((mBoxFlags & kBoxRestHandling) == 0) {
        // Затухание выключено - только принять текущую позу.
        SetPoseSafe(mBlockA, &mPosMatrixA);
    } else if (mContactFlags != 0 && !(vLenSq > 0.03) && !(wLenSq > 0.03)) {
        // Предмет практически стоит: возвращаем его в позу прошлого кадра.
        SetPoseSafe(mPrevBlock, &mPrevPosMatrix);
        if ((mBoxFlags & kBoxSettleAtRest) != 0) {
            // Хозяин блока, в который упёрлись, пропал из реестра - взводим mSleepRequested.
            if (mContactFlags == 0 || ValidateRegistryPtr(
                                          static_cast<MovingItem*>(mLastContact.mHitOwner)) == nullptr) {
                mSleepRequested = 1;
            }
        }
    } else {
        // Гасим скорости только на почти горизонтальной опоре.
        if (mContactFlags != 0 && mLastContact.mHitNormal.z > 0.98) {
            const double dt  = GetClampedFrameDt();
            const float damp = (float)std::pow(0.97, dt + dt);
            if (!(vLenSq >= 1.0f)) {
                mVelocity *= damp;
                SetV(&mVelocity, "MItem::Move_3 #1");
            }
            if (!(wLenSq >= 0.25)) {
                mAngularVelocity *= damp;
                SetIW(&mAngularVelocity, "MItem::Move_3 #2");
            }
        }
        SetPoseSafe(mBlockA, &mPosMatrixA);
    }

    mHadContact         = (mHadContact != 0 || mContactFlags != 0) ? 1 : 0;
    mSyncedContactFlags = mContactFlags;
    return mContactFlags;
}

// 0x5842A0 (слот 23) - драйвер под-шагов: слоты 24, {25, 26, 27, (28 | 30,31,32)}, 33.
// Возврат - слот, который заполняют слоты 24/25/28/33; при отказе слота 24 - 0.
int MovingItem::RunSubSteps(int32 flags) {
    int32 stepOut = 0;
    if (BeginStep(flags, &stepOut)) {
        int32 keepGoing;
        do {
            EndStep(&stepOut);
            SetNewM(1.0f);
            MoveItem213(flags);
            if (mStepContactResult != 0) {
                // mStepFraction уходит вторым аргументом как есть - там лежит 1.0f.
                MoveItem23(flags, mStepFraction);
                ApplySubStepImpulse(flags);
                keepGoing = StepContinues();
            } else {
                keepGoing = MoveItem22(&stepOut);
            }
        } while (keepGoing);
        FinishStep(&stepOut);
    }
    mAltSel = 0;
    return stepOut;
}

// 0x5820C0 (слот 24) - подготовка серии под-шагов. dt роняется во float один раз;
// клампы срабатывают на упорядоченном "больше", NaN уходит мимо.
int MovingItem::BeginStep(int32 flags, int32* out) {
    *out = 0;
    if (mIsHitStep != 0) {
        return 0;
    }
    if ((flags & kStepHit) != 0) {
        mIsHitStep = 1;
    }
    mAltSel            = 1;
    mStepFlags         = flags;
    mStepRotationAngle = (float)mStepRotation.Length();

    const float dt     = (float)GetClampedFrameDt();
    mStepFraction      = 1.0f;
    mFrameDt           = dt;
    mRemainingDt       = dt;
    mStepContactResult = 0;
    mSubStepBudget     = gPhysSubStepBudget;
    mIsWithinBudget    = 0;
    mSubStepBonus      = gPhysSubStepBonus;
    mIsOnSupport       = 0;

    // Предмет, которым правит внешний источник, получает бюджет -1, локальный - 0; в
    // обоих случаях порог добирается единицей из mSubStepBonus.
    if (mIsGuest != 0) {
        if (mIsHitStep != 0) {
            mSubStepBudget = -1;
            mSubStepBonus  = 1;
        }
    } else {
        if (mIsHitStep != 0) {
            mSubStepBudget = 0;
            mSubStepBonus  = 1;
        }
    }

    // Качество шага режется, когда кадр рисуется дольше доли собственного dt.
    const int32 clampFar  = (mIsViewerAttached != 0) ? 2 : 1;
    const int32 clampNear = (mIsViewerAttached != 0) ? 3 : 2;
    const double half     = (double)dt * 0.5;
    if (gFrameDrawTimePrev > half || gFrameDrawTime > half) {
        if (mSubStepBudget > clampFar) {
            mSubStepBudget = clampFar;
        }
    } else {
        const double part = (double)dt * 0.3;
        if (gFrameDrawTimePrev > part || gFrameDrawTime > part) {
            if (mSubStepBudget > clampNear) {
                mSubStepBudget = clampNear;
            }
        }
    }

    // Снимок прошлого кадра расходится в три пары матриц шага.
    mStepPose          = mPrevPosMatrix;
    mStepPoseInv       = mPrevPosMatrixInv;
    mPosMatrixAlt      = mPrevPosMatrix;
    mPosMatrixAltInv   = mPrevPosMatrixInv;
    mSubStepStartPose  = mPrevPosMatrix;
    mBlockAlt          = mPrevBlock;
    mSubStepStartBlock = mPrevBlock;

    mPreCollisionVelocity = gZeroVector;
    mSubStepIndex         = 0;
    *out                  = 1;
    mAnchorHitType        = kAnchorNone;
    mAnchorDamage         = 0.0f;

    // Один цикл на пять итераций чистит и вектор из mSubStepAngularVelocities, и точку с
    // нормалью соответствующего ColPoint'а.
    for (int32 i = 0; i < 5; ++i) {
        mSubStepAngularVelocities[i]   = gZeroVector;
        mSubStepContacts[i].mHitPoint  = gZeroVector;
        mSubStepContacts[i].mHitNormal = gZeroVector;
    }
    return 1;
}

// 0x5823E0 (слот 25). Сравнение знаковое, результат строго 0/1.
void MovingItem::EndStep(int32* out) {
    *out            = 0;
    mIsWithinBudget = (mSubStepIndex <= mSubStepBudget) ? 1 : 0;

    mSubStepStartBlock = mBlockAlt;
    mIsOnSupport       = 0;
    mSubStepStartPose  = mPosMatrixAlt;

    // Седловая точка переносится полным трансформом матрицы шага.
    mStepSaddlePoint = mStepPose.TransformPoint(mSaddlePointLocal);

    mStepStartPos = mStepPose.pos;
}

// 0x582520 (слот 26, "MoveItem_2_1_set_newM#1") - матрица шага и обратная к ней.
// Угол читает mStepFraction из поля.
void MovingItem::SetNewM(float dt) {
    mStepFraction = dt;

    // Трансляция шага - V*dt.
    const Matrix translation = Matrix::Translation(dt * mStepTranslation.x,
        dt * mStepTranslation.y,
        dt * mStepTranslation.z);

    // Поворот вокруг mStepRotation на |W|*множитель, ось проходит через ноль.
    const float angle     = mStepRotationAngle * mStepFraction;
    const Matrix rotation = Matrix::RotationAboutAxis(
        gZeroVector.x, gZeroVector.y, gZeroVector.z, mStepRotation, angle);

    // Ветка по mIsOnSupport выбирает, к какой позе шаг пристраивается: ненулевое -
    // альтернативная поза, иначе снимок прошлого кадра. Цепочка левоассоциативна.
    if (mIsOnSupport != 0) {
        mStepPose = (rotation * mPosMatrixAlt) * translation;
    } else {
        mStepPose = (rotation * mPrevPosMatrix) * translation;
    }
    mStepPoseInv = mStepPose.GetInverse();

    Check_V_len(&mStepPose.pos, "MoveItem_2_1_set_newM#1", 15000.0f);
}

// 0x582740 (слот 27, "MoveItem_2_1_3") - вытолкнуть позицию шага из препятствия.
// Выталкивание идёт только при упорядоченном "порог > dot" (dot неокруглённый).
void MovingItem::MoveItem213(int32 flags) {
    if (mSubStepIndex > 0) {
        const ColPoint& col = mStepContact;

        const double dot = (dVector3(mStepSaddlePoint) - dVector3(col.mHitPoint)).Dot(dVector3(col.mHitNormal));

        // 0.01 - зазор над полуразмером бокса.
        if ((double)mBoxHalfLenB + 0.01 > dot) {
            const float push = (float)(((double)mBoxHalfLenB - dot) + 0.01);
            mStepPose.pos    = col.mHitNormal * push + mStepStartPos;
        }
    }

    mAnchorType   = kAnchorNone;
    mStepFraction = 1.0f;
    ClearAnchorWindow(); // окно якоря 0x4BC..0x583

    Check_V_len(&mStepPose.pos, "MoveItem_2_1_3#1", 15000.0f);

    // Результат слота 17 - маска состояния контакта, по которой слот 23 выбирает ветку
    // цикла.
    float contactProjection = 0.0f;
    mStepContactResult      = ResolveContact(&mStepPose, &mStepFraction, &contactProjection, &mStepContact, flags);
}

// 0x5828A0 (слот 28, "_MovingItem::MoveItem_2_2") - признак "под-шаг начат".
int MovingItem::MoveItem22(int32* out) {
    if (mStepContactResult != 0) {
        // WriteLogError не возвращается: *out не пишется.
        WriteLogError("_MovingItem::MoveItem_2_2() :MI.restry!=0 ");
    }
    *out = mSubStepIndex != 0;
    return 0;
}

// 0x583CC0 (слот 29). Работа идёт только при упорядоченном "|d|*0.05 > dot"; NaN
// уводит наружу без записи.
void MovingItem::ComputeStepDelta() {
    // Множитель шага: при непустом mIsOnSupport берётся альтернативный слот dt.
    const float speed = (mIsOnSupport != 0) ? mRemainingDt : mFrameDt;

    // Ось поворота шага = W * speed.
    mStepRotation      = mAngularVelocity * speed;
    mStepRotationAngle = static_cast<float>(mStepRotation.Length());

    mStepTranslation = mVelocity * speed;
    ExcludeStepIntoItemContacts();
}

// Удар предмет-предмет мягкий и сближение не гасит: без этого каждый следующий под-шаг
// снова упирается в того же соседа, бюджет под-шагов кончается, и теряется весь шаг,
// включая ход вдоль борта. Скорость не меняется - вычитается только ход шага.
void MovingItem::ExcludeStepIntoItemContacts() {
    const int32 last = std::min(mSubStepIndex, static_cast<int32>(std::size(mSubStepContacts)) - 1);
    for (int32 i = 0; i <= last; ++i) {
        const ColPoint& c = mSubStepContacts[i];
        if (ValidateRegistryPtr(static_cast<MovingItem*>(c.mHitOwner)) == nullptr) {
            continue;
        }
        Vector3 n = c.mHitNormal;
        if ((c.mHitPoint - mPosMatrixAlt.pos).DotD(n) > 0.0) {
            n *= -1.0f;
        }
        const double into = mStepTranslation.DotD(n);
        if (into < 0.0) {
            mStepTranslation -= n * static_cast<float>(into);
        }
    }
}

// 0x582BB0 (слот 30, "Item::MoveItem_2_3") - главный шаг интегрирования под-шага:
// снимок контакта в кольцо mSubStepAngularVelocities / mSubStepContacts, сборка новой
// позы mPosMatrixAlt (поворот вокруг оси шага + трансляция), выталкивание из
// проникновения по собственной точке контакта, восстановление сохранённых полей
// шага, комната для нового отрезка, гашение скоростей на (1-dt) и разбор упора:
// стена / предмет / якорь.
// Множитель 0.1f при отступе по нормали - float. Кольца индексируются mSubStepIndex
// без проверки границы: при штатном бюджете (4, бонус 0) индекс не выходит за 4,
// больший бюджет затрёт соседние поля.
void MovingItem::MoveItem23(int32 flags, float dt) {
    const int32 step = mSubStepIndex;

    // Кольцо снимков под-шага: ось вращения и полный ColPoint контакта.
    mSubStepAngularVelocities[step] = mAngularVelocity;
    mSubStepContacts[step]          = mStepContact;

    Check_V_len(&mStepContact.mHitPoint, "MoveItem_2_3 #1 MI.col.p \n", 10000.0f);
    Check_V_len(&mStepContact.mHitNormal, "MoveItem_2_3 #1 MI.col.n \n", 2.0f);

    if (mStepContactResult != 0) {
        OnContact(&mStepContact); // слот 40
    }

    if (mLastContact.mHitOwner == nullptr) {
        if (mLastContact.mHitNormal.z > 0.7 && (mContactFlags & kContactAnchor) == 0) {
            mIsOnSupport = 1;
        }
        if (mLastContact.mHitOwner == nullptr) {
            const ShapeParams* const shape = mLastContact.mHitShapeParams;
            if (shape != nullptr && shape->mFlags == 1 && (mContactFlags & kContactAnchor) == 0) {
                mGroundProbeNormal = mLastContact.mHitNormal;
                mGroundProbePoint  = mLastContact.mHitPoint;
            }
        }
    }

    // Множитель затухания
    const float damp = 1.0f - dt;
    mStepFraction    = dt;
    mRemainingDt     = damp * mRemainingDt;

    mLastContact = mStepContact;
    mContactFlags |= kContactHit;
    const double tick = GetGameTickCount();
    mStepContactKinds |= kStepContactAny;
    mLastContactTime = static_cast<float>(tick);

    // Снимки, которые тело восстановит после сборки позы.
    Vector3 stepMove         = mStepTranslation;
    Vector3 stepAxis         = mStepRotation;
    const float savedAxisLen = mStepRotationAngle;

    Matrix newPose;
    if (mIsOnSupport != 0) {
        mStepRotationAngle = static_cast<float>(mStepRotation.Length());

        const Vector3 t    = mStepTranslation * dt;
        const Matrix trans = Matrix::Translation(t.x, t.y, t.z);

        const float angle = dt * mStepRotationAngle;
        const Matrix spin = Matrix::RotationAboutAxis(gZeroVector.x, gZeroVector.y, gZeroVector.z, mStepRotation, angle);
        newPose           = (spin * mSubStepStartPose) * trans;
    } else {
        // Относительный сдвиг mStepPose от mPrevPosMatrix - в трансляцию (stepMove) и ось
        // поворота (stepAxis).
        ExtractPoseDelta(&mStepPose, &mPrevPosMatrix, &mPrevPosMatrixInv, &stepMove, &stepAxis);
        const float axisLen = static_cast<float>(stepAxis.Length());

        const Vector3 t    = stepMove * dt;
        const Matrix trans = Matrix::Translation(t.x, t.y, t.z);

        const float angle = axisLen * dt;
        const Matrix spin = Matrix::RotationAboutAxis(gZeroVector.x, gZeroVector.y, gZeroVector.z, stepAxis, angle);
        newPose           = (spin * mPrevPosMatrix) * trans;
    }
    mPosMatrixAlt = newPose;

    // Сосед по контакту, проверенный по реестру движущихся предметов.
    MovingItem* const neighbour = MovingItem::ValidateRegistryPtr(
        static_cast<MovingItem*>(mLastContact.mHitOwner));

    // Глубина и массив дистанций не инициализируются: при mShapeKind != 2 проба выходит,
    // не тронув приёмники, а читаются они только при hitCount != 0.
    float penetration;
    float probeDists[20];
    // Предметы без бокса до MovingBox::NextBoxPoint не доходят: проба гейтит работу по
    // mShapeKind == 2.
    const int32 hitCount = ProbeBoxPointsAgainstOwnHit(
        static_cast<MovingBox*>(this), &mPosMatrixAlt, &penetration, probeDists);

    Check_V_len(&mPosMatrixAlt.pos, "MoveItem_2_3 #2 MI.goodM.v[3] \n", 10000.0f);

    if (hitCount != 0) {
        // Глубина выталкивания: обычный порог 0.01, "на опоре" - 0.001.
        float pushDist = static_cast<float>(0.01 - penetration);
        if (mIsOnSupport != 0) {
            pushDist = static_cast<float>(0.001 - penetration);
        }
        float pushRaw   = pushDist;
        Vector3 pushDir = mLastContact.mHitNormal;

        Vector3 ground = ProbeGroundBelow(); // слот 55

        // Косинус между нормалью контакта и нормалью опоры; наружу уходит только в лог.
        const double cosA = pushDir.DotD(ground);

        // Часть нормали контакта, касательная к опоре: (g x n) x g
        const Vector3 nxy = ground.Cross(pushDir).Cross(ground);

        if (!(cosA >= -0.7)) { // и при NaN
            pushDist = 0.0f;
            // Нижнее тело стопки уходит вбок по опоре на ту же глубину: иначе верхняя машина остаётся на нём
            const double sideLen = nxy.Length();
            if (neighbour != nullptr && sideLen > kPairPushMinSide && pushRaw > 0.0f) {
                pushDir  = nxy / static_cast<float>(sideLen);
                pushDist = static_cast<float>(pushRaw / sideLen);
            }
        } else if (!(cosA >= 0.0)) { // и при NaN
            // Длина считается в double.
            const double inv = 1.0 / nxy.Length();
            pushDir          = nxy * static_cast<float>(inv);

            const double scaled = inv * pushDist;
            pushRaw             = static_cast<float>(scaled);
            pushDist            = static_cast<float>(scaled);
            if (scaled > 0.5) { // только упорядоченное ">"
                pushDist = 0.5f;
            }
        }

        if (neighbour != nullptr) {
            pushDist = std::min(pushDist, gPhysicsSettings.pairPushMax);
        }
        mPosMatrixAlt.pos += pushDir * pushDist;

        if (Check_V(&mPosMatrixAlt.pos, 10000.0f)) {
            char dest[252];
            std::sprintf(dest,
                "\n  mMetr=%f sMetr=%f depth1=%f d1=%f dxy=%f mult=%f, "
                "\n  Nsdvig=%f %f %f, Ngr=%f %f %f",
                0.001,
                0.01,
                static_cast<double>(penetration),
                static_cast<double>(pushDist),
                static_cast<double>(pushRaw),
                cosA,
                static_cast<double>(pushDir.x),
                static_cast<double>(pushDir.y),
                static_cast<double>(pushDir.z),
                static_cast<double>(ground.x),
                static_cast<double>(ground.y),
                static_cast<double>(ground.z));

            const double invLen = 1.0 / nxy.Length();
            char nxyText[252];
            std::sprintf(nxyText, "\n  Nxy=%f %f %f, _cos_a=%f", static_cast<double>(nxy.x), static_cast<double>(nxy.y), static_cast<double>(nxy.z), invLen);

            char modelText[200];
            std::snprintf(modelText, sizeof(modelText), "\n  %s mass=%f Ml.v[3]=%f %f %f", static_cast<BlockAnmObj*>(this)->mModel->mName, static_cast<double>(mMass), static_cast<double>(mPrevPosMatrix.pos.x), static_cast<double>(mPrevPosMatrix.pos.y), static_cast<double>(mPrevPosMatrix.pos.z));

            char msg[1000];
            std::sprintf(msg, "\nMoveItem_2_3 #3 MI.goodM.v[3] = %f %f %f %s%s%s", static_cast<double>(mPosMatrixAlt.pos.x), static_cast<double>(mPosMatrixAlt.pos.y), static_cast<double>(mPosMatrixAlt.pos.z), dest, nxyText, modelText);
            WriteLogError(msg);
        }
    }

    // Возврат сохранённых полей шага (в ветке ExtractPoseDelta там уже новые значения -
    // так поза шага и попадает в mStepTranslation/mStepRotation).
    mStepTranslation   = stepMove;
    mStepRotation      = stepAxis;
    mStepRotationAngle = savedAxisLen;

    mPosMatrixAltInv = mPosMatrixAlt.GetInverse();
    mBlockAlt        = ResolveRoomForBoxSegment(static_cast<BlockContainer*>(mSubStepStartBlock),
        &mSubStepStartPose.pos,
        &mPosMatrixAlt.pos);
    if (mBlockAlt == nullptr) {
        mBlockAlt = mSubStepStartBlock;
        CreateNode(1); // слот 7
    }

    // Гашение скоростей на (1-dt).
    Vector3 dampedV = mVelocity - mDeltaVelocity * damp;
    Vector3 dampedW = mAngularVelocity - mDeltaAngularVelocity * damp;

    mDeltaVelocity *= dt;
    mDeltaAngularVelocity *= dt;

    SetV(&dampedV, "V-ts_dV*(1-enableIterMove)");    // слот 36
    SetIW(&dampedW, "iW-ts_diW*(1-enableIterMove)"); // слот 37

    if (mSubStepIndex > mSubStepBudget) {            // знаковое
        return;
    }

    // Опорная пара матриц для разбора упора: при непустой маске контакта -
    // свежая поза под-шага, иначе снимок прошлого кадра.
    if (mStepContactResult > 0) {
        mCollisionPose    = mPosMatrixAlt;
        mCollisionPoseInv = mPosMatrixAltInv;
    } else {
        mCollisionPose    = mPrevPosMatrix;
        mCollisionPoseInv = mPrevPosMatrixInv;
    }
    mPreCollisionVelocity = mVelocity;

    if ((flags & kStepDetailFull) != 0) {
        PerformWallCollision(this, &mLastContact, &mPosMatrixA);
        return;
    }
    if (mShapeKind == kShapeBall && mLastContact.mHitOwner == nullptr) {
        // Режим формы 1 = MOVE_BOX_AS_BALL.
        PerformBallWallCollision(this, &mLastContact, &mPosMatrixA);
        return;
    }
    if (neighbour != nullptr) {
        if (mIsWithinBudget != 0) {
            // Удар "предмет о предмет"; маска контакта и множитель шага уходят третьим и
            // четвёртым аргументами.
            ResolveItemVsItemContact(this, &mLastContact, mStepContactResult, mStepFraction);
        }
        mStepContactKinds |= kStepContactItem;
        return;
    }
    if ((mContactFlags & kContactAnchor) != 0) {
        mStepContactKinds |= kStepContactAnchor;
        // Гнущиеся столбы/знаки; при отказе обычный "гладкий" удар о стену.
        if (ProcessAnchorCollision() == 0) {
            PerformItemWallSmoothCollision(this, &mLastContact.mHitPoint, &mLastContact.mHitNormal);
        }
        mContactFlags &= ~kContactAnchor;
        return;
    }

    mStepContactKinds |= kStepContactWall;

    // Плечо контакта относительно опорной позы.
    const Vector3 arm        = mLastContact.mHitPoint - mCollisionPose.pos;
    const Vector3 deadNormal = arm.Normalized(); // результат не используется
    (void)deadNormal;

    // Доколлизионная угловая скорость: ниже её меняют слоты 36/37 внутри
    // PerformItemWall*Collision.
    const Vector3 mw = mCollisionPose.TransformDir(mAngularVelocity);

    // Скорость точки контакта: V + ((M*w) x arm).
    const Vector3 pointVel = mw.Cross(arm) + mVelocity;
    const float approach   = pointVel.Dot(arm);

    // "Жёсткий" удар - только при полном наборе упорядоченных условий.
    if ((flags & kStepNoRoughHit) == 0 &&
        (mStepContactResult & kContactKindA) == 0 &&
        (GetGameTickCount() - mLastItemHitTime) >= 1.0 &&
        mLastContact.mHitNormal.z >= 0.6 &&
        mIsHitStep == 0 &&
        !(approach > 0.0f)) {
        PerformItemWallRoughCollision(this, &mLastContact.mHitPoint, &mLastContact.mHitNormal);
        return;
    }

    const Vector3 responsePoint = WallResponsePoint();
    PerformItemWallSmoothCollision(this, &responsePoint, &mLastContact.mHitNormal);

    // Назад по кольцу контактов - до первого, чей владелец уже не в реестре.
    int32 prev = mSubStepIndex;
    if (prev > 0) {
        --prev;
        if (prev < 0) { // недостижимо
            prev = mSubStepIndex;
        } else {
            while (MovingItem::ValidateRegistryPtr(
                       static_cast<MovingItem*>(mSubStepContacts[prev].mHitOwner)) != nullptr) {
                --prev;
                if (prev < 0) {
                    prev = mSubStepIndex;
                    break;
                }
            }
        }
    }
    if (prev == mSubStepIndex) {
        return;
    }

    const int32 last       = mSubStepIndex;
    const Vector3 between  = mSubStepContacts[last].mHitPoint - mSubStepContacts[prev].mHitPoint;
    const Vector3 slideDir = between.Normalized();

    const Vector3& contactN = mSubStepContacts[last].mHitNormal;
    const Vector3 tangent   = slideDir.Cross(contactN);

    // Угловая скорость перечитывается: её только что изменил слот 37 внутри
    // PerformItemWallSmoothCollision.
    const Vector3 curW = mAngularVelocity;

    const double wDot = curW.DotD(tangent);
    const double aDot = mSubStepAngularVelocities[last].DotD(tangent);

    // Выход при упорядоченном ">=", NaN продолжает работу.
    if (aDot * wDot >= 0.0) {
        return;
    }
    if (std::fabs(wDot) >= 0.1) {
        return;
    }

    // Двойное векторное произведение (tangent x w) x tangent.
    Vector3 newW = tangent.Cross(curW).Cross(tangent);

    // Касательная часть скорости плюс отступ 0.1f по нормали.
    Vector3 newV = contactN.Cross(mVelocity).Cross(contactN) + contactN * 0.1f;

    SetIW(&newW, "after pmwsc #1"); // слот 37
    SetV(&newV, "after pmwsc #2");  // слот 36
}

// 0x583BB0 (слот 31) - импульс за под-шаг. Масса кладётся в локаль; бит 4 аргумента
// читается до неё.
void MovingItem::ApplySubStepImpulse(int32 flags) {
    if (mSubStepIndex > mSubStepBudget) {
        return;
    }
    if ((flags & kStepDetailFull) != 0) {
        return;
    }

    const float mass = mMass;
    Vector3 impulse  = (mVelocity - mPreCollisionVelocity) * mass;

    // Точка приложения.
    Vector3 point = mStepContact.mHitPoint;

    if ((mStepContactResult & kContactSoft) != 0) {
        impulse *= 0.1f;
    }

    ApplyImpulse(&point, &impulse); // слот 41
    ComputeStepDelta();             // слот 29
}

// 0x583FB0 (слот 32). Инкремент mSubStepIndex до сравнения; сравнение знаковое,
// результат 0 или 1.
int MovingItem::StepContinues() {
    mSubStepIndex = mSubStepIndex + 1;
    return mSubStepIndex <= mSubStepBudget + mSubStepBonus ? 1 : 0;
}

bool MovingItem::HasItemContact() {
    return ValidateRegistryPtr(static_cast<MovingItem*>(mLastContact.mHitOwner)) != nullptr;
}

bool MovingItem::HasLateralItemContact() {
    return std::fabs(mLastContact.mHitNormal.z) <= kSupportNormalZ && HasItemContact();
}

// Тело, которое каждый под-шаг заново находит тот же контакт (скольжение по грани-углу,
// прижатие к стене), при откате висело бы на месте со своей скоростью. Поза под-шага уже
// вытолкнута из контакта; у стены она берётся не дальше keptPoseMaxShift от начала шага, у земли
// (нормаль вверх) - на любом расстоянии: выталкивание из земли не ограничено.
bool MovingItem::CanKeepSubStepPose() const {
    for (const Vector3* row : {&mPosMatrixAlt.right, &mPosMatrixAlt.front, &mPosMatrixAlt.up, &mPosMatrixAlt.pos}) {
        if (!std::isfinite(row->x) || !std::isfinite(row->y) || !std::isfinite(row->z)) {
            return false;
        }
    }
    // mLastContact хранит контакт прошлых под-шагов: без бита попадания в этом шаге контакта с землёй нет
    if ((mContactFlags & kContactHit) == 0) {
        return false;
    }
    if (mLastContact.mHitNormal.z > gItemWallSettings.groundNormalZ) {
        return true;
    }
    const double maxShift = gItemWallSettings.keptPoseMaxShift;
    return (mPosMatrixAlt.pos - mPrevPosMatrix.pos).LengthSq() < maxShift * maxShift;
}

// Удар бортом о мир у машины на подвеске прикладывается на высоте центра масс. Точки
// борта сидят низко, а инерция крена кузова мала: удар кренит машину, кузов ложится
// на точки у дороги, и гладкий удар о дорогу гасит их ход вниз линейной скоростью -
// машину подбрасывает. Лобовые удары тангаж сохраняют.
Vector3 MovingItem::WallResponsePoint() const {
    const Vector3& point  = mLastContact.mHitPoint;
    const Vector3& normal = mLastContact.mHitNormal;
    if (!mOnWheelSuspension || std::fabs(normal.z) > kSupportNormalZ) {
        return point;
    }
    const double side  = std::fabs(normal.DotD(mCollisionPose.right));
    const double front = std::fabs(normal.DotD(mCollisionPose.front));
    if (!(side > front)) {
        return point;
    }
    const double height = (point - mCollisionPose.pos).DotD(gWorldUp);
    return point - gWorldUp * static_cast<float>(height);
}

// 0x583FE0 (слот 33) - закрыть шаг: принять позу, пересадить предмет в комнату,
// пересчитать угловую скорость из момента импульса и заклампить её. NaN-длина
// проходит мимо обоих клампов и мимо пересчёта mAngularMomentum. *out пишется только
// в ветке "под-шаги кончились".
void MovingItem::FinishStep(int32* out) {
    if (mSubStepIndex > mSubStepBudget + mSubStepBonus) {
        // Бюджет под-шагов исчерпан: поза откатывается на снимок прошлого кадра. Если
        // последний под-шаг остановил сосед, стена или земля, берётся поза последнего
        // под-шага - откат на прошлый кадр замораживал бы машину целиком.
        *out = 1;
        if (HasItemContact() || CanKeepSubStepPose()) {
            mBlockA     = mBlockAlt;
            mPosMatrixA = mPosMatrixAlt;
        } else {
            mBlockA     = mPrevBlock;
            mPosMatrixA = mPrevPosMatrix;
        }
    } else {
        // Обычный финиш: поза берётся из матрицы шага, комната ищется отрезком "поза
        // прошлого кадра -> позиция шага".
        BlockBase* room = FindRoomForSegment(static_cast<BlockContainer*>(mPrevBlock),
            &mPrevPosMatrix.pos,
            &mStepPose.pos,
            mRoomTransitionName);
        mBlockA         = room;
        if (room == nullptr) {
            mBlockA = mPrevBlock;
            CreateNode(1); // слот 7
        }
        mSpeed      = static_cast<float>(mVelocity.Length());
        mPosMatrixA = mStepPose;
    }
    mPosMatrixInv = mPosMatrixA.GetInverse();

    // Угловая скорость из момента импульса: (mPosMatrixInv * L) / mInertia.
    mAngularVelocity = mPosMatrixInv.TransformDir(mAngularMomentum) / mInertia;

    const double len  = mAngularVelocity.Length();
    const Vector3 raw = mAngularVelocity;
    bool clamped      = false;

    if (len > 35.0f) {
        // Жёсткий кламп: длина приводится к 20.0f.
        mAngularVelocity = raw * static_cast<float>(20.0f / len);
        clamped          = true;
    } else if (len > 5.0f) {
        // Мягкий кламп: длина сжимается вдвое сверх 5.0f.
        const double t   = (len - 5.0f) * 0.5f + 5.0f;
        mAngularVelocity = raw * static_cast<float>(t / len);
        clamped          = true;
    }

    if (clamped) {
        // Момент импульса пересобирается по заклампленной скорости.
        mAngularMomentum = mPosMatrixA.TransformDir(mAngularVelocity * mInertia);
    }

    // Слот 38 (set_wMP) зовётся в любом случае.
    SetWMP(&mAngularMomentum, nullptr);

    mDeltaVelocity        = gZeroVector;
    mDeltaAngularVelocity = gZeroVector;
    mIsHitStep            = 0;
    MakeOut1();
}

// 0x580FE0 (слот 34, "set_Pos") - принять комнату и позу.
void MovingItem::SetPos(void* room, const Matrix* pose) {
    mBlockA     = static_cast<BlockBase*>(room);
    mPosMatrixA = *pose;

    // Ортонормировка позы через разложение/сборку; разбирается исходный аргумент, а не
    // только что записанная mPosMatrixA.
    double px, py, pz, rx, ry, rz;
    pose->GetPosAndRot(&px, &py, &pz, &rx, &ry, &rz);
    mPosMatrixA   = Matrix::FromPosAndRot(px, py, pz, rx, ry, rz);
    mPosMatrixInv = mPosMatrixA.GetInverse();

    // Угловая скорость из момента импульса: (mPosMatrixInv * L) / mInertia. Слагаемые
    // идут ((up * L.z) + (front * L.y)) + (right * L.x) с одним округлением на
    // компоненту - ровно Matrix::TransformDir.
    mAngularVelocity = mPosMatrixInv.TransformDir(mAngularMomentum) / mInertia;

    // Копии в блок состояния бокса.
    mBoxBlock        = mBlockA;
    mBoxPosMatrix    = mPosMatrixA;
    mBoxPosMatrixInv = mPosMatrixInv;
}

// 0x5811B0 (слот 35) - принять позу с санитарной проверкой высоты: z ниже -2000 (и
// NaN) заменяется на -1000. Слоты 36/37/34/15 зовутся виртуально - у придорожных
// предметов и у машин таблицы разные.
int32 MovingItem::SetPoseSafe(void* room, Matrix* pose) {
    if (!(pose->pos.z >= -2000.0f)) {
        pose->pos.z = -1000.0f;
        SetV(&gZeroVector, "set_Pos#1");
        SetIW(&gZeroVector, "set_Pos#2");
    }
    SetPos(room, pose);
    return PlaceInRoom();
}

// Общая диагностическая шапка слотов 36 и 37: имя блока-модели привязанного узла и
// имя комнаты предмета.
void MovingItem::FormatPoseInfo(char* dest) {
    const char* const modelName = static_cast<BlockAnmObj*>(mAttachBlock)->mModel->mName;

    if (gViewerInstance != nullptr) {
        std::sprintf(dest,
            "\n%s mass=%f room=%s \npos=%6.3f %6.3f %6.3f\n"
            "VIEW room=%s pos=%6.3f %6.3f %6.3f",
            modelName,
            mMass,
            mBlockA->mName,
            mPosMatrixA.pos.x,
            mPosMatrixA.pos.y,
            mPosMatrixA.pos.z,
            gCurrentRoomName,
            gCameraPos.x,
            gCameraPos.y,
            gCameraPos.z);
    } else {
        std::sprintf(dest,
            "\n%s mass=%f room=%s \npos=%6.3f %6.3f %6.3f\nno VIEW",
            modelName,
            mMass,
            mBlockA->mName,
            mPosMatrixA.pos.x,
            mPosMatrixA.pos.y,
            mPosMatrixA.pos.z);
    }
}

void MovingItem::SetV(const Vector3* v, const char* context) {
    mVelocity = *v;

    // Тот же порог разлёта 150, что у make_out#1. Сообщение собирается, только если
    // проверка Check_V_len по XY провалится
    const Vector3 velocityXY {mVelocity.x, mVelocity.y, 0.0f};
    if (Check_V(&velocityXY, 150.0f)) {
        char poseInfo[300];
        FormatPoseInfo(poseInfo);

        const char* ctx = context;
        const char* sep;
        if (context != nullptr) {
            sep = "\n";
        } else {
            // При context == nullptr разделителем уходит не строка, а gPoolFreeLists - массив
            // голов freelist пулового аллокатора. Печатается пусто, только пока первый dword
            // (класс размера 0, который не аллоцируется) остаётся нулём.
            sep = gPoolFreeListsText;
            ctx = sep;
        }

        char message[500];
        std::sprintf(message, "%s%s\n_MovingItem::set_V %s ", ctx, sep, poseInfo);
        Check_V_len(&mVelocity, message, 150.0f);
    }

    mBoxVelocity = mVelocity;
    // mSpeed и mBoxSpeed получают одно и то же округление.
    const float len = (float)mVelocity.Length();
    mSpeed          = len;
    mBoxSpeed       = len;
}

// 0x5813B0 (слот 37, "_MovingItem::set_iW") - принять угловую скорость.
void MovingItem::SetIW(const Vector3* w, const char* context) {
    if (Check_V(w, 10.0f) == 0) {
        mAngularVelocity = *w;
    } else {
        char poseInfo[300];
        FormatPoseInfo(poseInfo);

        const char* ctx = context;
        const char* sep;
        if (context != nullptr) {
            sep = "\n";
        } else {
            // Тот же разделитель gPoolFreeLists, что и в set_V.
            sep = gPoolFreeListsText;
            ctx = sep;
        }

        char message[500];
        std::snprintf(message, sizeof(message), "_MovingItem::set_iW\n%s %s %s", ctx, sep, poseInfo);

        if (Check_V(w, 10000.0f) != 0) {
            // Величина невменяема даже по верхнему порогу: только запись в лог,
            // mAngularVelocity не меняется.
            Check_V_len(w, message, 10000.0f);
        } else {
            // Иначе принимаем только направление, длиной ровно 10.0f.
            mAngularVelocity = w->Normalized() * 10.0f;
        }
    }

    // Момент импульса из угловой скорости: (mAngularVelocity .* mInertia), повёрнутое
    // матрицей позы.
    mAngularMomentum = mPosMatrixA.TransformDir(mAngularVelocity * mInertia);

    mBoxAngularVelocity = mAngularVelocity;
    mBoxAngularMomentum = mAngularMomentum;
}

// 0x581650 (слот 38, "_MovingItem::set_wMP") - принять момент импульса.
void MovingItem::SetWMP(const Vector3* w, const char* context) {
    mAngularMomentum = *w;

    // Угловая скорость из момента импульса - тот же порядок пар, что у слота 34.
    mAngularVelocity = mPosMatrixInv.TransformDir(mAngularMomentum) / mInertia;

    const char* ctx = context;
    const char* sep;
    if (context != nullptr) {
        sep = "\n";
    } else {
        sep = gPoolFreeListsText;
        ctx = sep;
    }

    char message[300];
    std::snprintf(message, sizeof(message), "_MovingItem::set_wMP\n%s %s", ctx, sep);

    Check_V_len(&mAngularVelocity, message, 50.0f);

    mBoxAngularVelocity = mAngularVelocity;
    mBoxAngularMomentum = mAngularMomentum;
}

// 0x52B640 (слот 39)
void MovingItem::SetViewerAttachedFlag(int32 v) {
    mIsViewerAttached = v;
}

// 0x5E1690 (слот 40) - пустое тело.
void MovingItem::OnContact(ColPoint*) {
}

namespace {

constexpr double kSlavePi = 3.141592653589793;

void LogSlavePose(const char* tag, const char* modelName, const Matrix& space, const Vector3& pos) {
    WriteWarnLog(tag);
    char dest[100];
    std::sprintf(dest, "  %s_M0 %6.3f %6.3f %6.3f ", modelName, space.pos.x, space.pos.y, space.pos.z);
    WriteWarnLog(dest);
    std::sprintf(dest, "  %s_M %6.3f %6.3f %6.3f ", modelName, pos.x, pos.y, pos.z);
    WriteWarnLog(dest);
}

// Сдвинуть угол target на 2pi так, чтобы разность с ref легла в [-pi, pi].
void UnwrapAngleTo(float& target, float ref) {
    const double diff = target - ref;
    if (!(std::fabs(diff) > kSlavePi)) {
        return;
    }
    if (diff > kSlavePi) {
        target = static_cast<float>(target - 2.0 * kSlavePi);
    }
    if (target - ref < -kSlavePi) {
        target = static_cast<float>(target + 2.0 * kSlavePi);
    }
}

} // namespace

// 0x5867C0
void MovingItem::RunAfterSRMIEvents() {
    if (!mIsGuest) {
        return;
    }
    Matrix spaceMatrix;
    static_cast<BlockAnmObj*>(mAttachBlock)->mSpace->CopyMatrix(&spaceMatrix);
    BlockAnmObj* const block    = this;
    const char* const modelName = block->mModel->mName;
    char text[100];
    if (gPrintSlave) {
        WriteWarnLog("run_after_SRMIEvents");
        std::sprintf(text, "  %s_time %6.3f", modelName, gViewProvider->mTimePassed);
        WriteWarnLog(text);
        std::sprintf(text, "  %s_M0 %6.3f %6.3f %6.3f ", modelName, spaceMatrix.pos.x, spaceMatrix.pos.y, spaceMatrix.pos.z);
        WriteWarnLog(text);
    }

    const Matrix out = mBodyMatrix * spaceMatrix;
    // NaN-сдвиг цель не обновляет. Запись ставит позу до шага предмета, к этому месту
    // сдвига уже нет: при воспроизведении цель идёт за позой всегда
    if (gMenuControls->GetRecordPlayState() > kRecordOn || (out.pos - mPosMatrixA.pos).LengthSq() > 0.0001) {
        mNetTargetPose            = spaceMatrix;
        mNetTargetTime            = static_cast<float>(gViewProvider->mTimePassed);
        mNetTargetVelocity        = mVelocity;
        mNetTargetAngularVelocity = mAngularVelocity;
    }
    if (gPrintSlave) {
        std::sprintf(text, "  %s_UpdTime %6.3f", modelName, mNetTargetTime);
        WriteWarnLog(text);
        std::sprintf(text, "  %s_slaveM %6.3f %6.3f %6.3f", modelName, mNetTargetPose.pos.x, mNetTargetPose.pos.y, mNetTargetPose.pos.z);
        WriteWarnLog(text);
        std::sprintf(text, "  %s_M %6.3f %6.3f %6.3f", modelName, mPosMatrixA.pos.x, mPosMatrixA.pos.y, mPosMatrixA.pos.z);
        WriteWarnLog(text);
    }

    SetV(&mVelocity, "_MovingItem::run_after_SRMIEvents #1");
    SetIW(&mAngularVelocity, "_MovingItem::run_after_SRMIEvents #2");
    if (mContactFlags || mHadContact) {
        mStepPhase = kStepPlacing;
        PlaceInRoom();
        mContactFlags = 0;
    }
}

// 0x586D80 ("Item::slave_run")
void MovingItem::SlaveRun() {
    mStepPhase = kStepRunning;
    UpdateNeighbours();
    const float dt = static_cast<float>(GetClampedFrameDt());

    BlockAnmObj* const block    = this;
    const char* const modelName = block->mModel->mName;
    Matrix spaceMatrix;
    static_cast<BlockAnmObj*>(mAttachBlock)->mSpace->CopyMatrix(&spaceMatrix);

    Matrix out            = mBodyMatrix * spaceMatrix;
    const Matrix prevBody = mBodyMatrixInv * mPrevPosMatrix;
    if (gPrintSlave != 0) {
        LogSlavePose("slave_run#1", modelName, spaceMatrix, mPosMatrixA.pos);
    }

    auto adoptPose = [&]() {
        mPosMatrixA      = out;
        mPosMatrixInv    = mPosMatrixA.GetInverse();
        mAngularVelocity = mPosMatrixInv.TransformDir(mAngularMomentum) / mInertia;
        mBlockA          = ResolveRoomForBoxSegment(static_cast<BlockContainer*>(block->GetRoot()),
            &spaceMatrix.pos,
            &mPosMatrixA.pos);
    };

    if (gMenuControls->GetRecordPlayState() > kRecordOn) {
        adoptPose();
    } else {
        if ((mBoxFlags & kBoxGuestCollides) != 0) {
            int32 i = 0;
            for (; i < 6; ++i) {
                const MovingItem* const neighbour = mNeighbours[i];
                // NaN-дистанция тоже засчитывается
                if (neighbour && neighbour->mIsViewerAttached && !(mNeighbourDistSq[i] >= 10000.0f)) {
                    break;
                }
            }
            if (i != 6) {
                // Позиция подтягивается к сетевой цели mNetTargetPose тем сильнее, чем
                // короче собственный шаг относительно расстояния до неё.
                const Vector3 step     = mVelocity * dt;
                const Vector3 toTarget = mNetTargetPose.pos - prevBody.pos;
                const float dist       = static_cast<float>(toTarget.Length());
                // NaN уходит в ветку без подтяжки
                if (dist > 0.01) {
                    double k = step.Length() / dist * 5.0f;
                    k        = k / (k + 1.0);
                    out.pos  = step * static_cast<float>(k) + mPrevPosMatrix.pos + toTarget * static_cast<float>((1.0 - k) * dt * 10.0);
                } else {
                    out.pos = step + mPrevPosMatrix.pos;
                }

                float px = 0.0f, py = 0.0f, pz = 0.0f;
                float rx = 0.0f, ry = 0.0f, rz = 0.0f;
                Vector3 targetRot {};
                prevBody.GetPosAndRot(&px, &py, &pz, &rx, &ry, &rz);
                mNetTargetPose.GetPosAndRot(&px, &py, &pz, &targetRot.x, &targetRot.y, &targetRot.z);
                const float keep = static_cast<float>(std::pow(0.6, GetClampedFrameDt() * 10.0));
                UnwrapAngleTo(targetRot.x, rx);
                UnwrapAngleTo(targetRot.y, ry);
                UnwrapAngleTo(targetRot.z, rz);
                const double pull = 1.0 - keep;
                out               = Matrix::FromPosAndRot(out.pos.x, out.pos.y, out.pos.z, static_cast<float>(rx * keep + pull * targetRot.x), static_cast<float>(ry * keep + pull * targetRot.y), static_cast<float>(rz * keep + pull * targetRot.z));
            }
        }

        // Локальный расчёт рядом с соседом может увести предмет от сетевой позы
        // (застрял в препятствии, которого владелец не касался). За порогом
        // расхождения предмет идёт к сетевой позе без столкновений, пока не
        // окажется рядом с ней
        static const float kNetDriftLimit  = 6.0f;
        static const float kNetDriftClosed = 1.0f;
        const float drift                  = static_cast<float>((mNetTargetPose.pos - prevBody.pos).Length());
        if (drift > kNetDriftLimit) {
            mNetCatchUp = true;
        } else if (drift < kNetDriftClosed) {
            mNetCatchUp = false;
        }

        bool touching = false;
        if ((mBoxFlags & kBoxGuestCollides) != 0 && !mNetCatchUp) {
            for (int32 i = 0; i < 6; ++i) {
                const MovingItem* const neighbour = mNeighbours[i];
                if (!neighbour || !neighbour->mIsViewerAttached) {
                    continue;
                }
                const double reach = ((neighbour->mBoxSpeed + mBoxSpeed) * dt + neighbour->mBoxRadius + mBoxRadius) * 1.5;
                // NaN-дальность соседа пропускается, а NaN-сдвиг засчитывает контакт
                if (reach > std::sqrt(mNeighbourDistSq[i]) && !((dVector3(out.pos) - dVector3(mPrevPosMatrix.pos)).LengthSq() > 100.0)) {
                    touching = true;
                    break;
                }
            }
        }

        if (touching) {
            ExtractPoseDelta(&out, &mPrevPosMatrix, &mPrevPosMatrixInv, &mStepTranslation, &mStepRotation);
            int32 dtBits;
            std::memcpy(&dtBits, &dt, sizeof(dtBits));
            RunStep(dtBits, 0);
        } else {
            adoptPose();
            mContactFlags     = 0;
            mHadContact       = 0;
            mStepContactKinds = 0;
            if ((mBoxFlags & kBoxGuestCollides) != 0) {
                PlaceInRoom();
            }
        }

        if (gViewProvider->mTimePassed - mNetTargetTime > 1.0) {
            const float speed = static_cast<float>(mVelocity.Length());
            const float spin  = static_cast<float>(mAngularVelocity.Length());
            double newSpeed   = speed - dt * 3.0f;
            float newSpin     = spin - dt;
            if (!(newSpeed >= 0.0)) {
                newSpeed = 0.0;
            }
            if (!(newSpin >= 0.0f)) {
                newSpin = 0.0f;
            }
            if (speed > 0.0f) {
                mVelocity *= static_cast<float>(newSpeed / speed);
            }
            if (spin > 0.0f) {
                mAngularVelocity *= newSpin / spin;
            }
            mAngularMomentum = mPosMatrixA.TransformDir(mAngularVelocity * mInertia);
        }
    }

    SavePrevState();
    MakeOut1();
    AddNodeToManager(1);
    if (gPrintSlave != 0) {
        static_cast<BlockAnmObj*>(mAttachBlock)->mSpace->CopyMatrix(&spaceMatrix);
        LogSlavePose("slave_run#2", modelName, spaceMatrix, mPosMatrixA.pos);
    }
    mStepPhase = kStepIdle;
}

// 0x5C3910 (слот 41) - пустое тело; работу делает переопределение MovingBox.
void MovingItem::ApplyImpulse(Vector3* dir, Vector3* impulse) {
}

// 0x586450 (слот 42, "_MovingBox::receiveHit#2/#3") - приём удара в полной форме:
// скорости приходят снаружи (сетевой пакет либо слот 44). Подброс не клампится;
// poseMatrix не читается.
void MovingItem::ReceiveHit(ColPoint* col, MovingItem* other, float force, Matrix* poseMatrix, Vector3* velocity, Vector3* angVelocity) {
    // Копия пришедшей линейной скорости - её же тело потом отдаёт слоту 36.
    Vector3 newVelocity = *velocity;

    if (mIsAwake == 0) {
        // Предмет спал: разбудить задачу и объявить об этом в сеть.
        AddNodeToManager(1);
        mIsAwake = 1;
        SendNetWake(); // слот 52

        // Подброс вверх, пропорциональный модулю пришедшей скорости.
        const double lift = velocity->Length() * 0.2 + 0.05;
        const Vector3 up  = gWorldUp * static_cast<float>(lift);
        newVelocity += up;
    }

    // mHadContact здесь не пишется, в отличие от слота 43.
    const int32 eventFlags = mContactFlags | kContactReceivedHit;
    mSleepRequested        = 0;
    mContactFlags          = eventFlags;
    mLastContactTime       = static_cast<float>(GetGameTickCount());

    // Точка контакта пишется как есть, нормаль - с обратным знаком (удар пришёл
    // навстречу), владелец запроса - ударивший предмет.
    mLastContact.mHitPoint  = col->mHitPoint;
    mLastContact.mHitNormal = -col->mHitNormal;
    mLastContact.mHitOwner  = other;

    SetV(&newVelocity, "_MovingBox::receiveHit#2"); // слот 36
    SetIW(angVelocity, "_MovingBox::receiveHit#3"); // слот 37

    // Скорости читаются уже после санации слотами 36/37.
    mStepTranslation = mVelocity * force;
    mStepRotation    = mAngularVelocity * force;

    // Слот 20 получает биты force первым аргументом и единицу вторым - побитово, как у
    // RunStep.
    int32 forceBits;
    std::memcpy(&forceBits, &force, sizeof(forceBits));
    RunStep(forceBits, 1);

    // Слот 40 базы пустой; аргументом уходит адрес собственного ColPoint'а.
    OnContact(&mLastContact);

    // У слота 42 отметка времени ставится после слота 40, у слота 43 - до него.
    mLastItemHitTime = static_cast<float>(GetGameTickCount());
}

// 0x5861C0 (слот 43, "_MovingBox::receiveHit #1") - приём удара в короткой форме:
// скорости предмет досчитывает сам. Подброс клампится на 0.5 только при
// упорядоченном "v > 0.5", NaN проходит мимо клампа.
void MovingItem::ReceiveHitLocal(ColPoint* col, MovingItem* other, float force) {
    if (mIsAwake == 0) {
        AddNodeToManager(1);
        mIsAwake = 1;
        SendNetWake(); // слот 52

        // Подброс считается в double.
        double lift = mVelocity.Length() * 0.2;
        if (lift > 0.5) {
            lift = 0.5;
        }
        lift += 0.05;

        const Vector3 up = gWorldUp * static_cast<float>(lift);
        mVelocity += up;

        SetV(&mVelocity, "_MovingBox::receiveHit #1"); // слот 36
    }

    // Здесь, в отличие от слота 42, взведённые биты уезжают и в mHadContact.
    const int32 eventFlags = mContactFlags | kContactReceivedHit;
    mSleepRequested        = 0;
    mContactFlags          = eventFlags;
    mHadContact            = eventFlags;
    mLastContactTime       = static_cast<float>(GetGameTickCount());

    mLastContact.mHitPoint  = col->mHitPoint;
    mLastContact.mHitNormal = -col->mHitNormal;
    mLastContact.mHitOwner  = other;

    // Масса берётся в локаль до расчёта импульса.
    const float mass = mMass;
    Vector3 impulse  = (mVelocity - mPrevVelocity) * mass;

    ApplyImpulse(&col->mHitPoint, &impulse); // слот 41

    mStepTranslation = mVelocity * force;
    mStepRotation    = mAngularVelocity * force;

    int32 forceBits;
    std::memcpy(&forceBits, &force, sizeof(forceBits));
    RunStep(forceBits, 1);

    mLastItemHitTime = static_cast<float>(GetGameTickCount());
    OnContact(&mLastContact);
}

// 0x585F50 (слот 44) - сетевой приёмник удара. Пакет: +0x00 netId отправителя,
// +0x04 ColPoint (0xD0), +0xD4 сила удара, +0xD8 матрица позы (0x30), +0x108 и
// +0x114 - два вектора.
void MovingItem::OnNetHit(void* msg) {
    MovingItemHitBody body;
    std::memcpy(&body, msg, sizeof(body));

    ColPoint col;
    col.mHitPoint  = body.mHitPoint;
    col.mHitNormal = body.mHitNormal;

    const int32 senderId = body.mSenderNetId;
    const float force    = body.mForce;
    Matrix poseMatrix    = body.mPose;
    Vector3 velocity     = body.mVelocity;
    Vector3 angVelocity  = body.mAngularVelocity;

    // Обход реестра - та же идиома, что в ProcessMovingItemNetMessage.
    ListItem* link = gMovingBoxRegistry;
    while (link != nullptr) {
        SelfListItem* const node = static_cast<SelfListItem*>(link);
        if (!node) {
            break;
        }
        MovingItem* const item = static_cast<MovingItem*>(node);
        if (item->mNetMessageId == senderId) {
            ReceiveHit(&col, item, force, &poseMatrix, &velocity, &angVelocity); // слот 42
            return;
        }
        link = node->mNext;
    }
}

// 0x586670 (слот 45). Слот 48 зовётся у соседа, первым аргументом уходит наш this.
void MovingItem::NotifyItem(MovingItem* other, int32 param) {
    if (other->mIsGuest == 0) {
        other->OnNotify(this, param);
    }
}

// 0x5866B0 (слот 46). netId лежит на +8, а не на +0, как у остальных отправителей
// ветки: пакет до предмета не доходит.
void MovingItem::SendNetNotify(int32 kind, int32 param) {
    int32 payload[4];
    payload[0] = 2;
    payload[1] = kind;
    payload[2] = mNetMessageId;
    payload[3] = param;

    InetMessage msg;
    msg.AddDataBlock(gInetMsgIdBase, payload, static_cast<int32>(sizeof(payload)));
    gViewProvider->SendMsgToAllPlayers(&msg);
}

// 0x586760 (слот 47) - по msg[+8] найти узел в реестре и отдать его своему слоту 48
// вместе с msg[+0xC]. Диспатч идёт по нашей таблице, а не по таблице найденного узла.
void MovingItem::OnNetNotify(void* msg) {
    const int32* const words = static_cast<const int32*>(msg);
    const int32 key          = words[2];
    const int32 param        = words[3];

    ListItem* link = gMovingBoxRegistry;
    while (link != nullptr) {
        SelfListItem* const node = static_cast<SelfListItem*>(link);
        if (!node) {
            break;
        }
        MovingItem* const item = static_cast<MovingItem*>(node);
        if (item->mNetMessageId == key) {
            OnNotify(item, param);
            return;
        }
        link = node->mNext;
    }
}

// 0x5866A0 (слот 48) - пустое тело.
void MovingItem::OnNotify(MovingItem* sender, int32 param) {
}

// 0x586C60 (слот 49). Расхождение netId только пишется в лог, разбор пакета идёт
// дальше. 1 -> слот 44, 3 -> слот 54, 4 -> слот 53, 12 -> ReceiveSignFall, прочие -
// возврат 0.
int MovingItem::ReceiveNetMessage(void* msg) {
    int32* const words = static_cast<int32*>(msg);
    if (words[0] != mNetMessageId) {
        WriteLogError("_MovingItem::receiveNetMessage():receivednetid!=netID");
    }
    char* const payload = static_cast<char*>(msg) + 8;
    switch (words[1]) {
        case kItemMsgHit:
            OnNetHit(payload); // слот 44
            return 1;
        case kItemMsgWake:
            OnNetWake();
            return 1;
        case kItemMsgSleep:
            OnNetSleep();
            return 1;
        case kItemMsgSignFall:
            ReceiveSignFall(payload);
            return 1;
        default:
            return 0;
    }
}

// 0x586BC0; this не читается. Пакет: C-строка имени блока-пространства и сразу за её
// нулём - матрица 0x30 байт. Лог при strlen >= 100 фатален, поэтому до strcpy в буфер
// 100 байт длинное имя не доходит.
void MovingItem::ReceiveSignFall(const char* data) {
    const size_t len = std::strlen(data);
    if (static_cast<int32>(len) >= 100) {
        WriteLogError("_MovingItem::receiveSignFall(): strlen>=100");
    }
    char name[100];
    std::strcpy(name, data);
    Matrix pose;
    std::memcpy(&pose, data + len + 1, sizeof(pose));
    BlockBase* const block = BlockContainer::FindBlockByName(nullptr, name);
    if (block != nullptr) {
        SetBlockSpaceMatrix(static_cast<BlockSpace*>(block), BlockSpace::kMatrixSet, &pose);
    }
}

// 0x585D20 (слот 50) - "нанести удар другому предмету".
void MovingItem::SendHit(MovingItem* target, ColPoint* col, float force) {
    if (target->mIsGuest == 0) {
        // Цель считает свою физику сама: масштабируем ей вектор шага прямо в полях и отдаём
        // короткую форму приёма удара.
        target->mStepTranslation = target->mVelocity * force;
        target->mStepRotation    = target->mAngularVelocity * force;
        target->ReceiveHitLocal(col, this, force); // слот 43
        return;
    }

    // Целью правит внешний источник - удар уходит в сеть
    MovingItemHitRecord record {};
    record.mTargetNetId           = target->mNetMessageId;
    record.mSubType               = kItemMsgHit;
    record.mBody.mSenderNetId     = mNetMessageId;
    record.mBody.mHitPoint        = col->mHitPoint;
    record.mBody.mHitNormal       = col->mHitNormal;
    record.mBody.mForce           = force;
    record.mBody.mPose            = target->GetPosMatrix();
    record.mBody.mVelocity        = target->mVelocity;
    record.mBody.mAngularVelocity = target->mAngularVelocity;

    InetMessage msg;
    msg.AddDataBlock(gInetMsgIdBase, &record, static_cast<int32>(sizeof(record)));
    gViewProvider->SendMsgToAllPlayers(&msg);
}

// 0x586100 (слот 51) и 0x586060 (слот 52) - два коротких объявления в сеть: слот 52
// без гейта по mIsGuest, подтипы kItemMsgSleep и kItemMsgWake.
void MovingItem::SendNetSleep() {
    if (mIsGuest != 0) {
        return;
    }

    int32 payload[2];
    payload[0] = mNetMessageId;
    payload[1] = kItemMsgSleep;

    InetMessage msg;
    msg.AddDataBlock(gInetMsgIdBase, payload, static_cast<int32>(sizeof(payload)));
    gViewProvider->SendMsgToAllPlayers(&msg);
}

void MovingItem::SendNetWake() {
    int32 payload[2];
    payload[0] = mNetMessageId;
    payload[1] = kItemMsgWake;

    InetMessage msg;
    msg.AddDataBlock(gInetMsgIdBase, payload, static_cast<int32>(sizeof(payload)));
    gViewProvider->SendMsgToAllPlayers(&msg);
}

// 0x5861A0 - общее тело слотов 53 и 54: пробуждение задачи под гейтом mIsAwake.
void MovingItem::OnNetSleep() {
    if (mIsAwake != 0) {
        return;
    }
    mIsAwake = 1;
    AddNodeToManager(1);
}

// Второй слот того же тела.
void MovingItem::OnNetWake() {
    if (mIsAwake != 0) {
        return;
    }
    mIsAwake = 1;
    AddNodeToManager(1);
}

// 0x5828E0 (слот 55). Кэш: пока квадрат расстояния до прошлой точки контакта
// mGroundProbePoint меньше 1.5 * mRadius (не квадрата), отдаётся прошлая нормаль
// mGroundProbeNormal; NaN кэш не берёт. Иначе короткая проба вниз на 10 * mRadius,
// при промахе - длинная [pos + 100 * up, pos - 100 * up]. Попадание обновляет обе
// ячейки.
Vector3 MovingItem::ProbeGroundBelow() {
    const Vector3& pos  = mPosMatrixA.pos;
    const double distSq = (mGroundProbePoint - pos).LengthSq();
    if ((double)mRadius * 1.5 > distSq) {
        return mGroundProbeNormal;
    }

    Vector3 hitNormal;
    Vector3 hitPoint;
    {
        const Vector3 bottom = pos - gWorldUp * mRadius * 10.0f;
        if ((ProbeSegmentOrSweepHit(mBlockA, nullptr, 0.0f, &pos, &bottom, &hitPoint, &hitNormal) & kColHit) != 0) {
            mGroundProbePoint  = hitPoint;
            mGroundProbeNormal = hitNormal;
            return mGroundProbeNormal;
        }
    }

    const Vector3 up100  = gWorldUp * 100.0f;
    const Vector3 bottom = pos - up100;
    const Vector3 top    = pos + up100;
    if ((ProbeSegmentOrSweepHit(mBlockA, nullptr, 0.0f, &top, &bottom, &hitPoint, &hitNormal) & kColHit) != 0) {
        mGroundProbeNormal = hitNormal;
        mGroundProbePoint  = hitPoint;
    }
    return mGroundProbeNormal;
}

// 0x586D20. Сюда идут все пакеты msgId gInetMsgIdBase, в том числе каждый кадр
// (горячий путь воспроизведения). Ключ поиска - первый dword payload'а: так кладут
// netId SendNetSleep / SendNetWake / Vehicle::SendNetPhysicsState. Пакеты
// SendNetNotify (netId на +8) здесь теряются.
int32 ProcessMovingItemNetMessage(int32 msgId, char* data) {
    if (msgId != gInetMsgIdBase) {
        return 0;
    }

    // data разыменовывается без проверки.
    const int32 netId = *reinterpret_cast<const int32*>(data);

    // Обход реестра: список хранит указатели на звено подобъекта SelfListItem, проверок
    // на шаге две - по звену и по узлу.
    ListItem* link = gMovingBoxRegistry;
    while (link != nullptr) {
        SelfListItem* const node = static_cast<SelfListItem*>(link);
        if (!node) { // вырожденный хэндл даёт нулевой узел
            break;
        }
        MovingItem* const item = static_cast<MovingItem*>(node);
        if (item->mNetMessageId == netId) {
            item->ReceiveNetMessage(data); // слот 49; результат не читается
            return 1;
        }
        link = node->mNext;
    }
    return 0;
}
