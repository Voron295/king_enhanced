#include "graphics/CrownBuilder.h"

#include "graphics/CrownCluster.h"
#include "graphics/TreeNode.h"
#include "graphics/TreeRender.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"
#include "math/Vector3.h"

#include <cmath>

// Рекурсивный фрактальный генератор веток кроны. BuildTreeCrownClusters раскладывает 5 пуфов
// листвы вдоль спайна ствола; каждый пуф - корень фрактала, который SprigRecurse раздваивает по
// глубине (левый/правый дочерние узлы) до maxDepth, где пишет лист-кластер в builder->clusters.

static constexpr float kDeg2Rad = 0.017453292f;

// 0x5CC5E0 - записать лист-кластер в массив билдера (cap 100). Размер листа - leafBase.
void CrownBuilder::CopyLeafCluster(const Matrix* mat, float leafBright) {
    if (count == 100) {
        return;
    }
    if (!clusters) {
        return;
    }
    clusters[count] = CrownCluster(mat, leafBase, leafBright);
    ++count;
}

// 0x5CC8F0
CrownBuilder::CrownBuilder() {
    mTimeCos = std::cos((double)timeSec);
    rootNode = new TreeNode(nullptr, 1.0f);
    clusters = new CrownCluster[100];
}

void CrownBuilder::SetSwayTime(float time) {
    // NaN не равен себе и пересчитывается каждый раз; cos(-0) == cos(+0)
    if (time != timeSec) {
        mTimeCos = std::cos((double)time);
    }
    timeSec = time;
}

// 0x5CC9F0
CrownBuilder::~CrownBuilder() {
    if (rootNode) {
        delete rootNode;
    }
    if (clusters) {
        delete[] clusters;
    }
}

// 0x5CC670 - рекурсивный фрактал-генератор ветки. Пока depth < maxDepth и узел не пуст:
// матрица ветки RotationZ * RotationY * T(0,0,len) * parent и раздвоение на левый/правый
// дочерние узлы; на пределе глубины или при пустом узле пишет лист-кластер.
void CrownBuilder::SprigRecurse(int depth, const Matrix* parent, TreeNode* node) {
    if (depth >= maxDepth) {
        CopyLeafCluster(parent, node ? node->leafBright : 0.0f);
        return;
    }
    if (!node) {
        CopyLeafCluster(parent, 0.0f);
        return;
    }

    float len = node->length * lengthScale;

    // Левый ребёнок: угол Z = wobble*branchAngleZ + splitBias*90.
    double wL     = node->Wobble(mTimeCos);
    float angleZL = (float)(wL * (double)branchAngleZ + (double)splitBias * 90.0);
    Matrix childL = mBranchTilt * Matrix::RotationY(angleZL * kDeg2Rad) * Matrix::Translation(0.0f, 0.0f, len) * (*parent);
    SprigRecurse(depth + 1, &childL, node->GrowLeft(len));

    // Правый ребёнок: зеркальный угол Z = (1-wobble)*branchAngleZ + (1-splitBias)*90, знак "-".
    double wR     = node->Wobble(mTimeCos);
    float angleZR = (float)((1.0 - wR) * (double)branchAngleZ + (1.0 - (double)splitBias) * 90.0);
    Matrix childR = mBranchTilt * Matrix::RotationY(angleZR * -kDeg2Rad) * Matrix::Translation(0.0f, 0.0f, len) * (*parent);
    SprigRecurse(depth + 1, &childR, node->GrowRight(len));
}

// 0x5CC640 - вырастить фрактал одной ветки от узла node с матрицей mat, затем продвинуть курсор
// узлов и вернуть следующий узел.
TreeNode* CrownBuilder::GrowSprigAndAdvance(const Matrix* mat, TreeNode* node) {
    SprigRecurse(0, mat, node);
    return node->Advance(1.0f);
}

// 0x5CCA20 - разместить один пуф листвы: матрица позиции + ветровой сдвиг saddleCoeff * 0.5,
// длина/масштаб корневого узла = puffLen * 0.05 / (maxDepth + 1), база размера листа =
// puffLen * 0.75; запускает фрактал и возвращает следующий узел-курсор.
TreeNode* CrownBuilder::PlaceCrownPuff(TreeNode* node, float posX, float posY, float posZ, float puffLen) {
    float sx     = gWorldUp.x * 0.5f;
    float sy     = gWorldUp.y * 0.5f;
    float sz     = gWorldUp.z * 0.5f;
    Matrix mat   = Matrix::Translation(posX + sx, sy + posY, sz + posZ);
    node->length = (float)((double)puffLen * (double)0.05f / (maxDepth + 1));
    leafBase     = puffLen * 0.75f;
    return GrowSprigAndAdvance(&mat, node);
}

// 0x5CCAE0 - построить кластеры кроны: 5 пуфов листвы вдоль спайна ствола spine[0..3] (позиция
// пуфа - интерполяция между соседними точками), каждому длина scale * коэф / divisor.
// Раскладка зависит от типа дерева (группы {0,1,2,5} и {3,4,6}) и флага; для {3,4,6} флаг на
// результат не влияет. angleParams не используется.
void CrownBuilder::BuildTreeCrownClusters(const Vector3* spine, const Vector3* /*angleParams*/, float scale, int treeType, float divisor, int flag) {
    TreeNode* cursor = rootNode;
    maxDepth         = 4;
    count            = 0;
    mBranchTilt      = Matrix::RotationZ(branchAngleX * kDeg2Rad);

    const Vector3& s0 = spine[0];
    const Vector3& s1 = spine[1];
    const Vector3& s2 = spine[2];
    const Vector3& s3 = spine[3];

    // Один пуф: позиция base+(other-base)*t, длина len; продвигает курсор узлов.
    auto puff = [&](const Vector3& base, const Vector3& other, float t, float len) {
        Vector3 p = base + (other - base) * t;
        cursor    = PlaceCrownPuff(cursor, p.x, p.y, p.z, len);
    };

    if (treeType == kTreeCrossBillboard || treeType == kTreeTrunkBHighCrown || treeType == kTreeTrunkBMidCrown || treeType == kTreeThickTrunkA) {
        if (flag) {
            puff(s2, s3, 0.2f, scale * 0.96000004f / divisor);
            puff(s1, s2, 0.85f, scale * 1.5675f / divisor);
            puff(s1, s2, 0.3f, scale * 1.8150002f / divisor);
            puff(s0, s1, 0.65f, scale * 2.1075001f / divisor);
            puff(s0, s1, 0.1f, scale * 2.355f / divisor);
        } else {
            puff(s2, s3, 0.2f, scale * 0.80000001f / divisor);
            puff(s1, s2, 0.85f, scale * 1.30625f / divisor);
            puff(s1, s2, 0.3f, scale * 1.5125f / divisor);
            puff(s0, s1, 0.65f, scale * 1.75625f / divisor);
            puff(s0, s1, 0.1f, scale * 1.9625f / divisor);
        }
    } else if (treeType == kTreeTrunkAWideCrown || treeType == kTreeWideBillboard || treeType == kTreeVeryThickTrunk) {
        // Для этих типов флаг на результат не влияет.
        puff(s2, s3, 0.0f, scale * 1.5125f / divisor);
        puff(s1, s2, 0.5f, scale * 1.85625f / divisor);
        puff(s1, s2, 0.0f, scale * 1.9625f / divisor);
        puff(s0, s1, 0.5f, (scale + scale) / divisor);
        puff(s0, s1, 0.0f, (scale + scale) / divisor);
    }
}
