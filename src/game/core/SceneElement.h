#pragma once
#include "game/blocks/ModelInstanceState.h"
#include "game/core/BackgroundModuleLoad.h"
#include "game/core/ScreenElement.h"
#include "graphics/CollectedView.h"
#include "math/Matrix.h"

#include <string>

class Renderer;
class GameModule;
class RoomRenderParams;
class BlockSpace;
class Room;
class BlockContainer;
class BlockAnmObj;
class BlockEnv;
class BlockBase;
class ModuleRegistry;
class TheGame;

// SceneElement - базовый экранный элемент с 3D-сценой, прямая база цепочки TheGame (vtable 0x65229C, 29 слотов).
// Слоты 0..17 - ScreenElement и DoubleLinkedNode, 20..28 объявлены ниже: 20 ResolveModulePortals, 21 LoadModuleStage, 22 GetPathsForModuleName,
// 23 OnModuleLoaded, 24 GetMatrixRot, 25..27 RenderRoom/RenderBackground/RenderForeground, 28 GetModuleRegistry
class SceneElement : public ScreenElement {
public:
    // Описание вида элемента: цель, маркер кадра, время, назначение и возможности, камера
    // главного вида; слои собираются копиями
    RenderView mView;
    GameModule* mGameModules {}; // голова списка модулей
    RoomRenderParams* mIniParams;
    BlockSpace* mSkyDomeSpace {};
    BlockContainer* mSkyDomeKey {};
    BackgroundModuleLoad* mBackgroundLoader {}; // контекст фоновой подгрузки модуля
    Room* mCurrentRoom {};
    double mSceneTime {};                       // тайминги профайлера
    double mFacesTime {};
    double mRasterTime {};
    BlockContainer* mForegroundObject {};
    BlockAnmObj* mBackgroundObject {};
    // Туман и фоновый свет фона: первая зона окружения в его дереве (в поставке - sky_env,
    // её каждый кадр пишет погода)
    BlockEnv* mSkyEnvironment {};
    BlockAnmObj* mViewerObject {};
    void (*mDrawLoadingBarFunc)() {};
    // Слои вида: фон, комнаты, передний план. Собираются в подготовке кадра, рисуются
    // слотами 25..27
    CollectedView mBackgroundView;
    CollectedView mRoomView;
    CollectedView mForegroundView;
    bool mLayersCollected {};

    // 0x5D9C70 - сцена игры: GameRenderer на game и параметры вида game->mIniParamsData
    SceneElement(ScreenElement* parent, Rect* rect, TheGame* game);
    // 0x5D9EE0: подокно parent по rect с собственным Renderer
    SceneElement(ScreenElement* parent, Rect* rect, Room* room, RoomRenderParams* iniParams);

    // 0x5DA710 - teardown списка модулей
    ~SceneElement() override;

    // Слоты 10/11: цель вида - новая поверхность
    void InitGraphicsData(int width, int height, int depth, int flags) override; // слот 10
    void InitGraphicsRect(Rect rect) override;                                   // слот 11

    // 0x5DADC0 (слот 15) - вьюпорт поверхности, затем перезалив первого фона модуля, если поверхности потеряны
    int SetupViewport() override;
    // 0x5D8C90 (слот 16) - тайминги кадра и счётчики граней шрифтом меню под debug-флагами 0x30000000
    int DrawProfilerStats(ScreenElement* target, int y) override;

    // Сбор слоёв вида с параметрами комнаты
    void PrepareRender() override;
    // 0x5DA000 (слот 12) - отрисовка собранных слоёв: Clear -> BeginRenderPass -> RenderBackground/Room/Foreground
    // -> EndRenderPass -> тайминги. GameBase/TheGame переопределяют слот 12 своим телом кадра игры
    void Render() override;
    bool IsSceneView() const override { return true; }

    // 0x5D9210 - первый загруженный модуль с таким именем (mModuleName) либо nullptr
    GameModule* FindGameModule(const char* name);

    // 0x5D9640 - выгрузить модуль текущей комнаты вместе с привязанными к нему, загрузить moduleName (с записью
    // в реестр) и перейти в его комнату roomName; при ошибке пишет "Incorrect module name" / "Module has not needed room".
    // Возврат - загруженный модуль
    GameModule* LoadModuleAndSetRoom(const char* moduleName, const char* roomName);

    // 0x5DA7C0 - создать загрузчик фоновой подгрузки, если его нет
    void CreateBackgroundLoader();

    // 0x5DA820 - снести загрузчик фоновой подгрузки и список модулей (чужой список - kScreenForeignModules - только
    // забыть), затем сбросить кэш ресурсов
    void UnloadAllModules();

    // 0x5D9E70 - принять чужой список модулей: bFlags |= kScreenForeignModules (деструктор пропускает teardown)
    // и mGameModules = modules. Зовут CabChan::Init и MirrorObj::SetupView
    void ShareGameModules(GameModule* modules);

    // 0x5DB660 - вставить модуль в список mGameModules: пустой список - модуль становится головой, иначе
    // InsertAfter текущей головы. Возвращает сам модуль
    DoubleLinkedNode* AddGameModule(GameModule* module);

    // 0x5D94B0 - выгрузка модуля из сцены. Базовый модуль (голова списка) не трогается; предупреждение, если
    // выгружается модуль текущего вьюера. Обход дерева модуля снимает его portal-привязки с соседних модулей
    void UnloadModule(GameModule* module);

    // 0x5D9E90 - четыре именованных блока сцены в поля экрана
    void InitMainObjects();
    // Параметры вида base с туманом и фоновым светом фона
    RoomRenderParams WithSkyEnvironment(const RoomRenderParams& base) const;

    // --- Виртуалы слотов 18..28 ---
    virtual int ResolveModulePortals(GameModule* module);                                                                              // слот 20
    virtual int LoadModuleStage(char* moduleName, int stage, void* ctx);                                                               // слот 21
    virtual int GetPathsForModuleName(const char* moduleName, std::string& outPath, std::string& outB3dName, std::string& outResName); // слот 22
    virtual void OnModuleLoaded(GameModule* module) {}                                                                                 // слот 23, пустой
    virtual double GetMatrixRot(Matrix* out, float* outX, float* outY, float* outZ);                                                   // слот 24
    // outX/Y/Z - выходные указатели
    virtual void* RenderRoom();                                     // слот 25
    virtual void* RenderBackground();                               // слот 26
    virtual void* RenderForeground();                               // слот 27
    virtual ModuleRegistry* GetModuleRegistry() { return nullptr; } // слот 28

    // 0x5DAE10 - загрузка игрового модуля: создаёт GameModule по имени, вставляет в список модулей, читает .b3d,
    // затем .res/.pro, создаёт .ovl и прогоняет пост-обработку материалов, текстур и масок под аппаратный рендер
    GameModule* LoadGameModule(char* modulePath, char* b3dName, char* resName);

    // 0x5DB690 - загрузка res/ovl-модуля без .b3d-геометрии: создаёт GameModule по имени (голова mGameModules,
    // без вставки в список), OpenAndLoadModuleRes, заменяет расширение пути на "ovl" и создаёт OverlayModule
    GameModule* LoadBaseModule(char* subFolder, const char* moduleName);

    // 0x5DC3B0 - обёртка над LoadBaseModule: строит полный путь (GetFullPath), грузит модуль, затем ProcessLink
    // (ошибку логирует). Возвращает строку ошибки ProcessLink либо nullptr. Виртуален начиная с GameBase (слот 49)
    char* LoadModuleAndProcessLink(char* subFolder, const char* moduleName);

protected:
    // Сбор слоёв вида: фон с туманом и светом неба, комнаты и передний план с params; затем
    // подготовка помеченных корней каждого слоя
    void CollectLayers(const RoomRenderParams& params);
    // Перед сбором фона: кадр купола неба и его место у камеры вида. Возврат - состояние
    // экземпляра обхода фона
    virtual const ModelInstanceState* PlaceBackground();

private:
    void CollectLayer(CollectedView& view, BlockBase* block, const RoomRenderParams& params, const ModelInstanceState* state = nullptr);
    // Кадр и место купола неба у камеры вида без записи в дерево
    ModelInstanceState mSkyState;
};

// Режим глубины экрана для выбора ресурсов (GetDepthModeForRes)
enum : int32 {
    kResDepth8  = 1,
    kResDepth15 = 2, // набор "15": "15.res", каталоги "m_15" и "m15"
    kResDepth16 = 3, // набор "16"
};

// 0x568F60 - режим глубины экрана для выбора ресурсов (kResDepth*); не путать с graphics/GetDepthMode
int32 GetDepthModeForRes();

// Параметры комнаты в описании вида: детализация, масштаб экрана, плоскости, туман и фоновый свет
void ApplyRoomParams(RenderView& view, const RoomRenderParams& ini);
// Сбор блока в view: описание base с параметрами ini и камерой комнаты; state - состояние
// экземпляра обхода
void CollectRoomLayer(CollectedView& view, Room* room, BlockBase* block, const RoomRenderParams& ini, int flags, const RenderView& base, const ModelInstanceState* state = nullptr);
void DrawRoomLayer(const CollectedView& view, Room* room, BlockBase* block, int flags, Renderer* renderer);

// 0x510970 - грузит ресурс-модуль <moduleName>15.res/16.res в GameModule и добавляет его в список игры.
// Потребители: загрузчик игры и StartGameFromMenu
DoubleLinkedNode* LoadResModule(const char* subFolder, const char* moduleName);
