#pragma once
#include "core/common.h"
#include "math/Matrix.h"
#include "math/Vector3.h"

class BlockRoom;
class Trailer;
class Vehicle;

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

    // Охват автопоезда (CameraSettings::trailerFraming): дистанция зума отдельно без прицепа и
    // с прицепом (меньше нуля - середина диапазона), последняя сцепка и сглаженные дистанция и
    // высота камеры (0 - поза оригинала)
    double mRigZoom[2] {11.5, -1.0};
    int32 mRigHitched {-1};
    double mFrameDistance {};
    double mFrameHeight {};

    // 0x598E90 - поза на орбите вокруг машины
    Matrix OrbitPose(const Matrix* vehicleMatrix);
    // То же с заданными дистанцией и высотой (у оригинала высота mDistance^2 / 1000)
    Matrix OrbitPose(const Matrix* vehicleMatrix, double distance, double height);
    // Своя дистанция зума для машины без прицепа и с прицепом; с прицепом - в пределах [zoomMin, zoomMax]
    void SelectRigZoom(bool hitched, int32 zoomMin, int32 zoomMax);
    // Поза, охватывающая полуприцеп trailer: камера за его концом и над крышей
    Matrix FrameRig(const Matrix* vehicleMatrix, Vehicle* vehicle, Trailer* trailer, int32 zoomMin, int32 zoomMax, double rate, bool cut);

public:
    // 0x598E00 - камера к машине игрока без сглаживания
    BlockRoom* Reset();
    // 0x599FC0 - поза кадра в out; k - доля прошлой позы при 10 кадрах/с. В режиме ТВ-камеры
    // зеркал - её поза.
    BlockRoom* UpdatePose(Matrix* out, double k);
};

extern OrbitCamera gOrbitCamera;
