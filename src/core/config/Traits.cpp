#include "core/config/Traits.h"

#include "core/Log.h"
#include "third_party/imgui/imgui.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>

namespace config {

namespace {

bool IsInteger(NumberKind kind) {
    return kind != NumberKind::Float && kind != NumberKind::Double;
}

ImGuiDataType DataType(NumberKind kind) {
    switch (kind) {
        case NumberKind::Int8:
            return ImGuiDataType_S8;
        case NumberKind::UInt8:
            return ImGuiDataType_U8;
        case NumberKind::Int16:
            return ImGuiDataType_S16;
        case NumberKind::UInt16:
            return ImGuiDataType_U16;
        case NumberKind::Int32:
            return ImGuiDataType_S32;
        case NumberKind::UInt32:
            return ImGuiDataType_U32;
        case NumberKind::Int64:
            return ImGuiDataType_S64;
        case NumberKind::UInt64:
            return ImGuiDataType_U64;
        case NumberKind::Float:
            return ImGuiDataType_Float;
        case NumberKind::Double:
            return ImGuiDataType_Double;
    }
    return ImGuiDataType_S32;
}

// Пределы самого типа
void KindLimits(NumberKind kind, double& low, double& high) {
    switch (kind) {
        case NumberKind::Int8:
            low  = std::numeric_limits<int8>::min();
            high = std::numeric_limits<int8>::max();
            return;
        case NumberKind::UInt8:
            low  = 0.0;
            high = std::numeric_limits<uint8>::max();
            return;
        case NumberKind::Int16:
            low  = std::numeric_limits<int16>::min();
            high = std::numeric_limits<int16>::max();
            return;
        case NumberKind::UInt16:
            low  = 0.0;
            high = std::numeric_limits<uint16>::max();
            return;
        case NumberKind::Int32:
            low  = std::numeric_limits<int32>::min();
            high = std::numeric_limits<int32>::max();
            return;
        case NumberKind::UInt32:
            low  = 0.0;
            high = std::numeric_limits<uint32>::max();
            return;
        case NumberKind::Int64:
            low  = static_cast<double>(std::numeric_limits<int64>::min());
            high = static_cast<double>(std::numeric_limits<int64>::max());
            return;
        case NumberKind::UInt64:
            // Файл хранит целые как int64
            low  = 0.0;
            high = static_cast<double>(std::numeric_limits<int64>::max());
            return;
        case NumberKind::Float:
            low  = -std::numeric_limits<float>::max();
            high = std::numeric_limits<float>::max();
            return;
        case NumberKind::Double:
            low  = -std::numeric_limits<double>::max();
            high = std::numeric_limits<double>::max();
            return;
    }
}

double ReadNumber(const void* value, NumberKind kind) {
    switch (kind) {
        case NumberKind::Int8:
            return *static_cast<const int8*>(value);
        case NumberKind::UInt8:
            return *static_cast<const uint8*>(value);
        case NumberKind::Int16:
            return *static_cast<const int16*>(value);
        case NumberKind::UInt16:
            return *static_cast<const uint16*>(value);
        case NumberKind::Int32:
            return *static_cast<const int32*>(value);
        case NumberKind::UInt32:
            return *static_cast<const uint32*>(value);
        case NumberKind::Int64:
            return static_cast<double>(*static_cast<const int64*>(value));
        case NumberKind::UInt64:
            return static_cast<double>(*static_cast<const uint64*>(value));
        case NumberKind::Float:
            return *static_cast<const float*>(value);
        case NumberKind::Double:
            return *static_cast<const double*>(value);
    }
    return 0.0;
}

void WriteNumber(void* out, NumberKind kind, double value) {
    switch (kind) {
        case NumberKind::Int8:
            *static_cast<int8*>(out) = static_cast<int8>(value);
            return;
        case NumberKind::UInt8:
            *static_cast<uint8*>(out) = static_cast<uint8>(value);
            return;
        case NumberKind::Int16:
            *static_cast<int16*>(out) = static_cast<int16>(value);
            return;
        case NumberKind::UInt16:
            *static_cast<uint16*>(out) = static_cast<uint16>(value);
            return;
        case NumberKind::Int32:
            *static_cast<int32*>(out) = static_cast<int32>(value);
            return;
        case NumberKind::UInt32:
            *static_cast<uint32*>(out) = static_cast<uint32>(value);
            return;
        case NumberKind::Int64:
            *static_cast<int64*>(out) = static_cast<int64>(value);
            return;
        case NumberKind::UInt64:
            *static_cast<uint64*>(out) = static_cast<uint64>(value);
            return;
        case NumberKind::Float:
            *static_cast<float*>(out) = static_cast<float>(value);
            return;
        case NumberKind::Double:
            *static_cast<double*>(out) = value;
            return;
    }
}

// Кратчайшая десятичная запись, которая читается обратно в тот же float: в файле
// 0.93, а не 0.9300000071525574
double FloatForFile(float value) {
    char text[32];
    for (int32 digits = 1; digits <= 9; ++digits) {
        std::snprintf(text, sizeof(text), "%.*g", digits, static_cast<double>(value));
        if (std::strtof(text, nullptr) == value) {
            break;
        }
    }
    return std::strtod(text, nullptr);
}

std::string FormatNumber(double value) {
    char text[32];
    std::snprintf(text, sizeof(text), "%g", value);
    return text;
}

std::string Where(const Context& context) {
    return context.path.empty() ? context.file : context.file + ": " + context.path;
}

void Tooltip(const Meta& meta, const Context& context) {
    const std::string where = Where(context);
    if (meta.tooltip) {
        ImGui::SetItemTooltip("%s\n(%s)", meta.tooltip, where.c_str());
    } else {
        ImGui::SetItemTooltip("%s", where.c_str());
    }
}

void ItemWidth(const Meta& meta) {
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * meta.width);
}

// Края ползунка: свои края Meta, иначе допустимый диапазон; false - ползунка нет
bool SliderRange(const Meta& meta, double& low, double& high) {
    low  = std::isnan(meta.sliderMin) ? meta.min : meta.sliderMin;
    high = std::isnan(meta.sliderMax) ? meta.max : meta.sliderMax;
    return std::isfinite(low) && std::isfinite(high) && low < high;
}

} // namespace

Context Context::Quiet() const {
    Context quiet = *this;
    quiet.log     = false;
    return quiet;
}

Context Context::Child(std::string_view key) const {
    Context child = *this;
    child.path    = path.empty() ? std::string(key) : path + "." + std::string(key);
    return child;
}

Context Context::Element(size_t index) const {
    Context child = *this;
    child.path    = path + "[" + std::to_string(index) + "]";
    return child;
}

bool ParseBool(const Value& value, bool& out, std::string& error) {
    if (!value.IsBool()) {
        error = "ожидается true или false";
        return false;
    }
    out = value.AsBool();
    return true;
}

constexpr double kInt64End = 9223372036854775808.0;

bool ParseNumber(const Value& value, void* out, NumberKind kind, const Meta& meta, std::string& error) {
    if (!value.IsNumber()) {
        error = "ожидается число";
        return false;
    }
    const double number = value.AsReal();
    if (!std::isfinite(number)) {
        error = "ожидается конечное число";
        return false;
    }
    if (IsInteger(kind) && !value.IsInteger() && number != std::floor(number)) {
        error = "ожидается целое";
        return false;
    }
    double low  = 0.0;
    double high = 0.0;
    KindLimits(kind, low, high);
    low  = std::max(low, meta.min);
    high = std::min(high, meta.max);
    // Граница int64 в double - ровно 2^63, а это значение в int64 уже не входит
    const bool wide = kind == NumberKind::Int64 || kind == NumberKind::UInt64;
    if (number < low || number > high || (wide && number >= kInt64End)) {
        error = "значение " + FormatNumber(number) + " вне диапазона [" + FormatNumber(low) + ", " + FormatNumber(high) + "]";
        return false;
    }
    if (kind == NumberKind::Int64 && value.IsInteger()) {
        *static_cast<int64*>(out) = value.AsInteger();
    } else if (kind == NumberKind::UInt64 && value.IsInteger()) {
        *static_cast<uint64*>(out) = static_cast<uint64>(value.AsInteger());
    } else {
        WriteNumber(out, kind, number);
    }
    return true;
}

void StoreNumber(Value& slot, const void* value, NumberKind kind) {
    switch (kind) {
        case NumberKind::Float:
            slot = Value(FloatForFile(*static_cast<const float*>(value)));
            return;
        case NumberKind::Double:
            slot = Value(*static_cast<const double*>(value));
            return;
        case NumberKind::Int64:
            slot = Value(*static_cast<const int64*>(value));
            return;
        case NumberKind::UInt64:
            slot = Value(static_cast<int64>(std::min<uint64>(*static_cast<const uint64*>(value), std::numeric_limits<int64>::max())));
            return;
        default:
            slot = Value(static_cast<int64>(ReadNumber(value, kind)));
            return;
    }
}

bool ParseString(const Value& value, std::string& out, std::string& error) {
    if (!value.IsString()) {
        error = "ожидается строка";
        return false;
    }
    out = value.AsString();
    return true;
}

bool ParseEnum(const Value& value, int64& out, const Meta& meta, std::string& error) {
    if (meta.names.empty()) {
        if (!value.IsInteger()) {
            error = "ожидается целое";
            return false;
        }
        out = value.AsInteger();
        return true;
    }
    if (value.IsString()) {
        for (size_t i = 0; i < meta.names.size(); ++i) {
            if (value.AsString() == meta.names[i]) {
                out = static_cast<int64>(i);
                return true;
            }
        }
    }
    error = "ожидается одно из:";
    for (const char* name : meta.names) {
        error += std::string(" \"") + name + "\"";
    }
    return false;
}

void StoreEnum(Value& slot, int64 value, const Meta& meta) {
    if (value >= 0 && static_cast<size_t>(value) < meta.names.size()) {
        slot = Value(meta.names[static_cast<size_t>(value)]);
    } else {
        slot = Value(value);
    }
}

bool CheckArray(const Value& value, size_t count, std::string& error) {
    if (!value.IsArray() || value.Size() != count) {
        error = "ожидается массив из " + std::to_string(count) + " элементов";
        return false;
    }
    return true;
}

void LogParseError(const Context& context, const std::string& error) {
    if (context.log) {
        DebugLog("Config: %s: %s, взято умолчание", Where(context).c_str(), error.c_str());
    }
}

bool DrawBool(const char* label, bool& value, const Meta& meta, const Context& context) {
    const bool changed = ImGui::Checkbox(label, &value);
    Tooltip(meta, context);
    return changed;
}

bool DrawNumber(const char* label, void* value, NumberKind kind, const Meta& meta, const Context& context) {
    const ImGuiDataType type = DataType(kind);
    const char* const format = meta.format ? meta.format : (kind == NumberKind::Float || kind == NumberKind::Double ? "%.3f" : nullptr);
    uint64 lowBuffer         = 0;
    uint64 highBuffer        = 0;
    double low               = 0.0;
    double high              = 0.0;
    const bool range         = SliderRange(meta, low, high);
    if (range) {
        WriteNumber(&lowBuffer, kind, low);
        WriteNumber(&highBuffer, kind, high);
    }
    ItemWidth(meta);
    bool changed = false;
    if (range && (meta.ui == Ui::Auto || meta.ui == Ui::Slider || meta.ui == Ui::Log)) {
        const ImGuiSliderFlags flags = ImGuiSliderFlags_AlwaysClamp | (meta.ui == Ui::Log ? ImGuiSliderFlags_Logarithmic : 0);
        changed                      = ImGui::SliderScalar(label, type, value, &lowBuffer, &highBuffer, format, flags);
    } else if (meta.ui == Ui::Drag) {
        const float speed = IsInteger(kind) ? 0.2f : 0.01f;
        changed           = ImGui::DragScalar(label, type, value, speed, range ? &lowBuffer : nullptr, range ? &highBuffer : nullptr, format, range ? ImGuiSliderFlags_AlwaysClamp : 0);
    } else {
        changed = ImGui::InputScalar(label, type, value, nullptr, nullptr, format);
        if (changed && std::isfinite(meta.min) && ReadNumber(value, kind) < meta.min) {
            WriteNumber(value, kind, meta.min);
        }
        if (changed && std::isfinite(meta.max) && ReadNumber(value, kind) > meta.max) {
            WriteNumber(value, kind, meta.max);
        }
    }
    Tooltip(meta, context);
    return changed;
}

bool DrawEnum(const char* label, int64& value, const Meta& meta, const Context& context) {
    if (meta.names.empty()) {
        ItemWidth(meta);
        const bool changed = ImGui::InputScalar(label, ImGuiDataType_S64, &value);
        Tooltip(meta, context);
        return changed;
    }
    bool changed = false;
    if (meta.ui == Ui::Radio) {
        ImGui::TextUnformatted(label);
        Tooltip(meta, context);
        for (size_t i = 0; i < meta.names.size(); ++i) {
            ImGui::SameLine();
            if (ImGui::RadioButton(meta.names[i], value == static_cast<int64>(i))) {
                value   = static_cast<int64>(i);
                changed = true;
            }
            Tooltip(meta, context);
        }
        return changed;
    }
    const bool known          = value >= 0 && static_cast<size_t>(value) < meta.names.size();
    const char* const preview = known ? meta.names[static_cast<size_t>(value)] : "?";
    ItemWidth(meta);
    if (ImGui::BeginCombo(label, preview)) {
        for (size_t i = 0; i < meta.names.size(); ++i) {
            if (ImGui::Selectable(meta.names[i], value == static_cast<int64>(i))) {
                value   = static_cast<int64>(i);
                changed = true;
            }
        }
        ImGui::EndCombo();
    }
    Tooltip(meta, context);
    return changed;
}

bool DrawString(const char* label, std::string& value, const Meta& meta, const Context& context) {
    char buffer[256];
    std::snprintf(buffer, sizeof(buffer), "%s", value.c_str());
    ItemWidth(meta);
    const bool changed = ImGui::InputText(label, buffer, sizeof(buffer));
    if (changed) {
        value = buffer;
    }
    Tooltip(meta, context);
    return changed;
}

bool DrawFloats(const char* label, float* values, int32 count, const Meta& meta, const Context& context) {
    ItemWidth(meta);
    bool changed = false;
    if (meta.ui == Ui::Color && count == 3) {
        changed = ImGui::ColorEdit3(label, values, ImGuiColorEditFlags_Float);
    } else {
        const char* const format = meta.format ? meta.format : "%.3f";
        double low               = 0.0;
        double high              = 0.0;
        const bool range         = SliderRange(meta, low, high);
        const float lowValue     = static_cast<float>(low);
        const float highValue    = static_cast<float>(high);
        if (range && (meta.ui == Ui::Auto || meta.ui == Ui::Slider || meta.ui == Ui::Log)) {
            const ImGuiSliderFlags flags = ImGuiSliderFlags_AlwaysClamp | (meta.ui == Ui::Log ? ImGuiSliderFlags_Logarithmic : 0);
            changed                      = ImGui::SliderScalarN(label, ImGuiDataType_Float, values, count, &lowValue, &highValue, format, flags);
        } else if (meta.ui == Ui::Drag) {
            changed = ImGui::DragScalarN(label, ImGuiDataType_Float, values, count, 0.01f, range ? &lowValue : nullptr, range ? &highValue : nullptr, format, range ? ImGuiSliderFlags_AlwaysClamp : 0);
        } else {
            changed = ImGui::InputScalarN(label, ImGuiDataType_Float, values, count, nullptr, nullptr, format);
        }
        if (changed) {
            for (int32 i = 0; i < count; ++i) {
                values[i] = static_cast<float>(std::clamp(static_cast<double>(values[i]), meta.min, meta.max));
            }
        }
    }
    Tooltip(meta, context);
    return changed;
}

bool BeginGroup(const char* label, const Meta& meta, const Context& context) {
    const bool open = ImGui::TreeNode(label);
    Tooltip(meta, context);
    return open;
}

void EndGroup() {
    ImGui::TreePop();
}

void PushItemId(const char* id) {
    ImGui::PushID(id);
}

void PushItemId(int32 id) {
    ImGui::PushID(id);
}

void PopItemId() {
    ImGui::PopID();
}

bool Traits<Vector3>::Parse(const Value& value, Vector3& out, const Meta& meta, const Context& context, std::string& error) {
    std::array<float, 3> parsed {out.x, out.y, out.z};
    if (!Traits<std::array<float, 3>>::Parse(value, parsed, meta, context, error)) {
        return false;
    }
    out = Vector3 {parsed[0], parsed[1], parsed[2]};
    return true;
}

void Traits<Vector3>::Store(Value& slot, const Vector3& value, const Vector3*, const Meta& meta) {
    const std::array<float, 3> values {value.x, value.y, value.z};
    Traits<std::array<float, 3>>::Store(slot, values, nullptr, meta);
}

bool Traits<Vector3>::Draw(const char* label, Vector3& value, const Meta& meta, const Context& context) {
    float values[3] = {value.x, value.y, value.z};
    if (!DrawFloats(label, values, 3, meta, context)) {
        return false;
    }
    value = Vector3 {values[0], values[1], values[2]};
    return true;
}

} // namespace config
