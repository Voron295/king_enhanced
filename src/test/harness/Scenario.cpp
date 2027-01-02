#include "test/harness/Scenario.h"

#include <cstdio>

bool Scenario::Load(const char* path) {
    FILE* const file = fopen(path, "r");
    if (!file) {
        return false;
    }
    char line[512];
    while (fgets(line, sizeof(line), file)) {
        if (line[0] == '#' || line[0] == '\n' || line[0] == '\r') {
            continue;
        }
        ScenarioStep step;
        char command[64] {};
        char arg[256] {};
        const char* text = line;
        if (*text == 'g') {
            step.mRelative = true;
            ++text;
        }
        if (sscanf(text, "%u %63s %255[^\r\n]", &step.mFrame, command, arg) < 2) {
            continue;
        }
        step.mCommand = command;
        step.mArg     = arg;
        if (step.mCommand == "click" || step.mCommand == "move") {
            sscanf(text, "%u %63s %f %f", &step.mFrame, command, &step.mX, &step.mY);
        }
        mSteps.push_back(step);
    }
    fclose(file);
    return true;
}
