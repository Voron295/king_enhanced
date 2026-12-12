#include "BlockRoomDesc.h"

#include "BlockRoom.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/Renderer.h"
#include "io/GameFile.h"
#include "math/Matrix.h"

#include <cmath>
#include <cstring>
#include <optional>

// 0x5FB740 - p лежит на отрезке [a, b] с допуском fabs(b-a) + 0.001
static bool IsWithinSegment(float p, float a, float b) {
    float tol = (float)(fabs((double)b - a) + 0.001);
    return fabs((double)p - b) <= tol && fabs((double)p - a) <= tol;
}

BlockRoomDesc::BlockRoomDesc(const char* name)
    : BlockBase(name, BlockType::RoomDesc) {}

// 0x5FC2D0
// Формат: центр+радиус, имя (32 байта), затем две точки - диагональ квада. Ветки нормали выбираются
// по перепаду высоты диагонали
int BlockRoomDesc::ReadFromFile(FILE* f, void* data1, void* data2) {
    Vector3 start {};
    Vector3 end {};

    ReadVector4FromFile(mCenter, f);

    char buf[80];
    ReadNameFromFile(buf, f);

    int32 i = 0;
    while (buf[i] && buf[i] != ':') {
        ++i;
    }

    mLinkedBlock = nullptr;
    if (buf[i]) {
        // name-режим "roomA:roomB"
        SetFlag(BlockFlag::PortalNamed);
        buf[i] = 0;
        strcpy(mRoomName0, buf);
        strcpy(mRoomName1, &buf[i + 1]);
    } else {
        // link-режим: отложенная ссылка на соседний блок
        if (mName && !strncmp(mName, "mirror", 6)) {
            mIsMirror = 1;
        }
        gNamedResourceStorage.SetLink(buf, &mLinkedBlock);
    }

    ReadVectorFromFile(start, f);
    ReadVectorFromFile(end, f);

    Vector3 normal;
    if (fabs((double)start.z - end.z) >= 0.1) {
        // Вертикальный портал (дверной проем): диагональ с перепадом высоты
        float dz = end.z - start.z;
        normal.x = dz * (start.y - end.y);
        normal.y = -(dz * (start.x - end.x));
        normal.z = 0.0f;

        mCorners[1] = {end.x, end.y, start.z};
        mCorners[3] = {start.x, start.y, end.z};
    } else {
        // Плоский портал (пол/потолок)
        float dy = end.y - start.y;
        normal.x = -(dy * (start.z - end.z));
        normal.y = 0.0f;
        normal.z = dy * (start.x - end.x);

        mCorners[1] = {end.x, start.y, end.z};
        mCorners[3] = {start.x, end.y, end.z};
    }
    mPlaneNormal = normal.Normalized();

    mCorners[0] = start;
    mCorners[2] = end;
    return 1;
}

// 0x5FB790 - portal culling + зеркала: если камера с лицевой стороны и квад
// видим, через PushPortalWindow строится обрезанная проекция + окно (для
// "mirror*" - еще и матрица отражения), в нем рисуется mLinkedBlock со своим
// GameModule. Name-режим (без mLinkedBlock) не рисуется
int BlockRoomDesc::Render(int renderFlags, Renderer* renderer) {
    if (!BlockBase::Render(renderFlags, renderer)) {
        return 0;
    }
    if (!mLinkedBlock || (renderFlags & kDrawNoPortals)) {
        return 0;
    }

    if (renderer->IsPointVisible(&mCenter)) {
        Vector3* cam = renderer->GetWorldCameraPos();
        float side   = mPlaneNormal.z * (mCorners[0].z - cam->z) + mPlaneNormal.y * (mCorners[0].y - cam->y) + mPlaneNormal.x * (mCorners[0].x - cam->x);
        if (side > 0.0f && renderer->PushPortalWindow(mCorners, mIsMirror)) {
            GameModule* linkedModule = mLinkedBlock->mModule;
            if (linkedModule != mModule) {
                renderer->SetupFromGameModule(linkedModule);
            }

            {
                std::optional<Renderer::MirrorRoomScope> mirrorRoom;
                if (mIsMirror) {
                    mirrorRoom.emplace(renderer);
                }
                mLinkedBlock->Render(renderFlags, renderer);
            }

            if (mLinkedBlock->mModule != mModule) {
                renderer->SetupFromGameModule(mModule);
            }

            renderer->PopPortalWindow();
        }
    }
    return 1;
}

void BlockRoomDesc::Collect(int renderFlags, RenderCollector& collector) {
    if (!BeginCollect(collector) || !mLinkedBlock || (renderFlags & kDrawNoPortals) || !collector.IsPointVisible(&mCenter)) {
        return;
    }
    const Vector3& cam = collector.GetView().GetWorldCameraPos();
    const float side   = mPlaneNormal.z * (mCorners[0].z - cam.z) + mPlaneNormal.y * (mCorners[0].y - cam.y) + mPlaneNormal.x * (mCorners[0].x - cam.x);
    if (!(side > 0.0f) || !collector.PushPortalWindow(mCorners, mIsMirror)) {
        return;
    }
    if (mIsMirror) {
        collector.BeginMirrorRoom();
    }
    mLinkedBlock->Collect(renderFlags, collector);
    if (mIsMirror) {
        collector.EndMirrorRoom();
    }
    collector.PopPortalWindow();
}

// 0x5FBD60
// Пересечение сегмента запроса с квадом портала (луч должен идти против
// нормали). При попадании: с mLinkedBlock - запрос продолжается в соседе
// (результат | kColHitRoom, mRoomBlock = сосед если тот сам комнату не нашел);
// без mLinkedBlock - kColHitRoomTransition (обертка запишет строку перехода).
// Отдельная mirror-ветка (kColQuerySweep) учитывает радиус пробы
int BlockRoomDesc::ProcessColPointBody(int colFlags, ColPoint& point) {
    if (mIsMirror) {
        return 0;
    }
    if (IsFlagSet(BlockFlag::Hidden)) {
        return 0;
    }
    if (point.mSegStart.ApproxEquals(point.mSegEnd)) {
        return 0;
    }

    Vector3 p0 = point.mMatrix.TransformPoint(point.mSegStart);
    Vector3 p1 = point.mMatrix.TransformPoint(point.mSegEnd);
    Vector3 dir {p1.x - p0.x, p1.y - p0.y, p1.z - p0.z};

    const Vector3& n  = mPlaneNormal;
    const Vector3& c0 = mCorners[0];
    const Vector3& c2 = mCorners[2];

    float denom = n.x * dir.x + n.y * dir.y + n.z * dir.z;
    if (denom <= 0.00001f) {
        return 0;
    }

    float nDotP0 = n.x * p0.x + n.y * p0.y + n.z * p0.z;
    float nDotC0 = n.x * c0.x + n.y * c0.y + n.z * c0.z;

    float t = -(nDotP0 - nDotC0) / denom;
    if (t >= 0.0f && t < 1.00001f) {
        Vector3 hit {p0.x + t * dir.x, p0.y + t * dir.y, p0.z + t * dir.z};
        if (IsWithinSegment(hit.x, c0.x, c2.x) && IsWithinSegment(hit.y, c0.y, c2.y) && IsWithinSegment(hit.z, c0.z, c2.z)) {
            if (mLinkedBlock) {
                int r = mLinkedBlock->ProcessColPoint(colFlags, point);
                if (!(r & kColHitRoom)) {
                    point.mRoomBlock = (BlockRoom*)mLinkedBlock;
                }
                return r | kColHitRoom;
            }
            point.mRoomTransition[0] = 0;
            return kColHitRoomTransition;
        }
        return 0;
    }

    // Mirror-путь: пересечение с учетом радиуса пробы (сдвиг вдоль нормали)
    if (mLinkedBlock && (colFlags & kColQuerySweep)) {
        float t2 = -(nDotP0 - nDotC0 + point.mRadius) / denom;
        if (t2 >= 0.0f && t2 <= 1.0f) {
            Vector3 hit {p0.x + t2 * dir.x + n.x * point.mRadius,
                p0.y + t2 * dir.y + n.y * point.mRadius,
                p0.z + t2 * dir.z + n.z * point.mRadius};
            if (IsWithinSegment(hit.x, c0.x, c2.x) && IsWithinSegment(hit.y, c0.y, c2.y) && IsWithinSegment(hit.z, c0.z, c2.z)) {
                return mLinkedBlock->ProcessColPoint(colFlags, point);
            }
            return 0;
        }
    }
    return 0;
}

// 0x5FC230 - обертка: пересечение границы без mLinkedBlock (kColHitRoomTransition) пишет
// строку "roomA::roomB" в ColPoint и возвращает 0
int BlockRoomDesc::ProcessColPoint(int colFlags, ColPoint& point) {
    int r = ProcessColPointBody(colFlags, point);
    if (r & kColHitRoomTransition) {
        strcpy(point.mRoomTransition, mRoomName0);
        strcat(point.mRoomTransition, "::");
        strcat(point.mRoomTransition, mRoomName1);
        r = 0;
    }
    return r;
}

// 0x5FBC00 - продолжает проход в mLinkedBlock за порталом: камера (позиция из обратной матрицы viewMatrix)
// должна быть с лицевой стороны и ближе 1000 единиц; маркер кадра (mPortalFrameMarker соседа) защищает
// от повторного входа. Зеркальные порталы (mIsMirror) в этом проходе не участвуют
int BlockRoomDesc::PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) {
    if (!mLinkedBlock) {
        return 0;
    }
    if (!BlockBase::PreRender(renderFlags, nodeMatrix, viewMatrix, renderer)) {
        return 0;
    }
    if (mIsMirror) {
        return 0;
    }

    Matrix inv = viewMatrix->GetInverse();

    Vector3 d {mCorners[0].x - inv.pos.x, mCorners[0].y - inv.pos.y, mCorners[0].z - inv.pos.z};
    float dot = mPlaneNormal.x * d.x + mPlaneNormal.y * d.y + mPlaneNormal.z * d.z;
    float len = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);

    if (dot > 1e-5f && len < 1000.0f) {
        if (mLinkedBlock->mType != BlockType::Room) {
            mLinkedBlock->PreRender(renderFlags, nodeMatrix, viewMatrix, renderer);
            return 1;
        }
        BlockRoom* room   = static_cast<BlockRoom*>(mLinkedBlock);
        const int32 frame = renderer->GetView().mFrameMarker;
        if (room->mPortalFrameMarker == frame) {
            return 0;
        }
        room->mPortalFrameMarker = frame;
        room->PreRender(renderFlags, nodeMatrix, viewMatrix, renderer);
    }
    return 1;
}
