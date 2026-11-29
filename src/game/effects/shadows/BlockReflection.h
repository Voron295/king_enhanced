#pragma once
#include "game/blocks/BlockGenerator.h"
#include "game/core/PoseInterpolation.h"
#include "game/effects/shadows/ReflectionItem.h"
#include "graphics/ReflectionVertex.h"

#include <memory>
#include <vector>

class BlockContainer;
class ColPoint;
class GameModule;
class Material;
class Renderer;
class TheGame;

// 0x64C8B4 - блок-приёмник отражений фар на мокрой дороге ("Reflection", тип 24),
// синглтон gBlockReflection. Очередь кадра: наполняет эмиттер в тике, рисует только главный вид,
// снимается в начале следующего кадра; материал у всего батча один

class BlockReflection : public BlockGenerator {
public:
    static constexpr size_t kMaxReflections = 100;

    // Отражения кадра: наполняет эмиттер, Render рисует с конца
    std::vector<std::unique_ptr<ReflectionItem>> mReflections;
    Material* mMaterialRefl3;  // "effect_Refl3", путь с мультитекстурой
    Material* mMaterialRefl32; // "effect_Refl32", путь без неё
    GameModule* mTrucksModule;

    // 0x4C87A0
    BlockReflection(TheGame* game);
    // 0x4C89F0
    ~BlockReflection() override;

    // 0x4C8A50
    int Render(int renderFlags, Renderer* renderer) override;

    // Начало кадра: отражения прошлого кадра снимаются
    void BeginFrame() { mReflections.clear(); }

    // 0x4C8B30 - выбирает уровень тесселяции по дистанции от камеры, строит элемент
    // и кладёт его в mReflections; сверх kMaxReflections и при неудаче построения - 0
    int AddReflection(ColPoint* records, uint32 recordCount, ReflectionVertex* tri, const PoseInterpolation::Anchor& anchor);
};

// 0x4C8C50 - по позиции и направлению фары строит на мокрой дороге трапецию блика
// и отдаёт её двумя треугольниками в BlockReflection::AddReflection.
// vBase - база V вдоль луча (умножается на 0.2), width - полная ширина блика,
// texColumn - колонка атласа 0..2, root - корень сцены для проб. hint - готовая привязка
// к дороге: нулевая или NaN mHitPoint считается отсутствующей. hint не проверяется на null
void DrawWetRoadLightReflection(const Vector3* lampPos, float vBase, float width, const Vector3* lampDir, int32 texColumn, BlockContainer* root, const ColPoint* hint, const PoseInterpolation::Anchor& anchor);
