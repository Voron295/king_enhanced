#pragma once
#include "core/common.h"
#include "game/scheme/SchemeValue.h"

#include <vector>

// SchemeFrame - кадр эвалуатора Scheme, элемент стека SchemeInterpreter::mFrames.
// Эвалуатор в игре не исполняется (init.sch в поставке нет), кадров никто не
// создаёт; деструктор контекста разбирает пустой mFrames.
class SchemeFrame {
public:
    virtual ~SchemeFrame() {} // 0x4A7650

    SchemeFrame(const SchemeFrame&)            = delete;
    SchemeFrame& operator=(const SchemeFrame&) = delete;

    SchemeValue mExpr;              // выражение
    std::vector<SchemeValue> mArgs; // вычисленные операнды
    int32 mState;                   // скалярное состояние шага
    SchemeValue mEnv;               // окружение кадра (тег 12)
};
