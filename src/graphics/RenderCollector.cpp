#include "graphics/RenderCollector.h"

#include "game/blocks/BlockBase.h"
#include "graphics/DisplayState.h"
#include "graphics/Material.h"
#include "graphics/RenderView.h"
#include "graphics/scene3d/StaticMeshArena.h"
#include "math/EngineAxes.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <utility>

namespace {

// Базовые уровни стеков ставит камера вида, окна порталов и пространства объектов
// лежат выше
constexpr int32 kBaseLevel = 1;

// Во сколько раз матрица растягивает сферу: по наибольшей оси
float MaxScale(const Matrix& m) {
    return static_cast<float>(std::sqrt(std::max({m.right.LengthSq(), m.front.LengthSq(), m.up.LengthSq()})));
}

} // namespace

RenderCollector::RenderCollector(const RenderView& view)
    : mView(view) {}

void RenderCollector::ResetViewport() {
    mViewportX     = 0;
    mViewportY     = 0;
    mViewportHalfW = mView.GetBaseHalfW();
    mViewportHalfH = mView.GetBaseHalfH();
}

void RenderCollector::PushViewport() {
    mViewportStackX[mViewportStackDepth]     = mViewportX;
    mViewportStackY[mViewportStackDepth]     = mViewportY;
    mViewportStackHalfW[mViewportStackDepth] = mViewportHalfW;
    mViewportStackHalfH[mViewportStackDepth] = mViewportHalfH;
    ++mViewportStackDepth;
}

// 0x5AE070 - стеки сбрасываются на уровень 1: полная матрица view * proj и её инверсия,
// проекция, единичный мир; базовый вьюпорт - в стек
void RenderCollector::SetCamera(const Matrix& view, const Matrix& proj) {
    ResetViewport();
    mFullMatrixTop      = 0;
    mProjMatrixTop      = 0;
    mViewportStackDepth = 0;
    mWorldMatrixTop     = 0;
    mWorldOverflowDepth = 0;

    const Matrix full                       = view * proj;
    mFullMatrixStack[mFullMatrixTop + 1]    = full;
    mFullMatrixInvStack[mFullMatrixTop + 1] = full.Inverse();
    ++mFullMatrixTop;
    mProjMatrixStack[mProjMatrixTop + 1] = proj;
    ++mProjMatrixTop;
    mWorldMatrixStack[mWorldMatrixTop + 1] = kIdentityMatrix;
    ++mWorldMatrixTop;
    PushViewport();
    mAcceptance = {};
    ++mTransformStamp;
}

// 0x5AE510 - push мировой матрицы. relative - local домножается на текущую вершину
// мирового стека, иначе кладётся абсолютной. Строит полную матрицу уровня и её инверсию.
// Стек на пределе - матрица не кладётся, поддерево рисуется в пространстве родителя
bool RenderCollector::PushWorld(const Matrix& local, bool relative) {
    const int32 top = mWorldMatrixTop;
    if (top >= kMatrixStackLimit || mFullMatrixTop >= kMatrixStackLimit) {
        ++mWorldOverflowDepth;
        return false;
    }

    Matrix worldView;
    if (relative) {
        mWorldMatrixStack[top + 1] = local * mWorldMatrixStack[top];
        ++mWorldMatrixTop;
        worldView = mWorldMatrixStack[mWorldMatrixTop] * mView.mViewMatrix;
    } else {
        mWorldMatrixStack[top + 1] = local;
        ++mWorldMatrixTop;
        worldView = local * mView.mViewMatrix;
    }
    const Matrix worldViewProj           = worldView * mProjMatrixStack[mProjMatrixTop];
    mFullMatrixStack[mFullMatrixTop + 1] = worldViewProj;
    if (mPortalWindowsIgnored > 0) {
        mUnclippedMatrixStack[mFullMatrixTop + 1] = worldView * mProjMatrixStack[1];
    }
    mFullMatrixInvStack[mFullMatrixTop + 1] = worldViewProj.Inverse();
    ++mFullMatrixTop;
    ++mTransformStamp;
    return true;
}

// 0x5AE830 - уровень 1 не выталкивается. Вершины не меняются, пока стек на пределе, поэтому
// неудачные push вложены друг в друга и снимаются первыми
bool RenderCollector::PopWorld() {
    if (mWorldOverflowDepth > 0) {
        --mWorldOverflowDepth;
        return false;
    }
    if (mFullMatrixTop <= 1 || mWorldMatrixTop <= 1) {
        return false;
    }
    --mFullMatrixTop;
    --mWorldMatrixTop;
    ++mTransformStamp;
    return true;
}

Vector3 RenderCollector::GetLodWorldPos() const {
    return mView.mLodEyeSet ? mView.mLodEye : mView.GetWorldCameraPos();
}

float RenderCollector::GetLodDistance(const Vector3& local) const {
    const Vector3 world = GetWorldMatrix().TransformPoint(local);
    return static_cast<float>((world - GetLodWorldPos()).Length());
}

float RenderCollector::GetLodDepth(const Vector3& local) const {
    const Vector3 world = GetWorldMatrix().TransformPoint(local);
    if (mView.mLodDepthSet) {
        const Vector3& axis = mView.mLodDepthAxis;
        const float depth   = world.x * axis.x + world.y * axis.y + world.z * axis.z + mView.mLodDepthOffset;
        if (depth > 0.0f) {
            return depth;
        }
    }
    return static_cast<float>((world - GetLodWorldPos()).Length());
}

Vector3 RenderCollector::GetLodLocalPos() {
    if (!mView.mLodEyeSet) {
        return *GetCameraPos();
    }
    return GetWorldMatrix().GetInverse().TransformPoint(mView.mLodEye);
}

// 0x5B4F00 - dot(камера в локальных координатах, normal) + d > 0.001
int RenderCollector::IsCameraFrontOfPlane(Plane* plane) {
    const Vector3& cam = mFullMatrixInvStack[mFullMatrixTop].pos;
    double side        = cam.Dot(plane->normal) + plane->dist;
    return side > 0.001 ? 1 : 0;
}

// 6 плоскостей frustum из транспонированной полной матрицы уровня (боковые - через cos45):
// FAR (-front), NEAR (front), лево/право (cos45 * (+-right + front)), низ
// (cos45 * (up + front)), верх (направление (0, cos45, -cos45), повёрнутое матрицей). Каждая
// плоскость нормируется по |n|.
void RenderCollector::BuildFrustumPlanes(const Matrix& full, double farRange, double nearVal) {
    mFrustumMatrix = full;
    mFrustumFar    = farRange;
    mFrustumNear   = nearVal;
    mFrustumValid  = true;
    FillFrustumPlanes(mFrustumPlanes, full, farRange, nearVal);
}

void RenderCollector::FillFrustumPlanes(FrustumPlane* planes, const Matrix& full, double farRange, double nearVal) const {
    const float gCos45 = 0.70710677f; // sqrt(2) * 0.5

    const Matrix m = full.Transposed();
    auto make      = [](FrustumPlane& plane, Vector3 n, float d, int32 bit) {
        const float len = (float)n.Length();
        n /= len;
        d /= len;
        plane.mNormal = n;
        plane.mDist   = d;
        plane.mBit    = bit;
    };

    // Орто: полная матрица приводит рамку вида к |x|, |z| <= 1, глубина в мировых
    // единицах. Ближняя плоскость - предел досягаемости отбрасывающих: что её
    // пересекает, рисуется с зажатой глубиной (каскады теней)
    if (mView.IsOrtho()) {
        make(planes[0], -m.front, (float)(farRange - m.pos.y), kClipFar);
        make(planes[1], m.front, (float)(m.pos.y - nearVal), kClipNear);
        make(planes[2], m.right, m.pos.x + 1.0f, kClipLeft);
        make(planes[3], -m.right, 1.0f - m.pos.x, kClipRight);
        make(planes[4], m.up, m.pos.z + 1.0f, kClipBottom);
        make(planes[5], -m.up, 1.0f - m.pos.z, kClipTop);
        return;
    }

    // FAR: -front, d = farRange - pos.y
    make(planes[0], -m.front, (float)(farRange - m.pos.y), kClipFar);
    // NEAR: front, d = pos.y - nearVal
    make(planes[1], m.front, (float)(m.pos.y - nearVal), kClipNear);
    // Лево: cos45*(right + front), d = cos45*(pos.x + pos.y)
    make(planes[2], (m.right + m.front) * gCos45, gCos45 * (m.pos.x + m.pos.y), kClipLeft);
    // Право: cos45*(front - right), d = cos45*(pos.y - pos.x)
    make(planes[3], (m.front - m.right) * gCos45, gCos45 * (m.pos.y - m.pos.x), kClipRight);
    // Низ: cos45*(up + front), d = cos45*(pos.z + pos.y)
    make(planes[4], (m.up + m.front) * gCos45, gCos45 * (m.pos.z + m.pos.y), kClipBottom);
    // Верх: нормаль = направление (0, cos45, -cos45), повёрнутое матрицей m;
    // d = dot((0, cos45, -cos45), pos)
    const Vector3 axis {0.0f, gCos45, -gCos45};
    make(planes[5], m.TransformDir(axis), axis.Dot(m.pos), kClipTop);
}

// Плоскости вида в мире зависят от камеры, окна портала и границ глубины, но не от
// пространства объекта: сфера переводится в мир одной точкой
void RenderCollector::UpdateWorldPlanes() {
    // Базовая проекция - уровень 1 стека, выше лежат окна порталов
    const Matrix& proj = mProjMatrixStack[UsesUnclippedPlanes() ? 1 : mProjMatrixTop];
    const bool ortho   = mView.IsOrtho();
    if (mWorldPlanesValid && ortho == mWorldPlanesOrtho && memcmp(&proj, &mWorldPlanesProj, sizeof(Matrix)) == 0 && memcmp(&mView.mViewMatrix, &mWorldPlanesView, sizeof(Matrix)) == 0 &&
        memcmp(&mView.mFarPlane, &mWorldPlanesFar, sizeof(double)) == 0 && memcmp(&mView.mNearPlane, &mWorldPlanesNear, sizeof(double)) == 0) {
        return;
    }
    mWorldPlanesProj  = proj;
    mWorldPlanesView  = mView.mViewMatrix;
    mWorldPlanesFar   = mView.mFarPlane;
    mWorldPlanesNear  = mView.mNearPlane;
    mWorldPlanesOrtho = ortho;
    mWorldPlanesValid = true;
    FillFrustumPlanes(mWorldPlanes, mView.mViewMatrix * proj, mView.mFarPlane, mView.mNearPlane);
}

int RenderCollector::TestWorldSphere(const Vector3& center, float radius) {
    UpdateWorldPlanes();
    int mask = 0;
    // Знаковая дистанция до сферы против +-radius: сфера целиком за плоскостью -
    // невидима, пересекает - бит плоскости в маску
    for (const FrustumPlane& plane : mWorldPlanes) {
        const double sd = plane.mNormal.DotD(center) + plane.mDist;
        if (sd < -radius) {
            return 0;
        }
        if (sd < radius) {
            mask |= plane.mBit;
        }
    }
    return mask ? mask : kClipInside;
}

float RenderCollector::GetWorldScale() {
    if (mWorldScaleStamp != mTransformStamp) {
        mWorldScaleStamp = mTransformStamp;
        mWorldScale      = MaxScale(GetWorldMatrix());
    }
    return mWorldScale;
}

bool RenderCollector::IsSubtreeAccepted() const {
    // Без окон порталов пирамида шире: принятое с окном остаётся внутри
    return mAcceptance.mProjTop == mProjMatrixTop && (!mAcceptance.mUnclipped || UsesUnclippedPlanes());
}

// 0x5B4F50 - радиус 0 -> kClipFrustumMask
int RenderCollector::IsPointVisible(BoundSphere* sphere) {
    if (IsSubtreeAccepted()) {
        return kClipInside;
    }
    if (sphere->radius == 0.0f) {
        return kClipFrustumMask;
    }
    return TestWorldSphere(GetWorldMatrix().TransformPoint(sphere->center), sphere->radius * GetWorldScale());
}

int RenderCollector::IsSphereVisible(const BoundSphere& sphere, const Matrix& space, bool relative) {
    if (IsSubtreeAccepted()) {
        return kClipInside;
    }
    if (sphere.radius == 0.0f) {
        return kClipFrustumMask;
    }
    Vector3 center = space.TransformPoint(sphere.center);
    float radius   = sphere.radius * MaxScale(space);
    if (relative) {
        center = GetWorldMatrix().TransformPoint(center);
        radius *= GetWorldScale();
    }
    return TestWorldSphere(center, radius);
}

void RenderCollector::BeginPortalWindowsIgnored() {
    if (mPortalWindowsIgnored++ == 0) {
        UpdateUnclippedMatrix();
    }
}

void RenderCollector::UpdateUnclippedMatrix() {
    mUnclippedMatrixStack[mFullMatrixTop] = GetWorldMatrix() * mView.mViewMatrix * mProjMatrixStack[1];
}

// Плоскости зависят только от матрицы вида (полной или без окон порталов) и границ: подряд
// идущие сферы одного объекта проверяются без пересчёта. Сравнение побитовое
void RenderCollector::UpdateFrustumPlanes() {
    const Matrix& full = UsesUnclippedPlanes() ? mUnclippedMatrixStack[mFullMatrixTop] : mFullMatrixStack[mFullMatrixTop];
    if (!mFrustumValid || memcmp(&full, &mFrustumMatrix, sizeof(Matrix)) != 0 || memcmp(&mView.mFarPlane, &mFrustumFar, sizeof(double)) != 0 ||
        memcmp(&mView.mNearPlane, &mFrustumNear, sizeof(double)) != 0) {
        BuildFrustumPlanes(full, mView.mFarPlane, mView.mNearPlane);
    }
}

void RenderCollector::GetFrustumPlanes(Plane (&planes)[kFrustumPlaneCount]) {
    UpdateFrustumPlanes();
    for (uint32 i = 0; i < kFrustumPlaneCount; ++i) {
        planes[i].normal = mFrustumPlanes[i].mNormal;
        planes[i].dist   = mFrustumPlanes[i].mDist;
    }
}

const Vector3& RenderCollector::GetInverseOrigin(const Matrix& m) {
    if (!mInverseOriginValid || memcmp(&m, &mInverseOriginMatrix, sizeof(Matrix)) != 0) {
        mInverseOriginMatrix = m;
        mInverseOrigin       = m.GetInverse().pos;
        mInverseOriginValid  = true;
    }
    return mInverseOrigin;
}

// 0x5B56A0 - проецирует 4 угла портала полной матрицей уровня, клипает квад 4 плоскостями
// frustum, считает NDC-bbox. Вершина ближе near (y < 0.1) -> вырожденный путь (та же
// проекция и полный вьюпорт). Иначе bbox клампится к [-1,1], отсекается вне экрана,
// строится суб-проекция (сдвиг центра + масштаб 2/размер) и суб-вьюпорт (fixed-point)
int RenderCollector::PushPortalWindow(Vector3* corners, int mirrorFlag) {
    if (mProjMatrixTop >= kMatrixStackLimit || mFullMatrixTop >= kMatrixStackLimit || mWorldMatrixTop >= kMatrixStackLimit) {
        return 0;
    }
    Matrix mirrorBase; // базовый ориентир зеркала (identity, если не mirror)

    // Проекция 4 углов + инициализация клип-workspace
    const Matrix& fm = mFullMatrixStack[mFullMatrixTop];
    for (int i = 0; i < 4; ++i) {
        mClipper.mVertices[i]   = fm.TransformPoint(corners[i]);
        mClipper.mIndices[0][i] = i;
    }

    // Зеркало: ориентир плоскости портала (RotationX(-pitch) применяется последним)
    if (mirrorFlag) {
        const Vector3 e1 = corners[2] - corners[1];
        const Vector3 e0 = corners[0] - corners[1];
        Vector3 n        = e0.Cross(e1);
        float yaw;
        float pitch;
        ExtractYawPitch(n, &yaw, &pitch);
        Matrix pos; // SetMatrixPos: identity + трансляция
        pos.pos    = -corners[0];
        mirrorBase = pos * Matrix::RotationZ(-yaw) * Matrix::RotationX(-pitch);
    }

    // Клип квада 4 фрустум-плоскостями (финальные индексы -> mIndices[0])
    mClipper.mVertexCount = 4;
    int cnt               = 4;
    cnt                   = mClipper.ClipPolyByFrustumPlane(cnt, mClipper.mIndices[1], mClipper.mIndices[0], kClipTop);
    cnt                   = mClipper.ClipPolyByFrustumPlane(cnt, mClipper.mIndices[0], mClipper.mIndices[1], kClipRight);
    cnt                   = mClipper.ClipPolyByFrustumPlane(cnt, mClipper.mIndices[1], mClipper.mIndices[0], kClipBottom);
    cnt                   = mClipper.ClipPolyByFrustumPlane(cnt, mClipper.mIndices[0], mClipper.mIndices[1], kClipLeft);
    if (!cnt) {
        return 0;
    }
    mClipper.mVertexCount = cnt;

    // NDC-bbox; вырождение при вершине ближе near (y < 0.1)
    float minX = 1.0f;
    float maxX = -1.0f;
    float minY = 1.0f;
    float maxY = -1.0f;
    int32* idx = mClipper.mIndices[0];
    for (int i = 0; i < cnt; ++i) {
        const Vector3& v = mClipper.mVertices[idx[i]];
        if (v.y < 0.1f) {
            // Вырожденный путь: копия текущей проекции + полный вьюпорт
            mProjMatrixStack[mProjMatrixTop + 1] = mProjMatrixStack[mProjMatrixTop];
            ++mProjMatrixTop;
            PushWorld(Matrix(), true);
            PushViewport();
            return 1;
        }
        float px = v.x / v.y;
        float py = v.z / v.y;
        if (minX > px) {
            minX = px;
        }
        if (maxX < px) {
            maxX = px;
        }
        if (minY > py) {
            minY = py;
        }
        if (maxY < py) {
            maxY = py;
        }
    }

    // Отсев вне экрана + кламп bbox к [-1, 1]
    if (minX > 1.0f) {
        return 0;
    }
    if (minY > 1.0f) {
        return 0;
    }
    if (maxX < -1.0f) {
        return 0;
    }
    if (maxY < -1.0f) {
        return 0;
    }
    if (minX < -1.0f) {
        minX = -1.0f;
    }
    if (maxX > 1.0f) {
        maxX = 1.0f;
    }
    if (minY < -1.0f) {
        minY = -1.0f;
    }
    if (maxY > 1.0f) {
        maxY = 1.0f;
    }
    if (!(minX < maxX)) {
        return 0;
    }
    if (minY >= maxY) {
        return 0;
    }

    // Суб-проекция: сдвиг центра bbox в 0 + масштаб 2/размер
    float centerY = (maxY + minY) * 0.5f;
    Matrix shift(1.0f, 0.0f, 0.0f, -((maxX + minX) * 0.5f), 1.0f, -centerY, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f);
    float scaleX = (float)(2.0 / (maxX - minX));
    float scaleY = (float)(2.0 / (maxY - minY));
    shift.MultiplyInPlace(Matrix::Scale(scaleX, 1.0f, scaleY));

    Matrix subProj                       = mProjMatrixStack[mProjMatrixTop] * shift;
    mProjMatrixStack[mProjMatrixTop + 1] = subProj;
    ++mProjMatrixTop;

    // Мировая матрица: зеркало отражает её относительно портала
    if (mirrorFlag) {
        Matrix reflect(-1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f);
        // Именно GetInverse, а не Inverse: у него строка pos считается по уже округлённым элементам
        // поворота.
        Matrix invMirror = mirrorBase.GetInverse();
        mirrorBase       = mirrorBase * reflect * invMirror;
        PushWorld(GetWorldMatrix() * mirrorBase, false);
    } else {
        PushWorld(GetWorldMatrix(), false);
    }

    // Суб-вьюпорт (fixed-point): смещение к NDC-bbox + сужение размеров
    int32 halfW    = mViewportHalfW;
    int32 offX     = (int32)(int64)((minX + 1.0) * (double)halfW);
    int32 halfH    = mViewportHalfH;
    int32 offY     = (int32)(int64)((1.0 - maxY) * (float)halfH);
    int32 newHalfW = 0x8000 - (int32)(int64)((double)halfW * (maxX - minX) * -0.5);
    int32 newHalfH = 0x8000 - (int32)(int64)((float)halfH * (maxY - minY) * -0.5);
    if (offX + 2 * newHalfW > 2 * halfW) {
        newHalfW = halfW - (offX >> 1);
    }
    if (offY + 2 * newHalfH > 2 * halfH) {
        newHalfH = halfH - (offY >> 1);
    }
    mViewportHalfH = newHalfH;
    mViewportX     = offX + mViewportX;
    mViewportHalfW = newHalfW;
    mViewportY     = offY + mViewportY;
    PushViewport();
    return 1;
}

// 0x5B60B0 - pop мировой матрицы, проекции и вьюпорта; вьюпорт восстанавливается из стека
bool RenderCollector::PopPortalWindow() {
    const bool popped = PopWorld();
    --mProjMatrixTop;
    --mViewportStackDepth;
    const int32 d  = mViewportStackDepth;
    mViewportX     = mViewportStackX[d - 1];
    mViewportY     = mViewportStackY[d - 1];
    mViewportHalfW = mViewportStackHalfW[d - 1];
    mViewportHalfH = mViewportStackHalfH[d - 1];
    return popped;
}

uint32 RenderCollector::GetRegionFlags() const {
    uint32 flags = gRenderStateFlags;
    if (mView.mFogOverride == FogOverride::On) {
        flags |= kRenderFog;
    } else if (mView.mFogOverride == FogOverride::Off) {
        flags &= ~kRenderFog;
    }
    return (flags & ~mRegionOff) | mRegionOn;
}

void RenderCollector::BeginList() {
    mList.Clear();
    mOpaqueBlocks.assign(1, OpaqueQueue::kNoBlock);
    mCollecting = true;
}

RenderList::Entry& RenderCollector::AddEntry(RenderList::Kind kind, uint32 context) {
    RenderList::Entry& entry = mList.mEntries.emplace_back();
    entry.mKind              = kind;
    entry.mContext           = context;
    entry.mFadeAlpha         = mFadeAlpha;
    return entry;
}

void RenderCollector::AddRoot(BlockBase* block, bool inside, bool prepared) {
    if (!(GetRegionFlags() & kRenderZBuffer)) {
        EndOpaqueBlocks();
    }
    if (prepared) {
        mList.mPrepared.push_back(static_cast<uint32>(mList.mEntries.size()));
    }
    RenderList::Entry& entry = AddEntry(RenderList::Kind::Root, CurrentContext());
    entry.mBlock             = block;
    entry.mInside            = inside;
}

void RenderCollector::BeginModel(BlockBase* model, const Material* materials) {
    mModel          = model;
    mModelMaterials = materials;
    mModelPieces    = static_cast<uint32>(mList.mPieces.size());
}

void RenderCollector::AddPiece(const ModelPiece& piece) {
    const Material& material = *piece.mPainted;
    const bool shadow        = mView.mPass == RenderPass::Shadow;
    // Без записи глубины тени нет
    if (shadow && (!(GetRegionFlags() & kRenderZBuffer) || mFadeAlpha != 0xFF || (material.mFlags & (MATERIAL_NOZ | MATERIAL_NOZWRITE | MATERIAL_IS_TRANSPARENT)))) {
        return;
    }
    if (!(GetRegionFlags() & kRenderZBuffer) || (material.mFlags & MATERIAL_NOZ)) {
        EndOpaqueBlocks();
        mList.mPieces.push_back(piece);
        return;
    }
    if (mFadeAlpha != 0xFF || (material.mFlags & (MATERIAL_NOZWRITE | MATERIAL_IS_TRANSPARENT)) || BlendsByTextures(mModelMaterials, &material) || !piece.mRange->mArena->IsBuilt()) {
        mList.mPieces.push_back(piece);
        return;
    }
    uint32& block        = mOpaqueBlocks.back();
    const uint32 context = CurrentContext();
    if (block == OpaqueQueue::kNoBlock) {
        // Среди накопленных могут быть куски без проверки глубины: блок рисуется после них
        FlushModel();
        block                                                   = mList.mOpaque.AddBlock();
        AddEntry(RenderList::Kind::Opaque, context).mPieceBegin = block;
    }
    if (shadow && !HasColorKeyTexture(mModelMaterials, &material)) {
        mList.mOpaque.Add({piece.WithoutMaterial(), context, block, nullptr});
        return;
    }
    mList.mOpaque.Add({piece, context, block, mModel->mModule});
}

void RenderCollector::FlushModel() {
    const uint32 end = static_cast<uint32>(mList.mPieces.size());
    if (end == mModelPieces) {
        return;
    }
    RenderList::Entry& entry = AddEntry(RenderList::Kind::Model, CurrentContext());
    entry.mBlock             = mModel;
    entry.mPieceBegin        = mModelPieces;
    entry.mPieceCount        = end - mModelPieces;
    mModelPieces             = end;
}

void RenderCollector::EndModel() {
    FlushModel();
    mModel = nullptr;
}

void RenderCollector::AddLightPush(LightData* light, const BoundSphere* subtree, const BlockLamp* source) {
    RenderList::Entry& entry = AddEntry(RenderList::Kind::LightPush, CurrentContext());
    entry.mLight             = light;
    entry.mSubtree           = subtree;
    entry.mSource            = source;
    mOpaqueBlocks.push_back(OpaqueQueue::kNoBlock);
}

void RenderCollector::AddLightPop() {
    AddEntry(RenderList::Kind::LightPop, CurrentContext());
    mOpaqueBlocks.pop_back();
}

void RenderCollector::EndOpaqueBlocks() {
    std::fill(mOpaqueBlocks.begin(), mOpaqueBlocks.end(), OpaqueQueue::kNoBlock);
}

void RenderCollector::MatchContexts() {
    struct State {
        Matrix mWorld;
        Matrix mProj;
        uint32 mRegionOn;
        uint32 mRegionOff;
    };
    static_assert(sizeof(State) == 2 * sizeof(Matrix) + 2 * sizeof(uint32));
    constexpr uint32 kUnknown = ~0u;
    std::vector<std::pair<State, uint32>> states;
    mSameContext.assign(mList.mContexts.size(), kUnknown);
    for (const OpaqueQueue::Item& item : mList.mOpaque.GetItems()) {
        if (mSameContext[item.mContext] != kUnknown) {
            continue;
        }
        mSameContext[item.mContext]        = item.mContext;
        const RenderList::Context& context = mList.mContexts[item.mContext];
        const RenderList::Key& key         = context.mKey;
        const auto level                   = [&](int32 top) -> const RenderList::Level& { return mList.mLevels[context.mLevelBegin + static_cast<uint32>(top - kBaseLevel - 1)]; };
        State state;
        state.mWorld     = key.mWorldTop > kBaseLevel ? level(key.mWorldTop).mWorld : Matrix();
        state.mProj      = key.mProjTop > kBaseLevel ? level(key.mProjTop).mProj : mView.mProjection;
        state.mRegionOn  = key.mRegionOn;
        state.mRegionOff = key.mRegionOff;
        states.emplace_back(state, item.mContext);
    }
    std::sort(states.begin(), states.end(), [](const auto& a, const auto& b) {
        const int order = memcmp(&a.first, &b.first, sizeof(State));
        return order < 0 || (order == 0 && a.second < b.second);
    });
    for (size_t i = 1; i < states.size(); ++i) {
        if (memcmp(&states[i - 1].first, &states[i].first, sizeof(State)) == 0) {
            mSameContext[states[i].second] = mSameContext[states[i - 1].second];
        }
    }
}

void RenderCollector::FinishList() {
    MatchContexts();
    mList.mOpaque.Build(mSameContext);
}

uint32 RenderCollector::CurrentContext() {
    if (!mList.mContexts.empty()) {
        const RenderList::Key key = ContextKey();
        if (memcmp(&key, &mList.mContexts.back().mKey, sizeof(key)) == 0) {
            return static_cast<uint32>(mList.mContexts.size() - 1);
        }
    }
    return CaptureContext();
}

uint32 RenderCollector::CaptureContext() {
    RenderList::Context context;
    context.mKey = ContextKey();
    SaveLevels(mList, context);
    mList.mContexts.push_back(context);
    return static_cast<uint32>(mList.mContexts.size() - 1);
}

void RenderCollector::SaveState(RenderList& state) {
    state.Clear();
    RenderList::Context& context = state.mContexts.emplace_back();
    context.mKey                 = ContextKey();
    SaveLevels(state, context);
}

const RenderList::Key& RenderCollector::RestoreContext(const RenderList& list, uint32 index) {
    const RenderList::Context& context = list.mContexts[index];
    const RenderList::Key& key         = context.mKey;
    RestoreLevels(list, context);
    mRegionOn             = key.mRegionOn;
    mRegionOff            = key.mRegionOff;
    mInstanceState        = key.mInstanceState;
    mPortalWindowsIgnored = key.mPortalWindowsIgnored;
    if (mPortalWindowsIgnored > 0) {
        UpdateUnclippedMatrix();
    }
    if (key.mAccepted) {
        AcceptSubtree();
    } else {
        mAcceptance = {};
    }
    return key;
}

RenderList::Key RenderCollector::ContextKey() const {
    RenderList::Key key;
    memset(&key, 0, sizeof(key));
    key.mFullTop              = mFullMatrixTop;
    key.mProjTop              = mProjMatrixTop;
    key.mWorldTop             = mWorldMatrixTop;
    key.mViewportDepth        = mViewportStackDepth;
    key.mWorldOverflowDepth   = mWorldOverflowDepth;
    key.mViewportX            = mViewportX;
    key.mViewportY            = mViewportY;
    key.mViewportHalfW        = mViewportHalfW;
    key.mViewportHalfH        = mViewportHalfH;
    key.mMirrorRoomDepth      = mMirrorRoomDepth;
    key.mTransformStamp       = static_cast<uint32>(mTransformStamp);
    key.mRegionOn             = mRegionOn;
    key.mRegionOff            = mRegionOff;
    key.mPortalWindowsIgnored = mPortalWindowsIgnored;
    key.mInstanceState        = mInstanceState;
    key.mAccepted             = IsSubtreeAccepted() ? 1 : 0;
    return key;
}

void RenderCollector::SaveLevels(RenderList& list, RenderList::Context& context) const {
    const int32 top     = std::max({mFullMatrixTop, mProjMatrixTop, mWorldMatrixTop, mViewportStackDepth});
    context.mLevelBegin = static_cast<uint32>(list.mLevels.size());
    context.mLevelCount = static_cast<uint32>(std::max(top - kBaseLevel, 0));
    for (int32 i = kBaseLevel + 1; i <= top; ++i) {
        RenderList::Level& level = list.mLevels.emplace_back();
        level.mFull              = mFullMatrixStack[i];
        level.mFullInv           = mFullMatrixInvStack[i];
        level.mProj              = mProjMatrixStack[i];
        level.mWorld             = mWorldMatrixStack[i];
        level.mViewportX         = mViewportStackX[i - 1];
        level.mViewportY         = mViewportStackY[i - 1];
        level.mViewportHalfW     = mViewportStackHalfW[i - 1];
        level.mViewportHalfH     = mViewportStackHalfH[i - 1];
    }
}

void RenderCollector::RestoreLevels(const RenderList& list, const RenderList::Context& context) {
    const RenderList::Key& key = context.mKey;
    for (uint32 i = 0; i < context.mLevelCount; ++i) {
        const RenderList::Level& level = list.mLevels[context.mLevelBegin + i];
        const int32 slot               = kBaseLevel + 1 + static_cast<int32>(i);
        mFullMatrixStack[slot]         = level.mFull;
        mFullMatrixInvStack[slot]      = level.mFullInv;
        mProjMatrixStack[slot]         = level.mProj;
        mWorldMatrixStack[slot]        = level.mWorld;
        mViewportStackX[slot - 1]      = level.mViewportX;
        mViewportStackY[slot - 1]      = level.mViewportY;
        mViewportStackHalfW[slot - 1]  = level.mViewportHalfW;
        mViewportStackHalfH[slot - 1]  = level.mViewportHalfH;
    }
    mFullMatrixTop      = key.mFullTop;
    mProjMatrixTop      = key.mProjTop;
    mWorldMatrixTop     = key.mWorldTop;
    mViewportStackDepth = key.mViewportDepth;
    mWorldOverflowDepth = key.mWorldOverflowDepth;
    mViewportX          = key.mViewportX;
    mViewportY          = key.mViewportY;
    mViewportHalfW      = key.mViewportHalfW;
    mViewportHalfH      = key.mViewportHalfH;
    mMirrorRoomDepth    = key.mMirrorRoomDepth;
    ++mTransformStamp;
}
