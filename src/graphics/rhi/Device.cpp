#include "graphics/rhi/Device.h"

#include "graphics/rhi/CommandList.h"
#include "graphics/rhi/CommandPlayer.h"
#include "graphics/rhi/PersistentAccess.h"
#include "graphics/rhi/ThreadedDevice.h"
#include "graphics/rhi/gl/DeviceGL.h"

#ifdef _WIN32
#include "graphics/rhi/d3d11/DeviceD3D11.h"
#endif

namespace rhi {

void Device::InsertCommands(CommandList& list) {
    CommandPlayer player;
    player.SetDirect(this);
    list.GetCommands().TakeUnsent([&player](const uint8* begin, const uint8* end) { player.Play(begin, end); });
    list.Reset();
}

Device* CreateBackendDevice(Backend backend, PersistentAccess** persistent) {
    if (persistent) {
        *persistent = nullptr;
    }
    switch (backend) {
        case Backend::D3D11:
#ifdef _WIN32
            return new DeviceD3D11;
#else
            return nullptr;
#endif
        case Backend::OpenGL:
        case Backend::OpenGLES: {
            DeviceGL* const device = new DeviceGL(backend == Backend::OpenGLES);
            if (persistent) {
                *persistent = device;
            }
            return device;
        }
    }
    return nullptr;
}

Device* CreateDevice(Backend backend) {
    if (gRenderThread == 0) {
        return CreateBackendDevice(backend, nullptr);
    }
    PersistentAccess* persistent = nullptr;
    Device* const device         = CreateBackendDevice(backend, &persistent);
    if (!device) {
        return nullptr;
    }
    return new ThreadedDevice(device, persistent, gRenderThread == 1);
}

} // namespace rhi
