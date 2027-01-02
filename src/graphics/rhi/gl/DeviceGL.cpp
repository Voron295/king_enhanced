#include "graphics/rhi/gl/DeviceGL.h"

#include "core/Log.h"
#include "graphics/rhi/FrameCounters.h"
#include "graphics/rhi/PipelineKeys.h"
#include "graphics/rhi/gl/ShadersGL.h"

#include <SDL3/SDL_video.h>
#ifdef SDL_PLATFORM_MACOS
#include <OpenGL/OpenGL.h>
#endif
#include <cmath>
#include <cstdio>
#include <cstring>

namespace rhi {

namespace {

// Список собранных вариантов программы сцены при render.dumpShaders
const char kShaderVariantsFile[] = "shader_variants.txt";

struct SamplerUnit {
    const char* mName;
    GLint mUnit;
};

// texNFull - те же текстуры стадий в полной точности (карта смещений в GLSL ES)
const SamplerUnit kSamplerUnits[] = {
    {"tex0", 0},
    {"tex1", 1},
    {"tex2", 2},
    {"tex3", 3},
    {"tex4", 4},
    {"tex5", 5},
    {"tex6", 6},
    {"tex7", 7},
    {"tex8", 8},
    {"tex9", 9},
    {"tex10", 10},
    {"tex11", 11},
    {"tex12", 12},
    {"tex13", 13},
    {"tex14", 14},
    {"tex15", 15},
    {"tex0Full", 0},
    {"tex1Full", 1},
    {"tex2Full", 2},
    {"frameTex", 0},
    {"spriteTex", 0},
};

struct UniformBlock {
    const char* mName;
    GLuint mSlot;
    GLint mSize;
};

const UniformBlock kUniformBlocks[] = {
    {"SceneView", kSceneBlockView, static_cast<GLint>(sizeof(SceneViewConstants))},
    {"SceneEnvironment", kSceneBlockEnvironment, static_cast<GLint>(sizeof(SceneEnvironmentConstants))},
    {"SceneMaterial", kSceneBlockMaterial, static_cast<GLint>(sizeof(SceneMaterialConstants))},
    {"SceneObject", kSceneBlockObject, static_cast<GLint>(sizeof(SceneObjectConstants))},
    {"SceneFrame", kSceneBlockFrame, static_cast<GLint>(sizeof(SceneFrameConstants))},
    {"DeferredLighting", 0, static_cast<GLint>(sizeof(DeferredConstants))},
    {"DeferredDebug", 0, static_cast<GLint>(sizeof(DeferredDebugConstants))},
    {"DeferredReflect", 0, static_cast<GLint>(sizeof(DeferredReflectConstants))},
    {"EnvFilter", 0, static_cast<GLint>(sizeof(EnvFilterConstants))},
    {"EnvReflectLights", kEnvReflectLightSlot, static_cast<GLint>(sizeof(EnvReflectLightConstants))},
    {"SceneWater", kSceneWaterSlot, static_cast<GLint>(sizeof(SceneWaterConstants))},
    {"ScenePuddles", kScenePuddleSlot, static_cast<GLint>(sizeof(ScenePuddleConstants))},
    {"SceneLights", kSceneBlockLights, static_cast<GLint>(sizeof(SceneLightsConstants))},
    {"InteriorShadow", kInteriorShadowConstantSlot, static_cast<GLint>(sizeof(InteriorShadowConstants))},
    {"DeferredShadows", kShadowConstantSlot, static_cast<GLint>(sizeof(ShadowConstants))},
    {"RhiTestSlots", kRhiTestConstantSlot, static_cast<GLint>(sizeof(RhiTestSlotConstants))},
};

GLenum ToGl(BlendFactor factor) {
    switch (factor) {
        case BlendFactor::Zero:
            return GL_ZERO;
        case BlendFactor::One:
            return GL_ONE;
        case BlendFactor::SrcAlpha:
            return GL_SRC_ALPHA;
        case BlendFactor::InvSrcAlpha:
            return GL_ONE_MINUS_SRC_ALPHA;
    }
    return GL_ONE;
}

struct GlFormat {
    GLenum mInternal {};
    // Данные заливки и чтения; BGRA8 в GLES переставляется на процессоре
    GLenum mFormat {};
    GLenum mType {};
};

GlFormat ToGl(Format format, bool es) {
    switch (format) {
        case Format::BGRA8:
            return {GL_RGBA8, static_cast<GLenum>(es ? GL_RGBA : GL_BGRA), GL_UNSIGNED_BYTE};
        case Format::RGBA8:
            return {GL_RGBA8, GL_RGBA, GL_UNSIGNED_BYTE};
        case Format::RGBA8Srgb:
            return {GL_SRGB8_ALPHA8, GL_RGBA, GL_UNSIGNED_BYTE};
        case Format::RGB10A2:
            return {GL_RGB10_A2, GL_RGBA, GL_UNSIGNED_INT_2_10_10_10_REV};
        case Format::R11G11B10F:
            return {GL_R11F_G11F_B10F, GL_RGB, GL_UNSIGNED_INT_10F_11F_11F_REV};
        case Format::RGBA16F:
            return {GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT};
        case Format::D24S8:
            return {GL_DEPTH24_STENCIL8, GL_DEPTH_STENCIL, GL_UNSIGNED_INT_24_8};
        case Format::D32F:
            return {GL_DEPTH_COMPONENT32F, GL_DEPTH_COMPONENT, GL_FLOAT};
        case Format::RGBA32F:
            return {GL_RGBA32F, GL_RGBA, GL_FLOAT};
        case Format::R32UI:
            return {GL_R32UI, GL_RED_INTEGER, GL_UNSIGNED_INT};
        case Format::R16UI:
            return {GL_R16UI, GL_RED_INTEGER, GL_UNSIGNED_SHORT};
    }
    return {};
}

GLenum TextureTarget(TextureType type) {
    switch (type) {
        case TextureType::Tex2D:
            return GL_TEXTURE_2D;
        case TextureType::Tex2DArray:
            return GL_TEXTURE_2D_ARRAY;
        case TextureType::Cube:
            return GL_TEXTURE_CUBE_MAP;
    }
    return GL_TEXTURE_2D;
}

GLenum ToGl(Topology topology) {
    switch (topology) {
        case Topology::Points:
            return GL_POINTS;
        case Topology::Lines:
            return GL_LINES;
        case Topology::LineStrip:
            return GL_LINE_STRIP;
        case Topology::Triangles:
            return GL_TRIANGLES;
        case Topology::TriangleStrip:
            return GL_TRIANGLE_STRIP;
    }
    return GL_TRIANGLES;
}

GLuint AttribLocation(const VertexAttrib& attrib) {
    switch (attrib.mSemantic) {
        case VertexSemantic::Position:
            return 0;
        case VertexSemantic::Normal:
            return 1;
        case VertexSemantic::Color:
            return 2 + attrib.mSemanticIndex;
        case VertexSemantic::TexCoord:
            return 4 + attrib.mSemanticIndex;
    }
    return 0;
}

// Кусков в кольце констант: запас на три кадра с сотнями отрисовок (поток рендера
// исполняет кадр, пока пишется следующий)
constexpr uint32 kConstantRingSlots = 2048;

constexpr GLbitfield kPersistentAccess = GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT;

template <typename T>
void LoadMissingFunction(T& function, const char* name) {
    if (!function) {
        function = reinterpret_cast<T>(SDL_GL_GetProcAddress(name));
    }
}

uint32 FullMipCount(uint32 width, uint32 height) {
    uint32 levels = 1;
    for (uint32 size = width > height ? width : height; size > 1; size >>= 1) {
        ++levels;
    }
    return levels;
}

} // namespace

DeviceGL::DeviceGL(bool es)
    : mEs(es) {
}

DeviceGL::~DeviceGL() {
    Shutdown();
}

bool DeviceGL::Init(const WindowHandles& window) {
    if (mContext) {
        return true;
    }
    SDL_Window* const sdlWindow = static_cast<SDL_Window*>(window.mSdl);
    if (!sdlWindow || !(SDL_GetWindowFlags(sdlWindow) & SDL_WINDOW_OPENGL)) {
        DebugLog("OpenGL: the window was created without OpenGL support");
        return false;
    }
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, mEs ? SDL_GL_CONTEXT_PROFILE_ES : SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, mEs ? 0 : 3);
    SDL_GLContext context = SDL_GL_CreateContext(sdlWindow);
    if (!context) {
        DebugLog("OpenGL: context was not created: %s", SDL_GetError());
        return false;
    }
    mWindow  = sdlWindow;
    mContext = context;
    if (!SDL_GL_MakeCurrent(sdlWindow, context) || !mGl.Load(mEs)) {
        Shutdown();
        return false;
    }
    GLint major = 0;
    GLint minor = 0;
    mGl.GetIntegerv(GL_MAJOR_VERSION, &major);
    mGl.GetIntegerv(GL_MINOR_VERSION, &minor);
    const char* const version  = reinterpret_cast<const char*>(mGl.GetString(GL_VERSION));
    const char* const renderer = reinterpret_cast<const char*>(mGl.GetString(GL_RENDERER));
    DebugLog("OpenGL: %s, %s", version ? version : "?", renderer ? renderer : "?");
    if (major < 3 || (!mEs && major == 3 && minor < 3)) {
        DebugLog("OpenGL: version %d.%d is too old", major, minor);
        Shutdown();
        return false;
    }
    // Список расширений - у созданного контекста; в ядре 4.6 анизотропия есть без расширения
    bool anisotropy  = !mEs && (major > 4 || (major == 4 && minor >= 6));
    bool invalidate  = mEs || major > 4 || (major == 4 && minor >= 3);
    bool storage     = !mEs && (major > 4 || (major == 4 && minor >= 2));
    bool textureView = !mEs && (major > 4 || (major == 4 && minor >= 3));
    if (mEs && (major > 3 || minor >= 2)) {
        LoadMissingFunction(mGl.DrawElementsBaseVertex, "glDrawElementsBaseVertex");
        LoadMissingFunction(mGl.DrawRangeElementsBaseVertex, "glDrawRangeElementsBaseVertex");
    }
    GLint extensions = 0;
    mGl.GetIntegerv(GL_NUM_EXTENSIONS, &extensions);
    for (GLint i = 0; i < extensions; ++i) {
        const char* const name = reinterpret_cast<const char*>(mGl.GetStringi(GL_EXTENSIONS, static_cast<GLuint>(i)));
        if (!name) {
            continue;
        }
        if (strcmp(name, "GL_EXT_texture_filter_anisotropic") == 0 || strcmp(name, "GL_ARB_texture_filter_anisotropic") == 0) {
            anisotropy = true;
        } else if (mEs && (strcmp(name, "GL_EXT_draw_elements_base_vertex") == 0 || strcmp(name, "GL_OES_draw_elements_base_vertex") == 0)) {
            const bool ext = name[3] == 'E';
            LoadMissingFunction(mGl.DrawElementsBaseVertex, ext ? "glDrawElementsBaseVertexEXT" : "glDrawElementsBaseVertexOES");
            LoadMissingFunction(mGl.DrawRangeElementsBaseVertex, ext ? "glDrawRangeElementsBaseVertexEXT" : "glDrawRangeElementsBaseVertexOES");
        } else if (mEs && strcmp(name, "GL_EXT_buffer_storage") == 0) {
            mBufferStorage = reinterpret_cast<PFNGLBUFFERSTORAGEPROC>(SDL_GL_GetProcAddress("glBufferStorageEXT"));
        } else if (!mEs && gDesktopPersistentBuffers && strcmp(name, "GL_ARB_buffer_storage") == 0) {
            mBufferStorage = reinterpret_cast<PFNGLBUFFERSTORAGEPROC>(SDL_GL_GetProcAddress("glBufferStorage"));
        } else if (strcmp(name, "GL_ARB_invalidate_subdata") == 0) {
            invalidate = true;
        } else if (!mEs && strcmp(name, "GL_ARB_texture_storage") == 0) {
            storage = true;
        } else if (!mEs && strcmp(name, "GL_ARB_texture_view") == 0) {
            textureView = true;
        }
    }
    if (storage && textureView) {
        LoadMissingFunction(mGl.TexStorage2D, "glTexStorage2D");
        LoadMissingFunction(mGl.TextureView, "glTextureView");
    }
    mSrgbViews = mGl.TexStorage2D && mGl.TextureView && ProbeSrgbView();
    if (invalidate) {
        mInvalidateFramebuffer = reinterpret_cast<PFNGLINVALIDATEFRAMEBUFFERPROC>(SDL_GL_GetProcAddress("glInvalidateFramebuffer"));
    }
    mHasAnisotropy   = false;
    mTextureSampling = false;
    mMaxAnisotropy   = 1.0f;
    if (anisotropy) {
        mGl.GetFloatv(GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT, &mMaxAnisotropy);
        mHasAnisotropy   = mMaxAnisotropy > 1.0f && ProbeSamplerAnisotropy();
        mTextureSampling = mMaxAnisotropy > 1.0f && !mHasAnisotropy && ProbeTextureAnisotropy();
    }
    GLint alignment = 0;
    mGl.GetIntegerv(GL_UNIFORM_BUFFER_OFFSET_ALIGNMENT, &alignment);
    mUniformAlignment            = alignment > 0 ? static_cast<uint32>(alignment) : 256;
    const char* const baseVertex = mGl.DrawRangeElementsBaseVertex ? "range" : (mGl.DrawElementsBaseVertex ? "yes" : "no");
    DebugLog("OpenGL: anisotropy %s (%.0f), base vertex %s, persistent buffers %s, invalidate %s, sRGB views %s", mHasAnisotropy ? "yes" : (mTextureSampling ? "texture" : "no"), mMaxAnisotropy, baseVertex, mBufferStorage ? "yes" : "no", mInvalidateFramebuffer ? "yes" : "no", SupportsSrgbViews() ? "yes" : "no");
    TargetEntry windowTarget;
    windowTarget.mWindow = true;
#ifdef SDL_PLATFORM_IOS
    // Кадрового буфера 0 у UIKit нет: окно рисуется в буфер, созданный SDL
    windowTarget.mFramebuffer = static_cast<GLuint>(SDL_GetNumberProperty(SDL_GetWindowProperties(sdlWindow), SDL_PROP_WINDOW_UIKIT_OPENGL_FRAMEBUFFER_NUMBER, 0));
#endif
    mWindowTarget = RenderTarget {mTargets.Add(windowTarget)};
    InvalidateState();
    // Выборка из куба без швов на рёбрах граней: в GLES 3.0 и D3D11 она всегда такая
    if (!mEs) {
        mGl.Enable(GL_TEXTURE_CUBE_MAP_SEAMLESS);
    }
    const uint32 white = 0xFFFFFFFFu;
    mGl.GenTextures(1, &mBlankTexture);
    BindTextureForEdit(mBlankTexture);
    mGl.TexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, &white);
    mGl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
    return true;
}

// Отказ вида после этой пробы - только нехватка памяти: поток рендера выдаёт
// хэндл вида раньше, чем бэкенд его создаст
bool DeviceGL::ProbeSrgbView() {
    for (uint32 i = 0; i < 16 && mGl.GetError() != GL_NO_ERROR; ++i) {
    }
    GLuint textures[2] = {};
    mGl.GenTextures(2, textures);
    BindTextureForEdit(textures[0]);
    mGl.TexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA8, 1, 1);
    mGl.TextureView(textures[1], GL_TEXTURE_2D, textures[0], GL_SRGB8_ALPHA8, 0, 1, 0, 1);
    const bool accepted = mGl.GetError() == GL_NO_ERROR;
    BindTextureForEdit(0);
    mGl.DeleteTextures(2, textures);
    if (!accepted) {
        DebugLog("OpenGL: texture views are rejected, game textures are sampled without sRGB views");
    }
    return accepted;
}

// Mali (r20) объявляет анизотропию, но объект сэмплера её параметр не принимает
// (GL_INVALID_ENUM при любом значении)
bool DeviceGL::ProbeSamplerAnisotropy() {
    for (uint32 i = 0; i < 16 && mGl.GetError() != GL_NO_ERROR; ++i) {
    }
    GLuint sampler = 0;
    mGl.GenSamplers(1, &sampler);
    mGl.SamplerParameterf(sampler, GL_TEXTURE_MAX_ANISOTROPY_EXT, mMaxAnisotropy);
    const bool accepted = mGl.GetError() == GL_NO_ERROR;
    mGl.DeleteSamplers(1, &sampler);
    if (!accepted) {
        DebugLog("OpenGL: sampler objects reject anisotropy");
    }
    return accepted;
}

bool DeviceGL::ProbeTextureAnisotropy() {
    for (uint32 i = 0; i < 16 && mGl.GetError() != GL_NO_ERROR; ++i) {
    }
    GLuint texture = 0;
    mGl.GenTextures(1, &texture);
    BindTextureForEdit(texture);
    mGl.TexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, mMaxAnisotropy);
    const bool accepted = mGl.GetError() == GL_NO_ERROR;
    BindTextureForEdit(0);
    mGl.DeleteTextures(1, &texture);
    return accepted;
}

void DeviceGL::Shutdown() {
    if (!mContext) {
        return;
    }
    SDL_GL_MakeCurrent(static_cast<SDL_Window*>(mWindow), static_cast<SDL_GLContext>(mContext));
    if (mGl.DeleteSync && mFrameFence) {
        mGl.DeleteSync(mFrameFence);
    }
    mFrameFence = {};
    if (mBlankTexture && mGl.DeleteTextures) {
        mGl.DeleteTextures(1, &mBlankTexture);
    }
    mBlankTexture = 0;
    if (mGl.DeleteVertexArrays) {
        for (VertexArrayEntry& entry : mVertexArrays) {
            mGl.DeleteVertexArrays(1, &entry.mVertexArray);
        }
        for (uint32 id = 1; id <= mTargets.mItems.size(); ++id) {
            if (TargetEntry* const entry = mTargets.Get(id); entry && entry->mFramebuffer) {
                mGl.DeleteFramebuffers(1, &entry->mFramebuffer);
            }
        }
        for (ScratchFramebuffer* scratch : {&mReadScratch, &mDrawScratch}) {
            if (scratch->mFramebuffer) {
                mGl.DeleteFramebuffers(1, &scratch->mFramebuffer);
            }
        }
        for (ProgramEntry& entry : mPrograms) {
            mGl.DeleteProgram(entry.mProgram);
        }
        for (GLuint shader : mSceneVertexShaders) {
            if (shader) {
                mGl.DeleteShader(shader);
            }
        }
        for (GLuint sampler : mSamplers) {
            mGl.DeleteSamplers(1, &sampler);
        }
        for (uint32 id = 1; id <= mTextures.mItems.size(); ++id) {
            if (TextureEntry* const entry = mTextures.Get(id); entry && entry->mTexture) {
                mGl.DeleteTextures(1, &entry->mTexture);
            }
        }
        for (uint32 id = 1; id <= mBuffers.mItems.size(); ++id) {
            if (BufferEntry* const entry = mBuffers.Get(id)) {
                mGl.DeleteBuffers(1, &entry->mBuffer);
            }
        }
    }
    mVertexArrays.clear();
    mTargets     = {};
    mReadScratch = {};
    mDrawScratch = {};
    mPrograms.clear();
    mScenePrograms.clear();
    for (GLuint& shader : mSceneVertexShaders) {
        shader = 0;
    }
    mSamplers.clear();
    mSamplerDescs.clear();
    mPipelines.clear();
    mLayouts.clear();
    mTextures = {};
    mBuffers  = {};
    SDL_GL_MakeCurrent(static_cast<SDL_Window*>(mWindow), nullptr);
    SDL_GL_DestroyContext(static_cast<SDL_GLContext>(mContext));
    mContext               = nullptr;
    mWindow                = nullptr;
    mGl                    = {};
    mBufferStorage         = nullptr;
    mInvalidateFramebuffer = nullptr;
    mWindowTarget          = {};
    mSwapInterval          = -1;
    mPipeline              = 0;
    mVertexBuffer          = 0;
    mIndexBuffer           = 0;
    mPassTarget            = 0;
    mTargetIsWindow        = false;
}

bool DeviceGL::SetContextCurrent(bool current) {
    if (!mContext) {
        return false;
    }
    // iOS требует закончить работу GL до ухода в фон
    if (!current && SDL_GL_GetCurrentContext() == mContext) {
        mGl.Finish();
    }
    const bool done = SDL_GL_MakeCurrent(static_cast<SDL_Window*>(mWindow), current ? static_cast<SDL_GLContext>(mContext) : nullptr);
    if (!done) {
        DebugLog("OpenGL: make current (%d) failed: %s", current ? 1 : 0, SDL_GetError());
    }
    // Интервал обмена принадлежит поверхности, а на Android она после возврата из
    // фона новая
    mSwapInterval = -1;
    return done;
}

// -[NSOpenGLContext update], отправленный SDL в главный поток, берёт ту же
// блокировку и не попадает в середину кадра
void DeviceGL::LockContext([[maybe_unused]] bool lock) {
#ifdef SDL_PLATFORM_MACOS
    if (lock) {
        mLockedContext = CGLGetCurrentContext();
        if (mLockedContext) {
            CGLLockContext(static_cast<CGLContextObj>(mLockedContext));
        }
    } else if (mLockedContext) {
        CGLUnlockContext(static_cast<CGLContextObj>(mLockedContext));
        mLockedContext = nullptr;
    }
#endif
}

NativeHandles DeviceGL::GetNativeHandles() const {
    NativeHandles handles;
    handles.mContext = mContext;
    return handles;
}

// --- состояние ---

void DeviceGL::ApplyGlobalState() {
    mGl.Disable(GL_SCISSOR_TEST);
    mGl.Disable(GL_STENCIL_TEST);
    mGl.Disable(GL_DITHER);
    if (!mEs) {
        // Размер точки задаёт вершинная стадия, как обязательно в GLES
        mGl.Enable(GL_PROGRAM_POINT_SIZE);
        mGl.Disable(GL_FRAMEBUFFER_SRGB);
    }
    mGl.BlendEquation(GL_FUNC_ADD);
    mGl.PixelStorei(GL_UNPACK_ALIGNMENT, 4);
    mGl.PixelStorei(GL_PACK_ALIGNMENT, 4);
    mGl.PixelStorei(GL_UNPACK_ROW_LENGTH, 0);
    mGl.PixelStorei(GL_PACK_ROW_LENGTH, 0);
}

void DeviceGL::BindFramebuffer(GLuint framebuffer) {
    if (mBoundFramebuffer.Change(framebuffer)) {
        mGl.BindFramebuffer(GL_FRAMEBUFFER, framebuffer);
        ++gBackendCounters.mTargetSwitches;
    }
}

void DeviceGL::BindTextureForEdit(GLuint texture, GLenum target) {
    if (!mBoundActiveUnit.mKnown) {
        mGl.ActiveTexture(GL_TEXTURE0);
        mBoundActiveUnit.Change(0);
    }
    const uint32 slot     = mBoundActiveUnit.mValue;
    const GLenum previous = mBoundTextureTargets[slot] ? mBoundTextureTargets[slot] : GL_TEXTURE_2D;
    if (mBoundTextures[slot].mKnown && mBoundTextures[slot].mValue == texture && previous == target) {
        return;
    }
    BindTextureUnit(slot, texture, target);
}

void DeviceGL::BindTextureUnit(uint32 slot, GLuint texture, GLenum target) {
    if (mBoundActiveUnit.Change(slot)) {
        mGl.ActiveTexture(GL_TEXTURE0 + slot);
    }
    Bound<GLuint>& bound  = mBoundTextures[slot];
    const GLenum previous = mBoundTextureTargets[slot] ? mBoundTextureTargets[slot] : GL_TEXTURE_2D;
    if (bound.mKnown && bound.mValue != 0 && previous != target) {
        mGl.BindTexture(previous, 0);
    }
    mGl.BindTexture(target, texture);
    bound.Change(texture);
    mBoundTextureTargets[slot] = target;
}

void DeviceGL::BindVertexArray(GLuint vertexArray) {
    if (mBoundVertexArray.Change(vertexArray)) {
        mGl.BindVertexArray(vertexArray);
    }
}

void DeviceGL::UseProgram(GLuint program) {
    if (mBoundProgram.Change(program)) {
        mGl.UseProgram(program);
    }
}

void DeviceGL::SetColorMask(uint8 mask) {
    if (mBoundColorMask.Change(mask)) {
        mGl.ColorMask((mask & kWriteRed) ? GL_TRUE : GL_FALSE, (mask & kWriteGreen) ? GL_TRUE : GL_FALSE, (mask & kWriteBlue) ? GL_TRUE : GL_FALSE, (mask & kWriteAlpha) ? GL_TRUE : GL_FALSE);
    }
}

void DeviceGL::SetDepthMask(bool write) {
    if (mBoundDepthWrite.Change(write)) {
        mGl.DepthMask(write ? GL_TRUE : GL_FALSE);
    }
}

void DeviceGL::InvalidateState() {
    mBoundFramebuffer.mKnown     = false;
    mBoundProgram.mKnown         = false;
    mBoundVertexArray.mKnown     = false;
    mBoundActiveUnit.mKnown      = false;
    mBoundBlendEnable.mKnown     = false;
    mBoundBlendFunc.mKnown       = false;
    mBoundColorMask.mKnown       = false;
    mBoundDepthTest.mKnown       = false;
    mBoundDepthWrite.mKnown      = false;
    mBoundDepthFunc.mKnown       = false;
    mBoundCull.mKnown            = false;
    mBoundFrontClockwise.mKnown  = false;
    mBoundPolygonOffset.mKnown   = false;
    mBoundDepthClamp.mKnown      = false;
    mBoundFramebufferSrgb.mKnown = false;
    for (uint32 slot = 0; slot < kTextureSlots; ++slot) {
        mBoundTextures[slot].mKnown = false;
        mBoundSamplers[slot].mKnown = false;
    }
    for (uint32 slot = 0; slot < kConstantSlots; ++slot) {
        mBoundConstants[slot].mKnown = false;
    }
    mViewportKnown = false;
    if (mContext) {
        ApplyGlobalState();
    }
}

// --- ресурсы ---

Buffer DeviceGL::CreateBuffer(const BufferDesc& desc, const void* initialData) {
    if (!mContext || desc.mSize == 0) {
        return {};
    }
    BufferEntry entry;
    entry.mSize           = desc.mSize;
    entry.mConstantStream = desc.mBind == BufferBind::ConstantStream;
    mGl.GenBuffers(1, &entry.mBuffer);
    mGl.BindBuffer(GL_COPY_WRITE_BUFFER, entry.mBuffer);
    if (mBufferStorage && gAllowPersistentBuffers && desc.mUsage == BufferUsage::Dynamic) {
        entry.mConstantRing      = desc.mBind == BufferBind::Constant;
        const uint32 slotSize    = entry.mConstantRing ? (desc.mSize + mUniformAlignment - 1) / mUniformAlignment * mUniformAlignment : 0;
        const uint32 storageSize = entry.mConstantRing ? slotSize * kConstantRingSlots : desc.mSize;
        entry.mRing.Init(storageSize, slotSize);
        mBufferStorage(GL_COPY_WRITE_BUFFER, storageSize, nullptr, kPersistentAccess);
        entry.mPersistent = static_cast<uint8*>(mGl.MapBufferRange(GL_COPY_WRITE_BUFFER, 0, storageSize, kPersistentAccess));
        if (entry.mPersistent) {
            if (initialData) {
                memcpy(entry.mPersistent, initialData, desc.mSize);
            }
            mGl.BindBuffer(GL_COPY_WRITE_BUFFER, 0);
            return Buffer {mBuffers.Add(entry)};
        }
        // Неизменяемое хранилище не переразмечается: буфер создаётся заново
        DebugLog("OpenGL: persistent mapping failed, buffer of %u bytes is mapped per write", desc.mSize);
        mGl.BindBuffer(GL_COPY_WRITE_BUFFER, 0);
        mGl.DeleteBuffers(1, &entry.mBuffer);
        entry                 = BufferEntry {};
        entry.mSize           = desc.mSize;
        entry.mConstantStream = desc.mBind == BufferBind::ConstantStream;
        mGl.GenBuffers(1, &entry.mBuffer);
        mGl.BindBuffer(GL_COPY_WRITE_BUFFER, entry.mBuffer);
    }
    mGl.BufferData(GL_COPY_WRITE_BUFFER, desc.mSize, initialData, desc.mUsage == BufferUsage::Static ? GL_STATIC_DRAW : GL_DYNAMIC_DRAW);
    mGl.BindBuffer(GL_COPY_WRITE_BUFFER, 0);
    return Buffer {mBuffers.Add(entry)};
}

Texture DeviceGL::CreateTexture(const TextureDesc& desc) {
    if (!mContext || desc.mWidth == 0 || desc.mHeight == 0) {
        return {};
    }
    // Ошибки прошлых вызовов не должны приписаться этой текстуре
    for (uint32 i = 0; i < 16 && mGl.GetError() != GL_NO_ERROR; ++i) {
    }
    TextureEntry entry;
    entry.mWidth  = desc.mWidth;
    entry.mHeight = desc.mHeight;
    entry.mFormat = desc.mFormat;
    entry.mFlags  = desc.mFlags;
    entry.mType   = desc.mType;
    entry.mTarget = TextureTarget(desc.mType);
    entry.mLayers = desc.mType == TextureType::Cube ? 6 : (desc.mLayers > 1 ? desc.mLayers : 1);
    mGl.GenTextures(1, &entry.mTexture);
    BindTextureForEdit(entry.mTexture, entry.mTarget);
    const bool depth      = (desc.mFlags & kTextureDepth) != 0;
    const GlFormat format = ToGl(desc.mFormat, mEs);
    // Данных нет: формат источника BGRA8 не важен, а GLES BGRA не принимает
    const GLenum dataFormat = desc.mFormat == Format::BGRA8 ? GL_RGBA : format.mFormat;
    uint32 levels           = 1;
    if (!depth) {
        const uint32 fullLevels = FullMipCount(desc.mWidth, desc.mHeight);
        levels                  = (desc.mMipLevels == 0 || desc.mMipLevels > fullLevels) ? fullLevels : desc.mMipLevels;
    }
    entry.mLevels = levels;
    if ((desc.mFlags & kTextureSrgbView) && desc.mType == TextureType::Tex2D && SupportsSrgbViews()) {
        // Вид sRGB делается только из неизменяемого хранилища
        mGl.TexStorage2D(GL_TEXTURE_2D, static_cast<GLsizei>(levels), format.mInternal, static_cast<GLsizei>(desc.mWidth), static_cast<GLsizei>(desc.mHeight));
    } else {
        for (uint32 level = 0; level < levels; ++level) {
            const GLsizei width  = static_cast<GLsizei>(desc.mWidth >> level ? desc.mWidth >> level : 1);
            const GLsizei height = static_cast<GLsizei>(desc.mHeight >> level ? desc.mHeight >> level : 1);
            const GLint internal = static_cast<GLint>(format.mInternal);
            switch (desc.mType) {
                case TextureType::Tex2D:
                    mGl.TexImage2D(GL_TEXTURE_2D, static_cast<GLint>(level), internal, width, height, 0, dataFormat, format.mType, nullptr);
                    break;
                case TextureType::Tex2DArray:
                    mGl.TexImage3D(GL_TEXTURE_2D_ARRAY, static_cast<GLint>(level), internal, width, height, static_cast<GLsizei>(entry.mLayers), 0, dataFormat, format.mType, nullptr);
                    break;
                case TextureType::Cube:
                    for (GLenum face = 0; face < 6; ++face) {
                        mGl.TexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + face, static_cast<GLint>(level), internal, width, height, 0, dataFormat, format.mType, nullptr);
                    }
                    break;
            }
        }
    }
    // Свои параметры текстуры действуют без объекта сэмплера: линейная выборка
    // с зажимом, как у сэмплера D3D по умолчанию
    // Целая текстура с линейной выборкой неполна, и texelFetch из неё читает ноль
    const GLenum target = entry.mTarget;
    const bool point    = depth || IsTexelFormat(desc.mFormat);
    mGl.TexParameteri(target, GL_TEXTURE_BASE_LEVEL, 0);
    mGl.TexParameteri(target, GL_TEXTURE_MAX_LEVEL, static_cast<GLint>(levels - 1));
    mGl.TexParameteri(target, GL_TEXTURE_MIN_FILTER, point ? GL_NEAREST : (levels > 1 ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR));
    mGl.TexParameteri(target, GL_TEXTURE_MAG_FILTER, point ? GL_NEAREST : GL_LINEAR);
    mGl.TexParameteri(target, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    mGl.TexParameteri(target, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    if (desc.mType == TextureType::Cube) {
        mGl.TexParameteri(target, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    }
    const GLenum error = mGl.GetError();
    if (error != GL_NO_ERROR) {
        DebugLog("OpenGL: texture %ux%ux%u, format %u was not created, error 0x%X", desc.mWidth, desc.mHeight, entry.mLayers, static_cast<uint32>(desc.mFormat), error);
        BindTextureForEdit(0, target);
        mGl.DeleteTextures(1, &entry.mTexture);
        return {};
    }
    if (desc.mFlags & (kTextureStream | kTextureReadback)) {
        entry.mCpuCopy.resize(static_cast<size_t>(desc.mWidth) * desc.mHeight * FormatBytes(desc.mFormat));
    }
    return Texture {mTextures.Add(entry)};
}

Sampler DeviceGL::CreateSampler(const SamplerDesc& desc) {
    if (!mContext) {
        return {};
    }
    GLuint sampler = 0;
    mGl.GenSamplers(1, &sampler);
    GLint minFilter = desc.mMin == Filter::Linear ? GL_LINEAR : GL_NEAREST;
    if (desc.mMipmaps) {
        if (desc.mMin == Filter::Linear) {
            minFilter = desc.mMip == Filter::Linear ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR_MIPMAP_NEAREST;
        } else {
            minFilter = desc.mMip == Filter::Linear ? GL_NEAREST_MIPMAP_LINEAR : GL_NEAREST_MIPMAP_NEAREST;
        }
    }
    const GLint wrapS = desc.mAddressU == Address::Clamp ? GL_CLAMP_TO_EDGE : GL_REPEAT;
    const GLint wrapT = desc.mAddressV == Address::Clamp ? GL_CLAMP_TO_EDGE : GL_REPEAT;
    mGl.SamplerParameteri(sampler, GL_TEXTURE_MIN_FILTER, minFilter);
    mGl.SamplerParameteri(sampler, GL_TEXTURE_MAG_FILTER, desc.mMag == Filter::Linear ? GL_LINEAR : GL_NEAREST);
    mGl.SamplerParameteri(sampler, GL_TEXTURE_WRAP_S, wrapS);
    mGl.SamplerParameteri(sampler, GL_TEXTURE_WRAP_T, wrapT);
    mGl.SamplerParameteri(sampler, GL_TEXTURE_WRAP_R, wrapS);
    if (desc.mMaxAnisotropy > 1 && mHasAnisotropy) {
        const float anisotropy = static_cast<float>(desc.mMaxAnisotropy) < mMaxAnisotropy ? static_cast<float>(desc.mMaxAnisotropy) : mMaxAnisotropy;
        mGl.SamplerParameterf(sampler, GL_TEXTURE_MAX_ANISOTROPY_EXT, anisotropy);
    }
    if (desc.mCompare) {
        mGl.SamplerParameteri(sampler, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
        mGl.SamplerParameteri(sampler, GL_TEXTURE_COMPARE_FUNC, static_cast<GLint>(GL_NEVER + static_cast<GLenum>(desc.mCompareFunc)));
    }
    mSamplers.push_back(sampler);
    mSamplerDescs.push_back(desc);
    return Sampler {static_cast<uint32>(mSamplers.size())};
}

// Константы специализации варианта - дефайнами сразу за строкой #version
GLuint DeviceGL::CompileShader(GLenum type, const char* source, const char* defines) {
    const char* const newline = source ? strchr(source, '\n') : nullptr;
    if (!newline) {
        DebugLog("OpenGL: shader source is missing");
        return 0;
    }
    const char* const parts[] = {source, defines ? defines : "", newline + 1};
    const GLint lengths[]     = {static_cast<GLint>(newline + 1 - source), -1, -1};
    const GLuint shader       = mGl.CreateShader(type);
    mGl.ShaderSource(shader, 3, parts, lengths);
    mGl.CompileShader(shader);
    GLint compiled = GL_FALSE;
    mGl.GetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
    if (compiled != GL_TRUE) {
        char log[1024] {};
        mGl.GetShaderInfoLog(shader, sizeof(log), nullptr, log);
        DebugLog("OpenGL: shader was not compiled: %s", log);
        mGl.DeleteShader(shader);
        return 0;
    }
    return shader;
}

Program DeviceGL::LinkProgram(GLuint vertexShader, GLuint fragmentShader) {
    ProgramEntry entry;
    entry.mProgram = mGl.CreateProgram();
    mGl.AttachShader(entry.mProgram, vertexShader);
    mGl.AttachShader(entry.mProgram, fragmentShader);
    mGl.LinkProgram(entry.mProgram);
    mGl.DetachShader(entry.mProgram, vertexShader);
    mGl.DetachShader(entry.mProgram, fragmentShader);
    GLint linked = GL_FALSE;
    mGl.GetProgramiv(entry.mProgram, GL_LINK_STATUS, &linked);
    if (linked != GL_TRUE) {
        char log[1024] {};
        mGl.GetProgramInfoLog(entry.mProgram, sizeof(log), nullptr, log);
        DebugLog("OpenGL: program was not linked: %s", log);
        mGl.DeleteProgram(entry.mProgram);
        return {};
    }
    UseProgram(entry.mProgram);
    for (const SamplerUnit& unit : kSamplerUnits) {
        const GLint location = mGl.GetUniformLocation(entry.mProgram, unit.mName);
        if (location >= 0) {
            mGl.Uniform1i(location, unit.mUnit);
        }
    }
    for (const UniformBlock& block : kUniformBlocks) {
        const GLuint index = mGl.GetUniformBlockIndex(entry.mProgram, block.mName);
        if (index == GL_INVALID_INDEX) {
            continue;
        }
        GLint size = 0;
        mGl.GetActiveUniformBlockiv(entry.mProgram, index, GL_UNIFORM_BLOCK_DATA_SIZE, &size);
        if (size != block.mSize) {
            DebugLog("OpenGL: uniform block %s is %d bytes, expected %d", block.mName, size, block.mSize);
            mGl.DeleteProgram(entry.mProgram);
            return {};
        }
        mGl.UniformBlockBinding(entry.mProgram, index, block.mSlot);
    }
    entry.mFlipLocation = mGl.GetUniformLocation(entry.mProgram, "rhi.flipY");
    mPrograms.push_back(entry);
    return Program {static_cast<uint32>(mPrograms.size())};
}

Program DeviceGL::CreateProgram(ProgramId id) {
    if (!mContext) {
        return {};
    }
    if (static_cast<uint32>(id) < kSceneProgramCount) {
        static constexpr uint32 kVertexFlags[kSceneProgramCount] = {kSceneVertexColor, kSceneVertexMesh, kSceneVertexMeshColor, kSceneVertexMesh | kSceneUvAnimated, kSceneVertexMeshColor | kSceneUvAnimated, kSceneGBuffer | kSceneVertexColor, kSceneGBuffer | kSceneVertexMesh, kSceneGBuffer | kSceneVertexMeshColor, kSceneGBuffer | kSceneVertexMesh | kSceneUvAnimated, kSceneGBuffer | kSceneVertexMeshColor | kSceneUvAnimated, kSceneForwardHdr | kSceneVertexColor, kSceneForwardHdr | kSceneVertexMesh, kSceneForwardHdr | kSceneVertexMeshColor, kSceneForwardHdr | kSceneVertexMesh | kSceneUvAnimated, kSceneForwardHdr | kSceneVertexMeshColor | kSceneUvAnimated};
        SceneShaderKey key;
        key.mFlags = kVertexFlags[static_cast<uint32>(id)];
        return CreateSceneProgram(key);
    }
    const ShaderSourceGL source = GetShaderSourceGL(id, mEs);
    const GLuint vertexShader   = CompileShader(GL_VERTEX_SHADER, source.mVertex, nullptr);
    const GLuint fragmentShader = CompileShader(GL_FRAGMENT_SHADER, source.mFragment, nullptr);
    Program program;
    if (vertexShader && fragmentShader) {
        program = LinkProgram(vertexShader, fragmentShader);
    }
    if (vertexShader) {
        mGl.DeleteShader(vertexShader);
    }
    if (fragmentShader) {
        mGl.DeleteShader(fragmentShader);
    }
    return program;
}

// Варианты собираются при первой отрисовке с новым состоянием стадий; вершинная
// стадия у всех общая
Program DeviceGL::CreateSceneProgram(const SceneShaderKey& key) {
    if (!mContext) {
        return {};
    }
    auto found = mScenePrograms.find(key);
    if (found != mScenePrograms.end()) {
        return found->second;
    }
    const uint32 vertexKind     = static_cast<uint32>(SceneProgramId(key));
    const SceneSurface surface  = SceneSurfaceOf(key);
    const ShaderSourceGL source = GetSceneShaderSourceGL(SceneProgramId(key), surface, mEs);
    GLuint& vertexShader        = mSceneVertexShaders[vertexKind];
    if (!vertexShader) {
        vertexShader = CompileShader(GL_VERTEX_SHADER, source.mVertex, nullptr);
        if (!vertexShader) {
            return {};
        }
    }
    const std::string defines   = SceneShaderDefines(key);
    const GLuint fragmentShader = CompileShader(GL_FRAGMENT_SHADER, SceneUsesDiscard(key) ? source.mFragmentDiscard : source.mFragment, defines.c_str());
    Program program;
    if (fragmentShader) {
        program = LinkProgram(vertexShader, fragmentShader);
        mGl.DeleteShader(fragmentShader);
    }
    // Неудачный вариант тоже запоминается: повторная сборка на каждой отрисовке дала бы тот же отказ
    mScenePrograms[key]                                       = program;
    const std::string text                                    = SceneShaderKeyText(key);
    static const char* const kVertexKinds[kSceneProgramCount] = {" (vertex color)", " (mesh)", " (mesh color)", " (mesh, uv animation)", " (mesh color, uv animation)", " (G, vertex color)", " (G, mesh)", " (G, mesh color)", " (G, mesh, uv animation)", " (G, mesh color, uv animation)", " (late, vertex color)", " (late, mesh)", " (late, mesh color)", " (late, mesh, uv animation)", " (late, mesh color, uv animation)"};
    static const char* const kSurfaces[kSceneSurfaceCount]    = {"", " puddles", " water"};
    DebugLog("OpenGL: scene shader variant %u%s%s%s: %s", static_cast<uint32>(mScenePrograms.size()), kVertexKinds[vertexKind], kSurfaces[static_cast<uint32>(surface)], program.IsValid() ? "" : " FAILED", text.c_str());
    if (gDumpShaderVariants) {
        if (FILE* const file = fopen(kShaderVariantsFile, "a")) {
            fputs(text.c_str(), file);
            fputc('\n', file);
            fclose(file);
        }
    }
    return program;
}

uint32 DeviceGL::GetLayoutIndex(const VertexLayout& layout) {
    for (uint32 i = 0; i < mLayouts.size(); ++i) {
        if (SameLayout(mLayouts[i], layout)) {
            return i;
        }
    }
    mLayouts.push_back(layout);
    return static_cast<uint32>(mLayouts.size() - 1);
}

Pipeline DeviceGL::CreatePipeline(const PipelineDesc& desc) {
    if (!mContext) {
        return {};
    }
    for (uint32 i = 0; i < mPipelines.size(); ++i) {
        if (SameDesc(mPipelines[i].mDesc, desc)) {
            return Pipeline {i + 1};
        }
    }
    if (desc.mProgram.mId == 0 || desc.mProgram.mId > mPrograms.size()) {
        return {};
    }
    PipelineEntry entry;
    entry.mDesc   = desc;
    entry.mLayout = GetLayoutIndex(desc.mLayout);
    entry.mMode   = ToGl(desc.mTopology);
    mPipelines.push_back(entry);
    return Pipeline {static_cast<uint32>(mPipelines.size())};
}

Texture DeviceGL::CreateSrgbView(Texture texture) {
    const TextureEntry* const source = mTextures.Get(texture.mId);
    if (!source || !SupportsSrgbViews() || !(source->mFlags & kTextureSrgbView) || source->mType != TextureType::Tex2D) {
        return {};
    }
    for (uint32 i = 0; i < 16 && mGl.GetError() != GL_NO_ERROR; ++i) {
    }
    TextureEntry entry;
    entry.mTarget = GL_TEXTURE_2D;
    entry.mWidth  = source->mWidth;
    entry.mHeight = source->mHeight;
    entry.mLevels = source->mLevels;
    entry.mFormat = source->mFormat;
    entry.mType   = source->mType;
    entry.mFlags  = kTextureSampled;
    mGl.GenTextures(1, &entry.mTexture);
    mGl.TextureView(entry.mTexture, GL_TEXTURE_2D, source->mTexture, GL_SRGB8_ALPHA8, 0, source->mLevels, 0, 1);
    BindTextureForEdit(entry.mTexture);
    mGl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, entry.mLevels > 1 ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
    mGl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    mGl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    mGl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    if (mGl.GetError() != GL_NO_ERROR) {
        BindTextureForEdit(0);
        mGl.DeleteTextures(1, &entry.mTexture);
        return {};
    }
    return Texture {mTextures.Add(entry)};
}

void DeviceGL::DestroyBuffer(Buffer buffer) {
    BufferEntry* const entry = mBuffers.Get(buffer.mId);
    if (!entry) {
        return;
    }
    const GLuint name = entry->mBuffer;
    for (size_t i = mVertexArrays.size(); i-- > 0;) {
        VertexArrayEntry& vertexArray = mVertexArrays[i];
        if (vertexArray.mVertexBuffer == name || vertexArray.mIndexBuffer == name) {
            if (mBoundVertexArray.mValue == vertexArray.mVertexArray) {
                mBoundVertexArray.mKnown = false;
            }
            mGl.DeleteVertexArrays(1, &vertexArray.mVertexArray);
            mVertexArrays.erase(mVertexArrays.begin() + static_cast<ptrdiff_t>(i));
        }
    }
    for (Bound<GLuint>& bound : mBoundConstants) {
        if (bound.mValue == name) {
            bound.mKnown = false;
        }
    }
    if (mVertexBuffer == name) {
        mVertexBuffer = 0;
    }
    if (mIndexBuffer == name) {
        mIndexBuffer = 0;
    }
    mGl.DeleteBuffers(1, &entry->mBuffer);
    mBuffers.Remove(buffer.mId);
}

// Привязки к удаляемой текстуре неизвестны. Вспомогательный кадровый буфер
// держал бы память удалённой текстуры до перепривязки
void DeviceGL::ForgetObject(GLuint texture) {
    for (Bound<GLuint>& bound : mBoundTextures) {
        if (bound.mValue == texture) {
            bound.mKnown = false;
        }
    }
    for (ScratchFramebuffer* scratch : {&mReadScratch, &mDrawScratch}) {
        if (scratch->mFramebuffer && scratch->mColor == texture) {
            BindScratch(*scratch, GL_READ_FRAMEBUFFER, nullptr, 0);
            mBoundFramebuffer.mKnown = false;
        }
    }
}

void DeviceGL::DestroyTexture(Texture texture) {
    TextureEntry* const entry = mTextures.Get(texture.mId);
    if (!entry) {
        return;
    }
#ifndef NDEBUG
    for (uint32 id = 1; id <= mTargets.mItems.size(); ++id) {
        const TargetEntry* const target = mTargets.Get(id);
        for (uint32 i = 0; target && i < kMaxColorTargets; ++i) {
            assert(target->mColor[i] != entry->mTexture);
        }
        assert(!target || target->mDepth != entry->mTexture);
    }
#endif
    ForgetObject(entry->mTexture);
    mGl.DeleteTextures(1, &entry->mTexture);
    mTextures.Remove(texture.mId);
}

// --- запись и чтение ---

// Discard отдаёт драйверу весь буфер на замену, NoOverwrite пишет без ожидания
// видеокарты: по договору записываемая часть ещё не нужна отрисовкам
void* DeviceGL::MapBuffer(Buffer buffer, uint32 offset, uint32 size, MapMode mode) {
    BufferEntry* const entry = mBuffers.Get(buffer.mId);
    if (!entry || offset >= entry->mSize) {
        return nullptr;
    }
    if (size == 0 || size > entry->mSize - offset) {
        size = entry->mSize - offset;
    }
    if (entry->mPersistent) {
        return ReservePersistent(*entry, offset, size);
    }
    ++gBackendCounters.mBufferMaps;
    const GLbitfield access = GL_MAP_WRITE_BIT | (mode == MapMode::Discard ? GL_MAP_INVALIDATE_BUFFER_BIT : GL_MAP_UNSYNCHRONIZED_BIT);
    mGl.BindBuffer(GL_COPY_WRITE_BUFFER, entry->mBuffer);
    return mGl.MapBufferRange(GL_COPY_WRITE_BUFFER, offset, size, access);
}

// Запись в кольцо после отрисовок, которые видеокарта ещё не выполнила: ожидание
// только когда запись дошла до данных прошлого кадра
uint8* DeviceGL::ReservePersistent(BufferEntry& entry, uint32 offset, uint32 size) {
    const PersistentRing::Reservation reservation = entry.mRing.Reserve(offset, size);
    WaitForGpu(reservation.mWait);
    entry.mRing.Commit(reservation);
    if (entry.mConstantRing) {
        UseConstantSlot(entry, reservation.mOffset);
    }
    return entry.mPersistent + reservation.mOffset;
}

void DeviceGL::WaitForGpu(PersistentRing::Wait wait) {
    if (wait == PersistentRing::Wait::None) {
        return;
    }
    if (wait == PersistentRing::Wait::AllWork) {
        const GLsync fence = mGl.FenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);
        mGl.ClientWaitSync(fence, GL_SYNC_FLUSH_COMMANDS_BIT, 1000000000ull);
        mGl.DeleteSync(fence);
    } else if (wait == PersistentRing::Wait::PreviousFrame && mFrameFence) {
        mGl.ClientWaitSync(mFrameFence, GL_SYNC_FLUSH_COMMANDS_BIT, 1000000000ull);
    }
    for (uint32 id = 1; id <= mBuffers.mItems.size(); ++id) {
        if (BufferEntry* const entry = mBuffers.Get(id)) {
            entry->mRing.Release(wait);
        }
    }
}

void DeviceGL::UseConstantSlot(BufferEntry& entry, uint32 offset) {
    entry.mSlotOffset = offset;
    for (uint32 slot = 0; slot < kConstantSlots; ++slot) {
        if (mBoundConstants[slot].mKnown && mBoundConstants[slot].mValue == entry.mBuffer) {
            BindConstantRange(slot, entry);
        }
    }
}

bool DeviceGL::GetPersistentMemory(Buffer buffer, PersistentMemory* memory) {
    const BufferEntry* const entry = mBuffers.Get(buffer.mId);
    if (!entry || !entry->mPersistent) {
        return false;
    }
    memory->mData        = entry->mPersistent;
    memory->mStorageSize = entry->mRing.GetStorageSize();
    memory->mSlotSize    = entry->mRing.GetSlotSize();
    return true;
}

void DeviceGL::SetRingOffset(Buffer buffer, uint32 offset) {
    BufferEntry* const entry = mBuffers.Get(buffer.mId);
    if (entry && entry->mPersistent && entry->mConstantRing) {
        assert(offset % entry->mRing.GetSlotSize() == 0 && offset < entry->mRing.GetStorageSize());
        UseConstantSlot(*entry, offset);
    }
}

void DeviceGL::BindConstantRange(uint32 slot, const BufferEntry& entry) {
    mGl.BindBufferRange(GL_UNIFORM_BUFFER, slot, entry.mBuffer, entry.mSlotOffset, entry.mRing.GetSlotSize());
    mBoundConstants[slot].Change(entry.mBuffer);
    mBoundConstantOffsets[slot] = entry.mSlotOffset;
    mBoundConstantSizes[slot]   = entry.mRing.GetSlotSize();
}

void DeviceGL::UnmapBuffer(Buffer buffer) {
    if (BufferEntry* const entry = mBuffers.Get(buffer.mId); entry && !entry->mPersistent) {
        mGl.BindBuffer(GL_COPY_WRITE_BUFFER, entry->mBuffer);
        mGl.UnmapBuffer(GL_COPY_WRITE_BUFFER);
    }
}

void DeviceGL::SwapRedBlue(const uint8* src, uint32 srcPitch, uint32 width, uint32 height) {
    mSwizzle.resize(static_cast<size_t>(width) * height * 4);
    uint8* dst = mSwizzle.data();
    for (uint32 y = 0; y < height; ++y) {
        const uint8* row = src + static_cast<size_t>(y) * srcPitch;
        for (uint32 x = 0; x < width; ++x, row += 4, dst += 4) {
            dst[0] = row[2];
            dst[1] = row[1];
            dst[2] = row[0];
            dst[3] = row[3];
        }
    }
}

void DeviceGL::UpdateTexture(Texture texture, const void* data, uint32 pitch) {
    if (const TextureEntry* const entry = mTextures.Get(texture.mId)) {
        UpdateTextureRegion(texture, 0, 0, entry->mWidth, entry->mHeight, data, pitch);
    }
}

void DeviceGL::UpdateTextureRegion(Texture texture, uint32 x, uint32 y, uint32 width, uint32 height, const void* data, uint32 pitch) {
    TextureEntry* const entry = mTextures.Get(texture.mId);
    if (!entry || !entry->mTexture || (entry->mFlags & kTextureDepth)) {
        return;
    }
    BindTextureForEdit(entry->mTexture, entry->mTarget);
    const GLint left      = static_cast<GLint>(x);
    const GLint top       = static_cast<GLint>(y);
    const GLsizei cols    = static_cast<GLsizei>(width);
    const GLsizei rows    = static_cast<GLsizei>(height);
    const uint32 bytes    = FormatBytes(entry->mFormat);
    const GlFormat format = ToGl(entry->mFormat, mEs);
    ++gBackendCounters.mTextureUploads;
    gBackendCounters.mTextureUploadBytes += width * height * bytes;
    // Уровень 0 слоя 0
    const auto upload = [&](GLenum dataFormat, const void* pixels) {
        switch (entry->mType) {
            case TextureType::Tex2D:
                mGl.TexSubImage2D(GL_TEXTURE_2D, 0, left, top, cols, rows, dataFormat, format.mType, pixels);
                break;
            case TextureType::Tex2DArray:
                mGl.TexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, left, top, 0, cols, rows, 1, dataFormat, format.mType, pixels);
                break;
            case TextureType::Cube:
                mGl.TexSubImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X, 0, left, top, cols, rows, dataFormat, format.mType, pixels);
                break;
        }
    };
    if (entry->mFormat == Format::BGRA8 && mEs) {
        SwapRedBlue(static_cast<const uint8*>(data), pitch, width, height);
        upload(GL_RGBA, mSwizzle.data());
        return;
    }
    mGl.PixelStorei(GL_UNPACK_ROW_LENGTH, static_cast<GLint>(pitch / bytes));
    upload(format.mFormat, data);
    mGl.PixelStorei(GL_UNPACK_ROW_LENGTH, 0);
}

bool DeviceGL::MapTexture(Texture texture, MappedData* mapped) {
    TextureEntry* const entry = mTextures.Get(texture.mId);
    if (!entry || !(entry->mFlags & kTextureStream) || entry->mCpuCopy.empty()) {
        return false;
    }
    mapped->mData  = entry->mCpuCopy.data();
    mapped->mPitch = entry->mWidth * FormatBytes(entry->mFormat);
    return true;
}

void DeviceGL::UnmapTexture(Texture texture) {
    TextureEntry* const entry = mTextures.Get(texture.mId);
    if (entry && (entry->mFlags & kTextureStream)) {
        UpdateTexture(texture, entry->mCpuCopy.data(), entry->mWidth * FormatBytes(entry->mFormat));
    }
}

void DeviceGL::GenerateMips(Texture texture) {
    TextureEntry* const entry = mTextures.Get(texture.mId);
    if (entry && entry->mTexture) {
        assert(!IsPassTexture(entry->mTexture));
        BindTextureForEdit(entry->mTexture, entry->mTarget);
        mGl.GenerateMipmap(entry->mTarget);
    }
}

void DeviceGL::CopyTexture(Texture dst, Texture src) {
    TextureEntry* const to   = mTextures.Get(dst.mId);
    TextureEntry* const from = mTextures.Get(src.mId);
    if (!to || !from || !to->mTexture || !from->mTexture) {
        return;
    }
    assert(!IsPassTexture(to->mTexture) && !IsPassTexture(from->mTexture));
    const GLint width      = static_cast<GLint>(from->mWidth);
    const GLint height     = static_cast<GLint>(from->mHeight);
    const GLbitfield which = IsDepthFormat(from->mFormat) ? GL_DEPTH_BUFFER_BIT : GL_COLOR_BUFFER_BIT;
    for (uint32 layer = 0; layer < from->mLayers && layer < to->mLayers; ++layer) {
        BindScratch(mReadScratch, GL_READ_FRAMEBUFFER, from, layer);
        BindScratch(mDrawScratch, GL_DRAW_FRAMEBUFFER, to, layer);
        mBoundFramebuffer.mKnown = false;
        mGl.BlitFramebuffer(0, 0, width, height, 0, 0, width, height, which, GL_NEAREST);
    }
}

bool DeviceGL::MapReadback(Texture texture, MappedData* mapped) {
    TextureEntry* const entry = mTextures.Get(texture.mId);
    if (!entry || !entry->mTexture || !(entry->mFlags & kTextureReadback) || entry->mCpuCopy.empty()) {
        return false;
    }
    // Глубину GLES не читает, а D24S8 лежит в памяти иначе, чем в D3D
    if (IsDepthFormat(entry->mFormat) && (mEs || entry->mFormat != Format::D32F)) {
        return false;
    }
    assert(!IsPassTexture(entry->mTexture));
    BindScratch(mReadScratch, GL_READ_FRAMEBUFFER, entry, 0);
    mBoundFramebuffer.mKnown = false;
    const GLsizei width      = static_cast<GLsizei>(entry->mWidth);
    const GLsizei height     = static_cast<GLsizei>(entry->mHeight);
    const bool swap          = entry->mFormat == Format::BGRA8 && mEs;
    const GlFormat format    = ToGl(entry->mFormat, mEs);
    mGl.ReadPixels(0, 0, width, height, format.mFormat, format.mType, entry->mCpuCopy.data());
    if (swap) {
        for (size_t i = 0; i < entry->mCpuCopy.size(); i += 4) {
            const uint8 red        = entry->mCpuCopy[i];
            entry->mCpuCopy[i]     = entry->mCpuCopy[i + 2];
            entry->mCpuCopy[i + 2] = red;
        }
    }
    mapped->mData  = entry->mCpuCopy.data();
    mapped->mPitch = entry->mWidth * FormatBytes(entry->mFormat);
    return true;
}

void DeviceGL::UnmapReadback(Texture) {
}

// --- цели ---

bool DeviceGL::ResizeBackBuffer(uint32 width, uint32 height) {
    assert(mPassTarget == 0);
    if (TargetEntry* const window = mTargets.Get(mWindowTarget.mId)) {
        window->mWidth  = width;
        window->mHeight = height;
    }
    return mContext != nullptr;
}

RenderTarget DeviceGL::CreateRenderTarget(const RenderTargetDesc& desc) {
    if (!mContext) {
        return {};
    }
    TargetEntry entry;
    const TextureEntry* colors[kMaxColorTargets] {};
    bool sized = false;
    bool ok    = true;
    // Размер вложения - размер его уровня мипа
    const auto checkSize = [&](const TextureEntry& texture, uint32 level) {
        const uint32 width  = texture.mWidth >> level ? texture.mWidth >> level : 1;
        const uint32 height = texture.mHeight >> level ? texture.mHeight >> level : 1;
        if (!sized) {
            entry.mWidth  = width;
            entry.mHeight = height;
            sized         = true;
        } else if (width != entry.mWidth || height != entry.mHeight) {
            ok = false;
        }
    };
    for (uint32 i = 0; ok && i < kMaxColorTargets; ++i) {
        colors[i] = mTextures.Get(desc.mColor[i].mTexture.mId);
        if (!colors[i]) {
            break;
        }
        if (!(colors[i]->mFlags & kTextureRenderTarget) || IsDepthFormat(colors[i]->mFormat)) {
            ok = false;
            break;
        }
        checkSize(*colors[i], desc.mColor[i].mLevel);
        entry.mColor[i]   = colors[i]->mTexture;
        entry.mColorCount = i + 1;
        entry.mSrgb       = entry.mSrgb || colors[i]->mFormat == Format::RGBA8Srgb;
    }
    const TextureEntry* const depth = mTextures.Get(desc.mDepth.mTexture.mId);
    if (ok && depth) {
        ok = (depth->mFlags & kTextureDepth) != 0;
        if (ok) {
            checkSize(*depth, desc.mDepth.mLevel);
        }
    }
    if (!ok || !sized) {
        DebugLog("OpenGL: render target needs color target textures and/or a depth texture of one size");
        return {};
    }
    mGl.GenFramebuffers(1, &entry.mFramebuffer);
    mGl.BindFramebuffer(GL_FRAMEBUFFER, entry.mFramebuffer);
    mBoundFramebuffer.Change(entry.mFramebuffer);
    for (uint32 i = 0; i < entry.mColorCount; ++i) {
        AttachTexture(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0 + i, *colors[i], desc.mColor[i].mLayer, desc.mColor[i].mLevel);
    }
    if (entry.mColorCount == 0) {
        const GLenum none = GL_NONE;
        mGl.DrawBuffers(1, &none);
        mGl.ReadBuffer(GL_NONE);
    } else if (entry.mColorCount > 1) {
        GLenum buffers[kMaxColorTargets];
        for (uint32 i = 0; i < entry.mColorCount; ++i) {
            buffers[i] = GL_COLOR_ATTACHMENT0 + i;
        }
        mGl.DrawBuffers(static_cast<GLsizei>(entry.mColorCount), buffers);
    }
    if (depth) {
        entry.mDepth           = depth->mTexture;
        entry.mDepthAttachment = depth->mFormat == Format::D32F ? GL_DEPTH_ATTACHMENT : GL_DEPTH_STENCIL_ATTACHMENT;
        AttachTexture(GL_FRAMEBUFFER, entry.mDepthAttachment, *depth, desc.mDepth.mLayer, desc.mDepth.mLevel);
    }
    const GLenum status = mGl.CheckFramebufferStatus(GL_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE) {
        DebugLog("OpenGL: framebuffer is incomplete (0x%X)", status);
        mGl.DeleteFramebuffers(1, &entry.mFramebuffer);
        mBoundFramebuffer.mKnown = false;
        return {};
    }
    return RenderTarget {mTargets.Add(entry)};
}

void DeviceGL::DestroyRenderTarget(RenderTarget target) {
    TargetEntry* const entry = mTargets.Get(target.mId);
    if (!entry || entry->mWindow) {
        return;
    }
    assert(target.mId != mPassTarget);
    if (mBoundFramebuffer.mValue == entry->mFramebuffer) {
        mBoundFramebuffer.mKnown = false;
    }
    mGl.DeleteFramebuffers(1, &entry->mFramebuffer);
    mTargets.Remove(target.mId);
}

void DeviceGL::BindScratch(ScratchFramebuffer& scratch, GLenum target, const TextureEntry* texture, uint32 layer) {
    if (!scratch.mFramebuffer) {
        mGl.GenFramebuffers(1, &scratch.mFramebuffer);
    }
    mGl.BindFramebuffer(target, scratch.mFramebuffer);
    if (!texture) {
        if (scratch.mColor) {
            mGl.FramebufferTexture2D(target, scratch.mAttachment, GL_TEXTURE_2D, 0, 0);
            scratch.mColor = 0;
        }
        return;
    }
    GLenum attachment = GL_COLOR_ATTACHMENT0;
    if (IsDepthFormat(texture->mFormat)) {
        attachment = texture->mFormat == Format::D32F ? GL_DEPTH_ATTACHMENT : GL_DEPTH_STENCIL_ATTACHMENT;
    }
    if (scratch.mColor == texture->mTexture && scratch.mLayer == layer && scratch.mAttachment == attachment) {
        return;
    }
    if (scratch.mAttachment != attachment) {
        if (scratch.mColor) {
            mGl.FramebufferTexture2D(target, scratch.mAttachment, GL_TEXTURE_2D, 0, 0);
        }
        // Буфер цвета без вложения делает кадровый буфер неполным
        const GLenum buffer = attachment == GL_COLOR_ATTACHMENT0 ? GL_COLOR_ATTACHMENT0 : GL_NONE;
        if (target == GL_READ_FRAMEBUFFER) {
            mGl.ReadBuffer(buffer);
        } else {
            mGl.DrawBuffers(1, &buffer);
        }
    }
    AttachTexture(target, attachment, *texture, layer, 0);
    scratch.mColor      = texture->mTexture;
    scratch.mLayer      = layer;
    scratch.mAttachment = attachment;
}

void DeviceGL::AttachTexture(GLenum framebuffer, GLenum attachment, const TextureEntry& texture, uint32 layer, uint32 level) {
    switch (texture.mType) {
        case TextureType::Tex2D:
            mGl.FramebufferTexture2D(framebuffer, attachment, GL_TEXTURE_2D, texture.mTexture, static_cast<GLint>(level));
            break;
        case TextureType::Tex2DArray:
            mGl.FramebufferTextureLayer(framebuffer, attachment, texture.mTexture, static_cast<GLint>(level), static_cast<GLint>(layer));
            break;
        case TextureType::Cube:
            mGl.FramebufferTexture2D(framebuffer, attachment, GL_TEXTURE_CUBE_MAP_POSITIVE_X + layer, texture.mTexture, static_cast<GLint>(level));
            break;
    }
}

bool DeviceGL::IsPassTexture(GLuint texture) {
    const TargetEntry* const entry = mTargets.Get(mPassTarget);
    if (!entry || texture == 0) {
        return false;
    }
    for (uint32 i = 0; i < entry->mColorCount; ++i) {
        if (entry->mColor[i] == texture) {
            return true;
        }
    }
    return entry->mDepth == texture;
}

// Без glInvalidateFramebuffer содержимое просто остаётся
void DeviceGL::InvalidateAttachments(const TargetEntry& entry, bool color, bool depth) {
    if (!mInvalidateFramebuffer) {
        return;
    }
    GLenum attachments[kMaxColorTargets + 1];
    GLsizei count = 0;
    if (color && entry.mWindow) {
        attachments[count++] = entry.mFramebuffer == 0 ? GL_COLOR : GL_COLOR_ATTACHMENT0;
    }
    for (uint32 i = 0; color && i < entry.mColorCount; ++i) {
        attachments[count++] = GL_COLOR_ATTACHMENT0 + i;
    }
    if (depth && entry.mDepth) {
        attachments[count++] = entry.mDepthAttachment;
    }
    if (count != 0) {
        BindFramebuffer(entry.mFramebuffer);
        mInvalidateFramebuffer(GL_FRAMEBUFFER, count, attachments);
    }
}

void DeviceGL::BeginPass(RenderTarget target, const PassActions& actions) {
    assert(mPassTarget == 0);
    const TargetEntry* const entry = mTargets.Get(target.mId);
    if (!entry) {
        assert(false);
        return;
    }
    ++gBackendCounters.mPasses;
    mPassTarget     = target.mId;
    mPassActions    = actions;
    mTargetIsWindow = entry->mWindow;
    // Текстура не может одновременно читаться шейдером и быть целью
    for (uint32 slot = 0; slot < kTextureSlots; ++slot) {
        Bound<GLuint>& bound = mBoundTextures[slot];
        if (bound.mKnown && bound.mValue == 0) {
            continue;
        }
        if (!bound.mKnown || IsPassTexture(bound.mValue)) {
            if (mBoundActiveUnit.Change(slot)) {
                mGl.ActiveTexture(GL_TEXTURE0 + slot);
            }
            mGl.BindTexture(mBoundTextureTargets[slot] ? mBoundTextureTargets[slot] : GL_TEXTURE_2D, 0);
            bound.Change(0);
        }
    }
    BindFramebuffer(entry->mFramebuffer);
    if (!mEs && mBoundFramebufferSrgb.Change(entry->mSrgb)) {
        if (entry->mSrgb) {
            mGl.Enable(GL_FRAMEBUFFER_SRGB);
        } else {
            mGl.Disable(GL_FRAMEBUFFER_SRGB);
        }
    }
    mViewport         = {};
    mViewport.mWidth  = static_cast<float>(entry->mWidth);
    mViewport.mHeight = static_cast<float>(entry->mHeight);

    InvalidateAttachments(*entry, actions.mColorLoad == LoadAction::DontCare, actions.mDepthLoad == LoadAction::DontCare);
    if (actions.mColorLoad == LoadAction::Clear) {
        ClearColor(actions.mClearColor);
    }
    if (actions.mDepthLoad == LoadAction::Clear) {
        ClearDepth(actions.mClearDepth);
    }
}

void DeviceGL::EndPass() {
    assert(mPassTarget != 0);
    if (const TargetEntry* const entry = mTargets.Get(mPassTarget)) {
        InvalidateAttachments(*entry, mPassActions.mColorStore == StoreAction::Discard, mPassActions.mDepthStore == StoreAction::Discard);
    }
    mPassTarget = 0;
}

void DeviceGL::SetPassStore(StoreAction colorStore, StoreAction depthStore) {
    assert(mPassTarget != 0);
    mPassActions.mColorStore = colorStore;
    mPassActions.mDepthStore = depthStore;
}

void DeviceGL::ClearColor(const float* rgba) {
    const TargetEntry* const entry = mTargets.Get(mPassTarget);
    assert(entry);
    if (!entry || (entry->mColorCount == 0 && !entry->mWindow)) {
        return;
    }
    BindFramebuffer(entry->mFramebuffer);
    SetColorMask(kWriteAll);
    mGl.ClearColor(rgba[0], rgba[1], rgba[2], rgba[3]);
    mGl.Clear(GL_COLOR_BUFFER_BIT);
}

void DeviceGL::ClearColorTarget(uint32 index, const float* rgba) {
    const TargetEntry* const entry = mTargets.Get(mPassTarget);
    assert(entry);
    if (!entry || index >= (entry->mWindow ? 1u : entry->mColorCount)) {
        return;
    }
    BindFramebuffer(entry->mFramebuffer);
    SetColorMask(kWriteAll);
    mGl.ClearBufferfv(GL_COLOR, static_cast<GLint>(index), rgba);
}

void DeviceGL::ClearDepth(float z) {
    const TargetEntry* const entry = mTargets.Get(mPassTarget);
    assert(entry);
    if (!entry || !entry->mDepth) {
        return;
    }
    BindFramebuffer(entry->mFramebuffer);
    SetDepthMask(true);
    if (mEs) {
        mGl.ClearDepthf(z);
    } else {
        mGl.ClearDepth(z);
    }
    mGl.Clear(GL_DEPTH_BUFFER_BIT);
}

void DeviceGL::SetViewport(const Viewport& viewport) {
    mViewport = viewport;
}

// --- отрисовка ---

void DeviceGL::SetPipeline(Pipeline pipeline) {
    if (pipeline.mId == 0 || pipeline.mId > mPipelines.size()) {
        return;
    }
    if (pipeline.mId != mPipeline) {
        ++gBackendCounters.mPipelineChanges;
    }
    mPipeline                = pipeline.mId;
    const PipelineDesc& desc = mPipelines[pipeline.mId - 1].mDesc;
    UseProgram(mPrograms[desc.mProgram.mId - 1].mProgram);
    if (mBoundBlendEnable.Change(desc.mBlend.mEnable)) {
        if (desc.mBlend.mEnable) {
            mGl.Enable(GL_BLEND);
        } else {
            mGl.Disable(GL_BLEND);
        }
    }
    if (desc.mBlend.mEnable && mBoundBlendFunc.Change(BlendKey(desc.mBlend) & 0x1FFE)) {
        mGl.BlendFuncSeparate(ToGl(desc.mBlend.mSrcColor), ToGl(desc.mBlend.mDstColor), ToGl(desc.mBlend.mSrcAlpha), ToGl(desc.mBlend.mDstAlpha));
    }
    SetColorMask(desc.mBlend.mWriteMask);
    if (mBoundDepthTest.Change(desc.mDepth.mTest)) {
        if (desc.mDepth.mTest) {
            mGl.Enable(GL_DEPTH_TEST);
        } else {
            mGl.Disable(GL_DEPTH_TEST);
        }
    }
    if (desc.mDepth.mTest) {
        SetDepthMask(desc.mDepth.mWrite);
        if (mBoundDepthFunc.Change(desc.mDepth.mFunc)) {
            mGl.DepthFunc(GL_NEVER + static_cast<GLenum>(desc.mDepth.mFunc));
        }
    }
    if (mBoundCull.Change(desc.mRaster.mCull)) {
        if (desc.mRaster.mCull == CullMode::None) {
            mGl.Disable(GL_CULL_FACE);
        } else {
            mGl.Enable(GL_CULL_FACE);
            mGl.CullFace(desc.mRaster.mCull == CullMode::Front ? GL_FRONT : GL_BACK);
        }
    }
    const RasterState& raster = desc.mRaster;
    const bool offset         = raster.mDepthBias != 0 || raster.mSlopeBias != 0.0f;
    if (mBoundPolygonOffset.Change(offset)) {
        if (offset) {
            mGl.Enable(GL_POLYGON_OFFSET_FILL);
        } else {
            mGl.Disable(GL_POLYGON_OFFSET_FILL);
        }
    }
    const float units = static_cast<float>(raster.mDepthBias);
    if (offset && (mBoundOffset[0] != raster.mSlopeBias || mBoundOffset[1] != units)) {
        mGl.PolygonOffset(raster.mSlopeBias, units);
        mBoundOffset[0] = raster.mSlopeBias;
        mBoundOffset[1] = units;
    }
    if (!mEs && mBoundDepthClamp.Change(!raster.mDepthClip)) {
        if (raster.mDepthClip) {
            mGl.Disable(GL_DEPTH_CLAMP);
        } else {
            mGl.Enable(GL_DEPTH_CLAMP);
        }
    }
}

void DeviceGL::SetVertexBuffer(Buffer buffer, uint32 stride) {
    BufferEntry* const entry = mBuffers.Get(buffer.mId);
    mVertexBuffer            = entry ? entry->mBuffer : 0;
    mVertexStride            = stride;
}

void DeviceGL::SetIndexBuffer(Buffer buffer, IndexFormat format) {
    BufferEntry* const entry = mBuffers.Get(buffer.mId);
    mIndexBuffer             = entry ? entry->mBuffer : 0;
    mIndexFormat             = format;
}

void DeviceGL::SetConstantBuffer(uint32, uint32 slot, Buffer buffer, uint32 offset, uint32 size) {
    if (slot >= kConstantSlots) {
        return;
    }
    BufferEntry* const entry = mBuffers.Get(buffer.mId);
    const GLuint name        = entry ? entry->mBuffer : 0;
    if (entry && entry->mConstantStream && size != 0) {
        assert(offset % mUniformAlignment == 0 && offset + size <= entry->mSize);
        const Bound<GLuint>& bound = mBoundConstants[slot];
        if (!bound.mKnown || bound.mValue != name || mBoundConstantOffsets[slot] != offset || mBoundConstantSizes[slot] != size) {
            mGl.BindBufferRange(GL_UNIFORM_BUFFER, slot, name, offset, size);
            mBoundConstants[slot].Change(name);
            mBoundConstantOffsets[slot] = offset;
            mBoundConstantSizes[slot]   = size;
        }
        return;
    }
    if (entry && entry->mConstantRing) {
        const Bound<GLuint>& bound = mBoundConstants[slot];
        if (!bound.mKnown || bound.mValue != name || mBoundConstantOffsets[slot] != entry->mSlotOffset) {
            BindConstantRange(slot, *entry);
        }
        return;
    }
    if (mBoundConstants[slot].Change(name) || mBoundConstantSizes[slot] != 0) {
        mGl.BindBufferBase(GL_UNIFORM_BUFFER, slot, name);
        mBoundConstantOffsets[slot] = 0;
        mBoundConstantSizes[slot]   = 0;
    }
}

void DeviceGL::SetTextures(uint32 first, uint32 count, const Texture* textures) {
    for (uint32 i = 0; i < count && first + i < kTextureSlots; ++i) {
        const uint32 slot         = first + i;
        TextureEntry* const entry = mTextures.Get(textures[i].mId);
        const bool valid          = entry && entry->mTexture;
        const GLuint name         = valid ? entry->mTexture : mBlankTexture;
        const GLenum target       = valid ? entry->mTarget : GL_TEXTURE_2D;
        const GLenum previous     = mBoundTextureTargets[slot] ? mBoundTextureTargets[slot] : GL_TEXTURE_2D;
        if (mBoundTextures[slot].mKnown && mBoundTextures[slot].mValue == name && previous == target) {
            continue;
        }
        BindTextureUnit(slot, name, target);
        ++gBackendCounters.mTextureBinds;
    }
    if (mTextureSampling) {
        for (uint32 i = 0; i < count && first + i < kTextureSlots; ++i) {
            mSlotTextures[first + i] = textures[i].mId;
        }
    }
}

void DeviceGL::SetSamplers(uint32 first, uint32 count, const Sampler* samplers) {
    for (uint32 i = 0; i < count && first + i < kTextureSlots; ++i) {
        const uint32 slot = first + i;
        const uint32 id   = samplers[i].mId;
        const GLuint name = (id != 0 && id <= mSamplers.size()) ? mSamplers[id - 1] : 0;
        if (mTextureSampling) {
            mSlotSamplers[slot] = name ? id : 0;
            if (mBoundSamplers[slot].Change(0)) {
                mGl.BindSampler(slot, 0);
            }
            continue;
        }
        if (mBoundSamplers[slot].Change(name)) {
            mGl.BindSampler(slot, name);
        }
    }
}

void DeviceGL::ApplySamplersToTextures() {
    for (uint32 slot = 0; slot < kTextureSlots; ++slot) {
        const uint32 id = mSlotSamplers[slot];
        if (id == 0) {
            continue;
        }
        TextureEntry* const entry = mTextures.Get(mSlotTextures[slot]);
        if (!entry || !entry->mTexture || entry->mAppliedSampler == id || !mBoundTextures[slot].mKnown || mBoundTextures[slot].mValue != entry->mTexture) {
            continue;
        }
        const SamplerDesc& desc = mSamplerDescs[id - 1];
        GLint minFilter         = desc.mMin == Filter::Linear ? GL_LINEAR : GL_NEAREST;
        if (desc.mMipmaps) {
            if (desc.mMin == Filter::Linear) {
                minFilter = desc.mMip == Filter::Linear ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR_MIPMAP_NEAREST;
            } else {
                minFilter = desc.mMip == Filter::Linear ? GL_NEAREST_MIPMAP_LINEAR : GL_NEAREST_MIPMAP_NEAREST;
            }
        }
        const GLint wrapU     = desc.mAddressU == Address::Clamp ? GL_CLAMP_TO_EDGE : GL_REPEAT;
        const GLint wrapV     = desc.mAddressV == Address::Clamp ? GL_CLAMP_TO_EDGE : GL_REPEAT;
        const GLenum target   = entry->mTarget;
        const float requested = desc.mMaxAnisotropy > 1 ? static_cast<float>(desc.mMaxAnisotropy) : 1.0f;
        if (mBoundActiveUnit.Change(slot)) {
            mGl.ActiveTexture(GL_TEXTURE0 + slot);
        }
        mGl.TexParameteri(target, GL_TEXTURE_MIN_FILTER, minFilter);
        mGl.TexParameteri(target, GL_TEXTURE_MAG_FILTER, desc.mMag == Filter::Linear ? GL_LINEAR : GL_NEAREST);
        mGl.TexParameteri(target, GL_TEXTURE_WRAP_S, wrapU);
        mGl.TexParameteri(target, GL_TEXTURE_WRAP_T, wrapV);
        mGl.TexParameteri(target, GL_TEXTURE_WRAP_R, wrapU);
        mGl.TexParameterf(target, GL_TEXTURE_MAX_ANISOTROPY_EXT, requested < mMaxAnisotropy ? requested : mMaxAnisotropy);
        mGl.TexParameteri(target, GL_TEXTURE_COMPARE_MODE, desc.mCompare ? GL_COMPARE_REF_TO_TEXTURE : GL_NONE);
        if (desc.mCompare) {
            mGl.TexParameteri(target, GL_TEXTURE_COMPARE_FUNC, static_cast<GLint>(GL_NEVER + static_cast<GLenum>(desc.mCompareFunc)));
        }
        entry->mAppliedSampler = id;
    }
}

// Цель, переворот, вьюпорт и привязка вершин под текущий конвейер.
// vertexOffset - сдвиг указателей атрибутов вместо базовой вершины
bool DeviceGL::PrepareDraw(uintptr_t vertexOffset) {
    const TargetEntry* const target = mTargets.Get(mPassTarget);
    assert(target);
    if (mPipeline == 0 || !target) {
        return false;
    }
    PipelineEntry& pipeline    = mPipelines[mPipeline - 1];
    const VertexLayout& layout = mLayouts[pipeline.mLayout];
    if (layout.mCount != 0 && mVertexBuffer == 0) {
        return false;
    }
    BindFramebuffer(target->mFramebuffer);
    if (mTextureSampling) {
        ApplySamplersToTextures();
    }

    // Переворот y в текстуре зеркалит обход граней
    if (mBoundFrontClockwise.Change(mTargetIsWindow)) {
        mGl.FrontFace(mTargetIsWindow ? GL_CW : GL_CCW);
    }
    ProgramEntry& program = mPrograms[pipeline.mDesc.mProgram.mId - 1];
    UseProgram(program.mProgram);
    const float flip = mTargetIsWindow ? 1.0f : -1.0f;
    if (program.mFlip != flip && program.mFlipLocation >= 0) {
        mGl.Uniform1f(program.mFlipLocation, flip);
        program.mFlip = flip;
    }

    GLint viewport[4] = {
        static_cast<GLint>(std::lround(mViewport.mX)),
        static_cast<GLint>(std::lround(mViewport.mY)),
        static_cast<GLint>(std::lround(mViewport.mWidth)),
        static_cast<GLint>(std::lround(mViewport.mHeight)),
    };
    if (mTargetIsWindow) {
        viewport[1] = static_cast<GLint>(target->mHeight) - viewport[1] - viewport[3];
    }
    if (!mViewportKnown || memcmp(viewport, mBoundViewport, sizeof(viewport)) != 0) {
        mGl.Viewport(viewport[0], viewport[1], viewport[2], viewport[3]);
        memcpy(mBoundViewport, viewport, sizeof(viewport));
    }
    if (!mViewportKnown || mBoundDepthRange[0] != mViewport.mMinDepth || mBoundDepthRange[1] != mViewport.mMaxDepth) {
        if (mEs) {
            mGl.DepthRangef(mViewport.mMinDepth, mViewport.mMaxDepth);
        } else {
            mGl.DepthRange(mViewport.mMinDepth, mViewport.mMaxDepth);
        }
        mBoundDepthRange[0] = mViewport.mMinDepth;
        mBoundDepthRange[1] = mViewport.mMaxDepth;
    }
    mViewportKnown = true;

    const GLuint vertexBuffer = layout.mCount ? mVertexBuffer : 0;
    const uint32 stride       = layout.mCount ? mVertexStride : 0;
    VertexArrayEntry* found   = nullptr;
    for (VertexArrayEntry& entry : mVertexArrays) {
        if (entry.mLayout == pipeline.mLayout && entry.mVertexBuffer == vertexBuffer && entry.mIndexBuffer == mIndexBuffer && entry.mStride == stride) {
            found = &entry;
            break;
        }
    }
    if (!found) {
        VertexArrayEntry entry;
        entry.mLayout       = pipeline.mLayout;
        entry.mVertexBuffer = vertexBuffer;
        entry.mIndexBuffer  = mIndexBuffer;
        entry.mStride       = stride;
        mGl.GenVertexArrays(1, &entry.mVertexArray);
        BindVertexArray(entry.mVertexArray);
        if (mIndexBuffer) {
            mGl.BindBuffer(GL_ELEMENT_ARRAY_BUFFER, mIndexBuffer);
        }
        for (uint32 i = 0; i < layout.mCount && i < kMaxVertexAttribs; ++i) {
            mGl.EnableVertexAttribArray(AttribLocation(layout.mAttribs[i]));
        }
        mVertexArrays.push_back(entry);
        found = &mVertexArrays.back();
    }
    BindVertexArray(found->mVertexArray);
    if (layout.mCount && (!found->mPointersSet || found->mOffset != vertexOffset)) {
        mGl.BindBuffer(GL_ARRAY_BUFFER, vertexBuffer);
        for (uint32 i = 0; i < layout.mCount && i < kMaxVertexAttribs; ++i) {
            const VertexAttrib& attrib = layout.mAttribs[i];
            GLint size                 = 4;
            GLenum type                = GL_FLOAT;
            GLboolean normalized       = GL_FALSE;
            if (attrib.mFormat == AttribFormat::Float2) {
                size = 2;
            } else if (attrib.mFormat == AttribFormat::Float3) {
                size = 3;
            } else if (attrib.mFormat == AttribFormat::UByte4NormBgra) {
                // Перестановка каналов - в шейдере: в GLES нет формата BGRA для атрибутов
                type       = GL_UNSIGNED_BYTE;
                normalized = GL_TRUE;
            }
            mGl.VertexAttribPointer(AttribLocation(attrib), size, type, normalized, static_cast<GLsizei>(stride), reinterpret_cast<const void*>(vertexOffset + attrib.mOffset));
        }
        found->mOffset      = vertexOffset;
        found->mPointersSet = true;
    }
    return true;
}

void DeviceGL::Draw(uint32 vertexCount, uint32 firstVertex) {
    if (PrepareDraw(0)) {
        mGl.DrawArrays(mPipelines[mPipeline - 1].mMode, static_cast<GLint>(firstVertex), static_cast<GLsizei>(vertexCount));
    }
}

// В GLES 3.0 без расширения нет базовой вершины у индексной отрисовки: вместо
// неё сдвигаются указатели атрибутов. Без известного диапазона драйвер (Mali)
// на каждую новую часть кольца индексов читает её и ищет min/max
void DeviceGL::DrawIndexed(uint32 indexCount, uint32 firstIndex, int32 baseVertex, uint32 vertexCount) {
    if (mIndexBuffer == 0 || baseVertex < 0 || vertexCount == 0) {
        return;
    }
    const bool wide           = mIndexFormat == IndexFormat::Uint32;
    const GLenum type         = wide ? GL_UNSIGNED_INT : GL_UNSIGNED_SHORT;
    const void* const indices = reinterpret_cast<const void*>(static_cast<uintptr_t>(firstIndex) * (wide ? sizeof(uint32) : sizeof(uint16)));
    const GLuint last         = vertexCount - 1;
    if (mGl.DrawRangeElementsBaseVertex) {
        if (PrepareDraw(0)) {
            mGl.DrawRangeElementsBaseVertex(mPipelines[mPipeline - 1].mMode, 0, last, static_cast<GLsizei>(indexCount), type, indices, baseVertex);
        }
        return;
    }
    if (mGl.DrawElementsBaseVertex) {
        if (PrepareDraw(0)) {
            mGl.DrawElementsBaseVertex(mPipelines[mPipeline - 1].mMode, static_cast<GLsizei>(indexCount), type, indices, baseVertex);
        }
        return;
    }
    if (PrepareDraw(static_cast<uintptr_t>(baseVertex) * mVertexStride)) {
        mGl.DrawRangeElements(mPipelines[mPipeline - 1].mMode, 0, last, static_cast<GLsizei>(indexCount), type, indices);
    }
}

// Кадр не уходит дальше одного вперёд видеокарты: ожидание конца прошлого кадра
void DeviceGL::Present(bool vsync) {
    assert(mPassTarget == 0);
    if (!mContext) {
        return;
    }
    const int32 interval = vsync ? 1 : 0;
    if (interval != mSwapInterval) {
        SDL_GL_SetSwapInterval(interval);
        mSwapInterval = interval;
    }
    const uint64 waitStart = gFrameTiming ? platform::PerfCounter() : 0;
    SDL_GL_SwapWindow(static_cast<SDL_Window*>(mWindow));
    if (mFrameFence) {
        mGl.ClientWaitSync(mFrameFence, GL_SYNC_FLUSH_COMMANDS_BIT, 1000000000ull);
        mGl.DeleteSync(mFrameFence);
    }
    if (waitStart != 0) {
        gBackendCounters.mWaitTicks += platform::PerfCounter() - waitStart;
    }
    mFrameFence = mGl.FenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);
    // Кадр перед прошлым для следующего кадра закончен ожиданием выше
    for (uint32 id = 1; id <= mBuffers.mItems.size(); ++id) {
        if (BufferEntry* const entry = mBuffers.Get(id); entry && entry->mPersistent) {
            entry->mRing.EndFrame();
            entry->mRing.Release(PersistentRing::Wait::FrameBeforePrevious);
        }
    }
    PublishBackendCounters();
}

} // namespace rhi
