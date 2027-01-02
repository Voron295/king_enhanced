#pragma once
#include "game/blocks/BlockGenerator.h"
#include "game/effects/shadows/ContactShadowList.h"

class ColPoint;
class Material;
class Renderer;
class TheGame;

// 0x6503E4 - блок-приёмник теней под объектами ("Shadow", тип 24), синглтон gBlockShadowObj.
// Тени ставит шаг сцены (машины и придорожные предметы), один раз на кадр; они живут до
// начала следующего кадра, и их рисует каждый вид с эффектами

class BlockShadowObj : public BlockGenerator {
public:
    // Подробность сетки высот тени (minQuality и выбор по дальности); больше - грубее
    enum : uint32 {
        kShadowFine     = 0,
        kShadowMedium   = 1,
        kShadowCoarse   = 2,
        kShadowCoarsest = 3,
    };

    ContactShadowList mShadows;

    // 0x57C220
    BlockShadowObj(TheGame* game);
    // 0x57C2F0
    ~BlockShadowObj() override;

    // 0x57C360
    int Render(int renderFlags, Renderer* renderer) override;

    // Начало кадра: тени прошлого кадра снимаются
    void BeginFrame() { mShadows.Clear(); }

    // 0x57C420 - тень по сетке высот. Число строк сетки выбирается по дальности от камеры
    // cameraPos до corners[0] (32/16/4), но не точнее, чем позволяет minQuality.
    // Неудачная постройка снимает элемент из списка
    void AddShadow(ColPoint* contacts, uint32 count, const Vector3* corners, uint32 minQuality, float extentZ, Material* material, GameModule* module, const Vector3& cameraPos);
    // 0x57C3E0 - тень сеткой BuildShadowMesh из 16 строк
    void AddMeshShadow(ColPoint* contacts, uint32 count, const Vector3* corners, float extentZ, Material* material, GameModule* module);
};
