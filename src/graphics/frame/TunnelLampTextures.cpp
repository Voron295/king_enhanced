#include "graphics/frame/TunnelLampTextures.h"

#include "graphics/Texture.h"

#include <cctype>
#include <cstring>
#include <iterator>

namespace {

// Две люминесцентные панели и плафон на стене (тоннели dr и db, полосы ламп ac)
constexpr TunnelLampUv kTunnelUpLamps[] = {{0.570f, 0.181f}, {0.570f, 0.839f}, {0.88f, 0.45f}};
// Круглая лампа под потолком (подземный переход bf)
constexpr TunnelLampUv kCeilingLamps[] = {{0.49f, 0.49f}};
// Восемь круглых ламп под потолком (подземные переходы bg)
constexpr TunnelLampUv kCeiling1Lamps[] = {{0.37f, 0.11f}, {0.62f, 0.11f}, {0.37f, 0.36f}, {0.62f, 0.36f}, {0.37f, 0.61f}, {0.62f, 0.61f}, {0.37f, 0.86f}, {0.62f, 0.86f}};

const TunnelLampTexture kTunnelLampTextures[] = {
    {"txr\\tun_up.txr", kTunnelUpLamps},
    {"..\\txr\\tunceil.txr", kCeilingLamps},
    {"..\\txr\\tunceil1.txr", kCeiling1Lamps},
};

// Самое длинное имя текстуры, которое сравнивается с таблицей
constexpr size_t kMaxNameLength = 63;
// Текстура не из таблицы
constexpr int8 kNotTunnelLamp = -1;

} // namespace

const TunnelLampTexture* FindTunnelLampTexture(const Texture* texture) {
    if (!texture || !texture->mName) {
        return nullptr;
    }
    int8 index = texture->mTunnelLamp.load(std::memory_order_relaxed);
    if (index == Texture::kTunnelLampUnknown) {
        char name[kMaxNameLength + 1];
        size_t length = 0;
        for (const char* c = texture->mName; *c && length < kMaxNameLength; ++c) {
            name[length++] = *c == '/' ? '\\' : static_cast<char>(std::tolower(static_cast<unsigned char>(*c)));
        }
        name[length] = '\0';
        index        = kNotTunnelLamp;
        for (size_t i = 0; i < std::size(kTunnelLampTextures); ++i) {
            if (strcmp(name, kTunnelLampTextures[i].mName) == 0) {
                index = static_cast<int8>(i);
            }
        }
        texture->mTunnelLamp.store(index, std::memory_order_relaxed);
    }
    return index >= 0 ? &kTunnelLampTextures[index] : nullptr;
}
