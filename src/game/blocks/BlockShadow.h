#pragma once
#include "BlockEffectGroup.h"
#include "graphics/scene3d/ColorVertex.h"
#include "math/Vector3.h"

class BlockGenerator;
class Material;
class Renderer;

// 0x70EC0C - рейкаст земли под тенью: отрезок +-5 вдоль мировой вертикали
// через pos по сцене корня block; 1 - попадание (точка и нормаль записаны).
typedef int (*TreeShadowRaycastFn)(BlockBase* block, const Vector3* pos, Vector3* outPoint, Vector3* outNormal);

// Блок blob-тени под деревом ("TreeShadow", vtable 0x651D64); создаёт его колбэк эмита тени движка деревьев
class BlockShadow : public BlockEffectGroup {
public:
    Material* mMaterial {};            // материал blob'а
    scene3d::ColorVertex mVertices[4]; // квад полосой треугольников
    // Генератор дерева, чья это тень: позиция, модуль и родитель берутся у него
    // при Init, состояние качания - при отрисовке
    BlockGenerator* mOwnerNode {};
    Vector3 mTangent;      // view-ориентированный тангенс (cross)
    Vector3 mBitangent;    // битангенс (cross)
    Vector3 mGroundNormal; // нормаль земли в точке
    float mScale {};       // общий масштаб тени
    Vector3 mContactPos;   // центр тени на земле

    // 0x5CDB90 - блок скрыт до успешного Init
    BlockShadow();
    // 0x5CDC30 - перед разрушением базы снова скрывает блок
    ~BlockShadow() override;

    // 0x5CDC50 - повесить тень на родителя узла, найти землю под pos рейкастом и построить базис квада по нормали.
    // 0 - узел без родителя, нет материала (варнинги) или земля не найдена; блок остаётся скрытым
    int Init(BlockGenerator* node, Material* material, const Vector3* pos, float scale);

    // 0x5CDF10
    int Render(int renderFlags, Renderer* renderer) override;
    void Collect(int renderFlags, RenderCollector& collector) override { CollectAsRoot(collector); }
};
