#include "core/config/File.h"

#include "core/Log.h"
#include "io/FilePath.h"
#include "third_party/nlohmann/json.hpp"

#include <cstdio>
#include <limits>

namespace config {

namespace {

using Json = nlohmann::ordered_json;

Value FromJson(const Json& json) {
    switch (json.type()) {
        case Json::value_t::boolean:
            return Value(json.get<bool>());
        case Json::value_t::number_integer:
            return Value(json.get<int64>());
        case Json::value_t::number_unsigned: {
            const uint64 number = json.get<uint64>();
            if (number > static_cast<uint64>(std::numeric_limits<int64>::max())) {
                return Value(static_cast<double>(number));
            }
            return Value(static_cast<int64>(number));
        }
        case Json::value_t::number_float:
            return Value(json.get<double>());
        case Json::value_t::string:
            return Value(json.get<std::string>());
        case Json::value_t::array: {
            Value value = Value::MakeArray();
            for (const Json& item : json) {
                value.Push(FromJson(item));
            }
            return value;
        }
        case Json::value_t::object: {
            Value value = Value::MakeObject();
            for (auto it = json.begin(); it != json.end(); ++it) {
                value.Slot(it.key()) = FromJson(it.value());
            }
            return value;
        }
        default:
            return Value();
    }
}

Json ToJson(const Value& value) {
    switch (value.GetType()) {
        case Value::Type::Bool:
            return Json(value.AsBool());
        case Value::Type::Integer:
            return Json(value.AsInteger());
        case Value::Type::Real:
            return Json(value.AsReal());
        case Value::Type::String:
            return Json(value.AsString());
        case Value::Type::Array: {
            Json json = Json::array();
            for (size_t i = 0; i < value.Size(); ++i) {
                json.push_back(ToJson(value.At(i)));
            }
            return json;
        }
        case Value::Type::Object: {
            Json json = Json::object();
            for (const Value::Member& member : value.Members()) {
                json[member.mKey] = ToJson(member.mValue);
            }
            return json;
        }
        default:
            return Json();
    }
}

bool ReadText(const std::string& path, std::string& text) {
    FILE* const file = FilePath::OpenFile(path.c_str(), "rb");
    if (!file) {
        return false;
    }
    char buffer[4096];
    size_t read = 0;
    while ((read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        text.append(buffer, read);
    }
    fclose(file);
    return true;
}

// Все каталоги пути, кроме последнего компонента
void MakeParentDirectories(const std::string& path) {
    for (size_t i = 0; i < path.size(); ++i) {
        if ((path[i] == '/' || path[i] == '\\') && i > 0) {
            const std::string directory = path.substr(0, i);
            if (directory != "." && !FilePath::FileExists(directory.c_str())) {
                FilePath::MakeDirectory(directory.c_str());
            }
        }
    }
}

} // namespace

bool File::Exists() const {
    return FilePath::FileExists(mPath.c_str());
}

bool File::Load() {
    mRoot         = Value::MakeObject();
    mWriteBlocked = false;
    std::string text;
    if (!ReadText(mPath, text)) {
        if (!Exists()) {
            return true;
        }
        mWriteBlocked = true;
        DebugLog("Config: %s не открылся на чтение, запись в него отключена", mPath.c_str());
        return false;
    }
    std::string error;
    try {
        const Json json = Json::parse(text, nullptr, true, true);
        if (json.is_object()) {
            mRoot = FromJson(json);
            return true;
        }
        error = "корень - не объект";
    } catch (const Json::exception& e) {
        error = e.what();
    }
    // Непрочитанный файл откладывается: следующая запись иначе стёрла бы его целиком
    const std::string broken = mPath + ".bad";
    if (FilePath::RenameFile(mPath.c_str(), broken.c_str())) {
        DebugLog("Config: %s: %s, файл не прочитан и переименован в %s", mPath.c_str(), error.c_str(), broken.c_str());
    } else {
        mWriteBlocked = true;
        DebugLog("Config: %s: %s, файл не прочитан и не переименован, запись в него отключена", mPath.c_str(), error.c_str());
    }
    return false;
}

bool File::Save() const {
    if (mWriteBlocked) {
        DebugLog("Config: %s не записан: файл не был прочитан", mPath.c_str());
        return false;
    }
    MakeParentDirectories(mPath);
    const std::string text = ToJson(mRoot).dump(4, ' ', false, Json::error_handler_t::replace) + "\n";
    const std::string temp = mPath + ".tmp";
    FILE* const file       = FilePath::OpenFile(temp.c_str(), "wb");
    if (!file) {
        DebugLog("Config: не удалось открыть %s на запись", temp.c_str());
        return false;
    }
    const bool written = fwrite(text.data(), 1, text.size(), file) == text.size();
    const bool closed  = fclose(file) == 0;
    if (!written || !closed || !FilePath::RenameFile(temp.c_str(), mPath.c_str())) {
        DebugLog("Config: не удалось записать %s", mPath.c_str());
        FilePath::RemoveFile(temp.c_str());
        return false;
    }
    return true;
}

} // namespace config
