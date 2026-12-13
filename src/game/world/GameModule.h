#pragma once
#include "core/DoubleLinkedNode.h"
#include "core/common.h"
#include "platform/FileMapping.h"

#include <atomic>
#include <iostream>

class BlockBase;
class BlockRoom;
class CollectedView;
class GfxSurface;
struct RenderView;
class BlockSpace;
class Renderer;
class Room;
class RoomRenderParams;
class Texture;
class Material;
class OverlayModule;
class Sound;
struct GraphicsPalette;
class Mask;
class StreamManager;
class StaticMeshArena;

// Модуль игры: пара .b3d + .res
class GameModule : public DoubleLinkedNode {
public:
    // Формат файла ресурсов (аргумент flags LoadRes)
    enum : int32 {
        kResFormatText   = 1, // .pro
        kResFormatBinary = 2, // .res
        kResFormatPacked = 3  // .rmp, читается через отображение файла в память
    };

    // Маркеры секции блоков .b3d
    enum : int32 {
        kB3dSectionBegin = 111,
        kB3dSectionEnd   = 222,
        kB3dBlockBegin   = 333,
        kB3dListEnd      = 444, // конец списка детей; между блоками верхнего уровня пропускается
        kB3dBlockEnd     = 555
    };

    // Биты mFileSystemFlags
    enum : int {
        kFsMapped = 0x1 // загрузчики читают из mPackedFile
    };

    FILE* mFile {};
    platform::FileMapping mPackedFile; // *.rmp
    StreamManager* mStreamManager {};
    // Прогресс-колбэк загрузки (рисует полосу): тикается на блоках b3d,
    // ресурсах .res и текстурах; копия TheGame/SceneElement mDrawLoadingBarFunc
    void (*mLoadProgressCallback)(void) {};
    char* mModuleName {};
    BlockRoom* mRoomBlocks {};
    // Список блоков типа Space (Space-блоки хранятся отдельно от mRoomBlocks)
    BlockSpace* mSpaceBlocks {};
    int mMaterialCount {};
    Material* mMaterials {};
    int mTextureFilesCount {};
    Texture** mTextureFiles {};
    int mBackFileCount {};
    Texture** mBackFiles {};
    int mPaletteFileCount {};
    GraphicsPalette** mPaletteTextures {};
    int mMaskCount {};
    Mask** mMasks {};
    int mSoundCount {};
    Sound** mSounds {};
    // Список Room-наблюдателей (спец-тип 1 в .b3d); голова - последняя добавленная
    Room* mRooms {};
    char** mEffectsNames {};
    char** mEffects2 {};
    int mEffectCount {};
    OverlayModule* mOvlFile {};
    int mMainPaletteId {};
    // Счётчик кадров головного модуля: отдаётся рендеру как маркер кадра
    int32 mFrameCounter {};
    int mFileSystemFlags {};
    int32 mRoadSurfaceMat[6] {};
    // Статические буферы моделей модуля
    StaticMeshArena* mStaticMeshes {};
    // Модуль грузится в фоновом потоке: он уже в списке модулей, но дерево и
    // арена ещё строятся, обход списка модулей его не рисует. Ставится до
    // включения в список, снимается в потоке устройства на стадии 2 загрузки
    std::atomic<bool> mBackgroundLoading {};
    bool IsBackgroundLoading() const { return mBackgroundLoading.load(std::memory_order_acquire); }
    void SetBackgroundLoading(bool loading) { mBackgroundLoading.store(loading, std::memory_order_release); }

    GameModule() = default;
    // 0x5EA820 - имя копируется
    GameModule(const char* name);
    ~GameModule() override;

    // 0x5ED650 - загрузка .b3d: заголовок, секция материалов, секция блоков (маркеры kB3d*);
    // 1/0, ошибки не логируются
    int LoadB3D(FILE* f);
    // 0x5ED600 - добавляет блок верхнего уровня в списки модуля (Space - отдельно)
    void AddBlockSpace(BlockBase* block);
    // 0x5EACA0 - обход двух верхнеуровневых списков блоков (mRoomBlocks, mSpaceBlocks)
    // виртуальным TraverseTree; результат последнего вызова не используется
    int TraverseTree(int (*callback)(BlockBase*, void*), void* context);

    // 0x5EF340 - поиск блока по точному имени в дереве модуля. Возвращает последнее совпадение:
    // callback всегда отдаёт -1, обход не рвётся
    BlockBase* FindBlockByName(const char* name);

    // 0x5EA930 - стыковка дорог всех комнат модуля с соседними
    void LinkRoadsInAllRooms();

    // 0x5EB220 - рендер комнаты: ApplyIniParams её root-блока и отрисовка ovl-слоя модуля (если есть)
    Room* RenderRoom(Room* room, RoomRenderParams* ini, int32 pass, const RenderView& base, CollectedView& view, Renderer* renderer);
    // 0x5EAEE0 - слой фонового террейна (back-file) с развёрткой по углам обзора комнаты
    void RenderTerrainLayer(Room* room, float yaw, float pitch, float fov, GfxSurface* surface, RoomRenderParams* ini);

    // nullptr при успехе или строка ошибки: имя проблемного ресурса / "num materials" /
    // resBuff "illegal keyword %s"
    const char* LoadRes(const char* subFolder, FILE* File, int flags, const char* path);
    // 0x5E93C0 - по имени файла; возврат - результат разбора заголовка
    static int LoadMaskFromFile(Mask* mask, const char* path);
    static bool LoadMaskFromFile(Mask* mask, FILE* File, int size, char* mappedFile);
    static Mask* CreateMaskNoLoad(const char* path);
    static Mask* CreateMask(FILE* f, int size);
    static Texture* LoadTextureFromFile(const char* path);
    static Texture* LoadTextureFromFile(FILE* f, const char* name, int flags);
    static GraphicsPalette* LoadPaletteFromFile(const char* path);
    static GraphicsPalette* LoadPaletteFromFile(FILE* f);
};

// Значения gModuleLoadingError
enum : int32 {
    kLoadErrorNone         = 0,
    kLoadErrorFileNotFound = 1,
    kLoadErrorNoMemory     = 2,
    kLoadErrorFormat       = 3, // неподдерживаемая глубина текстуры
};
// 0x7218DC - код последней ошибки загрузки модуля или ресурса
inline int32 gModuleLoadingError = kLoadErrorNone;

// 0x5EF4F0 - поиск материала модуля по имени; outIndex пишется только при успехе; nullptr - не найден
Material* FindModuleMaterial(const char* name, GameModule* module, int* outIndex);

// 0x4C4860 - тот же поиск без выдачи индекса
Material* GetMaterialByName(const char* name, GameModule* module);
