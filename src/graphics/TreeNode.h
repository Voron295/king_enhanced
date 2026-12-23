#pragma once

// Узел фрактал-генератора веток: вырастить левого/правого ребёнка (лениво
// создаёт и кэширует) и продвинуть курсор.
struct TreeNode final {
    TreeNode* right {};       // кэш ребёнка GrowRight
    TreeNode* left {};        // кэш ребёнка GrowLeft
    TreeNode* next {};        // кэш узла Advance
    float vigorDecay {0.75f}; // доля случайной потери запаса у детей
    // Запас роста: слоты при отрицательном (или NaN) запасе детей не
    // растят, ребёнок наследует запас родителя минус случайную долю
    float vigor;
    float wobbleBase; // база угла ветрового колебания
    float leafBright; // яркость листа

    // 0x5CB9C0. Три случайных числа по порядку: wobbleBase, leafBright, затем запас
    explicit TreeNode(const TreeNode* parent);
    // 0x5CBA80
    ~TreeNode();

    // 0x5CBAF0 - левый ребёнок; nullptr при отрицательном или NaN запасе роста.
    TreeNode* GrowLeft();
    // 0x5CBB40 - правый ребёнок.
    TreeNode* GrowRight();
    // 0x5CBB90 - следующий узел-курсор; новый получает полный запас 1.0.
    TreeNode* Advance();

    // 0x5CBBF0 - ветровое колебание узла; cosTime = cos((double)t) от времени в секундах
    double Wobble(double cosTime) const;
};
