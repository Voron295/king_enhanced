#pragma once

#include <cstdio>
#include <cstdlib>

// 0x592C60 - фатальная диагностика списка: сообщение в поток вывода и exit(0)
inline void ListFatal(const char* message) {
    puts(message);
    exit(0);
}
