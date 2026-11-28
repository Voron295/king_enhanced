#pragma once
#include "graphics/frame/EnvProbe.h"
#include "math/Vector3.h"

#include <array>
#include <unordered_map>
#include <vector>

class BlockLamp;
class Material;
class Texture;

// Огни для граней куба окружения (огни в кубе). Источники: свечения фонарей и
// светофоров ($$DynamicGlow) из обхода грани, лампы главного вида кадра и обхода
// грани, огни машин. Состояние игры только читается: пул свечений, двойники,
// логика и случайные числа не трогаются
class EnvProbeLights {
public:
    // Стадия 20 до обхода главного вида: лампы прошлого кадра забываются
    void BeginFrame();
    bool IsCollecting() const { return mCollecting; }
    // Лампа главного вида (face = false) или обхода грани в мировых позиции и
    // направлении; скрытые лампы (без своей геометрии), лампы неба и трюковые
    // лампы фар не берутся
    void AddLamp(const BlockLamp* lamp, const Vector3& position, const Vector3& direction, bool face);
    // Свечение $$DynamicGlow обхода грани; цвет - средний цвет текстуры материала
    void AddGlow(const Vector3& position, const Material* material);
    // Огни машин кадра (своей - при includeViewer); до граней кадра
    void CollectVehicles(bool includeViewer);
    // Перед обходом грани: свечения и лампы прошлой грани забываются
    void BeginFace();
    // Огни грани для точки съёмки origin: яркость с направленностью на точку и на
    // её отражение в земле ground, с туманом грани (fogStart..fogEnd) и множителем
    // настроек; лампы рядом со свечением не берутся - это тот же фонарь
    EnvFaceLights Gather(const Vector3& origin, float ground, float farPlane, float fogStart, float fogEnd);
    void Shutdown();

    // Отладка: огни последней грани
    const std::vector<EnvProbeLight>& GetLastLights() const { return mOut; }
    uint32 GetLampCount() const { return static_cast<uint32>(mLamps.size() + mFaceLamps.size()); }
    uint32 GetGlowCount() const { return static_cast<uint32>(mGlows.size()); }
    uint32 GetVehicleLightCount() const { return static_cast<uint32>(mVehicles.size()); }

private:
    // Запас закрытия середины лампы и фары: они сидят внутри светильника и кузова
    static constexpr float kLampOcclusionBias  = 1.0f;
    static constexpr float kLampOcclusionShare = 0.05f;

    // Огонь до точки съёмки: позиция, ось направленного огня (ноль - светит во все
    // стороны), окно направленности (косинусы) и доля яркости вне него, оттенок с
    // долей яркости (линейный, до 1), запас закрытия середины; mLamp - для отсева
    // повторов лампы
    struct Source {
        Vector3 mPosition {};
        Vector3 mAxis {};
        float mCosInner {};
        float mCosOuter {};
        float mBack {1.0f};
        float mColor[3] {};
        float mOcclusionBias {kLampOcclusionBias};
        float mOcclusionShare {kLampOcclusionShare};
        const BlockLamp* mLamp {};
    };

    bool IsListed(const std::vector<Source>& list, const BlockLamp* lamp, const Vector3& position) const;
    std::array<float, 3> GlowColor(const Texture* texture);
    void Emit(const Source& source, const Vector3& origin, const Vector3& mirror, float farPlane, float fogStart, float fogEnd);

    bool mCollecting {};
    std::vector<Source> mLamps;
    std::vector<Source> mFaceLamps;
    std::vector<Source> mGlows;
    std::vector<Source> mVehicles;
    std::vector<EnvProbeLight> mOut;
    std::unordered_map<const Texture*, std::array<float, 3>> mGlowColors;
    std::vector<uint32> mPixels;
};

extern EnvProbeLights gEnvProbeLights;
