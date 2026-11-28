#include "graphics/rhi/gl/GlFunctions.h"

#include "core/Log.h"

#include <SDL3/SDL_video.h>

namespace rhi {

namespace {

template <typename T>
bool LoadFunction(T& function, const char* name) {
    function = reinterpret_cast<T>(SDL_GL_GetProcAddress(name));
    if (!function) {
        DebugLog("OpenGL: function %s is missing", name);
        return false;
    }
    return true;
}

} // namespace

bool GlFunctions::Load(bool es) {
    bool ok = true;
#define RHI_GL_LOAD(type, name) ok = LoadFunction(name, "gl" #name) && ok;
    RHI_GL_COMMON_FUNCTIONS(RHI_GL_LOAD)
    if (es) {
        RHI_GL_ES_FUNCTIONS(RHI_GL_LOAD)
    } else {
        RHI_GL_DESKTOP_FUNCTIONS(RHI_GL_LOAD)
    }
#undef RHI_GL_LOAD
    return ok;
}

} // namespace rhi
