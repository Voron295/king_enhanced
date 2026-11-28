#pragma once
#include "core/common.h"
#include "math/Vector3.h"

#include <vector>

class Vehicle;
struct BeamShape;
struct VehicleLight;

// Какие лучи фар показывать
enum class BeamPreviewMode : uint8 {
    Current,
    Low,
    High,
};

// Лучи фар в мире для раздела "Фары": каркас луча каждой фары, контуры
// освещённости на земле и подписи, у стоп-сигналов и заднего хода - сферы
// дальности. Рисуется в кадре отладочного слоя, только пока раздел открыт
class HeadlightPreview {
public:
    static constexpr uint32 kSlotCount = 2;

    // slot - своя сетка проб земли на каждую показываемую машину
    void Draw(Vehicle* vehicle, uint32 slot, BeamPreviewMode mode, bool spot);

private:
    // Проба земли в горизонтальной системе пятна: от точки между фарами вперёд,
    // вправо и вверх. Вместе с машиной сетка едет без перепроб: проб за кадр
    // немного, сетка обновляется по кругу
    struct Sample {
        float mHeight {};
        Vector3 mNormal {};
        bool mValid {};
    };
    struct SpotGrid {
        const Vehicle* mVehicle {};
        float mRange {};
        float mAngle {};
        std::vector<Sample> mSamples;
        uint32 mNextProbe {};
        uint32 mProbed {};
    };
    struct SpotFrame {
        Vector3 mOrigin {};
        Vector3 mForward {};
        Vector3 mRight {};
        Vector3 mUp {};
    };

    void DrawSpot(Vehicle* vehicle, SpotGrid& grid, const VehicleLight* beams, int32 beamCount, const BeamShape& shape, const char* modeName);
    static void Probe(Vehicle* vehicle, SpotGrid& grid, const SpotFrame& frame);

    SpotGrid mGrids[kSlotCount];
    std::vector<float> mLevels;
    std::vector<Vector3> mPoints;
};

extern HeadlightPreview gHeadlightPreview;
