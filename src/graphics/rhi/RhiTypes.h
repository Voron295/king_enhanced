#pragma once
#include "core/common.h"

// Соглашения интерфейса - как в D3D: начало координат текстур, целей и вьюпорта -
// левый верхний угол, строки в памяти идут сверху вниз, глубина в [0, 1], центр
// пикселя на .5, лицевая грань обходится по часовой стрелке. Бэкенд с другими
// соглашениями (GL: начало внизу, глубина в [-1, 1]) прячет разницу у себя
namespace rhi {

// Хэндлы - номера в таблицах бэкенда, 0 - пусто
struct Buffer {
    uint32 mId {};
    bool IsValid() const { return mId != 0; }
};

struct Texture {
    uint32 mId {};
    bool IsValid() const { return mId != 0; }
    bool operator==(const Texture& other) const { return mId == other.mId; }
};

struct Sampler {
    uint32 mId {};
    bool IsValid() const { return mId != 0; }
};

struct Program {
    uint32 mId {};
    bool IsValid() const { return mId != 0; }
};

struct Pipeline {
    uint32 mId {};
    bool IsValid() const { return mId != 0; }
};

struct RenderTarget {
    uint32 mId {};
    bool IsValid() const { return mId != 0; }
    bool operator==(const RenderTarget& other) const { return mId == other.mId; }
};

enum class Backend : uint8 {
    D3D11,
    // OpenGL 3.3 core
    OpenGL,
    // OpenGL ES 3.0
    OpenGLES,
};

// Окно, в которое выводится кадр
struct WindowHandles {
    void* mNative {}; // HWND на Windows
    void* mSdl {};    // SDL_Window*
};

// Объекты родного API для imgui; больше никто их не трогает.
// D3D11: ID3D11Device* и ID3D11DeviceContext*; GL: mContext - SDL_GLContext
struct NativeHandles {
    void* mDevice {};
    void* mContext {};
};

// Память пикселя и порядок каналов - как у одноимённых форматов DXGI
enum class Format : uint8 {
    BGRA8,
    RGBA8,
    D24S8,
    // Выборка переводит цвет из sRGB в линейный, запись - обратно
    RGBA8Srgb,
    RGB10A2,
    // Без знака и альфы
    R11G11B10F,
    RGBA16F,
    D32F,
    // Данные для чтения шейдером по текселю, без фильтрации: float и целые без знака
    RGBA32F,
    R32UI,
    R16UI,
};

inline bool IsDepthFormat(Format format) {
    return format == Format::D24S8 || format == Format::D32F;
}

// Байт на пиксель в памяти процессора (заливка и чтение)
inline uint32 FormatBytes(Format format) {
    switch (format) {
        case Format::RGBA16F:
            return 8;
        case Format::RGBA32F:
            return 16;
        case Format::R16UI:
            return 2;
        default:
            return 4;
    }
}

// Выборка только точечная: фильтрация формату недоступна (GLES) или бессмысленна
inline bool IsTexelFormat(Format format) {
    return format == Format::RGBA32F || format == Format::R32UI || format == Format::R16UI;
}

enum TextureFlags : uint32 {
    kTextureSampled      = 0x01,
    kTextureRenderTarget = 0x02,
    kTextureDepth        = 0x04,
    kTextureGenerateMips = 0x08,
    // Уровень 0 целиком переписывается процессором через MapTexture
    kTextureStream = 0x10,
    // Синхронное чтение процессором через MapReadback
    kTextureReadback = 0x20,
    // Двумерная BGRA8 и RGBA8: к текстуре можно получить вид с переводом sRGB в
    // линейный (CreateSrgbView); обычная выборка остаётся прежней
    kTextureSrgbView = 0x40,
};

enum class TextureType : uint8 {
    Tex2D,
    Tex2DArray,
    // Шесть граней в порядке +X, -X, +Y, -Y, +Z, -Z
    Cube,
};

struct TextureDesc {
    uint32 mWidth {};
    uint32 mHeight {};
    uint32 mMipLevels {1};
    Format mFormat {Format::BGRA8};
    uint32 mFlags {};
    TextureType mType {TextureType::Tex2D};
    // Слоёв массива; у куба всегда 6
    uint32 mLayers {1};
};

constexpr uint32 kMaxColorTargets = 4;

// Вложение цели: слой массива или грань куба и уровень мипа
struct TargetAttachment {
    Texture mTexture;
    uint16 mLayer {};
    uint8 mLevel {};

    TargetAttachment() = default;
    TargetAttachment(Texture texture, uint16 layer = 0, uint8 level = 0)
        : mTexture(texture), mLayer(layer), mLevel(level) {}
};

// Цвета - текстуры с kTextureRenderTarget подряд с нулевого, глубина - с
// kTextureDepth. Цвета или глубина могут отсутствовать, размеры вложений совпадают
struct RenderTargetDesc {
    TargetAttachment mColor[kMaxColorTargets];
    TargetAttachment mDepth;
};

// Содержимое вложения цели в начале прохода
enum class LoadAction : uint8 {
    Load,
    Clear,
    // Прежнее содержимое не нужно
    DontCare,
};

// Содержимое вложения цели после прохода
enum class StoreAction : uint8 {
    Keep,
    // Содержимое больше не нужно
    Discard,
};

// Цветовые действия и цвет очистки - для всех цветовых вложений
struct PassActions {
    LoadAction mColorLoad {LoadAction::Load};
    StoreAction mColorStore {StoreAction::Keep};
    float mClearColor[4] {0.0f, 0.0f, 0.0f, 1.0f};
    LoadAction mDepthLoad {LoadAction::Load};
    StoreAction mDepthStore {StoreAction::Keep};
    float mClearDepth {1.0f};
};

enum class IndexFormat : uint8 {
    Uint16,
    Uint32,
};

enum class BufferBind : uint8 {
    Vertex,
    Index,
    Constant,
    // Блоки констант, записываемые по кругу (NoOverwrite кусками, Discard в начале
    // круга) и привязываемые участками; только Dynamic
    ConstantStream,
};

enum class BufferUsage : uint8 {
    Static,
    // Пишется процессором через MapBuffer
    Dynamic,
};

struct BufferDesc {
    uint32 mSize {};
    BufferBind mBind {BufferBind::Vertex};
    BufferUsage mUsage {BufferUsage::Dynamic};
};

enum class MapMode : uint8 {
    // Прежнее содержимое буфера больше не нужно
    Discard,
    // Запись только в ещё не использованную отрисовками часть буфера
    NoOverwrite,
};

struct MappedData {
    void* mData {};
    uint32 mPitch {}; // байт на строку
};

enum class Filter : uint8 {
    Point,
    Linear,
};

enum class Address : uint8 {
    Wrap,
    Clamp,
};

enum class CompareFunc : uint8 {
    Never,
    Less,
    Equal,
    LessEqual,
    Greater,
    NotEqual,
    GreaterEqual,
    Always,
};

struct SamplerDesc {
    Filter mMin {Filter::Linear};
    Filter mMag {Filter::Linear};
    Filter mMip {Filter::Linear};
    // false - выборка только из уровня 0
    bool mMipmaps {true};
    // Адрес по u и v
    Address mAddressU {Address::Clamp};
    Address mAddressV {Address::Clamp};
    // 1 - без анизотропии
    uint8 mMaxAnisotropy {1};
    // Сэмплер сравнения для текстур глубины: выборка - доля прошедших сравнение
    // "опорное mCompareFunc значение текстуры"
    bool mCompare {};
    CompareFunc mCompareFunc {CompareFunc::LessEqual};
};

enum class BlendFactor : uint8 {
    Zero,
    One,
    SrcAlpha,
    InvSrcAlpha,
};

enum ColorWrite : uint8 {
    kWriteRed   = 0x1,
    kWriteGreen = 0x2,
    kWriteBlue  = 0x4,
    kWriteAlpha = 0x8,
    kWriteRgb   = 0x7,
    kWriteAll   = 0xF,
};

struct BlendState {
    bool mEnable {};
    BlendFactor mSrcColor {BlendFactor::One};
    BlendFactor mDstColor {BlendFactor::Zero};
    BlendFactor mSrcAlpha {BlendFactor::One};
    BlendFactor mDstAlpha {BlendFactor::Zero};
    uint8 mWriteMask {kWriteAll};
};

struct DepthState {
    bool mTest {};
    bool mWrite {};
    CompareFunc mFunc {CompareFunc::LessEqual};
};

enum class CullMode : uint8 {
    None,
    Front,
    Back,
};

// Смещение глубины: mDepthBias - в наименьших шагах формата глубины,
// mSlopeBias - множитель наибольшего наклона грани
struct RasterState {
    CullMode mCull {CullMode::None};
    int32 mDepthBias {};
    float mSlopeBias {};
    // false - глубина за ближней и дальней плоскостями зажимается до границ
    // (нет в GLES)
    bool mDepthClip {true};
};

enum class Topology : uint8 {
    Points,
    Lines,
    LineStrip,
    Triangles,
    TriangleStrip,
};

// Смысл атрибута вершины; номер отличает однотипные (два цвета, четыре набора UV)
enum class VertexSemantic : uint8 {
    Position,
    Normal,
    Color,
    TexCoord,
};

enum class AttribFormat : uint8 {
    Float2,
    Float3,
    Float4,
    // Четыре байта в памяти: синий, зелёный, красный, альфа
    UByte4NormBgra,
};

struct VertexAttrib {
    VertexSemantic mSemantic {};
    uint8 mSemanticIndex {};
    AttribFormat mFormat {};
    uint16 mOffset {};
};

constexpr uint32 kMaxVertexAttribs = 8;

// mCount == 0 - вершины без входного буфера, по номеру вершины
struct VertexLayout {
    uint16 mStride {};
    uint8 mCount {};
    VertexAttrib mAttribs[kMaxVertexAttribs] {};
};

struct PipelineDesc {
    Program mProgram;
    VertexLayout mLayout;
    BlendState mBlend;
    DepthState mDepth;
    RasterState mRaster;
    Topology mTopology {Topology::Triangles};
};

struct Viewport {
    float mX {};
    float mY {};
    float mWidth {};
    float mHeight {};
    float mMinDepth {};
    float mMaxDepth {1.0f};
};

enum ShaderStage : uint32 {
    kStageVertex = 0x1,
    kStagePixel  = 0x2,
};

} // namespace rhi
