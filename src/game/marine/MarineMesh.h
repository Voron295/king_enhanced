#pragma once
#include "core/common.h"
#include "math/Vector3.h" // BuildMesh принимает Vector3 по значению

class Material;
class MarineRoam;
class Renderer;
struct MaterialSequence;

// Фасад ROAM-меша моря: единственное поле - указатель на MarineRoam, блок
// MarineNode держит указатель на фасад. Владеет мешем (создаёт его в BuildMesh),
// передаёт в него камеру (SetMeshDirs/InitMeshView), ветер (WindToWave), шаг кадра
// (StepWater) и отрисовку (DrawWater)
class MarineMesh {
public:
    MarineRoam* mMesh; // ROAM-меш, создаёт BuildMesh

    // 0x60DCF0. Ctor'а нет: единственное поле ставит BuildMesh
    ~MarineMesh();

    // 0x60DB00 - фабрика меша: new MarineRoam, инициализация полей, Build (сетка и
    // топология) и WaveInit (параметры волны от ветра {8, 0, 0}). Возвращает this.
    // a10 уходит в Build пятым аргументом и там не используется
    MarineMesh* BuildMesh(Vector3 pos, float sizeX, float sizeY, int a10);

    // 0x60E060 - привязать материал пены к surface
    void SetFoamMaterial(Material* material);

    // 0x60DFE0 - привязать материалы воды к surface при активации морского сегмента;
    // массив из одного материала "mat_sea0" приносит TaskTvCameraMonitor::OnPostCamera
    // при входе в сегменты bd/be/bf/bg
    MaterialSequence* ArmWaterGeom(uint32 count, Material* const* materials);

    // 0x60DD10 - положение и направление камеры в меш, surface->SetView и оба
    // dirty-флага; всегда 1. Зовётся каждый кадр
    int SetMeshDirs(const Vector3* pos, const Vector3* dir);

    // 0x60DD70 - то же, что SetMeshDirs, плюс AdaptiveRefine и GcNodes; разовая
    // инициализация вида
    int InitMeshView(const Vector3* pos, const Vector3* dir);

    // 0x60DDE0 - вектор ветра -> параметры волны. Отличается от второго прогона
    // MarineRoam::WaveInit порядком сложения квадратов
    void WindToWave(const Vector3* wind);

    // Шаг кадра 0x60DF20: время кадра (при воспроизведении реплея - из игры, иначе
    // timeGetTime) -> тяга текущей амплитуды к целевой за dt секунд игры -> гейт
    // пены -> surface->Update(time) -> RebuildBuffers -> шаг частиц пены
    void StepWater(double dt);
    // Отрисовка в любом виде: surface->Draw (вода и пена)
    void DrawWater(Renderer* renderer);

    // 0x60DF00 - аналитическая высота волны в точке (читаются только x/y)
    double SampleWaveHeight(const Vector3* pos);
};
