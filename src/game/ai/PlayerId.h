#pragma once
#include "core/rlist.h"

// Хендл записи игрока - итератор списка gPlayersPool. Отдельный заголовок
// нужен, чтобы объявить псевдоним без включения game/ai/Player.h.

struct AI_Player;

typedef rlist<AI_Player> PlayerList;
typedef PlayerList::iterator PlayerId; // хендл: указатель на узел

// Узел списка: нужен для явных переходов `id.node()` / `PlayerId(node)`.
// Читать поля узла через него НЕЛЬЗЯ - только `*id` / `id->`.
typedef PlayerList::Node PlayerIdNode;
