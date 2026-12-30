#version 330
// Сгенерировано tools/shaders/build_shaders.py из DeferredLight.slang (PSInteriorShadow), не править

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

layout(std140) uniform InteriorShadow
{
    vec4 gInteriorPoint;
    vec4 gInteriorToSun;
    vec4 gInteriorShadow;
} InteriorShadow_1;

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

uniform sampler2DArrayShadow tex9;
uniform sampler2DShadow tex8;

layout(location = 0) out vec4 rhi_FragColor;

void main()
{
    bool _1577 = false;
    vec4 _3244 = vec4(0.0);
    vec4 _3246 = InteriorShadow_1.gInteriorShadow;
    int s = 0;
    float lit = 0.0;
    float side;
    vec3 offset;
    float _1380;
    bool _1384;
    float _1385;
    float _1535;
    bool _1536;
    float _1565;
    bool _1578;
    bool _1580;
    float _1581;
    float _1673;
    bool _1692;
    int _1693;
    float _1694;
    float _1779;
    bool _1780;
    float _1824;
    bool _1825;
    float _1854;
    bool _1895;
    int _1896;
    float _1897;
    float _1982;
    bool _1983;
    float _2027;
    bool _2028;
    float _2057;
    float _2099;
    float _2116;
    bool _2117;
    float _2217;
    float _2239;
    float _2261;
    float _2283;
    float _2305;
    vec4 _2326;
    vec4 _2327;
    vec4 _2328;
    vec4 _2329;
    float _2528;
    float _2602;
    float _2624;
    float _2646;
    float _2663;
    bool _2664;
    float _2764;
    float _2786;
    float _2808;
    float _2830;
    float _2852;
    vec4 _2873;
    vec4 _2874;
    vec4 _2875;
    vec4 _2876;
    float _3075;
    float _3149;
    float _3171;
    vec2 _3193;
    float _3194;
    int _3195;
    float _3196;
    float _3197;
    vec2 _3220;
    float _3221;
    int _3222;
    float _3223;
    float _3224;
    vec4 _3252;
    float _3253;
    float _3254;
    vec4 _3273;
    float _3274;
    float _3275;
    for (;;)
    {
        if (!(s < 4))
        {
            break;
        }
        if ((s & 1) != 0)
        {
            side = 1.5;
        }
        else
        {
            side = -1.5;
        }
        if (s < 2)
        {
            offset = vec3(side, 0.0, 0.0);
        }
        else
        {
            offset = vec3(0.0, 0.0, side);
        }
        vec3 _97 = InteriorShadow_1.gInteriorPoint.xyz + offset;
        do
        {
            int _1393 = int(_3246.x + 0.5) - 1;
            if (_3246.y <= 0.0)
            {
                _1380 = 1.0;
                break;
            }
            float _1383 = 0.0;
            if (_1393 == 16)
            {
                _1577 = false;
                do
                {
                    int _1589 = int(DeferredShadows_1.gCascadeParams.x + 0.5);
                    _1383 = 0.0;
                    int _1579 = 0;
                    for (;;)
                    {
                        bool _1597_ladder_break = false;
                        do
                        {
                            if (!(_1579 < 4))
                            {
                                _1597_ladder_break = true;
                                break;
                            }
                            if (_1579 >= _1589)
                            {
                                _1597_ladder_break = true;
                                break;
                            }
                            if (DeferredShadows_1.gCascadeParams.w > 0.5)
                            {
                                _1673 = length(_97 - DeferredShadows_1.gCascadeCenter.data[_1579].xyz);
                            }
                            else
                            {
                                _1673 = _97.z;
                            }
                            if (_1673 > DeferredShadows_1.gCascadeSplit[_1579])
                            {
                                _1580 = true;
                            }
                            else
                            {
                                int _1701 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                do
                                {
                                    if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                    {
                                        _1780 = true;
                                    }
                                    else
                                    {
                                        _1780 = DeferredShadows_1.gCascadeTexel[_1579] <= 0.0;
                                    }
                                    if (_1780)
                                    {
                                        _1779 = 1.0;
                                        break;
                                    }
                                    _1779 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_1579]);
                                    break;
                                } while(false);
                                if (_1701 >= 3)
                                {
                                    _1692 = _1701 <= 5;
                                }
                                else
                                {
                                    _1692 = false;
                                }
                                if (_1692)
                                {
                                    _1693 = clamp(int(floor((((float(3 + (2 * (_1701 - 3))) * _1779) - 1.0) * 0.5) + 0.5)), 1, _1701 + (-2)) + 2;
                                    _1694 = 1.0;
                                }
                                else
                                {
                                    _1693 = _1701;
                                    _1694 = _1779;
                                }
                                do
                                {
                                    if (_1693 == 1)
                                    {
                                        _1824 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                        break;
                                    }
                                    if (_1693 == 2)
                                    {
                                        _1825 = true;
                                    }
                                    else
                                    {
                                        _1825 = _1693 == 6;
                                    }
                                    if (_1825)
                                    {
                                        _1824 = DeferredShadows_1.gCascadePcf.y;
                                        break;
                                    }
                                    if (_1693 >= 3)
                                    {
                                        _1825 = _1693 <= 5;
                                    }
                                    else
                                    {
                                        _1825 = false;
                                    }
                                    if (_1825)
                                    {
                                        _1824 = float(_1693 - 3) + 1.5;
                                        break;
                                    }
                                    _1824 = 0.0;
                                    break;
                                } while(false);
                                float _1717 = _1694;
                                float _1718 = _1824 * _1717;
                                if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                {
                                    _1854 = max(1.0, _1718);
                                }
                                else
                                {
                                    _1854 = 1.0;
                                }
                                vec3 _1726 = _97 + (InteriorShadow_1.gInteriorToSun.xyz * ((_3246.z * _1854) * DeferredShadows_1.gCascadeTexel[_1579]));
                                int _1868 = _1579 * 4;
                                vec3 _1894 = (((DeferredShadows_1.gCascadeMatrix.data[_1868].xyz * _1726.x) + (DeferredShadows_1.gCascadeMatrix.data[_1868 + 1].xyz * _1726.y)) + (DeferredShadows_1.gCascadeMatrix.data[_1868 + 2].xyz * _1726.z)) + DeferredShadows_1.gCascadeMatrix.data[_1868 + 3].xyz;
                                float _1732 = (_1718 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                float _1733 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                float _1735 = 1.0 - _1733;
                                float _1738 = _1894.z;
                                _3252 = vec4(_1733, _1733, _1735, _1735);
                                _3253 = float(_1579);
                                _3254 = _1738;
                                _3193 = _1894.xy;
                                _3194 = DeferredShadows_1.gCascadeParams.z * _1694;
                                _3195 = _1693;
                                _3196 = DeferredShadows_1.gCascadePcf.y;
                                if (_1738 >= 1.0)
                                {
                                    _1694 = 1.0;
                                }
                                else
                                {
                                    _1694 = -1.0;
                                }
                                _3197 = _1694;
                                float _1756 = _1894.x;
                                if (_1756 < _1732)
                                {
                                    _1692 = true;
                                }
                                else
                                {
                                    _1692 = _1894.y < _1732;
                                }
                                if (_1692)
                                {
                                    _1692 = true;
                                }
                                else
                                {
                                    _1692 = _1756 > (1.0 - _1732);
                                }
                                if (_1692)
                                {
                                    _1692 = true;
                                }
                                else
                                {
                                    _1692 = _1894.y > (1.0 - _1732);
                                }
                                _1580 = !(!_1692);
                            }
                            if (_1580)
                            {
                                break;
                            }
                            _3273 = _3252;
                            _3274 = _3253;
                            _3275 = _3254;
                            _3220 = _3193;
                            _3221 = _3194;
                            _3222 = _3195;
                            _3223 = _3196;
                            _3224 = _3197;
                            if (_1579 > 0)
                            {
                                _1581 = DeferredShadows_1.gCascadeSplit[_1579 - 1];
                            }
                            else
                            {
                                _1581 = DeferredShadows_1.gCascadePcf.w;
                            }
                            float _1638 = (DeferredShadows_1.gCascadeSplit[_1579] - _1581) * DeferredShadows_1.gCascadeParams.y;
                            if (_1638 > 0.0)
                            {
                                _1581 = clamp((_1673 - (DeferredShadows_1.gCascadeSplit[_1579] - _1638)) / _1638, 0.0, 1.0);
                            }
                            else
                            {
                                _1581 = 0.0;
                            }
                            _1383 = _1581;
                            if (_1581 > 0.0)
                            {
                                if ((_1579 + 1) >= _1589)
                                {
                                    _3224 = 1.0;
                                }
                                else
                                {
                                    int _1655 = _1579 + 1;
                                    int _1904 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                    do
                                    {
                                        if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                        {
                                            _1983 = true;
                                        }
                                        else
                                        {
                                            _1983 = DeferredShadows_1.gCascadeTexel[_1655] <= 0.0;
                                        }
                                        if (_1983)
                                        {
                                            _1982 = 1.0;
                                            break;
                                        }
                                        _1982 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_1655]);
                                        break;
                                    } while(false);
                                    if (_1904 >= 3)
                                    {
                                        _1895 = _1904 <= 5;
                                    }
                                    else
                                    {
                                        _1895 = false;
                                    }
                                    if (_1895)
                                    {
                                        _1896 = clamp(int(floor((((float(3 + (2 * (_1904 - 3))) * _1982) - 1.0) * 0.5) + 0.5)), 1, _1904 + (-2)) + 2;
                                        _1897 = 1.0;
                                    }
                                    else
                                    {
                                        _1896 = _1904;
                                        _1897 = _1982;
                                    }
                                    do
                                    {
                                        if (_1896 == 1)
                                        {
                                            _2027 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                            break;
                                        }
                                        if (_1896 == 2)
                                        {
                                            _2028 = true;
                                        }
                                        else
                                        {
                                            _2028 = _1896 == 6;
                                        }
                                        if (_2028)
                                        {
                                            _2027 = DeferredShadows_1.gCascadePcf.y;
                                            break;
                                        }
                                        if (_1896 >= 3)
                                        {
                                            _2028 = _1896 <= 5;
                                        }
                                        else
                                        {
                                            _2028 = false;
                                        }
                                        if (_2028)
                                        {
                                            _2027 = float(_1896 - 3) + 1.5;
                                            break;
                                        }
                                        _2027 = 0.0;
                                        break;
                                    } while(false);
                                    float _1920 = _1897;
                                    float _1921 = _2027 * _1920;
                                    if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                    {
                                        _2057 = max(1.0, _1921);
                                    }
                                    else
                                    {
                                        _2057 = 1.0;
                                    }
                                    vec3 _1929 = _97 + (InteriorShadow_1.gInteriorToSun.xyz * ((_3246.z * _2057) * DeferredShadows_1.gCascadeTexel[_1655]));
                                    int _2071 = _1655 * 4;
                                    vec3 _2097 = (((DeferredShadows_1.gCascadeMatrix.data[_2071].xyz * _1929.x) + (DeferredShadows_1.gCascadeMatrix.data[_2071 + 1].xyz * _1929.y)) + (DeferredShadows_1.gCascadeMatrix.data[_2071 + 2].xyz * _1929.z)) + DeferredShadows_1.gCascadeMatrix.data[_2071 + 3].xyz;
                                    float _1935 = (_1921 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                    float _1936 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                    float _1938 = 1.0 - _1936;
                                    float _1941 = _2097.z;
                                    _3273 = vec4(_1936, _1936, _1938, _1938);
                                    _3274 = float(_1655);
                                    _3275 = _1941;
                                    _3220 = _2097.xy;
                                    _3221 = DeferredShadows_1.gCascadeParams.z * _1897;
                                    _3222 = _1896;
                                    _3223 = DeferredShadows_1.gCascadePcf.y;
                                    if (_1941 >= 1.0)
                                    {
                                        _1897 = 1.0;
                                    }
                                    else
                                    {
                                        _1897 = -1.0;
                                    }
                                    _3224 = _1897;
                                    float _1959 = _2097.x;
                                    if (_1959 < _1935)
                                    {
                                        _1895 = true;
                                    }
                                    else
                                    {
                                        _1895 = _2097.y < _1935;
                                    }
                                    if (_1895)
                                    {
                                        _1895 = true;
                                    }
                                    else
                                    {
                                        _1895 = _1959 > (1.0 - _1935);
                                    }
                                    if (_1895)
                                    {
                                        _1895 = true;
                                    }
                                    else
                                    {
                                        _1895 = _2097.y > (1.0 - _1935);
                                    }
                                    if (!(!_1895))
                                    {
                                        _1383 = 0.0;
                                    }
                                }
                            }
                            _1577 = true;
                            _1578 = true;
                            _1597_ladder_break = true;
                            break;
                        } while(false);
                        if (_1597_ladder_break)
                        {
                            break;
                        }
                        _1579++;
                        continue;
                    }
                    if (_1577)
                    {
                        break;
                    }
                    _1577 = true;
                    _1578 = false;
                    break;
                } while(false);
                if (!_1578)
                {
                    _1380 = 1.0;
                    break;
                }
            }
            else
            {
                if (_1393 < 0)
                {
                    _1384 = true;
                }
                else
                {
                    _1384 = _1393 >= 16;
                }
                if (_1384)
                {
                    _1380 = 1.0;
                    break;
                }
                int _1412 = int(DeferredShadows_1.gShadowParams.y + 0.5);
                do
                {
                    if (_1412 == 1)
                    {
                        _1535 = DeferredShadows_1.gShadowParams.z * 0.5;
                        break;
                    }
                    if (_1412 == 2)
                    {
                        _1536 = true;
                    }
                    else
                    {
                        _1536 = _1412 == 6;
                    }
                    if (_1536)
                    {
                        _1535 = DeferredShadows_1.gShadowParams.z;
                        break;
                    }
                    if (_1412 >= 3)
                    {
                        _1536 = _1412 <= 5;
                    }
                    else
                    {
                        _1536 = false;
                    }
                    if (_1536)
                    {
                        _1535 = float(_1412 - 3) + 1.5;
                        break;
                    }
                    _1535 = 0.0;
                    break;
                } while(false);
                if (DeferredShadows_1.gShadowFilter.y > 0.5)
                {
                    _1565 = max(1.0, _1535);
                }
                else
                {
                    _1565 = 1.0;
                }
                vec3 _1425 = _97 + (InteriorShadow_1.gInteriorToSun.xyz * ((_3246.z * _1565) * length(_3244.xyz - _97)));
                int _1426 = _1393 * 4;
                vec4 _1448 = (((DeferredShadows_1.gShadowMatrix.data[_1426] * _1425.x) + (DeferredShadows_1.gShadowMatrix.data[_1426 + 1] * _1425.y)) + (DeferredShadows_1.gShadowMatrix.data[_1426 + 2] * _1425.z)) + DeferredShadows_1.gShadowMatrix.data[_1426 + 3];
                float _1449 = _1448.w;
                if (_1449 <= 0.0)
                {
                    _1380 = 1.0;
                    break;
                }
                vec3 _1455 = _1448.xyz / vec3(_1449);
                float _1460 = _1455.z;
                if (_1460 >= 1.0)
                {
                    _1384 = true;
                }
                else
                {
                    _1384 = _1455.x < DeferredShadows_1.gShadowRect.data[_1393].x;
                }
                if (_1384)
                {
                    _1384 = true;
                }
                else
                {
                    _1384 = _1455.y < DeferredShadows_1.gShadowRect.data[_1393].y;
                }
                if (_1384)
                {
                    _1384 = true;
                }
                else
                {
                    _1384 = _1455.x > DeferredShadows_1.gShadowRect.data[_1393].z;
                }
                if (_1384)
                {
                    _1384 = true;
                }
                else
                {
                    _1384 = _1455.y > DeferredShadows_1.gShadowRect.data[_1393].w;
                }
                if (_1384)
                {
                    _1380 = 1.0;
                    break;
                }
                float _1494 = DeferredShadows_1.gShadowParams.x * 0.5;
                vec4 _1502 = vec4(DeferredShadows_1.gShadowRect.data[_1393].xy + vec2(_1494), DeferredShadows_1.gShadowRect.data[_1393].zw - vec2(_1494));
                _3252 = _1502;
                _3253 = -1.0;
                _3254 = _1460;
                vec2 _1505 = _1455.xy;
                _3193 = _1505;
                _3194 = DeferredShadows_1.gShadowParams.x;
                _3195 = _1412;
                _3196 = DeferredShadows_1.gShadowParams.z;
                _3197 = -1.0;
                _3273 = _1502;
                _3274 = -1.0;
                _3275 = _1460;
                _3220 = _1505;
                _3221 = DeferredShadows_1.gShadowParams.x;
                _3222 = _1412;
                _3223 = DeferredShadows_1.gShadowParams.z;
                _3224 = -1.0;
            }
            do
            {
                if (_3197 >= 0.0)
                {
                    _2099 = _3197;
                    break;
                }
                do
                {
                    if (_3195 == 1)
                    {
                        float _2126 = _3196 * _3194;
                        float _2127 = _2126 * 0.5;
                        float _2128 = _2126 * (-0.5);
                        do
                        {
                            vec2 _2224 = clamp(_3193 + vec2(_2128), _3252.xy, _3252.zw);
                            if (_3253 < 0.0)
                            {
                                _2217 = texture(tex8, vec3(_2224, _3254));
                                break;
                            }
                            _2217 = texture(tex9, vec4(vec3(_2224, _3253), _3254));
                            break;
                        } while(false);
                        do
                        {
                            vec2 _2246 = clamp(_3193 + vec2(_2127, _2128), _3252.xy, _3252.zw);
                            if (_3253 < 0.0)
                            {
                                _2239 = texture(tex8, vec3(_2246, _3254));
                                break;
                            }
                            _2239 = texture(tex9, vec4(vec3(_2246, _3253), _3254));
                            break;
                        } while(false);
                        do
                        {
                            vec2 _2268 = clamp(_3193 + vec2(_2128, _2127), _3252.xy, _3252.zw);
                            if (_3253 < 0.0)
                            {
                                _2261 = texture(tex8, vec3(_2268, _3254));
                                break;
                            }
                            _2261 = texture(tex9, vec4(vec3(_2268, _3253), _3254));
                            break;
                        } while(false);
                        do
                        {
                            vec2 _2290 = clamp(_3193 + vec2(_2127), _3252.xy, _3252.zw);
                            if (_3253 < 0.0)
                            {
                                _2283 = texture(tex8, vec3(_2290, _3254));
                                break;
                            }
                            _2283 = texture(tex9, vec4(vec3(_2290, _3253), _3254));
                            break;
                        } while(false);
                        _2116 = (((_2217 + _2239) + _2261) + _2283) * 0.25;
                        break;
                    }
                    if (_3195 == 2)
                    {
                        int _2118 = -1;
                        float _2119 = 0.0;
                        for (;;)
                        {
                            if (!(_2118 <= 1))
                            {
                                break;
                            }
                            int _2120 = -1;
                            for (;;)
                            {
                                if (!(_2120 <= 1))
                                {
                                    break;
                                }
                                do
                                {
                                    vec2 _2312 = clamp(_3193 + (vec2(float(_2120), float(_2118)) * (_3196 * _3194)), _3252.xy, _3252.zw);
                                    if (_3253 < 0.0)
                                    {
                                        _2305 = texture(tex8, vec3(_2312, _3254));
                                        break;
                                    }
                                    _2305 = texture(tex9, vec4(vec3(_2312, _3253), _3254));
                                    break;
                                } while(false);
                                _2120++;
                                _2119 += _2305;
                                continue;
                            }
                            _2118++;
                            continue;
                        }
                        _2116 = _2119 * 0.111111111938953399658203125;
                        break;
                    }
                    if (_3195 >= 3)
                    {
                        _2117 = _3195 <= 5;
                    }
                    else
                    {
                        _2117 = false;
                    }
                    if (_2117)
                    {
                        int _2199 = 3 + (2 * (_3195 - 3));
                        vec2 _2338 = (_3193 / vec2(_3194)) + vec2(0.5);
                        vec2 _2339 = floor(_2338);
                        vec2 _2340 = _2338 - _2339;
                        vec2 _2343 = (_2339 - vec2(0.5)) * _3194;
                        float _2344 = _2340.x;
                        if (_2199 == 3)
                        {
                            float _2459 = 2.0 * _2344;
                            float _2460 = 3.0 - _2459;
                            float _2461 = 1.0 + _2459;
                            _2326 = vec4(_2460, _2461, 0.0, 0.0);
                            _2327 = vec4(((2.0 - _2344) / _2460) - 1.0, (_2344 / _2461) + 1.0, 0.0, 0.0);
                        }
                        else
                        {
                            if (_2199 == 5)
                            {
                                float _2444 = 3.0 * _2344;
                                float _2445 = 4.0 - _2444;
                                float _2446 = 1.0 + _2444;
                                _2326 = vec4(_2445, 7.0, _2446, 0.0);
                                _2327 = vec4(((3.0 - (2.0 * _2344)) / _2445) - 2.0, (3.0 + _2344) * 0.14285714924335479736328125, (_2344 / _2446) + 2.0, 0.0);
                            }
                            else
                            {
                                float _2418 = 5.0 * _2344;
                                float _2419 = _2418 - 6.0;
                                float _2420 = 11.0 * _2344;
                                float _2421 = _2420 - 28.0;
                                float _2423 = (-17.0) - _2420;
                                float _2425 = (-1.0) - _2418;
                                _2326 = vec4(_2419, _2421, _2423, _2425);
                                float _2427 = 4.0 * _2344;
                                _2327 = vec4(((_2427 - 5.0) / _2419) - 3.0, ((_2427 - 16.0) / _2421) - 1.0, (((-5.0) - (7.0 * _2344)) / _2423) + 1.0, ((-_2344) / _2425) + 3.0);
                            }
                        }
                        float _2346 = _2340.y;
                        if (_2199 == 3)
                        {
                            float _2516 = 2.0 * _2346;
                            float _2517 = 3.0 - _2516;
                            float _2518 = 1.0 + _2516;
                            _2328 = vec4(_2517, _2518, 0.0, 0.0);
                            _2329 = vec4(((2.0 - _2346) / _2517) - 1.0, (_2346 / _2518) + 1.0, 0.0, 0.0);
                        }
                        else
                        {
                            if (_2199 == 5)
                            {
                                float _2501 = 3.0 * _2346;
                                float _2502 = 4.0 - _2501;
                                float _2503 = 1.0 + _2501;
                                _2328 = vec4(_2502, 7.0, _2503, 0.0);
                                _2329 = vec4(((3.0 - (2.0 * _2346)) / _2502) - 2.0, (3.0 + _2346) * 0.14285714924335479736328125, (_2346 / _2503) + 2.0, 0.0);
                            }
                            else
                            {
                                float _2475 = 5.0 * _2346;
                                float _2476 = _2475 - 6.0;
                                float _2477 = 11.0 * _2346;
                                float _2478 = _2477 - 28.0;
                                float _2480 = (-17.0) - _2477;
                                float _2482 = (-1.0) - _2475;
                                _2328 = vec4(_2476, _2478, _2480, _2482);
                                float _2484 = 4.0 * _2346;
                                _2329 = vec4(((_2484 - 5.0) / _2476) - 3.0, ((_2484 - 16.0) / _2478) - 1.0, (((-5.0) - (7.0 * _2346)) / _2480) + 1.0, ((-_2346) / _2482) + 3.0);
                            }
                        }
                        int _2349 = (_2199 / 2) + 1;
                        int _2330 = 0;
                        float _2331 = 0.0;
                        for (;;)
                        {
                            if (!(_2330 < 4))
                            {
                                break;
                            }
                            if (_2330 >= _2349)
                            {
                                break;
                            }
                            int _2332 = 0;
                            for (;;)
                            {
                                if (!(_2332 < 4))
                                {
                                    break;
                                }
                                if (_2332 >= _2349)
                                {
                                    break;
                                }
                                int _2374 = _2332;
                                do
                                {
                                    vec2 _2535 = clamp(_2343 + (vec2(_2327[_2374], _2329[_2330]) * _3194), _3252.xy, _3252.zw);
                                    if (_3253 < 0.0)
                                    {
                                        _2528 = texture(tex8, vec3(_2535, _3254));
                                        break;
                                    }
                                    _2528 = texture(tex9, vec4(vec3(_2535, _3253), _3254));
                                    break;
                                } while(false);
                                _2332++;
                                _2331 += ((_2326[_2374] * _2328[_2330]) * _2528);
                                continue;
                            }
                            _2330++;
                            continue;
                        }
                        _2116 = _2331 / (dot(_2326, vec4(1.0)) * dot(_2328, vec4(1.0)));
                        break;
                    }
                    if (_3195 == 6)
                    {
                        int _2209 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                        float _2210 = _3196 * _3194;
                        float _2554 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                        int _2549 = 0;
                        float _2550 = 0.0;
                        float _2555 = float(_2209);
                        for (;;)
                        {
                            if (!(_2549 < 32))
                            {
                                break;
                            }
                            if (_2549 >= _2209)
                            {
                                break;
                            }
                            float _2576 = (float(_2549) * 2.3999631404876708984375) + _2554;
                            do
                            {
                                vec2 _2609 = clamp(_3193 + (vec2(cos(_2576), sin(_2576)) * (sqrt((float(_2549) + 0.5) / _2555) * _2210)), _3252.xy, _3252.zw);
                                if (_3253 < 0.0)
                                {
                                    _2602 = texture(tex8, vec3(_2609, _3254));
                                    break;
                                }
                                _2602 = texture(tex9, vec4(vec3(_2609, _3253), _3254));
                                break;
                            } while(false);
                            _2549++;
                            _2550 += _2602;
                            continue;
                        }
                        _2116 = _2550 / _2555;
                        break;
                    }
                    do
                    {
                        vec2 _2631 = clamp(_3193, _3252.xy, _3252.zw);
                        if (_3253 < 0.0)
                        {
                            _2624 = texture(tex8, vec3(_2631, _3254));
                            break;
                        }
                        _2624 = texture(tex9, vec4(vec3(_2631, _3253), _3254));
                        break;
                    } while(false);
                    _2116 = _2624;
                    break;
                } while(false);
                _2099 = _2116;
                break;
            } while(false);
            if (_1383 > 0.0)
            {
                do
                {
                    if (_3224 >= 0.0)
                    {
                        _2646 = _3224;
                        break;
                    }
                    do
                    {
                        if (_3222 == 1)
                        {
                            float _2673 = _3223 * _3221;
                            float _2674 = _2673 * 0.5;
                            float _2675 = _2673 * (-0.5);
                            do
                            {
                                vec2 _2771 = clamp(_3220 + vec2(_2675), _3273.xy, _3273.zw);
                                if (_3274 < 0.0)
                                {
                                    _2764 = texture(tex8, vec3(_2771, _3275));
                                    break;
                                }
                                _2764 = texture(tex9, vec4(vec3(_2771, _3274), _3275));
                                break;
                            } while(false);
                            do
                            {
                                vec2 _2793 = clamp(_3220 + vec2(_2674, _2675), _3273.xy, _3273.zw);
                                if (_3274 < 0.0)
                                {
                                    _2786 = texture(tex8, vec3(_2793, _3275));
                                    break;
                                }
                                _2786 = texture(tex9, vec4(vec3(_2793, _3274), _3275));
                                break;
                            } while(false);
                            do
                            {
                                vec2 _2815 = clamp(_3220 + vec2(_2675, _2674), _3273.xy, _3273.zw);
                                if (_3274 < 0.0)
                                {
                                    _2808 = texture(tex8, vec3(_2815, _3275));
                                    break;
                                }
                                _2808 = texture(tex9, vec4(vec3(_2815, _3274), _3275));
                                break;
                            } while(false);
                            do
                            {
                                vec2 _2837 = clamp(_3220 + vec2(_2674), _3273.xy, _3273.zw);
                                if (_3274 < 0.0)
                                {
                                    _2830 = texture(tex8, vec3(_2837, _3275));
                                    break;
                                }
                                _2830 = texture(tex9, vec4(vec3(_2837, _3274), _3275));
                                break;
                            } while(false);
                            _2663 = (((_2764 + _2786) + _2808) + _2830) * 0.25;
                            break;
                        }
                        if (_3222 == 2)
                        {
                            int _2665 = -1;
                            float _2666 = 0.0;
                            for (;;)
                            {
                                if (!(_2665 <= 1))
                                {
                                    break;
                                }
                                int _2667 = -1;
                                for (;;)
                                {
                                    if (!(_2667 <= 1))
                                    {
                                        break;
                                    }
                                    do
                                    {
                                        vec2 _2859 = clamp(_3220 + (vec2(float(_2667), float(_2665)) * (_3223 * _3221)), _3273.xy, _3273.zw);
                                        if (_3274 < 0.0)
                                        {
                                            _2852 = texture(tex8, vec3(_2859, _3275));
                                            break;
                                        }
                                        _2852 = texture(tex9, vec4(vec3(_2859, _3274), _3275));
                                        break;
                                    } while(false);
                                    _2667++;
                                    _2666 += _2852;
                                    continue;
                                }
                                _2665++;
                                continue;
                            }
                            _2663 = _2666 * 0.111111111938953399658203125;
                            break;
                        }
                        if (_3222 >= 3)
                        {
                            _2664 = _3222 <= 5;
                        }
                        else
                        {
                            _2664 = false;
                        }
                        if (_2664)
                        {
                            int _2746 = 3 + (2 * (_3222 - 3));
                            vec2 _2885 = (_3220 / vec2(_3221)) + vec2(0.5);
                            vec2 _2886 = floor(_2885);
                            vec2 _2887 = _2885 - _2886;
                            vec2 _2890 = (_2886 - vec2(0.5)) * _3221;
                            float _2891 = _2887.x;
                            if (_2746 == 3)
                            {
                                float _3006 = 2.0 * _2891;
                                float _3007 = 3.0 - _3006;
                                float _3008 = 1.0 + _3006;
                                _2873 = vec4(_3007, _3008, 0.0, 0.0);
                                _2874 = vec4(((2.0 - _2891) / _3007) - 1.0, (_2891 / _3008) + 1.0, 0.0, 0.0);
                            }
                            else
                            {
                                if (_2746 == 5)
                                {
                                    float _2991 = 3.0 * _2891;
                                    float _2992 = 4.0 - _2991;
                                    float _2993 = 1.0 + _2991;
                                    _2873 = vec4(_2992, 7.0, _2993, 0.0);
                                    _2874 = vec4(((3.0 - (2.0 * _2891)) / _2992) - 2.0, (3.0 + _2891) * 0.14285714924335479736328125, (_2891 / _2993) + 2.0, 0.0);
                                }
                                else
                                {
                                    float _2965 = 5.0 * _2891;
                                    float _2966 = _2965 - 6.0;
                                    float _2967 = 11.0 * _2891;
                                    float _2968 = _2967 - 28.0;
                                    float _2970 = (-17.0) - _2967;
                                    float _2972 = (-1.0) - _2965;
                                    _2873 = vec4(_2966, _2968, _2970, _2972);
                                    float _2974 = 4.0 * _2891;
                                    _2874 = vec4(((_2974 - 5.0) / _2966) - 3.0, ((_2974 - 16.0) / _2968) - 1.0, (((-5.0) - (7.0 * _2891)) / _2970) + 1.0, ((-_2891) / _2972) + 3.0);
                                }
                            }
                            float _2893 = _2887.y;
                            if (_2746 == 3)
                            {
                                float _3063 = 2.0 * _2893;
                                float _3064 = 3.0 - _3063;
                                float _3065 = 1.0 + _3063;
                                _2875 = vec4(_3064, _3065, 0.0, 0.0);
                                _2876 = vec4(((2.0 - _2893) / _3064) - 1.0, (_2893 / _3065) + 1.0, 0.0, 0.0);
                            }
                            else
                            {
                                if (_2746 == 5)
                                {
                                    float _3048 = 3.0 * _2893;
                                    float _3049 = 4.0 - _3048;
                                    float _3050 = 1.0 + _3048;
                                    _2875 = vec4(_3049, 7.0, _3050, 0.0);
                                    _2876 = vec4(((3.0 - (2.0 * _2893)) / _3049) - 2.0, (3.0 + _2893) * 0.14285714924335479736328125, (_2893 / _3050) + 2.0, 0.0);
                                }
                                else
                                {
                                    float _3022 = 5.0 * _2893;
                                    float _3023 = _3022 - 6.0;
                                    float _3024 = 11.0 * _2893;
                                    float _3025 = _3024 - 28.0;
                                    float _3027 = (-17.0) - _3024;
                                    float _3029 = (-1.0) - _3022;
                                    _2875 = vec4(_3023, _3025, _3027, _3029);
                                    float _3031 = 4.0 * _2893;
                                    _2876 = vec4(((_3031 - 5.0) / _3023) - 3.0, ((_3031 - 16.0) / _3025) - 1.0, (((-5.0) - (7.0 * _2893)) / _3027) + 1.0, ((-_2893) / _3029) + 3.0);
                                }
                            }
                            int _2896 = (_2746 / 2) + 1;
                            int _2877 = 0;
                            float _2878 = 0.0;
                            for (;;)
                            {
                                if (!(_2877 < 4))
                                {
                                    break;
                                }
                                if (_2877 >= _2896)
                                {
                                    break;
                                }
                                int _2879 = 0;
                                for (;;)
                                {
                                    if (!(_2879 < 4))
                                    {
                                        break;
                                    }
                                    if (_2879 >= _2896)
                                    {
                                        break;
                                    }
                                    int _2921 = _2879;
                                    do
                                    {
                                        vec2 _3082 = clamp(_2890 + (vec2(_2874[_2921], _2876[_2877]) * _3221), _3273.xy, _3273.zw);
                                        if (_3274 < 0.0)
                                        {
                                            _3075 = texture(tex8, vec3(_3082, _3275));
                                            break;
                                        }
                                        _3075 = texture(tex9, vec4(vec3(_3082, _3274), _3275));
                                        break;
                                    } while(false);
                                    _2879++;
                                    _2878 += ((_2873[_2921] * _2875[_2877]) * _3075);
                                    continue;
                                }
                                _2877++;
                                continue;
                            }
                            _2663 = _2878 / (dot(_2873, vec4(1.0)) * dot(_2875, vec4(1.0)));
                            break;
                        }
                        if (_3222 == 6)
                        {
                            int _2756 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                            float _2757 = _3223 * _3221;
                            float _3101 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                            int _3096 = 0;
                            float _3097 = 0.0;
                            float _3102 = float(_2756);
                            for (;;)
                            {
                                if (!(_3096 < 32))
                                {
                                    break;
                                }
                                if (_3096 >= _2756)
                                {
                                    break;
                                }
                                float _3123 = (float(_3096) * 2.3999631404876708984375) + _3101;
                                do
                                {
                                    vec2 _3156 = clamp(_3220 + (vec2(cos(_3123), sin(_3123)) * (sqrt((float(_3096) + 0.5) / _3102) * _2757)), _3273.xy, _3273.zw);
                                    if (_3274 < 0.0)
                                    {
                                        _3149 = texture(tex8, vec3(_3156, _3275));
                                        break;
                                    }
                                    _3149 = texture(tex9, vec4(vec3(_3156, _3274), _3275));
                                    break;
                                } while(false);
                                _3096++;
                                _3097 += _3149;
                                continue;
                            }
                            _2663 = _3097 / _3102;
                            break;
                        }
                        do
                        {
                            vec2 _3178 = clamp(_3220, _3273.xy, _3273.zw);
                            if (_3274 < 0.0)
                            {
                                _3171 = texture(tex8, vec3(_3178, _3275));
                                break;
                            }
                            _3171 = texture(tex9, vec4(vec3(_3178, _3274), _3275));
                            break;
                        } while(false);
                        _2663 = _3171;
                        break;
                    } while(false);
                    _2646 = _2663;
                    break;
                } while(false);
                _1385 = mix(_2099, _2646, _1383);
            }
            else
            {
                _1385 = _2099;
            }
            _1380 = mix(1.0, _1385, _3246.y);
            break;
        } while(false);
        s++;
        lit += (0.25 * _1380);
        continue;
    }
    rhi_FragColor = vec4(lit, lit, lit, InteriorShadow_1.gInteriorPoint.w);
}

