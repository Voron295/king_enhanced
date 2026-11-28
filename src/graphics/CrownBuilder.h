#pragma once

#include "math/Matrix.h"

class Vector3;
struct CrownCluster;
struct TreeNode;

// Строитель кластеров кроны. Конфиг-поля (углы, масштабы, глубина) задаёт конструктор; build-код
// их только читает, массив кластеров и счётчик пишет.
struct CrownBuilder {
    CrownCluster* clusters;     // буфер 100 кластеров
    int count {};               // сколько кластеров построено
    float leafBase {4.0f};      // база размера листа (пишет PlaceCrownPuff)
    float branchAngleZ {10.0f}; // множитель угла раздвоения по Z
    float branchAngleX {45.0f}; // наклон ветки по X, градусы
    float splitBias {0.5f};     // смещение раздвоения [0..1]
    float lengthScale {0.95f};  // множитель длины на уровень
    int maxDepth {4};           // глубина рекурсии (build пишет 4)
    TreeNode* rootNode;         // корневой узел-курсор (ctor создаёт)
    float timeSec {};           // время качания в секундах, одно на кадр
    // cos((double)timeSec) - общий для всех узлов всех деревьев кадра
    double mTimeCos;
    // RotationZ наклона ветки branchAngleX - одинаков для всех узлов
    Matrix mBranchTilt;

    // 0x5CC8F0
    CrownBuilder();
    ~CrownBuilder();

    // Время качания кроны на кадр, игровые часы в секундах
    void SetSwayTime(float time);

    void CopyLeafCluster(const Matrix* mat, float leafBright);                                                                         // 0x5CC5E0
    void SprigRecurse(int depth, const Matrix* parent, TreeNode* node);                                                                // 0x5CC670
    TreeNode* GrowSprigAndAdvance(const Matrix* mat, TreeNode* node);                                                                  // 0x5CC640
    TreeNode* PlaceCrownPuff(TreeNode* node, float posX, float posY, float posZ,
        float puffLen);                                                                                                                // 0x5CCA20
    void BuildTreeCrownClusters(const Vector3* spine, const Vector3* angleParams, float scale, int treeType, float divisor, int flag); // 0x5CCAE0
};
