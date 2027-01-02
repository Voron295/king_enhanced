#pragma once
#include "BlockEffectGroup.h"
#include "graphics/scene3d/ColorVertex.h"
#include "math/Vector3.h"

class Material;
class TheGame;
class Renderer;

// Узел частицы; пул из 256 узлов (mPoolBase), активный список mActiveList обходит Render
struct ParticleNode {
    ParticleNode* mNext {}; // звено активного/free-списка
    Vector3 mVelocity;      // текущая скорость
    Vector3 mDrift;         // носитель/дрейф
    Vector3 mRenderPos;     // позиция отрисовки
    Vector3 mV0;            // начальная скорость (рандом-конус)
    Vector3 mOrigin;        // точка рождения
    float mSpawnTime {};    // время спавна (game time)
    float mColorKey0[4] {}; // цвет-ключ start (в памяти A,R,G,B)
    float mColorKey1[4] {}; // цвет-ключ mid
    float mColorKey2[4] {}; // цвет-ключ end
    float mLife {};         // фаза жизни 1.0 -> 0.0
    int32 mTypeFlag {};     // тип (0/1 - время жизни ресурса)

    ~ParticleNode() {}
};

// Блок системы частиц - вторая база задачи TaskParticles (vtable 0x650900), отдельным объектом не создаётся
class TaskParticlesBlock : public BlockEffectGroup {
public:
    TheGame* mTheGame {};               // владелец (game-time/rate)
    ParticleNode* mPoolBase {};         // база пула из 256 узлов
    ParticleNode* mFreeList {};         // голова free-списка
    ParticleNode* mActiveList {};       // голова активного списка (обход Render)
    scene3d::ColorVertex* mVertices {}; // буфер вершин (8193)
    Material* mMaterial {};

    // Контейнер типа 5 с одним списком детей; пул, списки, буфер вершин и материал заполняет конструктор задачи
    explicit TaskParticlesBlock(const char* name);

    // 0x5945F0 - отрисовка частиц линиями-стриками
    int Render(int renderFlags, Renderer* renderer) override;
    void Collect(int renderFlags, RenderCollector& collector) override { CollectAsRoot(collector); }
};
