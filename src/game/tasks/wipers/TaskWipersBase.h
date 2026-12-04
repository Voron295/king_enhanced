#pragma once
#include "game/tasks/Task.h"

class TheGame;
class BlockBase;
class BlockSpace;
class Mask;
class Texture;
class GfxSurface;

// 0x6514F4 - нижний уровень задачи дворников (vtable): ход дворников, спавн капель TaskDrop,
// затухание и мазки дворника по offscreen-поверхности капель mDropSurface. Материал, маски и
// поверхность капель заполняет наследник TaskWipersGlass.
class TaskWipersBase : public Task {
public:
    // 0x5A5710
    TaskWipersBase(TheGame* game, BlockBase* wiper, BlockSpace* wiperSpace, BlockBase* wiper1, BlockSpace* wiper1Space, BlockBase* wiper2, BlockSpace* wiper2Space);

    // 0x5A5860 - ход дворника, спавн капель, затухание, мазки.
    void OnPostForeground() override;

    // Биты mFlags
    enum : int32 {
        kWipersDeactivate = 0x1,  // снять задачу, когда капли кончатся; писателя нет
        kWipersRain       = 0x2,  // дождь попадает на стекло
        kWipersSweep      = 0x4,  // дворник ходит
        kWipersGlassView  = 0x8,  // вид из кабины: капли и рефракция на стекле
        kWipersRainNode   = 0x10, // блок дождя rain_node виден
        kWipersFading     = 0x20, // капли затухают
        kWipersFaded      = 0x40, // затухание закончилось
        kWipersFlagsMask  = 0xFF,
    };

    int32 GetFlags() const { return mFlags; }
    void SetFlags(int32 flags) { mFlags = flags; }

protected:
    // 0x5A5840 - запустить затухание капель, если оно ещё не идёт.
    void BeginWipeFade();

    TheGame* mTheGame;           // 0x20 - игра (менеджер задач, время, rate)
    double mSpawnRate {};        // 0x28 - базовая скорость накопления капель (=20.0)
    double mSplatAccum {};       // 0x30 - аккумулятор прямых splat-капель на поверхность
    double mDropAccum {};        // 0x38 - аккумулятор спавна объектов TaskDrop
    Mask* mGlass1Mask {};        // 0x40 - "txr\<glass>_1.msk"
    Mask* mGlass2Mask {};        // 0x44 - "txr\<glass>_2.msk"
    int mWiperOriginX {200};     // 0x60 - X-основание мазка дворника (наследник ставит 64)
    int mWiperOriginY {100};     // 0x64 - Y-основание мазка (наследник ставит 234)
    int mWiperLen1 {30};         // 0x68 - внутр. длина мазка (наследник ставит 61)
    int mWiperLen2 {97};         // 0x6C - внешн. длина мазка (наследник ставит 190)
    double mWiperAngle;          // 0x70 - текущий угол дворника, рад (init ~pi/2)
    int mWiperDir {1};           // 0x78 - направление хода (0/1)
    BlockBase* mWiper;           // 0x7C - блок "Wiper"
    BlockSpace* mWiperSpace;     // 0x80 - "WiperSpace"
    BlockBase* mWiper1;          // 0x84 - "Wiper1"
    BlockSpace* mWiper1Space;    // 0x88 - "Wiper1Space"
    BlockBase* mWiper2;          // 0x8C - "Wiper2"
    BlockSpace* mWiper2Space;    // 0x90 - "Wiper2Space"
    Texture* mDropTexture {};    // 0x94 - текстура материала капель ("glass".mTexture)
    GfxSurface* mDropSurface {}; // 0x98 - offscreen-поверхность капель
    int mActiveDropCount {};     // 0x9C - счётчик активных TaskDrop
    int mWipeFadeCounter {};     // 0xA0 - счётчик кадров затухания капель (под kWipersFading)
    int mFlags {};               // 0xA4
    int mSweepStarted {};        // 0xA8 - edge-триггер начала прохода (звук/мазок)
    double mWiperMinAngle {};    // 0xB0 - мин. угол дворника (наследник ставит -7 градусов)
    double mVehicleSpeed {};     // 0xB8 - скорость машины

private:
    void DrawWiperStroke(double angle);
};

// Тумблер HQ-дворников: гейтит рефракцию сцены и альфа-блендинг капель.
extern int32 gRainDetailMode;
// Скорость машины для дрейфа капель; пишет TaskWipersBase::OnPostForeground, читает TaskDrop::OnPreForeground.
extern float gWiperSpeed;
// 0x5A56A0
void SetRainDetailMode(int32 mode);

// Примитивы капель: пишут пиксель в активный буфер offscreen-поверхности, если маска
// загружена. Alpha - выставить альфа-нибл 0xF; Pixel - записать 0x8888.
void DrawWiperDropAlpha(GfxSurface* surface, int x, int y, Mask* mask);
void DrawWiperDropPixel(GfxSurface* surface, int x, int y, Mask* mask);
