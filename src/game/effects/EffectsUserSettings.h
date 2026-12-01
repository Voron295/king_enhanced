#pragma once
#include "core/config/Section.h"

// Эффекты: группа effects файла config/settings.json
struct EffectsUserSettings : config::Section<EffectsUserSettings, config::Scope::User> {
    // Шины дымят, когда колесо скользит по асфальту: занос, буксование, блокировка; выключено -
    // пар оригинала у передних колёс при нажатом на ходу тормозе
    CONFIG_FIELD(bool, tyreSmoke, true, {.label = "Дым из-под шин при заносе и буксовании", .tooltip = "Шины дымят, когда колесо скользит по асфальту: в заносе, при развороте на месте, при пробуксовке и блокировке. Выключено - как в оригинале: дым только у передних колёс при нажатом на ходу тормозе, скользят они или нет"})
};

extern EffectsUserSettings& gEffectsUserSettings;
