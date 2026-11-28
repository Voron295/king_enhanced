#version 330
// Сгенерировано tools/shaders/build_shaders.py из DeferredLight.slang (PSLight), не править

struct _Array_std140_vector_int_4_2
{
    ivec4 data[2];
};

struct _Array_std140_vector_float_4_64
{
    vec4 data[64];
};

struct _Array_std140_vector_float_4_16
{
    vec4 data[16];
};

struct _Array_std140_vector_float_4_4
{
    vec4 data[4];
};

const vec3 _2028[4] = vec3[](vec3(1.0, 0.3499999940395355224609375, 0.3499999940395355224609375), vec3(0.3499999940395355224609375, 1.0, 0.3499999940395355224609375), vec3(0.3499999940395355224609375, 0.5, 1.0), vec3(1.0, 1.0, 0.300000011920928955078125));

layout(std140) uniform DeferredLighting
{
    vec4 gProjection;
    vec4 gDepthParams;
    vec4 gViewport;
    vec4 gTargetSize;
    vec4 gTonemap;
    ivec4 gLightCount;
    vec4 gClusters;
    _Array_std140_vector_int_4_2 gDirectional;
    vec4 gWet;
} DeferredLighting_1;

layout(std140) uniform DeferredShadows
{
    _Array_std140_vector_float_4_64 gShadowMatrix;
    _Array_std140_vector_float_4_16 gShadowRect;
    vec4 gShadowParams;
    _Array_std140_vector_float_4_16 gCascadeMatrix;
    vec4 gCascadeSplit;
    vec4 gCascadeTexel;
    vec4 gCascadeParams;
    vec4 gCascadePcf;
    _Array_std140_vector_float_4_4 gCascadeCenter;
    vec4 gShadowFilter;
} DeferredShadows_1;

uniform sampler2D tex1;
uniform sampler2D tex2;
uniform sampler2D tex0;
uniform sampler2D tex3;
uniform usampler2D tex5;
uniform usampler2D tex6;
uniform sampler2D tex4;
uniform usampler2D tex7;
uniform sampler2DArrayShadow tex9;
uniform sampler2DShadow tex8;

in vec2 vUv;
layout(location = 0) out vec4 rhi_FragColor;

void main()
{
    bool _4433 = false;
    bool _2818 = false;
    do
    {
        vec4 sampled = texture(tex1, vUv);
        int encoded = int(sampled.w + 0.5);
        int kind = encoded & 3;
        int _81 = (encoded >> 2) & 255;
        if (kind == 2)
        {
            rhi_FragColor = vec4(0.0, 0.0, 0.0, 1.0);
            break;
        }
        vec4 sampled_1 = texture(tex2, vUv);
        float fog = sampled_1.w;
        vec3 lit;
        if ((kind & 1) != 0)
        {
            float _10;
            if (kind == 3)
            {
                _10 = 0.5;
            }
            else
            {
                _10 = 0.0;
            }
            vec4 g0 = texture(tex0, vUv);
            vec3 _2360;
            if (sampled.z >= 1.5)
            {
                float _2423 = sampled.x;
                float _2428 = (1.0 - abs(_2423)) - abs(sampled.y);
                vec3 _2418 = vec3(_2423, sampled.y, _2428);
                if (_2428 < 0.0)
                {
                    float _2419;
                    if (_2418.x >= 0.0)
                    {
                        _2419 = 1.0;
                    }
                    else
                    {
                        _2419 = -1.0;
                    }
                    float _2420;
                    if (_2418.y >= 0.0)
                    {
                        _2420 = 1.0;
                    }
                    else
                    {
                        _2420 = -1.0;
                    }
                    vec2 _2452 = (vec2(1.0) - abs(_2418.yx)) * vec2(_2419, _2420);
                    vec3 _4935 = _2418;
                    _4935.x = _2452.x;
                    _4935.y = _2452.y;
                    _2418 = _4935;
                }
                _2360 = normalize(_2418.xzy);
            }
            else
            {
                vec2 _2380 = (sampled.xy * 2.0) - vec2(1.0);
                float _2381 = _2380.x;
                float _2386 = (1.0 - abs(_2381)) - abs(_2380.y);
                vec3 _2373 = vec3(_2381, _2380.y, _2386);
                if (_2386 < 0.0)
                {
                    float _2374;
                    if (_2373.x >= 0.0)
                    {
                        _2374 = 1.0;
                    }
                    else
                    {
                        _2374 = -1.0;
                    }
                    float _2375;
                    if (_2373.y >= 0.0)
                    {
                        _2375 = 1.0;
                    }
                    else
                    {
                        _2375 = -1.0;
                    }
                    vec2 _2410 = (vec2(1.0) - abs(_2373.yx)) * vec2(_2374, _2375);
                    vec3 _4931 = _2373;
                    _4931.x = _2410.x;
                    _4931.y = _2410.y;
                    _2373 = _4931;
                }
                _2360 = normalize(_2373);
            }
            float _260 = sampled.z;
            float _2462;
            do
            {
                if (_260 >= 1.5)
                {
                    _2462 = _260 - 2.0;
                    break;
                }
                float _2463;
                if (_260 < 0.0)
                {
                    _2463 = (-1.0) - _260;
                }
                else
                {
                    _2463 = _260;
                }
                _2462 = _2463;
                break;
            } while(false);
            float power;
            if ((encoded & 1024) != 0)
            {
                vec4 _295 = g0;
                _295.w = (_295.w * DeferredLighting_1.gWet.x) * mix(1.0, DeferredLighting_1.gWet.w, clamp(_2462, 0.0, 1.0) * DeferredLighting_1.gWet.z);
                g0 = _295;
                power = DeferredLighting_1.gWet.y;
            }
            else
            {
                power = exp2(_2462 * 8.0);
            }
            vec4 sampled_2 = texture(tex3, vUv);
            float _2488 = DeferredLighting_1.gDepthParams.y / (sampled_2.x - DeferredLighting_1.gDepthParams.x);
            vec2 _2502 = ((((vUv * DeferredLighting_1.gTargetSize.xy) - DeferredLighting_1.gViewport.xy) * DeferredLighting_1.gViewport.zw) * 2.0) - vec2(1.0);
            _2502.y = -_2502.y;
            vec3 _2525 = vec3(((_2502.x - DeferredLighting_1.gProjection.z) * _2488) / DeferredLighting_1.gProjection.x, ((_2502.y - DeferredLighting_1.gProjection.w) * _2488) / DeferredLighting_1.gProjection.y, _2488);
            vec3 _384 = normalize(-_2525);
            vec3 diffuse = vec3(0.0);
            vec3 specular = vec3(0.0);
            vec2 _398 = ((vUv * DeferredLighting_1.gTargetSize.xy) - DeferredLighting_1.gViewport.xy) * DeferredLighting_1.gViewport.zw;
            uvec4 sampled_3 = texelFetch(tex5, ivec2((clamp(int(_398.y * 9.0), 0, 8) * 16) + clamp(int(_398.x * 16.0), 0, 15), clamp(int(floor(log(max(_2525.z, 9.9999999747524270787835121154785e-07) / DeferredLighting_1.gClusters.y) * DeferredLighting_1.gClusters.x)), 0, 23)), 0);
            uint _450 = sampled_3.x;
            int _453 = int(_450 >> 12u);
            int _459 = min(DeferredLighting_1.gLightCount.x, 8);
            int _463 = _459 + int(_450 & 4095u);
            int n = 0;
            int k;
            bool _26;
            float visibility;
            float _2621;
            bool _2625;
            float _2626;
            float _2776;
            bool _2777;
            float _2806;
            bool _2819;
            bool _2821;
            float _2822;
            float _2914;
            bool _2933;
            int _2934;
            float _2935;
            float _3020;
            bool _3021;
            float _3065;
            bool _3066;
            float _3095;
            bool _3136;
            int _3137;
            float _3138;
            float _3223;
            bool _3224;
            float _3268;
            bool _3269;
            float _3298;
            float _3340;
            float _3357;
            bool _3358;
            float _3458;
            float _3480;
            float _3502;
            float _3524;
            float _3546;
            vec4 _3567;
            vec4 _3568;
            vec4 _3569;
            vec4 _3570;
            float _3769;
            float _3843;
            float _3865;
            float _3887;
            float _3904;
            bool _3905;
            float _4005;
            float _4027;
            float _4049;
            float _4071;
            float _4093;
            vec4 _4114;
            vec4 _4115;
            vec4 _4116;
            vec4 _4117;
            float _4316;
            float _4390;
            float _4412;
            vec3 _4434;
            bool _4435;
            float _4496;
            float _4516;
            float _4517;
            vec3 _4518;
            vec2 _4734;
            float _4735;
            int _4736;
            float _4737;
            float _4738;
            vec2 _4761;
            float _4762;
            int _4763;
            float _4764;
            float _4765;
            vec4 _4880;
            float _4881;
            float _4882;
            vec4 _4901;
            float _4902;
            float _4903;
            for (;;)
            {
                bool _39_ladder_break = false;
                do
                {
                    if (!(n < _463))
                    {
                        _39_ladder_break = true;
                        break;
                    }
                    if (n < _459)
                    {
                        k = DeferredLighting_1.gDirectional.data[n >> 2][n & 3];
                    }
                    else
                    {
                        int index = (_453 + n) - _459;
                        k = int(texelFetch(tex6, ivec2(index & 511, index >> 9), 0).x);
                    }
                    vec4 _2580 = texelFetch(tex4, ivec2(4, k), 0);
                    vec4 _4832 = texelFetch(tex4, ivec2(0, k), 0);
                    vec4 _4833 = texelFetch(tex4, ivec2(1, k), 0);
                    vec4 _4834 = texelFetch(tex4, ivec2(2, k), 0);
                    vec4 _4835 = texelFetch(tex4, ivec2(3, k), 0);
                    vec4 _4836 = _2580;
                    vec4 _4837 = texelFetch(tex4, ivec2(5, k), 0);
                    vec4 _4838 = texelFetch(tex4, ivec2(6, k), 0);
                    vec4 _4839 = texelFetch(tex4, ivec2(7, k), 0);
                    vec4 _4840 = texelFetch(tex4, ivec2(8, k), 0);
                    if (_2580.z != 0.0)
                    {
                        _26 = !(((texelFetch(tex7, ivec2(k >> 5, _81), 0).x >> uint(k & 31)) & 1u) != 0u);
                    }
                    else
                    {
                        _26 = false;
                    }
                    if (_26)
                    {
                        break;
                    }
                    if (_4840.x > 0.5)
                    {
                        do
                        {
                            int _2634 = int(_4840.x + 0.5) - 1;
                            if (_4840.y <= 0.0)
                            {
                                _2621 = 1.0;
                                break;
                            }
                            float _2624 = 0.0;
                            if (_2634 == 16)
                            {
                                _2818 = false;
                                do
                                {
                                    int _2830 = int(DeferredShadows_1.gCascadeParams.x + 0.5);
                                    _2624 = 0.0;
                                    int _2820 = 0;
                                    for (;;)
                                    {
                                        bool _2838_ladder_break = false;
                                        do
                                        {
                                            if (!(_2820 < 4))
                                            {
                                                _2838_ladder_break = true;
                                                break;
                                            }
                                            if (_2820 >= _2830)
                                            {
                                                _2838_ladder_break = true;
                                                break;
                                            }
                                            if (DeferredShadows_1.gCascadeParams.w > 0.5)
                                            {
                                                _2914 = length(_2525 - DeferredShadows_1.gCascadeCenter.data[_2820].xyz);
                                            }
                                            else
                                            {
                                                _2914 = _2525.z;
                                            }
                                            if (_2914 > DeferredShadows_1.gCascadeSplit[_2820])
                                            {
                                                _2821 = true;
                                            }
                                            else
                                            {
                                                int _2942 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                                do
                                                {
                                                    if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                    {
                                                        _3021 = true;
                                                    }
                                                    else
                                                    {
                                                        _3021 = DeferredShadows_1.gCascadeTexel[_2820] <= 0.0;
                                                    }
                                                    if (_3021)
                                                    {
                                                        _3020 = 1.0;
                                                        break;
                                                    }
                                                    _3020 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_2820]);
                                                    break;
                                                } while(false);
                                                if (_2942 >= 3)
                                                {
                                                    _2933 = _2942 <= 5;
                                                }
                                                else
                                                {
                                                    _2933 = false;
                                                }
                                                if (_2933)
                                                {
                                                    _2934 = clamp(int(floor((((float(3 + (2 * (_2942 - 3))) * _3020) - 1.0) * 0.5) + 0.5)), 1, _2942 + (-2)) + 2;
                                                    _2935 = 1.0;
                                                }
                                                else
                                                {
                                                    _2934 = _2942;
                                                    _2935 = _3020;
                                                }
                                                do
                                                {
                                                    if (_2934 == 1)
                                                    {
                                                        _3065 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                        break;
                                                    }
                                                    if (_2934 == 2)
                                                    {
                                                        _3066 = true;
                                                    }
                                                    else
                                                    {
                                                        _3066 = _2934 == 6;
                                                    }
                                                    if (_3066)
                                                    {
                                                        _3065 = DeferredShadows_1.gCascadePcf.y;
                                                        break;
                                                    }
                                                    if (_2934 >= 3)
                                                    {
                                                        _3066 = _2934 <= 5;
                                                    }
                                                    else
                                                    {
                                                        _3066 = false;
                                                    }
                                                    if (_3066)
                                                    {
                                                        _3065 = float(_2934 - 3) + 1.5;
                                                        break;
                                                    }
                                                    _3065 = 0.0;
                                                    break;
                                                } while(false);
                                                float _2958 = _2935;
                                                float _2959 = _3065 * _2958;
                                                if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                                {
                                                    _3095 = max(1.0, _2959);
                                                }
                                                else
                                                {
                                                    _3095 = 1.0;
                                                }
                                                vec3 _2967 = _2525 + (_2360 * ((_4840.z * _3095) * DeferredShadows_1.gCascadeTexel[_2820]));
                                                int _3109 = _2820 * 4;
                                                vec3 _3135 = (((DeferredShadows_1.gCascadeMatrix.data[_3109].xyz * _2967.x) + (DeferredShadows_1.gCascadeMatrix.data[_3109 + 1].xyz * _2967.y)) + (DeferredShadows_1.gCascadeMatrix.data[_3109 + 2].xyz * _2967.z)) + DeferredShadows_1.gCascadeMatrix.data[_3109 + 3].xyz;
                                                float _2973 = (_2959 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                                float _2974 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                                float _2976 = 1.0 - _2974;
                                                _4880 = vec4(_2974, _2974, _2976, _2976);
                                                _4881 = float(_2820);
                                                _4882 = _3135.z;
                                                _4734 = _3135.xy;
                                                _4735 = DeferredShadows_1.gCascadeParams.z * _2935;
                                                _4736 = _2934;
                                                _4737 = DeferredShadows_1.gCascadePcf.y;
                                                if (_3135.z >= 1.0)
                                                {
                                                    _2935 = 1.0;
                                                }
                                                else
                                                {
                                                    _2935 = -1.0;
                                                }
                                                _4738 = _2935;
                                                if (_3135.x < _2973)
                                                {
                                                    _2933 = true;
                                                }
                                                else
                                                {
                                                    _2933 = _3135.y < _2973;
                                                }
                                                if (_2933)
                                                {
                                                    _2933 = true;
                                                }
                                                else
                                                {
                                                    _2933 = _3135.x > (1.0 - _2973);
                                                }
                                                if (_2933)
                                                {
                                                    _2933 = true;
                                                }
                                                else
                                                {
                                                    _2933 = _3135.y > (1.0 - _2973);
                                                }
                                                _2821 = !(!_2933);
                                            }
                                            if (_2821)
                                            {
                                                break;
                                            }
                                            _4901 = _4880;
                                            _4902 = _4881;
                                            _4903 = _4882;
                                            _4761 = _4734;
                                            _4762 = _4735;
                                            _4763 = _4736;
                                            _4764 = _4737;
                                            _4765 = _4738;
                                            if (_2820 > 0)
                                            {
                                                _2822 = DeferredShadows_1.gCascadeSplit[_2820 - 1];
                                            }
                                            else
                                            {
                                                _2822 = DeferredShadows_1.gCascadePcf.w;
                                            }
                                            float _2879 = (DeferredShadows_1.gCascadeSplit[_2820] - _2822) * DeferredShadows_1.gCascadeParams.y;
                                            if (_2879 > 0.0)
                                            {
                                                _2822 = clamp((_2914 - (DeferredShadows_1.gCascadeSplit[_2820] - _2879)) / _2879, 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _2822 = 0.0;
                                            }
                                            _2624 = _2822;
                                            if (_2822 > 0.0)
                                            {
                                                if ((_2820 + 1) >= _2830)
                                                {
                                                    _4765 = 1.0;
                                                }
                                                else
                                                {
                                                    int _2896 = _2820 + 1;
                                                    int _3145 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                                    do
                                                    {
                                                        if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                        {
                                                            _3224 = true;
                                                        }
                                                        else
                                                        {
                                                            _3224 = DeferredShadows_1.gCascadeTexel[_2896] <= 0.0;
                                                        }
                                                        if (_3224)
                                                        {
                                                            _3223 = 1.0;
                                                            break;
                                                        }
                                                        _3223 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_2896]);
                                                        break;
                                                    } while(false);
                                                    if (_3145 >= 3)
                                                    {
                                                        _3136 = _3145 <= 5;
                                                    }
                                                    else
                                                    {
                                                        _3136 = false;
                                                    }
                                                    if (_3136)
                                                    {
                                                        _3137 = clamp(int(floor((((float(3 + (2 * (_3145 - 3))) * _3223) - 1.0) * 0.5) + 0.5)), 1, _3145 + (-2)) + 2;
                                                        _3138 = 1.0;
                                                    }
                                                    else
                                                    {
                                                        _3137 = _3145;
                                                        _3138 = _3223;
                                                    }
                                                    do
                                                    {
                                                        if (_3137 == 1)
                                                        {
                                                            _3268 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                            break;
                                                        }
                                                        if (_3137 == 2)
                                                        {
                                                            _3269 = true;
                                                        }
                                                        else
                                                        {
                                                            _3269 = _3137 == 6;
                                                        }
                                                        if (_3269)
                                                        {
                                                            _3268 = DeferredShadows_1.gCascadePcf.y;
                                                            break;
                                                        }
                                                        if (_3137 >= 3)
                                                        {
                                                            _3269 = _3137 <= 5;
                                                        }
                                                        else
                                                        {
                                                            _3269 = false;
                                                        }
                                                        if (_3269)
                                                        {
                                                            _3268 = float(_3137 - 3) + 1.5;
                                                            break;
                                                        }
                                                        _3268 = 0.0;
                                                        break;
                                                    } while(false);
                                                    float _3161 = _3138;
                                                    float _3162 = _3268 * _3161;
                                                    if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                                    {
                                                        _3298 = max(1.0, _3162);
                                                    }
                                                    else
                                                    {
                                                        _3298 = 1.0;
                                                    }
                                                    vec3 _3170 = _2525 + (_2360 * ((_4840.z * _3298) * DeferredShadows_1.gCascadeTexel[_2896]));
                                                    int _3312 = _2896 * 4;
                                                    vec3 _3338 = (((DeferredShadows_1.gCascadeMatrix.data[_3312].xyz * _3170.x) + (DeferredShadows_1.gCascadeMatrix.data[_3312 + 1].xyz * _3170.y)) + (DeferredShadows_1.gCascadeMatrix.data[_3312 + 2].xyz * _3170.z)) + DeferredShadows_1.gCascadeMatrix.data[_3312 + 3].xyz;
                                                    float _3176 = (_3162 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                                    float _3177 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                                    float _3179 = 1.0 - _3177;
                                                    _4901 = vec4(_3177, _3177, _3179, _3179);
                                                    _4902 = float(_2896);
                                                    _4903 = _3338.z;
                                                    _4761 = _3338.xy;
                                                    _4762 = DeferredShadows_1.gCascadeParams.z * _3138;
                                                    _4763 = _3137;
                                                    _4764 = DeferredShadows_1.gCascadePcf.y;
                                                    if (_3338.z >= 1.0)
                                                    {
                                                        _3138 = 1.0;
                                                    }
                                                    else
                                                    {
                                                        _3138 = -1.0;
                                                    }
                                                    _4765 = _3138;
                                                    if (_3338.x < _3176)
                                                    {
                                                        _3136 = true;
                                                    }
                                                    else
                                                    {
                                                        _3136 = _3338.y < _3176;
                                                    }
                                                    if (_3136)
                                                    {
                                                        _3136 = true;
                                                    }
                                                    else
                                                    {
                                                        _3136 = _3338.x > (1.0 - _3176);
                                                    }
                                                    if (_3136)
                                                    {
                                                        _3136 = true;
                                                    }
                                                    else
                                                    {
                                                        _3136 = _3338.y > (1.0 - _3176);
                                                    }
                                                    if (!(!_3136))
                                                    {
                                                        _2624 = 0.0;
                                                    }
                                                }
                                            }
                                            _2818 = true;
                                            _2819 = true;
                                            _2838_ladder_break = true;
                                            break;
                                        } while(false);
                                        if (_2838_ladder_break)
                                        {
                                            break;
                                        }
                                        _2820++;
                                        continue;
                                    }
                                    if (_2818)
                                    {
                                        break;
                                    }
                                    _2818 = true;
                                    _2819 = false;
                                    break;
                                } while(false);
                                if (!_2819)
                                {
                                    _2621 = 1.0;
                                    break;
                                }
                            }
                            else
                            {
                                if (_2634 < 0)
                                {
                                    _2625 = true;
                                }
                                else
                                {
                                    _2625 = _2634 >= 16;
                                }
                                if (_2625)
                                {
                                    _2621 = 1.0;
                                    break;
                                }
                                int _2653 = int(DeferredShadows_1.gShadowParams.y + 0.5);
                                do
                                {
                                    if (_2653 == 1)
                                    {
                                        _2776 = DeferredShadows_1.gShadowParams.z * 0.5;
                                        break;
                                    }
                                    if (_2653 == 2)
                                    {
                                        _2777 = true;
                                    }
                                    else
                                    {
                                        _2777 = _2653 == 6;
                                    }
                                    if (_2777)
                                    {
                                        _2776 = DeferredShadows_1.gShadowParams.z;
                                        break;
                                    }
                                    if (_2653 >= 3)
                                    {
                                        _2777 = _2653 <= 5;
                                    }
                                    else
                                    {
                                        _2777 = false;
                                    }
                                    if (_2777)
                                    {
                                        _2776 = float(_2653 - 3) + 1.5;
                                        break;
                                    }
                                    _2776 = 0.0;
                                    break;
                                } while(false);
                                if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                {
                                    _2806 = max(1.0, _2776);
                                }
                                else
                                {
                                    _2806 = 1.0;
                                }
                                vec3 _2666 = _2525 + (_2360 * ((_4840.z * _2806) * length(_4832.xyz - _2525)));
                                int _2667 = _2634 * 4;
                                vec4 _2689 = (((DeferredShadows_1.gShadowMatrix.data[_2667] * _2666.x) + (DeferredShadows_1.gShadowMatrix.data[_2667 + 1] * _2666.y)) + (DeferredShadows_1.gShadowMatrix.data[_2667 + 2] * _2666.z)) + DeferredShadows_1.gShadowMatrix.data[_2667 + 3];
                                if (_2689.w <= 0.0)
                                {
                                    _2621 = 1.0;
                                    break;
                                }
                                vec3 _2696 = _2689.xyz / vec3(_2689.w);
                                float _2701 = _2696.z;
                                if (_2701 >= 1.0)
                                {
                                    _2625 = true;
                                }
                                else
                                {
                                    _2625 = _2696.x < DeferredShadows_1.gShadowRect.data[_2634].x;
                                }
                                if (_2625)
                                {
                                    _2625 = true;
                                }
                                else
                                {
                                    _2625 = _2696.y < DeferredShadows_1.gShadowRect.data[_2634].y;
                                }
                                if (_2625)
                                {
                                    _2625 = true;
                                }
                                else
                                {
                                    _2625 = _2696.x > DeferredShadows_1.gShadowRect.data[_2634].z;
                                }
                                if (_2625)
                                {
                                    _2625 = true;
                                }
                                else
                                {
                                    _2625 = _2696.y > DeferredShadows_1.gShadowRect.data[_2634].w;
                                }
                                if (_2625)
                                {
                                    _2621 = 1.0;
                                    break;
                                }
                                float _2735 = DeferredShadows_1.gShadowParams.x * 0.5;
                                vec4 _2743 = vec4(DeferredShadows_1.gShadowRect.data[_2634].xy + vec2(_2735), DeferredShadows_1.gShadowRect.data[_2634].zw - vec2(_2735));
                                _4880 = _2743;
                                _4881 = -1.0;
                                _4882 = _2701;
                                vec2 _2746 = _2696.xy;
                                _4734 = _2746;
                                _4735 = DeferredShadows_1.gShadowParams.x;
                                _4736 = _2653;
                                _4737 = DeferredShadows_1.gShadowParams.z;
                                _4738 = -1.0;
                                _4901 = _2743;
                                _4902 = -1.0;
                                _4903 = _2701;
                                _4761 = _2746;
                                _4762 = DeferredShadows_1.gShadowParams.x;
                                _4763 = _2653;
                                _4764 = DeferredShadows_1.gShadowParams.z;
                                _4765 = -1.0;
                            }
                            do
                            {
                                if (_4738 >= 0.0)
                                {
                                    _3340 = _4738;
                                    break;
                                }
                                do
                                {
                                    if (_4736 == 1)
                                    {
                                        float _3367 = _4737 * _4735;
                                        float _3368 = _3367 * 0.5;
                                        float _3369 = _3367 * (-0.5);
                                        do
                                        {
                                            vec2 _3465 = clamp(_4734 + vec2(_3369), _4880.xy, _4880.zw);
                                            if (_4881 < 0.0)
                                            {
                                                _3458 = texture(tex8, vec3(_3465, _4882));
                                                break;
                                            }
                                            _3458 = texture(tex9, vec4(vec3(_3465, _4881), _4882));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _3487 = clamp(_4734 + vec2(_3368, _3369), _4880.xy, _4880.zw);
                                            if (_4881 < 0.0)
                                            {
                                                _3480 = texture(tex8, vec3(_3487, _4882));
                                                break;
                                            }
                                            _3480 = texture(tex9, vec4(vec3(_3487, _4881), _4882));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _3509 = clamp(_4734 + vec2(_3369, _3368), _4880.xy, _4880.zw);
                                            if (_4881 < 0.0)
                                            {
                                                _3502 = texture(tex8, vec3(_3509, _4882));
                                                break;
                                            }
                                            _3502 = texture(tex9, vec4(vec3(_3509, _4881), _4882));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _3531 = clamp(_4734 + vec2(_3368), _4880.xy, _4880.zw);
                                            if (_4881 < 0.0)
                                            {
                                                _3524 = texture(tex8, vec3(_3531, _4882));
                                                break;
                                            }
                                            _3524 = texture(tex9, vec4(vec3(_3531, _4881), _4882));
                                            break;
                                        } while(false);
                                        _3357 = (((_3458 + _3480) + _3502) + _3524) * 0.25;
                                        break;
                                    }
                                    if (_4736 == 2)
                                    {
                                        int _3359 = -1;
                                        float _3360 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_3359 <= 1))
                                            {
                                                break;
                                            }
                                            int _3361 = -1;
                                            for (;;)
                                            {
                                                if (!(_3361 <= 1))
                                                {
                                                    break;
                                                }
                                                do
                                                {
                                                    vec2 _3553 = clamp(_4734 + (vec2(float(_3361), float(_3359)) * (_4737 * _4735)), _4880.xy, _4880.zw);
                                                    if (_4881 < 0.0)
                                                    {
                                                        _3546 = texture(tex8, vec3(_3553, _4882));
                                                        break;
                                                    }
                                                    _3546 = texture(tex9, vec4(vec3(_3553, _4881), _4882));
                                                    break;
                                                } while(false);
                                                _3361++;
                                                _3360 += _3546;
                                                continue;
                                            }
                                            _3359++;
                                            continue;
                                        }
                                        _3357 = _3360 * 0.111111111938953399658203125;
                                        break;
                                    }
                                    if (_4736 >= 3)
                                    {
                                        _3358 = _4736 <= 5;
                                    }
                                    else
                                    {
                                        _3358 = false;
                                    }
                                    if (_3358)
                                    {
                                        int _3440 = 3 + (2 * (_4736 - 3));
                                        vec2 _3579 = (_4734 / vec2(_4735)) + vec2(0.5);
                                        vec2 _3580 = floor(_3579);
                                        vec2 _3581 = _3579 - _3580;
                                        vec2 _3584 = (_3580 - vec2(0.5)) * _4735;
                                        float _3585 = _3581.x;
                                        if (_3440 == 3)
                                        {
                                            float _3700 = 2.0 * _3585;
                                            float _3701 = 3.0 - _3700;
                                            float _3702 = 1.0 + _3700;
                                            _3567 = vec4(_3701, _3702, 0.0, 0.0);
                                            _3568 = vec4(((2.0 - _3585) / _3701) - 1.0, (_3585 / _3702) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_3440 == 5)
                                            {
                                                float _3685 = 3.0 * _3585;
                                                float _3686 = 4.0 - _3685;
                                                float _3687 = 1.0 + _3685;
                                                _3567 = vec4(_3686, 7.0, _3687, 0.0);
                                                _3568 = vec4(((3.0 - (2.0 * _3585)) / _3686) - 2.0, (3.0 + _3585) * 0.14285714924335479736328125, (_3585 / _3687) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _3659 = 5.0 * _3585;
                                                float _3660 = _3659 - 6.0;
                                                float _3661 = 11.0 * _3585;
                                                float _3662 = _3661 - 28.0;
                                                float _3664 = (-17.0) - _3661;
                                                float _3666 = (-1.0) - _3659;
                                                _3567 = vec4(_3660, _3662, _3664, _3666);
                                                float _3668 = 4.0 * _3585;
                                                _3568 = vec4(((_3668 - 5.0) / _3660) - 3.0, ((_3668 - 16.0) / _3662) - 1.0, (((-5.0) - (7.0 * _3585)) / _3664) + 1.0, ((-_3585) / _3666) + 3.0);
                                            }
                                        }
                                        float _3587 = _3581.y;
                                        if (_3440 == 3)
                                        {
                                            float _3757 = 2.0 * _3587;
                                            float _3758 = 3.0 - _3757;
                                            float _3759 = 1.0 + _3757;
                                            _3569 = vec4(_3758, _3759, 0.0, 0.0);
                                            _3570 = vec4(((2.0 - _3587) / _3758) - 1.0, (_3587 / _3759) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_3440 == 5)
                                            {
                                                float _3742 = 3.0 * _3587;
                                                float _3743 = 4.0 - _3742;
                                                float _3744 = 1.0 + _3742;
                                                _3569 = vec4(_3743, 7.0, _3744, 0.0);
                                                _3570 = vec4(((3.0 - (2.0 * _3587)) / _3743) - 2.0, (3.0 + _3587) * 0.14285714924335479736328125, (_3587 / _3744) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _3716 = 5.0 * _3587;
                                                float _3717 = _3716 - 6.0;
                                                float _3718 = 11.0 * _3587;
                                                float _3719 = _3718 - 28.0;
                                                float _3721 = (-17.0) - _3718;
                                                float _3723 = (-1.0) - _3716;
                                                _3569 = vec4(_3717, _3719, _3721, _3723);
                                                float _3725 = 4.0 * _3587;
                                                _3570 = vec4(((_3725 - 5.0) / _3717) - 3.0, ((_3725 - 16.0) / _3719) - 1.0, (((-5.0) - (7.0 * _3587)) / _3721) + 1.0, ((-_3587) / _3723) + 3.0);
                                            }
                                        }
                                        int _3590 = (_3440 / 2) + 1;
                                        int _3571 = 0;
                                        float _3572 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_3571 < 4))
                                            {
                                                break;
                                            }
                                            if (_3571 >= _3590)
                                            {
                                                break;
                                            }
                                            int _3573 = 0;
                                            for (;;)
                                            {
                                                if (!(_3573 < 4))
                                                {
                                                    break;
                                                }
                                                if (_3573 >= _3590)
                                                {
                                                    break;
                                                }
                                                int _3615 = _3573;
                                                do
                                                {
                                                    vec2 _3776 = clamp(_3584 + (vec2(_3568[_3615], _3570[_3571]) * _4735), _4880.xy, _4880.zw);
                                                    if (_4881 < 0.0)
                                                    {
                                                        _3769 = texture(tex8, vec3(_3776, _4882));
                                                        break;
                                                    }
                                                    _3769 = texture(tex9, vec4(vec3(_3776, _4881), _4882));
                                                    break;
                                                } while(false);
                                                _3573++;
                                                _3572 += ((_3567[_3615] * _3569[_3571]) * _3769);
                                                continue;
                                            }
                                            _3571++;
                                            continue;
                                        }
                                        _3357 = _3572 / (dot(_3567, vec4(1.0)) * dot(_3569, vec4(1.0)));
                                        break;
                                    }
                                    if (_4736 == 6)
                                    {
                                        int _3450 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                        float _3451 = _4737 * _4735;
                                        float _3795 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                        int _3790 = 0;
                                        float _3791 = 0.0;
                                        float _3796 = float(_3450);
                                        for (;;)
                                        {
                                            if (!(_3790 < 32))
                                            {
                                                break;
                                            }
                                            if (_3790 >= _3450)
                                            {
                                                break;
                                            }
                                            float _3817 = (float(_3790) * 2.3999631404876708984375) + _3795;
                                            do
                                            {
                                                vec2 _3850 = clamp(_4734 + (vec2(cos(_3817), sin(_3817)) * (sqrt((float(_3790) + 0.5) / _3796) * _3451)), _4880.xy, _4880.zw);
                                                if (_4881 < 0.0)
                                                {
                                                    _3843 = texture(tex8, vec3(_3850, _4882));
                                                    break;
                                                }
                                                _3843 = texture(tex9, vec4(vec3(_3850, _4881), _4882));
                                                break;
                                            } while(false);
                                            _3790++;
                                            _3791 += _3843;
                                            continue;
                                        }
                                        _3357 = _3791 / _3796;
                                        break;
                                    }
                                    do
                                    {
                                        vec2 _3872 = clamp(_4734, _4880.xy, _4880.zw);
                                        if (_4881 < 0.0)
                                        {
                                            _3865 = texture(tex8, vec3(_3872, _4882));
                                            break;
                                        }
                                        _3865 = texture(tex9, vec4(vec3(_3872, _4881), _4882));
                                        break;
                                    } while(false);
                                    _3357 = _3865;
                                    break;
                                } while(false);
                                _3340 = _3357;
                                break;
                            } while(false);
                            if (_2624 > 0.0)
                            {
                                do
                                {
                                    if (_4765 >= 0.0)
                                    {
                                        _3887 = _4765;
                                        break;
                                    }
                                    do
                                    {
                                        if (_4763 == 1)
                                        {
                                            float _3914 = _4764 * _4762;
                                            float _3915 = _3914 * 0.5;
                                            float _3916 = _3914 * (-0.5);
                                            do
                                            {
                                                vec2 _4012 = clamp(_4761 + vec2(_3916), _4901.xy, _4901.zw);
                                                if (_4902 < 0.0)
                                                {
                                                    _4005 = texture(tex8, vec3(_4012, _4903));
                                                    break;
                                                }
                                                _4005 = texture(tex9, vec4(vec3(_4012, _4902), _4903));
                                                break;
                                            } while(false);
                                            do
                                            {
                                                vec2 _4034 = clamp(_4761 + vec2(_3915, _3916), _4901.xy, _4901.zw);
                                                if (_4902 < 0.0)
                                                {
                                                    _4027 = texture(tex8, vec3(_4034, _4903));
                                                    break;
                                                }
                                                _4027 = texture(tex9, vec4(vec3(_4034, _4902), _4903));
                                                break;
                                            } while(false);
                                            do
                                            {
                                                vec2 _4056 = clamp(_4761 + vec2(_3916, _3915), _4901.xy, _4901.zw);
                                                if (_4902 < 0.0)
                                                {
                                                    _4049 = texture(tex8, vec3(_4056, _4903));
                                                    break;
                                                }
                                                _4049 = texture(tex9, vec4(vec3(_4056, _4902), _4903));
                                                break;
                                            } while(false);
                                            do
                                            {
                                                vec2 _4078 = clamp(_4761 + vec2(_3915), _4901.xy, _4901.zw);
                                                if (_4902 < 0.0)
                                                {
                                                    _4071 = texture(tex8, vec3(_4078, _4903));
                                                    break;
                                                }
                                                _4071 = texture(tex9, vec4(vec3(_4078, _4902), _4903));
                                                break;
                                            } while(false);
                                            _3904 = (((_4005 + _4027) + _4049) + _4071) * 0.25;
                                            break;
                                        }
                                        if (_4763 == 2)
                                        {
                                            int _3906 = -1;
                                            float _3907 = 0.0;
                                            for (;;)
                                            {
                                                if (!(_3906 <= 1))
                                                {
                                                    break;
                                                }
                                                int _3908 = -1;
                                                for (;;)
                                                {
                                                    if (!(_3908 <= 1))
                                                    {
                                                        break;
                                                    }
                                                    do
                                                    {
                                                        vec2 _4100 = clamp(_4761 + (vec2(float(_3908), float(_3906)) * (_4764 * _4762)), _4901.xy, _4901.zw);
                                                        if (_4902 < 0.0)
                                                        {
                                                            _4093 = texture(tex8, vec3(_4100, _4903));
                                                            break;
                                                        }
                                                        _4093 = texture(tex9, vec4(vec3(_4100, _4902), _4903));
                                                        break;
                                                    } while(false);
                                                    _3908++;
                                                    _3907 += _4093;
                                                    continue;
                                                }
                                                _3906++;
                                                continue;
                                            }
                                            _3904 = _3907 * 0.111111111938953399658203125;
                                            break;
                                        }
                                        if (_4763 >= 3)
                                        {
                                            _3905 = _4763 <= 5;
                                        }
                                        else
                                        {
                                            _3905 = false;
                                        }
                                        if (_3905)
                                        {
                                            int _3987 = 3 + (2 * (_4763 - 3));
                                            vec2 _4126 = (_4761 / vec2(_4762)) + vec2(0.5);
                                            vec2 _4127 = floor(_4126);
                                            vec2 _4128 = _4126 - _4127;
                                            vec2 _4131 = (_4127 - vec2(0.5)) * _4762;
                                            float _4132 = _4128.x;
                                            if (_3987 == 3)
                                            {
                                                float _4247 = 2.0 * _4132;
                                                float _4248 = 3.0 - _4247;
                                                float _4249 = 1.0 + _4247;
                                                _4114 = vec4(_4248, _4249, 0.0, 0.0);
                                                _4115 = vec4(((2.0 - _4132) / _4248) - 1.0, (_4132 / _4249) + 1.0, 0.0, 0.0);
                                            }
                                            else
                                            {
                                                if (_3987 == 5)
                                                {
                                                    float _4232 = 3.0 * _4132;
                                                    float _4233 = 4.0 - _4232;
                                                    float _4234 = 1.0 + _4232;
                                                    _4114 = vec4(_4233, 7.0, _4234, 0.0);
                                                    _4115 = vec4(((3.0 - (2.0 * _4132)) / _4233) - 2.0, (3.0 + _4132) * 0.14285714924335479736328125, (_4132 / _4234) + 2.0, 0.0);
                                                }
                                                else
                                                {
                                                    float _4206 = 5.0 * _4132;
                                                    float _4207 = _4206 - 6.0;
                                                    float _4208 = 11.0 * _4132;
                                                    float _4209 = _4208 - 28.0;
                                                    float _4211 = (-17.0) - _4208;
                                                    float _4213 = (-1.0) - _4206;
                                                    _4114 = vec4(_4207, _4209, _4211, _4213);
                                                    float _4215 = 4.0 * _4132;
                                                    _4115 = vec4(((_4215 - 5.0) / _4207) - 3.0, ((_4215 - 16.0) / _4209) - 1.0, (((-5.0) - (7.0 * _4132)) / _4211) + 1.0, ((-_4132) / _4213) + 3.0);
                                                }
                                            }
                                            float _4134 = _4128.y;
                                            if (_3987 == 3)
                                            {
                                                float _4304 = 2.0 * _4134;
                                                float _4305 = 3.0 - _4304;
                                                float _4306 = 1.0 + _4304;
                                                _4116 = vec4(_4305, _4306, 0.0, 0.0);
                                                _4117 = vec4(((2.0 - _4134) / _4305) - 1.0, (_4134 / _4306) + 1.0, 0.0, 0.0);
                                            }
                                            else
                                            {
                                                if (_3987 == 5)
                                                {
                                                    float _4289 = 3.0 * _4134;
                                                    float _4290 = 4.0 - _4289;
                                                    float _4291 = 1.0 + _4289;
                                                    _4116 = vec4(_4290, 7.0, _4291, 0.0);
                                                    _4117 = vec4(((3.0 - (2.0 * _4134)) / _4290) - 2.0, (3.0 + _4134) * 0.14285714924335479736328125, (_4134 / _4291) + 2.0, 0.0);
                                                }
                                                else
                                                {
                                                    float _4263 = 5.0 * _4134;
                                                    float _4264 = _4263 - 6.0;
                                                    float _4265 = 11.0 * _4134;
                                                    float _4266 = _4265 - 28.0;
                                                    float _4268 = (-17.0) - _4265;
                                                    float _4270 = (-1.0) - _4263;
                                                    _4116 = vec4(_4264, _4266, _4268, _4270);
                                                    float _4272 = 4.0 * _4134;
                                                    _4117 = vec4(((_4272 - 5.0) / _4264) - 3.0, ((_4272 - 16.0) / _4266) - 1.0, (((-5.0) - (7.0 * _4134)) / _4268) + 1.0, ((-_4134) / _4270) + 3.0);
                                                }
                                            }
                                            int _4137 = (_3987 / 2) + 1;
                                            int _4118 = 0;
                                            float _4119 = 0.0;
                                            for (;;)
                                            {
                                                if (!(_4118 < 4))
                                                {
                                                    break;
                                                }
                                                if (_4118 >= _4137)
                                                {
                                                    break;
                                                }
                                                int _4120 = 0;
                                                for (;;)
                                                {
                                                    if (!(_4120 < 4))
                                                    {
                                                        break;
                                                    }
                                                    if (_4120 >= _4137)
                                                    {
                                                        break;
                                                    }
                                                    int _4162 = _4120;
                                                    do
                                                    {
                                                        vec2 _4323 = clamp(_4131 + (vec2(_4115[_4162], _4117[_4118]) * _4762), _4901.xy, _4901.zw);
                                                        if (_4902 < 0.0)
                                                        {
                                                            _4316 = texture(tex8, vec3(_4323, _4903));
                                                            break;
                                                        }
                                                        _4316 = texture(tex9, vec4(vec3(_4323, _4902), _4903));
                                                        break;
                                                    } while(false);
                                                    _4120++;
                                                    _4119 += ((_4114[_4162] * _4116[_4118]) * _4316);
                                                    continue;
                                                }
                                                _4118++;
                                                continue;
                                            }
                                            _3904 = _4119 / (dot(_4114, vec4(1.0)) * dot(_4116, vec4(1.0)));
                                            break;
                                        }
                                        if (_4763 == 6)
                                        {
                                            int _3997 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                            float _3998 = _4764 * _4762;
                                            float _4342 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                            int _4337 = 0;
                                            float _4338 = 0.0;
                                            float _4343 = float(_3997);
                                            for (;;)
                                            {
                                                if (!(_4337 < 32))
                                                {
                                                    break;
                                                }
                                                if (_4337 >= _3997)
                                                {
                                                    break;
                                                }
                                                float _4364 = (float(_4337) * 2.3999631404876708984375) + _4342;
                                                do
                                                {
                                                    vec2 _4397 = clamp(_4761 + (vec2(cos(_4364), sin(_4364)) * (sqrt((float(_4337) + 0.5) / _4343) * _3998)), _4901.xy, _4901.zw);
                                                    if (_4902 < 0.0)
                                                    {
                                                        _4390 = texture(tex8, vec3(_4397, _4903));
                                                        break;
                                                    }
                                                    _4390 = texture(tex9, vec4(vec3(_4397, _4902), _4903));
                                                    break;
                                                } while(false);
                                                _4337++;
                                                _4338 += _4390;
                                                continue;
                                            }
                                            _3904 = _4338 / _4343;
                                            break;
                                        }
                                        do
                                        {
                                            vec2 _4419 = clamp(_4761, _4901.xy, _4901.zw);
                                            if (_4902 < 0.0)
                                            {
                                                _4412 = texture(tex8, vec3(_4419, _4903));
                                                break;
                                            }
                                            _4412 = texture(tex9, vec4(vec3(_4419, _4902), _4903));
                                            break;
                                        } while(false);
                                        _3904 = _4412;
                                        break;
                                    } while(false);
                                    _3887 = _3904;
                                    break;
                                } while(false);
                                _2626 = mix(_3340, _3887, _2624);
                            }
                            else
                            {
                                _2626 = _3340;
                            }
                            _2621 = mix(1.0, _2626, _4840.y);
                            break;
                        } while(false);
                        if (n < _459)
                        {
                            _4433 = false;
                            do
                            {
                                if (DeferredShadows_1.gCascadePcf.z < 0.5)
                                {
                                    _4435 = true;
                                }
                                else
                                {
                                    _4435 = (int(_4840.x + 0.5) - 1) != 16;
                                }
                                if (_4435)
                                {
                                    _4433 = true;
                                    _4434 = vec3(1.0);
                                    break;
                                }
                                int _4461 = int(DeferredShadows_1.gCascadeParams.x + 0.5);
                                int _4436 = 0;
                                for (;;)
                                {
                                    if (!(_4436 < 4))
                                    {
                                        break;
                                    }
                                    if (_4436 >= _4461)
                                    {
                                        break;
                                    }
                                    if (DeferredShadows_1.gCascadeParams.w > 0.5)
                                    {
                                        _4496 = length(_2525 - DeferredShadows_1.gCascadeCenter.data[_4436].xyz);
                                    }
                                    else
                                    {
                                        _4496 = _2525.z;
                                    }
                                    if (_4496 <= DeferredShadows_1.gCascadeSplit[_4436])
                                    {
                                        _4433 = true;
                                        _4434 = _2028[_4436];
                                        break;
                                    }
                                    _4436++;
                                    continue;
                                }
                                if (_4433)
                                {
                                    break;
                                }
                                _4433 = true;
                                _4434 = vec3(1.0);
                                break;
                            } while(false);
                            vec3 _2044 = _4833.xyz * _4434;
                            vec4 _4943 = _4833;
                            _4943.x = _2044.x;
                            _4943.y = _2044.y;
                            _4943.z = _2044.z;
                            _4833 = _4943;
                        }
                        visibility = _2621;
                    }
                    else
                    {
                        visibility = 1.0;
                    }
                    do
                    {
                        int _4523 = int(_4833.w);
                        if (_4523 == 3)
                        {
                            _4518 = -_4834.xyz;
                            _4516 = _10;
                            _4517 = 1.0;
                        }
                        else
                        {
                            vec3 _4528 = _4832.xyz - _2525;
                            float _4530 = max(length(_4528), 9.9999999747524270787835121154785e-07);
                            if (_4530 >= _4832.w)
                            {
                                break;
                            }
                            vec3 _4536 = _4528 / vec3(_4530);
                            float _4537 = _4530 / _4832.w;
                            float _4542 = clamp(1.0 - (((_4537 * _4537) * _4537) * _4537), 0.0, 1.0);
                            float _4554 = (_4542 * _4542) / max((_4835.x + (_4835.y * _4530)) + ((_4835.z * _4530) * _4530), 9.9999999747524270787835121154785e-07);
                            if (_4523 == 2)
                            {
                                float _4596 = dot(-_4536, _4834.xyz);
                                if (_4596 <= _4836.y)
                                {
                                    break;
                                }
                                if (_4596 < _4836.x)
                                {
                                    _4517 = _4554 * pow(max((_4596 - _4836.y) / max(_4836.x - _4836.y, 9.9999999747524270787835121154785e-07), 0.0), _4834.w);
                                }
                                else
                                {
                                    _4517 = _4554;
                                }
                                _4516 = _10;
                            }
                            else
                            {
                                if (_4523 == 4)
                                {
                                    vec3 _4561 = -_4528;
                                    float _4564 = dot(_4561, _4834.xyz);
                                    if (_4564 <= _4835.w)
                                    {
                                        break;
                                    }
                                    float _4576 = sqrt(_4835.w * 0.5);
                                    if (_4576 > 0.0)
                                    {
                                        _4516 = smoothstep(_4835.w, _4835.w + _4576, _4564);
                                    }
                                    else
                                    {
                                        _4516 = 1.0;
                                    }
                                    float _4584 = dot(_4561, cross(_4834.xyz, _4837.xyz) * _4837.w) / _4564;
                                    float _4586 = dot(_4561, _4837.xyz) / _4564;
                                    float _4667 = _4838.y + (_4838.w * clamp(_4584 / _4839.z, 0.0, 1.0));
                                    float _4684 = _4836.y / max(abs(_4586 - _4836.x), _4836.y);
                                    float _4588 = _4516;
                                    _4516 = max(_10, _4834.w);
                                    _4517 = _4554 * (((((1.0 - smoothstep(_4839.x, _4838.x, abs(_4584))) * (1.0 - smoothstep(_4667 - _4836.w, _4667 + _4836.w, _4586))) * (1.0 - smoothstep(_4839.y, _4838.z, -_4586))) * mix(_4839.w, 1.0, _4684 * _4684)) * _4588);
                                }
                                else
                                {
                                    _4516 = _10;
                                    _4517 = _4554;
                                }
                            }
                            _4518 = _4536;
                        }
                        float _4622 = _4517 * visibility;
                        float _4624 = dot(_2360, _4518);
                        float _4629 = (_4624 + _4516) / (1.0 + _4516);
                        if (_4629 <= 0.0)
                        {
                            break;
                        }
                        diffuse += ((_4833.xyz * _4629) * _4622);
                        if (_4624 <= 0.0)
                        {
                            break;
                        }
                        specular += ((_4833.xyz * pow(max(dot(_2360, normalize(_4518 + _384)), 0.0), power)) * _4622);
                        break;
                    } while(false);
                    break;
                } while(false);
                if (_39_ladder_break)
                {
                    break;
                }
                n++;
                continue;
            }
            lit = (g0.xyz * min(diffuse, vec3(1.0))) + min(specular * g0.w, vec3(1.0));
        }
        else
        {
            lit = vec3(0.0);
        }
        vec3 _490 = sampled_1.xyz;
        vec3 _4696 = abs(_490);
        vec3 _4698 = _4696 * vec3(0.077399380505084991455078125);
        vec3 _4703 = pow((_4696 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _4691;
        if (_4696.x <= 0.040449999272823333740234375)
        {
            _4691 = _4698.x;
        }
        else
        {
            _4691 = _4703.x;
        }
        float _4692;
        if (_4696.y <= 0.040449999272823333740234375)
        {
            _4692 = _4698.y;
        }
        else
        {
            _4692 = _4703.y;
        }
        float _4693;
        if (_4696.z <= 0.040449999272823333740234375)
        {
            _4693 = _4698.z;
        }
        else
        {
            _4693 = _4703.z;
        }
        rhi_FragColor = vec4((lit * fog) + ((vec3(ivec3(sign(_490))) * vec3(_4691, _4692, _4693)) * (1.0 - fog)), fog);
        break;
    } while(false);
}

