#include "core/config/Field.h"

namespace config {

Field::Field(const char* name, int32 line, const Meta& meta)
    : mKey(name), mLine(line), mMeta(meta) {}

} // namespace config
