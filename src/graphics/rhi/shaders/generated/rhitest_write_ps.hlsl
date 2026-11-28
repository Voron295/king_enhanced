// Сгенерировано tools/shaders/build_shaders.py из RhiTest.slang (PSWrite), не править
#pragma pack_matrix(column_major)
#ifdef SLANG_HLSL_ENABLE_NVAPI
#include "nvHLSLExtns.h"
#endif

#ifndef __DXC_VERSION_MAJOR
    // warning X3557: loop doesn't seem to do anything, forcing loop to unroll
    #pragma warning(disable: 3557)
#endif

struct WriteOut_0
{
    float4 c0_0 : SV_Target0;
    float4 c1_0 : SV_Target1;
    float4 c2_0 : SV_Target2;
    float4 c3_0 : SV_Target3;
};

struct VSOut_0
{
    float4 pos_0 : SV_Position;
    float2 uv_0 : TEXCOORD0;
};

WriteOut_0 PSWrite(VSOut_0 i_0)
{
    WriteOut_0 o_0;
    o_0.c0_0 = float4(i_0.uv_0, 0.20000000298023224, 0.80000001192092896);
    o_0.c1_0 = float4(0.20000000298023224, 0.40000000596046448, 0.60000002384185791, 0.3333333432674408);
    o_0.c2_0 = float4(1.5, 0.25, 2.0, 1.0);
    o_0.c3_0 = float4(-1.5, 0.125, 100.0, 0.5);
    return o_0;
}

