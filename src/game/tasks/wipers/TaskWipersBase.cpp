#include "game/tasks/wipers/TaskWipersBase.h"

#include "core/KingRand.h"
#include "game/core/TheGame.h"
#include "game/tasks/TaskDrop.h"
#include "game/tasks/TaskManager.h"
#include "graphics/GfxSurface.h"
#include "graphics/Mask.h"

#include <cmath>

int32 gRainDetailMode = 0;    // 0x7025D0
float gWiperSpeed     = 0.0f; // 0x7025CC

namespace {

// Угол дворника ~pi/2 - максимум размаха.
const double kWiperMaxAngle = 1.5707963;

// --- Общий доступ к пикселю активного буфера offscreen-поверхности ---
// addr = буфер + x*bpp + y*pitch. Null при пустом буфере или выходе за границы.
uint16* DropPixelAddr(GfxSurface* s, int x, int y) {
    void* buf = s->BufferSlot(s->mActiveBuffer);
    if (!buf) {
        return nullptr;
    }
    if (x < 0 || x >= s->mWidth || y < 0 || y >= s->mHeight) {
        return nullptr;
    }
    return reinterpret_cast<uint16*>(static_cast<char*>(buf) + x * s->mBytesPerPixel + y * s->mPitch);
}

} // namespace

void SetRainDetailMode(int32 mode) {
    gRainDetailMode = mode;
}

// 0x5B8F40 - HQ-капля: выставить альфа-нибл пикселя (|= 0xF0 во втором байте) при загруженной
// маске.
void DrawWiperDropAlpha(GfxSurface* surface, int x, int y, Mask* mask) {
    if (!mask || !(mask->mFlags & MASK_LOADED)) {
        return;
    }
    uint16* px = DropPixelAddr(surface, x, y);
    if (px) {
        *(reinterpret_cast<uint8*>(px) + 1) |= 0xF0;
    }
}
void DrawWiperDropPixel(GfxSurface* surface, int x, int y, Mask* mask) {
    if (!mask || !(mask->mFlags & MASK_LOADED)) {
        return;
    }
    uint16* px = DropPixelAddr(surface, x, y);
    if (px) {
        *px = 0x8888;
    }
}

// mWiperOrigin*/mWiperLen* по умолчанию 200/100/30/97, наследник перезаписывает
// их на 64/234/61/190.
TaskWipersBase::TaskWipersBase(TheGame* game, BlockBase* wiper, BlockSpace* wiperSpace, BlockBase* wiper1, BlockSpace* wiper1Space, BlockBase* wiper2, BlockSpace* wiper2Space)
    : Task("wipers", TaskPhase::kLate | TaskPhase::kPrepare) {
    // Мазок дворника стирает капли, нарисованные в этом кадре: стекло идёт после капель
    SetOrder(PrepareOrder::kLast);
    mWiper       = wiper;
    mWiperSpace  = wiperSpace;
    mWiper1      = wiper1;
    mWiper1Space = wiper1Space;
    mWiper2      = wiper2;
    mWiper2Space = wiper2Space;
    mWiperAngle  = kWiperMaxAngle;
    mTheGame     = game;
    game->mTaskManager.Add(this);
}

void TaskWipersBase::BeginWipeFade() {
    if (!(mFlags & (kWipersFading | kWipersFaded))) {
        mWipeFadeCounter = 100;
        mFlags |= kWipersFading;
    }
}

// Один мазок дворника: линия из точки (offset 0.2443, длина mWiperLen1) в точку
// (offset 0.0785, длина mWiperLen2) вокруг (mWiperOriginX, mWiperOriginY).
void TaskWipersBase::DrawWiperStroke(double angle) {
    double a1 = angle - 0.2443460911111111;
    double a2 = angle - 0.078539815;
    int x1    = static_cast<int>(std::sin(a1) * mWiperLen1 + mWiperOriginX);
    int y1    = static_cast<int>(static_cast<double>(mWiperOriginY) - std::cos(a1) * mWiperLen1);
    int x2    = static_cast<int>(std::sin(a2) * mWiperLen2 + mWiperOriginX);
    int y2    = static_cast<int>(static_cast<double>(mWiperOriginY) - std::cos(a2) * mWiperLen2);
    DrawLine(mDropSurface, x1, y1, x2, y2, SurfaceColor::Pixel(0));
}

void TaskWipersBase::OnPrepareFrame() {
    double prevAngle = mWiperAngle;
    int flags        = mFlags;

    // --- Ход дворника ---
    if (flags & kWipersSweep) {
        double step = mTheGame->mGlobalRate * 2.35619445;
        if (mWiperDir) {
            mWiperAngle -= step;
            if (mWiperAngle < mWiperMinAngle) {
                mWiperAngle = mWiperMinAngle;
                mWiperDir   = 0;
            }
        } else {
            mWiperAngle += step;
            if (mWiperAngle > kWiperMaxAngle) {
                mWiperAngle   = kWiperMaxAngle;
                mSweepStarted = 1;
                mWiperDir     = 1;
            }
        }
    } else {
        mSweepStarted = 1;
    }

    // Задача снимается, когда капли кончились
    if ((flags & kWipersDeactivate) && mActiveDropCount == 0) {
        Task::Destroy();
        return;
    }
    if (!(mGlass2Mask && mGlass1Mask && mDropSurface && mDropTexture)) {
        return;
    }

    gWiperSpeed = static_cast<float>(mVehicleSpeed);
    double rate = mTheGame->mGlobalRate * mSpawnRate;

    // --- Прямые splat-капли (аккумулятор mSplatAccum) ---
    if ((mFlags & kWipersRain) && (mFlags & kWipersGlassView)) {
        double add = (mVehicleSpeed <= 20.0)
                         ? rate * (1.0 - mVehicleSpeed * 0.05)
                         : 0.0;
        mSplatAccum += add;
    }
    if (mSplatAccum > 1.0) {
        int n = static_cast<int>(mSplatAccum);
        mSplatAccum -= static_cast<double>(n);
        while (n > 0) {
            int x = VisualRand() % mDropSurface->mWidth;
            int y = VisualRand() % mDropSurface->mHeight;
            if (gRainDetailMode) {
                DrawWiperDropAlpha(mDropSurface, x, y, mGlass1Mask);
            } else {
                DrawWiperDropPixel(mDropSurface, x, y, mGlass1Mask);
            }
            --n;
        }
    }

    // --- Спавн объектов-капель TaskDrop (аккумулятор mDropAccum) ---
    if ((mFlags & kWipersRain) && (mFlags & kWipersGlassView)) {
        double add = (mVehicleSpeed <= 20.0)
                         ? rate * (mVehicleSpeed * 0.05 + 1.0)
                         : 2.0;
        mDropAccum += add;
    }
    if (mDropAccum > 1.0) {
        int n = static_cast<int>(mDropAccum);
        mDropAccum -= static_cast<double>(n);
        while (n > 0) {
            int x = VisualRand() % mDropSurface->mWidth;
            int y = VisualRand() % mDropSurface->mHeight;
            new TaskDrop(mTheGame, &mActiveDropCount, mDropSurface, mGlass2Mask, x, y);
            ++mActiveDropCount;
            --n;
        }
    }

    // --- Затухание капель на поверхности ---
    if (mFlags & kWipersFading) {
        if (mWipeFadeCounter <= 0) {
            mFlags = (mFlags & kWipersFlagsMask & ~(kWipersGlassView | kWipersFading)) | kWipersFaded;
        } else {
            GfxSurface* surf = mDropSurface;
            mFlags &= kWipersFlagsMask & ~kWipersFaded;
            if (surf->mBytesPerPixel == 2) {
                uint16* buf = reinterpret_cast<uint16**>(&surf->mSurfaceData)[surf->mActiveBuffer];
                int width   = surf->mWidth;
                int tick    = mTheGame->mTaskManager.mTickCount;
                for (int row = 0; row < surf->mHeight; ++row) {
                    for (int col = 0; col < width; ++col) {
                        uint16 px = buf[row * width + col];
                        int alpha = px >> 12;
                        if (alpha != 0 && (tick % 5) == 0) {
                            --alpha;
                        }
                        buf[row * width + col] = static_cast<uint16>((alpha << 12) | (px & 0x0FFF));
                    }
                }
            }
            --mWipeFadeCounter; // декремент всегда, даже при bpp != 2
        }
    }

    // --- Мазки дворника: развернуть линии от prevAngle к текущему углу ---
    if (mFlags & kWipersSweep) {
        if (prevAngle >= mWiperAngle) {
            double a = prevAngle;
            while (a > mWiperAngle) {
                a -= 0.0031415926;
                if (mWiper) {
                    DrawWiperStroke(a);
                }
            }
        } else {
            double a = prevAngle;
            while (a < mWiperAngle) {
                a += 0.0031415926;
                if (mWiper) {
                    DrawWiperStroke(a);
                }
            }
        }
    }
}
