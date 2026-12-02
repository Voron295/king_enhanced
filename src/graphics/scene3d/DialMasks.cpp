#include "graphics/scene3d/DialMasks.h"

#include "core/EmbeddedFile.h"
#include "core/Log.h"
#include "core/UserSettings.h"
#include "core/config/Registry.h"
#include "graphics/SurfaceStore.h"
#include "graphics/Texture.h"
#include "io/FilePath.h"

#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_surface.h>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

extern const EmbeddedFile kDashMaskFiles[];
extern const uint32 kDashMaskFilesCount;

namespace scene3d {

namespace {

constexpr char kMaskDirectory[] = "dash_masks";
// Маска стрелок текстуры - <имя текстуры>.needle.png
constexpr char kNeedleSuffix[] = ".needle";
// Превышение яркости над полем, с которого печать начинает светиться и светится полностью
constexpr float kPrintMin  = 0.03f;
constexpr float kPrintFull = 0.4f;
// Средняя яркость поля, с которой оно считается светлым и перестаёт светиться (до kLightFieldTo - совсем)
constexpr float kLightFieldFrom = 0.45f;
constexpr float kLightFieldTo   = 0.7f;
// Радиус окна оценки поля вокруг печати, пикселей текстуры: шире штриха цифры, уже циферблата
constexpr int32 kBoxRadius = 4;

// Имя текстуры без каталога и расширения (указывает в само имя, без копии)
std::string_view BaseName(const char* name) {
    std::string_view result = name ? name : "";
    const size_t slash      = result.find_last_of("\\/");
    if (slash != std::string_view::npos) {
        result.remove_prefix(slash + 1);
    }
    const size_t dot = result.find_last_of('.');
    if (dot != std::string_view::npos) {
        result.remove_suffix(result.size() - dot);
    }
    return result;
}

char Lower(char c) {
    return static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
}

// Таблицы по имени без учёта регистра: поиск по string_view не копирует имя текстуры (поиск идёт на каждую сборку материала)
struct NameHash {
    using is_transparent = void;
    size_t operator()(std::string_view name) const {
        uint32 hash = 2166136261u;
        for (const char c : name) {
            hash = (hash ^ static_cast<uint8>(Lower(c))) * 16777619u;
        }
        return hash;
    }
};

struct NameEqual {
    using is_transparent = void;
    bool operator()(std::string_view a, std::string_view b) const {
        return a.size() == b.size() && std::equal(a.begin(), a.end(), b.begin(), [](char x, char y) { return Lower(x) == Lower(y); });
    }
};

template <class T>
using NameMap = std::unordered_map<std::string, T, NameHash, NameEqual>;

std::string LowerName(std::string_view name) {
    std::string result(name);
    std::transform(result.begin(), result.end(), result.begin(), Lower);
    return result;
}

// Текстуры света по имени текстуры; nullptr - у текстуры нет масок. Освобождаются в ResetDialMasks. Все вызовы -
// из потока отрисовки
NameMap<RenderSurface*>& Cache() {
    static NameMap<RenderSurface*> cache;
    return cache;
}

// Откуда читать маску: файл в каталоге игры (path) или вшитая в exe (embedded)
struct MaskSource {
    std::string path;
    const EmbeddedFile* embedded = nullptr;
};

// Маски: имя без расширения -> источник. Сначала вшитые в exe, затем файлы каталога config/dash_masks рядом с exe:
// файл с тем же именем заменяет вшитую маску (для модов кабин). Каталог читается один раз через io-слой игры
// (регистр имён и кодировка путей как у остальных файлов)
const NameMap<MaskSource>& MaskFiles() {
    static const NameMap<MaskSource> files = [] {
        NameMap<MaskSource> result;
        for (uint32 i = 0; i < kDashMaskFilesCount; ++i) {
            result[LowerName(BaseName(kDashMaskFiles[i].mName))].embedded = &kDashMaskFiles[i];
        }
        const std::string directory = config::Registry::PathOf(kMaskDirectory);
        for (const FileEntry& entry : FilePath::ListFiles(directory.c_str(), "*.png")) {
            if (!entry.mIsDirectory) {
                result[LowerName(BaseName(entry.mName.c_str()))] = {directory + "/" + entry.mName, nullptr};
            }
        }
        return result;
    }();
    return files;
}

// Содержимое файла; пусто - файл не читается
std::vector<uint8> ReadFileBytes(const std::string& path) {
    std::vector<uint8> bytes;
    FILE* const file = FilePath::OpenFile(path.c_str(), "rb");
    if (!file) {
        return bytes;
    }
    if (fseek(file, 0, SEEK_END) == 0) {
        const long size = ftell(file);
        if (size > 0 && fseek(file, 0, SEEK_SET) == 0) {
            bytes.resize(static_cast<size_t>(size));
            if (fread(bytes.data(), 1, bytes.size(), file) != bytes.size()) {
                bytes.clear();
            }
        }
    }
    fclose(file);
    return bytes;
}

// Билинейная выборка яркости маски (u, v в долях изображения)
float SampleMask(const std::vector<uint8>& grey, int32 width, int32 height, float u, float v) {
    const float x  = std::clamp(u * width - 0.5f, 0.0f, width - 1.0f);
    const float y  = std::clamp(v * height - 0.5f, 0.0f, height - 1.0f);
    const int32 x0 = static_cast<int32>(x);
    const int32 y0 = static_cast<int32>(y);
    const int32 x1 = std::min(x0 + 1, width - 1);
    const int32 y1 = std::min(y0 + 1, height - 1);
    const float fx = x - x0;
    const float fy = y - y0;
    const float a  = grey[y0 * width + x0] * (1.0f - fx) + grey[y0 * width + x1] * fx;
    const float b  = grey[y1 * width + x0] * (1.0f - fx) + grey[y1 * width + x1] * fx;
    return (a * (1.0f - fy) + b * fy) / 255.0f;
}

// Серый PNG маски в массив яркостей; false - маски нет или она не читается
bool LoadGrey(const MaskSource& source, std::vector<uint8>& grey, int32& width, int32& height) {
    std::vector<uint8> fileBytes;
    const uint8* data = nullptr;
    size_t size       = 0;
    if (source.embedded) {
        data = source.embedded->mData;
        size = source.embedded->mSize;
    } else {
        fileBytes = ReadFileBytes(source.path);
        data      = fileBytes.data();
        size      = fileBytes.size();
    }
    SDL_Surface* const loaded = size > 0 ? SDL_LoadPNG_IO(SDL_IOFromConstMem(data, size), true) : nullptr;
    if (!loaded) {
        return false;
    }
    // Три байта на пиксель в порядке R, G, B: серая маска читается из красного
    SDL_Surface* const mask = SDL_ConvertSurface(loaded, SDL_PIXELFORMAT_RGB24);
    SDL_DestroySurface(loaded);
    if (!mask) {
        return false;
    }
    width  = mask->w;
    height = mask->h;
    grey.resize(static_cast<size_t>(width) * height);
    for (int32 y = 0; y < height; ++y) {
        const uint8* const row = static_cast<const uint8*>(mask->pixels) + y * mask->pitch;
        for (int32 x = 0; x < width; ++x) {
            grey[y * width + x] = row[3 * x];
        }
    }
    SDL_DestroySurface(mask);
    return true;
}

// Среднее яркости в окне (2 * kBoxRadius + 1) в каждую сторону, у края окно обрезается. Окно разделимо: сначала
// суммы по строкам, затем по столбцам - 2 * (2 * kBoxRadius + 1) чтений на пиксель вместо квадрата
std::vector<float> BoxMean(const std::vector<float>& luma, int32 width, int32 height) {
    std::vector<double> rows(luma.size());
    for (int32 y = 0; y < height; ++y) {
        for (int32 x = 0; x < width; ++x) {
            double sum = 0.0;
            for (int32 sx = std::max(x - kBoxRadius, 0); sx <= std::min(x + kBoxRadius, width - 1); ++sx) {
                sum += luma[y * width + sx];
            }
            rows[y * width + x] = sum;
        }
    }
    std::vector<float> mean(luma.size());
    for (int32 y = 0; y < height; ++y) {
        const int32 y0 = std::max(y - kBoxRadius, 0);
        const int32 y1 = std::min(y + kBoxRadius, height - 1);
        for (int32 x = 0; x < width; ++x) {
            double sum = 0.0;
            for (int32 sy = y0; sy <= y1; ++sy) {
                sum += rows[sy * width + x];
            }
            const int32 count   = (std::min(x + kBoxRadius, width - 1) - std::max(x - kBoxRadius, 0) + 1) * (y1 - y0 + 1);
            mean[y * width + x] = static_cast<float>(sum / count);
        }
    }
    return mean;
}

// Текстура света из масок циферблата (dial) и стрелок (needle), любая из них может быть nullptr
// pixelsPending - у текстуры ещё нет пикселей: результат (nullptr) окончательным не считается
RenderSurface* Build(const Texture& texture, const MaskSource* dial, const MaskSource* needle, bool& pixelsPending) {
    std::vector<uint8> grey(1, 0);
    std::vector<uint8> needleGrey(1, 0);
    int32 maskWidth    = 1;
    int32 maskHeight   = 1;
    int32 needleWidth  = 1;
    int32 needleHeight = 1;
    // Нечитаемая маска (битый файл мода) - одна запись в журнал: результат запоминается и сборка не повторяется
    for (const MaskSource* const mask : {dial, needle}) {
        std::vector<uint8>& target = mask == dial ? grey : needleGrey;
        int32& width               = mask == dial ? maskWidth : needleWidth;
        int32& height              = mask == dial ? maskHeight : needleHeight;
        if (mask && !LoadGrey(*mask, target, width, height)) {
            const std::string message = "Маска подсветки приборов не читается: " + (mask->embedded ? std::string(mask->embedded->mName) : mask->path);
            WriteDebugWarning(message.c_str(), 0);
            return nullptr;
        }
    }
    std::vector<uint32> source;
    uint32 sourceWidth    = 0;
    uint32 sourceHeight   = 0;
    RenderSurface* result = nullptr;
    if (texture.mDDSurface && gSurfaces.ReadPixels(texture.mDDSurface, source, sourceWidth, sourceHeight) && sourceWidth > 0 && sourceHeight > 0) {
        // Свет считается в размере маски, чтобы рисовать можно было крупнее текстуры
        const uint32 width  = std::max<uint32>({static_cast<uint32>(maskWidth), static_cast<uint32>(needleWidth), sourceWidth});
        const uint32 height = std::max<uint32>({static_cast<uint32>(maskHeight), static_cast<uint32>(needleHeight), sourceHeight});
        // Печать - то, что светлее поля вокруг: поле оценивается средней яркостью окна (9 x 9 пикселей текстуры),
        // вес плавно растёт с превышением, края штрихов остаются пропорционально тусклее ядра
        std::vector<float> weight(static_cast<size_t>(sourceWidth) * sourceHeight);
        {
            std::vector<float> luma(weight.size());
            for (size_t i = 0; i < luma.size(); ++i) {
                const uint32 p = source[i];
                luma[i]        = (0.299f * ((p >> 16) & 0xFF) + 0.587f * ((p >> 8) & 0xFF) + 0.114f * (p & 0xFF)) / 255.0f;
            }
            const std::vector<float> fieldMean = BoxMean(luma, static_cast<int32>(sourceWidth), static_cast<int32>(sourceHeight));
            for (size_t i = 0; i < luma.size(); ++i) {
                const float field    = fieldMean[i];
                const float contrast = luma[i] - field;
                float t              = std::clamp((contrast - kPrintMin) / (kPrintFull - kPrintMin), 0.0f, 1.0f);
                // Круче к ядру штриха: тусклая кайма сглаженного края остаётся тусклой, глиф не расплывается
                t = t * std::sqrt(t);
                // На светлом поле печать тёмная и так читается: поле не заливается светом
                const float light = std::clamp((field - kLightFieldFrom) / (kLightFieldTo - kLightFieldFrom), 0.0f, 1.0f);
                weight[i]         = t * (1.0f - light * light * (3.0f - 2.0f * light));
            }
        }
        std::vector<uint32> pixels(static_cast<size_t>(width) * height);
        for (uint32 y = 0; y < height; ++y) {
            for (uint32 x = 0; x < width; ++x) {
                const float u      = (x + 0.5f) / width;
                const float v      = (y + 0.5f) / height;
                const float m      = SampleMask(grey, maskWidth, maskHeight, u, v);
                const float needle = SampleMask(needleGrey, needleWidth, needleHeight, u, v);
                const float sx     = std::clamp(u * sourceWidth - 0.5f, 0.0f, sourceWidth - 1.0f);
                const float sy     = std::clamp(v * sourceHeight - 0.5f, 0.0f, sourceHeight - 1.0f);
                const uint32 x0    = static_cast<uint32>(sx);
                const uint32 y0    = static_cast<uint32>(sy);
                const uint32 x1    = std::min(x0 + 1, sourceWidth - 1);
                const uint32 y1    = std::min(y0 + 1, sourceHeight - 1);
                const float fx     = sx - x0;
                const float fy     = sy - y0;
                const float wa     = weight[y0 * sourceWidth + x0] * (1.0f - fx) + weight[y0 * sourceWidth + x1] * fx;
                const float wb     = weight[y1 * sourceWidth + x0] * (1.0f - fx) + weight[y1 * sourceWidth + x1] * fx;
                const float w      = needle > 0.0f ? needle : (wa * (1.0f - fy) + wb * fy) * m;
                uint32 channel[3] {};
                for (int32 c = 0; c < 3; ++c) {
                    const int32 shift = 16 - 8 * c;
                    const float a     = ((source[y0 * sourceWidth + x0] >> shift) & 0xFF) * (1.0f - fx) + ((source[y0 * sourceWidth + x1] >> shift) & 0xFF) * fx;
                    const float b     = ((source[y1 * sourceWidth + x0] >> shift) & 0xFF) * (1.0f - fx) + ((source[y1 * sourceWidth + x1] >> shift) & 0xFF) * fx;
                    channel[c]        = static_cast<uint32>(std::lround((a * (1.0f - fy) + b * fy) * w));
                }
                // Альфа: область циферблата - нижняя половина (0..127), стрелка - верхняя (128..255)
                const uint32 alpha    = needle > 0.0f ? 128 + static_cast<uint32>(std::lround(needle * 127.0f)) : static_cast<uint32>(std::lround(m * 127.0f));
                pixels[y * width + x] = alpha << 24 | channel[0] << 16 | channel[1] << 8 | channel[2];
            }
        }
        result = gSurfaces.CreateArgbSurface(width, height, pixels.data());
    } else {
        pixelsPending = true;
    }
    return result;
}

} // namespace

RenderSurface* DialMaskSurface(const Texture& texture) {
    // Подсветка выключена - масок не ищем и света не строим
    if (!gGraphicsQuality.dashBacklight) {
        return nullptr;
    }
    const std::string_view name = BaseName(texture.mName);
    auto& cache                 = Cache();
    const auto cached           = cache.find(name);
    if (cached != cache.end()) {
        return cached->second;
    }
    RenderSurface* surface = nullptr;
    bool pixelsPending     = false;
    const auto& files      = MaskFiles();
    const auto dial        = files.find(name);
    const auto needle      = files.find(std::string(name) + kNeedleSuffix);
    if (dial != files.end() || needle != files.end()) {
        surface = Build(texture, dial != files.end() ? &dial->second : nullptr, needle != files.end() ? &needle->second : nullptr, pixelsPending);
    }
    // Пока пиксели текстуры не загружены, отказ не запоминается: следующая сборка материала попробует снова
    if (!pixelsPending) {
        cache[LowerName(name)] = surface;
    }
    return surface;
}

void ResetDialMasks() {
    for (const auto& entry : Cache()) {
        if (entry.second) {
            gSurfaces.ReleaseSurface(entry.second);
        }
    }
    Cache().clear();
}

} // namespace scene3d
