#pragma once
#include "core/common.h"

#include <type_traits>

// Идентификатор узла дорожной сети.
struct NodeId {
    int mId;

    // 0x423CB0 - id в границах массива узлов gNodes.
    int IsValid();

    // Тело пустое: каждый писатель кладёт id явно.
    NodeId() {}
    explicit NodeId(int id) { mId = id; }

    // Свободный выход в int: индексирование gNodes. Вверх - только explicit-ctor.
    operator int() const { return mId; }
};

// Пользовательский конструктор делает тип нетривиальным.
static_assert(!std::is_trivially_default_constructible<NodeId>::value,
    "NodeId обязан оставаться НЕтривиальным: только тогда MSVC "
    "возвращает его через скрытый sret-указатель, как бинарные тела "
    "0x405BB0/0x40A760. Тривиальный хендл поехал бы в eax.");
