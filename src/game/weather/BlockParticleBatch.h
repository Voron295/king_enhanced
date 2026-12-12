#pragma once
#include "game/blocks/BlockEffectGroup.h"
#include "graphics/Material.h"
#include "math/Vector3.h"

// Вершина погодных частиц: FVF D3DFVF_XYZ|D3DFVF_DIFFUSE|D3DFVF_TEX1 (0x142), 24 байта.
struct WeatherVertex {
    Vector3 pos;  // 0x00
    uint32 color; // 0x0C ARGB
    float u;      // 0x10
    float v;      // 0x14
};
VALIDATE_SIZE(WeatherVertex, 0x18);

// Базовый блок-батч погодных эффектов (в b3d-дереве имя "CRenderer", тип 5, один список
// детей). Держит буфер вершин, материал и счётчик, набитый за кадр задачей-наполнителем;
// наследники (BlockRain, BlockSnow, два блока TaskDrops) отличаются только Render, который
// зовёт базовый квалифицированно. mVertices зануляют конструкторы наследников.
class BlockParticleBatch : public BlockEffectGroup {
public:
    // Ёмкость в вершинах (= 3 * число частиц); пишет Attach
    int32 mMaxVertices;
    // Вершин набито за кадр. Набивает PushVertex, сбрасывает задача-наполнитель на каждом своём
    // шаге, в том числе на выходах без набивки
    int32 mVertexCount;
    // Материал батча; пишет Attach
    Material* mMaterial {};
    // Буфер вершин (3 * particles + 1)
    WeatherVertex* mVertices {};

    // 0x4C09B0
    BlockParticleBatch();
    // 0x4C0AE0 - обнуляет счётчики, снимает блок из дерева
    ~BlockParticleBatch() override;

    // 0x4C0E90. Наследники зовут его как хвост своего Render
    int Render(int renderFlags, Renderer* renderer) override;
    void Collect(int renderFlags, RenderCollector& collector) override { CollectAsRoot(collector); }

    // 0x4C0C00 - запомнить материал и ёмкость, прицепить блок к родителю через его AddBlock
    int32 Attach(BlockBase* parent, Material* material, int32 particles, int32 listId);

    // 0x4C29D0 - Attach для двух блоков кластера TaskDrops (BlockDropSplash/BlockDropStreak):
    // выделяет буфер вершин и цепляется к родителю со списком 0.
    int32 InitDropBatch(BlockBase* parent, Material* material, int32 particles);

    // 0x4C0C30
    void ResetVertexCount() { mVertexCount = 0; }

    // 0x4C0C40. Переполнение отбрасывается молча: при mVertexCount == mMaxVertices вершина не
    // пишется, и последний треугольник кадра может остаться недоделанным. Цвет приходит
    // указателем.
    void PushVertex(const Vector3* pos, const uint32* color, float u, float v);

protected:
    // Вид отрисовки частиц: без записи глубины, с цветовым ключом (дождь, снег,
    // брызги) или со смешиванием без ключа (штрихи)
    enum DrawVariant : uint8 {
        kDrawKeyed,
        kDrawBlended,
        kDrawVariantCount,
    };

    // Набитые за кадр треугольники одной отрисовкой Scene3D материалом варианта;
    // вне главного вида - ничего
    void DrawParticles(Renderer* renderer, DrawVariant variant);

private:
    // Копии общего материала с правками флагов варианта и непрозрачностью 1
    // (альфа из текстуры или вершин): общий материал не меняется, им рисуют и
    // другие блоки
    Material mDrawMaterials[kDrawVariantCount];
};
