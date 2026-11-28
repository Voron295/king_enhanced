#include "core/config/Value.h"

#include <utility>

namespace config {

Value::Value(bool value)
    : mType(Type::Bool), mBool(value) {}

Value::Value(int64 value)
    : mType(Type::Integer), mInteger(value) {}

Value::Value(double value)
    : mType(Type::Real), mReal(value) {}

Value::Value(std::string value)
    : mType(Type::String), mString(std::move(value)) {}

Value::Value(const char* value)
    : mType(Type::String), mString(value ? value : "") {}

Value Value::MakeArray() {
    Value value;
    value.mType = Type::Array;
    return value;
}

Value Value::MakeObject() {
    Value value;
    value.mType = Type::Object;
    return value;
}

double Value::AsReal() const {
    return mType == Type::Integer ? static_cast<double>(mInteger) : mReal;
}

size_t Value::Size() const {
    if (mType == Type::Array) {
        return mItems.size();
    }
    return mType == Type::Object ? mMembers.size() : 0;
}

void Value::Push(Value value) {
    if (mType != Type::Array) {
        *this = MakeArray();
    }
    mItems.push_back(std::move(value));
}

const Value* Value::Find(std::string_view key) const {
    if (mType != Type::Object) {
        return nullptr;
    }
    for (const Member& member : mMembers) {
        if (member.mKey == key) {
            return &member.mValue;
        }
    }
    return nullptr;
}

Value* Value::Find(std::string_view key) {
    return const_cast<Value*>(static_cast<const Value*>(this)->Find(key));
}

Value& Value::Slot(std::string_view key) {
    if (mType != Type::Object) {
        *this = MakeObject();
    }
    if (Value* const found = Find(key)) {
        return *found;
    }
    mMembers.push_back({std::string(key), Value()});
    return mMembers.back().mValue;
}

void Value::Erase(std::string_view key) {
    if (mType != Type::Object) {
        return;
    }
    for (auto it = mMembers.begin(); it != mMembers.end(); ++it) {
        if (it->mKey == key) {
            mMembers.erase(it);
            return;
        }
    }
}

} // namespace config
