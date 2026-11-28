#pragma once
#include "core/config/Traits.h"

#include <array>
#include <string>
#include <type_traits>
#include <vector>

namespace config {

struct SectionTag {};

// Метка типа: вложенный раздел в начале владельца и сам владелец лежат по одному адресу
using TypeKey = const void*;

template <class T>
TypeKey TypeKeyOf() {
    static const char sKey = 0;
    return &sKey;
}

template <class V>
struct SectionArray : std::false_type {};
template <class S, size_t N>
struct SectionArray<std::array<S, N>> : std::bool_constant<std::is_base_of_v<SectionTag, S>> {};

// Описание поля раздела во время работы: имя поля (оно же ключ файла), Meta и
// операции над полем объекта-владельца через нетипизированный указатель
class Field {
public:
    Field(const char* name, int32 line, const Meta& meta);
    Field(const Field&)            = delete;
    Field& operator=(const Field&) = delete;

    const std::string& GetKey() const { return mKey; }
    const Meta& GetMeta() const { return mMeta; }
    const char* GetLabel() const { return mMeta.label ? mMeta.label : mKey.c_str(); }
    int32 GetLine() const { return mLine; }

    virtual void* Address(void* owner) const                                                              = 0;
    virtual bool Parse(const Value& value, void* owner, const Context& context, std::string& error) const = 0;
    virtual void Store(Value& slot, const void* owner, const void* base) const                            = 0;
    virtual bool Equal(const void* a, const void* b) const                                                = 0;
    // У поля-раздела копируются только его поля
    virtual void Copy(void* to, const void* from) const          = 0;
    virtual bool Draw(void* owner, const Context& context) const = 0;
    virtual TypeKey ValueType() const                            = 0;
    // Путь вложенного раздела target типа type внутри поля ("shadows", "lowBeam",
    // "profiles[2]"); false - его там нет
    virtual bool FindSection(const void* owner, const void* target, TypeKey type, std::string& path) const = 0;

    const void* Address(const void* owner) const { return Address(const_cast<void*>(owner)); }

protected:
    ~Field() = default;

private:
    std::string mKey;
    int32 mLine;
    Meta mMeta;
};

// Поля, объявленные в самом классе T (без полей базы), в порядке регистрации
template <class T>
std::vector<const Field*>& OwnFieldList() {
    static std::vector<const Field*> sFields;
    return sFields;
}

template <class Owner, class V>
class MemberField final : public Field {
public:
    MemberField(V Owner::*member, const char* name, int32 line, const Meta& meta)
        : Field(name, line, meta), mMember(member) { OwnFieldList<Owner>().push_back(this); }

    void* Address(void* owner) const override { return &(static_cast<Owner*>(owner)->*mMember); }
    bool Parse(const Value& value, void* owner, const Context& context, std::string& error) const override { return Traits<V>::Parse(value, Get(owner), GetMeta(), context, error); }
    void Store(Value& slot, const void* owner, const void* base) const override { Traits<V>::Store(slot, Get(owner), base ? &Get(base) : nullptr, GetMeta()); }
    bool Equal(const void* a, const void* b) const override { return Traits<V>::Equal(Get(a), Get(b)); }
    void Copy(void* to, const void* from) const override {
        if constexpr (std::is_base_of_v<SectionTag, V>) {
            V::CopyFields(Get(to), Get(from));
        } else {
            Get(to) = Get(from);
        }
    }
    bool Draw(void* owner, const Context& context) const override { return Traits<V>::Draw(GetLabel(), Get(owner), GetMeta(), context); }
    TypeKey ValueType() const override { return TypeKeyOf<V>(); }
    bool FindSection(const void* owner, const void* target, TypeKey type, std::string& path) const override {
        if constexpr (std::is_base_of_v<SectionTag, V>) {
            return FindIn(Get(owner), target, type, GetKey(), path);
        } else if constexpr (SectionArray<V>::value) {
            const V& items = Get(owner);
            for (size_t i = 0; i < items.size(); ++i) {
                if (FindIn(items[i], target, type, GetKey() + "[" + std::to_string(i) + "]", path)) {
                    return true;
                }
            }
        }
        return false;
    }

private:
    template <class S>
    static bool FindIn(const S& value, const void* target, TypeKey type, const std::string& key, std::string& path) {
        if (static_cast<const void*>(&value) == target && TypeKeyOf<S>() == type) {
            path = key;
            return true;
        }
        std::string inner;
        if (S::FindSectionPath(value, target, type, inner)) {
            path = key + "." + inner;
            return true;
        }
        return false;
    }

    V& Get(void* owner) const { return static_cast<Owner*>(owner)->*mMember; }
    const V& Get(const void* owner) const { return static_cast<const Owner*>(owner)->*mMember; }

    V Owner::*mMember;
};

// Поле базы Base в списке полей наследника Derived: указатель на Derived
// приводится к Base перед обращением
template <class Derived, class Base>
class InheritedField final : public Field {
public:
    explicit InheritedField(const Field& base)
        : Field(base.GetKey().c_str(), base.GetLine(), base.GetMeta()), mBase(base) {}

    void* Address(void* owner) const override { return mBase.Address(Up(owner)); }
    bool Parse(const Value& value, void* owner, const Context& context, std::string& error) const override { return mBase.Parse(value, Up(owner), context, error); }
    void Store(Value& slot, const void* owner, const void* base) const override { mBase.Store(slot, Up(owner), base ? Up(base) : nullptr); }
    bool Equal(const void* a, const void* b) const override { return mBase.Equal(Up(a), Up(b)); }
    void Copy(void* to, const void* from) const override { mBase.Copy(Up(to), Up(from)); }
    bool Draw(void* owner, const Context& context) const override { return mBase.Draw(Up(owner), context); }
    TypeKey ValueType() const override { return mBase.ValueType(); }
    bool FindSection(const void* owner, const void* target, TypeKey type, std::string& path) const override { return mBase.FindSection(Up(owner), target, type, path); }

private:
    static void* Up(void* owner) { return static_cast<Base*>(static_cast<Derived*>(owner)); }
    static const void* Up(const void* owner) { return static_cast<const Base*>(static_cast<const Derived*>(owner)); }

    const Field& mBase;
};

} // namespace config
