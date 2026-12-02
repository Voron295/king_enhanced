#pragma once

#include <array>

class TheGame;
class Viewer;

// Свет вида из кабины. В оригинале кабина светится только своим фоновым светом по часу
// суток: днём ярче мира за стеклом, ночью - половиной дневного, в грозу - как в ясный день.
// С graphics.quality.cabLight её собственный свет (цвет вершин, эмиссия и фоновый) - доля
// света оригинала по тому, насколько светел мир, насколько плоха погода и закрыто ли солнце;
// освещённый цвет не выше дневной доли
class CabLight {
public:
    // Перед видом кабины: множители этого кадра в Scene3D
    void Begin(const TheGame& game, const Viewer& viewer);
    // После вида кабины: остальные виды - как в оригинале
    void End();

    // Конец игры: сглаженное состояние забывается, следующая игра начинает со света мира
    void Reset() { *this = CabLight {}; }

private:
    // Свет мира: фоновый свет погоды и половина солнца, яркость 0..1
    static float GetWorldLight(float held);
    // Видно ли солнце из кабины: один отрезок из kShadeRays за кадр, доля открытых
    float TraceSun(const Viewer& viewer);
    // Сила лампы солнца: наибольший канал цвета на яркость, около 1 в ясный полдень
    static float GetSunLamp();

    static constexpr int kShadeRays = 5;

    float mWorldLight {-1.0f};
    // Непогода, сглаженная по игровому времени
    float mBadWeather {};
    // Доля открытого солнца и сила солнца (0..1), сглаженные
    float mSunVisible {1.0f};
    float mSun {};
    std::array<bool, kShadeRays> mRayOpen {true, true, true, true, true};
    int mNextRay {};
    double mLastTime {-1.0};
};

extern CabLight gCabLight;
