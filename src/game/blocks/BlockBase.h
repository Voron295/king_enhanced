#pragma once
#include "core/DoubleLinkedNode.h"
#include "graphics/PolyClipper.h"
#include "math/BoundSphere.h"
#include "math/Plane.h"
#include "math/Vector4.h"

class GameModule;
class BlockBase;
class BlockContainer;
class Renderer;
class RenderCollector;
class ColPoint;
class Matrix;

// Вызывается для контейнера и затем рекурсивно для каждого под-блока.
// Возвращает id списка детей для обхода, либо отрицательное значение - обход всех списков
typedef int (*BlockVisitCallback)(BlockBase* block, void* data);

// Тип из файлов b3d
enum class FileBlockType : int {
    Base,
    Base1,
    Container2,
    Container3,
    ContainerStatic,
    Container5,
    Container6,
    Container7,
    ModelElement,
    ContainerLod9,
    ContainerLod10,
    ContainerLod11,
    Block12,
    Block13,
    Block14,
    Block15,
    Block16,
    Block17,
    AnmObj,
    Room,
    Block20,
    Ref,
    ContainerLod22,
    Block23,
    Space,
    Sound25,
    CullGroup26,
    Sprite,
    Glow28,
    LodFade29,
    RoomDesc,
    SpriteLod31,
    Block32,
    ContainerLamp,
    GlowingDots,
    ModelElement35,
    Container36,
    Container37,
    Block38,
    ContainerEnv,
    BlockGenerator,
    BlockRoom
};

// Тип в коде игры (mType); в комментариях - типы из .b3d файла (FileBlockType)
enum class BlockType : int {
    Base            = 0,
    ModelElement    = 1,  // 8, 35
    Model6          = 2,  // 6, 36
    Model7          = 3,  // 7, 37
    ContainerStatic = 4,  // 4
    Container5      = 5,  // 5
    Space           = 6,  // 24
    Container2      = 7,  // 2
    Lod             = 8,  // 9, 10, 11, 22
    CollisionShape  = 9,  // 12-17, 20, 23 (примитивы коллизии; подтип 7 = way-пути)
    Container3      = 10, // 3
    Glow            = 11, // 28 (glow/corona-эффект, billboard-слои свечения)
    Sprite          = 12, // 27
    LodFade         = 13, // 29 (LOD по дальности с альфа-кроссфейдом)
    RoomDesc        = 14, // 30
    Room            = 15, // 19, 41
    Sound           = 16, // 25 (звуковой эмиттер)
    AnmObj          = 17, // 18
    Ref             = 18, // 21
    CullGroup       = 19, // 26 (группа с предвычисленной bounding-сферой)
    SpriteLod       = 20, // 31 (спрайт с выбором маски по дальности)
    Lamp            = 21, // 33
    GlowingDots     = 22, // 34
    Env             = 23, // 39
    Generator       = 24  // 40
};

// Биты поля BlockBase::flags; 0x20..0x80 не используются. Проверять через IsFlagSet()
enum class BlockFlag : uint8 {
    // Блок и его поддерево пропускаются в проходах кадра - Render, PreRender и коллизии (ProcessColPoint).
    // Взводится в рантайме
    Hidden = 0x1,
    // Только RoomDesc: портал задан парой имён "roomA:roomB" (name-режим),
    // а не ссылкой на ресурс. Взводит BlockRoomDesc::ReadFromFile.
    PortalNamed = 0x2,
    // Помечен на удаление: TraverseTree после визита вырезает такой блок
    // (Remove + delete). Ставит визитор-колбэк.
    PendingDelete = 0x4,
    // Только AnmObj: пропуск поддерева в точечном запросе VisitShapesAtPoint. Писатель бита не найден -
    // имя по читателю
    SkipPointQuery = 0x8,
    // Блик солнца на стекле: стоит в координатах камеры главного вида, вид без kViewSunGlare
    // его не собирает. Взводит TaskLightOnGlass
    SunGlare = 0x10,
};

class BlockBase : public DoubleLinkedNode {
public:
    BlockBase(const char* name, BlockType type);
    ~BlockBase() override;

    // Возвращает корень дерева блоков (самого верхнего родителя)
    BlockBase* GetRoot();                                                                                // 0x5EF5F0

    virtual int AddBlock(int id, BlockBase* block) { return 0; }                                         // 0x50D130
    virtual BlockBase* InsertBlock(int id, BlockBase* block, BlockBase* insertAfter) { return nullptr; } // 0x5C4040
    virtual int PushBlock(BlockBase* block) { return 0; }                                                // 0x5D8660
    // Обход дерева блоков сверху-вниз: callback(self) -> id списка детей для
    // спуска (< 0 - все списки). Узлы, которым callback выставил флаг
    // PendingDelete, попутно вырезаются (Remove + delete). База - лист (только callback).
    virtual int TraverseTree(BlockVisitCallback callback, void* data); // 0x4BD660
    virtual int Remove();                                              // 0x5EF730
    virtual bool GetPos(Vector3& pos);                                 // 0x4B9CA0
    // Биты renderFlags у Render/PreRender
    enum : int {
        kDrawReverse    = 0x1, // дети от хвоста к голове
        kDrawSkipShapes = 0x2, // формы коллизии не рисуются
        kDrawSkipSound  = 0x4, // PreRender без обновления звуков
        // Только глубина: смешиваемое и без записи глубины не рисуется
        kDrawDepthOnly = 0x8,
        // Порталы в соседние комнаты не проходятся
        kDrawNoPortals = 0x10,
        // Без эффектов у камеры и прозрачных наслоений (осадки, капли, частицы,
        // свечения, спрайты, следы, пятна-тени): грани куба окружения
        kDrawNoEffects = 0x20,
    };
    virtual int ReadFromFile(FILE* f, void* data1, void* data2) { return 1; } // 0x592FB0
    virtual int Render(int renderFlags, Renderer* renderer);                  // 0x5EF7B0
    // Сбор списка отрисовки вида: корень отрисовки (по умолчанию) встаёт в список, если
    // виден, и рисует своё поддерево сам; контейнер ставит своё состояние обхода и собирает
    // детей
    virtual void Collect(int renderFlags, RenderCollector& collector);
    // Видимость корня отрисовки в текущем состоянии обхода: 0 - ничего не нарисует, сбор
    // не кладёт его в список; kClipInside - целиком в виде, его части проверку не проходят
    virtual int GetViewVisibility(RenderCollector& collector) { return kClipFrustumMask; }
    // Отрисовка корня из списка: GetViewVisibility уже ответил при том же состоянии
    // рендерера
    virtual int RenderListed(int renderFlags, Renderer* renderer) { return Render(renderFlags, renderer); }
    // Подготовка корня, собранного с пометкой prepared: после сбора вида, до его
    // отрисовки, при том же состоянии рендерера
    virtual void PrepareListed(int renderFlags, Renderer* renderer) {}
    // Отладочный оверлей поверх вида: запись ставит Collect, рисует проигрывание списка
    virtual void RenderOverlay(Renderer* renderer) {}
    virtual int ProcessColPoint(int flags, ColPoint& point) { return 0; }                               // 0x50D130
    virtual int PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer); // 0x5EF7D0
    virtual int GetSubBlocksCount() { return -1; }                                                      // 0x4BD670
    virtual BlockBase* GetSubBlockAt(int id) { return nullptr; }                                        // 0x5D8660
    virtual BlockBase* GetLinkedBlock() { return nullptr; }                                             // 0x5C0670
    // Пересчитывает bounding-сферу (mPos: центр + радиус) по под-блокам
    virtual void UpdateBoundingSphere() {}; // 0x5E2E30

    // --- Флаги блока (биты - enum BlockFlag) ---
    bool IsFlagSet(BlockFlag f) const { return (flags & static_cast<uint8>(f)) != 0; }
    void SetFlag(BlockFlag f) { flags |= static_cast<uint8>(f); }
    void ClearFlag(BlockFlag f) { flags &= ~static_cast<uint8>(f); }
    // Рендерится ли блок в этом кадре (бит Hidden снят) - по нему база
    // Render/PreRender гейтит всю иерархию
    bool IsRenderable() const { return !IsFlagSet(BlockFlag::Hidden); }
    // Начало Collect контейнера: учёт в счётчике обхода; false - блок скрыт
    bool BeginCollect(RenderCollector& collector);
    // Вид collector блок не собирает при любом флаге Hidden
    bool IsExcludedByView(const RenderCollector& collector) const;
    // Collect корня отрисовки: в список, если виден; prepared - с подготовкой до отрисовки
    void CollectAsRoot(RenderCollector& collector, bool prepared = false);

    char* mName;
    BlockType mType;
    BoundSphere mPos;
    GameModule* mModule;
    uint8 flags; // биты - enum BlockFlag
    BlockContainer* mParentBlock;
};
