#include "ErrorName.h"

#include <cstring>

// 0x720638 - общий статический буфер результата
static char gErrorNameBuf[256] = {};

// Таблица HRESULT -> строка, включая пробелы и табы в хвостах коротких D3D-токенов
static const char* GetErrorNameById(uint32 errorId) {
    switch (errorId) {
        // --- Direct3D ---
        case 0x80004002u:
            return "(nointerface)";
        case 0x887602BCu:
            return "BADMAJORVERSION        ";
        case 0x887602BDu:
            return "BADMINORVERSION        ";
        case 0x8876081Eu:
            return "CONFLICTINGTEXTUREFILTER ";
        case 0x88760826u:
            return "CONFLICTINGTEXTUREPALETTE";
        case 0x88760821u:
            return "CONFLICTINGRENDERSTATE ";
        case 0x88760802u:
            return "COLORKEYATTACHED";
        case 0x887602C3u:
            return "DEVICEAGGREGATED       ";
        case 0x887602CDu:
            return "EXECUTE_CLIPPED_FAILED ";
        case 0x887602C6u:
            return "EXECUTE_CREATE_FAILED  ";
        case 0x887602C7u:
            return "EXECUTE_DESTROY_FAILED ";
        case 0x887602CCu:
            return "EXECUTE_FAILED         ";
        case 0x887602C8u:
            return "EXECUTE_LOCK_FAILED    ";
        case 0x887602CAu:
            return "EXECUTE_LOCKED         ";
        case 0x887602CBu:
            return "EXECUTE_NOT_LOCKED     ";
        case 0x887602C9u:
            return "EXECUTE_UNLOCK_FAILED  ";
        case 0x887602C2u:
            return "INITFAILED             ";
        case 0x88760302u:
            return "INBEGIN                ";
        case 0x88760835u:
            return "INBEGINSTATEBLOCK                ";
        case 0x887602C1u:
            return "INVALID_DEVICE         ";
        case 0x887602DFu:
            return "INVALIDCURRENTVIEWPORT ";
        case 0x887602E8u:
            return "INVALIDPALETTE         ";
        case 0x88760824u:
            return "INVALIDMATRIX          ";
        case 0x887602E0u:
            return "INVALIDPRIMITIVETYPE   ";
        case 0x887602E3u:
            return "INVALIDRAMPTEXTURE     ";
        case 0x887602E1u:
            return "INVALIDVERTEXTYPE      ";
        case 0x88760800u:
            return "INVALIDVERTEXFORMAT    ";
        case 0x88760834u:
            return "INVALIDSTATEBLOCK      ";
        case 0x887602EEu:
            return "LIGHT_SET_FAILED       ";
        case 0x887602EFu:
            return "LIGHTHASVIEWPORT       ";
        case 0x887602F0u:
            return "LIGHTNOTINTHISVIEWPORT ";
        case 0x887602E4u:
            return "MATERIAL_CREATE_FAILED ";
        case 0x887602E5u:
            return "MATERIAL_DESTROY_FAILED";
        case 0x887602E7u:
            return "MATERIAL_GETDATA_FAILED";
        case 0x887602E6u:
            return "MATERIAL_SETDATA_FAILED";
        case 0x887602DAu:
            return "MATRIX_CREATE_FAILED   ";
        case 0x887602DBu:
            return "MATRIX_DESTROY_FAILED  ";
        case 0x887602DDu:
            return "MATRIX_GETDATA_FAILED  ";
        case 0x887602DCu:
            return "MATRIX_SETDATA_FAILED  ";
        case 0x88760307u:
            return "NOCURRENTVIEWPORT      ";
        case 0x88760303u:
            return "NOTINBEGIN             ";
        case 0x88760836u:
            return "NOTINBEGINSTATEBLOCK   ";
        case 0x88760304u:
            return "NOVIEWPORTS            ";
        case 0x887602FAu:
            return "SCENE_BEGIN_FAILED     ";
        case 0x887602FBu:
            return "SCENE_END_FAILED       ";
        case 0x887602F8u:
            return "SCENE_IN_SCENE         ";
        case 0x887602F9u:
            return "SCENE_NOT_IN_SCENE     ";
        case 0x887602DEu:
            return "SETVIEWPORTDATA_FAILED ";
        case 0x887602EBu:
            return "SURFACENOTINVIDMEM     ";
        case 0x887602E2u:
            return "TEXTURE_BADSIZE        ";
        case 0x887602D1u:
            return "TEXTURE_CREATE_FAILED  ";
        case 0x887602D2u:
            return "TEXTURE_DESTROY_FAILED ";
        case 0x887602D9u:
            return "TEXTURE_GETSURF_FAILED ";
        case 0x887602D5u:
            return "TEXTURE_LOAD_FAILED    ";
        case 0x887602D3u:
            return "TEXTURE_LOCK_FAILED    ";
        case 0x887602D7u:
            return "TEXTURE_LOCKED         ";
        case 0x887602D0u:
            return "TEXTURE_NO_SUPPORT     ";
        case 0x887602D8u:
            return "TEXTURE_NOT_LOCKED     ";
        case 0x887602D6u:
            return "TEXTURE_SWAP_FAILED    ";
        case 0x887602D4u:
            return "TEXTURE_UNLOCK_FAILED  ";
        case 0x8876081Du:
            return "TOOMANYOPERATIONS        ";
        case 0x88760823u:
            return "TOOMANYPRIMITIVES        ";
        case 0x8876081Cu:
            return "UNSUPPORTEDALPHAARG      ";
        case 0x8876081Bu:
            return "UNSUPPORTEDALPHAOPERATION";
        case 0x8876081Au:
            return "UNSUPPORTEDCOLORARG      ";
        case 0x88760819u:
            return "UNSUPPORTEDCOLOROPERATION";
        case 0x8876081Fu:
            return "UNSUPPORTEDFACTORVALUE   ";
        case 0x88760822u:
            return "UNSUPPORTEDTEXTUREFILTER ";
        case 0x8876080Du:
            return "VBUF_CREATE_FAILED\t";
        case 0x8876080Eu:
            return "VERTEXBUFFERLOCKED\t";
        case 0x8876080Cu:
            return "VERTEXBUFFEROPTIMIZED";
        case 0x8876080Fu:
            return "VERTEXBUFFERUNLOCKFAILED";
        case 0x88760305u:
            return "VIEWPORTDATANOTSET     ";
        case 0x88760306u:
            return "VIEWPORTHASNODEVICE    ";
        case 0x88760818u:
            return "WRONGTEXTUREFORMAT       ";
        case 0x887602E9u:
            return "ZBUFF_NEEDS_SYSTEMMEMORY";
        case 0x887602EAu:
            return "ZBUFF_NEEDS_VIDEOMEMORY ";
        case 0x88760816u:
            return "ZBUFFER_NOTPRESENT ";
        // --- DirectDraw ---
        case 0x88760005u:
            return "already initialized";
        case 0x8876023Eu:
            return "A DirectDrawClipper object is attached to a source surface that has passed into a call to the IDirectDrawSurface3::BltFast method.";
        case 0x8876000Au:
            return "A surface cannot be attached to another requested surface. ";
        case 0x88760014u:
            return "A surface cannot be detached from another requested surface. ";
        case 0x88760249u:
            return "Windows cannot create any more device contexts (DCs). ";
        case 0x88760247u:
            return "Primary and 3-D surfaces, or surfaces that are implicitly created, cannot be duplicated. ";
        case 0x887601B3u:
            return "Access to this surface is refused because an attempt was made to lock the primary surface without DCI support. ";
        case 0x88760280u:
            return "An attempt to page lock a surface failed. Page lock will not work on a display-memory surface or an emulated primary surface. ";
        case 0x88760294u:
            return "An attempt to page unlock a surface failed. Page unlock will not work on a display-memory surface or an emulated primary surface. ";
        case 0x88760237u:
            return "An attempt was made to set a clip list for a DirectDrawClipper object that is already monitoring a window handle. ";
        case 0x88760190u:
            return "No source color key is specified for this operation. ";
        case 0x88760028u:
            return "No support is currently available. ";
        case 0x8876026Cu:
            return "A device context (DC) has already been returned for this surface. Only one DC can be retrieved for each surface. ";
        case 0x887602BBu:
            return "Surfaces created by one direct draw device cannot be used directly by another direct draw device.";
        case 0x88760232u:
            return "A DirectDraw object representing this driver has already been created for this process. ";
        case 0x88760037u:
            return "An exception was encountered while performing the requested operation. ";
        case 0x88760245u:
            return "An attempt was made to set the cooperative level when it was already set to exclusive. ";
        case 0x80004005u:
            return "There is an undefined error condition. ";
        case 0x8876005Au:
            return "The height of the provided rectangle is not a multiple of the required alignment. ";
        case 0x8876023Bu:
            return "The DirectDraw cooperative level window handle has already been set. It cannot be reset while the process has surfaces or palettes created. ";
        case 0x8876023Au:
            return "DirectDraw is prevented from restoring state because the DirectDraw cooperative level window handle has been subclassed. ";
        case 0x8876024Cu:
            return "The surface cannot be restored because it is an implicitly created surface. ";
        case 0x8876005Fu:
            return "The primary surface creation request does not match with the existing primary surface. ";
        case 0x88760064u:
            return "One or more of the capability bits passed to the callback function are incorrect. ";
        case 0x8876006Eu:
            return "DirectDraw does not support the provided clip list. ";
        case 0x88760231u:
            return "The globally unique identifier (GUID) passed to the DirectDrawCreate function is not a valid DirectDraw driver identifier. ";
        case 0x88760078u:
            return "DirectDraw does not support the requested mode. ";
        case 0x88760082u:
            return "DirectDraw received a pointer that was an invalid DirectDraw object. ";
        case 0x80070057u:
            return "One or more of the parameters passed to the method are incorrect. ";
        case 0x88760091u:
            return "The pixel format was invalid as specified. ";
        case 0x88760243u:
            return "The position of the overlay on the destination is no longer legal. ";
        case 0x88760096u:
            return "The provided rectangle was invalid. ";
        case 0x88760250u:
            return "The requested operation could not be performed because the surface was of the wrong type. ";
        case 0x887600A0u:
            return "One or more surfaces are locked, causing the failure of the requested operation. ";
        case 0x887602B2u:
            return "There is more data available than the specified buffer size can hold.";
        case 0x887600AAu:
            return "No 3-D hardware or emulation is present. ";
        case 0x887600B4u:
            return "No alpha acceleration hardware is present or available, causing the failure of the requested operation. ";
        case 0x8876023Fu:
            return "No blitter hardware is present. ";
        case 0x887600CDu:
            return "No clip list is available. ";
        case 0x88760238u:
            return "No DirectDrawClipper object is attached to the surface object. ";
        case 0x887600D2u:
            return "The operation cannot be carried out because no color-conversion hardware is present or available. ";
        case 0x887600D7u:
            return "The surface does not currently have a color key. ";
        case 0x887600DCu:
            return "The operation cannot be carried out because there is no hardware support for the destination color key. ";
        case 0x887600D4u:
            return "A create function is called without the IDirectDraw2::SetCooperativeLevel method being called. ";
        case 0x8876024Au:
            return "No DC has ever been created for this surface. ";
        case 0x88760240u:
            return "No DirectDraw raster operation (ROP) hardware is available. ";
        case 0x88760233u:
            return "Hardware-only DirectDraw object creation is not possible; the driver does not support any hardware. ";
        case 0x887600DEu:
            return "DirectDraw support is not possible with the current display driver. ";
        case 0x88760235u:
            return "Software emulation is not available. ";
        case 0x887600E1u:
            return "The operation requires the application to have exclusive mode, but the application does not have exclusive mode. ";
        case 0x887600E6u:
            return "Flipping visible surfaces is not supported. ";
        case 0x887600F0u:
            return "No GDI is present. ";
        case 0x88760239u:
            return "Clipper notification requires a window handle, or no window handle has been previously set as the cooperative level window handle. ";
        case 0x8876024Fu:
            return "The operation cannot be carried out because no mipmap texture mapping hardware is present or available. ";
        case 0x887600FAu:
            return "The operation cannot be carried out because no mirroring hardware is present or available. ";
        case 0x88760276u:
            return "An attempt was made to allocate non-local video memory from a device that does not support non-local video memory.";
        case 0x88760258u:
            return "The device does not support optimized surfaces.";
        case 0x88760242u:
            return "The IDirectDrawSurface3::GetOverlayPosition method is called on an overlay that the IDirectDrawSurface3::UpdateOverlay method has not been called on to establish a destination. ";
        case 0x88760104u:
            return "The operation cannot be carried out because no overlay hardware is present or available. ";
        case 0x8876023Cu:
            return "No palette object is attached to this surface. ";
        case 0x8876023Du:
            return "There is no hardware support for 16- or 256-color palettes. ";
        case 0x88760118u:
            return "The operation cannot be carried out because no appropriate raster operation hardware is present or available. ";
        case 0x88760122u:
            return "The operation cannot be carried out because no rotation hardware is present or available. ";
        case 0x88760136u:
            return "The operation cannot be carried out because there is no hardware support for stretching. ";
        case 0x8876013Cu:
            return "The DirectDrawSurface object is not using a 4-bit color palette and the requested operation requires a 4-bit color palette. ";
        case 0x8876013Du:
            return "The DirectDrawSurface object is not using a 4-bit color index palette and the requested operation requires a 4-bit color index palette. ";
        case 0x88760140u:
            return "The DirectDrawSurface object is not using an 8-bit color palette and the requested operation requires an 8-bit color palette. ";
        case 0x88760244u:
            return "An overlay component is called for a non-overlay surface. ";
        case 0x8876014Au:
            return "The operation cannot be carried out because no texture-mapping hardware is present or available. ";
        case 0x88760246u:
            return "An attempt has been made to flip a surface that cannot be flipped. ";
        case 0x887600FFu:
            return "The requested item was not found. ";
        case 0x800401F0u:
            return "An attempt was made to call an interface method of a DirectDraw object created by CoCreateInstance before the object was initialized. ";
        case 0x88760259u:
            return "The surface is an optimized surface, but it has not yet been allocated any memory.";
        case 0x88760248u:
            return "An attempt is made to unlock a surface that was not locked. ";
        case 0x887602A8u:
            return "An attempt is made to page unlock a surface with no outstanding page locks. ";
        case 0x8876024Du:
            return "The surface being used is not a palette-based surface. ";
        case 0x8876014Fu:
            return "The operation cannot be carried out because there is no hardware support for vertical blank synchronized operations. ";
        case 0x88760154u:
            return "The operation to create a z-buffer in display memory or to perform a blit using a z-buffer cannot be carried out because there is no hardware support for z-buffers. ";
        case 0x8876015Eu:
            return "The overlay surfaces cannot be z-layered based on the z-order because the hardware does not support z-ordering of overlays. ";
        case 0x88760168u:
            return "The hardware needed for the requested operation has already been allocated. ";
        case 0x8007000Eu:
            return "DirectDraw does not have enough memory to perform the operation. ";
        case 0x8876017Cu:
            return "DirectDraw does not have enough display memory to perform the operation. ";
        case 0x8876017Eu:
            return "The hardware does not support clipped overlays. ";
        case 0x88760180u:
            return "An attempt was made to have more than one color key active on an overlay. ";
        case 0x88760241u:
            return "The IDirectDrawSurface3::GetOverlayPosition method is called on a hidden overlay. ";
        case 0x88760183u:
            return "Access to this palette is refused because the palette is locked by another thread. ";
        case 0x88760234u:
            return "This process has already created a primary surface. ";
        case 0x88760236u:
            return "The region passed to the IDirectDrawClipper::GetClipList method is too small. ";
        case 0x8876019Au:
            return "An attempt was made to attach a surface to another surface to which it is already attached. ";
        case 0x887601A4u:
            return "An attempt was made to make a surface a dependency of another surface to which it is already dependent. ";
        case 0x887601AEu:
            return "Access to the surface is refused because the surface is locked by another thread. ";
        case 0x887601B8u:
            return "Access to the surface is refused because the surface is obscured. ";
        case 0x887601C2u:
            return "Access to the surface is refused because the surface memory is gone. The DirectDrawSurface object representing this surface should have the IDirectDrawSurface3::Restore method called on it. ";
        case 0x887601CCu:
            return "The requested surface is not attached. ";
        case 0x887601D6u:
            return "The height requested by DirectDraw is too large. ";
        case 0x887601E0u:
            return "The size requested by DirectDraw is too large. However, the individual height and width are OK. ";
        case 0x887601EAu:
            return "The width requested by DirectDraw is too large. ";
        case 0x80004001u:
            return "The operation is not supported. ";
        case 0x887601FEu:
            return "The FourCC format requested is not supported by DirectDraw. ";
        case 0x88760208u:
            return "The bitmask in the pixel format requested is not supported by DirectDraw. ";
        case 0x8876024Eu:
            return "The display is currently in an unsupported mode. ";
        case 0x88760219u:
            return "A vertical blank is in progress. ";
        case 0x887602B7u:
            return "The video port is not active.";
        case 0x8876021Cu:
            return "The previous blit operation that is transferring information to or from this surface is incomplete. ";
        case 0x8876024Bu:
            return "This surface cannot be restored because it was created in a different mode. ";
        case 0x88760230u:
            return "The provided rectangle was not horizontally aligned on a required boundary. ";
        default:
            return "(unknown)";
    }
}

// 0x5D4B70
char* GetErrorName(int32 errorId, const char* prefix) {
    if (prefix) {
        strcpy(gErrorNameBuf, prefix);
        strcat(gErrorNameBuf, " ");
    } else {
        gErrorNameBuf[0] = 0;
    }
    strcat(gErrorNameBuf, GetErrorNameById((uint32)errorId));
    return gErrorNameBuf;
}
