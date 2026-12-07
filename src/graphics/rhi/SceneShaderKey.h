#pragma once
#include "graphics/rhi/Programs.h"

#include <cstddef>
#include <string>

namespace rhi {

enum SceneShaderFlags : uint32 {
    kSceneStageCountMask = 0x7,
    kSceneAlphaTest      = 0x8,
    kSceneFog            = 0x10,
    kSceneSpecular       = 0x20,
    // Вершинная стадия (ProgramId::Scene3D*); дефайнов не даёт
    kSceneVertexMask      = 0xC0,
    kSceneVertexColor     = 0x40,
    kSceneVertexMesh      = 0x80,
    kSceneVertexMeshColor = 0xC0,
    // Меш с анимацией координат текстур (ProgramId::Scene3DMesh*Animated)
    kSceneUvAnimated = 0x100,
    // G-проход отложенного освещения (ProgramId::Scene3DG*)
    kSceneGBuffer = 0x200,
    // Отложенное прозрачное в цель света (ProgramId::Scene3DH*)
    kSceneForwardHdr = 0x400,
    // Вариант пиксельной стадии G-прохода и отложенного прозрачного (SceneSurface)
    kScenePuddles = 0x800,
    kSceneWater   = 0x1000,
    // Стадия 1 читает копию сцены под стеклом кабины (kSceneBackdropStage)
    kSceneBackdrop = 0x2000,
};

// Вариант пиксельной стадии G-прохода и отложенного прозрачного: тяжёлый код
// поверхности получают только её отрисовки. Puddles - мокрое при лужах (только
// G-проход), Water - вода с кубом окружения
enum class SceneSurface : uint8 {
    Plain,
    Puddles,
    Water,
    Count,
};

constexpr uint32 kSceneSurfaceCount = static_cast<uint32>(SceneSurface::Count);

// Состояние, которое читает пиксельная стадия Scene3D: по нему собирается вариант
// программы. Части, которые не меняют результат (аргументы, не нужные операции,
// стадии после выключенной, текстура, из которой ничего не читается), обнулены,
// поэтому одинаковый код всегда даёт один ключ
struct SceneShaderKey {
    // Биты стадии: операция цвета 0..4, аргументы цвета 5..6 и 7..8, операция альфы
    // 9..13, аргументы альфы 14..15 и 16..17, набор координат 18..19, текстура 20..21
    uint32 mStages[kSceneStages] {};
    uint32 mFlags {};

    bool operator==(const SceneShaderKey& other) const = default;
    uint32 StageCount() const { return mFlags & kSceneStageCountMask; }
};

struct SceneShaderKeyHash {
    size_t operator()(const SceneShaderKey& key) const;
};

// Программа вершинной стадии ключа: одна из kSceneProgramCount программ Scene3D*
ProgramId SceneProgramId(const SceneShaderKey& key);
// Вариант поверхности ключа; у прямых программ и лужи вне G-прохода - Plain
SceneSurface SceneSurfaceOf(const SceneShaderKey& key);

// vertexSpecular - у вершин есть второй цвет: без освещения он идёт в блик
SceneShaderKey MakeSceneShaderKey(const SceneMaterialConstants& material, bool vertexSpecular);

// Строки #define констант специализации варианта (SPIRV_CROSS_CONSTANT_ID_N): номера
// по порядку STAGES, ALPHA_TEST, FOG, SPECULAR, поля стадий 0..3, затем BACKDROP
std::string SceneShaderDefines(const SceneShaderKey& key);
// Вариант с discard: цветовой ключ или альфа-тест
bool SceneUsesDiscard(const SceneShaderKey& key);
// Ненулевые дефайны строкой "ИМЯ=значение ...", для журнала и списка вариантов
std::string SceneShaderKeyText(const SceneShaderKey& key);

} // namespace rhi
