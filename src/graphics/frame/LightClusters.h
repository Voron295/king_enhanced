#pragma once
#include "graphics/rhi/Device.h"

#include <vector>

struct RenderMatrix;

// Счёт раскладки последнего кадра
struct LightClusterStats {
    // Кластеры с источниками, номера источников во всех списках, наибольший список
    uint32 mCells {};
    uint32 mIndices {};
    uint32 mPeak {};
    // Кластеры, потерявшие источники сверх предела rhi::kClusterMaxLights, и
    // отброшенные попадания (сверх предела кластера или общего списка)
    uint32 mOverflowCells {};
    uint32 mDropped {};
};

// Кластеры главного вида для прохода света: тайлы вьюпорта на срезы глубины по
// экспоненте (rhi::kCluster*). Списки источников строятся на процессоре каждый
// кадр: источник - сфера или конус в пространстве вида, проверка по рамке
// кластера; ближние к камере источники заполняют списки первыми, при
// переполнении теряются дальние. Направленные в кластеры не идут
class LightClusters {
public:
    bool Init(rhi::Device* device);
    void Shutdown();

    // lights - источники в пространстве вида, projection - проекция вида
    void Build(const rhi::DeferredLightConstants* lights, uint32 count, const RenderMatrix& projection);
    void Upload();

    // Срезов на единицу log(z / near) и near первого среза
    float GetSliceScale() const { return mSliceScale; }
    float GetNear() const { return mNear; }
    rhi::Texture GetHeaders() const { return mHeaderTexture; }
    rhi::Texture GetIndices() const { return mIndexTexture; }
    const LightClusterStats& GetStats() const { return mStats; }

    // Границы источника: сфера (center, radius) для отбора тайлов и срезов, у
    // конуса - ещё вершина, ось и половина угла
    struct Bounds {
        float mCenter[3] {};
        float mRadius {};
        bool mCone {};
        float mApex[3] {};
        float mAxis[3] {};
        float mRange {};
        float mCos {};
        float mSin {};
    };

    // Границы источника в той системе, в которой заданы его позиция и ось
    static Bounds BoundsOf(const rhi::DeferredLightConstants& light);
    // Задевает ли конус источника сферу; источник без конуса - только по дальности
    static bool TouchesSphere(const Bounds& bounds, const float* center, float radius);

private:
    struct Box {
        float mMin[3] {};
        float mMax[3] {};
    };

    void BuildBoxes(const RenderMatrix& projection);
    uint32 SliceOf(float z) const;
    bool Touches(const Bounds& bounds, const Box& box) const;
    // Тайлы, которые может задеть сфера; false - вне экрана
    bool TileRange(const Bounds& bounds, int32* tiles) const;

    rhi::Device* mDevice {};
    rhi::Texture mHeaderTexture;
    rhi::Texture mIndexTexture;

    float mNear {1.0f};
    float mSliceScale {1.0f};
    // _11, _22, _31, _32 проекции и ближняя плоскость
    float mProjection[4] {};
    float mProjectionNear {};
    std::vector<Box> mBoxes;
    std::vector<uint32> mHeaders;
    std::vector<uint16> mIndices;
    // Попадания "кластер << 16 | источник" в порядке отбора
    std::vector<uint32> mHits;
    std::vector<uint32> mCounts;
    std::vector<std::pair<float, uint32>> mOrder;
    LightClusterStats mStats;
};
