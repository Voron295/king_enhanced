#pragma once
#include "BlockEffectGroup.h"
#include "game/blocks/model/EffectVertex.h"

class Material;
class BlockGenerator;
class Renderer;

// Угол квада человека в базисе билборда: смещение от опорной точки блока
// вдоль трёх осей + собственные UV. Читается наполнителем PeopleResourceCallback
struct PeopleQuadCorner {
    float mSide; // 0x00 - вдоль side = cross(viewDir, gWorldUp)
    float mView; // 0x04 - вдоль viewDir (направление на камеру)
    float mUp;   // 0x08 - вдоль gWorldUp
    float mU;    // 0x0C
    float mV;    // 0x10
};

// Дескриптор одного человека - mParams.mValues блока-генератора: 22 сырых dword'а из файла. Своего типа
// у дескриптора в файле нет, поэтому наполнитель отличает своё по mValueCount == 22. Последний слот отведён
// под кэш материала; сам кэш лежит в генераторе
struct PeopleQuadDesc {
    PeopleQuadCorner mCorners[4]; // 0x00 - вершины квада (веер, порядок файла)
    int32 mTextureIndex;          // 0x50 - номер материала: "people%d"
    uint32 mMaterialSlot;         // 0x54 - место под кэш материала, не используется
};
VALIDATE_SIZE(PeopleQuadDesc, 0x58);

// 0x4CC130 - наполнитель "$$People": разворачивает квад человека к камере и кладёт его в gBlockPeople.
// Регистрируется AEffectsInit как ресурс "$$People" и через ProcessLink попадает в BlockGenerator::mRenderCallback
int PeopleResourceCallback(int renderFlags, Renderer* renderer, BlockGenerator* block);

// BlockPeople - блок билбордов людей ("PeopleNode", тип 5, один список детей), vtable 0x64C97C. Синглтон
// gBlockPeople: создаётся Create из AEffectsInit, разрушается Destroy из AEffectsShutdown. Буфер сабмита
// за кадр: наполнитель кладёт квады через AddQuad, Render разом отдаёт накопленное и обнуляет счётчик
class BlockPeople : public BlockEffectGroup {
public:
    // Ёмкость - ровно 100 квадов; переполнение в AddQuad проверяется на равенство
    static const int32 kMaxQuads = 100;

    // Квад i начинается с mVertices[4*i]
    EffectVertex mVertices[4 * kMaxQuads];
    // Материал свой у каждого квада; пишет AddQuad
    Material* mMaterials[kMaxQuads] {};
    // Сколько квадов набито за кадр; обнуляет Render на всех путях
    int32 mCount {};

    BlockPeople();
    // 0x4CCB50
    ~BlockPeople() override;

    // 0x4CC960 - принять готовый квад: 4 вершины и материал. Переполнение молча отбрасывается
    void AddQuad(const EffectVertex* quad, Material* material);

    // 0x4CCA50
    int Render(int renderFlags, Renderer* renderer) override;
    void Collect(int renderFlags, RenderCollector& collector) override { CollectAsRoot(collector); }

    // 0x4CC9B0 - фабрика: создать блок, записать глобал и прицепить к parent через его виртуальный AddBlock
    static int Create(BlockBase* parent);
    // 0x4CCBB0 - разрушить блок и обнулить глобал
    static void Destroy();
};
