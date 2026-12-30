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

const vec3 _2025[4] = vec3[](vec3(1.0, 0.3499999940395355224609375, 0.3499999940395355224609375), vec3(0.3499999940395355224609375, 1.0, 0.3499999940395355224609375), vec3(0.3499999940395355224609375, 0.5, 1.0), vec3(1.0, 1.0, 0.300000011920928955078125));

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
    bool _4430 = false;
    bool _2815 = false;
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
            vec3 _2357;
            if (sampled.z >= 1.5)
            {
                float _2420 = sampled.x;
                float _2425 = (1.0 - abs(_2420)) - abs(sampled.y);
                vec3 _2415 = vec3(_2420, sampled.y, _2425);
                if (_2425 < 0.0)
                {
                    float _2416;
                    if (_2415.x >= 0.0)
                    {
                        _2416 = 1.0;
                    }
                    else
                    {
                        _2416 = -1.0;
                    }
                    float _2417;
                    if (_2415.y >= 0.0)
                    {
                        _2417 = 1.0;
                    }
                    else
                    {
                        _2417 = -1.0;
                    }
                    vec2 _2449 = (vec2(1.0) - abs(_2415.yx)) * vec2(_2416, _2417);
                    vec3 _4932 = _2415;
                    _4932.x = _2449.x;
                    _4932.y = _2449.y;
                    _2415 = _4932;
                }
                _2357 = normalize(_2415.xzy);
            }
            else
            {
                vec2 _2377 = (sampled.xy * 2.0) - vec2(1.0);
                float _2378 = _2377.x;
                float _2383 = (1.0 - abs(_2378)) - abs(_2377.y);
                vec3 _2370 = vec3(_2378, _2377.y, _2383);
                if (_2383 < 0.0)
                {
                    float _2371;
                    if (_2370.x >= 0.0)
                    {
                        _2371 = 1.0;
                    }
                    else
                    {
                        _2371 = -1.0;
                    }
                    float _2372;
                    if (_2370.y >= 0.0)
                    {
                        _2372 = 1.0;
                    }
                    else
                    {
                        _2372 = -1.0;
                    }
                    vec2 _2407 = (vec2(1.0) - abs(_2370.yx)) * vec2(_2371, _2372);
                    vec3 _4928 = _2370;
                    _4928.x = _2407.x;
                    _4928.y = _2407.y;
                    _2370 = _4928;
                }
                _2357 = normalize(_2370);
            }
            float _260 = sampled.z;
            float _2459;
            do
            {
                if (_260 >= 1.5)
                {
                    _2459 = _260 - 2.0;
                    break;
                }
                float _2460;
                if (_260 < 0.0)
                {
                    _2460 = (-1.0) - _260;
                }
                else
                {
                    _2460 = _260;
                }
                _2459 = _2460;
                break;
            } while(false);
            float power;
            if ((encoded & 1024) != 0)
            {
                vec4 _295 = g0;
                _295.w = (_295.w * DeferredLighting_1.gWet.x) * mix(1.0, DeferredLighting_1.gWet.w, clamp(_2459, 0.0, 1.0) * DeferredLighting_1.gWet.z);
                g0 = _295;
                power = DeferredLighting_1.gWet.y;
            }
            else
            {
                power = exp2(_2459 * 8.0);
            }
            vec4 sampled_2 = texture(tex3, vUv);
            float _2485 = DeferredLighting_1.gDepthParams.y / (sampled_2.x - DeferredLighting_1.gDepthParams.x);
            vec2 _2499 = ((((vUv * DeferredLighting_1.gTargetSize.xy) - DeferredLighting_1.gViewport.xy) * DeferredLighting_1.gViewport.zw) * 2.0) - vec2(1.0);
            _2499.y = -_2499.y;
            vec3 _2522 = vec3(((_2499.x - DeferredLighting_1.gProjection.z) * _2485) / DeferredLighting_1.gProjection.x, ((_2499.y - DeferredLighting_1.gProjection.w) * _2485) / DeferredLighting_1.gProjection.y, _2485);
            vec3 _384 = normalize(-_2522);
            vec3 diffuse = vec3(0.0);
            vec3 specular = vec3(0.0);
            vec2 _398 = ((vUv * DeferredLighting_1.gTargetSize.xy) - DeferredLighting_1.gViewport.xy) * DeferredLighting_1.gViewport.zw;
            uvec4 sampled_3 = texelFetch(tex5, ivec2((clamp(int(_398.y * 9.0), 0, 8) * 16) + clamp(int(_398.x * 16.0), 0, 15), clamp(int(floor(log(max(_2522.z, 9.9999999747524270787835121154785e-07) / DeferredLighting_1.gClusters.y) * DeferredLighting_1.gClusters.x)), 0, 23)), 0);
            uint _450 = sampled_3.x;
            int _453 = int(_450 >> 12u);
            int _459 = min(DeferredLighting_1.gLightCount.x, 8);
            int _463 = _459 + int(_450 & 4095u);
            int n = 0;
            int k;
            bool _26;
            float visibility;
            float _2618;
            bool _2622;
            float _2623;
            float _2773;
            bool _2774;
            float _2803;
            bool _2816;
            bool _2818;
            float _2819;
            float _2911;
            bool _2930;
            int _2931;
            float _2932;
            float _3017;
            bool _3018;
            float _3062;
            bool _3063;
            float _3092;
            bool _3133;
            int _3134;
            float _3135;
            float _3220;
            bool _3221;
            float _3265;
            bool _3266;
            float _3295;
            float _3337;
            float _3354;
            bool _3355;
            float _3455;
            float _3477;
            float _3499;
            float _3521;
            float _3543;
            vec4 _3564;
            vec4 _3565;
            vec4 _3566;
            vec4 _3567;
            float _3766;
            float _3840;
            float _3862;
            float _3884;
            float _3901;
            bool _3902;
            float _4002;
            float _4024;
            float _4046;
            float _4068;
            float _4090;
            vec4 _4111;
            vec4 _4112;
            vec4 _4113;
            vec4 _4114;
            float _4313;
            float _4387;
            float _4409;
            vec3 _4431;
            bool _4432;
            float _4493;
            float _4513;
            float _4514;
            vec3 _4515;
            vec2 _4731;
            float _4732;
            int _4733;
            float _4734;
            float _4735;
            vec2 _4758;
            float _4759;
            int _4760;
            float _4761;
            float _4762;
            vec4 _4877;
            float _4878;
            float _4879;
            vec4 _4898;
            float _4899;
            float _4900;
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
                    vec4 _2577 = texelFetch(tex4, ivec2(4, k), 0);
                    vec4 _4829 = texelFetch(tex4, ivec2(0, k), 0);
                    vec4 _4830 = texelFetch(tex4, ivec2(1, k), 0);
                    vec4 _4831 = texelFetch(tex4, ivec2(2, k), 0);
                    vec4 _4832 = texelFetch(tex4, ivec2(3, k), 0);
                    vec4 _4833 = _2577;
                    vec4 _4834 = texelFetch(tex4, ivec2(5, k), 0);
                    vec4 _4835 = texelFetch(tex4, ivec2(6, k), 0);
                    vec4 _4836 = texelFetch(tex4, ivec2(7, k), 0);
                    vec4 _4837 = texelFetch(tex4, ivec2(8, k), 0);
                    if (_2577.z != 0.0)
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
                    if (_4837.x > 0.5)
                    {
                        do
                        {
                            int _2631 = int(_4837.x + 0.5) - 1;
                            if (_4837.y <= 0.0)
                            {
                                _2618 = 1.0;
                                break;
                            }
                            float _2621 = 0.0;
                            if (_2631 == 16)
                            {
                                _2815 = false;
                                do
                                {
                                    int _2827 = int(DeferredShadows_1.gCascadeParams.x + 0.5);
                                    _2621 = 0.0;
                                    int _2817 = 0;
                                    for (;;)
                                    {
                                        bool _2835_ladder_break = false;
                                        do
                                        {
                                            if (!(_2817 < 4))
                                            {
                                                _2835_ladder_break = true;
                                                break;
                                            }
                                            if (_2817 >= _2827)
                                            {
                                                _2835_ladder_break = true;
                                                break;
                                            }
                                            if (DeferredShadows_1.gCascadeParams.w > 0.5)
                                            {
                                                _2911 = length(_2522 - DeferredShadows_1.gCascadeCenter.data[_2817].xyz);
                                            }
                                            else
                                            {
                                                _2911 = _2522.z;
                                            }
                                            if (_2911 > DeferredShadows_1.gCascadeSplit[_2817])
                                            {
                                                _2818 = true;
                                            }
                                            else
                                            {
                                                int _2939 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                                do
                                                {
                                                    if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                    {
                                                        _3018 = true;
                                                    }
                                                    else
                                                    {
                                                        _3018 = DeferredShadows_1.gCascadeTexel[_2817] <= 0.0;
                                                    }
                                                    if (_3018)
                                                    {
                                                        _3017 = 1.0;
                                                        break;
                                                    }
                                                    _3017 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_2817]);
                                                    break;
                                                } while(false);
                                                if (_2939 >= 3)
                                                {
                                                    _2930 = _2939 <= 5;
                                                }
                                                else
                                                {
                                                    _2930 = false;
                                                }
                                                if (_2930)
                                                {
                                                    _2931 = clamp(int(floor((((float(3 + (2 * (_2939 - 3))) * _3017) - 1.0) * 0.5) + 0.5)), 1, _2939 + (-2)) + 2;
                                                    _2932 = 1.0;
                                                }
                                                else
                                                {
                                                    _2931 = _2939;
                                                    _2932 = _3017;
                                                }
                                                do
                                                {
                                                    if (_2931 == 1)
                                                    {
                                                        _3062 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                        break;
                                                    }
                                                    if (_2931 == 2)
                                                    {
                                                        _3063 = true;
                                                    }
                                                    else
                                                    {
                                                        _3063 = _2931 == 6;
                                                    }
                                                    if (_3063)
                                                    {
                                                        _3062 = DeferredShadows_1.gCascadePcf.y;
                                                        break;
                                                    }
                                                    if (_2931 >= 3)
                                                    {
                                                        _3063 = _2931 <= 5;
                                                    }
                                                    else
                                                    {
                                                        _3063 = false;
                                                    }
                                                    if (_3063)
                                                    {
                                                        _3062 = float(_2931 - 3) + 1.5;
                                                        break;
                                                    }
                                                    _3062 = 0.0;
                                                    break;
                                                } while(false);
                                                float _2955 = _2932;
                                                float _2956 = _3062 * _2955;
                                                if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                                {
                                                    _3092 = max(1.0, _2956);
                                                }
                                                else
                                                {
                                                    _3092 = 1.0;
                                                }
                                                vec3 _2964 = _2522 + (_2357 * ((_4837.z * _3092) * DeferredShadows_1.gCascadeTexel[_2817]));
                                                int _3106 = _2817 * 4;
                                                vec3 _3132 = (((DeferredShadows_1.gCascadeMatrix.data[_3106].xyz * _2964.x) + (DeferredShadows_1.gCascadeMatrix.data[_3106 + 1].xyz * _2964.y)) + (DeferredShadows_1.gCascadeMatrix.data[_3106 + 2].xyz * _2964.z)) + DeferredShadows_1.gCascadeMatrix.data[_3106 + 3].xyz;
                                                float _2970 = (_2956 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                                float _2971 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                                float _2973 = 1.0 - _2971;
                                                _4877 = vec4(_2971, _2971, _2973, _2973);
                                                _4878 = float(_2817);
                                                _4879 = _3132.z;
                                                _4731 = _3132.xy;
                                                _4732 = DeferredShadows_1.gCascadeParams.z * _2932;
                                                _4733 = _2931;
                                                _4734 = DeferredShadows_1.gCascadePcf.y;
                                                if (_3132.z >= 1.0)
                                                {
                                                    _2932 = 1.0;
                                                }
                                                else
                                                {
                                                    _2932 = -1.0;
                                                }
                                                _4735 = _2932;
                                                if (_3132.x < _2970)
                                                {
                                                    _2930 = true;
                                                }
                                                else
                                                {
                                                    _2930 = _3132.y < _2970;
                                                }
                                                if (_2930)
                                                {
                                                    _2930 = true;
                                                }
                                                else
                                                {
                                                    _2930 = _3132.x > (1.0 - _2970);
                                                }
                                                if (_2930)
                                                {
                                                    _2930 = true;
                                                }
                                                else
                                                {
                                                    _2930 = _3132.y > (1.0 - _2970);
                                                }
                                                _2818 = !(!_2930);
                                            }
                                            if (_2818)
                                            {
                                                break;
                                            }
                                            _4898 = _4877;
                                            _4899 = _4878;
                                            _4900 = _4879;
                                            _4758 = _4731;
                                            _4759 = _4732;
                                            _4760 = _4733;
                                            _4761 = _4734;
                                            _4762 = _4735;
                                            if (_2817 > 0)
                                            {
                                                _2819 = DeferredShadows_1.gCascadeSplit[_2817 - 1];
                                            }
                                            else
                                            {
                                                _2819 = DeferredShadows_1.gCascadePcf.w;
                                            }
                                            float _2876 = (DeferredShadows_1.gCascadeSplit[_2817] - _2819) * DeferredShadows_1.gCascadeParams.y;
                                            if (_2876 > 0.0)
                                            {
                                                _2819 = clamp((_2911 - (DeferredShadows_1.gCascadeSplit[_2817] - _2876)) / _2876, 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _2819 = 0.0;
                                            }
                                            _2621 = _2819;
                                            if (_2819 > 0.0)
                                            {
                                                if ((_2817 + 1) >= _2827)
                                                {
                                                    _4762 = 1.0;
                                                }
                                                else
                                                {
                                                    int _2893 = _2817 + 1;
                                                    int _3142 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                                    do
                                                    {
                                                        if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                        {
                                                            _3221 = true;
                                                        }
                                                        else
                                                        {
                                                            _3221 = DeferredShadows_1.gCascadeTexel[_2893] <= 0.0;
                                                        }
                                                        if (_3221)
                                                        {
                                                            _3220 = 1.0;
                                                            break;
                                                        }
                                                        _3220 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_2893]);
                                                        break;
                                                    } while(false);
                                                    if (_3142 >= 3)
                                                    {
                                                        _3133 = _3142 <= 5;
                                                    }
                                                    else
                                                    {
                                                        _3133 = false;
                                                    }
                                                    if (_3133)
                                                    {
                                                        _3134 = clamp(int(floor((((float(3 + (2 * (_3142 - 3))) * _3220) - 1.0) * 0.5) + 0.5)), 1, _3142 + (-2)) + 2;
                                                        _3135 = 1.0;
                                                    }
                                                    else
                                                    {
                                                        _3134 = _3142;
                                                        _3135 = _3220;
                                                    }
                                                    do
                                                    {
                                                        if (_3134 == 1)
                                                        {
                                                            _3265 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                            break;
                                                        }
                                                        if (_3134 == 2)
                                                        {
                                                            _3266 = true;
                                                        }
                                                        else
                                                        {
                                                            _3266 = _3134 == 6;
                                                        }
                                                        if (_3266)
                                                        {
                                                            _3265 = DeferredShadows_1.gCascadePcf.y;
                                                            break;
                                                        }
                                                        if (_3134 >= 3)
                                                        {
                                                            _3266 = _3134 <= 5;
                                                        }
                                                        else
                                                        {
                                                            _3266 = false;
                                                        }
                                                        if (_3266)
                                                        {
                                                            _3265 = float(_3134 - 3) + 1.5;
                                                            break;
                                                        }
                                                        _3265 = 0.0;
                                                        break;
                                                    } while(false);
                                                    float _3158 = _3135;
                                                    float _3159 = _3265 * _3158;
                                                    if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                                    {
                                                        _3295 = max(1.0, _3159);
                                                    }
                                                    else
                                                    {
                                                        _3295 = 1.0;
                                                    }
                                                    vec3 _3167 = _2522 + (_2357 * ((_4837.z * _3295) * DeferredShadows_1.gCascadeTexel[_2893]));
                                                    int _3309 = _2893 * 4;
                                                    vec3 _3335 = (((DeferredShadows_1.gCascadeMatrix.data[_3309].xyz * _3167.x) + (DeferredShadows_1.gCascadeMatrix.data[_3309 + 1].xyz * _3167.y)) + (DeferredShadows_1.gCascadeMatrix.data[_3309 + 2].xyz * _3167.z)) + DeferredShadows_1.gCascadeMatrix.data[_3309 + 3].xyz;
                                                    float _3173 = (_3159 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                                    float _3174 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                                    float _3176 = 1.0 - _3174;
                                                    _4898 = vec4(_3174, _3174, _3176, _3176);
                                                    _4899 = float(_2893);
                                                    _4900 = _3335.z;
                                                    _4758 = _3335.xy;
                                                    _4759 = DeferredShadows_1.gCascadeParams.z * _3135;
                                                    _4760 = _3134;
                                                    _4761 = DeferredShadows_1.gCascadePcf.y;
                                                    if (_3335.z >= 1.0)
                                                    {
                                                        _3135 = 1.0;
                                                    }
                                                    else
                                                    {
                                                        _3135 = -1.0;
                                                    }
                                                    _4762 = _3135;
                                                    if (_3335.x < _3173)
                                                    {
                                                        _3133 = true;
                                                    }
                                                    else
                                                    {
                                                        _3133 = _3335.y < _3173;
                                                    }
                                                    if (_3133)
                                                    {
                                                        _3133 = true;
                                                    }
                                                    else
                                                    {
                                                        _3133 = _3335.x > (1.0 - _3173);
                                                    }
                                                    if (_3133)
                                                    {
                                                        _3133 = true;
                                                    }
                                                    else
                                                    {
                                                        _3133 = _3335.y > (1.0 - _3173);
                                                    }
                                                    if (!(!_3133))
                                                    {
                                                        _2621 = 0.0;
                                                    }
                                                }
                                            }
                                            _2815 = true;
                                            _2816 = true;
                                            _2835_ladder_break = true;
                                            break;
                                        } while(false);
                                        if (_2835_ladder_break)
                                        {
                                            break;
                                        }
                                        _2817++;
                                        continue;
                                    }
                                    if (_2815)
                                    {
                                        break;
                                    }
                                    _2815 = true;
                                    _2816 = false;
                                    break;
                                } while(false);
                                if (!_2816)
                                {
                                    _2618 = 1.0;
                                    break;
                                }
                            }
                            else
                            {
                                if (_2631 < 0)
                                {
                                    _2622 = true;
                                }
                                else
                                {
                                    _2622 = _2631 >= 16;
                                }
                                if (_2622)
                                {
                                    _2618 = 1.0;
                                    break;
                                }
                                int _2650 = int(DeferredShadows_1.gShadowParams.y + 0.5);
                                do
                                {
                                    if (_2650 == 1)
                                    {
                                        _2773 = DeferredShadows_1.gShadowParams.z * 0.5;
                                        break;
                                    }
                                    if (_2650 == 2)
                                    {
                                        _2774 = true;
                                    }
                                    else
                                    {
                                        _2774 = _2650 == 6;
                                    }
                                    if (_2774)
                                    {
                                        _2773 = DeferredShadows_1.gShadowParams.z;
                                        break;
                                    }
                                    if (_2650 >= 3)
                                    {
                                        _2774 = _2650 <= 5;
                                    }
                                    else
                                    {
                                        _2774 = false;
                                    }
                                    if (_2774)
                                    {
                                        _2773 = float(_2650 - 3) + 1.5;
                                        break;
                                    }
                                    _2773 = 0.0;
                                    break;
                                } while(false);
                                if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                {
                                    _2803 = max(1.0, _2773);
                                }
                                else
                                {
                                    _2803 = 1.0;
                                }
                                vec3 _2663 = _2522 + (_2357 * ((_4837.z * _2803) * length(_4829.xyz - _2522)));
                                int _2664 = _2631 * 4;
                                vec4 _2686 = (((DeferredShadows_1.gShadowMatrix.data[_2664] * _2663.x) + (DeferredShadows_1.gShadowMatrix.data[_2664 + 1] * _2663.y)) + (DeferredShadows_1.gShadowMatrix.data[_2664 + 2] * _2663.z)) + DeferredShadows_1.gShadowMatrix.data[_2664 + 3];
                                if (_2686.w <= 0.0)
                                {
                                    _2618 = 1.0;
                                    break;
                                }
                                vec3 _2693 = _2686.xyz / vec3(_2686.w);
                                float _2698 = _2693.z;
                                if (_2698 >= 1.0)
                                {
                                    _2622 = true;
                                }
                                else
                                {
                                    _2622 = _2693.x < DeferredShadows_1.gShadowRect.data[_2631].x;
                                }
                                if (_2622)
                                {
                                    _2622 = true;
                                }
                                else
                                {
                                    _2622 = _2693.y < DeferredShadows_1.gShadowRect.data[_2631].y;
                                }
                                if (_2622)
                                {
                                    _2622 = true;
                                }
                                else
                                {
                                    _2622 = _2693.x > DeferredShadows_1.gShadowRect.data[_2631].z;
                                }
                                if (_2622)
                                {
                                    _2622 = true;
                                }
                                else
                                {
                                    _2622 = _2693.y > DeferredShadows_1.gShadowRect.data[_2631].w;
                                }
                                if (_2622)
                                {
                                    _2618 = 1.0;
                                    break;
                                }
                                float _2732 = DeferredShadows_1.gShadowParams.x * 0.5;
                                vec4 _2740 = vec4(DeferredShadows_1.gShadowRect.data[_2631].xy + vec2(_2732), DeferredShadows_1.gShadowRect.data[_2631].zw - vec2(_2732));
                                _4877 = _2740;
                                _4878 = -1.0;
                                _4879 = _2698;
                                vec2 _2743 = _2693.xy;
                                _4731 = _2743;
                                _4732 = DeferredShadows_1.gShadowParams.x;
                                _4733 = _2650;
                                _4734 = DeferredShadows_1.gShadowParams.z;
                                _4735 = -1.0;
                                _4898 = _2740;
                                _4899 = -1.0;
                                _4900 = _2698;
                                _4758 = _2743;
                                _4759 = DeferredShadows_1.gShadowParams.x;
                                _4760 = _2650;
                                _4761 = DeferredShadows_1.gShadowParams.z;
                                _4762 = -1.0;
                            }
                            do
                            {
                                if (_4735 >= 0.0)
                                {
                                    _3337 = _4735;
                                    break;
                                }
                                do
                                {
                                    if (_4733 == 1)
                                    {
                                        float _3364 = _4734 * _4732;
                                        float _3365 = _3364 * 0.5;
                                        float _3366 = _3364 * (-0.5);
                                        do
                                        {
                                            vec2 _3462 = clamp(_4731 + vec2(_3366), _4877.xy, _4877.zw);
                                            if (_4878 < 0.0)
                                            {
                                                _3455 = texture(tex8, vec3(_3462, _4879));
                                                break;
                                            }
                                            _3455 = texture(tex9, vec4(vec3(_3462, _4878), _4879));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _3484 = clamp(_4731 + vec2(_3365, _3366), _4877.xy, _4877.zw);
                                            if (_4878 < 0.0)
                                            {
                                                _3477 = texture(tex8, vec3(_3484, _4879));
                                                break;
                                            }
                                            _3477 = texture(tex9, vec4(vec3(_3484, _4878), _4879));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _3506 = clamp(_4731 + vec2(_3366, _3365), _4877.xy, _4877.zw);
                                            if (_4878 < 0.0)
                                            {
                                                _3499 = texture(tex8, vec3(_3506, _4879));
                                                break;
                                            }
                                            _3499 = texture(tex9, vec4(vec3(_3506, _4878), _4879));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _3528 = clamp(_4731 + vec2(_3365), _4877.xy, _4877.zw);
                                            if (_4878 < 0.0)
                                            {
                                                _3521 = texture(tex8, vec3(_3528, _4879));
                                                break;
                                            }
                                            _3521 = texture(tex9, vec4(vec3(_3528, _4878), _4879));
                                            break;
                                        } while(false);
                                        _3354 = (((_3455 + _3477) + _3499) + _3521) * 0.25;
                                        break;
                                    }
                                    if (_4733 == 2)
                                    {
                                        int _3356 = -1;
                                        float _3357 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_3356 <= 1))
                                            {
                                                break;
                                            }
                                            int _3358 = -1;
                                            for (;;)
                                            {
                                                if (!(_3358 <= 1))
                                                {
                                                    break;
                                                }
                                                do
                                                {
                                                    vec2 _3550 = clamp(_4731 + (vec2(float(_3358), float(_3356)) * (_4734 * _4732)), _4877.xy, _4877.zw);
                                                    if (_4878 < 0.0)
                                                    {
                                                        _3543 = texture(tex8, vec3(_3550, _4879));
                                                        break;
                                                    }
                                                    _3543 = texture(tex9, vec4(vec3(_3550, _4878), _4879));
                                                    break;
                                                } while(false);
                                                _3358++;
                                                _3357 += _3543;
                                                continue;
                                            }
                                            _3356++;
                                            continue;
                                        }
                                        _3354 = _3357 * 0.111111111938953399658203125;
                                        break;
                                    }
                                    if (_4733 >= 3)
                                    {
                                        _3355 = _4733 <= 5;
                                    }
                                    else
                                    {
                                        _3355 = false;
                                    }
                                    if (_3355)
                                    {
                                        int _3437 = 3 + (2 * (_4733 - 3));
                                        vec2 _3576 = (_4731 / vec2(_4732)) + vec2(0.5);
                                        vec2 _3577 = floor(_3576);
                                        vec2 _3578 = _3576 - _3577;
                                        vec2 _3581 = (_3577 - vec2(0.5)) * _4732;
                                        float _3582 = _3578.x;
                                        if (_3437 == 3)
                                        {
                                            float _3697 = 2.0 * _3582;
                                            float _3698 = 3.0 - _3697;
                                            float _3699 = 1.0 + _3697;
                                            _3564 = vec4(_3698, _3699, 0.0, 0.0);
                                            _3565 = vec4(((2.0 - _3582) / _3698) - 1.0, (_3582 / _3699) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_3437 == 5)
                                            {
                                                float _3682 = 3.0 * _3582;
                                                float _3683 = 4.0 - _3682;
                                                float _3684 = 1.0 + _3682;
                                                _3564 = vec4(_3683, 7.0, _3684, 0.0);
                                                _3565 = vec4(((3.0 - (2.0 * _3582)) / _3683) - 2.0, (3.0 + _3582) * 0.14285714924335479736328125, (_3582 / _3684) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _3656 = 5.0 * _3582;
                                                float _3657 = _3656 - 6.0;
                                                float _3658 = 11.0 * _3582;
                                                float _3659 = _3658 - 28.0;
                                                float _3661 = (-17.0) - _3658;
                                                float _3663 = (-1.0) - _3656;
                                                _3564 = vec4(_3657, _3659, _3661, _3663);
                                                float _3665 = 4.0 * _3582;
                                                _3565 = vec4(((_3665 - 5.0) / _3657) - 3.0, ((_3665 - 16.0) / _3659) - 1.0, (((-5.0) - (7.0 * _3582)) / _3661) + 1.0, ((-_3582) / _3663) + 3.0);
                                            }
                                        }
                                        float _3584 = _3578.y;
                                        if (_3437 == 3)
                                        {
                                            float _3754 = 2.0 * _3584;
                                            float _3755 = 3.0 - _3754;
                                            float _3756 = 1.0 + _3754;
                                            _3566 = vec4(_3755, _3756, 0.0, 0.0);
                                            _3567 = vec4(((2.0 - _3584) / _3755) - 1.0, (_3584 / _3756) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_3437 == 5)
                                            {
                                                float _3739 = 3.0 * _3584;
                                                float _3740 = 4.0 - _3739;
                                                float _3741 = 1.0 + _3739;
                                                _3566 = vec4(_3740, 7.0, _3741, 0.0);
                                                _3567 = vec4(((3.0 - (2.0 * _3584)) / _3740) - 2.0, (3.0 + _3584) * 0.14285714924335479736328125, (_3584 / _3741) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _3713 = 5.0 * _3584;
                                                float _3714 = _3713 - 6.0;
                                                float _3715 = 11.0 * _3584;
                                                float _3716 = _3715 - 28.0;
                                                float _3718 = (-17.0) - _3715;
                                                float _3720 = (-1.0) - _3713;
                                                _3566 = vec4(_3714, _3716, _3718, _3720);
                                                float _3722 = 4.0 * _3584;
                                                _3567 = vec4(((_3722 - 5.0) / _3714) - 3.0, ((_3722 - 16.0) / _3716) - 1.0, (((-5.0) - (7.0 * _3584)) / _3718) + 1.0, ((-_3584) / _3720) + 3.0);
                                            }
                                        }
                                        int _3587 = (_3437 / 2) + 1;
                                        int _3568 = 0;
                                        float _3569 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_3568 < 4))
                                            {
                                                break;
                                            }
                                            if (_3568 >= _3587)
                                            {
                                                break;
                                            }
                                            int _3570 = 0;
                                            for (;;)
                                            {
                                                if (!(_3570 < 4))
                                                {
                                                    break;
                                                }
                                                if (_3570 >= _3587)
                                                {
                                                    break;
                                                }
                                                int _3612 = _3570;
                                                do
                                                {
                                                    vec2 _3773 = clamp(_3581 + (vec2(_3565[_3612], _3567[_3568]) * _4732), _4877.xy, _4877.zw);
                                                    if (_4878 < 0.0)
                                                    {
                                                        _3766 = texture(tex8, vec3(_3773, _4879));
                                                        break;
                                                    }
                                                    _3766 = texture(tex9, vec4(vec3(_3773, _4878), _4879));
                                                    break;
                                                } while(false);
                                                _3570++;
                                                _3569 += ((_3564[_3612] * _3566[_3568]) * _3766);
                                                continue;
                                            }
                                            _3568++;
                                            continue;
                                        }
                                        _3354 = _3569 / (dot(_3564, vec4(1.0)) * dot(_3566, vec4(1.0)));
                                        break;
                                    }
                                    if (_4733 == 6)
                                    {
                                        int _3447 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                        float _3448 = _4734 * _4732;
                                        float _3792 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                        int _3787 = 0;
                                        float _3788 = 0.0;
                                        float _3793 = float(_3447);
                                        for (;;)
                                        {
                                            if (!(_3787 < 32))
                                            {
                                                break;
                                            }
                                            if (_3787 >= _3447)
                                            {
                                                break;
                                            }
                                            float _3814 = (float(_3787) * 2.3999631404876708984375) + _3792;
                                            do
                                            {
                                                vec2 _3847 = clamp(_4731 + (vec2(cos(_3814), sin(_3814)) * (sqrt((float(_3787) + 0.5) / _3793) * _3448)), _4877.xy, _4877.zw);
                                                if (_4878 < 0.0)
                                                {
                                                    _3840 = texture(tex8, vec3(_3847, _4879));
                                                    break;
                                                }
                                                _3840 = texture(tex9, vec4(vec3(_3847, _4878), _4879));
                                                break;
                                            } while(false);
                                            _3787++;
                                            _3788 += _3840;
                                            continue;
                                        }
                                        _3354 = _3788 / _3793;
                                        break;
                                    }
                                    do
                                    {
                                        vec2 _3869 = clamp(_4731, _4877.xy, _4877.zw);
                                        if (_4878 < 0.0)
                                        {
                                            _3862 = texture(tex8, vec3(_3869, _4879));
                                            break;
                                        }
                                        _3862 = texture(tex9, vec4(vec3(_3869, _4878), _4879));
                                        break;
                                    } while(false);
                                    _3354 = _3862;
                                    break;
                                } while(false);
                                _3337 = _3354;
                                break;
                            } while(false);
                            if (_2621 > 0.0)
                            {
                                do
                                {
                                    if (_4762 >= 0.0)
                                    {
                                        _3884 = _4762;
                                        break;
                                    }
                                    do
                                    {
                                        if (_4760 == 1)
                                        {
                                            float _3911 = _4761 * _4759;
                                            float _3912 = _3911 * 0.5;
                                            float _3913 = _3911 * (-0.5);
                                            do
                                            {
                                                vec2 _4009 = clamp(_4758 + vec2(_3913), _4898.xy, _4898.zw);
                                                if (_4899 < 0.0)
                                                {
                                                    _4002 = texture(tex8, vec3(_4009, _4900));
                                                    break;
                                                }
                                                _4002 = texture(tex9, vec4(vec3(_4009, _4899), _4900));
                                                break;
                                            } while(false);
                                            do
                                            {
                                                vec2 _4031 = clamp(_4758 + vec2(_3912, _3913), _4898.xy, _4898.zw);
                                                if (_4899 < 0.0)
                                                {
                                                    _4024 = texture(tex8, vec3(_4031, _4900));
                                                    break;
                                                }
                                                _4024 = texture(tex9, vec4(vec3(_4031, _4899), _4900));
                                                break;
                                            } while(false);
                                            do
                                            {
                                                vec2 _4053 = clamp(_4758 + vec2(_3913, _3912), _4898.xy, _4898.zw);
                                                if (_4899 < 0.0)
                                                {
                                                    _4046 = texture(tex8, vec3(_4053, _4900));
                                                    break;
                                                }
                                                _4046 = texture(tex9, vec4(vec3(_4053, _4899), _4900));
                                                break;
                                            } while(false);
                                            do
                                            {
                                                vec2 _4075 = clamp(_4758 + vec2(_3912), _4898.xy, _4898.zw);
                                                if (_4899 < 0.0)
                                                {
                                                    _4068 = texture(tex8, vec3(_4075, _4900));
                                                    break;
                                                }
                                                _4068 = texture(tex9, vec4(vec3(_4075, _4899), _4900));
                                                break;
                                            } while(false);
                                            _3901 = (((_4002 + _4024) + _4046) + _4068) * 0.25;
                                            break;
                                        }
                                        if (_4760 == 2)
                                        {
                                            int _3903 = -1;
                                            float _3904 = 0.0;
                                            for (;;)
                                            {
                                                if (!(_3903 <= 1))
                                                {
                                                    break;
                                                }
                                                int _3905 = -1;
                                                for (;;)
                                                {
                                                    if (!(_3905 <= 1))
                                                    {
                                                        break;
                                                    }
                                                    do
                                                    {
                                                        vec2 _4097 = clamp(_4758 + (vec2(float(_3905), float(_3903)) * (_4761 * _4759)), _4898.xy, _4898.zw);
                                                        if (_4899 < 0.0)
                                                        {
                                                            _4090 = texture(tex8, vec3(_4097, _4900));
                                                            break;
                                                        }
                                                        _4090 = texture(tex9, vec4(vec3(_4097, _4899), _4900));
                                                        break;
                                                    } while(false);
                                                    _3905++;
                                                    _3904 += _4090;
                                                    continue;
                                                }
                                                _3903++;
                                                continue;
                                            }
                                            _3901 = _3904 * 0.111111111938953399658203125;
                                            break;
                                        }
                                        if (_4760 >= 3)
                                        {
                                            _3902 = _4760 <= 5;
                                        }
                                        else
                                        {
                                            _3902 = false;
                                        }
                                        if (_3902)
                                        {
                                            int _3984 = 3 + (2 * (_4760 - 3));
                                            vec2 _4123 = (_4758 / vec2(_4759)) + vec2(0.5);
                                            vec2 _4124 = floor(_4123);
                                            vec2 _4125 = _4123 - _4124;
                                            vec2 _4128 = (_4124 - vec2(0.5)) * _4759;
                                            float _4129 = _4125.x;
                                            if (_3984 == 3)
                                            {
                                                float _4244 = 2.0 * _4129;
                                                float _4245 = 3.0 - _4244;
                                                float _4246 = 1.0 + _4244;
                                                _4111 = vec4(_4245, _4246, 0.0, 0.0);
                                                _4112 = vec4(((2.0 - _4129) / _4245) - 1.0, (_4129 / _4246) + 1.0, 0.0, 0.0);
                                            }
                                            else
                                            {
                                                if (_3984 == 5)
                                                {
                                                    float _4229 = 3.0 * _4129;
                                                    float _4230 = 4.0 - _4229;
                                                    float _4231 = 1.0 + _4229;
                                                    _4111 = vec4(_4230, 7.0, _4231, 0.0);
                                                    _4112 = vec4(((3.0 - (2.0 * _4129)) / _4230) - 2.0, (3.0 + _4129) * 0.14285714924335479736328125, (_4129 / _4231) + 2.0, 0.0);
                                                }
                                                else
                                                {
                                                    float _4203 = 5.0 * _4129;
                                                    float _4204 = _4203 - 6.0;
                                                    float _4205 = 11.0 * _4129;
                                                    float _4206 = _4205 - 28.0;
                                                    float _4208 = (-17.0) - _4205;
                                                    float _4210 = (-1.0) - _4203;
                                                    _4111 = vec4(_4204, _4206, _4208, _4210);
                                                    float _4212 = 4.0 * _4129;
                                                    _4112 = vec4(((_4212 - 5.0) / _4204) - 3.0, ((_4212 - 16.0) / _4206) - 1.0, (((-5.0) - (7.0 * _4129)) / _4208) + 1.0, ((-_4129) / _4210) + 3.0);
                                                }
                                            }
                                            float _4131 = _4125.y;
                                            if (_3984 == 3)
                                            {
                                                float _4301 = 2.0 * _4131;
                                                float _4302 = 3.0 - _4301;
                                                float _4303 = 1.0 + _4301;
                                                _4113 = vec4(_4302, _4303, 0.0, 0.0);
                                                _4114 = vec4(((2.0 - _4131) / _4302) - 1.0, (_4131 / _4303) + 1.0, 0.0, 0.0);
                                            }
                                            else
                                            {
                                                if (_3984 == 5)
                                                {
                                                    float _4286 = 3.0 * _4131;
                                                    float _4287 = 4.0 - _4286;
                                                    float _4288 = 1.0 + _4286;
                                                    _4113 = vec4(_4287, 7.0, _4288, 0.0);
                                                    _4114 = vec4(((3.0 - (2.0 * _4131)) / _4287) - 2.0, (3.0 + _4131) * 0.14285714924335479736328125, (_4131 / _4288) + 2.0, 0.0);
                                                }
                                                else
                                                {
                                                    float _4260 = 5.0 * _4131;
                                                    float _4261 = _4260 - 6.0;
                                                    float _4262 = 11.0 * _4131;
                                                    float _4263 = _4262 - 28.0;
                                                    float _4265 = (-17.0) - _4262;
                                                    float _4267 = (-1.0) - _4260;
                                                    _4113 = vec4(_4261, _4263, _4265, _4267);
                                                    float _4269 = 4.0 * _4131;
                                                    _4114 = vec4(((_4269 - 5.0) / _4261) - 3.0, ((_4269 - 16.0) / _4263) - 1.0, (((-5.0) - (7.0 * _4131)) / _4265) + 1.0, ((-_4131) / _4267) + 3.0);
                                                }
                                            }
                                            int _4134 = (_3984 / 2) + 1;
                                            int _4115 = 0;
                                            float _4116 = 0.0;
                                            for (;;)
                                            {
                                                if (!(_4115 < 4))
                                                {
                                                    break;
                                                }
                                                if (_4115 >= _4134)
                                                {
                                                    break;
                                                }
                                                int _4117 = 0;
                                                for (;;)
                                                {
                                                    if (!(_4117 < 4))
                                                    {
                                                        break;
                                                    }
                                                    if (_4117 >= _4134)
                                                    {
                                                        break;
                                                    }
                                                    int _4159 = _4117;
                                                    do
                                                    {
                                                        vec2 _4320 = clamp(_4128 + (vec2(_4112[_4159], _4114[_4115]) * _4759), _4898.xy, _4898.zw);
                                                        if (_4899 < 0.0)
                                                        {
                                                            _4313 = texture(tex8, vec3(_4320, _4900));
                                                            break;
                                                        }
                                                        _4313 = texture(tex9, vec4(vec3(_4320, _4899), _4900));
                                                        break;
                                                    } while(false);
                                                    _4117++;
                                                    _4116 += ((_4111[_4159] * _4113[_4115]) * _4313);
                                                    continue;
                                                }
                                                _4115++;
                                                continue;
                                            }
                                            _3901 = _4116 / (dot(_4111, vec4(1.0)) * dot(_4113, vec4(1.0)));
                                            break;
                                        }
                                        if (_4760 == 6)
                                        {
                                            int _3994 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                            float _3995 = _4761 * _4759;
                                            float _4339 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                            int _4334 = 0;
                                            float _4335 = 0.0;
                                            float _4340 = float(_3994);
                                            for (;;)
                                            {
                                                if (!(_4334 < 32))
                                                {
                                                    break;
                                                }
                                                if (_4334 >= _3994)
                                                {
                                                    break;
                                                }
                                                float _4361 = (float(_4334) * 2.3999631404876708984375) + _4339;
                                                do
                                                {
                                                    vec2 _4394 = clamp(_4758 + (vec2(cos(_4361), sin(_4361)) * (sqrt((float(_4334) + 0.5) / _4340) * _3995)), _4898.xy, _4898.zw);
                                                    if (_4899 < 0.0)
                                                    {
                                                        _4387 = texture(tex8, vec3(_4394, _4900));
                                                        break;
                                                    }
                                                    _4387 = texture(tex9, vec4(vec3(_4394, _4899), _4900));
                                                    break;
                                                } while(false);
                                                _4334++;
                                                _4335 += _4387;
                                                continue;
                                            }
                                            _3901 = _4335 / _4340;
                                            break;
                                        }
                                        do
                                        {
                                            vec2 _4416 = clamp(_4758, _4898.xy, _4898.zw);
                                            if (_4899 < 0.0)
                                            {
                                                _4409 = texture(tex8, vec3(_4416, _4900));
                                                break;
                                            }
                                            _4409 = texture(tex9, vec4(vec3(_4416, _4899), _4900));
                                            break;
                                        } while(false);
                                        _3901 = _4409;
                                        break;
                                    } while(false);
                                    _3884 = _3901;
                                    break;
                                } while(false);
                                _2623 = mix(_3337, _3884, _2621);
                            }
                            else
                            {
                                _2623 = _3337;
                            }
                            _2618 = mix(1.0, _2623, _4837.y);
                            break;
                        } while(false);
                        if (n < _459)
                        {
                            _4430 = false;
                            do
                            {
                                if (DeferredShadows_1.gCascadePcf.z < 0.5)
                                {
                                    _4432 = true;
                                }
                                else
                                {
                                    _4432 = (int(_4837.x + 0.5) - 1) != 16;
                                }
                                if (_4432)
                                {
                                    _4430 = true;
                                    _4431 = vec3(1.0);
                                    break;
                                }
                                int _4458 = int(DeferredShadows_1.gCascadeParams.x + 0.5);
                                int _4433 = 0;
                                for (;;)
                                {
                                    if (!(_4433 < 4))
                                    {
                                        break;
                                    }
                                    if (_4433 >= _4458)
                                    {
                                        break;
                                    }
                                    if (DeferredShadows_1.gCascadeParams.w > 0.5)
                                    {
                                        _4493 = length(_2522 - DeferredShadows_1.gCascadeCenter.data[_4433].xyz);
                                    }
                                    else
                                    {
                                        _4493 = _2522.z;
                                    }
                                    if (_4493 <= DeferredShadows_1.gCascadeSplit[_4433])
                                    {
                                        _4430 = true;
                                        _4431 = _2025[_4433];
                                        break;
                                    }
                                    _4433++;
                                    continue;
                                }
                                if (_4430)
                                {
                                    break;
                                }
                                _4430 = true;
                                _4431 = vec3(1.0);
                                break;
                            } while(false);
                            vec3 _2041 = _4830.xyz * _4431;
                            vec4 _4940 = _4830;
                            _4940.x = _2041.x;
                            _4940.y = _2041.y;
                            _4940.z = _2041.z;
                            _4830 = _4940;
                        }
                        visibility = _2618;
                    }
                    else
                    {
                        visibility = 1.0;
                    }
                    do
                    {
                        int _4520 = int(_4830.w);
                        if (_4520 == 3)
                        {
                            _4515 = -_4831.xyz;
                            _4513 = _10;
                            _4514 = 1.0;
                        }
                        else
                        {
                            vec3 _4525 = _4829.xyz - _2522;
                            float _4527 = max(length(_4525), 9.9999999747524270787835121154785e-07);
                            if (_4527 >= _4829.w)
                            {
                                break;
                            }
                            vec3 _4533 = _4525 / vec3(_4527);
                            float _4534 = _4527 / _4829.w;
                            float _4539 = clamp(1.0 - (((_4534 * _4534) * _4534) * _4534), 0.0, 1.0);
                            float _4551 = (_4539 * _4539) / max((_4832.x + (_4832.y * _4527)) + ((_4832.z * _4527) * _4527), 9.9999999747524270787835121154785e-07);
                            if (_4520 == 2)
                            {
                                float _4593 = dot(-_4533, _4831.xyz);
                                if (_4593 <= _4833.y)
                                {
                                    break;
                                }
                                if (_4593 < _4833.x)
                                {
                                    _4514 = _4551 * pow(max((_4593 - _4833.y) / max(_4833.x - _4833.y, 9.9999999747524270787835121154785e-07), 0.0), _4831.w);
                                }
                                else
                                {
                                    _4514 = _4551;
                                }
                                _4513 = _10;
                            }
                            else
                            {
                                if (_4520 == 4)
                                {
                                    vec3 _4558 = -_4525;
                                    float _4561 = dot(_4558, _4831.xyz);
                                    if (_4561 <= _4832.w)
                                    {
                                        break;
                                    }
                                    float _4573 = sqrt(_4832.w * 0.5);
                                    if (_4573 > 0.0)
                                    {
                                        _4513 = smoothstep(_4832.w, _4832.w + _4573, _4561);
                                    }
                                    else
                                    {
                                        _4513 = 1.0;
                                    }
                                    float _4581 = dot(_4558, cross(_4831.xyz, _4834.xyz) * _4834.w) / _4561;
                                    float _4583 = dot(_4558, _4834.xyz) / _4561;
                                    float _4664 = _4835.y + (_4835.w * clamp(_4581 / _4836.z, 0.0, 1.0));
                                    float _4681 = _4833.y / max(abs(_4583 - _4833.x), _4833.y);
                                    float _4585 = _4513;
                                    _4513 = max(_10, _4831.w);
                                    _4514 = _4551 * (((((1.0 - smoothstep(_4836.x, _4835.x, abs(_4581))) * (1.0 - smoothstep(_4664 - _4833.w, _4664 + _4833.w, _4583))) * (1.0 - smoothstep(_4836.y, _4835.z, -_4583))) * mix(_4836.w, 1.0, _4681 * _4681)) * _4585);
                                }
                                else
                                {
                                    _4513 = _10;
                                    _4514 = _4551;
                                }
                            }
                            _4515 = _4533;
                        }
                        float _4619 = _4514 * visibility;
                        float _4621 = dot(_2357, _4515);
                        float _4626 = (_4621 + _4513) / (1.0 + _4513);
                        if (_4626 <= 0.0)
                        {
                            break;
                        }
                        diffuse += ((_4830.xyz * _4626) * _4619);
                        if (_4621 <= 0.0)
                        {
                            break;
                        }
                        specular += ((_4830.xyz * pow(max(dot(_2357, normalize(_4515 + _384)), 0.0), power)) * _4619);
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
            lit = (g0.xyz * diffuse) + (specular * g0.w);
        }
        else
        {
            lit = vec3(0.0);
        }
        vec3 _487 = sampled_1.xyz;
        vec3 _4693 = abs(_487);
        vec3 _4695 = _4693 * vec3(0.077399380505084991455078125);
        vec3 _4700 = pow((_4693 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _4688;
        if (_4693.x <= 0.040449999272823333740234375)
        {
            _4688 = _4695.x;
        }
        else
        {
            _4688 = _4700.x;
        }
        float _4689;
        if (_4693.y <= 0.040449999272823333740234375)
        {
            _4689 = _4695.y;
        }
        else
        {
            _4689 = _4700.y;
        }
        float _4690;
        if (_4693.z <= 0.040449999272823333740234375)
        {
            _4690 = _4695.z;
        }
        else
        {
            _4690 = _4700.z;
        }
        rhi_FragColor = vec4((lit * fog) + ((vec3(ivec3(sign(_487))) * vec3(_4688, _4689, _4690)) * (1.0 - fog)), fog);
        break;
    } while(false);
}

