#pragma once

// Узел фрактал-генератора веток (vtable 0x651D14): вырастить левого/правого ребёнка (лениво
// создаёт и кэширует) и продвинуть курсор.
struct TreeNode final {
    TreeNode* right {};       // 0x04 - кэш ребёнка GrowRight
    TreeNode* left {};        // 0x08 - кэш ребёнка GrowLeft
    TreeNode* next {};        // 0x0C - кэш узла Advance
    TreeNode* parent;         // 0x10
    float vigorDecay {0.75f}; // 0x14 - доля случайной потери запаса у детей
    // 0x18 - запас роста: слоты при отрицательном (или NaN) запасе детей не
    // растят, ребёнок наследует запас родителя минус случайную долю
    float vigor;
    float wobbleBase; // 0x1C - база угла ветрового колебания
    float length;     // 0x20 - длина/масштаб ветки (пишет PlaceCrownPuff)
    float leafBright; // 0x24 - яркость листа

    // 0x5CB9C0. Три выборки VisualRand по порядку: wobbleBase, leafBright, затем запас
    TreeNode(TreeNode* parentNode, float len);
    // 0x5CBA80 - рекурсивно удаляет детей (left, right, next)
    ~TreeNode();

    // 0x5CBAF0 - левый ребёнок; nullptr при отрицательном или NaN запасе роста.
    virtual TreeNode* GrowLeft(float len);
    // 0x5CBB40 - правый ребёнок.
    virtual TreeNode* GrowRight(float len);
    // 0x5CBB90 - следующий узел-курсор; новый получает полный запас 1.0.
    virtual TreeNode* Advance(float len);

    // 0x5CBBF0 - ветровое колебание узла; cosTime = cos((double)t) от времени в секундах
    double Wobble(double cosTime) const;
};
