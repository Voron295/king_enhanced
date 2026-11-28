#pragma once
#include "core/common.h"

#if defined(_WIN32) && !defined(NOMINMAX)
#define NOMINMAX
#endif
#include <SDL3/SDL_platform.h>
#ifdef SDL_PLATFORM_IOS
// На iOS SDL прячет объявления GL; функции всё равно берутся по имени
#undef SDL_PLATFORM_IOS
#include <SDL3/SDL_opengl.h>
#define SDL_PLATFORM_IOS 1
#else
#include <SDL3/SDL_opengl.h>
#endif

// Функции общие для GL 3.3 core и GLES 3.0
#define RHI_GL_COMMON_FUNCTIONS(X)                               \
    X(decltype(&::glClear), Clear)                               \
    X(decltype(&::glFinish), Finish)                             \
    X(decltype(&::glClearColor), ClearColor)                     \
    X(decltype(&::glColorMask), ColorMask)                       \
    X(decltype(&::glDepthMask), DepthMask)                       \
    X(decltype(&::glDepthFunc), DepthFunc)                       \
    X(decltype(&::glEnable), Enable)                             \
    X(decltype(&::glDisable), Disable)                           \
    X(decltype(&::glCullFace), CullFace)                         \
    X(decltype(&::glFrontFace), FrontFace)                       \
    X(decltype(&::glViewport), Viewport)                         \
    X(decltype(&::glPixelStorei), PixelStorei)                   \
    X(decltype(&::glReadPixels), ReadPixels)                     \
    X(decltype(&::glGetError), GetError)                         \
    X(decltype(&::glGetIntegerv), GetIntegerv)                   \
    X(decltype(&::glGetFloatv), GetFloatv)                       \
    X(decltype(&::glGetString), GetString)                       \
    X(decltype(&::glGenTextures), GenTextures)                   \
    X(decltype(&::glDeleteTextures), DeleteTextures)             \
    X(decltype(&::glBindTexture), BindTexture)                   \
    X(decltype(&::glTexImage2D), TexImage2D)                     \
    X(decltype(&::glTexSubImage2D), TexSubImage2D)               \
    X(PFNGLTEXIMAGE3DPROC, TexImage3D)                           \
    X(PFNGLTEXSUBIMAGE3DPROC, TexSubImage3D)                     \
    X(decltype(&::glPolygonOffset), PolygonOffset)               \
    X(decltype(&::glTexParameteri), TexParameteri)               \
    X(decltype(&::glTexParameterf), TexParameterf)               \
    X(decltype(&::glDrawArrays), DrawArrays)                     \
    X(decltype(&::glDrawElements), DrawElements)                 \
    X(PFNGLDRAWRANGEELEMENTSPROC, DrawRangeElements)             \
    X(decltype(&::glFlush), Flush)                               \
    X(PFNGLACTIVETEXTUREPROC, ActiveTexture)                     \
    X(PFNGLBLENDFUNCSEPARATEPROC, BlendFuncSeparate)             \
    X(PFNGLBLENDEQUATIONPROC, BlendEquation)                     \
    X(PFNGLGETSTRINGIPROC, GetStringi)                           \
    X(PFNGLGENERATEMIPMAPPROC, GenerateMipmap)                   \
    X(PFNGLGENSAMPLERSPROC, GenSamplers)                         \
    X(PFNGLDELETESAMPLERSPROC, DeleteSamplers)                   \
    X(PFNGLBINDSAMPLERPROC, BindSampler)                         \
    X(PFNGLSAMPLERPARAMETERIPROC, SamplerParameteri)             \
    X(PFNGLSAMPLERPARAMETERFPROC, SamplerParameterf)             \
    X(PFNGLGENBUFFERSPROC, GenBuffers)                           \
    X(PFNGLDELETEBUFFERSPROC, DeleteBuffers)                     \
    X(PFNGLBINDBUFFERPROC, BindBuffer)                           \
    X(PFNGLBUFFERDATAPROC, BufferData)                           \
    X(PFNGLMAPBUFFERRANGEPROC, MapBufferRange)                   \
    X(PFNGLUNMAPBUFFERPROC, UnmapBuffer)                         \
    X(PFNGLBINDBUFFERBASEPROC, BindBufferBase)                   \
    X(PFNGLBINDBUFFERRANGEPROC, BindBufferRange)                 \
    X(PFNGLGENVERTEXARRAYSPROC, GenVertexArrays)                 \
    X(PFNGLDELETEVERTEXARRAYSPROC, DeleteVertexArrays)           \
    X(PFNGLBINDVERTEXARRAYPROC, BindVertexArray)                 \
    X(PFNGLVERTEXATTRIBPOINTERPROC, VertexAttribPointer)         \
    X(PFNGLENABLEVERTEXATTRIBARRAYPROC, EnableVertexAttribArray) \
    X(PFNGLGENFRAMEBUFFERSPROC, GenFramebuffers)                 \
    X(PFNGLDELETEFRAMEBUFFERSPROC, DeleteFramebuffers)           \
    X(PFNGLBINDFRAMEBUFFERPROC, BindFramebuffer)                 \
    X(PFNGLFRAMEBUFFERTEXTURE2DPROC, FramebufferTexture2D)       \
    X(PFNGLFRAMEBUFFERTEXTURELAYERPROC, FramebufferTextureLayer) \
    X(PFNGLCLEARBUFFERFVPROC, ClearBufferfv)                     \
    X(PFNGLCHECKFRAMEBUFFERSTATUSPROC, CheckFramebufferStatus)   \
    X(PFNGLBLITFRAMEBUFFERPROC, BlitFramebuffer)                 \
    X(PFNGLDRAWBUFFERSPROC, DrawBuffers)                         \
    X(decltype(&::glReadBuffer), ReadBuffer)                     \
    X(PFNGLCREATESHADERPROC, CreateShader)                       \
    X(PFNGLSHADERSOURCEPROC, ShaderSource)                       \
    X(PFNGLCOMPILESHADERPROC, CompileShader)                     \
    X(PFNGLGETSHADERIVPROC, GetShaderiv)                         \
    X(PFNGLGETSHADERINFOLOGPROC, GetShaderInfoLog)               \
    X(PFNGLDELETESHADERPROC, DeleteShader)                       \
    X(PFNGLCREATEPROGRAMPROC, CreateProgram)                     \
    X(PFNGLATTACHSHADERPROC, AttachShader)                       \
    X(PFNGLDETACHSHADERPROC, DetachShader)                       \
    X(PFNGLLINKPROGRAMPROC, LinkProgram)                         \
    X(PFNGLGETPROGRAMIVPROC, GetProgramiv)                       \
    X(PFNGLGETPROGRAMINFOLOGPROC, GetProgramInfoLog)             \
    X(PFNGLDELETEPROGRAMPROC, DeleteProgram)                     \
    X(PFNGLUSEPROGRAMPROC, UseProgram)                           \
    X(PFNGLGETUNIFORMLOCATIONPROC, GetUniformLocation)           \
    X(PFNGLUNIFORM1IPROC, Uniform1i)                             \
    X(PFNGLUNIFORM1FPROC, Uniform1f)                             \
    X(PFNGLGETUNIFORMBLOCKINDEXPROC, GetUniformBlockIndex)       \
    X(PFNGLUNIFORMBLOCKBINDINGPROC, UniformBlockBinding)         \
    X(PFNGLGETACTIVEUNIFORMBLOCKIVPROC, GetActiveUniformBlockiv) \
    X(PFNGLFENCESYNCPROC, FenceSync)                             \
    X(PFNGLCLIENTWAITSYNCPROC, ClientWaitSync)                   \
    X(PFNGLDELETESYNCPROC, DeleteSync)

// Только GL 3.3 core
#define RHI_GL_DESKTOP_FUNCTIONS(X)                            \
    X(decltype(&::glClearDepth), ClearDepth)                   \
    X(decltype(&::glDepthRange), DepthRange)                   \
    X(PFNGLDRAWELEMENTSBASEVERTEXPROC, DrawElementsBaseVertex) \
    X(PFNGLDRAWRANGEELEMENTSBASEVERTEXPROC, DrawRangeElementsBaseVertex)

// Только GLES 3.0
#define RHI_GL_ES_FUNCTIONS(X)           \
    X(PFNGLCLEARDEPTHFPROC, ClearDepthf) \
    X(PFNGLDEPTHRANGEFPROC, DepthRangef)

namespace rhi {

// Указатели на функции GL текущего контекста
struct GlFunctions {
#define RHI_GL_DECLARE(type, name) type name {};
    RHI_GL_COMMON_FUNCTIONS(RHI_GL_DECLARE)
    RHI_GL_DESKTOP_FUNCTIONS(RHI_GL_DECLARE)
    RHI_GL_ES_FUNCTIONS(RHI_GL_DECLARE)
#undef RHI_GL_DECLARE

    // Неизменяемое хранилище и виды текстур (GL 4.2 и 4.3 или расширения): без
    // них нет видов sRGB
    PFNGLTEXSTORAGE2DPROC TexStorage2D {};
    PFNGLTEXTUREVIEWPROC TextureView {};

    // Контекст должен быть текущим. false - нет хотя бы одной нужной функции
    // профиля (имя уходит в журнал)
    bool Load(bool es);
};

} // namespace rhi
