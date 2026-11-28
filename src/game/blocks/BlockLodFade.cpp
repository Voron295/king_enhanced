#include "BlockLodFade.h"

#include "graphics/Renderer.h"
#include "io/GameFile.h"

#include <cmath>

BlockLodFade::BlockLodFade(const char* name)
    : BlockContainer(name, BlockType::LodFade, 0) {
    mProjMode     = kMetricViewDepth;
    mFadeFlags    = 0;
    mLodOrigin    = {};
    mLodDistances = nullptr;
}

// 0x5F07A0
BlockLodFade::~BlockLodFade() {
    delete[] mLodDistances;
}

// 0x5F9E00
// Формат: bounding-сфера, число LOD-уровней, флаги (kFile*), опорная точка (Vector4), пороги дальности, бюджет детей.
// realCount для LoadChildren = число LOD-уровней!
int BlockLodFade::ReadFromFile(FILE* f, void* data1, void* data2) {
    ReadVector4FromFile(mPos, f);

    int32 count = ReadIntFromFile(f);
    int32 flag  = ReadIntFromFile(f);

    int32 mode = flag & kFileMetricMask;
    if (mode == kMetricViewDepth) {
        mProjMode = kMetricViewDepth;
    } else if (mode == kMetricScreen) {
        mProjMode = kMetricScreen;
    } else if (mode == kMetricPlane) {
        mProjMode = kMetricPlane;
    }
    // mode == 3 поле не меняет

    if (flag & kFileCrossfade) {
        mFadeFlags |= kFadeCrossfade;
    }

    ReadVector4FromFile(mLodOrigin, f);

    mLodDistances = new float[count];
    for (int32 i = 0; i < count; ++i) {
        mLodDistances[i] = ReadFloatFromFile(f);
    }

    int32 childCount = ReadIntFromFile(f);
    return LoadChildren(f, childCount, count, data1, data2);
}

// 0x5F9EB0 - выбор LOD-уровня (уровень = список детей).
// Метрика от mLodOrigin по mProjMode: kMetricViewDepth - view-глубина точки (y после
// world*view), kMetricScreen - проективная w-глубина (y-столбец полной матрицы) с
// пересчетом в экранный размер, kMetricPlane - mLodOrigin как плоскость в camera-space
// (d / |n|). Масштаб - от детализации (100 - mDetailPercent) и w-компоненты.
// При kFadeCrossfade соседние уровни подмешиваются через mFadeAlpha
int BlockLodFade::Render(int renderFlags, Renderer* renderer) {
    if (!BlockBase::Render(renderFlags, renderer)) {
        return 0;
    }

    int count = BlockContainer::GetSubBlocksCount();
    float metric;
    // Вид с глазом LOD (тени): уровень тот же, что в главном виде - глубина вида
    // главной камеры, у блоков за её спиной - расстояние от глаза
    const bool lodEye = renderer->HasLodEye();
    if (lodEye && mProjMode != kMetricPlane) {
        metric = renderer->GetLodDepth(mLodOrigin.xyz());
    } else if (lodEye) {
        Plane plane;
        plane.normal = mLodOrigin.xyz();
        plane.dist   = mLodOrigin.w;
        renderer->mWorldMatrixStack[renderer->mWorldMatrixTop].TransformPlane(plane);
        const Vector3 eye = renderer->GetLodWorldPos();
        metric            = (float)((plane.normal.Dot(eye) + plane.dist) / plane.normal.Length());
    } else if (mProjMode == kMetricScreen) {
        // w-глубина: скалярное произведение с y-столбцом полной матрицы
        const Matrix& full = renderer->mFullMatrixStack[renderer->mFullMatrixTop];
        metric             = full.up.y * mLodOrigin.xyz().z + mLodOrigin.xyz().y * full.front.y + full.right.y * mLodOrigin.xyz().x + full.pos.y;
    } else if (mProjMode) {
        // kMetricPlane: mLodOrigin трактуется как плоскость, переводится
        // в camera-space, метрика = d / |нормали|
        Plane plane;
        plane.normal     = mLodOrigin.xyz();
        plane.dist       = mLodOrigin.w;
        Matrix worldView = renderer->mWorldMatrixStack[renderer->mWorldMatrixTop] * renderer->mViewMatrix;
        worldView.TransformPlane(plane);
        double len = sqrt((double)plane.normal.x * plane.normal.x + (double)plane.normal.y * plane.normal.y + (double)plane.normal.z * plane.normal.z);
        metric     = (float)(plane.dist / len);
    } else {
        // kMetricViewDepth: view-глубина точки (y-компонента origin * world * view)
        Vector3 p          = renderer->mWorldMatrixStack[renderer->mWorldMatrixTop].TransformPoint(mLodOrigin.xyz());
        const Matrix& view = renderer->mViewMatrix;
        metric             = p.z * view.up.y + p.y * view.front.y + p.x * view.right.y + view.pos.y;
    }

    int level;
    if (mProjMode == kMetricScreen) {
        const Matrix& proj = renderer->mProjMatrixStack[renderer->mProjMatrixTop];
        float projScale    = proj.right.x;
        if (proj.front.y > projScale) {
            projScale = proj.front.y;
        }
        if (lodEye && renderer->GetLodProjScale() > 0.0f) {
            projScale = renderer->GetLodProjScale();
        }
        double scaledRadius = projScale * ((double)(100 - renderer->mDetailPercent) * mLodOrigin.w) * 0.01;
        if (metric + scaledRadius <= 1.0) {
            return 0;
        }
        if (metric < 0.01) {
            level = count - 1;
        } else {
            // Экранный размер в пикселях: полуширина вьюпорта * (2r / w)
            int halfWidth = ((renderer->mViewportHalfW >> 19) + 1) / 2;
            metric        = (float)((double)halfWidth * ((scaledRadius + scaledRadius) / metric));
            level         = count - 1;
            if (level < 0) {
                return 0;
            }
            while (mLodDistances[level] >= metric) {
                if (--level < 0) {
                    return 0;
                }
            }
        }
    } else {
        metric = (float)((double)(100 - renderer->mDetailPercent) * metric * 0.01);
        level  = 0;
        while (level < count && mLodDistances[level] <= metric) {
            ++level;
        }
    }
    if (level < 0 || level >= count) {
        return 0;
    }

    // Только глубина: соседние уровни кроссфейда прозрачны и в карту не пишутся
    if (!(mFadeFlags & kFadeCrossfade) || (renderFlags & kDrawDepthOnly)) {
        RenderChildList(level, renderFlags, renderer);
        return 1;
    }

    // Кроссфейд: t - позиция метрики между порогами уровней level-1 и level.
    // При level == 0 читается mLodDistances[-1]: t потом клампится, а ветка level-1 отсекается проверкой level > 0
    uint8 savedAlpha = renderer->mFadeAlpha;
    double t         = (metric - mLodDistances[level - 1]) / (mLodDistances[level] - mLodDistances[level - 1]);
    if (t < 0.0) {
        t = 0.0;
    } else if (t > 1.0) {
        t = 1.0;
    }

    if (level > 0 && t < 0.5) {
        renderer->mFadeAlpha = (uint8)(int64)((1.0 - (t + t)) * 255.0);
        RenderChildList(level - 1, renderFlags, renderer);
    }
    renderer->mFadeAlpha = 0xFF;
    RenderChildList(level, renderFlags, renderer);
    if (level < count - 1 && t > 0.5) {
        renderer->mFadeAlpha = (uint8)(int64)((t - 0.5) * 510.0);
        RenderChildList(level + 1, renderFlags, renderer);
    }
    renderer->mFadeAlpha = savedAlpha;
    return 1;
}

// 0x5F3D10
int BlockLodFade::ProcessColPoint(int colFlags, ColPoint& point) {
    if (IsFlagSet(BlockFlag::Hidden)) {
        return 0;
    }
    return ProcessColPointChildList(0, colFlags, point);
}

// 0x5FA2A0 - базовый вызов и обход последнего списка (самый дальний LOD)
int BlockLodFade::PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) {
    if (!BlockBase::PreRender(renderFlags, nodeMatrix, viewMatrix, renderer)) {
        return 0;
    }
    PreRenderChildList(BlockContainer::GetSubBlocksCount() - 1, renderFlags, nodeMatrix, viewMatrix, renderer);
    return 1;
}
