#include "core/config/Section.h"

#include "core/Log.h"

namespace config::detail {

void ApplyFields(std::span<const Field* const> fields, void* owner, const Value& object, const Context& context) {
    if (!object.IsObject()) {
        return;
    }
    std::string error;
    for (const Field* field : fields) {
        const Value* const value = object.Find(field->GetKey());
        if (!value) {
            continue;
        }
        const Context child = context.Child(field->GetKey());
        if (!field->Parse(*value, owner, child, error)) {
            LogParseError(child, error);
        }
    }
}

void StoreFields(std::span<const Field* const> fields, const void* owner, const void* base, Value& object) {
    if (!object.IsObject()) {
        object = Value::MakeObject();
    }
    for (const Field* field : fields) {
        if (base && field->Equal(owner, base)) {
            object.Erase(field->GetKey());
            continue;
        }
        field->Store(object.Slot(field->GetKey()), owner, base);
    }
}

bool FieldsEqual(std::span<const Field* const> fields, const void* a, const void* b) {
    for (const Field* field : fields) {
        if (!field->Equal(a, b)) {
            return false;
        }
    }
    return true;
}

void CopyFields(std::span<const Field* const> fields, void* to, const void* from) {
    for (const Field* field : fields) {
        field->Copy(to, from);
    }
}

bool DrawFields(std::span<const Field* const> fields, void* owner, const Context& context) {
    bool changed = false;
    for (const Field* field : fields) {
        if (field->GetMeta().ui != Ui::Hidden) {
            changed |= DrawOne(field, owner, context);
        }
    }
    return changed;
}

bool DrawOne(const Field* field, void* owner, const Context& context) {
    PushItemId(field->GetKey().c_str());
    const bool changed = field->Draw(owner, context.Child(field->GetKey()));
    PopItemId();
    return changed;
}

const Field* FindField(std::span<const Field* const> fields, const void* owner, const void* address, TypeKey type) {
    for (const Field* field : fields) {
        if (field->Address(owner) == address && field->ValueType() == type) {
            return field;
        }
    }
    return nullptr;
}

bool FindSectionPath(std::span<const Field* const> fields, const void* owner, const void* target, TypeKey type, std::string& path) {
    for (const Field* field : fields) {
        if (field->FindSection(owner, target, type, path)) {
            return true;
        }
    }
    return false;
}

void LogPresetKeys(std::span<const Field* const> fields, const Value& object, const Context& context) {
    if (!context.log || !object.IsObject()) {
        return;
    }
    for (const Field* field : fields) {
        if (object.Find(field->GetKey())) {
            const Context child = context.Child(field->GetKey());
            DebugLog("Config: %s: %s: поле набора качества, его место - %s.<набор>; пропущено", child.file.c_str(), child.path.c_str(), kPresetsKey);
        }
    }
}

bool IsEmptyObject(const Value& value) {
    return value.IsObject() && value.Size() == 0;
}

} // namespace config::detail
