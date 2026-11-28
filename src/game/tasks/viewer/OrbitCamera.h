#pragma once
#include "core/common.h"
#include "math/Matrix.h"
#include "math/Vector3.h"

class BlockRoom;

// Внешняя камера от третьего лица: облетает машину на дистанции mDistance с поворотом mYaw,
// сглаживает позу и обходит препятствия.
class OrbitCamera {
private:
    Matrix mMatrix {{}, {}, {}, {}}; // 0x00 - сглаженная поза камеры
    BlockRoom* mRoom {};             // 0x60
    double mDistance {5.0};          // 0x68 - Reset 11.5; клавишами 8..15 (тягач с прицепом 18..25)
    double mYaw {};                  // 0x70 - поворот вокруг машины, [-pi, pi]
    double mSmoothYaw {};            // 0x78
    double mSmoothPitch {};          // 0x80
    Vector3 mResetPos {};            // 0x94 - читателей нет
    int32 mResetPending {1};         // 0xA0 - следующий UpdatePose без сглаживания

    // 0x598E90 - поза на орбите вокруг машины
    Matrix OrbitPose(const Matrix* vehicleMatrix);

public:
    // 0x598E00 - камера к машине игрока без сглаживания
    BlockRoom* Reset();
    // 0x599FC0 - поза кадра в out; k - доля прошлой позы при 10 кадрах/с. В режиме ТВ-камеры
    // зеркал - её поза.
    BlockRoom* UpdatePose(Matrix* out, double k);
};

extern OrbitCamera gOrbitCamera;
