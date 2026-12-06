#pragma once
#include "core/common.h"
#include "graphics/scene3d/ColorVertex.h"
#include "graphics/scene3d/Scene3D.h"
#include "math/Vector3.h"

#include <vector>

class Material;
class MarineSurface;
class Renderer;

// Частица брызг воды, рисуется point-sprite'ом. Позиция баллистическая без гравитации:
// pos = origin + velocity * (now - spawn) / 1000; угол крутится линейно
struct MarineFoamParticle {
    float mX; // текущая мировая X
    float mY;
    // Текущая мировая Z, она же метрика отсева при mZ < mMinSize. Спавн из
    // BuildVertexPlain даёт z = 0 и velZ = 0, так что отсев на практике - по mExpiryTime
    float mZ;
    float mVelX; // скорость (dir из SpawnParticle)
    float mVelY;
    float mVelZ;
    float mOriginX; // точка рождения, база позиции в Advance
    float mOriginY;
    float mOriginZ;
    // mSpawnTime + mLifespan. InitParticle читает mLifespan до того, как его запишет
    // SpawnParticle: первый спавн слота получает прежний срок слота (0 у нового пула),
    // актуальный mLifetime действует со следующего спавна
    uint32 mExpiryTime;
    uint32 mLifespan;  // срок жизни слота
    uint32 mSpawnTime; // время моря в InitParticle
    float mAngle;      // угол point-sprite; стартовый rand() / 32767 * 2pi
    float mAngleVel;   // приращение угла за кадр

    // 0x612D70
    void Advance(uint32 time);
};

// Брызги и пена водной поверхности, живёт в MarineSurface. Draw на каждую частицу
// строит WORLD translate(x, y, высота волны) * rotZ(angle) и рисует облако точек.
// Включается gMarineFoamEnabled; высота волны берётся у родителя
struct MarineFoam {
    MarineSurface* mParent; // родитель
    uint32 mEnabled;
    // Облако точек всплеска, UV нулевые
    std::vector<scene3d::ColorVertex> mPoints;
    MarineFoamParticle* mParticles; // массив частиц
    uint32 mCount;                  // активных частиц
    uint32 mCapacity;               // ёмкость
    float mMinSize;                 // порог отсева по высоте
    uint32 mLifetime;               // 6000 мс, Init переопределяет на 8000
    uint32 mTime {};                // время моря текущего шага, мс
    // Облако в кольце Scene3D: все частицы всех видов кадра рисуют одну заливку
    scene3d::FrameVertices mFrameVertices {};

    // 0x612DF0. color - упакованный ARGB
    MarineFoam(int capacity, int drawCount, uint32 color, MarineSurface* parent);

    ~MarineFoam();

    // 0x612E70 - породить частицу на гребне волны (из BuildVertexPlain). 0/1
    int SpawnParticle(const Vector3* pos, const Vector3* dir);

    // 0x612EE0 - swap-remove частицы index; index вне диапазона - 0
    int RemoveParticle(uint32 index);

    void Draw(Renderer* renderer, Material* material);
    // Шаг кадра (MarineMesh::StepWater): отсев истёкших и утонувших, движение и поворот
    void StepParticles();
    // Время моря на шаг: по нему рождаются, движутся и истекают частицы
    void SetTime(uint32 time) {
        mTime = time;
    }

    // 0x613240 - можно ли породить частицу: не идёт воспроизведение реплея, mEnabled,
    // gMarineFoamEnabled и mCount < mCapacity
    int CanSpawn();

private:
    // 0x612CB0
    void InitParticle(MarineFoamParticle* p, const Vector3* pos, const Vector3* dir);

    // 0x612F20 - облако из numPoints точек всплеска в mPoints: случайные позиция и
    // модулированный яркостью цвет
    void InitPointCloud(int numPoints, uint32 color);
};
