#include "EffectSettings.h"

#include "ui/menu/MenuGraphics.h"

namespace {

// Гейт включается, только если оба слайдера строго выше своих порогов; NaN даёт ноль
float Gate(double quality, double qualityMin, double detail, double detailMin) {
    return (quality > qualityMin && detail > detailMin) ? 1.0f : 0.0f;
}

} // namespace

// 0x4B9300 - разложить два слайдера графики в 23 слота настроек эффектов
void DecodeGraphicsEffectFlags() {
    // Слайдеры знаковые int16; произведение не округляется до float, иначе сравнения
    // сдвинулись бы на границах порогов
    const double quality = static_cast<double>(gMenuGraphics->GetGraphicsQuality()) * 0.01f;
    const double detail  = static_cast<double>(gMenuGraphics->GetDetailLevel()) * 0.01f;

    // Пороги - float-литералы: сравнение идёт с float-значением порога

    gSparksEnabled      = Gate(quality, 0.0f, detail, 0.0f);
    gSparks2Enabled     = Gate(quality, 0.0f, detail, 0.0f);
    gCrashDebrisEnabled = Gate(quality, 0.0f, detail, 0.0f);
    gWindLeavesEnabled  = Gate(quality, 0.2f, detail, 0.8f);
    gWindDustEnabled    = Gate(quality, 0.2f, detail, 0.8f);

    gDamageSmokeDensity = static_cast<float>(quality);

    gUnusedGate696054    = Gate(quality, 0.0f, detail, 0.2f);
    gExhaustVaporEnabled = Gate(quality, 0.0f, detail, 0.2f);
    gWheelDustEnabled    = Gate(quality, 0.2f, detail, 0.8f);

    // Единственная шкала от второго слайдера
    gShadowDetail = static_cast<float>(detail);

    gSmokePlumeEnabled        = Gate(quality, 0.2f, detail, 0.5f);
    gUnusedGate696070         = Gate(quality, 0.2f, detail, 0.8f);
    gWheelSprayEnabled        = Gate(quality, 0.2f, detail, 0.5f);
    gRainEnabled              = Gate(quality, 0.5f, detail, 0.5f);
    gSnowEnabled              = Gate(quality, 0.5f, detail, 0.5f);
    gDropsEnabled             = Gate(quality, 0.5f, detail, 0.2f);
    gWetRoadReflectionEnabled = Gate(quality, 0.5f, detail, 0.5f);
    gUnusedGate696090         = Gate(quality, 0.2f, detail, 0.2f);
    gRemoteHeadlightsEnabled  = Gate(quality, 0.5f, detail, 0.5f);

    gExplosionSmokeDensity = static_cast<float>(quality);
    gBlastSmokeDensity     = static_cast<float>(quality);
    gFireSmokeDensity      = static_cast<float>(quality);

    // Константа, от слайдеров не зависит
    gUnusedConst696078 = 1.0f;
}
