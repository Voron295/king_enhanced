#pragma once
#include "core/common.h"

#include <string>
#include <string_view>
#include <vector>

namespace config {

// Дерево значения JSON: разбор и запись файла - в config::File, разделы читают и
// пишут только это дерево. Члены объекта хранятся в порядке файла
class Value {
public:
    enum class Type : uint8 {
        Null,
        Bool,
        Integer,
        Real,
        String,
        Array,
        Object,
    };

    struct Member;

    Value() = default;
    Value(bool value);
    Value(int64 value);
    Value(double value);
    Value(std::string value);
    Value(const char* value);

    static Value MakeArray();
    static Value MakeObject();

    Type GetType() const { return mType; }
    bool IsNull() const { return mType == Type::Null; }
    bool IsBool() const { return mType == Type::Bool; }
    bool IsInteger() const { return mType == Type::Integer; }
    bool IsNumber() const { return mType == Type::Integer || mType == Type::Real; }
    bool IsString() const { return mType == Type::String; }
    bool IsArray() const { return mType == Type::Array; }
    bool IsObject() const { return mType == Type::Object; }

    bool AsBool() const { return mBool; }
    int64 AsInteger() const { return mInteger; }
    // Целое тоже читается числом с плавающей точкой
    double AsReal() const;
    const std::string& AsString() const { return mString; }

    size_t Size() const;
    const Value& At(size_t index) const { return mItems[index]; }
    Value& At(size_t index) { return mItems[index]; }
    void Push(Value value);

    const Value* Find(std::string_view key) const;
    Value* Find(std::string_view key);
    // Член с ключом key: найденный или новый в конце объекта. Не объект становится пустым объектом
    Value& Slot(std::string_view key);
    void Erase(std::string_view key);
    const std::vector<Member>& Members() const { return mMembers; }

private:
    Type mType {Type::Null};
    bool mBool {};
    int64 mInteger {};
    double mReal {};
    std::string mString;
    std::vector<Value> mItems;
    std::vector<Member> mMembers;
};

struct Value::Member {
    std::string mKey;
    Value mValue;
};

} // namespace config
