#include "game/items/MovingBox.h"

#include "core/GameClock.h"
#include "core/Log.h"
#include "core/SelfListItem.h"           // подобъект-звено реестра по task+0x178
#include "game/blocks/BlockContainer.h"  // корень отрезка FindRoomForSegment
#include "game/blocks/BlockRef.h"        // BlockRef::SetActiveList - применение износа
#include "game/blocks/BlockRoom.h"       // полный тип для static_cast вниз по иерархии
#include "game/blocks/BlockSpace.h"
#include "game/core/TheGame.h"           // полный тип: ctor'ы берут члены-реестры SyncGame
#include "game/items/ContactCollector.h" // стековый сборщик контактов ветки слота 17
#include "game/items/TreeBox.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/carv/Car_V.h" // Check_V_len (валидатор длины скорости)
#include "game/vrstate/ModuleRegistry.h"
#include "game/vrstate/VrStateMod.h"
#include "game/vrstate/VrStateObj.h"
#include "game/world/CollisionQuery.h" // ProbeSegmentForRoom
// Полный тип VehicleWearRecord нужен для delete[] в ~MovingBox.
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/wear/VehicleWearRecord.h"
#include "graphics/GfxSurface.h"
#include "graphics/Renderer.h"
#include "math/EngineAxes.h"
#include "math/SolveQuadratic.h"
#include "math/dVector3.h"
#include "net/InetMessage.h" // gInetMsgIdBase (база id сообщений сессии)

#include <cmath>
#include <cstdio>
#include <cstring>
#include <new>

ListItem* gMovingBoxRegistry = nullptr; // 0x6F655C

namespace {

// Ускорение свободного падения (знак в константе).
const float kGravityAccel = -9.8f;

const float kColMissDepth = -1000.0f;

// Косинус между нормалью попадания и осью кузова вверх, выше которого поверхность -
// опора под колёсной точкой.
const float kWheelPointSupportCos = 0.7f;

// Реестр движущихся объектов: счётчик приоритета и битовая карта занятых слотов.
const int32 kMovingPriorityFirst = 100;
const int32 kMovingSlotCount     = 300;
// Номер приоритета, до которого счётчик не должен дорасти
const int32 kMovingPriorityLimit = 400;
int32 gMovingPriority            = kMovingPriorityFirst; // 0x67D10C
uint8 gMovingSlotUsed[308]       = {};                   // 0x6F6404
// 0x6F6640 - флаг отладки: обнуляется в InitNetIds и нигде не взводится, поэтому
// гейтимая им диагностика слота 17 не исполняется.
int32 gMovingNetMsgCounter = 0;
// 0x6F6588 - назначение не установлено; читают слоты 18 и Move3, слот 21 обнуляет.
int32 gDword6F6588 = 0;

// 0x57C9B0 - выдать идентификатор движущегося объекта: инкремент счётчика, затем
// поиск первого свободного слота; нашёлся - пометить и вернуть его номер,
// иначе вернуть текущий счётчик.
int32 AllocMovingPriority() {
    gMovingPriority = gMovingPriority + 1;
    for (int32 i = 0; i < kMovingSlotCount; ++i) {
        if (gMovingSlotUsed[i] == 0) {
            gMovingSlotUsed[i] = 1;
            gMovingPriority    = i + kMovingPriorityFirst;
            return gMovingPriority;
        }
    }
    return gMovingPriority;
}

// 0x57C9F0 - освободить слот приоритета по идентификатору.
void ReleaseMovingPriority(int32 id) {
    gMovingSlotUsed[id - kMovingPriorityFirst] = 0;
}

} // namespace

// 0x587BE0 - вычистить ссылки на умирающий предмет из шести контактных слотов
// чужого предмета реестра. Реестр общий для всей ветки, в том числе для предметов
// без бокса, поэтому тип - MovingItem.
void MovingItem::ClearBoxReference(MovingItem* dying) {
    for (int32 i = 0; i < 6; ++i) {
        if (mNeighbours[i] == dying) {
            mNeighbours[i] = nullptr;
        }
    }
}

namespace {

// --- Проходы-сборщики ветки слота 17 "по умолчанию" --------------------------

// 0x4E6B64 - сегментный запрос по статике "obj" без владельца (colFlags =
// kColQueryGeometry). mHitOwner и mRoomBlock не трогаются.
int32 QuerySceneSegmentObj(BlockContainer* root, const Vector3* from, const Vector3* to, ColPoint* q) {
    q->mMatrix      = gIdentityMatrix;
    q->mSegStart    = *from;
    q->mSegEnd      = *to;
    q->mRadius      = 0.0f;
    q->mQueryObject = nullptr;
    const int32 r   = TraceObjCollision(root, kColQueryGeometry, *q);
    if ((r & kColHit) == 0) {
        return 0;
    }
    return r;
}

// 0x5895E0 - по каждой точке бокса отрезок "поза -> шаг" (при бите 0x200 - "центр
// позы -> точка", только mColPoints) пробуется сценой, затем, если не отсекла
// плоскость mRoadPoint/mRoadSideNormal (биты 0x10/0x20), статикой "obj". Попадание -
// запись в сборщик и в mColQueries[idx - 1]. Сборщик полон (>= 63) - точки
// дочитываются вхолостую. Возврат - число записанных попаданий.
// Доля шага: |hit - top|^2 (double) делится на |seg|^2, уроненный во float; при
// |seg|^2 < 1e-9 доля остаётся 0.
int32 CollectBoxPointContactsAll(MovingItem* self, Matrix* stepMatrix, ContactCollector* out, int32 flags) {
    MovingBox* const box = static_cast<MovingBox*>(self);
    ColPoint q;
    BlockBase* const root = box->GetBlock();
    Vector3 pt;
    const Matrix pose = box->GetPosMatrix();
    int32 added       = 0;
    for (;;) {
        const int32 centerMode = flags & MovingItem::kStepFromCenter;
        const int32 idx        = centerMode != 0 ? box->NextBoxPointColPoint_(&pt)
                                                 : box->NextBoxPoint(&pt);
        if (idx == 0) {
            return added;
        }

        Vector3 top;
        Vector3 bottom;
        BlockContainer* room;
        if (centerMode != 0) {
            top    = pose.pos;
            bottom = pose.TransformPoint(pt);
            room   = static_cast<BlockContainer*>(root);
        } else {
            top    = pose.TransformPoint(pt);
            bottom = stepMatrix->TransformPoint(pt);
            room   = ResolveRoomForBoxSegment(static_cast<BlockContainer*>(root), &pose.pos, &top);
        }
        if (room == nullptr) {
            room = static_cast<BlockContainer*>(root); // читается до Destroy
            box->Destroy();
        }

        // Колёсная точка машины на подвеске не опирается на поверхность под шиной:
        // опору держат колёса Car_V. Иначе крен на подвеске кладёт кузов этими точками
        // на дорогу, и удар о неё подбрасывает машину. Боковые касания остаются.
        const bool wheelPoint = box->IsOnWheelSuspension() &&
                                (centerMode != 0 || box->mPointWalkMode == MovingBox::kWalkColPoints) &&
                                box->mColPointKinds[idx - 1] == MovingBox::kColPointKindWheel;
        const auto dropWheelSupport = [&](int32 r) {
            if (wheelPoint && (r & kColHit) != 0 && q.mHitNormal.DotD(pose.up) > kWheelPointSupportCos) {
                q.mHitOwner = nullptr;
                return 0;
            }
            return r;
        };

        int32 hit = dropWheelSupport(ProbeSceneSegment(room, &top, &bottom, &q));
        if (hit == 0) {
            bool skipObj = false;
            if ((flags & MovingItem::kStepOnRoad) != 0) {
                const Vector3& cp   = box->mRoadPoint;
                const Vector3& cn   = box->mRoadSideNormal;
                double d1           = (top - cp).DotD(cn);
                float d2            = (float)(bottom - cp).DotD(cn);
                const int32 absMode = box->mIsRoadTwoWay;
                if (absMode != 0) {
                    d1 = std::fabs(d1);
                    d2 = std::fabs(d2);
                }
                const double lim = (double)box->mRoadHalfWidth - 0.5f;
                if (!(d1 >= lim) && !(d2 >= lim)) {
                    if (absMode != 0) {
                        if (d1 > 0.0 && d2 > 0.0) {
                            skipObj = true;
                        }
                    } else if (d1 > 0.5f && d2 > 0.5f) {
                        skipObj = true;
                    }
                }
                if (!skipObj && (flags & MovingItem::kStepLateralLimit) != 0) {
                    Vector3 c = box->mRoadDir.Cross(cn);
                    if (!(c.DotD(gWorldUp) >= 0.0)) {
                        c *= -1.0f;
                    }
                    if ((bottom - cp).DotD(c) > box->mRoadObjHeightLimit) {
                        skipObj = true;
                    }
                }
            }
            if (!skipObj) {
                hit = dropWheelSupport(QuerySceneSegmentObj(room, &top, &bottom, &q));
            }
        }

        const int32 c = out->mCount;
        if (c >= 63) {
            while (box->NextBoxPoint(&pt) != 0) {
            }
            return added;
        }
        out->mOwner[c]    = (hit & kColHit) != 0 ? 1 : 0;
        out->mFraction[c] = 1.0f;
        if (out->mOwner[c] == 0) {
            continue;
        }
        out->mFraction[c] = 0.0f;
        ++added;
        out->mPoints[c]           = q.mHitPoint;
        out->mNormals[c]          = q.mHitNormal;
        out->mKindIndex[c]        = idx - 1;
        box->mColQueries[idx - 1] = q;
        out->mHitOwners[c]        = q.mHitOwner;

        const Vector3 seg   = q.mSegEnd - top;
        const Vector3 toHit = q.mHitPoint - top;
        out->mProjection[c] = (float)(q.mHitPoint - bottom).DotD(q.mHitNormal);

        const float segSq  = seg.Dot(seg);
        const double hitSq = toHit.DotD(toHit);
        if (!(segSq >= 1.0e-9)) {
            out->mCount = out->mCount + 1;
            continue;
        }
        double ratio = hitSq / segSq;
        if (ratio > 1.0) {
            ratio = 1.0f;
        }
        out->mFraction[c] = (float)std::sqrt(ratio);
        out->mCount       = out->mCount + 1;
    }
}

// 0x589E10 - гасит kStepFromCenter и уходит в CollectBoxPointContactsAll.
int32 CollectBoxPointContacts(MovingItem* self, Matrix* stepMatrix, ContactCollector* out, int32 flags) {
    return CollectBoxPointContactsAll(self, stepMatrix, out, flags & ~MovingItem::kStepFromCenter);
}

// 0x589FC0 ("try_box_node_arr") - точки бокса box отрезками "поза -> шаг" против
// модели предмета other в её системе. У бокса-other сперва отсев по габариту XY, а при
// промахе модели - проба его плоскостями. Попадание - запись в out с признаком mode;
// при mode > 0 задет other, и запрос ещё уходит в mColQueries бокса. Возврат - число записей.
int32 CollectBoxNodeContacts(MovingBox* box, const Matrix* step, ContactCollector* out, MovingItem* other, int32 mode) {
    ColPoint q;
    const Matrix pose = box->GetPosMatrix();

    Vector3 pt {};
    int32 added = 0;
    int32 idx   = box->NextBoxPoint(&pt);
    if (idx == 0) {
        return 0;
    }
    for (;;) {
        if (out->mCount >= 63) {
            while (box->NextBoxPoint(&pt) != 0) {
            }
            return added;
        }

        int32 hitFlags       = 0;
        const Vector3 top    = pose.TransformPoint(pt);
        const Vector3 bottom = step->TransformPoint(pt);

        if (other->mShapeKind != MovingItem::kShapeBox || static_cast<MovingBox*>(other)->SegmentNearBoxXY(&top, &bottom) != 0) {
            const Matrix model        = other->mBodyMatrixInv * other->GetPosMatrix();
            const Matrix modelInv     = model.GetInverse();
            const Vector3 localTop    = modelInv.TransformPoint(top);
            const Vector3 localBottom = modelInv.TransformPoint(bottom);
            hitFlags                  = QuerySegmentOnBlock(static_cast<BlockAnmObj*>(other)->mModel, &localTop, &localBottom, &q);
            const int32 hit           = hitFlags & kColHit;
            if (hit != 0) {
                const Vector3 hitPoint  = model.TransformPoint(q.mHitPoint);
                const Vector3 hitNormal = model.TransformDir(q.mHitNormal);
                // Нормаль проверяется ещё в системе модели
                if (Check_V(&hitPoint, 10000.0f) || Check_V(&q.mHitNormal, 2.0f)) {
                    const Matrix boxPose   = box->GetPosMatrix();
                    const Matrix otherPose = other->GetPosMatrix();

                    char colText[1000];
                    std::snprintf(colText, sizeof(colText), "  col.p=%f %f %f col.n=%f %f %f \n  m1=%f m2=%f", static_cast<double>(hitPoint.x), static_cast<double>(hitPoint.y), static_cast<double>(hitPoint.z), static_cast<double>(q.mHitNormal.x), static_cast<double>(q.mHitNormal.y), static_cast<double>(q.mHitNormal.z), static_cast<double>(box->mBoxMass), static_cast<double>(other->mBoxMass));

                    const float boxInerY   = box->mBoxInertia.y;
                    const float otherInerY = other->mBoxInertia.y;

                    char boxText[1000];
                    std::snprintf(boxText, sizeof(boxText), "\n%s \n  V1=%f %f %f iW1=%f %f %f \n  I1=%f %f %f\n  out.V1=%f %f %f out.iW1=%f %f %f \n  M1=%f %f %f \n  %f %f %f \n  %f %f %f \n  %f %f %f ", static_cast<BlockAnmObj*>(box)->mModel->mName, static_cast<double>(box->mVelocity.x), static_cast<double>(box->mVelocity.y), static_cast<double>(box->mVelocity.z), static_cast<double>(box->mAngularVelocity.x), static_cast<double>(box->mAngularVelocity.y), static_cast<double>(box->mAngularVelocity.z), static_cast<double>(box->mBoxInertia.x), static_cast<double>(boxInerY), static_cast<double>(box->mBoxInertia.z), static_cast<double>(box->mBoxVelocity.x), static_cast<double>(box->mBoxVelocity.y), static_cast<double>(box->mBoxVelocity.z), static_cast<double>(box->mBoxAngularVelocity.x), static_cast<double>(box->mBoxAngularVelocity.y), static_cast<double>(box->mBoxAngularVelocity.z), static_cast<double>(boxPose.right.x), static_cast<double>(boxPose.right.y), static_cast<double>(boxPose.right.z), static_cast<double>(boxPose.front.x), static_cast<double>(boxPose.front.y), static_cast<double>(boxPose.front.z), static_cast<double>(boxPose.up.x), static_cast<double>(boxPose.up.y), static_cast<double>(boxPose.up.z), static_cast<double>(boxPose.pos.x), static_cast<double>(boxPose.pos.y), static_cast<double>(boxPose.pos.z));

                    char otherText[1000];
                    std::snprintf(otherText, sizeof(otherText), "\n%s \n  V2=%f %f %f iW2=%f %f %f \n  I2=%f %f %f\n  out.V2 %f %f %f out.iW2=%f %f %f \n  M2=%f %f %f \n  %f %f %f \n  %f %f %f \n  %f %f %f \n  minodeMb3d=%f %f %f \n  %f %f %f \n  %f %f %f \n  %f %f %f ", static_cast<BlockAnmObj*>(other)->mModel->mName, static_cast<double>(other->mVelocity.x), static_cast<double>(other->mVelocity.y), static_cast<double>(other->mVelocity.z), static_cast<double>(other->mAngularVelocity.x), static_cast<double>(other->mAngularVelocity.y), static_cast<double>(other->mAngularVelocity.z), static_cast<double>(other->mBoxInertia.x), static_cast<double>(otherInerY), static_cast<double>(other->mBoxInertia.z), static_cast<double>(other->mBoxVelocity.x), static_cast<double>(other->mBoxVelocity.y), static_cast<double>(other->mBoxVelocity.z), static_cast<double>(other->mBoxAngularVelocity.x), static_cast<double>(other->mBoxAngularVelocity.y), static_cast<double>(other->mBoxAngularVelocity.z), static_cast<double>(otherPose.right.x), static_cast<double>(otherPose.right.y), static_cast<double>(otherPose.right.z), static_cast<double>(otherPose.front.x), static_cast<double>(otherPose.front.y), static_cast<double>(otherPose.front.z), static_cast<double>(otherPose.up.x), static_cast<double>(otherPose.up.y), static_cast<double>(otherPose.up.z), static_cast<double>(otherPose.pos.x), static_cast<double>(otherPose.pos.y), static_cast<double>(otherPose.pos.z), static_cast<double>(model.right.x), static_cast<double>(model.right.y), static_cast<double>(model.right.z), static_cast<double>(model.front.x), static_cast<double>(model.front.y), static_cast<double>(model.front.z), static_cast<double>(model.up.x), static_cast<double>(model.up.y), static_cast<double>(model.up.z), static_cast<double>(model.pos.x), static_cast<double>(model.pos.y), static_cast<double>(model.pos.z));

                    char msg[2000];
                    std::snprintf(msg, sizeof(msg), "try_box_node_arr \n%s%s%s", colText, boxText, otherText);
                    WriteLogError(msg);
                }
                q.mHitPoint  = hitPoint;
                q.mHitNormal = hitNormal;
                if (mode > 0) {
                    q.mHitOwner = other;
                } else {
                    q.mHitOwner = box;
                }
            }
            if (hit == 0 && other->mShapeKind == MovingItem::kShapeBox &&
                MovingBox::CheckSegmentInBox(&top, &bottom, static_cast<MovingBox*>(other), &q, 0.01f) != 0) {
                hitFlags = 1;
            }
        }

        const int32 c         = out->mCount;
        out->mOwner[c]        = ((hitFlags & kColHit) != 0 ? 1 : 0) * mode;
        out->mFraction[c]     = 1.0f;
        out->mFractionFull[c] = 1.0f;
        if (out->mOwner[c] != 0) {
            ++added;
            out->mFraction[c]     = 0.0f;
            out->mFractionFull[c] = 0.0f;
            out->mPoints[c]       = q.mHitPoint;
            out->mNormals[c]      = q.mHitNormal * static_cast<float>(mode);
            if (mode > 0) {
                out->mHitOwners[c]        = q.mHitOwner;
                box->mColQueries[idx - 1] = q;
            } else {
                out->mHitOwners[c] = box;
            }
            out->mKindIndex[c] = idx - 1;

            const Vector3 seg   = q.mSegEnd - top;
            const Vector3 toHit = q.mHitPoint - top;
            out->mProjection[c] = static_cast<float>((q.mHitPoint - bottom).DotD(q.mHitNormal));
            const float segSq   = static_cast<float>(seg.LengthSq());
            const double hitSq  = toHit.LengthSq();
            if (segSq >= 1.0e-7) {
                double ratio = hitSq / segSq;
                if (ratio > 1.0) {
                    ratio = 1.0f;
                }
                out->mFraction[c]     = static_cast<float>(std::sqrt(ratio));
                out->mFractionFull[c] = out->mFraction[c];
                const double gap      = std::sqrt(hitSq) - 0.01;
                if (gap > 0.0f) {
                    out->mFraction[c] = static_cast<float>(gap / std::sqrt(static_cast<double>(segSq)));
                } else {
                    out->mFraction[c] = 0.0f;
                }
            }
            out->mCount = out->mCount + 1;
        }

        idx = box->NextBoxPoint(&pt);
        if (idx == 0) {
            return added;
        }
    }
}

// 0x58ADD0 - контакты с соседями mNeighbours, пока сосед ближе порога mNeighbourDistSq
// (сумма радиусов плюс разница скоростей за кадр). Соседу-боксу - его точки против нашей
// модели (mode -1), соседу-шару - его центр как sharp-сфера; затем наши точки против его
// модели (mode 1). Записям первой части - матрица пространства "шаг относительно позы".
int32 CollectNeighbourContacts(MovingItem* self, Matrix* stepMatrix, ContactCollector* out) {
    MovingBox* const box = static_cast<MovingBox*>(self);
    int32 total          = 0;
    Matrix relStepInv    = gIdentityMatrix;
    bool relReady        = false;

    const float dt = static_cast<float>(GetClampedFrameDt());
    for (int32 i = 0; i < 6; ++i) {
        MovingItem* const nb = self->mNeighbours[i];
        if (nb == nullptr) {
            break;
        }
        const double reach = ((std::fabs(static_cast<double>(nb->mBoxVelocity.x) - self->mBoxVelocity.x) +
                                  std::fabs(static_cast<double>(nb->mBoxVelocity.y) - self->mBoxVelocity.y)) +
                                 std::fabs(static_cast<double>(nb->mBoxVelocity.z) - self->mBoxVelocity.z)) *
                                 dt +
                             nb->mBoxRadius + self->mBoxRadius;
        if (self->mNeighbourDistSq[i] > reach * reach) {
            break;
        }

        if (nb->mShapeKind == MovingItem::kShapeBox || nb->mShapeKind == MovingItem::kShapeBall) {
            const bool buildRel = !relReady;
            relReady            = true;
            if (buildRel) {
                const Matrix relStep = self->GetPoseInverse() * *stepMatrix;
                relStepInv           = relStep.GetInverse();
            }
            const Matrix nbPose = nb->GetPosMatrix();
            const Matrix nbRel  = nbPose * relStepInv;
            const int32 before  = out->mCount;
            if (nb->mShapeKind == MovingItem::kShapeBox) {
                total += CollectBoxNodeContacts(static_cast<MovingBox*>(nb), &nbRel, out, self, -1);
            } else if (nb->mShapeKind == MovingItem::kShapeBall) {
                const int32 n = AddSharpContactSphere(&nbPose.pos, &nbRel.pos, nb->mBoxRadius, out, self, -1);
                if (n != 0) {
                    total += n;
                    out->mHitOwners[out->mCount - 1] = nb;
                }
            }
            for (int32 k = before; k < out->mCount; ++k) {
                out->mMatrices[k] = relStepInv;
            }
        }

        total += CollectBoxNodeContacts(box, stepMatrix, out, nb, 1);
    }
    return total;
}

} // namespace

// 0x4E54B5
int32 QueryOwnedSegmentOnBlock(MovingItem* owner, BlockBase* block, const Vector3* from, const Vector3* to, ColPoint* q) {
    if (block == nullptr) {
        return 0;
    }
    q->mMatrix         = gIdentityMatrix;
    q->mSegStart       = *from;
    q->mSegEnd         = *to;
    q->mQueryObject    = owner;
    q->mHitOwner       = nullptr;
    q->mRoomBlock      = nullptr;
    q->mRadius         = 0.0f;
    q->mHitShapeParams = nullptr;
    return block->ProcessColPoint(kColQueryGeometry, *q);
}

namespace {

// 0x4E5888 - QueryOwnedSegmentOnBlock с переводом попадания в систему запроса.
int32 QueryOwnedSegmentMapped(MovingItem* owner, BlockBase* block, const Vector3* from, const Vector3* to, ColPoint* q) {
    if ((QueryOwnedSegmentOnBlock(owner, block, from, to, q) & kColHit) == 0) {
        return 0;
    }
    TransformHitToQuerySpace(*q);
    return 1;
}

} // namespace

// Реестр движущихся предметов: тела делят gMovingBoxRegistry / gMovingSlotUsed /
// gMovingPriority с конструктором и деструктором класса.

// 0x57C930
MovingItem* MovingItem::FindInRegistry(MovingItem* item) {
    // Реестр хранит указатели на звено ListItem подобъекта SelfListItem (вторая база
    // MovingItem). Проверки на nullptr две: по звену и по узлу.
    ListItem* link = gMovingBoxRegistry;
    while (link != nullptr) {
        SelfListItem* const node = static_cast<SelfListItem*>(link);
        if (!node) { // вырожденный хэндл даёт нулевой узел
            break;
        }
        MovingItem* const cur = static_cast<MovingItem*>(node);
        if (cur == item) {
            return cur;
        }
        link = node->mNext;
    }
    return nullptr;
}

// 0x57C960
MovingItem* MovingItem::ValidateRegistryPtr(MovingItem* item) {
    if (item == nullptr) {
        return nullptr;
    }
    return FindInRegistry(item);
}

// 0x57C980
void MovingItem::InitNetIds(int16 netIdBase) {
    gInetMsgIdBase       = netIdBase; // 16-битный глобал
    gMovingNetMsgCounter = 0;
    gTreeBoxFactory      = &CreateHostTreeBox;
}

// 0x57CA00
void MovingItem::ResetRegistry() {
    for (int32 i = 0; i < kMovingSlotCount; ++i) {
        gMovingSlotUsed[i] = 0;
    }
    gMovingBoxRegistry = nullptr;
    gMovingPriority    = kMovingPriorityFirst;
}

void MovingItem::UpdateModelStates() {
    for (ListItem* link = gMovingBoxRegistry; link;) {
        SelfListItem* const node = static_cast<SelfListItem*>(link);
        link                     = node->mNext;
        static_cast<MovingItem*>(node)->UpdateModelState();
    }
}

void MovingItem::BuildContactShadows(const Vector3& cameraPos) {
    for (ListItem* link = gMovingBoxRegistry; link;) {
        SelfListItem* const node = static_cast<SelfListItem*>(link);
        MovingItem* const item   = static_cast<MovingItem*>(node);
        link                     = node->mNext;
        if (item->mRootBlock != nullptr) {
            item->BuildContactShadow(cameraPos);
        }
    }
}

// Блок предмета переходит в комнату нового модуля при размещении, а комнаты физики догоняют
// его только следующим шагом. Предмет, пересёкший границу в шаг выгрузки, переживает модуль
// (его блок уже в другом), а комнаты остаются в удалённом: следующая трассировка от них
// читает освобождённую память. Комната блока - та, куда придёт трассировка следующего шага.
void MovingItem::MoveRoomsOutOfModule(const GameModule* module) {
    for (ListItem* link = gMovingBoxRegistry; link;) {
        SelfListItem* const node = static_cast<SelfListItem*>(link);
        MovingItem* const item   = static_cast<MovingItem*>(node);
        link                     = node->mNext;

        BlockBase* const home = item->mRootBlock;
        if (home == nullptr || home->mModule == module) {
            continue;
        }
        for (BlockBase** room : {&item->mBlockA, &item->mPrevBlock, &item->mBoxBlock}) {
            if (*room != nullptr && (*room)->mModule == module) {
                *room = home;
            }
        }
    }
}

// Реестр выгружает предметы по записям модуля. Машину ИИ физика переносит через границу участка сразу, а её
// запись переходит в новый модуль позже, событием kVrMsgRelocate, и на границе они указывают на разные модули.
// Машина, чья запись за другим модулем, пережила бы удаляемый и на следующем шаге читала бы его комнаты.
// Выгрузить её, оставив запись на месте, тоже нельзя: в записи комната удаляемого модуля, и загрузка вместе с
// другим модулем её не найдёт
void MovingItem::MoveRecordsToModule(const GameModule* module, ModuleRegistry* registry) {
    for (ListItem* link = gMovingBoxRegistry; link; link = link->mNext) {
        const MovingItem* const item = static_cast<MovingItem*>(static_cast<SelfListItem*>(link));
        if (!item->mRootBlock || item->mRootBlock->mModule != module) {
            continue;
        }
        VrStateObj* const record = registry->GetById(item->mVrIndex);
        if (record && record->mModule && strcmp(record->mModule->mName, module->mModuleName)) {
            registry->BindObjByName(module->mModuleName, record);
        }
    }
}

// 0x4E5C47 - комната для отрезка: на попадание отдаёт найденную комнату, иначе сам
// корень. Не путать с ResolveRoomForSegment - другая функция с другой сигнатурой.
BlockRoom* ResolveRoomForBoxSegment(BlockContainer* root, const Vector3* top, const Vector3* bottom) {
    ColPoint q;
    if ((ProbeSegmentForRoom(root, top, bottom, &q) & kColHitRoom) != 0) {
        return q.mRoomBlock;
    }
    return static_cast<BlockRoom*>(root);
}

// 0x58B490
void ColPlane::Reset() {
    mNormal = Vector3 {};
    mDist   = 0.0f;
    mPoint  = Vector3 {};
}

// 0x57CF40 - блок состояния бокса в исходное.
void MovingItem::InitBoxStateBlock() {
    mBoxInertia         = Vector3 {};
    mBoxVelocity        = Vector3 {};
    mBoxAngularVelocity = Vector3 {};
    mBoxAngularMomentum = Vector3 {};
    mBoxPosMatrix       = gIdentityMatrix;
    mBoxPosMatrixInv    = gIdentityMatrix;
    mBoxCenter          = Vector3 {};
    mSaddlePointLocal   = Vector3 {};
    // mBoxMass/mBoxRadius/полуразмеры и mBoxBlock не трогаются.
}

// 0x57CAF0
MovingItem::MovingItem(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix& boxMatrix, const Matrix& pose, float nodeRadius, int32 unusedArg, const char* name, int32 mode)
    // mode - режим привязки предмета к узлу (вызыватели передают 0 и 1). Отрезок комнаты
    // задают позиции двух матриц.
    : NetItem(game,
          ResolveRoomForBoxSegment(static_cast<BlockContainer*>(poseRoot),
              &pose.pos,
              &boxMatrix.pos),
          carNode,
          TaskPhase::kPhysics,
          AllocMovingPriority(),
          nodeRadius,
          unusedArg,
          boxMatrix,
          name,
          mode),
      SelfListItem(&gMovingBoxRegistry) {
    // AllocMovingPriority оставляет выданный номер в счётчике
    mMovingPriority = gMovingPriority;
    SetOrder(mMovingPriority);
    InitMembers();

    // InitPhysics зовёт виртуалы (слоты 55, 13, 19), и к этому моменту в объекте должна
    // стоять таблица уровня MovingItem, а не most-derived: вызов остаётся в теле этого
    // конструктора.
    InitPhysics(nodeRadius, &boxMatrix, &pose, poseRoot);

    // Две записи в списке SyncGame+0x206C. Идентификатор - mNextSyncId с пост-инкрементом,
    // узел кладётся в mRegNodes[mRegNodeCount++]; граница mRegNodes не проверяется.
    NetSyncSendList* const sendList = &game->mNetSyncSendList;
    {
        const int32 id           = mNextSyncId;
        mNextSyncId              = id + 1;
        mRegNodes[mRegNodeCount] = sendList->AddRecord(id, &mVelocity, kVelocitySyncSize);
        mRegNodeCount            = mRegNodeCount + 1;
    }
    {
        const int32 id           = mNextSyncId;
        mNextSyncId              = id + 1;
        mRegNodes[mRegNodeCount] = sendList->AddRecord(id, &mSyncedContactFlags, 4);
        mRegNodeCount            = mRegNodeCount + 1;
    }
}

// 0x57CFE0 - гостевой конструктор MovingItem: от хозяйского отличается базой
// (гостевой NetItem) и списком SyncGame::mNetSyncRegistry.
MovingItem::MovingItem(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix& boxMatrix, const Matrix& pose, float nodeRadius, int32 unusedArg, int32 netId, int32 mode)
    : NetItem(game,
          ResolveRoomForBoxSegment(static_cast<BlockContainer*>(poseRoot),
              &pose.pos,
              &boxMatrix.pos),
          carNode,
          TaskPhase::kPhysics,
          AllocMovingPriority(),
          nodeRadius,
          unusedArg,
          boxMatrix,
          netId,
          mode),
      SelfListItem(&gMovingBoxRegistry) {
    mMovingPriority = gMovingPriority;
    SetOrder(mMovingPriority);
    InitMembers();

    // InitPhysics по-прежнему видит таблицу уровня MovingItem.
    InitPhysics(nodeRadius, &boxMatrix, &pose, poseRoot);

    // Две записи в альтернативном списке SyncGame+0x1F28 - единственное отличие хвоста
    // от хозяйского.
    NetSyncRegistry* const registry = &game->mNetSyncRegistry;
    {
        const int32 id           = mNextSyncId;
        mNextSyncId              = id + 1;
        mRegNodes[mRegNodeCount] = registry->AddRecord(id, &mVelocity, kVelocitySyncSize);
        mRegNodeCount            = mRegNodeCount + 1;
    }
    {
        const int32 id           = mNextSyncId;
        mNextSyncId              = id + 1;
        mRegNodes[mRegNodeCount] = registry->AddRecord(id, &mSyncedContactFlags, 4);
        mRegNodeCount            = mRegNodeCount + 1;
    }
}

// Общий блок член-инициализации обоих конструкторов (0x194..0xCC4).
void MovingItem::InitMembers() {
    // Окно 0x194..0x1F3 - 24 dword'а в ноль.
    mInertia              = Vector3 {};
    mVelocity             = Vector3 {};
    mAngularVelocity      = Vector3 {};
    mAngularMomentum      = Vector3 {};
    mPrevVelocity         = Vector3 {};
    mPrevAngularMomentum  = Vector3 {};
    mDeltaVelocity        = Vector3 {};
    mDeltaAngularVelocity = Vector3 {};

    // Единичная матрица читается глобалом.
    mPosMatrixA               = gIdentityMatrix;
    mPrevPosMatrix            = gIdentityMatrix;
    mPosMatrixInv             = gIdentityMatrix;
    mPrevPosMatrixInv         = gIdentityMatrix;
    mBodyMatrixInv            = gIdentityMatrix;
    mBodyMatrix               = gIdentityMatrix;
    mGravity                  = Vector3 {};
    mNetTargetPose            = gIdentityMatrix;
    mNetTargetVelocity        = Vector3 {};
    mNetTargetAngularVelocity = Vector3 {};

    mLastContact       = ColPoint {};
    mGroundProbePoint  = Vector3 {};
    mGroundProbeNormal = Vector3 {};
    mStepContact       = ColPoint {};

    mStepPose         = gIdentityMatrix;
    mStepPoseInv      = gIdentityMatrix;
    mPosMatrixAlt     = gIdentityMatrix;
    mPosMatrixAltInv  = gIdentityMatrix;
    mSubStepStartPose = gIdentityMatrix;

    mStepSaddlePoint      = Vector3 {};
    mStepStartPos         = Vector3 {};
    mPreCollisionVelocity = Vector3 {};
    for (int32 i = 0; i < 5; ++i) {
        mSubStepAngularVelocities[i] = Vector3 {};
    }
    for (int32 i = 0; i < 5; ++i) {
        mSubStepContacts[i] = ColPoint {};
    }

    mStepTranslation  = Vector3 {};
    mStepRotation     = Vector3 {};
    mCollisionPose    = gIdentityMatrix;
    mCollisionPoseInv = gIdentityMatrix;
    InitBoxStateBlock();
}

// 0x58B550. rubber/slide в базу не идут - только в ResetBoxState.
MovingBox::MovingBox(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix& boxMatrix, const Matrix& pose, float nodeRadius, int32 unusedArg, float rubber, float slide, const char* name, int32 mode)
    : MovingItem(game, poseRoot, carNode, boxMatrix, pose, nodeRadius, unusedArg, name, mode) {
    InitBoxGeometry(rubber, slide);
}

// 0x58B6C0 - гостевой конструктор MovingBox; отличается только инициализатором базы.
MovingBox::MovingBox(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix& boxMatrix, const Matrix& pose, float nodeRadius, int32 unusedArg, float rubber, float slide, int32 netId, int32 mode)
    : MovingItem(game, poseRoot, carNode, boxMatrix, pose, nodeRadius, unusedArg, netId, mode) {
    InitBoxGeometry(rubber, slide);
}

// Общее тело обоих конструкторов: зануление геометрии бокса, ColPlane::Reset по
// обоим массивам плоскостей, конструирование mColQueries и ResetBoxState.
void MovingBox::InitBoxGeometry(float rubber, float slide) {
    for (int32 i = 0; i < 20; ++i) {
        mColPoints[i] = Vector3 {};
    }
    for (int32 i = 0; i < 4; ++i) {
        mObstacleRayCorners[i] = Vector3 {};
    }
    for (int32 i = 0; i < 20; ++i) {
        mColPlanesBody[i].Reset();
    }
    for (int32 i = 0; i < 20; ++i) {
        mColPlanes[i].Reset();
    }
    mRoadPoint      = Vector3 {};
    mRoadSideNormal = Vector3 {};
    mRoadDir        = Vector3 {};
    for (int32 i = 0; i < 20; ++i) {
        mColQueries[i] = ColPoint {};
    }

    ResetBoxState(rubber, slide);
}

// 0x58B860
void MovingBox::ResetBoxState(float rubber, float slide) {
    mBoxFlags |= kBoxAutoDetail | kBoxRestHandling; // маска в младшем байте, старшие биты сохраняются
    mIsViewerAttached   = 0;
    mBoxKind            = kBoxKindGeneric;
    mShapeKind          = kShapeBox;
    mColPointCount      = 0;
    mRayCornerCount     = 0;
    mColPointCursor     = 0;
    mRayCornerCursor    = 0;
    mPointWalkMode      = kWalkColPoints;
    mBoxCollisionDetail = kBoxDetailBox;
    mBoxDetailRequest   = 0;
    mForceColPointWalk  = 0;
    mContactFlags       = 0;
    mHadContact         = 0;
    mColPlaneCount      = 0;
    mColPlaneCursor     = 0;
    mMinPlaneDist       = 0;

    // Внутренности ColPoint mLastContact.
    mLastContact.mHitPoint    = gZeroVector;
    mLastContact.mHitNormal   = gZeroVector;
    mLastContact.mHitOwner    = nullptr;
    mLastContact.mQueryObject = nullptr;

    mRubberCollisionCoeff = rubber;
    mSlideCollisionCoeff  = slide;

    // Каждому запросу коллизии - состояние "промах": точка глубоко под миром,
    // нормаль вверх.
    for (int32 i = 0; i < 20; ++i) {
        ColPoint& q       = mColQueries[i];
        q.mHitPoint       = gWorldUp * kColMissDepth;
        q.mHitNormal      = gWorldUp;
        q.mHitShapeParams = nullptr;
        q.mHitShapeData   = nullptr;
    }

    const float half = mRadius * 0.5f;
    mBoxHalfBase     = half;
    mBoxHalfLenA     = half;
    mBoxHalfLenB     = half;

    // Те же две записи, что в слоте 57.
    mWearRecords     = nullptr;
    mWearRecordCount = 0;
}

// 0x58B810
MovingBox::~MovingBox() {
    // Гейт двойной: и указатель, и счётчик. VehicleWearRecord тривиально разрушаем.
    if (mWearRecords && mWearRecordCount) {
        delete[] mWearRecords;
    }
}

// 0x57D410
MovingItem::~MovingItem() {
    ReleaseMovingPriority(mMovingPriority);

    // Снос зарегистрированных узлов: сперва расцепить, потом виртуальный deleting dtor.
    for (int32 i = 0; i < mRegNodeCount; ++i) {
        DoubleLinkedNode* const node = mRegNodes[i];
        if (!node) {
            continue;
        }
        node->Remove();
        // Слот перечитывается после Remove и снова проверяется на nullptr.
        DoubleLinkedNode* const alive = mRegNodes[i];
        if (alive) {
            delete alive;
        }
        mRegNodes[i] = nullptr;
    }

    // Обход всего реестра движущихся предметов: у каждого соседа вычистить ссылки на
    // себя. Вырожденный хэндл (звено == 4) даёт нулевой узел.
    for (ListItem* link = gMovingBoxRegistry; link != nullptr;) {
        SelfListItem* const node = static_cast<SelfListItem*>(link);
        if (!node) {
            break;
        }
        MovingItem* const other = static_cast<MovingItem*>(node);
        other->ClearBoxReference(this);
        link = node->mNext;
    }
}

// 0x58D250. Дистанция сравнивается с mMinPlaneDist неокруглённой, а в mPoint идёт
// округлённая копия.
void MovingBox::UpdateBoxBounds() {
    // При пустом наборе плоскостей - 0.
    mMinPlaneDist = mColPlaneCount != 0 ? 10000.0f : 0.0f;

    const Matrix& m = mBodyMatrixInv;
    for (int32 i = 0; i < mColPlaneCount; ++i) {
        const ColPlane& src = mColPlanes[i];
        ColPlane& dst       = mColPlanesBody[i];

        // Точка плоскости p = -mDist * mNormal - полным трансформом, нормаль - только поворотом.
        const Vector3 w   = m.TransformPoint(src.mNormal * -src.mDist);
        dst.mNormal       = m.TransformDir(src.mNormal);
        const double dist = -dst.mNormal.DotD(w);
        dst.mDist         = (float)dist;

        // NaN тоже попадает внутрь.
        if (!(-dist >= mMinPlaneDist)) {
            mMinPlaneDist = (float)-dist;
        }

        dst.mPoint = dst.mNormal * -dst.mDist;
    }

    // --- AABB по точкам бокса ------------------------------------------------
    float minZ = 1000000.0f;
    float minX = 1000000.0f;
    float maxX = -1000000.0f;
    float maxY = -1000000.0f;
    float minY = 1000000.0f;
    float maxZ = -1000000.0f;
    // "Самая высокая" точка выбирается, но никуда не сохраняется.
    Vector3 highest = gZeroVector;

    const int32 pointCount = mColPointCount;
    for (int32 i = 0; i < pointCount; ++i) {
        const Vector3& p = mColPoints[i];
        if (p.y > highest.y || (p.y == highest.y && (std::fabs(highest.z) > std::fabs(p.z) || (p.z == highest.z && std::fabs(highest.x) > std::fabs(p.x))))) {
            highest = p;
        }
        // У максимумов несравнимое значение уходит в максимум.
        if (!(maxX >= p.x)) {
            maxX = p.x;
        }
        if (minX > p.x) {
            minX = p.x;
        }
        if (!(maxY >= p.y)) {
            maxY = p.y;
        }
        if (minY > p.y) {
            minY = p.y;
        }
        if (!(maxZ >= p.z)) {
            maxZ = p.z;
        }
        if (minZ > p.z) {
            minZ = p.z;
        }
    }

    const int32 cornerCount = mRayCornerCount;
    for (int32 i = 0; i < cornerCount; ++i) {
        const Vector3& p = mObstacleRayCorners[i];
        if (p.y > highest.y || (p.y == highest.y && (std::fabs(highest.z) > std::fabs(p.z) || (p.z == highest.z && std::fabs(highest.x) > std::fabs(p.x))))) {
            highest = p;
        }
        if (!(maxX >= p.x)) {
            maxX = p.x;
        }
        if (minX > p.x) {
            minX = p.x;
        }
        if (!(maxY >= p.y)) {
            maxY = p.y;
        }
        if (minY > p.y) {
            minY = p.y;
        }
        if (!(maxZ >= p.z)) {
            maxZ = p.z;
        }
        if (minZ > p.z) {
            minZ = p.z;
        }
    }

    mBoxMinZ = minZ;
    mBoxMinX = minX;
    mBoxMaxX = maxX;
    mBoxMaxY = maxY;
    mBoxMinY = minY;
    mBoxMaxZ = maxZ;
}

// 0x57DCF0 - масса и тензор инерции.
void MovingItem::SetMassAndInertia(float mass, float ix, float iy, float iz) {
    mGravity = gWorldUp * kGravityAccel;

    mVelocity        = gZeroVector;
    mAngularVelocity = gZeroVector;
    mAngularMomentum = gZeroVector;

    mMass      = mass;
    mInertia.x = ix;
    mInertia.y = iy;
    mInertia.z = iz;

    mBodyMatrixInv = gIdentityMatrix;
    mBodyMatrix    = gIdentityMatrix;

    SpreadMassBlock(&mBoxMass);
}

// 0x57D7E0 ("_MovingItem::init0") - инициализация физического состояния бокса;
// идёт последним делом обоих конструкторов MovingItem. Точка "позиция позы + 1000
// вдоль gWorldUp" считается дважды, в две разные тройки полей.
void MovingItem::InitPhysics(float nodeRadius, const Matrix* boxMatrix, const Matrix* pose, BlockBase* poseRoot) {
    if (gMovingPriority >= kMovingPriorityLimit) {
        WriteLogError("Moving_Priority>=BEGIN_PRIOR");
    }

    mNetMessageId         = mNextSyncId;
    mBoxFlags             = kBoxGuestCollides;
    mNetTargetTime        = (float)GetGameTickCount();
    mRadius               = nodeRadius;
    mIsHitStep            = 0;
    mRubberCollisionCoeff = gDefaultRubberCoeff;
    mSlideCollisionCoeff  = 0.5f;
    mContactFlags         = 0;
    mHadContact           = 0;
    mLastContactTime      = (float)(GetGameTickCount() - 1000.0);
    mBoxCenter            = gZeroVector;
    mSaddlePointLocal     = gZeroVector;
    mShapeKind            = 0;

    // Инерция получает радиус узла по всем трём осям, масса - 1.0.
    SetMassAndInertia(1.0f, mRadius, mRadius, mRadius);

    mBlockA        = poseRoot;
    mPosMatrixA    = *pose;
    mPosMatrixInv  = mPosMatrixA.GetInverse();
    mBodyMatrixInv = *boxMatrix * mPosMatrixInv;
    mBodyMatrix    = mPosMatrixA * boxMatrix->GetInverse();
    mCollisionPose = mPosMatrixA;

    mGroundProbePoint  = gWorldUp * 1000.0f + mPosMatrixA.pos;
    mGroundProbeNormal = mGroundProbePoint;

    {
        // Результат слота 55 здесь не используется.
        ProbeGroundBelow();
    }

    mVelocity                 = gZeroVector;
    mAngularVelocity          = gZeroVector;
    mAngularMomentum          = gZeroVector;
    mPrevAngularMomentum      = gZeroVector;
    mNetTargetPose            = mPosMatrixA;
    mNetTargetVelocity        = mVelocity;
    mNetTargetAngularVelocity = mAngularVelocity;

    TestAM(pose, "_MovingItem::init0 #1", 0);
    TestAM(boxMatrix, "_MovingItem::init0 #2", 0);
    SavePrevState();
    SpreadMassBlock(&mBoxMass);

    mGravity               = gDefaultGravity; // перезаписывает то, что положил SetMassAndInertia
    mRoomTransitionName[0] = 0;               // гасится только первый байт строки перехода
    for (int32 i = 0; i < 9; ++i) {
        mRegNodes[i] = nullptr;
    }
    mRegNodeCount     = 0;
    mSleepRequested   = 0;
    mIsAwake          = 0;
    mStepTranslation  = gZeroVector;
    mStepRotation     = gZeroVector;
    mIsViewerAttached = 0;
    mAnchorType       = kAnchorNone;
    mAnchorHitType    = kAnchorNone;
    mAnchorDamage     = 0.0f;
    ClearAnchorWindow(); // окно якоря 0x4BC..0x583
    for (int32 i = 0; i < 6; ++i) {
        mNeighbours[i]      = 0;
        mNeighbourDistSq[i] = 1.0e7f;
    }
    mDeltaVelocity        = gZeroVector;
    mDeltaAngularVelocity = gZeroVector;
    mAltSel               = 0;
    mLastItemHitTime      = (float)(GetGameTickCount() - 1000.0);

    UpdateNeighbours(); // слот 19, возврат не используется
}

// 0x57DFB0 - масса и четыре копии mRadius в приёмник.
void MovingItem::SpreadMassBlock(float* dest) {
    dest[0] = mMass;
    dest[1] = mRadius;
    dest[3] = mRadius;
    dest[2] = mRadius;
    dest[4] = mRadius;
    MakeOut1();
}

// 0x57DFF0 ("make_out#1") - снимок позы, скоростей и блока в блок состояния бокса.
// Матрицы копируются до проверки скорости, field_C64 = mPosMatrixA - последней.
void MovingItem::MakeOut1() {
    mBoxPosMatrix    = mPosMatrixA;
    mBoxPosMatrixInv = mPosMatrixInv;
    // Тот же порог разлёта 150, что у Car_V::run1.
    Check_V_len(&mVelocity, "make_out#1", 150.0f);
    mBoxVelocity        = mVelocity;
    mBoxSpeed           = mSpeed;
    mBoxAngularVelocity = mAngularVelocity;
    mBoxAngularMomentum = mAngularMomentum;
    mBoxBlock           = mBlockA;
    mCollisionPose      = mPosMatrixA;
}

// 0x58D0C0 - ветка режима 0: следующая точка столкновения.
int32 MovingBox::NextBoxPointColPoint_(Vector3* out) {
    const int32 i = mColPointCursor;
    if (i >= mColPointCount) {
        mColPointCursor = 0;
        return 0;
    }
    *out            = mColPoints[i];
    mColPointCursor = i + 1;
    return mColPointCursor; // курсор >= 1, то есть всегда "истина"
}

// 0x58D110 - ветка режима 1: следующее заполненное основание луча. Счётчик читается
// один раз на входе.
int32 MovingBox::NextBoxPointRayCorner_(Vector3* out) {
    const int32 count = mRayCornerCount;
    if (mRayCornerCursor >= count) {
        mRayCornerCursor = 0;
        return 0;
    }
    while (mRayCornerFlags[mRayCornerCursor] == 0) {
        mRayCornerCursor = mRayCornerCursor + 1;
        if (mRayCornerCursor >= count) {
            mRayCornerCursor = 0;
            return 0;
        }
    }
    *out             = mObstacleRayCorners[mRayCornerCursor];
    mRayCornerCursor = mRayCornerCursor + 1;
    return mRayCornerCursor;
}

// 0x58D090
int32 MovingBox::NextBoxPoint(Vector3* out) {
    if (mPointWalkMode == kWalkColPoints) {
        return NextBoxPointColPoint_(out);
    }
    if (mPointWalkMode == kWalkRayCorners) {
        return NextBoxPointRayCorner_(out);
    }
    return 0;
}

int32 MovingBox::IsPointInsideColPlanesBody(const Vector3* p) {
    const Vector3 q   = mPosMatrixInv.TransformPoint(*p);
    const int32 count = mColPlaneCount;
    for (int32 i = 0; i < count; ++i) {
        const ColPlane& plane = mColPlanesBody[i];
        const double dot      = plane.mNormal.DotD(q);
        // NaN даёт 0.
        if (!(-static_cast<double>(plane.mDist) >= dot)) {
            return 0;
        }
    }
    return 1;
}

MovingItem* MovingBox::FindTouchingNeighbour() {
    for (int32 i = 0; i < 6; ++i) {
        MovingItem* const nb = mNeighbours[i];
        if (nb == nullptr) {
            return nullptr;
        }
        Vector3 p {};
        if (nb->mShapeKind == MovingItem::kShapeBox) {
            MovingBox* const box = static_cast<MovingBox*>(nb);
            const int32 detail   = box->mBoxCollisionDetail;
            if (detail != kBoxDetailBox && detail != kBoxDetailBall) {
                continue;
            }
            int32 hit = 0;
            if (detail == kBoxDetailBall) {
                Vector3 center = nb->mBoxCenter;
                nb->GetPosMatrix().OffsetPoint(center);
                const float r2 = nb->mBoxRadius * nb->mBoxRadius;
                if (!NextBoxPointColPoint_(&p)) {
                    continue;
                }
                do {
                    if (hit == 0) {
                        p = mPosMatrixA.TransformPoint(p);
                        p -= center;
                        if (r2 > p.LengthSq()) {
                            hit = 1;
                        }
                    }
                } while (NextBoxPointColPoint_(&p));
                if (hit == 0) {
                    continue;
                }
                hit = 0;
            }
            // Обход точек дочитывается до конца и после попадания.
            if (!NextBoxPointColPoint_(&p)) {
                continue;
            }
            do {
                if (hit == 0) {
                    const Vector3 w = mPosMatrixA.TransformPoint(p);
                    p               = nb->GetPoseInverse().TransformDir(w);
                    if (box->IsPointInsideColPlanesBody(&p)) {
                        hit = 1;
                    }
                }
            } while (NextBoxPointColPoint_(&p));
            if (hit != 0) {
                return nb;
            }
        } else if (nb->mShapeKind == MovingItem::kShapeBall) {
            const Vector3 center = nb->GetPosMatrix().TransformPoint(nb->mBoxCenter);
            const float r2       = nb->mBoxRadius * nb->mBoxRadius;
            if (!NextBoxPointColPoint_(&p)) {
                continue;
            }
            do {
                p = mPosMatrixA.TransformPoint(p);
                p -= center;
                if (r2 > p.DotD(p)) {
                    return nb;
                }
            } while (NextBoxPointColPoint_(&p));
        }
    }
    return nullptr;
}

// 0x58DF90 (слот 17) - диспетчер разрешения контакта у бокса: mShapeKind не читается,
// ветка выбирается битами 4 и 2 флагов, иначе - полный разбор бокса.
// Диагностическая ветка гейтится флагом gMovingNetMsgCounter, который никогда не
// взводится. Первый sprintf получает имя комнаты, но в формате нет спецификатора -
// имя в лог не попадает.
int MovingBox::ResolveContact(Matrix* stepMatrix, float* fraction, float* projection, ColPoint* col, int32 flags) {
    if ((flags & kStepDetailFull) != 0) {
        const int result = MovingItemResolvePointContact(this, stepMatrix, fraction, projection, col);
        if (gMovingNetMsgCounter != 0 && (result & 1) != 0 &&
            col->mHitOwner == nullptr) {
            char newPosText[100];
            char oldPosText[100];
            char colPointText[100];
            char roomText[100];
            char colNormalText[100];
            char line[500];
            std::snprintf(roomText, sizeof(roomText), "\n!!!----point_col in room=%s", mBlockA->mName);
            std::sprintf(oldPosText, "\nold pos=%6.3f %6.3f %6.3f ", mPrevPosMatrix.pos.x, mPrevPosMatrix.pos.y, mPrevPosMatrix.pos.z);
            std::sprintf(newPosText, "\nnew pos%6.3f %6.3f %6.3f", mPosMatrixA.pos.x, mPosMatrixA.pos.y, mPosMatrixA.pos.z);
            std::sprintf(colPointText, "\ncolP at %6.3f %6.3f %6.3f", col->mHitPoint.x, col->mHitPoint.y, col->mHitPoint.z);
            std::sprintf(colNormalText, "\ncolN    %6.3f %6.3f %6.3f", col->mHitNormal.x, col->mHitNormal.y, col->mHitNormal.z);
            std::sprintf(line, "%s%s%s%s%s\n", roomText, oldPosText, newPosText, colPointText, colNormalText);
            OpenWarnLog();
            WriteWarnLogRaw(line);
            CloseWarnLogFile();
        }
        return result;
    }
    if ((flags & kStepDetailMedium) != 0) {
        return MovingItemResolveSegmentContact(this, stepMatrix, fraction, projection, col, flags);
    }
    const int result = MovingBoxResolveContactFull(this, stepMatrix, fraction, projection, col, flags);
    if (result != 0) {
        MarkAllRayCorners(); // счётчик отбрасывается
    }
    return result;
}

// 0x58B0C0 - ветка слота 17 по умолчанию: три прохода-сборщика в общий
// ContactCollector, выбор записи с минимальной долей шага (строго меньше; NaN
// проигрывает) и заполнение ColPoint. Вес записи = 1.01 - mFraction[i]: во float для
// разности, в double для суммы весов. Порог со-направленности нормалей - 0.9999.
// Если ни одна запись не прошла порог, сумма весов 0 и в mHitPoint уходят inf/NaN.
// mColPointKinds индексируется значением из сборщика без проверки границы (20).
int MovingBoxResolveContactFull(MovingItem* self, Matrix* stepMatrix, float* fraction, float* projection, ColPoint* col, int32 flags) {
    MovingBox* const box = static_cast<MovingBox*>(self);

    ContactCollector cc;
    cc.mCount = 0; // повтор работы конструктора

    const int32 fromPoints     = CollectBoxPointContacts(self, stepMatrix, &cc, flags);
    const int32 fromNeighbours = CollectNeighbourContacts(self, stepMatrix, &cc);
    const int32 fromSharp      = MovingItemResolveSharpContacts(self, stepMatrix, &cc);
    if (fromPoints == 0 && fromNeighbours == 0 && fromSharp == 0) {
        return fromSharp; // здесь он заведомо 0
    }

    const int32 count    = cc.mCount;
    int32 best           = 0;
    float bestFraction   = 100.0f;
    float bestProjection = 0.0f;
    for (int32 i = 0; i < count; ++i) {
        if (cc.mOwner[i] == 0) {
            continue;
        }
        if (!(bestFraction > cc.mFraction[i])) {
            continue;
        }
        bestProjection = cc.mProjection[i];
        best           = i;
        bestFraction   = cc.mFraction[i];
    }

    float weightSum = 0.0f;
    // Обе копии снимаются ДО того, как *fraction умножится на долю шага.
    const Vector3 bestPoint  = cc.mPoints[best];
    const Vector3 bestNormal = cc.mNormals[best];
    *fraction                = static_cast<float>(static_cast<double>(cc.mFraction[best]) * *fraction);

    Vector3 accum      = gZeroVector;
    Vector3 normalCopy = gZeroVector;

    if (fromNeighbours != 0) {
        // Проход по соседям сработал - точка контакта берётся как есть.
        col->mHitPoint  = cc.mPoints[best];
        col->mHitNormal = cc.mNormals[best];
    } else {
        // Иначе точка усредняется по всем со-направленным записям; обход сверху вниз (от
        // count-1 к 0) - порядок сложений от этого зависит.
        for (int32 i = count - 1; i >= 0; --i) {
            if (cc.mOwner[i] == 0) {
                continue;
            }
            if (!(cc.mNormals[i].DotD(bestNormal) > 0.9999)) {
                continue;
            }
            const float w = static_cast<float>(1.01 - cc.mFraction[i]);
            accum += (cc.mPoints[i] - bestPoint) * w;
            weightSum = static_cast<float>((1.01 - cc.mFraction[i]) + weightSum);
        }
        accum /= weightSum; // при нулевой сумме весов - inf/NaN
        accum += bestPoint;
        normalCopy      = bestNormal;
        col->mHitPoint  = accum;
        col->mHitNormal = normalCopy.Normalized();
    }

    col->mHitShapeParams = static_cast<ShapeParams*>(cc.mShapeParams[best]);
    const int32 owner    = cc.mOwner[best];
    col->mHitOwner       = cc.mHitOwners[best];
    if (owner == -1) {
        col->mMatrix = cc.mMatrices[best];
    }
    *projection = bestProjection;

    int32 result = 0;
    if (box->mPointWalkMode == MovingBox::kWalkColPoints) {
        // Индекс из сборщика не проверяется на границу mColPointKinds.
        const int32 kind = box->mColPointKinds[cc.mKindIndex[best]];
        if ((kind & 1) != 0) {
            result = MovingItem::kContactKindA;
        }
        if ((kind & 2) != 0) {
            result |= MovingItem::kContactSoft;
        }
    }
    if (owner == -1) {
        result |= MovingItem::kContactHasOwnerMatrix;
    }
    if (fromPoints != 0) {
        result |= 3;
    }
    if (fromNeighbours != 0) {
        result |= 8;
    }
    if (fromSharp != 0) {
        result |= 4;
    }
    return result;
}

// 0x58D710 (слот 18) - подгонка матрицы src под контакт (a5 - точка, a4 - нормаль;
// a3 - обратная к src):
//  (1) по плоскостям бокса ищется самая встречная нормали (минимум скаляра) и поза
//      выталкивается вдоль нормали до глубины её плоскости + 0.01;
//  (2) нет встречной плоскости (минимум > -0.96) - поза сдвигается так, чтобы самая
//      глубокая точка бокса оказалась на 0.01 над контактом;
//  (3) иначе до трёх поворотов позы вокруг оси (R x n), подводящих самую глубокую
//      точку к контакту; не хватило - сдвиг четвёртой матрицы.
// Из шести матриц читаются только первые четыре. Минимумы обновляются и на NaN.
Matrix MovingBox::FitPoseToContact(const Matrix* src, const Matrix* stepPoseInv, const Vector3* hitNormal, const Vector3* hitPoint) {
    ++gDword6F6588;

    Matrix m[6];
    m[0] = *src;

    const Vector3& n = *hitNormal;
    const Vector3& p = *hitPoint;

    float minPlaneDot = 1.0f;
    float planeDepth  = mMinPlaneDist;
    float depth       = (float)(m[0].pos - p).DotD(n);

    const int32 planeCount = mColPlaneCount;
    for (int32 i = 0; i < planeCount; ++i) {
        // Косинус между мировой нормалью плоскости и нормалью контакта
        const ColPlane& pl = mColPlanesBody[i];
        const double dot   = src->TransformDir(pl.mNormal).Dot(n);
        if (!(dot >= minPlaneDot)) {
            minPlaneDot = (float)dot;
            planeDepth  = -pl.mDist;
        }
    }

    if ((double)planeDepth + 0.01 > depth) {
        const float t = (float)(((double)depth - planeDepth) - 0.01);
        m[0].pos -= n * t;
        depth = (float)(m[0].pos - p).DotD(n);
    }

    Vector3 pt;
    float minPt = 100.0f;

    if (minPlaneDot > -0.96) {
        for (int32 idx = NextBoxPoint(&pt); idx != 0; idx = NextBoxPoint(&pt)) {
            const double dot = (m[0].TransformPoint(pt) - p).DotD(n);
            if (!(dot >= minPt)) {
                minPt = (float)dot;
            }
        }
        if (minPt > 0.01) {
            return m[0];
        }
        m[0].pos += n * (float)(0.01 - minPt);
        return m[0];
    }

    const Vector3 n0 = *hitNormal;
    int32 iter       = 0;
    for (;;) {
        Vector3 bestWorld;
        Vector3 bestLocal;
        minPt            = 100.0f;
        const Matrix& mk = m[iter];
        for (int32 idx = NextBoxPoint(&pt); idx != 0; idx = NextBoxPoint(&pt)) {
            const Vector3 w  = mk.TransformPoint(pt);
            const double dot = (w - p).DotD(n);
            if (!(dot >= minPt)) {
                bestWorld = w;
                bestLocal = pt;
                minPt     = (float)dot;
            }
        }

        if (minPt > 0.001) {
            break;
        }
        if (iter == 3) {
            break;
        }

        const double depthSq = (double)depth * depth;
        const float lenSq    = (float)bestLocal.LengthSq();
        float lateral;
        if (depthSq > lenSq) {
            lateral = 1.0f;
        } else {
            lateral = (float)std::sqrt((double)lenSq - depthSq);
        }

        pt              = mk.pos;
        const Vector3 r = bestWorld - pt;

        const Vector3 axisLocal = r.Cross(n0).Normalized();
        const Vector3 side      = n0.Cross(axisLocal) * lateral;
        const Vector3 target    = (pt - n0 * depth) + side;
        const Vector3 arc       = r.Cross(target - pt);
        const float angle       = (float)std::asin(axisLocal.DotD(arc) / lenSq);
        const Vector3 axis      = stepPoseInv->TransformDir(axisLocal);
        const Matrix rot        = Matrix::RotationAboutAxis(gZeroVector.x, gZeroVector.y, gZeroVector.z, axis, angle);
        m[iter + 1]             = rot * mk;

        ++iter;
        if (iter >= 4) {
            break;
        }
    }

    if (!(minPt >= 0.001)) {
        // Сюда доходит только iter == 3.
        const float s = (float)(0.01 - minPt);
        m[3].pos += n * s;
        return m[3];
    }
    return m[iter];
}

// 0x591460 (слот 19) - отсортированный топ-6 ближайших соседей по реестру. NaN-
// дистанция тоже попадает внутрь.
void MovingBox::UpdateNeighbours() {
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

        // Себя и напарника по сцепке в соседи не берём.
        if (other != this && other != mHitchPartner) {
            const Vector3 center = other->GetPosMatrix().TransformPoint(other->mBoxCenter);
            const double distSq  = (center - selfPos).LengthSq();

            // Место вставки: первый пустой слот либо первый, чья дистанция
            // больше нашей.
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

// 0x58FB40 (слот 20)
int MovingBox::RunStep(int32 dtBits, int32 flags) {
    return MovingItem::RunStep(dtBits, flags);
}

// 0x58FB60 (слот 21) - защёлка флагов события плюс пересборка позы бокса.
int MovingBox::PrepareStep(int32 dtBits, int32* flags) {
    gDword6F6588 = 0;

    // База зовётся невиртуально.
    MovingItem::PrepareStep(dtBits, flags);

    if (mBoxCollisionDetail != kBoxDetailNone) {
        if (mBoxCollisionDetail == kBoxDetailBall) {
            *flags |= kStepDetailMedium;
        }
        if (mBoxCollisionDetail == 1) {
            *flags |= kStepDetailFull;
        }
        return 1;
    }

    // Поза = поворот вокруг mStepRotation на |mStepRotation|, приложенный к снимку
    // прошлого кадра, и сдвиг на mStepTranslation. Ось поворота проходит через ноль.
    const Matrix shift = Matrix::Translation(mStepTranslation.x, mStepTranslation.y, mStepTranslation.z);
    const float angle  = (float)mStepRotation.Length();
    const Matrix spin  = Matrix::RotationAboutAxis(gZeroVector.x, gZeroVector.y, gZeroVector.z, mStepRotation, angle);
    mPosMatrixA        = spin * mPrevPosMatrix * shift;
    mPosMatrixInv      = mPosMatrixA.GetInverse();

    // Угловая скорость из момента импульса - тот же порядок пар, что у слота 34.
    mAngularVelocity = mPosMatrixInv.TransformDir(mAngularMomentum) / mInertia;

    // Комната по отрезку "прошлая поза -> текущая"; имя перехода уходит в field_46C.
    BlockBase* const room = FindRoomForSegment(static_cast<BlockContainer*>(mPrevBlock),
        &mPrevPosMatrix.pos,
        &mPosMatrixA.pos,
        mRoomTransitionName);
    mBlockA               = room;
    if (room == nullptr) {
        mBlockA = mPrevBlock;
        Destroy();
    }

    MakeOut1();
    return 0;
}

// 0x58FD90 (слот 22); аргумент не читается. Порядок ветвей:
//  (A) бит 0x100 mBoxFlags снят, mBoxCollisionDetail == 2, контакт есть - поза
//      выпрямляется (только угол rx) и бокс сажается на землю;
//  (B) бит 8 снят - просто принять позу;
//  (C) контакт есть, |V|^2 <= 0.02, |W|^2 <= 0.01 и опора не "потолок" - откат к позе
//      прошлого кадра; при бите 2 - посадка/сброс на опору. Боковой контакт с соседом
//      отката не даёт: откат заморозил бы машину у его борта;
//  (D) иначе затухание |V| по трём наименее утопленным точкам бокса.
// Перед развилкой - мягкое выталкивание из перекрытия с соседями.
// Квадрат дистанции точки сравнивается с радиусом, а не с его квадратом.
int MovingBox::Move3(float /*dt*/) {
    ShiftOutOfNeighbourOverlap();

    const float vSq   = (float)mVelocity.LengthSq();
    float minPlaneDot = 1.0f;
    const float wSq   = (float)mAngularVelocity.LengthSq();

    // mHitNormal.z опоры
    if (mContactFlags != 0 && mLastContact.mHitNormal.z > 0.6 && mColPlaneCount != 0) {
        const int32 count = mColPlaneCount;
        const Matrix& m   = mPosMatrixA;
        const Vector3& hn = mLastContact.mHitNormal;
        for (int32 i = 0; i < count; ++i) {
            const double dot = m.TransformDir(mColPlanesBody[i].mNormal).DotD(hn);
            if (!(dot >= minPlaneDot)) {
                minPlaneDot = (float)dot;
            }
        }
    } else {
        minPlaneDot = -1.0f;
    }

    if ((mBoxFlags & kBoxKeepTilt) == 0 && mBoxCollisionDetail == kBoxDetailBall && mContactFlags != 0) {
        float px, py, pz, rx, ry, rz;
        mPosMatrixA.GetPosAndRot(&px, &py, &pz, &rx, &ry, &rz);
        mPosMatrixA = Matrix::FromPosAndRot(px, py, pz, rx, 0.0, 0.0);
        DropOnGround(0);
    } else if ((mBoxFlags & kBoxRestHandling) == 0) {
        SetPoseSafe(mBlockA, &mPosMatrixA);
    } else if (mContactFlags != 0 && !(vSq > 0.02) && !(wSq > 0.01) && !(minPlaneDot > -0.99) && !HasLateralItemContact()) {
        SetPoseSafe(mPrevBlock, &mPrevPosMatrix);
        if ((mBoxFlags & kBoxSettleAtRest) != 0) {
            const int32 count = mColPlaneCount;
            if (count != 0) {
                // mHitOwner опоры
                if (mContactFlags != 0 && mLastContact.mHitNormal.z > 0.6 && mLastContact.mHitOwner == nullptr) {
                    DropOnGround(0);
                } else {
                    float maxSq = 0.0f;
                    for (int32 i = 0; i < count && i < 2; ++i) {
                        const double s = mColPlanesBody[i].mPoint.LengthSq();
                        if (s > maxSq) {
                            maxSq = (float)s;
                        }
                    }
                    ColPoint q;
                    const Vector3& pos   = mPosMatrixA.pos;
                    const double r       = std::sqrt((double)maxSq);
                    const Vector3 top    = gWorldUp * (float)(r + r) + pos;
                    const Vector3 bottom = top - gWorldUp * (float)(r * 3.0f);
                    if (QueryOwnedSegmentMapped(this, mBlockA, &top, &bottom, &q) != 0 && q.mHitOwner == nullptr && mLastContact.mHitNormal.z > 0.6) {
                        PlaceOnContact(&q.mHitPoint, &q.mHitNormal, 0);
                    }
                }
            }
            if (mContactFlags == 0 || ValidateRegistryPtr(static_cast<MovingItem*>(mLastContact.mHitOwner)) == nullptr) {
                mSleepRequested = 1;
            }
        }
    } else {
        const float rad = mRadius;
        // Три наименьших |проекции| по возрастанию: least <= mid <= third.
        float third     = rad;
        float mid       = rad;
        float least     = rad;
        const Matrix& m = mPosMatrixA;
        Vector3 pt;
        for (int32 idx = NextBoxPoint(&pt); idx != 0; idx = NextBoxPoint(&pt)) {
            // Курсор NextBoxPoint 1-based: запрос точки - mColQueries[idx - 1].
            const ColPoint& q = mColQueries[idx - 1];
            const Vector3 d   = m.TransformPoint(pt) - q.mHitPoint;
            const float proj  = (float)std::fabs(q.mHitNormal.DotD(d));
            if (q.mHitOwner != nullptr) {
                continue;
            }
            const double distSq = d.LengthSq();
            if (!(distSq >= rad)) {
                if ((double)rad * 0.5 > proj) {
                    if (!(proj >= least)) {
                        third = mid;
                        mid   = least;
                        least = proj;
                    } else if (!(proj >= mid)) {
                        third = mid;
                        mid   = proj;
                    } else if (!(proj >= third)) {
                        third = proj;
                    }
                }
            }
        }

        if ((double)rad * 0.05 > third) {
            const double dt  = GetClampedFrameDt();
            const float damp = (float)std::pow(0.97, dt + dt);
            if (!(vSq >= 1.0f)) {
                mVelocity *= damp;
                SetV(&mVelocity, "Move_3 #1");
            }
        }
        SetPoseSafe(mBlockA, &mPosMatrixA);
    }

    if (gDword6F6588 != 0) {
        mContactFlags |= 0x20; // старшие биты сохраняются
    }
    mOverlapShifted     = false;
    mHadContact         = (mHadContact != 0 || mContactFlags != 0) ? 1 : 0;
    mSyncedContactFlags = mContactFlags;
    return mContactFlags;
}

// 0x58E230 (слот 27, "MoveItem_2_1_3 #2") - доводка позиции шага вдоль нормали
// контакта; порог выталкивания выбирает switch по mStepContactResult (1..4, остальное -
// в хвост без работы), ветка 1 вдобавок пересобирает матрицу шага. Хвост общий с
// базой: сброс множителя шага и окна якоря. В ветке 3 скалярное произведение
// роняется во float до сравнения. Работа идёт только при упорядоченном
// "порог > dot"; в "плоскую" ветку уходят равенство порогу и NaN.
void MovingBox::MoveItem213(int32 flags) {
    if (mSubStepIndex > 0) {
        MarkAllRayCorners(); // счётчик отбрасывается

        // Гейт по битам 1|2 аргумента.
        if ((flags & 6) != 0) {
            ColPoint& col = mStepContact;

            const double dot = (dVector3(mStepSaddlePoint) - dVector3(col.mHitPoint)).Dot(dVector3(col.mHitNormal));

            // Общий хвост всех веток: позиция шага = точка предыдущего шага
            // плюс глубина вдоль заданной нормали.
            const auto pushAlong = [this](double push, const Vector3& n) {
                mStepPose.pos = n * (float)push + mStepStartPos;
            };

            // 0.01 - зазор над порогом.
            switch (mStepContactResult) {
                case 1: {
                    if ((double)mBoxHalfBase + 0.01 > dot) {
                        pushAlong(((double)mBoxHalfBase - dot) + 0.01, col.mHitNormal);
                    }
                    // Пересборка матрицы шага исполняется и без выталкивания.
                    mStepPoseInv = mStepPose.GetInverse();
                    // mStepPose присваивается после того, как слот 18 заполнил отдельный
                    // буфер результата.
                    mStepPose = FitPoseToContact(&mStepPose, &mStepPoseInv, &col.mHitNormal, &col.mHitPoint);
                    break;
                }
                case 2:
                case 4:
                    // Порог у ветки 4 тот же - mBoxHalfLenB.
                    if ((double)mBoxHalfLenB + 0.01 > dot) {
                        pushAlong(((double)mBoxHalfLenB - dot) + 0.01, col.mHitNormal);
                    }
                    break;
                case 3: {
                    const float dotF = (float)dot;
                    // Соседнее снизу к 0.8 значение double: порог должен остаться битово тем же.
                    const double kUprightNormalZ = 0.79999999999999993;
                    if (std::fabs((double)col.mHitNormal.z) > kUprightNormalZ) {
                        if ((double)mBoxHalfLenA + 0.01 > dotF) {
                            pushAlong(((double)mBoxHalfLenA - dotF) + 0.01, col.mHitNormal);
                        }
                    } else {
                        // Нормаль почти горизонтальна (сюда же уходит NaN): выталкивание идёт по
                        // горизонтальной проекции нормали, а порог растягивается на наклон.
                        const float reach = (float)((double)mBoxHalfLenA / std::sqrt(1.0 - (double)col.mHitNormal.z * col.mHitNormal.z * 0.9999));
                        Vector3 flat;
                        flat.x            = col.mHitNormal.x;
                        flat.y            = col.mHitNormal.y;
                        flat.z            = 0.0f;
                        const Vector3 nrm = flat.Normalized();
                        // Гейта на порог у этой ветки нет.
                        pushAlong(((double)reach - dotF) + 0.01, nrm);
                    }
                    break;
                }
                default:
                    break;
            }
        }
    }

    mStepFraction = 1.0f;
    mAnchorType   = kAnchorNone;
    ClearAnchorWindow();

    // Ассерт ортонормальности матрицы места. Третий аргумент - счётчик под-шагов, он
    // только печатается в диагностике.
    TestAM(&mStepPose, "MoveItem_2_1_3 #2", mSubStepIndex);

    // Результат слота 17 - маска состояния контакта, по которой слот 23 выбирает ветку
    // цикла.
    float contactProjection = 0.0f;
    mStepContactResult      = ResolveContact(&mStepPose, &mStepFraction, &contactProjection, &mStepContact, flags);
}

// 0x591680 (слот 41) - приём импульса удара. После гейта (|impulse| / mMass >= 2.0f,
// NaN выходит) тело считает две локали без использования и в объект не пишет.
void MovingBox::ApplyImpulse(Vector3* dir, Vector3* impulse) {
    if (mIsGuest != 0) {
        return;
    }
    if (mWearRecords == nullptr) {
        return;
    }
    if (mWearRecordCount == 0) {
        return;
    }

    const Vector3 imp = *impulse;
    if (!(imp.Length() / mMass >= 2.0f)) {
        return;
    }

    const Vector3 world  = mPosMatrixInv.TransformPoint(*dir);
    const Vector3 unused = world.Normalized();
    (void)unused;
}

// 0x58E210 (слот 50)
void MovingBox::SendHit(MovingItem* target, ColPoint* col, float force) {
    MovingItem::SendHit(target, col, force);
}

// 0x58FB20 (слот 55)
Vector3 MovingBox::ProbeGroundBelow() {
    return MovingItem::ProbeGroundBelow();
}

// Отладочная метка точки бокса: косой крест 4x4 цветом color и прямой 6x6
// цветом 0. Точка - в системе полной матрицы рендерера, глубина по y.
static void DrawBoxDebugMarker(GfxSurface* surface, const Vector3& v, int32 color) {
    // NaN и v.y <= 1 - мимо
    if (!(v.y > 1.0f)) {
        return;
    }
    const int32 width  = surface->mWidth;
    const int32 height = surface->mHeight;
    const int32 sx     = static_cast<int32>((double)v.x / v.y * width * 0.5f + width / 2);
    const int32 sy     = static_cast<int32>(height / 2 - (double)v.z / v.y * height * 0.5f);
    DrawLine(surface, sx - 2, sy - 2, sx + 2, sy + 2, SurfaceColor::Index(static_cast<uint8>(color)));
    DrawLine(surface, sx + 2, sy - 2, sx - 2, sy + 2, SurfaceColor::Index(static_cast<uint8>(color)));
    DrawLine(surface, sx, sy - 3, sx, sy + 3, SurfaceColor::Index(0));
    DrawLine(surface, sx - 3, sy, sx + 3, sy, SurfaceColor::Index(0));
}

// 0x590CC0 (блочный слот 12).
// Износ (слот 58), MovingItem::Render, затем при gConfBolvanShow == 2 -
// отладочные метки: точки бокса (детализация 3) либо сфера столкновения
// (детализация 2, число меридианов от дистанции до камеры, не больше 20).
void MovingBox::DrawDebugMarkers(Renderer* renderer) {
    MovingItem::DrawDebugMarkers(renderer);
    if (gConfBolvanShow != 2) {
        return;
    }

    const Matrix m            = renderer->GetFullMatrix();
    GfxSurface* const surface = renderer->GetOverlaySurface();
    Vector3 point;
    if (mBoxCollisionDetail == kBoxDetailBox) {
        while (NextBoxPoint(&point)) {
            DrawBoxDebugMarker(surface, m.TransformPoint(mPosMatrixA.TransformPoint(point)), 5);
        }
    }
    if (mBoxCollisionDetail != kBoxDetailBall) {
        return;
    }

    const Matrix viewMatrix = gViewProvider->GetViewMatrix();
    const Vector3 toCamera  = mPosMatrixA.pos - viewMatrix.pos;
    int32 meridians         = static_cast<int32>(600.0 / toCamera.Length());
    if (meridians > 20) {
        meridians = 20;
    }
    const Vector3 center = mPosMatrixA.TransformPoint(mBoxCenter);
    int32 color          = 4;
    for (int32 i = 0; i < meridians; ++i) {
        for (int32 axis = 0; axis < 2; ++axis) {
            Vector3 p = center;
            if (axis != 0 || i != 0) {
                const float angle = static_cast<float>(i * 6.283185307179586 / meridians);
                const Matrix rot  = axis != 0 ? Matrix::RotationX(angle) : Matrix::RotationY(angle);
                p                 = rot.TransformPoint(gWorldUp) * mBoxRadius + center;
                color             = 5;
            }
            DrawBoxDebugMarker(surface, m.TransformPoint(p), color);
        }
    }
}

// 0x5907B0 (слот 56). Посадить бокс в точку pos с нормалью dir: поза сдвигается
// вдоль dir так, чтобы её центр лежал на плоскости контакта; при flag != 0
// ориентация перестраивается - "вперёд" мира в системе позы, ось dir x W, углы через
// asin. Дальше слот 18 по контакту, комната по отрезку "прежняя позиция -> новая"
// (промах - Destroy) и слот 35.
void MovingBox::PlaceOnContact(Vector3* pos, Vector3* dir, int32 flag) {
    if (mColPlaneCount == 0) {
        return;
    }

    Vector3 target = *pos;
    if (mBoxKind == kBoxKindVehicle && mPosMatrixA.up.z > 0.7) {
        target = *dir * 0.4f + *pos;
    }

    const Vector3& cur = mPosMatrixA.pos;
    const float depth  = (float)(cur - target).DotD(*dir);

    float px, py, pz, rx, ry, rz;
    mPosMatrixA.GetPosAndRot(&px, &py, &pz, &rx, &ry, &rz);

    const Vector3 center = cur - *dir * depth;

    Matrix placed = mPosMatrixA;
    if (flag != 0) {
        const Vector3 front = mPosMatrixA.TransformDir(gWorldFront);
        const Vector3 side  = dir->Cross(front);
        const Vector3 axisN = side.Cross(*dir).Normalized();
        const Vector3 fwd   = axisN.Cross(*dir);
        const float tilt    = (float)-std::asin((double)axisN.z);
        const double roll   = -std::asin((double)fwd.z);
        placed              = Matrix::FromPosAndRot(center.x, center.y, center.z, rx, tilt, roll);
    }
    placed.pos = center;

    const Matrix placedInv = placed.GetInverse();
    Matrix fitted          = FitPoseToContact(&placed, &placedInv, dir, &target); // слот 18

    BlockBase* room = FindRoomForSegment(static_cast<BlockContainer*>(mBlockA),
        &mPosMatrixA.pos,
        &fitted.pos,
        mRoomTransitionName);
    if (room == nullptr) {
        room = mBlockA;
        Destroy();
    }
    SetPoseSafe(room, &fitted); // слот 35
}

// 0x58BA30 (слот 57)
void MovingBox::ClearWearRecords() {
    mWearRecords     = nullptr;
    mWearRecordCount = 0;
}

// 0x590C80 (слот 58) - записи износа в состояние экземпляра: каждому блоку "Damage<зона>Key"
// номер списка, равный уровню повреждения зоны
void MovingBox::ApplyWearRecords() {
    for (int32 i = 0; i < mWearRecordCount; ++i) {
        const VehicleWearRecord& rec = mWearRecords[i];
        mModelState.SetList(rec.mDamageKeyBlock, rec.mValue);
    }
}

// 0x58F180 - поставить бит режима бокса. Режима 4 в наборе нет, в отличие от
// ClearBoxFlag. Возврат - новое значение поля, на неизвестном режиме - сам mode.
int MovingBox::SetBoxFlag(int mode) {
    if (mode == kBoxAutoDetail) {
        mBoxFlags |= kBoxAutoDetail;
        return mBoxFlags;
    }
    if (mode == kBoxSettleAtRest) {
        mBoxFlags |= kBoxSettleAtRest;
        return mBoxFlags;
    }
    if (mode == kBoxRestHandling) {
        mBoxFlags |= kBoxRestHandling;
        return mBoxFlags;
    }
    return mode;
}

// 0x590B40. Отрезок [pos + 5 * up, pos - 100 * up] через ProbeSegmentOrSweep (радиус
// 0, владелец - сам бокс), попадание - слот 56. Нижний конец считается от уже
// округлённого верхнего. Возврат вызыватели не читают.
int MovingBox::DropOnGround(int32 flag) {
    if (mColPlaneCount == 0) {
        return 0;
    }
    ColPoint q;
    const Vector3& pos   = mPosMatrixA.pos;
    const Vector3 top    = gWorldUp * 5.0f + pos;
    const Vector3 bottom = top - gWorldUp * 100.0f;
    const int32 r        = ProbeSegmentOrSweep(mBlockA, this, 0.0f, &top, &bottom, &q);
    if (r != 0) {
        PlaceOnContact(&q.mHitPoint, &q.mHitNormal, flag);
    }
    return r;
}

// 0x58F1D0 - снять бит режима бокса (только 1/2/4/8).
int MovingBox::ClearBoxFlag(int mode) {
    if (mode == kBoxAutoDetail || mode == kBoxSettleAtRest || mode == kBoxGuestCollides || mode == kBoxRestHandling) {
        mBoxFlags &= ~mode;
        return mBoxFlags;
    }
    return mode;
}

// 0x58F230
void MovingBox::SetBoxCollisionDetail(uint32 flag) {
    if (flag < 2) {
        mBoxCollisionDetail = flag;
        return;
    }
    if (flag >= 4) {
        WriteLogError("_MovingBox::set_Box_Collision_Detail() : flag<0||flag>3");
    }
    mBoxDetailRequest = flag;
}

// 0x58CE20. При переполнении массива возвращает 0 и ничего не пишет.
int MovingBox::AddBoxPoint(int corner, const Vector3* pt, int kind) {
    if (corner) {
        if (mRayCornerCount >= 4) {
            return 0;
        }
        mObstacleRayCorners[mRayCornerCount] = *pt;
        mRayCornerFlags[mRayCornerCount]     = 1;
        mRayCornerCount                      = mRayCornerCount + 1;
        return mRayCornerCount;
    }
    if (mColPointCount >= 20) {
        return 0;
    }
    mColPoints[mColPointCount]     = *pt;
    mColPointKinds[mColPointCount] = kind;
    mColPointCount                 = mColPointCount + 1;
    return mColPointCount;
}

// 0x58CED0. Граница mRayCornerCount перечитывается на каждой итерации; ёмкость 4 не
// проверяется: при mRayCornerCount > 4 запись уходит в mColPointKinds.
// Возврат - счётчик итераций.
int32 MovingBox::MarkAllRayCorners() {
    int32 i = 0;
    if (mRayCornerCount > 0) {
        do {
            mRayCornerFlags[i] = 1;
            ++i;
        } while (i < mRayCornerCount);
    }
    return i;
}

// 0x58B4F0
void MovingBox::SetColPlane(ColPlane& slot, const Plane& plane) {
    slot.mNormal = plane.normal;
    slot.mDist   = plane.dist;
    slot.mPoint  = slot.mNormal * -slot.mDist;
}

// 0x58F270
uint32 MovingBox::SetBoxMode(uint32 mode) {
    if (mode <= 2) {
        mBoxCollisionDetail = mode;
        mBoxDetailRequest   = 0;
        return mode;
    }
    if (mode == kBoxDetailBox && mBoxCollisionDetail != kBoxDetailBox) {
        mBoxDetailRequest = kBoxDetailBox; // пульс 3 -> 0
        mBoxDetailRequest = 0;
        return mode;
    }
    mBoxDetailRequest = 0;
    return mode;
}

void MovingBox::CheckBoxModes() {
    if ((mBoxFlags & kBoxAutoDetail) != 0) {
        const int32 detail = mBoxCollisionDetail;
        if (detail == kBoxDetailNone || detail == 1 || detail == kBoxDetailBall) {
            constexpr float kBallToBoxDistance = 30.0f;
            constexpr float kNoneToBoxDistance = 100.0f;
            const double distance              = (GetPlayerReferencePos() - mPosMatrixA.pos).Length();
            if (detail == kBoxDetailBall) {
                if (distance < kBallToBoxDistance) {
                    mBoxCollisionDetail = kBoxDetailBox;
                }
            } else if (distance < kNoneToBoxDistance) {
                mBoxDetailRequest = kBoxDetailBox;
            }
        }
    }

    const int32 request = mBoxDetailRequest;
    if (request != kBoxDetailBox && request != kBoxDetailBall) {
        if (request != kBoxDetailNone && request != 1) {
            WriteLogError("_MovingBox::check_box_modes():try_set_box!=MOVE_BOX_AS_BALL||MOVE_BOX_AS_BOX");
        }
        return;
    }
    if (request == mBoxCollisionDetail) {
        return;
    }
    bool switched;
    if (request == kBoxDetailBox) {
        mPointWalkMode = kWalkRayCorners;
        TrySetPointWalkMode(kWalkColPoints);
        switched = mPointWalkMode == kWalkColPoints;
    } else {
        switched = FindOverlappingNeighbour() == nullptr;
    }
    if (!switched) {
        return;
    }
    const int32 target = mBoxDetailRequest;
    if (target == kBoxDetailBall) {
        mBoxCollisionDetail = kBoxDetailBall;
    }
    if (target == kBoxDetailBox) {
        mBoxCollisionDetail = kBoxDetailBox;
    }
    mBoxDetailRequest = 0;
}

int32 MovingBox::ApplyWearDamage(int32 zone, float amount, int32* changed, int32* completed) {
    if (!mWearRecords || !mWearRecordCount || zone < 0 || zone >= mWearRecordCount) {
        return 0;
    }
    VehicleWearRecord& record = mWearRecords[zone];
    const int32 before        = record.mValue;
    record.AddWear(amount);
    if (record.mValue == before) {
        return 0;
    }
    ++*changed;
    if (record.mValue == record.mSource) {
        ++*completed;
    }
    return 1;
}

namespace {

// 0x58BA40 - ускорения, удерживающие точку contactPoint на опоре с нормалью normal:
// linear - линейное (мир), angular - угловое (кузов). 0 - точка уходит от опоры, оба
// выхода нулевые.
int32 ComputeContactResponse(const Matrix& pose, const Vector3& velocity, const Vector3& angularVelocity, const Vector3& inertia, const Vector3& contactPoint, const Vector3& normal, float mass, Vector3* linear, Vector3* angular) {
    const float rate        = static_cast<float>(gViewProvider->mGlobalRate);
    const Vector3 arm       = contactPoint - pose.pos;
    const Vector3 axisUp    = arm.Normalized();
    const Vector3 axisRight = normal.Cross(axisUp).Normalized();
    const Vector3 axisFront = axisUp.Cross(axisRight);
    const Vector3 pointVelocity =
        pose.TransformDir(angularVelocity).Cross(arm) + velocity + gDefaultGravity * rate;

    const double rightLengthSq = axisRight.LengthSq();
    // Нулевая и NaN-ось - отказ; NaN-скорость тоже отказ
    if (!(rightLengthSq < 0.0 || rightLengthSq > 0.0) || !(pointVelocity.Dot(arm) >= 0.0f) || normal.Dot(pointVelocity) > 0.0f) {
        *linear  = gZeroVector;
        *angular = gZeroVector;
        return 0;
    }

    Matrix rotation = pose;
    rotation.pos    = gZeroVector;
    Matrix contactBasis;
    contactBasis.right         = axisRight;
    contactBasis.front         = axisFront;
    contactBasis.up            = axisUp;
    const Matrix toContact     = contactBasis.GetInverse();
    const Matrix bodyToContact = rotation * toContact;
    const Matrix contactToBody = bodyToContact.GetInverse();
    const Matrix inertiaTensor = Matrix::Scale(inertia.x, inertia.y, inertia.z);

    Matrix loaded        = contactToBody * inertiaTensor * bodyToContact;
    const double armLoad = arm.LengthSq() * mass;
    loaded.right.x       = static_cast<float>(armLoad + loaded.right.x);
    loaded.front.y       = static_cast<float>(armLoad + loaded.front.y);
    const Matrix solve   = loaded.GetInverse();

    const Vector3 torque  = toContact.TransformDir(arm.Cross(gDefaultGravity));
    const Vector3 impulse = solve.TransformDir(Vector3 {-(torque.x * mass), 0.0f, 0.0f});
    *angular              = contactToBody.TransformDir(impulse);
    *linear               = arm.Cross(contactBasis.TransformDir(impulse));
    return 1;
}

// Вставить d в возрастающую четвёрку nearest; индекс вставки, -1 - не вошло.
int32 InsertNearest(float (&nearest)[4], float d) {
    for (int32 k = 0; k < 4; ++k) {
        // NaN встаёт первым
        if (!(d >= nearest[k])) {
            for (int32 j = 3; j > k; --j) {
                nearest[j] = nearest[j - 1];
            }
            nearest[k] = d;
            return k;
        }
    }
    return -1;
}

} // namespace

void MovingBox::MakeNewBoxPos(float stepBlend) {
    const float dt              = static_cast<float>(GetClampedFrameDt());
    const Vector3 entryVelocity = mVelocity;

    // NaN-скорость идёт в ветку опоры
    if (!(static_cast<double>(dt) * mGravity.z + mVelocity.z >= 0.0f)) {
        float nearest[4] = {100.0f, 100.0f, 100.0f, 100.0f};
        Vector3 point;
        Vector3 contactPoint;
        Vector3 contactNormal;
        while (const int32 cursor = NextBoxPoint(&point)) {
            const Vector3 world   = mPosMatrixA.TransformPoint(point);
            const ColPoint& query = mColQueries[cursor - 1];
            // NaN-дистанция точку не отсекает
            if (!((query.mHitPoint - world).LengthSq() >= 5.0)) {
                if (InsertNearest(nearest, (world - query.mHitPoint).Dot(query.mHitNormal)) == 0) {
                    contactPoint  = query.mHitPoint;
                    contactNormal = query.mHitNormal;
                }
            }
        }
        const float nearestPoint = nearest[0];

        // При NaN удержание тоже пробуется
        if (!(nearestPoint >= 0.3)) {
            Vector3 linear;
            Vector3 angular;
            if (ComputeContactResponse(mPosMatrixA, mVelocity, mAngularVelocity, mInertia, contactPoint, contactNormal, mMass, &linear, &angular)) {
                mDeltaAngularVelocity = angular * dt;
                mDeltaVelocity        = linear * dt;
                mVelocity += mDeltaVelocity;
                mAngularVelocity += mDeltaAngularVelocity;
                mAngularMomentum = mPosMatrixA.TransformDir(mAngularVelocity * mInertia);
                mStepTranslation = mVelocity * dt;
                mStepRotation    = mAngularVelocity * dt;
                return;
            }
        }

        for (int32 k = 0; k < 4; ++k) {
            nearest[k] = 100.0f;
        }
        const int32 planeCount = mColPlaneCount;
        for (int32 i = 0; i < planeCount; ++i) {
            const Vector3 world = mPosMatrixA.TransformPoint(mColPlanesBody[i].mPoint);
            InsertNearest(nearest, (world - mLastContact.mHitPoint).Dot(mLastContact.mHitNormal));
        }

        // Зазор до опоры: смесь ближайшей точки бокса и глубины плоскостей, вес
        // плоскостей больше, когда за кадр бокс падает дальше четверти зазора.
        const double fallDepth = std::fabs(static_cast<double>(dt) * mGravity.z * dt * 0.5f) * 4.0;
        // NaN - ветка половины
        const double clearance = !(fallDepth >= nearest[0])
                                     ? (static_cast<double>(nearest[0]) * 0.5f - nearestPoint) * 0.25f + nearestPoint
                                     : (static_cast<double>(nearest[0]) * 0.33333334f - nearestPoint) * 0.125f + nearestPoint;

        const Vector3& normal = mLastContact.mHitNormal;
        // NaN-зазор и NaN-скорость дают скольжение вдоль опоры
        if (!(clearance >= 0.0f) && !(mVelocity.Dot(normal) >= 0.0)) {
            Vector3 slide = normal.Cross(mVelocity).Cross(normal);
            Check_V_len(&slide, "_MovingBox::make_new_Pos #0", 150.0f);
            mVelocity        = slide;
            mStepTranslation = mVelocity * dt;
            return;
        }

        float rootA;
        float rootB;
        if (SolveQuadratic(mGravity.z * -0.5f, -mVelocity.z, static_cast<float>(-clearance), &rootA, &rootB)) {
            // NaN - второй корень
            const bool useRootB = !(rootA >= rootB);
            float impactTime    = useRootB ? rootB : rootA;
            if (!(dt >= std::fabs(impactTime))) {
                // Ноль и NaN дают минус
                const int32 sign = impactTime > 0.0f ? 1 : -1;
                impactTime       = static_cast<float>(sign * dt);
            }
            const double step = (1.0 - stepBlend) * impactTime + static_cast<double>(dt) * stepBlend;
            mDeltaVelocity    = (dVector3(mGravity) * step).ToVector3();
            Vector3 velocity  = mVelocity + mDeltaVelocity;
            Check_V_len(&velocity, useRootB ? "_MovingBox::make_new_Pos #2" : "_MovingBox::make_new_Pos #1", 150.0f);
            mVelocity = velocity;
        } else {
            mDeltaVelocity = mGravity * dt;
            mVelocity += mDeltaVelocity;
        }
    } else {
        mDeltaVelocity = mGravity * dt;
        mVelocity += mDeltaVelocity;
    }

    const Vector3 delta = mVelocity - entryVelocity;
    const float speed   = static_cast<float>(mVelocity.Length());
    // NaN-скачок гасит скорость, NaN-модуль - нет
    if (!(static_cast<double>(dt) * 15.0f >= delta.Length()) || speed > 100.0f) {
        for (int32 pass = 0; pass < 2; ++pass) {
            const Vector3 halfVelocity = mVelocity * 0.5f;
            SetV(&halfVelocity, nullptr);
            const Vector3 halfMomentum = mAngularMomentum * 0.5f;
            SetWMP(&halfMomentum, nullptr);
        }
    }
    Check_V_len(&mVelocity, "_MovingBox::make_new_Pos #3", 150.0f);
    mStepTranslation = mVelocity * dt;
}

void MovingBox::TrySetPointWalkMode(int32 mode) {
    if (mForceColPointWalk != 0) {
        mode = kWalkColPoints;
    }
    if (mode == mPointWalkMode) {
        return;
    }
    if (mode == kWalkRayCorners) {
        mPointWalkMode = kWalkRayCorners;
        return;
    }
    ColPoint contact;
    BlockBase* const startRoom = mBlockA;
    Matrix startPose           = mPosMatrixA;
    int32 attempt              = 0;
    for (; attempt < 3; ++attempt) {
        float depth;
        if (FindDeepestContact(&contact, &depth) == 0) {
            break;
        }
        Matrix pose = mPosMatrixA;
        pose.pos += (dVector3(contact.mHitNormal) * (depth + 0.01)).ToVector3();
        BlockBase* room = ResolveRoomForBoxSegment(static_cast<BlockContainer*>(mBlockA),
            &mPosMatrixA.pos,
            &pose.pos);
        if (room == nullptr) {
            room = mBlockA;
            Destroy();
        }
        SetPoseSafe(room, &pose);
    }
    if (attempt == 3) {
        SetPoseSafe(startRoom, &startPose);
        return;
    }
    mPointWalkMode = mode;
}

MovingItem* MovingBox::FindOverlappingNeighbour() {
    const Vector3 pos = mPosMatrixA.pos;
    for (int32 i = 0; i < 6; ++i) {
        MovingItem* const neighbour = mNeighbours[i];
        if (neighbour == nullptr) {
            return nullptr;
        }
        const Vector3 center = neighbour->GetPosMatrix().TransformPoint(neighbour->mBoxCenter);
        const double distSq  = dVector3(center - pos).LengthSq();
        const double reachA  = neighbour->mBoxRadius + mBoxHalfLenA;
        const float reachB   = neighbour->mBoxHalfLenA + mBoxRadius;
        // NaN-дистанция засчитывается пересечением
        if (!(distSq > reachA * reachA) || !(distSq >= reachB * reachB)) {
            return neighbour;
        }
    }
    return nullptr;
}

int32 MovingBox::FindDeepestContact(ColPoint* out, float* depth) {
    ContactCollector cc;
    const int32 found = CollectBoxPointContactsAll(this, &gIdentityMatrix, &cc, kStepFromCenter);
    if (found == 0) {
        return found;
    }
    float best      = 0.0f;
    int32 bestIndex = 0;
    for (int32 i = 0; i < cc.mCount; ++i) {
        // NaN-проекция перехватывает выбор
        if (cc.mOwner[i] != 0 && !(best >= cc.mProjection[i])) {
            best      = cc.mProjection[i];
            bestIndex = i;
        }
    }
    out->mHitPoint       = cc.mPoints[bestIndex];
    out->mHitNormal      = cc.mNormals[bestIndex];
    out->mHitOwner       = cc.mHitOwners[bestIndex];
    out->mHitShapeParams = static_cast<ShapeParams*>(cc.mShapeParams[bestIndex]);
    if (cc.mOwner[bestIndex] == -1) {
        out->mMatrix = cc.mMatrices[bestIndex];
    }
    *depth = best;
    return 1;
}
