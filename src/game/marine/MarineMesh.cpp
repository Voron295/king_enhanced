#include "MarineMesh.h"

#include "MarineFoam.h"
#include "MarineGlobals.h"
#include "MarineRoam.h"
#include "MarineSurface.h"
#include "core/GameClock.h"
#include "game/core/TheGame.h" // SyncGame::mReplayTimeMs - время при воспроизведении реплея
#include "ui/menu/MenuControls.h"

#include <cmath>

// 0x60DCF0. Сам фасад освобождает вызывающий
MarineMesh::~MarineMesh() {
    if (mMesh) {
        delete mMesh;
        mMesh = nullptr;
    }
}

// 0x60DB00
MarineMesh* MarineMesh::BuildMesh(Vector3 pos, float sizeX, float sizeY, int a10) {
    mMesh = new MarineRoam;

    mMesh->mPos = pos;
    mMesh->mDir = Vector3 {1.0f, 1.0f, 0.0f};

    // Build читает из pos только x и y
    mMesh->Build(&pos, sizeX, sizeY, a10);
    mMesh->WaveInit(Vector3 {8.0f, 0.0f, 0.0f}); // ветер конструирования - константа
    return this;
}

// 0x60E060
void MarineMesh::SetFoamMaterial(Material* material) {
    mMesh->mSurface->mFoamMaterial = material;
}

// 0x60DFE0
MaterialSequence* MarineMesh::ArmWaterGeom(uint32 count, Material* const* materials) {
    return mMesh->mSurface->AllocSeaMaterialRef(count, materials);
}

// 0x60DD10
int MarineMesh::SetMeshDirs(const Vector3* pos, const Vector3* dir) {
    MarineRoam* const mesh = mMesh;
    mesh->mPos             = *pos;
    mesh->mDir             = *dir;
    mesh->mSurface->SetView(&mesh->mPos, &mesh->mDir);
    mesh->mNeedRecompute = 1;
    mesh->mNeedRefine    = 1;
    return 1;
}

// 0x60DD70 - то же, что SetMeshDirs, плюс полный adaptive-проход и сборка мусора
// узлов. Возврат GcNodes (всегда 0)
int MarineMesh::InitMeshView(const Vector3* pos, const Vector3* dir) {
    MarineRoam* const mesh = mMesh;
    mesh->mPos             = *pos;
    mesh->mDir             = *dir;
    mesh->mSurface->SetView(&mesh->mPos, &mesh->mDir);
    mesh->mNeedRecompute = 1;
    mesh->mNeedRefine    = 1;
    mMesh->AdaptiveRefine();
    return mMesh->GcNodes();
}

// 0x60DDE0 - вектор ветра -> параметры волны. Отличается от второго прогона
// MarineRoam::WaveInit своим 2pi и порядком сложения квадратов:
// (z^2 + x^2) + y^2. Свежая амплитуда уходит в mAmplitudeTarget, mAmplitude
// остаётся прежней - к цели её тянет StepWater
void MarineMesh::WindToWave(const Vector3* wind) {
    MarineWavePhysics* const p    = mMesh->mWavePhysics;
    const float previousAmplitude = p->mAmplitude;

    // Компоненты копируются до вычислений
    const float wx = wind->x;
    const float wy = wind->y;
    const float wz = wind->z;

    p->mDirection      = static_cast<float>(std::atan2(wx, wy));
    const double speed = std::sqrt((static_cast<double>(wz) * wz + static_cast<double>(wx) * wx) + static_cast<double>(wy) * wy);
    MarineWaveFromSpeed(p, speed, gMarineTwoPiMesh);

    // mWavelength читается обратно из поля, уже усечённым во float
    p->mWavelength      = static_cast<float>(p->mWavelength * 1000.0f);
    p->mPatchSize       = 3000.0f;
    p->mDirection       = 0.0f;              // направление модели фиксировано
    p->mAmplitudeTarget = p->mAmplitude;     // свежая - это цель
    p->mAmplitude       = previousAmplitude; // текущая остаётся прежней

    MarineSurface* const surface = p->mSurface;
    surface->mAmplitude          = previousAmplitude;
    MarineWaveUpdateSurf(surface, previousAmplitude);
}

// Шаг кадра. Время при воспроизведении реплея берётся из игры, иначе timeGetTime -
// иначе реплей недетерминирован. Затем тяга текущей амплитуды к целевой
// (экспоненциальное сглаживание по dt), гейт пены, surface->Update(time),
// пересборка буферов, шаг частиц пены
namespace {
// Доля прежней амплитуды за шаг kAmplitudeStepSec
constexpr double kAmplitudeKeepPerStep = 0.99949998f;
constexpr double kAmplitudeStepSec     = 1.0 / 30.0;
} // namespace

void MarineMesh::StepWater(double dt) {
    uint32 time;
    if (gMenuControls->GetRecordPlayState() == kReplayPlayback) {
        time = static_cast<uint32>(static_cast<int64>(gMarineTheGame->mReplayTimeMs));
    } else {
        // Фаза волн считается во float: на абсолютном времени часов её шаг - доли
        // радиана, и волны идут рывками. Отсчёт от первого шага моря
        static const uint32 origin = MmTimeGetTime();
        time                       = MmTimeGetTime() - origin;
    }

    MarineWavePhysics* const p = mMesh->mWavePhysics;
    // NaN и неположительный dt амплитуду не двигают
    const double keep            = dt > 0.0 ? std::pow(kAmplitudeKeepPerStep, dt / kAmplitudeStepSec) : 1.0;
    const double amplitude       = (1.0 - keep) * p->mAmplitudeTarget + keep * p->mAmplitude;
    p->mAmplitude                = static_cast<float>(amplitude);
    MarineSurface* const surface = p->mSurface;
    surface->mAmplitude          = static_cast<float>(amplitude);
    // Гейт сравнивает неусечённую сумму, а не записанное поле
    MarineWaveUpdateSurf(surface, amplitude);

    mMesh->mSurface->Update(time);
    mMesh->RebuildBuffers();
    mMesh->mSurface->mFoam->StepParticles(MmTimeGetTime());
}

void MarineMesh::DrawWater(Renderer* renderer) {
    mMesh->mSurface->Draw(renderer);
}

// 0x60DF00
double MarineMesh::SampleWaveHeight(const Vector3* pos) {
    return mMesh->mSurface->SampleWaveHeight(pos);
}
