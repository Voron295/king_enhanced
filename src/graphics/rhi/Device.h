#pragma once
#include "graphics/rhi/Programs.h"
#include "graphics/rhi/RhiTypes.h"
#include "graphics/rhi/SceneShaderKey.h"

namespace rhi {

// Настройка render.persistentBuffers не 0: бэкенд может держать динамические буферы
// постоянно отображёнными, где драйвер это умеет
inline bool gAllowPersistentBuffers = true;
// render.persistentBuffers = 2: постоянное отображение и на настольном OpenGL (проверка
// колец на ПК)
inline bool gDesktopPersistentBuffers = false;
// Настройка render.dumpShaders: собранные варианты программы сцены дописываются в
// shader_variants.txt (для tools/shader_check)
inline bool gDumpShaderVariants = false;
// Настройка render.thread: 0 - бэкенд вызывается напрямую; 1 - команды исполняет поток
// рендера; 2 - команды записываются и проигрываются в том же потоке (отладка)
inline uint32 gRenderThread = 0;
// Настройка render.commandLogFrames: число первых кадров, команды которых пишутся в журнал
// render_commands.log при thread != 0
inline uint32 gCommandLogFrames = 0;

// Низкоуровневое устройство рендера. Команды исполняются сразу, в порядке вызова.
// Привязки, совпадающие с уже выставленными, бэкенд может пропускать
class Device {
public:
    virtual ~Device() = default;

    virtual bool Init(const WindowHandles& window) = 0;
    // Освобождает все объекты; хэндлы после этого пусты
    virtual void Shutdown()                        = 0;
    virtual Backend GetBackend() const             = 0;
    virtual NativeHandles GetNativeHandles() const = 0;
    // Контекст родного API становится текущим в вызывающем потоке либо отпускается
    // им: для обёртки, исполняющей команды в своём потоке. false - родной API отказал
    virtual bool SetContextCurrent(bool /*current*/) { return true; }
    // Поток рендера держит контекст на время исполнения команд и обмена: на macOS
    // поверхность окна после его изменения обновляет главный поток
    virtual void LockContext(bool /*lock*/) {}
    // Динамические буферы постоянно отображены, и запись в них ждёт видеокарту,
    // пока та читает два прошлых кадра
    virtual bool HasPersistentBuffers() const { return false; }
    // Кратность начала участка ConstantStream в SetConstantBuffer
    virtual uint32 GetConstantAlignment() const { return 256; }
    // CreateSrgbView работает; известно после Init
    virtual bool SupportsSrgbViews() const { return false; }

    // --- ресурсы ---
    // initialData обязателен для Static
    virtual Buffer CreateBuffer(const BufferDesc& desc, const void* initialData) = 0;
    virtual Texture CreateTexture(const TextureDesc& desc)                       = 0;
    virtual Sampler CreateSampler(const SamplerDesc& desc)                       = 0;
    virtual Program CreateProgram(ProgramId id)                                  = 0;
    // Программа Scene3D под состояние стадий; бэкенд без вариантов отдаёт общую
    virtual Program CreateSceneProgram(const SceneShaderKey& key) = 0;
    // Одинаковые описания дают общие объекты состояния
    virtual Pipeline CreatePipeline(const PipelineDesc& desc) = 0;
    // Вид для выборки текстуры с kTextureSrgbView: те же данные с переводом
    // из sRGB в линейный. Удаляется DestroyTexture и не мешает удалить исходную.
    // Отказ при SupportsSrgbViews определяется только описанием текстуры
    virtual Texture CreateSrgbView(Texture texture) = 0;
    virtual void DestroyBuffer(Buffer buffer)       = 0;
    virtual void DestroyTexture(Texture texture)    = 0;

    // --- запись и чтение ---
    // Указатель на байт offset; размер - до конца записываемой области
    virtual void* MapBuffer(Buffer buffer, uint32 offset, uint32 size, MapMode mode) = 0;
    virtual void UnmapBuffer(Buffer buffer)                                          = 0;
    // Уровень 0 целиком (у массива и куба - слой 0), строки сверху вниз
    virtual void UpdateTexture(Texture texture, const void* data, uint32 pitch) = 0;
    // Прямоугольник уровня 0, строки сверху вниз; не для kTextureStream
    virtual void UpdateTextureRegion(Texture texture, uint32 x, uint32 y, uint32 width, uint32 height, const void* data, uint32 pitch) = 0;
    // Только kTextureStream: уровень 0 целиком, прежнее содержимое теряется
    virtual bool MapTexture(Texture texture, MappedData* mapped) = 0;
    virtual void UnmapTexture(Texture texture)                   = 0;
    virtual void GenerateMips(Texture texture)                   = 0;
    // Текстуры одного типа, размера и формата, уровень 0 всех слоёв; цвет или
    // глубина. Мипы, копия и чтение текстуры цели открытого прохода запрещены
    virtual void CopyTexture(Texture dst, Texture src) = 0;
    // Только kTextureReadback: уровень 0 слоя 0, ждёт окончания всех отрисовок
    // в текстуру. Глубина читается только не в GLES
    virtual bool MapReadback(Texture texture, MappedData* mapped) = 0;
    virtual void UnmapReadback(Texture texture)                   = 0;

    // --- цели и проходы ---
    // Текстуры цели уничтожаются после неё
    virtual RenderTarget CreateRenderTarget(const RenderTargetDesc& desc) = 0;
    virtual void DestroyRenderTarget(RenderTarget target)                 = 0;
    // Цель вывода в окно; хэндл не меняется при смене размера
    virtual RenderTarget GetWindowTarget() const = 0;
    // Вне прохода
    virtual bool ResizeBackBuffer(uint32 width, uint32 height) = 0;
    // Отрисовка и очистка идут только внутри прохода, проходы не вкладываются.
    // Текстуры цели отвязываются от входов шейдеров
    virtual void BeginPass(RenderTarget target, const PassActions& actions) = 0;
    virtual void EndPass()                                                  = 0;
    // Сохранение вложений открытого прохода, когда его последнее использование
    // выясняется уже после BeginPass
    virtual void SetPassStore(StoreAction colorStore, StoreAction depthStore) = 0;
    // Вложения цели открытого прохода целиком; прямоугольник очищается отрисовкой.
    // ClearColor - все цветовые вложения, ClearColorTarget - одно по номеру
    virtual void ClearColor(const float* rgba)                     = 0;
    virtual void ClearColorTarget(uint32 index, const float* rgba) = 0;
    virtual void ClearDepth(float z)                               = 0;
    // BeginPass выставляет вьюпорт на всю цель с глубиной [0, 1], отсечения нет
    virtual void SetViewport(const Viewport& viewport) = 0;

    // --- отрисовка ---
    virtual void SetPipeline(Pipeline pipeline)                = 0;
    virtual void SetVertexBuffer(Buffer buffer, uint32 stride) = 0;
    virtual void SetIndexBuffer(Buffer buffer)                 = 0;
    // size == 0 - буфер целиком; участок задаётся только у ConstantStream
    virtual void SetConstantBuffer(uint32 stages, uint32 slot, Buffer buffer, uint32 offset, uint32 size) = 0;
    virtual void SetTextures(uint32 first, uint32 count, const Texture* textures)                         = 0;
    virtual void SetSamplers(uint32 first, uint32 count, const Sampler* samplers)                         = 0;
    virtual void Draw(uint32 vertexCount, uint32 firstVertex)                                             = 0;
    // Индексы лежат в [0, vertexCount) относительно baseVertex
    virtual void DrawIndexed(uint32 indexCount, uint32 firstIndex, int32 baseVertex, uint32 vertexCount) = 0;

    // Вне прохода
    virtual void Present(bool vsync) = 0;
    // Кто-то посторонний (imgui) трогал состояние родного API
    virtual void InvalidateState() = 0;

    using NativeCallback = void (*)(void* context);
    // Работа с родным API мимо устройства (imgui) там, где исполняются команды, в их
    // порядке. wait - вернуться после исполнения; без него context должен жить до
    // возврата из Present следующего кадра
    virtual void RunNative(NativeCallback callback, void* context, bool wait) {
        (void)wait;
        callback(context);
    }
};

// nullptr - бэкенд не собран под эту платформу. При gRenderThread != 0 бэкенд
// обёрнут записью команд
Device* CreateDevice(Backend backend);

} // namespace rhi
