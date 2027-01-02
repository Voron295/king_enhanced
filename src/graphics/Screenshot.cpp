#include "Screenshot.h"

#include "core/Log.h"
#include "game/core/TheGame.h"
#include "game/world/GameModule.h"
#include "graphics/CpuSurface.h"
#include "graphics/DisplayState.h"
#include "graphics/GfxSurface.h"
#include "graphics/GraphicsDevice.h"
#include "graphics/SurfaceStore.h"
#include "graphics/Texture.h"
#include "io/CfbStorage.h"
#include "io/CfbStream.h"
#include "io/GameFile.h"
#include "platform/Platform.h"
#include "ui/menu/ingame/InGameMenu.h" // gSaveThumbnailShot

#include <cstdio>
#include <cstring>

// 0x5E99B0. TGA: 8-битная поверхность - тип 1 с палитрой 256 x BGR, 16-битная - тип 2.
void WriteScreenshot(GfxSurface* surface, FILE* file) {
    fputc(0, file);
    const int32 paletted = surface->mBytesPerPixel != 2;
    fputc(paletted, file);
    const int32 imageType = (surface->mBytesPerPixel == 2) + 1;
    fputc(imageType, file);
    WriteShortToFile(0, file);
    WriteShortToFile(256, file);
    fputc(24, file);
    WriteShortToFile(0, file);
    WriteShortToFile(0, file);
    const int32 width = surface->mWidth;
    WriteShortToFile(width, file);
    const int32 height = surface->mHeight;
    WriteShortToFile(height, file);
    fputc(surface->mBytesPerPixel != 2 ? 8 : 16, file);
    fputc(32, file);

    if (paletted) {
        const RGB* color = surface->GetPalette()->mColors;
        for (int32 i = 0; i < 256; ++i, ++color) {
            fputc(color->b, file);
            fputc(color->g, file);
            fputc(color->r, file);
        }
    }

    void* const* const buffers = &surface->mSurfaceData;
    void* const bits           = buffers[surface->mActiveBuffer];
    if (imageType == 1) {
        fwrite(bits, width * height, 1, file);
        return;
    }

    if (!surface->mIsD3D) {
        fwrite(bits, surface->mBytesPerPixel * height * width, 1, file);
        return;
    }

    SurfaceLock frame;
    if (!gGraphicsDevice.LockFrame(&frame, FrameAccess::Read)) {
        return;
    }
    const int32 pitch = frame.mPitch;
    const uint8* row  = static_cast<const uint8*>(frame.mData);
    if (frame.mBytesPerPixel == 2 && GetDepthMode() == kPixel555) {
        for (int32 y = 0; y < surface->mHeight; ++y) {
            fwrite(row, surface->mBytesPerPixel * width, 1, file);
            row += pitch;
        }
    } else if (frame.mBytesPerPixel == 2 || frame.mBytesPerPixel == 4) {
        // Кадр 565 или BGRX переупаковывается в 555
        const bool bgrx    = frame.mBytesPerPixel == 4;
        uint16* const line = new uint16[surface->mWidth];
        for (int32 y = 0; y < surface->mHeight; ++y) {
            uint16* dst = line;
            for (int32 x = 0; x < surface->mWidth; ++x) {
                const uint32 pixel = bgrx ? Pack565(reinterpret_cast<const uint32*>(row)[x]) : reinterpret_cast<const uint16*>(row)[x];
                *dst++             = static_cast<uint16>((pixel & 0x1F) | ((pixel >> 1) & 0x7FE0));
            }
            fwrite(line, surface->mBytesPerPixel * width, 1, file);
            row += pitch;
        }
        delete[] line;
    }
    gGraphicsDevice.UnlockFrame();
}

void WriteSaveThumbnail(CfbStream* stream, int32 width, int32 height, int32 useFrozenScreenshot) {
    uint8 header[100]             = {};
    header[0]                     = static_cast<uint8>(width);
    header[1]                     = static_cast<uint8>(height);
    const platform::LocalTime now = platform::GetLocalTime();
    header[2]                     = static_cast<uint8>(now.day);
    header[3]                     = static_cast<uint8>(now.month);
    header[4]                     = static_cast<uint8>(now.year % 100);
    header[5]                     = static_cast<uint8>(now.hour);
    header[6]                     = static_cast<uint8>(now.minute);
    header[7]                     = static_cast<uint8>(now.second);
    stream->Write(header, sizeof(header));

    int32 srcWidth  = gTheGame->GetWidth() - 2;
    int32 srcHeight = gTheGame->GetHeight() - 2;

    SurfaceLock desc;

    GraphicsPalette* const palette = gTheGame->mLoadScreenModule->mPaletteTextures[0];
    if (!palette) {
        return;
    }

    const uint8* data;
    int32 pitch;
    if (useFrozenScreenshot) {
        gSurfaces.ReadFrameCopy(gSaveThumbnailShot);
        data  = reinterpret_cast<const uint8*>(gSaveThumbnailShot->mImageData);
        pitch = gSaveThumbnailShot->mWidth * gSaveThumbnailShot->mDepth;
        // Кадр мог сменить размер после съёмки
        srcWidth  = gSaveThumbnailShot->mWidth - 2;
        srcHeight = gSaveThumbnailShot->mHeight - 2;
    } else {
        if (!gGraphicsDevice.LockFrame(&desc, FrameAccess::Read)) {
            return;
        }
        pitch = desc.mPitch;
        data  = static_cast<const uint8*>(desc.mData);
    }

    if (data) {
        // Шаг округляется во float
        const float stepX = static_cast<float>(static_cast<double>(srcWidth) / width);
        float rowPos      = 0.0f;
        for (int32 y = 0; y < height; ++y) {
            float colPos       = 0.0f;
            const uint16* row  = reinterpret_cast<const uint16*>(data + static_cast<int32>(rowPos) * pitch);
            const uint16* next = reinterpret_cast<const uint16*>(data + static_cast<int32>(rowPos) * pitch + pitch);
            for (int32 x = 0; x < width; ++x) {
                const int32 i     = static_cast<int32>(colPos);
                const uint32 c00  = row[i];
                const uint32 c01  = row[i + 1];
                const uint32 c10  = next[i];
                const uint32 c11  = next[i + 1];
                colPos            = stepX + colPos;
                const int32 blue  = (PixelBlue(c00) + PixelBlue(c01) + PixelBlue(c10) + PixelBlue(c11)) / 4;
                const int32 green = (PixelGreen(c00) + PixelGreen(c01) + PixelGreen(c10) + PixelGreen(c11)) / 4;
                const int32 red   = (PixelRed(c00) + PixelRed(c01) + PixelRed(c10) + PixelRed(c11)) / 4;
                uint8 index       = palette->FindNearestColor(static_cast<uint8>(red), static_cast<uint8>(green), static_cast<uint8>(blue));
                stream->Write(&index, 1);
            }
            rowPos = static_cast<float>(static_cast<double>(srcHeight) / height + rowPos);
        }
    }

    if (!useFrozenScreenshot) {
        gGraphicsDevice.UnlockFrame();
    }
}

void WriteReplayPreviewMvp(const char* recordName) {
    char fileName[64];
    sprintf(fileName, "%s.mvp", recordName);

    // Результат Create не проверяется
    std::unique_ptr<CfbStorage> doc   = CompoundFile::Create(fileName);
    std::unique_ptr<CfbStream> stream = doc->CreateStream("cont");
    if (!stream) {
        LogError("can not open context for saving game");
    }
    WriteSaveThumbnail(stream.get(), 0x48, 0x36, 0);
}
