#pragma once
#include "core/config/Meta.h"
#include "core/config/Value.h"
#include "math/Vector3.h"

#include <array>
#include <string>
#include <string_view>
#include <type_traits>

namespace config {

// Файл ("config/dev/shadows.json") и путь поля в нём ("cascadeSplits[1]") для журнала и
// подсказок; log - писать ошибки разбора в журнал
struct Context {
    std::string file;
    std::string path;
    bool log {true};

    Context Quiet() const;

    Context Child(std::string_view key) const;
    Context Element(size_t index) const;
};

// Тип поля настроек. Специализация задаёт:
//   static bool Parse(const Value&, T& out, const Meta&, const Context&, std::string& error) -
//     значение файла в out; при ошибке out не меняется;
//   static void Store(Value& slot, const T&, const T* base, const Meta&) - значение в файл;
//     base - значение отсчёта для вложенных разделов, nullptr - писать всё;
//   static bool Equal(const T&, const T&);
//   static bool Draw(const char* label, T&, const Meta&, const Context&) - элемент панели,
//     true - значение изменено
template <class T, class Enable = void>
struct Traits;

enum class NumberKind : uint8 {
    Int8,
    UInt8,
    Int16,
    UInt16,
    Int32,
    UInt32,
    Int64,
    UInt64,
    Float,
    Double,
};

template <class T>
constexpr NumberKind NumberKindOf() {
    if constexpr (std::is_same_v<T, float>) {
        return NumberKind::Float;
    } else if constexpr (std::is_same_v<T, double>) {
        return NumberKind::Double;
    } else if constexpr (sizeof(T) == 1) {
        return std::is_signed_v<T> ? NumberKind::Int8 : NumberKind::UInt8;
    } else if constexpr (sizeof(T) == 2) {
        return std::is_signed_v<T> ? NumberKind::Int16 : NumberKind::UInt16;
    } else if constexpr (sizeof(T) == 4) {
        return std::is_signed_v<T> ? NumberKind::Int32 : NumberKind::UInt32;
    } else {
        return std::is_signed_v<T> ? NumberKind::Int64 : NumberKind::UInt64;
    }
}

bool ParseBool(const Value& value, bool& out, std::string& error);
bool ParseNumber(const Value& value, void* out, NumberKind kind, const Meta& meta, std::string& error);
void StoreNumber(Value& slot, const void* value, NumberKind kind);
bool ParseString(const Value& value, std::string& out, std::string& error);
// Имя из meta.names - индекс значения перечисления
bool ParseEnum(const Value& value, int64& out, const Meta& meta, std::string& error);
void StoreEnum(Value& slot, int64 value, const Meta& meta);
// Массив ровно из count элементов
bool CheckArray(const Value& value, size_t count, std::string& error);
void LogParseError(const Context& context, const std::string& error);

bool DrawBool(const char* label, bool& value, const Meta& meta, const Context& context);
bool DrawNumber(const char* label, void* value, NumberKind kind, const Meta& meta, const Context& context);
bool DrawEnum(const char* label, int64& value, const Meta& meta, const Context& context);
bool DrawString(const char* label, std::string& value, const Meta& meta, const Context& context);
bool DrawFloats(const char* label, float* values, int32 count, const Meta& meta, const Context& context);
// Раскрывающаяся группа: вложенный раздел или массив по элементам
bool BeginGroup(const char* label, const Meta& meta, const Context& context);
void EndGroup();
void PushItemId(const char* id);
void PushItemId(int32 id);
void PopItemId();

template <>
struct Traits<bool> {
    static bool Parse(const Value& value, bool& out, const Meta&, const Context&, std::string& error) { return ParseBool(value, out, error); }
    static void Store(Value& slot, const bool& value, const bool*, const Meta&) { slot = Value(value); }
    static bool Equal(const bool& a, const bool& b) { return a == b; }
    static bool Draw(const char* label, bool& value, const Meta& meta, const Context& context) { return DrawBool(label, value, meta, context); }
};

template <class T>
struct Traits<T, std::enable_if_t<std::is_arithmetic_v<T> && !std::is_same_v<T, bool>>> {
    static bool Parse(const Value& value, T& out, const Meta& meta, const Context&, std::string& error) { return ParseNumber(value, &out, NumberKindOf<T>(), meta, error); }
    static void Store(Value& slot, const T& value, const T*, const Meta&) { StoreNumber(slot, &value, NumberKindOf<T>()); }
    static bool Equal(const T& a, const T& b) { return a == b; }
    static bool Draw(const char* label, T& value, const Meta& meta, const Context& context) { return DrawNumber(label, &value, NumberKindOf<T>(), meta, context); }
};

// Перечисление с meta.names пишется именем, без имён - числом
template <class T>
struct Traits<T, std::enable_if_t<std::is_enum_v<T>>> {
    static bool Parse(const Value& value, T& out, const Meta& meta, const Context&, std::string& error) {
        int64 index = 0;
        if (!ParseEnum(value, index, meta, error)) {
            return false;
        }
        out = static_cast<T>(index);
        return true;
    }
    static void Store(Value& slot, const T& value, const T*, const Meta& meta) { StoreEnum(slot, static_cast<int64>(value), meta); }
    static bool Equal(const T& a, const T& b) { return a == b; }
    static bool Draw(const char* label, T& value, const Meta& meta, const Context& context) {
        int64 index = static_cast<int64>(value);
        if (!DrawEnum(label, index, meta, context)) {
            return false;
        }
        value = static_cast<T>(index);
        return true;
    }
};

template <>
struct Traits<std::string> {
    static bool Parse(const Value& value, std::string& out, const Meta&, const Context&, std::string& error) { return ParseString(value, out, error); }
    static void Store(Value& slot, const std::string& value, const std::string*, const Meta&) { slot = Value(value); }
    static bool Equal(const std::string& a, const std::string& b) { return a == b; }
    static bool Draw(const char* label, std::string& value, const Meta& meta, const Context& context) { return DrawString(label, value, meta, context); }
};

// Массив фиксированного размера - массив JSON; диапазон meta - у каждого элемента
template <class T, size_t N>
struct Traits<std::array<T, N>> {
    using Element = Traits<T>;

    static bool Parse(const Value& value, std::array<T, N>& out, const Meta& meta, const Context& context, std::string& error) {
        if (!CheckArray(value, N, error)) {
            return false;
        }
        std::array<T, N> parsed = out;
        for (size_t i = 0; i < N; ++i) {
            if (!Element::Parse(value.At(i), parsed[i], meta, context.Element(i), error)) {
                error = "[" + std::to_string(i) + "]: " + error;
                return false;
            }
        }
        out = parsed;
        return true;
    }
    // Массив пишется целиком; вложенный раздел-элемент - отличиями от своего элемента отсчёта
    static void Store(Value& slot, const std::array<T, N>& value, const std::array<T, N>* base, const Meta& meta) {
        Value items = Value::MakeArray();
        for (size_t i = 0; i < N; ++i) {
            Value item = slot.IsArray() && i < slot.Size() ? slot.At(i) : Value();
            Element::Store(item, value[i], base ? &(*base)[i] : nullptr, meta);
            items.Push(std::move(item));
        }
        slot = std::move(items);
    }
    static bool Equal(const std::array<T, N>& a, const std::array<T, N>& b) {
        for (size_t i = 0; i < N; ++i) {
            if (!Element::Equal(a[i], b[i])) {
                return false;
            }
        }
        return true;
    }
    static bool Draw(const char* label, std::array<T, N>& value, const Meta& meta, const Context& context) {
        if constexpr (std::is_same_v<T, float>) {
            if (meta.ui == Ui::Color || N <= 4) {
                return DrawFloats(label, value.data(), static_cast<int32>(N), meta, context);
            }
        }
        if (!BeginGroup(label, meta, context)) {
            return false;
        }
        bool changed = false;
        for (size_t i = 0; i < N; ++i) {
            const std::string item = std::to_string(i + 1);
            PushItemId(static_cast<int32>(i));
            changed |= Element::Draw(item.c_str(), value[i], meta, context.Element(i));
            PopItemId();
        }
        EndGroup();
        return changed;
    }
};

// Вектор - массив из трёх чисел
template <>
struct Traits<Vector3> {
    static bool Parse(const Value& value, Vector3& out, const Meta& meta, const Context& context, std::string& error);
    static void Store(Value& slot, const Vector3& value, const Vector3*, const Meta& meta);
    static bool Equal(const Vector3& a, const Vector3& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
    static bool Draw(const char* label, Vector3& value, const Meta& meta, const Context& context);
};

} // namespace config
