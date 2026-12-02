#pragma once
#include "game/effects/glow/VehLightVolume.h"
#include "game/tasks/Task.h"

#include <stddef.h>

class TheGame;
class Vehicle;

// 0x651188 - менеджер световых объёмов фар
class TaskVehGlowManager : public Task {
public:
    static constexpr uint32 kMaxVolumes = 50;

    // 0x59FF80 - сам встаёт в TaskManager игры и активируется
    explicit TaskVehGlowManager(TheGame* game);
    // 0x5A0040
    ~TaskVehGlowManager() override;
    // 0x5A0060 - уплотняет обновлённые за кадр объёмы в начало массива
    void Process() override;

    // 0x5A0160 - объём фары, обновлённый в этом кадре
    VehLightVolume* FindLive(const Vehicle* owner, int32 lightId);
    // 0x5A02A0 - пылинки первого объёма фары, живость не проверяется
    int32 GetHitCount(const Vehicle* owner, int32 lightId) const;
    // 0x5A01B0 - перестроить объём фары или завести новый; при 50 объёмах ничего не делает
    void Register(Vehicle* owner, const Vector3* pos, const Vector3* dir, int32 lightId, int32 kind, const PoseInterpolation::Anchor& anchor);
    // Направление взгляда главного вида в мире по текущей матрице комнаты; false - у игры нет комнаты
    bool GetMainViewFront(TheGame* game, Vector3* front) const;

private:
    VehLightVolume mVolumes[kMaxVolumes];
    VehLightVolume* mLive[kMaxVolumes] {}; // рабочий массив Process
    uint32 mCount {};
};

// 0x6F6A98
extern TaskVehGlowManager* gTaskVehGlowManager;

// 0x4CB6B0 - сброс указателя прошлой сессии; сам менеджер не разрушается
void ClearVehGlowManager();
// 0x4CB630 - создаёт менеджер, если его ещё нет
TaskVehGlowManager* InitVehGlowManager();
