#version 330
// Сгенерировано tools/shaders/build_shaders.py из DeferredReflect.slang (PSSsrTrace), не править

struct _Array_std140_vector_float_4_4
{
    vec4 data[4];
};

struct _Array_std140_vector_float_4_3
{
    vec4 data[3];
};

struct SsrSource_std140
{
    _Array_std140_vector_float_4_3 worldToView;
    vec4 projection;
    vec4 viewport;
    vec4 target;
    vec4 params;
    vec4 fade;
};

layout(std140) uniform DeferredReflect
{
    vec4 gProjection;
    vec4 gDepthParams;
    vec4 gViewport;
    vec4 gTargetSize;
    _Array_std140_vector_float_4_4 gViewToWorld;
    vec4 gProbe;
    vec4 gBoxMin;
    vec4 gBoxMax;
    vec4 gFarProbe;
    vec4 gPaint;
    vec4 gWet;
    vec4 gPuddle;
    vec4 gStretch;
    SsrSource_std140 gSsr;
    vec4 gSsrBlur;
} DeferredReflect_1;

uniform sampler2D tex1;
uniform sampler2D tex0;
uniform sampler2D tex3;
uniform sampler2D tex11;

layout(location = 0) out vec4 rhi_FragColor;
layout(location = 1) out vec4 rhi_FragColor1;

void main()
{
    bool _2636 = false;
    do
    {
        vec4 _3053 = vec4(0.0);
        vec4 _3054 = vec4(0.0);
        vec2 px = (floor(gl_FragCoord.xy) * DeferredReflect_1.gSsrBlur.z) + vec2(0.5);
        vec2 uv = px / DeferredReflect_1.gTargetSize.xy;
        vec4 sampled = texture(tex1, uv);
        int encoded = int(sampled.w + 0.5);
        if ((encoded & 3) != 1)
        {
            rhi_FragColor = _3053;
            rhi_FragColor1 = _3054;
            break;
        }
        vec4 sampled_1 = texture(tex0, uv);
        float _2983;
        float _2985;
        bool _2987;
        do
        {
            float _3014 = 0.0;
            float _3016 = 1.0;
            bool _3018 = false;
            if ((encoded & 3) != 1)
            {
                _2983 = _3014;
                _2985 = _3016;
                _2987 = _3018;
                break;
            }
            if ((encoded & 1024) != 0)
            {
                if (DeferredReflect_1.gWet.z <= 0.0)
                {
                    _2983 = _3014;
                    _2985 = _3016;
                    _2987 = _3018;
                    break;
                }
                bool _1614 = DeferredReflect_1.gPuddle.x > 0.5;
                float _1575;
                if (_1614)
                {
                    float _1617 = sampled.z;
                    float _1648;
                    do
                    {
                        if (_1617 >= 1.5)
                        {
                            _1648 = _1617 - 2.0;
                            break;
                        }
                        float _1649;
                        if (_1617 < 0.0)
                        {
                            _1649 = (-1.0) - _1617;
                        }
                        else
                        {
                            _1649 = _1617;
                        }
                        _1648 = _1649;
                        break;
                    } while(false);
                    _1575 = clamp(_1648, 0.0, 1.0);
                }
                else
                {
                    _1575 = 0.0;
                }
                _3014 = mix(clamp(sampled_1.w * DeferredReflect_1.gWet.x, 0.0, 1.0), DeferredReflect_1.gPuddle.w, _1575) * DeferredReflect_1.gWet.w;
                if (_1614)
                {
                    _1575 = mix(DeferredReflect_1.gPuddle.y, DeferredReflect_1.gPuddle.z, _1575);
                }
                else
                {
                    _1575 = sqrt(2.0 / (max(DeferredReflect_1.gWet.z, 0.0) + 2.0));
                }
                _3016 = _1575;
                _3018 = true;
            }
            else
            {
                bool _1574;
                if (DeferredReflect_1.gPaint.x > 0.0)
                {
                    _1574 = sampled.z >= 0.0;
                }
                else
                {
                    _1574 = false;
                }
                if (_1574)
                {
                    _3014 = sampled_1.w;
                    _3016 = DeferredReflect_1.gPaint.z;
                    _3018 = DeferredReflect_1.gPaint.y > 0.5;
                }
            }
            _2983 = _3014;
            _2985 = _3016;
            _2987 = _3018;
            break;
        } while(false);
        bool _12;
        if (_2983 <= 0.0)
        {
            _12 = true;
        }
        else
        {
            _12 = !_2987;
        }
        if (_12)
        {
            _12 = true;
        }
        else
        {
            if (!((encoded & 1024) != 0))
            {
                _12 = _2985 < 0.0599999986588954925537109375;
            }
            else
            {
                _12 = false;
            }
        }
        if (_12)
        {
            rhi_FragColor = _3053;
            rhi_FragColor1 = _3054;
            break;
        }
        vec4 sampled_2 = texture(tex3, uv);
        float _1680 = DeferredReflect_1.gDepthParams.y / (sampled_2.x - DeferredReflect_1.gDepthParams.x);
        vec2 _1694 = ((((uv * DeferredReflect_1.gTargetSize.xy) - DeferredReflect_1.gViewport.xy) * DeferredReflect_1.gViewport.zw) * 2.0) - vec2(1.0);
        _1694.y = -_1694.y;
        vec3 _1717 = vec3(((_1694.x - DeferredReflect_1.gProjection.z) * _1680) / DeferredReflect_1.gProjection.x, ((_1694.y - DeferredReflect_1.gProjection.w) * _1680) / DeferredReflect_1.gProjection.y, _1680);
        vec3 _1718;
        if (sampled.z >= 1.5)
        {
            float _1781 = sampled.x;
            float _1786 = (1.0 - abs(_1781)) - abs(sampled.y);
            vec3 _1776 = vec3(_1781, sampled.y, _1786);
            if (_1786 < 0.0)
            {
                float _1777;
                if (_1776.x >= 0.0)
                {
                    _1777 = 1.0;
                }
                else
                {
                    _1777 = -1.0;
                }
                float _1778;
                if (_1776.y >= 0.0)
                {
                    _1778 = 1.0;
                }
                else
                {
                    _1778 = -1.0;
                }
                vec2 _1810 = (vec2(1.0) - abs(_1776.yx)) * vec2(_1777, _1778);
                vec3 _3076 = _1776;
                _3076.x = _1810.x;
                _3076.y = _1810.y;
                _1776 = _3076;
            }
            _1718 = normalize(_1776.xzy);
        }
        else
        {
            vec2 _1738 = (sampled.xy * 2.0) - vec2(1.0);
            float _1739 = _1738.x;
            float _1744 = (1.0 - abs(_1739)) - abs(_1738.y);
            vec3 _1731 = vec3(_1739, _1738.y, _1744);
            if (_1744 < 0.0)
            {
                float _1732;
                if (_1731.x >= 0.0)
                {
                    _1732 = 1.0;
                }
                else
                {
                    _1732 = -1.0;
                }
                float _1733;
                if (_1731.y >= 0.0)
                {
                    _1733 = 1.0;
                }
                else
                {
                    _1733 = -1.0;
                }
                vec2 _1768 = (vec2(1.0) - abs(_1731.yx)) * vec2(_1732, _1733);
                vec3 _3072 = _1731;
                _3072.x = _1768.x;
                _3072.y = _1768.y;
                _1731 = _3072;
            }
            _1718 = normalize(_1731);
        }
        vec3 _495 = reflect(-normalize(-_1717), _1718);
        vec3 _1826 = _1717 + (_1718 * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_1717.z))));
        float _1833 = fract(52.98291778564453125 * fract(dot(floor(px), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
        vec2 _2865;
        float _2866;
        float _2867;
        float _2868;
        float _2869;
        do
        {
            vec2 _2901 = vec2(0.0);
            float _2902 = 0.0;
            float _2903 = 0.0;
            float _2904 = 0.0;
            float _2905 = 0.0;
            bool _1856;
            if (DeferredReflect_1.gSsr.target.w <= 0.0)
            {
                _1856 = true;
            }
            else
            {
                _1856 = _2985 >= DeferredReflect_1.gSsr.params.w;
            }
            if (_1856)
            {
                _1856 = true;
            }
            else
            {
                _1856 = _1826.z <= 0.0500000007450580596923828125;
            }
            if (_1856)
            {
                _2865 = _2901;
                _2866 = _2902;
                _2867 = _2903;
                _2868 = _2904;
                _2869 = _2905;
                break;
            }
            float _1911 = _495.z;
            float _1857;
            if (_1911 < 0.0)
            {
                _1857 = min(DeferredReflect_1.gSsr.params.z, (_1826.z - 0.0500000007450580596923828125) / (-_1911));
            }
            else
            {
                _1857 = DeferredReflect_1.gSsr.params.z;
            }
            if (_1857 <= 0.0)
            {
                _2865 = _2901;
                _2866 = _2902;
                _2867 = _2903;
                _2868 = _2904;
                _2869 = _2905;
                break;
            }
            vec3 _1928 = _1826 + (_495 * _1857);
            float _2217 = _1826.z;
            vec3 _2238 = vec3((((vec2(((_1826.x * DeferredReflect_1.gSsr.projection.x) / _2217) + DeferredReflect_1.gSsr.projection.z, -(((_1826.y * DeferredReflect_1.gSsr.projection.y) / _2217) + DeferredReflect_1.gSsr.projection.w)) * 0.5) + vec2(0.5)) / DeferredReflect_1.gSsr.viewport.zw) + DeferredReflect_1.gSsr.viewport.xy, 1.0 / _2217);
            float _2245 = _1928.z;
            vec3 _2266 = vec3((((vec2(((_1928.x * DeferredReflect_1.gSsr.projection.x) / _2245) + DeferredReflect_1.gSsr.projection.z, -(((_1928.y * DeferredReflect_1.gSsr.projection.y) / _2245) + DeferredReflect_1.gSsr.projection.w)) * 0.5) + vec2(0.5)) / DeferredReflect_1.gSsr.viewport.zw) + DeferredReflect_1.gSsr.viewport.xy, 1.0 / _2245);
            vec2 _1938 = (DeferredReflect_1.gSsr.viewport.xy + (vec2(1.0) / DeferredReflect_1.gSsr.viewport.zw)) - vec2(1.0);
            vec2 _1940 = _2238.xy;
            vec2 _1941 = _2266.xy - _1940;
            float _1942 = length(_1941);
            float _2270 = _1941.x;
            float _2267;
            if (_2270 > 0.0)
            {
                _2267 = min(1.0, (_1938.x - _2238.x) / _2270);
            }
            else
            {
                if (_2270 < 0.0)
                {
                    _2267 = min(1.0, (DeferredReflect_1.gSsr.viewport.x - _2238.x) / _2270);
                }
                else
                {
                    _2267 = 1.0;
                }
            }
            float _2289 = _1941.y;
            if (_2289 > 0.0)
            {
                _2267 = min(_2267, (_1938.y - _2238.y) / _2289);
            }
            else
            {
                if (_2289 < 0.0)
                {
                    _2267 = min(_2267, (DeferredReflect_1.gSsr.viewport.y - _2238.y) / _2289);
                }
            }
            float _2310 = max(_2267, 0.0);
            if ((_1942 * _2310) < 1.5)
            {
                _2865 = _2901;
                _2866 = _2902;
                _2867 = _2903;
                _2868 = _2904;
                _2869 = _2905;
                break;
            }
            int _1951 = clamp(int(DeferredReflect_1.gSsr.params.x), 1, 64);
            float _1860 = -1.0;
            _1856 = true;
            bool _1858 = false;
            float _1861 = _1826.z;
            float _1862 = 0.0;
            bool _1859 = true;
            float _1863 = 0.0;
            int _1864 = 0;
            int _1865 = 0;
            float _1953 = _2238.z;
            float _1958 = float(_1951);
            float _1962 = _2266.z - _1953;
            float _1866;
            float _1867;
            bool _1868;
            bool _1869;
            bool _1870;
            bool _1871;
            bool _1872;
            bool _1873;
            bool _1874;
            bool _1878;
            float _1879;
            float _1880;
            for (;;)
            {
                if (!(_1864 < 128))
                {
                    _1866 = -1.0;
                    break;
                }
                if (_1865 >= _1951)
                {
                    _1866 = -1.0;
                    break;
                }
                float _1981 = (((float(_1865) + 1.0) - _1833) / _1958) * _2310;
                float _1983 = 1.0 / mix(_1953, _2266.z, _1981);
                float _1986 = (_1860 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                if (_1856)
                {
                    _1868 = !_1858;
                }
                else
                {
                    _1868 = false;
                }
                if (_1868)
                {
                    _1869 = _1860 > 0.0;
                }
                else
                {
                    _1869 = false;
                }
                if (_1869)
                {
                    _1870 = _1861 < _1986;
                }
                else
                {
                    _1870 = false;
                }
                if (_1870)
                {
                    _1871 = _1986 < _1983;
                }
                else
                {
                    _1871 = false;
                }
                if (_1871)
                {
                    float _2016 = ((1.0 / _1986) - _1953) / _1962;
                    if (_2016 > _1862)
                    {
                        _1872 = _2016 < _1981;
                    }
                    else
                    {
                        _1872 = false;
                    }
                    if (_1872)
                    {
                        _1866 = _2016;
                        _1867 = _1986;
                    }
                    else
                    {
                        _1866 = _1981;
                        _1867 = _1983;
                    }
                }
                else
                {
                    _1872 = _1871;
                    _1866 = _1981;
                    _1867 = _1983;
                }
                if (!_1872)
                {
                    _1865++;
                }
                if ((_1866 * _1942) >= 1.5)
                {
                    vec2 _2040 = mix(_1940, _2266.xy, vec2(_1866));
                    float _2331 = DeferredReflect_1.gDepthParams.y / (texelFetch(tex3, ivec2(int(_2040.x), int(_2040.y)), 0).x - DeferredReflect_1.gDepthParams.x);
                    float _2043 = _1867 - _2331;
                    if (_2043 > 0.0)
                    {
                        _1873 = _1856;
                    }
                    else
                    {
                        _1873 = false;
                    }
                    if (_1873)
                    {
                        _1874 = _2043 < (DeferredReflect_1.gSsr.params.y + abs(_1867 - _1861));
                    }
                    else
                    {
                        _1874 = false;
                    }
                    if (_1874)
                    {
                        float _1875 = _1862;
                        float _1876 = _1866;
                        int _1877 = 0;
                        for (;;)
                        {
                            if (!(_1877 < 5))
                            {
                                break;
                            }
                            float _2074 = (_1875 + _1876) * 0.5;
                            vec2 _2078 = mix(_1940, _2266.xy, vec2(_2074));
                            if ((1.0 / mix(_1953, _2266.z, _2074)) > (DeferredReflect_1.gDepthParams.y / (texelFetch(tex3, ivec2(int(_2078.x), int(_2078.y)), 0).x - DeferredReflect_1.gDepthParams.x)))
                            {
                                _1879 = _1875;
                                _1880 = _2074;
                            }
                            else
                            {
                                _1879 = _2074;
                                _1880 = _1876;
                            }
                            _1875 = _1879;
                            _1876 = _1880;
                            _1877++;
                            continue;
                        }
                        float _2096 = 1.0 / mix(_1953, _2266.z, _1875);
                        float _2099 = 1.0 / mix(_1953, _2266.z, _1876);
                        vec2 _2104 = mix(_1940, _2266.xy, vec2(_1876));
                        if ((_2099 - (DeferredReflect_1.gDepthParams.y / (texelFetch(tex3, ivec2(int(_2104.x), int(_2104.y)), 0).x - DeferredReflect_1.gDepthParams.x))) <= (DeferredReflect_1.gSsr.params.y + abs(_2099 - _2096)))
                        {
                            vec2 _2377 = mix(_1940, _2266.xy, vec2(_1875)) - vec2(0.5);
                            vec2 _2378 = floor(_2377);
                            vec2 _2379 = _2377 - _2378;
                            vec2 _2381 = _2378 + vec2(0.5);
                            vec2 _2383 = _2378 + vec2(1.5, 0.5);
                            float _2385 = _2379.x;
                            vec2 _2387 = _2378 + vec2(0.5, 1.5);
                            vec2 _2389 = _2378 + vec2(1.5);
                            float _2114 = _2096 - mix(mix(DeferredReflect_1.gDepthParams.y / (texelFetch(tex3, ivec2(int(_2381.x), int(_2381.y)), 0).x - DeferredReflect_1.gDepthParams.x), DeferredReflect_1.gDepthParams.y / (texelFetch(tex3, ivec2(int(_2383.x), int(_2383.y)), 0).x - DeferredReflect_1.gDepthParams.x), _2385), mix(DeferredReflect_1.gDepthParams.y / (texelFetch(tex3, ivec2(int(_2387.x), int(_2387.y)), 0).x - DeferredReflect_1.gDepthParams.x), DeferredReflect_1.gDepthParams.y / (texelFetch(tex3, ivec2(int(_2389.x), int(_2389.y)), 0).x - DeferredReflect_1.gDepthParams.x), _2385), _2379.y);
                            vec2 _2481 = mix(_1940, _2266.xy, vec2(_1876)) - vec2(0.5);
                            vec2 _2482 = floor(_2481);
                            vec2 _2483 = _2481 - _2482;
                            vec2 _2485 = _2482 + vec2(0.5);
                            vec2 _2487 = _2482 + vec2(1.5, 0.5);
                            float _2489 = _2483.x;
                            vec2 _2491 = _2482 + vec2(0.5, 1.5);
                            vec2 _2493 = _2482 + vec2(1.5);
                            float _2119 = _2099 - mix(mix(DeferredReflect_1.gDepthParams.y / (texelFetch(tex3, ivec2(int(_2485.x), int(_2485.y)), 0).x - DeferredReflect_1.gDepthParams.x), DeferredReflect_1.gDepthParams.y / (texelFetch(tex3, ivec2(int(_2487.x), int(_2487.y)), 0).x - DeferredReflect_1.gDepthParams.x), _2489), mix(DeferredReflect_1.gDepthParams.y / (texelFetch(tex3, ivec2(int(_2491.x), int(_2491.y)), 0).x - DeferredReflect_1.gDepthParams.x), DeferredReflect_1.gDepthParams.y / (texelFetch(tex3, ivec2(int(_2493.x), int(_2493.y)), 0).x - DeferredReflect_1.gDepthParams.x), _2489), _2483.y);
                            if (_2119 > _2114)
                            {
                                _1860 = max(_1875 + ((_1876 - _1875) * clamp((-_2114) / (_2119 - _2114), -1.0, 2.0)), 0.0);
                            }
                            else
                            {
                                _1860 = _1876;
                            }
                            _1866 = _1860;
                            break;
                        }
                    }
                    bool _2139 = _2043 <= 0.0;
                    if (_1859)
                    {
                        _1878 = _2139;
                    }
                    else
                    {
                        _1878 = false;
                    }
                    _1859 = _1878;
                    _1860 = _2331;
                    _1856 = _2139;
                }
                if (_1859)
                {
                    _1863 = _1866;
                }
                _1858 = _1872;
                _1861 = _1867;
                _1862 = _1866;
                _1864++;
                continue;
            }
            if (_1866 < 0.0)
            {
                float _2588 = _1826.z;
                float _2589 = _1928.z - _2588;
                float _2582;
                if (abs(_2589) > 9.9999997473787516355514526367188e-05)
                {
                    _2582 = clamp(((1.0 / mix(_1953, _2266.z, _1863)) - _2588) / _2589, 0.0, 1.0);
                }
                else
                {
                    _2582 = _1863;
                }
                float _2599 = _2582 * _1857;
                _2905 = _2599;
                _2865 = _2901;
                _2866 = _2902;
                _2867 = _2903;
                _2868 = _2904;
                _2869 = _2599;
                break;
            }
            vec2 _2930 = mix(_1940, _2266.xy, vec2(_1866));
            float _2931 = 1.0 / mix(_1953, _2266.z, _1866);
            float _2606 = _1826.z;
            float _2607 = _1928.z - _2606;
            float _2600;
            if (abs(_2607) > 9.9999997473787516355514526367188e-05)
            {
                _2600 = clamp(((1.0 / mix(_1953, _2266.z, _1866)) - _2606) / _2607, 0.0, 1.0);
            }
            else
            {
                _2600 = _1866;
            }
            float _2617 = _2600 * _1857;
            float _2932 = _2617;
            float _2934 = _2617;
            vec2 _2185 = min(_2930 - DeferredReflect_1.gSsr.viewport.xy, _1938 - _2930) * DeferredReflect_1.gSsr.viewport.zw;
            if (DeferredReflect_1.gSsr.fade.x > 0.0)
            {
                _1867 = clamp(min(_2185.x, _2185.y) / DeferredReflect_1.gSsr.fade.x, 0.0, 1.0);
            }
            else
            {
                _1867 = 1.0;
            }
            _2865 = _2930;
            _2866 = _2931;
            _2867 = _2932;
            _2868 = ((_1867 * clamp((_1911 + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_2932 / DeferredReflect_1.gSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(DeferredReflect_1.gSsr.params.w * 0.60000002384185791015625, DeferredReflect_1.gSsr.params.w, _2985));
            _2869 = _2934;
            break;
        } while(false);
        vec4 _3080 = _3054;
        _3080.x = 1.0;
        _3080.z = sqrt(clamp(_2869 / DeferredReflect_1.gSsr.params.z, 0.0, 1.0));
        _3054 = _3080;
        if (_2868 > 0.0)
        {
            _2636 = false;
            vec3 _2637;
            do
            {
                float _2650 = 1.0 / ((DeferredReflect_1.gSsr.projection.y * 0.5) / (DeferredReflect_1.gSsr.viewport.w * max(_2866, 0.0500000007450580596923828125)));
                vec2 _2653 = _2865 / DeferredReflect_1.gSsr.target.xy;
                int _2638 = 0;
                float _2639 = 0.0;
                float _2640 = 1.0;
                vec3 _2641 = vec3(0.0);
                vec2 _2655 = _2865 - vec2(0.5);
                float _2792;
                for (;;)
                {
                    if (!(_2638 < 8))
                    {
                        break;
                    }
                    if (_2639 <= 0.0)
                    {
                        break;
                    }
                    float _2669 = _2639;
                    vec4 _2670 = textureLod(tex11, _2653, _2669);
                    float _2797 = (0.25 + (0.0500000007450580596923828125 * _2866)) + (exp2(_2669) * _2650);
                    float _2799 = abs(_2670.w - _2866);
                    if (_2799 < (2.0 * _2797))
                    {
                        _2792 = clamp(2.0 - (_2799 / _2797), 0.0, 1.0);
                    }
                    else
                    {
                        _2792 = 0.0;
                    }
                    float _2677 = _2640;
                    float _2678 = _2792 * _2677;
                    vec3 _2682 = _2641 + (_2670.xyz * _2678);
                    float _2684 = _2677 - _2678;
                    if (_2684 <= 0.001000000047497451305389404296875)
                    {
                        _2636 = true;
                        _2637 = _2682;
                        break;
                    }
                    _2638++;
                    _2639 -= 1.0;
                    _2640 = _2684;
                    _2641 = _2682;
                    continue;
                }
                if (_2636)
                {
                    break;
                }
                vec4 _2699 = textureLod(tex11, _2653, 0.0);
                vec4 _2642 = _2699;
                float _2814 = (0.25 + (0.0500000007450580596923828125 * _2866)) + _2650;
                float _2816 = abs(_2699.w - _2866);
                float _2809;
                if (_2816 < (2.0 * _2814))
                {
                    _2809 = clamp(2.0 - (_2816 / _2814), 0.0, 1.0);
                }
                else
                {
                    _2809 = 0.0;
                }
                if (_2809 < 1.0)
                {
                    vec2 _2705 = floor(_2655);
                    vec2 _2706 = _2655 - _2705;
                    int _2643 = 0;
                    vec3 _2645 = vec3(0.0);
                    float _2644 = 0.0;
                    float _2826;
                    for (;;)
                    {
                        if (!(_2643 < 4))
                        {
                            break;
                        }
                        int _2715 = _2643;
                        vec2 _2721 = vec2(float(_2715 & 1), float(_2715 >> 1));
                        vec2 _2724 = (_2705 + _2721) + vec2(0.5);
                        vec4 _2732 = texelFetch(tex11, ivec2(int(_2724.x), int(_2724.y)), 0);
                        vec2 _2736 = mix(vec2(1.0) - _2706, _2706, _2721);
                        float _2831 = (0.25 + (0.0500000007450580596923828125 * _2866)) + _2650;
                        float _2833 = abs(_2732.w - _2866);
                        if (_2833 < (2.0 * _2831))
                        {
                            _2826 = clamp(2.0 - (_2833 / _2831), 0.0, 1.0);
                        }
                        else
                        {
                            _2826 = 0.0;
                        }
                        float _2742 = (_2736.x * _2736.y) * _2826;
                        _2643++;
                        _2645 += (_2732.xyz * _2742);
                        _2644 += _2742;
                        continue;
                    }
                    if (_2644 > 0.001000000047497451305389404296875)
                    {
                        vec4 _2762 = _2642;
                        vec3 _2765 = mix(_2645 / vec3(_2644), _2762.xyz, vec3(_2809));
                        vec4 _3085 = _2762;
                        _3085.x = _2765.x;
                        _3085.y = _2765.y;
                        _3085.z = _2765.z;
                        _2642 = _3085;
                    }
                }
                _2636 = true;
                _2637 = _2641 + (_2642.xyz * _2640);
                break;
            } while(false);
            _3053 = vec4(_2637 * _2868, _2868);
            vec4 _3090 = _3054;
            _3090.y = clamp(_2867 / DeferredReflect_1.gSsr.params.z, 0.0, 1.0) * _2868;
            _3054 = _3090;
        }
        rhi_FragColor = _3053;
        rhi_FragColor1 = _3054;
        break;
    } while(false);
}

