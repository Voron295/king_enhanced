#pragma once
#include "core/config/Field.h"

#include <algorithm>
#include <cassert>
#include <concepts>
#include <memory>
#include <span>
#include <string_view>
#include <type_traits>

namespace config {

// Вид раздела: User - выбор игрока (config/settings.json), Dev - параметры, которые
// подбираются при разработке (config/dev/<раздел>.json). Вложенный раздел пишется в
// файл корня, его вид должен совпадать с видом корня
enum class Scope : uint8 {
    Dev,
    User,
};

// Раздел с наборами качества: набор выбирает уровень игрока из другого раздела
// (PresetIndex), значения набора задаёт код (ApplyPreset), отличия от набора хранятся
// в объекте "presets" файла раздела под именем набора
template <class T>
concept HasPresets = requires(T& t, const T& c) {
    { c.PresetIndex() } -> std::convertible_to<uint32>;
    t.ApplyPreset(uint32 {});
    { T::PresetNames() } -> std::convertible_to<std::span<const char* const>>;
};

inline constexpr const char kPresetsKey[] = "presets";

namespace detail {

// Значения ключей object поверх полей owner; ключи без поля и поля без ключа не трогаются
void ApplyFields(std::span<const Field* const> fields, void* owner, const Value& object, const Context& context);
// Поля owner в object: равные полю base удаляются (base - nullptr: пишутся все), прочие ключи остаются
void StoreFields(std::span<const Field* const> fields, const void* owner, const void* base, Value& object);
bool FieldsEqual(std::span<const Field* const> fields, const void* a, const void* b);
void CopyFields(std::span<const Field* const> fields, void* to, const void* from);
bool DrawFields(std::span<const Field* const> fields, void* owner, const Context& context);
const Field* FindField(std::span<const Field* const> fields, const void* owner, const void* address, TypeKey type);
// Одно поле; context - путь владельца
bool DrawOne(const Field* field, void* owner, const Context& context);
bool FindSectionPath(std::span<const Field* const> fields, const void* owner, const void* target, TypeKey type, std::string& path);
// Ключи полей набора вне "presets" пропускаются, в журнал - строка
void LogPresetKeys(std::span<const Field* const> fields, const Value& object, const Context& context);
bool IsEmptyObject(const Value& value);
// Файл и путь раздела из реестра (вложенного - внутри корня); не из реестра - пустые
Context ContextOf(const void* instance, TypeKey type);

enum class ButtonAction : uint8 {
    None,
    Saved,
    Reset,
};

// Кнопки "Сохранить" (каждая часть - в файл своего корня) и "Сбросить"
ButtonAction DrawSectionButtons(std::span<const void* const> parts);

} // namespace detail

// База структуры настроек (CRTP). Поля объявляются CONFIG_FIELD: обычное поле с
// умолчанием и описание для файла и панели. Base - структура настроек, от которой
// наследуется T: её поля идут первыми.
//
// Отсчёт значений - T::MakeBaseline(), если он есть, у раздела с наборами - умолчания с
// текущим набором, иначе T{}: при записи в файл попадают только отличия от отсчёта,
// ключа нет - значение отсчёта. T::Sanitize(), если он есть, зовётся после загрузки и правки
template <class T, Scope S = Scope::Dev, class Base = SectionTag>
class Section : public Base {
public:
    using Self                    = T;
    static constexpr Scope kScope = S;

    static std::span<const Field* const> Fields() {
        static const std::vector<const Field*> sFields = BuildFields();
        return sFields;
    }

    // Поля, значения которых зависят от набора качества; без наборов - пусто
    static std::span<const Field* const> PresetFields() {
        static const std::vector<const Field*> sFields = SplitFields(true);
        return sFields;
    }

    static std::span<const Field* const> PlainFields() {
        static const std::vector<const Field*> sFields = SplitFields(false);
        return sFields;
    }

    // Отсчёт берётся по значениям файла: например, по уровню качества в нём
    void Load(const Value& object, const Context& context) {
        T probe {};
        detail::ApplyFields(Fields(), &probe, object, context.Quiet());
        T result = probe.Baseline();
        if constexpr (HasPresets<T>) {
            detail::ApplyFields(PlainFields(), &result, object, context);
            detail::LogPresetKeys(PresetFields(), object, context);
            const Value* const presets = object.IsObject() ? object.Find(kPresetsKey) : nullptr;
            PresetStore()              = presets && presets->IsObject() ? *presets : Value::MakeObject();
            const uint32 index         = result.PresetIndex();
            if (const Value* const patch = PresetPatch(index)) {
                detail::ApplyFields(PresetFields(), &result, *patch, context.Child(kPresetsKey).Child(T::PresetNames()[index]));
            }
        } else {
            detail::ApplyFields(Fields(), &result, object, context);
        }
        detail::CopyFields(Fields(), &Get(), &result);
        SanitizeIfAny();
    }

    void Save(Value& object) const {
        const T base = Baseline();
        if constexpr (HasPresets<T>) {
            detail::StoreFields(PlainFields(), &Get(), &base, object);
            for (const Field* field : PresetFields()) {
                object.Erase(field->GetKey());
            }
            Value& presets = object.Slot(kPresetsKey);
            if (!presets.IsObject()) {
                presets = Value::MakeObject();
            }
            const char* const name = T::PresetNames()[Get().PresetIndex()];
            Value& patch           = presets.Slot(name);
            detail::StoreFields(PresetFields(), &Get(), &base, patch);
            if (detail::IsEmptyObject(patch)) {
                presets.Erase(name);
            }
            PresetStore() = presets;
            if (detail::IsEmptyObject(presets)) {
                object.Erase(kPresetsKey);
            }
        } else {
            detail::StoreFields(Fields(), &Get(), &base, object);
        }
    }

    // Значения текущего набора на поля набора: код, поверх - отличия набора из файла;
    // прочие поля не меняются
    void SelectPreset() {
        static_assert(HasPresets<T>, "SelectPreset: у раздела нет наборов");
        const T base = Baseline();
        detail::CopyFields(PresetFields(), &Get(), &base);
        if (const Value* const patch = PresetPatch(Get().PresetIndex())) {
            detail::ApplyFields(PresetFields(), &Get(), *patch, Context {}.Quiet());
        }
        SanitizeIfAny();
    }

    // Отсчёт умолчаний T{} (уровень набора - по умолчанию T или по выбору игрока, профили
    // погоды - из файлов оригинала); файл не меняется
    void ResetToDefaults() {
        const T defaults = T {}.Baseline();
        detail::CopyFields(Fields(), &Get(), &defaults);
        SanitizeIfAny();
    }

    T Baseline() const {
        if constexpr (requires(const T& t) { t.MakeBaseline(); }) {
            return Get().MakeBaseline();
        } else if constexpr (HasPresets<T>) {
            T base {};
            base.ApplyPreset(Get().PresetIndex());
            return base;
        } else {
            return T {};
        }
    }

    bool IsDefault() const {
        const T base = Baseline();
        return detail::FieldsEqual(Fields(), &Get(), &base);
    }

    // Все поля, затем "Сохранить" и "Сбросить"; true - что-то изменено
    bool DrawUi() {
        bool changed = false;
        for (const Field* field : Fields()) {
            if (field->GetMeta().ui != Ui::Hidden) {
                changed |= detail::DrawOne(field, &Get(), FieldOwnerContext(field));
            }
        }
        if (changed) {
            SanitizeIfAny();
        }
        changed |= DrawButtons();
        return changed;
    }

    // Одно поле по ссылке на него (s.DrawField(s.slopeBias)) - для ручных панелей
    template <class V>
    bool DrawField(V& member) {
        const Field* const field = FindField(Get(), member);
        assert(field && "DrawField: поле не объявлено через CONFIG_FIELD");
        if (!field) {
            return false;
        }
        const bool changed = detail::DrawOne(field, &Get(), FieldOwnerContext(field));
        if (changed) {
            SanitizeIfAny();
        }
        return changed;
    }

    // "Сохранить" пишет раздел и разделы also, каждый в файл своего корня; "Сбросить"
    // ставит им всем умолчания (сначала also). true - сброшено
    template <class... Also>
    bool DrawButtons(Also&... also) {
        const void* const parts[] = {&Get(), static_cast<const void*>(&also)...};
        if (detail::DrawSectionButtons(parts) != detail::ButtonAction::Reset) {
            return false;
        }
        (also.ResetToDefaults(), ...);
        ResetToDefaults();
        return true;
    }

    static void CopyFields(T& to, const T& from) { detail::CopyFields(Fields(), &to, &from); }

    static bool FindSectionPath(const T& owner, const void* target, TypeKey type, std::string& path) { return detail::FindSectionPath(Fields(), &owner, target, type, path); }

    template <class V>
    static const Field* FindField(const T& owner, const V& member) {
        return detail::FindField(Fields(), &owner, &member, TypeKeyOf<V>());
    }

    void SanitizeIfAny() {
        if constexpr (requires(T& t) { t.Sanitize(); }) {
            Get().Sanitize();
        }
    }

private:
    T& Get() { return static_cast<T&>(*this); }
    const T& Get() const { return static_cast<const T&>(*this); }

    // Путь в файле, к которому добавляется ключ поля: у поля набора - presets.<набор>
    Context FieldOwnerContext(const Field* field) const {
        const Context context = detail::ContextOf(&Get(), TypeKeyOf<T>());
        if constexpr (HasPresets<T>) {
            if (std::find(PresetFields().begin(), PresetFields().end(), field) != PresetFields().end()) {
                return context.Child(kPresetsKey).Child(T::PresetNames()[Get().PresetIndex()]);
            }
        }
        return context;
    }

    // Объект "presets" файла: отличия всех наборов, не только текущего
    static Value& PresetStore() {
        static Value sStore = Value::MakeObject();
        return sStore;
    }

    static const Value* PresetPatch(uint32 index) {
        if constexpr (HasPresets<T>) {
            const Value* const patch = PresetStore().Find(T::PresetNames()[index]);
            return patch && patch->IsObject() ? patch : nullptr;
        } else {
            return nullptr;
        }
    }

    static std::vector<const Field*> BuildFields() {
        std::vector<const Field*> fields;
        if constexpr (!std::is_same_v<Base, SectionTag>) {
            static std::vector<std::unique_ptr<InheritedField<T, Base>>> sInherited;
            for (const Field* field : Base::Fields()) {
                sInherited.push_back(std::make_unique<InheritedField<T, Base>>(*field));
                fields.push_back(sInherited.back().get());
            }
        }
        std::vector<const Field*> own = OwnFieldList<T>();
        std::stable_sort(own.begin(), own.end(), [](const Field* a, const Field* b) { return a->GetLine() < b->GetLine(); });
        fields.insert(fields.end(), own.begin(), own.end());
        return fields;
    }

    static std::vector<const Field*> SplitFields(bool preset) {
        std::vector<const Field*> result;
        for (const Field* field : Fields()) {
            bool varies = false;
            if constexpr (HasPresets<T>) {
                const T defaults {};
                for (uint32 i = 0; i < T::PresetNames().size(); ++i) {
                    T variant {};
                    variant.ApplyPreset(i);
                    varies |= !field->Equal(&variant, &defaults);
                }
            }
            if (varies == preset) {
                result.push_back(field);
            }
        }
        return result;
    }
};

// Вложенный раздел - объект JSON; в файл идут только поля, отличные от отсчёта
template <class T>
struct Traits<T, std::enable_if_t<std::is_base_of_v<SectionTag, T>>> {
    static bool Parse(const Value& value, T& out, const Meta&, const Context& context, std::string& error) {
        if (!value.IsObject()) {
            error = "ожидается объект";
            return false;
        }
        detail::ApplyFields(T::Fields(), &out, value, context);
        return true;
    }
    static void Store(Value& slot, const T& value, const T* base, const Meta&) {
        if (!slot.IsObject()) {
            slot = Value::MakeObject();
        }
        detail::StoreFields(T::Fields(), &value, base, slot);
    }
    static bool Equal(const T& a, const T& b) { return detail::FieldsEqual(T::Fields(), &a, &b); }
    static bool Draw(const char* label, T& value, const Meta& meta, const Context& context) {
        if (!BeginGroup(label, meta, context)) {
            return false;
        }
        const bool changed = detail::DrawFields(T::Fields(), &value, context);
        EndGroup();
        return changed;
    }
};

} // namespace config

// Поле раздела: CONFIG_FIELD(тип, имя, умолчание) или CONFIG_FIELD(тип, имя, умолчание,
// {.min = ..., .max = ..., .label = "...", .tooltip = "..."}). Ключ файла - имя поля.
// Умолчание с запятыми - в скобках
#define CONFIG_FIELD(type, name, def, ...) \
    type name = def;                       \
    static inline const ::config::MemberField<Self, type> name##ConfigField_ {&Self::name, #name, __LINE__, ::config::MakeMeta(__VA_ARGS__)};
