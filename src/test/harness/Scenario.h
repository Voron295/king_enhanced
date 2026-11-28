#pragma once
#include "core/common.h"

#include <string>
#include <vector>

// Строка сценария "[g]<кадр> <команда> [аргумент | x y]". Кадр с префиксом g
// считается от первого кадра с трёхмерной сценой, без него - от запуска
struct ScenarioStep {
    bool mRelative {};
    uint32 mFrame {};
    std::string mCommand;
    std::string mArg;
    float mX {};
    float mY {};
};

class Scenario {
public:
    bool Load(const char* path);

    const std::vector<ScenarioStep>& GetSteps() const { return mSteps; }

private:
    std::vector<ScenarioStep> mSteps;
};
