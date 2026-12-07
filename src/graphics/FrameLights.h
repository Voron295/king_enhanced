#pragma once
#include "core/common.h"
#include "graphics/LightManager.h"
#include "math/Vector3.h"

#include <vector>

class BlockLamp;
struct LightData;

// Лампы кадра главного вида. Их собирает проход света до отрисовки: обход PreRender
// фона, комнат и переднего плана под единичной камерой. Скрытая лампа светит всему,
// что рисуется после её стадии: отрисовка подаёт такие лампы менеджеру света записью,
// без своего обхода. Лампа поддерева при отложенном освещении уже стоит в списке
// вида, и обход отрисовки находит её здесь по блоку и позиции
class FrameLights {
public:
    // Стадии главного вида в порядке отрисовки
    enum class Stage : uint8 {
        Background,
        Room,
        Foreground,
    };
    static constexpr uint32 kStageCount = 3;

    struct Global {
        LightData* mData {};
        RenderLight mLight {};
        const BlockLamp* mSource {};
        Vector3 mPosition {};
        Vector3 mDirection {};
    };

    void Begin();
    void SetStage(Stage stage) { mStage = stage; }
    void Finish();

    void AddGlobal(LightData* data, const RenderLight& light, const BlockLamp* source, const Vector3& position, const Vector3& direction);
    // Лампа подана в список вида; scopedId - её номер, если она светит только своим
    // наборам, иначе -1
    void AddListed(const BlockLamp* source, const Vector3& position, int32 scopedId);
    // false - проход света этот экземпляр лампы не подавал
    bool FindListed(const BlockLamp* source, const Vector3& position, int32& scopedId) const;

    const std::vector<Global>& GetGlobals(Stage stage) const { return mGlobals[static_cast<uint32>(stage)]; }

private:
    struct Listed {
        const BlockLamp* mSource {};
        Vector3 mPosition {};
        int32 mScopedId {-1};
    };

    Stage mStage {};
    std::vector<Global> mGlobals[kStageCount];
    // После Finish упорядочены по блоку лампы
    std::vector<Listed> mListed;
};

extern FrameLights gFrameLights;
