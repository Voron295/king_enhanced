#pragma once
#include "BlockContainer.h"

// LOD-контейнер по дальности с альфа-кроссфейдом (файловый тип 29,
// внутренний 13). Богаче BlockLod: число списков детей = число LOD-уровней
// (0 списков в ctor - массив создает LoadChildren), выбор уровня - по порогам
// mLodDistances от метрики, зависящей от mProjMode; при kFadeCrossfade соседние
// уровни рисуются с альфа-градиентом.
class BlockLodFade : public BlockContainer {
public:
    // Режим метрики дальности
    enum : int32 {
        kMetricViewDepth = 0, // view-глубина точки mLodOrigin
        kMetricScreen    = 1, // экранный размер по w-глубине
        kMetricPlane     = 2, // mLodOrigin - плоскость в camera-space
    };
    int32 mProjMode;
    // Биты mFadeFlags
    enum : int32 {
        kFadeCrossfade = 0x1, // кроссфейд соседних уровней
    };
    int32 mFadeFlags;
    // Поле флагов в файле
    enum : int32 {
        kFileMetricMask = 0x3,
        kFileCrossfade  = 0x8,
    };
    // Опорная точка LOD (центр + w)
    Vector4 mLodOrigin;
    // Пороги дальности, по одному на LOD-уровень (число = mChildrenCount)
    float* mLodDistances;

    BlockLodFade(const char* name);
    ~BlockLodFade() override;                                                                            // 0x5F07A0 - своя часть: mLodDistances

    int ReadFromFile(FILE* f, void* data1, void* data2) override;                                        // 0x5F9E00
    int Render(int renderFlags, Renderer* renderer) override;                                            // 0x5F9EB0
    void Collect(int renderFlags, RenderCollector& collector) override;
    int ProcessColPoint(int flags, ColPoint& point) override;                                            // 0x5F3D10
    int PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) override; // 0x5FA2A0

private:
    // Уровень LOD в текущем состоянии обхода и метрика, по которой он выбран; -1 - ничего
    int SelectLevel(const RenderCollector& collector, float& metric);
    // Списки уровня level и при кроссфейде соседних с прозрачностью fade (рендерер или сборщик)
    template <class Fade, class Visit>
    void VisitLevels(int renderFlags, int level, float metric, Fade& fade, Visit visit);
};
