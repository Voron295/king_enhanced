#pragma once
#include "core/config/Field.h"

#include <algorithm>
#include <cassert>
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
// Отсчёт значений - T::MakeBaseline(), если он есть, иначе T{}: при записи в файл
// попадают только отличия от отсчёта, ключа нет - значение отсчёта. T::Sanitize(),
// если он есть, зовётся после загрузки и правки
template <class T, Scope S = Scope::Dev, class Base = SectionTag>
class Section : public Base {
public:
    using Self                    = T;
    static constexpr Scope kScope = S;

    static std::span<const Field* const> Fields() {
        static const std::vector<const Field*> sFields = BuildFields();
        return sFields;
    }

    // Отсчёт берётся по значениям файла: например, по уровню качества в нём
    void Load(const Value& object, const Context& context) {
        T probe {};
        detail::ApplyFields(Fields(), &probe, object, context.Quiet());
        T result = probe.Baseline();
        detail::ApplyFields(Fields(), &result, object, context);
        detail::CopyFields(Fields(), &Get(), &result);
        SanitizeIfAny();
    }

    void Save(Value& object) const {
        const T base = Baseline();
        detail::StoreFields(Fields(), &Get(), &base, object);
    }

    // Отсчёт умолчаний T{} (профили погоды - из файлов оригинала); файл не меняется
    void ResetToDefaults() {
        const T defaults = T {}.Baseline();
        detail::CopyFields(Fields(), &Get(), &defaults);
        SanitizeIfAny();
    }

    T Baseline() const {
        if constexpr (requires(const T& t) { t.MakeBaseline(); }) {
            return Get().MakeBaseline();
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
                changed |= detail::DrawOne(field, &Get(), OwnContext());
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
        const bool changed = detail::DrawOne(field, &Get(), OwnContext());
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

    // Файл и путь ключа поля для подсказок ручных панелей ("config/dev/shadows.json: ultra.atlasSize")
    template <class V>
    std::string KeyPath(const V& member) const {
        const Field* const field = FindField(Get(), member);
        assert(field && "KeyPath: поле не объявлено через CONFIG_FIELD");
        const Context context = field ? OwnContext().Child(field->GetKey()) : OwnContext();
        return context.path.empty() ? context.file : context.file + ": " + context.path;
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

    // Путь раздела в файле, к которому добавляется ключ поля
    Context OwnContext() const { return detail::ContextOf(&Get(), TypeKeyOf<T>()); }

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
