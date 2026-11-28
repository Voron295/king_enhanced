#pragma once
#include "core/IntTypes.h"
#include "core/config/Field.h"
#include "graphics/frame/QualityPresets.h"
#include "third_party/imgui/imgui.h"

#include <cstdio>
#include <string>

// Кнопки уровня игрока и группы наборов всех уровней раздела s с подписями полей
// наборов; набор уровня игрока помечен и раскрывается при смене уровня. apply(quality)
// ставит уровень игрока, hint - подсказка кнопок; drawPreset(preset) рисует набор,
// true - правка. true - что-то изменено
template <class Settings, class UserSettings, class Apply, class DrawPreset>
bool DrawQualityPresets(Settings& s, const UserSettings& user, const char* hint, Apply apply, DrawPreset drawPreset) {
    using Quality = typename UserSettings::Quality;
    // Уровень, набор которого раскрыт при последней смене уровня
    static int32 sOpenedLevel = -1;
    const auto presets        = QualityPresets(s);
    bool changed              = false;
    ImGui::SeparatorText("Наборы качества");
    ImGui::Text("Качество:");
    const std::string where = user.KeyPath(user.quality);
    for (size_t i = 0; i < presets.size(); ++i) {
        const auto quality = static_cast<Quality>(i);
        ImGui::SameLine();
        if (ImGui::Button(Settings::FindField(s, *presets[i])->GetLabel())) {
            apply(quality);
            changed = true;
        }
        ImGui::SetItemTooltip("%s\n(%s=%s)", hint, where.c_str(), UserSettings::QualityName(quality));
    }
    const Quality current = user.quality;
    for (size_t i = 0; i < presets.size(); ++i) {
        const auto quality         = static_cast<Quality>(i);
        const bool active          = quality == current;
        const config::Field* field = Settings::FindField(s, *presets[i]);
        if (active && sOpenedLevel != static_cast<int32>(i)) {
            ImGui::SetNextItemOpen(true);
            sOpenedLevel = static_cast<int32>(i);
        }
        char label[64];
        std::snprintf(label, sizeof(label), "%s%s###%s", field->GetLabel(), active ? " (текущий)" : "", UserSettings::QualityName(quality));
        const bool open           = ImGui::TreeNode(label);
        const char* const tooltip = field->GetMeta().tooltip;
        ImGui::SetItemTooltip("%s\n(%s)", tooltip ? tooltip : "", s.KeyPath(*presets[i]).c_str());
        if (open) {
            changed |= drawPreset(*presets[i]);
            ImGui::TreePop();
        }
    }
    return changed;
}
