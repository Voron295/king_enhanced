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

const vec3 _2018[4] = vec3[](vec3(1.0, 0.3499999940395355224609375, 0.3499999940395355224609375), vec3(0.3499999940395355224609375, 1.0, 0.3499999940395355224609375), vec3(0.3499999940395355224609375, 0.5, 1.0), vec3(1.0, 1.0, 0.300000011920928955078125));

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
uniform sampler2D tex15;

in vec2 vUv;
layout(location = 0) out vec4 rhi_FragColor;

void main()
{
    bool _4441 = false;
    bool _2826 = false;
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
            vec3 _2374;
            if (sampled.z >= 1.5)
            {
                float _2437 = sampled.x;
                float _2442 = (1.0 - abs(_2437)) - abs(sampled.y);
                vec3 _2432 = vec3(_2437, sampled.y, _2442);
                if (_2442 < 0.0)
                {
                    float _2433;
                    if (_2432.x >= 0.0)
                    {
                        _2433 = 1.0;
                    }
                    else
                    {
                        _2433 = -1.0;
                    }
                    float _2434;
                    if (_2432.y >= 0.0)
                    {
                        _2434 = 1.0;
                    }
                    else
                    {
                        _2434 = -1.0;
                    }
                    vec2 _2466 = (vec2(1.0) - abs(_2432.yx)) * vec2(_2433, _2434);
                    vec3 _4944 = _2432;
                    _4944.x = _2466.x;
                    _4944.y = _2466.y;
                    _2432 = _4944;
                }
                _2374 = normalize(_2432.xzy);
            }
            else
            {
                vec2 _2394 = (sampled.xy * 2.0) - vec2(1.0);
                float _2395 = _2394.x;
                float _2400 = (1.0 - abs(_2395)) - abs(_2394.y);
                vec3 _2387 = vec3(_2395, _2394.y, _2400);
                if (_2400 < 0.0)
                {
                    float _2388;
                    if (_2387.x >= 0.0)
                    {
                        _2388 = 1.0;
                    }
                    else
                    {
                        _2388 = -1.0;
                    }
                    float _2389;
                    if (_2387.y >= 0.0)
                    {
                        _2389 = 1.0;
                    }
                    else
                    {
                        _2389 = -1.0;
                    }
                    vec2 _2424 = (vec2(1.0) - abs(_2387.yx)) * vec2(_2388, _2389);
                    vec3 _4940 = _2387;
                    _4940.x = _2424.x;
                    _4940.y = _2424.y;
                    _2387 = _4940;
                }
                _2374 = normalize(_2387);
            }
            float _260 = sampled.z;
            float _2476;
            do
            {
                if (_260 >= 1.5)
                {
                    _2476 = _260 - 2.0;
                    break;
                }
                float _2477;
                if (_260 < 0.0)
                {
                    _2477 = (-1.0) - _260;
                }
                else
                {
                    _2477 = _260;
                }
                _2476 = _2477;
                break;
            } while(false);
            float power;
            if ((encoded & 1024) != 0)
            {
                vec4 _295 = g0;
                _295.w = (_295.w * DeferredLighting_1.gWet.x) * mix(1.0, DeferredLighting_1.gWet.w, clamp(_2476, 0.0, 1.0) * DeferredLighting_1.gWet.z);
                g0 = _295;
                power = DeferredLighting_1.gWet.y;
            }
            else
            {
                power = exp2(_2476 * 8.0);
            }
            vec4 sampled_2 = texture(tex3, vUv);
            float _2502 = DeferredLighting_1.gDepthParams.y / (sampled_2.x - DeferredLighting_1.gDepthParams.x);
            vec2 _2516 = ((((vUv * DeferredLighting_1.gTargetSize.xy) - DeferredLighting_1.gViewport.xy) * DeferredLighting_1.gViewport.zw) * 2.0) - vec2(1.0);
            _2516.y = -_2516.y;
            vec3 _2539 = vec3(((_2516.x - DeferredLighting_1.gProjection.z) * _2502) / DeferredLighting_1.gProjection.x, ((_2516.y - DeferredLighting_1.gProjection.w) * _2502) / DeferredLighting_1.gProjection.y, _2502);
            vec3 _384 = normalize(-_2539);
            vec3 diffuse = vec3(0.0);
            vec3 specular = vec3(0.0);
            vec2 _398 = ((vUv * DeferredLighting_1.gTargetSize.xy) - DeferredLighting_1.gViewport.xy) * DeferredLighting_1.gViewport.zw;
            uvec4 sampled_3 = texelFetch(tex5, ivec2((clamp(int(_398.y * 9.0), 0, 8) * 16) + clamp(int(_398.x * 16.0), 0, 15), clamp(int(floor(log(max(_2539.z, 9.9999999747524270787835121154785e-07) / DeferredLighting_1.gClusters.y) * DeferredLighting_1.gClusters.x)), 0, 23)), 0);
            uint _450 = sampled_3.x;
            int _453 = int(_450 >> 12u);
            int _459 = min(DeferredLighting_1.gLightCount.x, 8);
            int _463 = _459 + int(_450 & 4095u);
            int n = 0;
            int k;
            bool _26;
            float visibility;
            float _2629;
            bool _2633;
            float _2634;
            float _2784;
            bool _2785;
            float _2814;
            bool _2827;
            bool _2829;
            float _2830;
            float _2922;
            bool _2941;
            int _2942;
            float _2943;
            float _3028;
            bool _3029;
            float _3073;
            bool _3074;
            float _3103;
            bool _3144;
            int _3145;
            float _3146;
            float _3231;
            bool _3232;
            float _3276;
            bool _3277;
            float _3306;
            float _3348;
            float _3365;
            bool _3366;
            float _3466;
            float _3488;
            float _3510;
            float _3532;
            float _3554;
            vec4 _3575;
            vec4 _3576;
            vec4 _3577;
            vec4 _3578;
            float _3777;
            float _3851;
            float _3873;
            float _3895;
            float _3912;
            bool _3913;
            float _4013;
            float _4035;
            float _4057;
            float _4079;
            float _4101;
            vec4 _4122;
            vec4 _4123;
            vec4 _4124;
            vec4 _4125;
            float _4324;
            float _4398;
            float _4420;
            vec3 _4442;
            bool _4443;
            float _4504;
            float _4524;
            float _4525;
            vec3 _4526;
            vec3 _4527;
            vec2 _4753;
            float _4754;
            int _4755;
            float _4756;
            float _4757;
            vec2 _4780;
            float _4781;
            int _4782;
            float _4783;
            float _4784;
            vec4 _4889;
            float _4890;
            float _4891;
            vec4 _4910;
            float _4911;
            float _4912;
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
                    vec4 _2594 = texelFetch(tex4, ivec2(4, k), 0);
                    vec4 _4846 = texelFetch(tex4, ivec2(0, k), 0);
                    vec4 _4847 = texelFetch(tex4, ivec2(1, k), 0);
                    vec4 _4848 = texelFetch(tex4, ivec2(2, k), 0);
                    vec4 _4849 = texelFetch(tex4, ivec2(3, k), 0);
                    vec4 _4850 = _2594;
                    vec4 _4851 = texelFetch(tex4, ivec2(5, k), 0);
                    vec4 _4852 = texelFetch(tex4, ivec2(6, k), 0);
                    vec4 _4853 = texelFetch(tex4, ivec2(7, k), 0);
                    if (_2594.z != 0.0)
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
                    if (_4853.x > 0.5)
                    {
                        do
                        {
                            int _2642 = int(_4853.x + 0.5) - 1;
                            if (_4853.y <= 0.0)
                            {
                                _2629 = 1.0;
                                break;
                            }
                            float _2632 = 0.0;
                            if (_2642 == 16)
                            {
                                _2826 = false;
                                do
                                {
                                    int _2838 = int(DeferredShadows_1.gCascadeParams.x + 0.5);
                                    _2632 = 0.0;
                                    int _2828 = 0;
                                    for (;;)
                                    {
                                        bool _2846_ladder_break = false;
                                        do
                                        {
                                            if (!(_2828 < 4))
                                            {
                                                _2846_ladder_break = true;
                                                break;
                                            }
                                            if (_2828 >= _2838)
                                            {
                                                _2846_ladder_break = true;
                                                break;
                                            }
                                            if (DeferredShadows_1.gCascadeParams.w > 0.5)
                                            {
                                                _2922 = length(_2539 - DeferredShadows_1.gCascadeCenter.data[_2828].xyz);
                                            }
                                            else
                                            {
                                                _2922 = _2539.z;
                                            }
                                            if (_2922 > DeferredShadows_1.gCascadeSplit[_2828])
                                            {
                                                _2829 = true;
                                            }
                                            else
                                            {
                                                int _2950 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                                do
                                                {
                                                    if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                    {
                                                        _3029 = true;
                                                    }
                                                    else
                                                    {
                                                        _3029 = DeferredShadows_1.gCascadeTexel[_2828] <= 0.0;
                                                    }
                                                    if (_3029)
                                                    {
                                                        _3028 = 1.0;
                                                        break;
                                                    }
                                                    _3028 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_2828]);
                                                    break;
                                                } while(false);
                                                if (_2950 >= 3)
                                                {
                                                    _2941 = _2950 <= 5;
                                                }
                                                else
                                                {
                                                    _2941 = false;
                                                }
                                                if (_2941)
                                                {
                                                    _2942 = clamp(int(floor((((float(3 + (2 * (_2950 - 3))) * _3028) - 1.0) * 0.5) + 0.5)), 1, _2950 + (-2)) + 2;
                                                    _2943 = 1.0;
                                                }
                                                else
                                                {
                                                    _2942 = _2950;
                                                    _2943 = _3028;
                                                }
                                                do
                                                {
                                                    if (_2942 == 1)
                                                    {
                                                        _3073 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                        break;
                                                    }
                                                    if (_2942 == 2)
                                                    {
                                                        _3074 = true;
                                                    }
                                                    else
                                                    {
                                                        _3074 = _2942 == 6;
                                                    }
                                                    if (_3074)
                                                    {
                                                        _3073 = DeferredShadows_1.gCascadePcf.y;
                                                        break;
                                                    }
                                                    if (_2942 >= 3)
                                                    {
                                                        _3074 = _2942 <= 5;
                                                    }
                                                    else
                                                    {
                                                        _3074 = false;
                                                    }
                                                    if (_3074)
                                                    {
                                                        _3073 = float(_2942 - 3) + 1.5;
                                                        break;
                                                    }
                                                    _3073 = 0.0;
                                                    break;
                                                } while(false);
                                                float _2966 = _2943;
                                                float _2967 = _3073 * _2966;
                                                if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                                {
                                                    _3103 = max(1.0, _2967);
                                                }
                                                else
                                                {
                                                    _3103 = 1.0;
                                                }
                                                vec3 _2975 = _2539 + (_2374 * ((_4853.z * _3103) * DeferredShadows_1.gCascadeTexel[_2828]));
                                                int _3117 = _2828 * 4;
                                                vec3 _3143 = (((DeferredShadows_1.gCascadeMatrix.data[_3117].xyz * _2975.x) + (DeferredShadows_1.gCascadeMatrix.data[_3117 + 1].xyz * _2975.y)) + (DeferredShadows_1.gCascadeMatrix.data[_3117 + 2].xyz * _2975.z)) + DeferredShadows_1.gCascadeMatrix.data[_3117 + 3].xyz;
                                                float _2981 = (_2967 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                                float _2982 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                                float _2984 = 1.0 - _2982;
                                                _4889 = vec4(_2982, _2982, _2984, _2984);
                                                _4890 = float(_2828);
                                                _4891 = _3143.z;
                                                _4753 = _3143.xy;
                                                _4754 = DeferredShadows_1.gCascadeParams.z * _2943;
                                                _4755 = _2942;
                                                _4756 = DeferredShadows_1.gCascadePcf.y;
                                                if (_3143.z >= 1.0)
                                                {
                                                    _2943 = 1.0;
                                                }
                                                else
                                                {
                                                    _2943 = -1.0;
                                                }
                                                _4757 = _2943;
                                                if (_3143.x < _2981)
                                                {
                                                    _2941 = true;
                                                }
                                                else
                                                {
                                                    _2941 = _3143.y < _2981;
                                                }
                                                if (_2941)
                                                {
                                                    _2941 = true;
                                                }
                                                else
                                                {
                                                    _2941 = _3143.x > (1.0 - _2981);
                                                }
                                                if (_2941)
                                                {
                                                    _2941 = true;
                                                }
                                                else
                                                {
                                                    _2941 = _3143.y > (1.0 - _2981);
                                                }
                                                _2829 = !(!_2941);
                                            }
                                            if (_2829)
                                            {
                                                break;
                                            }
                                            _4910 = _4889;
                                            _4911 = _4890;
                                            _4912 = _4891;
                                            _4780 = _4753;
                                            _4781 = _4754;
                                            _4782 = _4755;
                                            _4783 = _4756;
                                            _4784 = _4757;
                                            if (_2828 > 0)
                                            {
                                                _2830 = DeferredShadows_1.gCascadeSplit[_2828 - 1];
                                            }
                                            else
                                            {
                                                _2830 = DeferredShadows_1.gCascadePcf.w;
                                            }
                                            float _2887 = (DeferredShadows_1.gCascadeSplit[_2828] - _2830) * DeferredShadows_1.gCascadeParams.y;
                                            if (_2887 > 0.0)
                                            {
                                                _2830 = clamp((_2922 - (DeferredShadows_1.gCascadeSplit[_2828] - _2887)) / _2887, 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _2830 = 0.0;
                                            }
                                            _2632 = _2830;
                                            if (_2830 > 0.0)
                                            {
                                                if ((_2828 + 1) >= _2838)
                                                {
                                                    _4784 = 1.0;
                                                }
                                                else
                                                {
                                                    int _2904 = _2828 + 1;
                                                    int _3153 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                                    do
                                                    {
                                                        if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                        {
                                                            _3232 = true;
                                                        }
                                                        else
                                                        {
                                                            _3232 = DeferredShadows_1.gCascadeTexel[_2904] <= 0.0;
                                                        }
                                                        if (_3232)
                                                        {
                                                            _3231 = 1.0;
                                                            break;
                                                        }
                                                        _3231 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_2904]);
                                                        break;
                                                    } while(false);
                                                    if (_3153 >= 3)
                                                    {
                                                        _3144 = _3153 <= 5;
                                                    }
                                                    else
                                                    {
                                                        _3144 = false;
                                                    }
                                                    if (_3144)
                                                    {
                                                        _3145 = clamp(int(floor((((float(3 + (2 * (_3153 - 3))) * _3231) - 1.0) * 0.5) + 0.5)), 1, _3153 + (-2)) + 2;
                                                        _3146 = 1.0;
                                                    }
                                                    else
                                                    {
                                                        _3145 = _3153;
                                                        _3146 = _3231;
                                                    }
                                                    do
                                                    {
                                                        if (_3145 == 1)
                                                        {
                                                            _3276 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                            break;
                                                        }
                                                        if (_3145 == 2)
                                                        {
                                                            _3277 = true;
                                                        }
                                                        else
                                                        {
                                                            _3277 = _3145 == 6;
                                                        }
                                                        if (_3277)
                                                        {
                                                            _3276 = DeferredShadows_1.gCascadePcf.y;
                                                            break;
                                                        }
                                                        if (_3145 >= 3)
                                                        {
                                                            _3277 = _3145 <= 5;
                                                        }
                                                        else
                                                        {
                                                            _3277 = false;
                                                        }
                                                        if (_3277)
                                                        {
                                                            _3276 = float(_3145 - 3) + 1.5;
                                                            break;
                                                        }
                                                        _3276 = 0.0;
                                                        break;
                                                    } while(false);
                                                    float _3169 = _3146;
                                                    float _3170 = _3276 * _3169;
                                                    if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                                    {
                                                        _3306 = max(1.0, _3170);
                                                    }
                                                    else
                                                    {
                                                        _3306 = 1.0;
                                                    }
                                                    vec3 _3178 = _2539 + (_2374 * ((_4853.z * _3306) * DeferredShadows_1.gCascadeTexel[_2904]));
                                                    int _3320 = _2904 * 4;
                                                    vec3 _3346 = (((DeferredShadows_1.gCascadeMatrix.data[_3320].xyz * _3178.x) + (DeferredShadows_1.gCascadeMatrix.data[_3320 + 1].xyz * _3178.y)) + (DeferredShadows_1.gCascadeMatrix.data[_3320 + 2].xyz * _3178.z)) + DeferredShadows_1.gCascadeMatrix.data[_3320 + 3].xyz;
                                                    float _3184 = (_3170 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                                    float _3185 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                                    float _3187 = 1.0 - _3185;
                                                    _4910 = vec4(_3185, _3185, _3187, _3187);
                                                    _4911 = float(_2904);
                                                    _4912 = _3346.z;
                                                    _4780 = _3346.xy;
                                                    _4781 = DeferredShadows_1.gCascadeParams.z * _3146;
                                                    _4782 = _3145;
                                                    _4783 = DeferredShadows_1.gCascadePcf.y;
                                                    if (_3346.z >= 1.0)
                                                    {
                                                        _3146 = 1.0;
                                                    }
                                                    else
                                                    {
                                                        _3146 = -1.0;
                                                    }
                                                    _4784 = _3146;
                                                    if (_3346.x < _3184)
                                                    {
                                                        _3144 = true;
                                                    }
                                                    else
                                                    {
                                                        _3144 = _3346.y < _3184;
                                                    }
                                                    if (_3144)
                                                    {
                                                        _3144 = true;
                                                    }
                                                    else
                                                    {
                                                        _3144 = _3346.x > (1.0 - _3184);
                                                    }
                                                    if (_3144)
                                                    {
                                                        _3144 = true;
                                                    }
                                                    else
                                                    {
                                                        _3144 = _3346.y > (1.0 - _3184);
                                                    }
                                                    if (!(!_3144))
                                                    {
                                                        _2632 = 0.0;
                                                    }
                                                }
                                            }
                                            _2826 = true;
                                            _2827 = true;
                                            _2846_ladder_break = true;
                                            break;
                                        } while(false);
                                        if (_2846_ladder_break)
                                        {
                                            break;
                                        }
                                        _2828++;
                                        continue;
                                    }
                                    if (_2826)
                                    {
                                        break;
                                    }
                                    _2826 = true;
                                    _2827 = false;
                                    break;
                                } while(false);
                                if (!_2827)
                                {
                                    _2629 = 1.0;
                                    break;
                                }
                            }
                            else
                            {
                                if (_2642 < 0)
                                {
                                    _2633 = true;
                                }
                                else
                                {
                                    _2633 = _2642 >= 16;
                                }
                                if (_2633)
                                {
                                    _2629 = 1.0;
                                    break;
                                }
                                int _2661 = int(DeferredShadows_1.gShadowParams.y + 0.5);
                                do
                                {
                                    if (_2661 == 1)
                                    {
                                        _2784 = DeferredShadows_1.gShadowParams.z * 0.5;
                                        break;
                                    }
                                    if (_2661 == 2)
                                    {
                                        _2785 = true;
                                    }
                                    else
                                    {
                                        _2785 = _2661 == 6;
                                    }
                                    if (_2785)
                                    {
                                        _2784 = DeferredShadows_1.gShadowParams.z;
                                        break;
                                    }
                                    if (_2661 >= 3)
                                    {
                                        _2785 = _2661 <= 5;
                                    }
                                    else
                                    {
                                        _2785 = false;
                                    }
                                    if (_2785)
                                    {
                                        _2784 = float(_2661 - 3) + 1.5;
                                        break;
                                    }
                                    _2784 = 0.0;
                                    break;
                                } while(false);
                                if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                {
                                    _2814 = max(1.0, _2784);
                                }
                                else
                                {
                                    _2814 = 1.0;
                                }
                                vec3 _2674 = _2539 + (_2374 * ((_4853.z * _2814) * length(_4846.xyz - _2539)));
                                int _2675 = _2642 * 4;
                                vec4 _2697 = (((DeferredShadows_1.gShadowMatrix.data[_2675] * _2674.x) + (DeferredShadows_1.gShadowMatrix.data[_2675 + 1] * _2674.y)) + (DeferredShadows_1.gShadowMatrix.data[_2675 + 2] * _2674.z)) + DeferredShadows_1.gShadowMatrix.data[_2675 + 3];
                                if (_2697.w <= 0.0)
                                {
                                    _2629 = 1.0;
                                    break;
                                }
                                vec3 _2704 = _2697.xyz / vec3(_2697.w);
                                float _2709 = _2704.z;
                                if (_2709 >= 1.0)
                                {
                                    _2633 = true;
                                }
                                else
                                {
                                    _2633 = _2704.x < DeferredShadows_1.gShadowRect.data[_2642].x;
                                }
                                if (_2633)
                                {
                                    _2633 = true;
                                }
                                else
                                {
                                    _2633 = _2704.y < DeferredShadows_1.gShadowRect.data[_2642].y;
                                }
                                if (_2633)
                                {
                                    _2633 = true;
                                }
                                else
                                {
                                    _2633 = _2704.x > DeferredShadows_1.gShadowRect.data[_2642].z;
                                }
                                if (_2633)
                                {
                                    _2633 = true;
                                }
                                else
                                {
                                    _2633 = _2704.y > DeferredShadows_1.gShadowRect.data[_2642].w;
                                }
                                if (_2633)
                                {
                                    _2629 = 1.0;
                                    break;
                                }
                                float _2743 = DeferredShadows_1.gShadowParams.x * 0.5;
                                vec4 _2751 = vec4(DeferredShadows_1.gShadowRect.data[_2642].xy + vec2(_2743), DeferredShadows_1.gShadowRect.data[_2642].zw - vec2(_2743));
                                _4889 = _2751;
                                _4890 = -1.0;
                                _4891 = _2709;
                                vec2 _2754 = _2704.xy;
                                _4753 = _2754;
                                _4754 = DeferredShadows_1.gShadowParams.x;
                                _4755 = _2661;
                                _4756 = DeferredShadows_1.gShadowParams.z;
                                _4757 = -1.0;
                                _4910 = _2751;
                                _4911 = -1.0;
                                _4912 = _2709;
                                _4780 = _2754;
                                _4781 = DeferredShadows_1.gShadowParams.x;
                                _4782 = _2661;
                                _4783 = DeferredShadows_1.gShadowParams.z;
                                _4784 = -1.0;
                            }
                            do
                            {
                                if (_4757 >= 0.0)
                                {
                                    _3348 = _4757;
                                    break;
                                }
                                do
                                {
                                    if (_4755 == 1)
                                    {
                                        float _3375 = _4756 * _4754;
                                        float _3376 = _3375 * 0.5;
                                        float _3377 = _3375 * (-0.5);
                                        do
                                        {
                                            vec2 _3473 = clamp(_4753 + vec2(_3377), _4889.xy, _4889.zw);
                                            if (_4890 < 0.0)
                                            {
                                                _3466 = texture(tex8, vec3(_3473, _4891));
                                                break;
                                            }
                                            _3466 = texture(tex9, vec4(vec3(_3473, _4890), _4891));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _3495 = clamp(_4753 + vec2(_3376, _3377), _4889.xy, _4889.zw);
                                            if (_4890 < 0.0)
                                            {
                                                _3488 = texture(tex8, vec3(_3495, _4891));
                                                break;
                                            }
                                            _3488 = texture(tex9, vec4(vec3(_3495, _4890), _4891));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _3517 = clamp(_4753 + vec2(_3377, _3376), _4889.xy, _4889.zw);
                                            if (_4890 < 0.0)
                                            {
                                                _3510 = texture(tex8, vec3(_3517, _4891));
                                                break;
                                            }
                                            _3510 = texture(tex9, vec4(vec3(_3517, _4890), _4891));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _3539 = clamp(_4753 + vec2(_3376), _4889.xy, _4889.zw);
                                            if (_4890 < 0.0)
                                            {
                                                _3532 = texture(tex8, vec3(_3539, _4891));
                                                break;
                                            }
                                            _3532 = texture(tex9, vec4(vec3(_3539, _4890), _4891));
                                            break;
                                        } while(false);
                                        _3365 = (((_3466 + _3488) + _3510) + _3532) * 0.25;
                                        break;
                                    }
                                    if (_4755 == 2)
                                    {
                                        int _3367 = -1;
                                        float _3368 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_3367 <= 1))
                                            {
                                                break;
                                            }
                                            int _3369 = -1;
                                            for (;;)
                                            {
                                                if (!(_3369 <= 1))
                                                {
                                                    break;
                                                }
                                                do
                                                {
                                                    vec2 _3561 = clamp(_4753 + (vec2(float(_3369), float(_3367)) * (_4756 * _4754)), _4889.xy, _4889.zw);
                                                    if (_4890 < 0.0)
                                                    {
                                                        _3554 = texture(tex8, vec3(_3561, _4891));
                                                        break;
                                                    }
                                                    _3554 = texture(tex9, vec4(vec3(_3561, _4890), _4891));
                                                    break;
                                                } while(false);
                                                _3369++;
                                                _3368 += _3554;
                                                continue;
                                            }
                                            _3367++;
                                            continue;
                                        }
                                        _3365 = _3368 * 0.111111111938953399658203125;
                                        break;
                                    }
                                    if (_4755 >= 3)
                                    {
                                        _3366 = _4755 <= 5;
                                    }
                                    else
                                    {
                                        _3366 = false;
                                    }
                                    if (_3366)
                                    {
                                        int _3448 = 3 + (2 * (_4755 - 3));
                                        vec2 _3587 = (_4753 / vec2(_4754)) + vec2(0.5);
                                        vec2 _3588 = floor(_3587);
                                        vec2 _3589 = _3587 - _3588;
                                        vec2 _3592 = (_3588 - vec2(0.5)) * _4754;
                                        float _3593 = _3589.x;
                                        if (_3448 == 3)
                                        {
                                            float _3708 = 2.0 * _3593;
                                            float _3709 = 3.0 - _3708;
                                            float _3710 = 1.0 + _3708;
                                            _3575 = vec4(_3709, _3710, 0.0, 0.0);
                                            _3576 = vec4(((2.0 - _3593) / _3709) - 1.0, (_3593 / _3710) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_3448 == 5)
                                            {
                                                float _3693 = 3.0 * _3593;
                                                float _3694 = 4.0 - _3693;
                                                float _3695 = 1.0 + _3693;
                                                _3575 = vec4(_3694, 7.0, _3695, 0.0);
                                                _3576 = vec4(((3.0 - (2.0 * _3593)) / _3694) - 2.0, (3.0 + _3593) * 0.14285714924335479736328125, (_3593 / _3695) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _3667 = 5.0 * _3593;
                                                float _3668 = _3667 - 6.0;
                                                float _3669 = 11.0 * _3593;
                                                float _3670 = _3669 - 28.0;
                                                float _3672 = (-17.0) - _3669;
                                                float _3674 = (-1.0) - _3667;
                                                _3575 = vec4(_3668, _3670, _3672, _3674);
                                                float _3676 = 4.0 * _3593;
                                                _3576 = vec4(((_3676 - 5.0) / _3668) - 3.0, ((_3676 - 16.0) / _3670) - 1.0, (((-5.0) - (7.0 * _3593)) / _3672) + 1.0, ((-_3593) / _3674) + 3.0);
                                            }
                                        }
                                        float _3595 = _3589.y;
                                        if (_3448 == 3)
                                        {
                                            float _3765 = 2.0 * _3595;
                                            float _3766 = 3.0 - _3765;
                                            float _3767 = 1.0 + _3765;
                                            _3577 = vec4(_3766, _3767, 0.0, 0.0);
                                            _3578 = vec4(((2.0 - _3595) / _3766) - 1.0, (_3595 / _3767) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_3448 == 5)
                                            {
                                                float _3750 = 3.0 * _3595;
                                                float _3751 = 4.0 - _3750;
                                                float _3752 = 1.0 + _3750;
                                                _3577 = vec4(_3751, 7.0, _3752, 0.0);
                                                _3578 = vec4(((3.0 - (2.0 * _3595)) / _3751) - 2.0, (3.0 + _3595) * 0.14285714924335479736328125, (_3595 / _3752) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _3724 = 5.0 * _3595;
                                                float _3725 = _3724 - 6.0;
                                                float _3726 = 11.0 * _3595;
                                                float _3727 = _3726 - 28.0;
                                                float _3729 = (-17.0) - _3726;
                                                float _3731 = (-1.0) - _3724;
                                                _3577 = vec4(_3725, _3727, _3729, _3731);
                                                float _3733 = 4.0 * _3595;
                                                _3578 = vec4(((_3733 - 5.0) / _3725) - 3.0, ((_3733 - 16.0) / _3727) - 1.0, (((-5.0) - (7.0 * _3595)) / _3729) + 1.0, ((-_3595) / _3731) + 3.0);
                                            }
                                        }
                                        int _3598 = (_3448 / 2) + 1;
                                        int _3579 = 0;
                                        float _3580 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_3579 < 4))
                                            {
                                                break;
                                            }
                                            if (_3579 >= _3598)
                                            {
                                                break;
                                            }
                                            int _3581 = 0;
                                            for (;;)
                                            {
                                                if (!(_3581 < 4))
                                                {
                                                    break;
                                                }
                                                if (_3581 >= _3598)
                                                {
                                                    break;
                                                }
                                                int _3623 = _3581;
                                                do
                                                {
                                                    vec2 _3784 = clamp(_3592 + (vec2(_3576[_3623], _3578[_3579]) * _4754), _4889.xy, _4889.zw);
                                                    if (_4890 < 0.0)
                                                    {
                                                        _3777 = texture(tex8, vec3(_3784, _4891));
                                                        break;
                                                    }
                                                    _3777 = texture(tex9, vec4(vec3(_3784, _4890), _4891));
                                                    break;
                                                } while(false);
                                                _3581++;
                                                _3580 += ((_3575[_3623] * _3577[_3579]) * _3777);
                                                continue;
                                            }
                                            _3579++;
                                            continue;
                                        }
                                        _3365 = _3580 / (dot(_3575, vec4(1.0)) * dot(_3577, vec4(1.0)));
                                        break;
                                    }
                                    if (_4755 == 6)
                                    {
                                        int _3458 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                        float _3459 = _4756 * _4754;
                                        float _3803 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                        int _3798 = 0;
                                        float _3799 = 0.0;
                                        float _3804 = float(_3458);
                                        for (;;)
                                        {
                                            if (!(_3798 < 32))
                                            {
                                                break;
                                            }
                                            if (_3798 >= _3458)
                                            {
                                                break;
                                            }
                                            float _3825 = (float(_3798) * 2.3999631404876708984375) + _3803;
                                            do
                                            {
                                                vec2 _3858 = clamp(_4753 + (vec2(cos(_3825), sin(_3825)) * (sqrt((float(_3798) + 0.5) / _3804) * _3459)), _4889.xy, _4889.zw);
                                                if (_4890 < 0.0)
                                                {
                                                    _3851 = texture(tex8, vec3(_3858, _4891));
                                                    break;
                                                }
                                                _3851 = texture(tex9, vec4(vec3(_3858, _4890), _4891));
                                                break;
                                            } while(false);
                                            _3798++;
                                            _3799 += _3851;
                                            continue;
                                        }
                                        _3365 = _3799 / _3804;
                                        break;
                                    }
                                    do
                                    {
                                        vec2 _3880 = clamp(_4753, _4889.xy, _4889.zw);
                                        if (_4890 < 0.0)
                                        {
                                            _3873 = texture(tex8, vec3(_3880, _4891));
                                            break;
                                        }
                                        _3873 = texture(tex9, vec4(vec3(_3880, _4890), _4891));
                                        break;
                                    } while(false);
                                    _3365 = _3873;
                                    break;
                                } while(false);
                                _3348 = _3365;
                                break;
                            } while(false);
                            if (_2632 > 0.0)
                            {
                                do
                                {
                                    if (_4784 >= 0.0)
                                    {
                                        _3895 = _4784;
                                        break;
                                    }
                                    do
                                    {
                                        if (_4782 == 1)
                                        {
                                            float _3922 = _4783 * _4781;
                                            float _3923 = _3922 * 0.5;
                                            float _3924 = _3922 * (-0.5);
                                            do
                                            {
                                                vec2 _4020 = clamp(_4780 + vec2(_3924), _4910.xy, _4910.zw);
                                                if (_4911 < 0.0)
                                                {
                                                    _4013 = texture(tex8, vec3(_4020, _4912));
                                                    break;
                                                }
                                                _4013 = texture(tex9, vec4(vec3(_4020, _4911), _4912));
                                                break;
                                            } while(false);
                                            do
                                            {
                                                vec2 _4042 = clamp(_4780 + vec2(_3923, _3924), _4910.xy, _4910.zw);
                                                if (_4911 < 0.0)
                                                {
                                                    _4035 = texture(tex8, vec3(_4042, _4912));
                                                    break;
                                                }
                                                _4035 = texture(tex9, vec4(vec3(_4042, _4911), _4912));
                                                break;
                                            } while(false);
                                            do
                                            {
                                                vec2 _4064 = clamp(_4780 + vec2(_3924, _3923), _4910.xy, _4910.zw);
                                                if (_4911 < 0.0)
                                                {
                                                    _4057 = texture(tex8, vec3(_4064, _4912));
                                                    break;
                                                }
                                                _4057 = texture(tex9, vec4(vec3(_4064, _4911), _4912));
                                                break;
                                            } while(false);
                                            do
                                            {
                                                vec2 _4086 = clamp(_4780 + vec2(_3923), _4910.xy, _4910.zw);
                                                if (_4911 < 0.0)
                                                {
                                                    _4079 = texture(tex8, vec3(_4086, _4912));
                                                    break;
                                                }
                                                _4079 = texture(tex9, vec4(vec3(_4086, _4911), _4912));
                                                break;
                                            } while(false);
                                            _3912 = (((_4013 + _4035) + _4057) + _4079) * 0.25;
                                            break;
                                        }
                                        if (_4782 == 2)
                                        {
                                            int _3914 = -1;
                                            float _3915 = 0.0;
                                            for (;;)
                                            {
                                                if (!(_3914 <= 1))
                                                {
                                                    break;
                                                }
                                                int _3916 = -1;
                                                for (;;)
                                                {
                                                    if (!(_3916 <= 1))
                                                    {
                                                        break;
                                                    }
                                                    do
                                                    {
                                                        vec2 _4108 = clamp(_4780 + (vec2(float(_3916), float(_3914)) * (_4783 * _4781)), _4910.xy, _4910.zw);
                                                        if (_4911 < 0.0)
                                                        {
                                                            _4101 = texture(tex8, vec3(_4108, _4912));
                                                            break;
                                                        }
                                                        _4101 = texture(tex9, vec4(vec3(_4108, _4911), _4912));
                                                        break;
                                                    } while(false);
                                                    _3916++;
                                                    _3915 += _4101;
                                                    continue;
                                                }
                                                _3914++;
                                                continue;
                                            }
                                            _3912 = _3915 * 0.111111111938953399658203125;
                                            break;
                                        }
                                        if (_4782 >= 3)
                                        {
                                            _3913 = _4782 <= 5;
                                        }
                                        else
                                        {
                                            _3913 = false;
                                        }
                                        if (_3913)
                                        {
                                            int _3995 = 3 + (2 * (_4782 - 3));
                                            vec2 _4134 = (_4780 / vec2(_4781)) + vec2(0.5);
                                            vec2 _4135 = floor(_4134);
                                            vec2 _4136 = _4134 - _4135;
                                            vec2 _4139 = (_4135 - vec2(0.5)) * _4781;
                                            float _4140 = _4136.x;
                                            if (_3995 == 3)
                                            {
                                                float _4255 = 2.0 * _4140;
                                                float _4256 = 3.0 - _4255;
                                                float _4257 = 1.0 + _4255;
                                                _4122 = vec4(_4256, _4257, 0.0, 0.0);
                                                _4123 = vec4(((2.0 - _4140) / _4256) - 1.0, (_4140 / _4257) + 1.0, 0.0, 0.0);
                                            }
                                            else
                                            {
                                                if (_3995 == 5)
                                                {
                                                    float _4240 = 3.0 * _4140;
                                                    float _4241 = 4.0 - _4240;
                                                    float _4242 = 1.0 + _4240;
                                                    _4122 = vec4(_4241, 7.0, _4242, 0.0);
                                                    _4123 = vec4(((3.0 - (2.0 * _4140)) / _4241) - 2.0, (3.0 + _4140) * 0.14285714924335479736328125, (_4140 / _4242) + 2.0, 0.0);
                                                }
                                                else
                                                {
                                                    float _4214 = 5.0 * _4140;
                                                    float _4215 = _4214 - 6.0;
                                                    float _4216 = 11.0 * _4140;
                                                    float _4217 = _4216 - 28.0;
                                                    float _4219 = (-17.0) - _4216;
                                                    float _4221 = (-1.0) - _4214;
                                                    _4122 = vec4(_4215, _4217, _4219, _4221);
                                                    float _4223 = 4.0 * _4140;
                                                    _4123 = vec4(((_4223 - 5.0) / _4215) - 3.0, ((_4223 - 16.0) / _4217) - 1.0, (((-5.0) - (7.0 * _4140)) / _4219) + 1.0, ((-_4140) / _4221) + 3.0);
                                                }
                                            }
                                            float _4142 = _4136.y;
                                            if (_3995 == 3)
                                            {
                                                float _4312 = 2.0 * _4142;
                                                float _4313 = 3.0 - _4312;
                                                float _4314 = 1.0 + _4312;
                                                _4124 = vec4(_4313, _4314, 0.0, 0.0);
                                                _4125 = vec4(((2.0 - _4142) / _4313) - 1.0, (_4142 / _4314) + 1.0, 0.0, 0.0);
                                            }
                                            else
                                            {
                                                if (_3995 == 5)
                                                {
                                                    float _4297 = 3.0 * _4142;
                                                    float _4298 = 4.0 - _4297;
                                                    float _4299 = 1.0 + _4297;
                                                    _4124 = vec4(_4298, 7.0, _4299, 0.0);
                                                    _4125 = vec4(((3.0 - (2.0 * _4142)) / _4298) - 2.0, (3.0 + _4142) * 0.14285714924335479736328125, (_4142 / _4299) + 2.0, 0.0);
                                                }
                                                else
                                                {
                                                    float _4271 = 5.0 * _4142;
                                                    float _4272 = _4271 - 6.0;
                                                    float _4273 = 11.0 * _4142;
                                                    float _4274 = _4273 - 28.0;
                                                    float _4276 = (-17.0) - _4273;
                                                    float _4278 = (-1.0) - _4271;
                                                    _4124 = vec4(_4272, _4274, _4276, _4278);
                                                    float _4280 = 4.0 * _4142;
                                                    _4125 = vec4(((_4280 - 5.0) / _4272) - 3.0, ((_4280 - 16.0) / _4274) - 1.0, (((-5.0) - (7.0 * _4142)) / _4276) + 1.0, ((-_4142) / _4278) + 3.0);
                                                }
                                            }
                                            int _4145 = (_3995 / 2) + 1;
                                            int _4126 = 0;
                                            float _4127 = 0.0;
                                            for (;;)
                                            {
                                                if (!(_4126 < 4))
                                                {
                                                    break;
                                                }
                                                if (_4126 >= _4145)
                                                {
                                                    break;
                                                }
                                                int _4128 = 0;
                                                for (;;)
                                                {
                                                    if (!(_4128 < 4))
                                                    {
                                                        break;
                                                    }
                                                    if (_4128 >= _4145)
                                                    {
                                                        break;
                                                    }
                                                    int _4170 = _4128;
                                                    do
                                                    {
                                                        vec2 _4331 = clamp(_4139 + (vec2(_4123[_4170], _4125[_4126]) * _4781), _4910.xy, _4910.zw);
                                                        if (_4911 < 0.0)
                                                        {
                                                            _4324 = texture(tex8, vec3(_4331, _4912));
                                                            break;
                                                        }
                                                        _4324 = texture(tex9, vec4(vec3(_4331, _4911), _4912));
                                                        break;
                                                    } while(false);
                                                    _4128++;
                                                    _4127 += ((_4122[_4170] * _4124[_4126]) * _4324);
                                                    continue;
                                                }
                                                _4126++;
                                                continue;
                                            }
                                            _3912 = _4127 / (dot(_4122, vec4(1.0)) * dot(_4124, vec4(1.0)));
                                            break;
                                        }
                                        if (_4782 == 6)
                                        {
                                            int _4005 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                            float _4006 = _4783 * _4781;
                                            float _4350 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                            int _4345 = 0;
                                            float _4346 = 0.0;
                                            float _4351 = float(_4005);
                                            for (;;)
                                            {
                                                if (!(_4345 < 32))
                                                {
                                                    break;
                                                }
                                                if (_4345 >= _4005)
                                                {
                                                    break;
                                                }
                                                float _4372 = (float(_4345) * 2.3999631404876708984375) + _4350;
                                                do
                                                {
                                                    vec2 _4405 = clamp(_4780 + (vec2(cos(_4372), sin(_4372)) * (sqrt((float(_4345) + 0.5) / _4351) * _4006)), _4910.xy, _4910.zw);
                                                    if (_4911 < 0.0)
                                                    {
                                                        _4398 = texture(tex8, vec3(_4405, _4912));
                                                        break;
                                                    }
                                                    _4398 = texture(tex9, vec4(vec3(_4405, _4911), _4912));
                                                    break;
                                                } while(false);
                                                _4345++;
                                                _4346 += _4398;
                                                continue;
                                            }
                                            _3912 = _4346 / _4351;
                                            break;
                                        }
                                        do
                                        {
                                            vec2 _4427 = clamp(_4780, _4910.xy, _4910.zw);
                                            if (_4911 < 0.0)
                                            {
                                                _4420 = texture(tex8, vec3(_4427, _4912));
                                                break;
                                            }
                                            _4420 = texture(tex9, vec4(vec3(_4427, _4911), _4912));
                                            break;
                                        } while(false);
                                        _3912 = _4420;
                                        break;
                                    } while(false);
                                    _3895 = _3912;
                                    break;
                                } while(false);
                                _2634 = mix(_3348, _3895, _2632);
                            }
                            else
                            {
                                _2634 = _3348;
                            }
                            _2629 = mix(1.0, _2634, _4853.y);
                            break;
                        } while(false);
                        if (n < _459)
                        {
                            _4441 = false;
                            do
                            {
                                if (DeferredShadows_1.gCascadePcf.z < 0.5)
                                {
                                    _4443 = true;
                                }
                                else
                                {
                                    _4443 = (int(_4853.x + 0.5) - 1) != 16;
                                }
                                if (_4443)
                                {
                                    _4441 = true;
                                    _4442 = vec3(1.0);
                                    break;
                                }
                                int _4469 = int(DeferredShadows_1.gCascadeParams.x + 0.5);
                                int _4444 = 0;
                                for (;;)
                                {
                                    if (!(_4444 < 4))
                                    {
                                        break;
                                    }
                                    if (_4444 >= _4469)
                                    {
                                        break;
                                    }
                                    if (DeferredShadows_1.gCascadeParams.w > 0.5)
                                    {
                                        _4504 = length(_2539 - DeferredShadows_1.gCascadeCenter.data[_4444].xyz);
                                    }
                                    else
                                    {
                                        _4504 = _2539.z;
                                    }
                                    if (_4504 <= DeferredShadows_1.gCascadeSplit[_4444])
                                    {
                                        _4441 = true;
                                        _4442 = _2018[_4444];
                                        break;
                                    }
                                    _4444++;
                                    continue;
                                }
                                if (_4441)
                                {
                                    break;
                                }
                                _4441 = true;
                                _4442 = vec3(1.0);
                                break;
                            } while(false);
                            vec3 _2034 = _4847.xyz * _4442;
                            vec4 _4952 = _4847;
                            _4952.x = _2034.x;
                            _4952.y = _2034.y;
                            _4952.z = _2034.z;
                            _4847 = _4952;
                        }
                        visibility = _2629;
                    }
                    else
                    {
                        visibility = 1.0;
                    }
                    do
                    {
                        int _4532 = int(_4847.w);
                        if (_4532 == 3)
                        {
                            _4526 = -_4848.xyz;
                            _4524 = _10;
                            _4525 = 1.0;
                            _4527 = _4847.xyz;
                        }
                        else
                        {
                            vec3 _4538 = _4846.xyz - _2539;
                            float _4540 = max(length(_4538), 9.9999999747524270787835121154785e-07);
                            if (_4540 >= _4846.w)
                            {
                                break;
                            }
                            vec3 _4546 = _4538 / vec3(_4540);
                            float _4547 = _4540 / _4846.w;
                            float _4552 = clamp(1.0 - (((_4547 * _4547) * _4547) * _4547), 0.0, 1.0);
                            float _4564 = (_4552 * _4552) / max((_4849.x + (_4849.y * _4540)) + ((_4849.z * _4540) * _4540), 9.9999999747524270787835121154785e-07);
                            if (_4532 == 2)
                            {
                                float _4652 = dot(-_4546, _4848.xyz);
                                if (_4652 <= _4850.y)
                                {
                                    break;
                                }
                                if (_4652 < _4850.x)
                                {
                                    _4525 = _4564 * pow(max((_4652 - _4850.y) / max(_4850.x - _4850.y, 9.9999999747524270787835121154785e-07), 0.0), _4848.w);
                                }
                                else
                                {
                                    _4525 = _4564;
                                }
                                _4524 = _10;
                                _4526 = _4847.xyz;
                            }
                            else
                            {
                                if (_4532 == 4)
                                {
                                    vec3 _4571 = -_4538;
                                    float _4574 = dot(_4571, _4848.xyz);
                                    if (_4574 <= _4849.w)
                                    {
                                        break;
                                    }
                                    float _4586 = sqrt(_4849.w * 0.5);
                                    if (_4586 > 0.0)
                                    {
                                        _4524 = smoothstep(_4849.w, _4849.w + _4586, _4574);
                                    }
                                    else
                                    {
                                        _4524 = 1.0;
                                    }
                                    float _4599 = (dot(_4571, _4851.xyz) * _4852.w) - (_4574 * _4852.z);
                                    if (_4599 >= _4850.x)
                                    {
                                        break;
                                    }
                                    vec2 _4614 = (vec2(dot(_4571, cross(_4848.xyz, _4851.xyz) * _4851.w), dot(_4538, _4851.xyz)) / vec2(_4574)) * _4852.x;
                                    if (dot(_4614, _4614) >= 1.0)
                                    {
                                        break;
                                    }
                                    if (_4852.y >= 0.0)
                                    {
                                        _4525 = 0.89999997615814208984375;
                                        _4526 = _4847.xyz * textureLod(tex15, vec2((((_4614.x * 0.5) + 0.5) + _4852.y) * 0.5, (_4614.y * 0.5) + 0.5), 0.0).xyz;
                                    }
                                    else
                                    {
                                        _4525 = 0.5;
                                        _4526 = _4847.xyz;
                                    }
                                    float _4639 = _4525;
                                    float _4644 = _4524;
                                    _4524 = max(_10, _4848.w);
                                    _4525 = _4564 * (_4644 * smoothstep(0.0, _4850.y, _4850.x - _4599));
                                    _4526 *= (1.0 - smoothstep(_4639, 1.0, length(_4614)));
                                }
                                else
                                {
                                    _4524 = _10;
                                    _4525 = _4564;
                                    _4526 = _4847.xyz;
                                }
                            }
                            vec3 _4672 = _4526;
                            _4526 = _4546;
                            _4527 = _4672;
                        }
                        float _4679 = _4525 * visibility;
                        float _4681 = dot(_2374, _4526);
                        float _4686 = (_4681 + _4524) / (1.0 + _4524);
                        if (_4686 <= 0.0)
                        {
                            break;
                        }
                        diffuse += ((_4527 * _4686) * _4679);
                        if (_4681 <= 0.0)
                        {
                            break;
                        }
                        specular += ((_4527 * pow(max(dot(_2374, normalize(_4526 + _384)), 0.0), power)) * _4679);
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
        vec3 _4715 = abs(_487);
        vec3 _4717 = _4715 * vec3(0.077399380505084991455078125);
        vec3 _4722 = pow((_4715 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _4710;
        if (_4715.x <= 0.040449999272823333740234375)
        {
            _4710 = _4717.x;
        }
        else
        {
            _4710 = _4722.x;
        }
        float _4711;
        if (_4715.y <= 0.040449999272823333740234375)
        {
            _4711 = _4717.y;
        }
        else
        {
            _4711 = _4722.y;
        }
        float _4712;
        if (_4715.z <= 0.040449999272823333740234375)
        {
            _4712 = _4717.z;
        }
        else
        {
            _4712 = _4722.z;
        }
        rhi_FragColor = vec4((lit * fog) + ((vec3(ivec3(sign(_487))) * vec3(_4710, _4711, _4712)) * (1.0 - fog)), fog);
        break;
    } while(false);
}

