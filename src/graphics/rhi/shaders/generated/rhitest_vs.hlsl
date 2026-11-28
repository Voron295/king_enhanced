// Сгенерировано tools/shaders/build_shaders.py из RhiTest.slang (VSTest), не править
#pragma pack_matrix(column_major)
#ifdef SLANG_HLSL_ENABLE_NVAPI
#include "nvHLSLExtns.h"
#endif

#ifndef __DXC_VERSION_MAJOR
    // warning X3557: loop doesn't seem to do anything, forcing loop to unroll
    #pragma warning(disable: 3557)
#endif

float4 RhiPosition_0(float4 p_0)
{
    return p_0;
}

struct VSOut_0
{
    float4 pos_0 : SV_Position;
    float2 uv_0 : TEXCOORD0;
};

VSOut_0 FullScreen_0(uint id_0, float z_0)
{
    float2 uv_1 = float2(float(id_0 << int(1) & 2U), float(id_0 & 2U));
    VSOut_0 o_0;
    o_0.uv_0 = uv_1;
    o_0.pos_0 = RhiPosition_0(float4(uv_1 * float2(2.0, -2.0) + float2(-1.0, 1.0), z_0, 1.0));
    return o_0;
}

VSOut_0 VSTest(uint id_1 : SV_VertexID)
{
    return FullScreen_0(id_1, 0.25);
}

