#pragma once
#include "game/tasks/Task.h"
#include "math/Matrix.h"

#include <stddef.h>

class BlockRoom;
class MovingBox;
class Vehicle;

// Задача ТВ-камеры зеркала (0x150, id 0x63, имя "tvcamera"): ставит камеру по
// заготовке вокруг машины игрока и покадрово ведёт её, отдавая позу зеркалу.
class TaskTvCamera : public Task {
public:
    // Заготовки камеры (mCameraId)
    enum : int32 {
        kTvCameraFixed      = 0, // неподвижно относительно машины
        kTvCameraFollow     = 1, // подтягивается от угла машины
        kTvCameraOrbit      = 2, // облёт машины
        kTvCameraRoadBehind = 3, // на дороге позади машины
        kTvCameraRoadAhead  = 4, // на дороге впереди машины
        kTvCameraSpot       = 5, // неподвижная точка, смотрит на машину
    };

    // 0x595B00
    TaskTvCamera();
    ~TaskTvCamera() override;

    // 0x596F10
    void OnCamera() override;

    // 0x5967E0 - привязать камеру к комнате и позе.
    void Attach(BlockRoom* room, const Matrix* pose);
    // 0x595C00 - снять паузу, сбросить угол облёта и запустить задачу.
    void Restart();
    // 0x595E40 - поставить камеру по заготовке id вокруг машины игрока.
    void SelectPreset(int32 id);
    // 0x596400 - то же, но kTvCameraFixed, kTvCameraFollow и kTvCameraSpot берут позу pose.
    void SetPose(int32 id, Matrix pose);

    Matrix* GetCameraMatrix() { return &mCameraMatrix; }
    BlockRoom* GetCurrentRoom() const { return mCurrentRoom; }
    int32 GetCameraId() const { return mCameraId; }

private:
    // 0x595CB0 - kTvCameraSpot у точек трассы и смена заготовки по запросу mSwitchRequested.
    void UpdatePresetSwitch();
    // 0x596850 - kTvCameraFollow: камера подтягивается от mFollowOffset к mOffset.
    Matrix FollowPose();
    // 0x596970 - kTvCameraOrbit: облёт машины с раскачкой по синусу.
    Matrix OrbitPose();
    // 0x596AC0 - kTvCameraRoadBehind/kTvCameraRoadAhead: камера на дороге впереди или позади машины.
    Matrix RoadPose();
    // 0x596DE0 - развернуть позу from на машину игрока.
    Matrix AimAtVehicle(const Matrix& from) const;
    // Общая ветка дорожных заготовок у SelectPreset и SetPose.
    void PlaceAboveVehicle();
    BlockRoom* VehicleRoot() const;

    Matrix mPose;               // 0x20 - поза, переданная в Attach
    Matrix mVehicleMatrix;      // 0x50 - мировая матрица машины игрока
    Matrix mOffset;             // 0x80 - поза камеры относительно машины
    Matrix mFollowOffset;       // 0xB0 - текущая поза kTvCameraFollow
    float mStartTime {};        // 0xE0 - GetGameTickCount на Attach
    float mElapsed {};          // 0xE4 - время в заготовке (сумма mGlobalRate)
    float mOrbitAngle {};       // 0xE8
    Matrix mCameraMatrix;       // 0x10C
    BlockRoom* mCurrentRoom {}; // 0x13C
    int32 mSwitchRequested {};  // 0x144
    int32 mCameraId {};         // 0x148 - номер заготовки
};

// 0x594DA0 - точка камеры из техданных машины: side -1 - правый угол, иначе позиция ТВ-камеры
// с этим номером.
Vector3 GetMirrorCameraPosForVehicle(Vehicle* veh, int32 side);

// Поза камеры зеркала в осях машины: в точке pos, взгляд назад
Matrix GetMirrorCameraOffset(const Vector3& pos);

// 0x594E10 - sphere sweep радиусом 0.3 от from к *to: при попадании конец выталкивается из
// стены (до десяти раз), в *to уходит итоговая точка.
BlockRoom* ClipCameraSegment(int32 flags, MovingBox* owner, BlockRoom* room, Vector3 from, Vector3* to);

// 0x5991A0 - точка камеры у target без препятствий между ней и машиной; out - желаемая точка
// на входе, итоговая на выходе. ignore - полуприцеп, его коллизия при облёте не учитывается.
BlockRoom* FindUnobstructedCameraPos(MovingBox* owner, BlockRoom* room, Matrix* vehicleMatrix, Vector3* target, Vector3* out, MovingBox* ignore);
