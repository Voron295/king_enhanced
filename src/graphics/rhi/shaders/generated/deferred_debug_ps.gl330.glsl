#version 330
// Сгенерировано tools/shaders/build_shaders.py из DeferredDebug.slang (PSDebugView), не править

struct _Array_std140_vector_int_4_21
{
    ivec4 data[21];
};

struct _Array_std140_vector_float_4_16
{
    vec4 data[16];
};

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

layout(std140) uniform DeferredDebug
{
    vec4 gGrid;
    ivec4 gGridSize;
    vec4 gDepth;
    vec4 gViewport;
    vec4 gClusters;
    _Array_std140_vector_int_4_21 gTiles;
    vec4 gShadow;
    _Array_std140_vector_float_4_16 gShadowRect;
    _Array_std140_vector_float_4_16 gShadowRange;
    vec4 gProjection;
    vec4 gEnv;
    _Array_std140_vector_float_4_4 gViewToWorld;
    vec4 gPaint;
    vec4 gWet;
    vec4 gPuddle;
    vec4 gStretch;
    SsrSource_std140 gSsr;
    vec4 gSsrBlur;
} DeferredDebug_1;

uniform sampler2D tex0;
uniform sampler2D tex1;
uniform sampler2D tex4;
uniform samplerCube tex10;
uniform samplerCube tex14;
uniform sampler2D tex3;
uniform sampler2D tex11;
uniform sampler2D tex12;
uniform sampler2D tex13;
uniform sampler2DArray tex7;
uniform sampler2D tex6;
uniform usampler2D tex5;
uniform sampler2D tex2;

in vec2 vUv;
layout(location = 0) out vec4 rhi_FragColor;

void main()
{
    bool _8406 = false;
    bool _8199 = false;
    bool _6786 = false;
    bool _6579 = false;
    bool _4285 = false;
    do
    {
        vec2 cell = (vUv - DeferredDebug_1.gGrid.xy) / vec2(DeferredDebug_1.gGrid.z);
        float _53 = cell.x;
        int column = int(floor(_53));
        float _57 = cell.y;
        int row = int(floor(_57));
        int index = (row * DeferredDebug_1.gGridSize.x) + column;
        bool _7;
        if (_53 < 0.0)
        {
            _7 = true;
        }
        else
        {
            _7 = _57 < 0.0;
        }
        if (_7)
        {
            _7 = true;
        }
        else
        {
            _7 = column >= DeferredDebug_1.gGridSize.x;
        }
        if (_7)
        {
            _7 = true;
        }
        else
        {
            _7 = index >= DeferredDebug_1.gGridSize.y;
        }
        if (_7)
        {
            rhi_FragColor = vec4(0.0, 0.0, 0.0, 1.0);
            break;
        }
        vec2 uv = cell - vec2(float(column), float(row));
        vec3 _3780;
        do
        {
            vec4 _3786 = texture(tex0, uv);
            vec4 _3789 = texture(tex1, uv);
            int _3793 = int(_3789.w + 0.5);
            int _3794 = _3793 & 3;
            bool _3796 = (_3794 & 1) != 0;
            bool _3797 = _3794 == 2;
            if (DeferredDebug_1.gTiles.data[index].x == 0)
            {
                vec3 _4019 = clamp(_3786.xyz, vec3(0.0), vec3(1.0));
                vec3 _3987 = _4019 * 12.9200000762939453125;
                vec3 _3991 = (pow(_4019, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                float _3981;
                if (_4019.x <= 0.003130800090730190277099609375)
                {
                    _3981 = _3987.x;
                }
                else
                {
                    _3981 = _3991.x;
                }
                float _3982;
                if (_4019.y <= 0.003130800090730190277099609375)
                {
                    _3982 = _3987.y;
                }
                else
                {
                    _3982 = _3991.y;
                }
                float _3983;
                if (_4019.z <= 0.003130800090730190277099609375)
                {
                    _3983 = _3987.z;
                }
                else
                {
                    _3983 = _3991.z;
                }
                _3780 = vec3(_3981, _3982, _3983);
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 1)
            {
                _3780 = vec3(_3786.w);
                break;
            }
            vec3 _3781;
            if (DeferredDebug_1.gTiles.data[index].x == 2)
            {
                if (_3797)
                {
                    _3781 = vec3(0.0);
                }
                else
                {
                    vec3 _4023;
                    if (_3789.z >= 1.5)
                    {
                        float _4086 = _3789.x;
                        float _4091 = (1.0 - abs(_4086)) - abs(_3789.y);
                        vec3 _4081 = vec3(_4086, _3789.y, _4091);
                        if (_4091 < 0.0)
                        {
                            float _4082;
                            if (_4081.x >= 0.0)
                            {
                                _4082 = 1.0;
                            }
                            else
                            {
                                _4082 = -1.0;
                            }
                            float _4083;
                            if (_4081.y >= 0.0)
                            {
                                _4083 = 1.0;
                            }
                            else
                            {
                                _4083 = -1.0;
                            }
                            vec2 _4115 = (vec2(1.0) - abs(_4081.yx)) * vec2(_4082, _4083);
                            vec3 _9994 = _4081;
                            _9994.x = _4115.x;
                            _9994.y = _4115.y;
                            _4081 = _9994;
                        }
                        _4023 = normalize(_4081.xzy);
                    }
                    else
                    {
                        vec2 _4043 = (_3789.xy * 2.0) - vec2(1.0);
                        float _4044 = _4043.x;
                        float _4049 = (1.0 - abs(_4044)) - abs(_4043.y);
                        vec3 _4036 = vec3(_4044, _4043.y, _4049);
                        if (_4049 < 0.0)
                        {
                            float _4037;
                            if (_4036.x >= 0.0)
                            {
                                _4037 = 1.0;
                            }
                            else
                            {
                                _4037 = -1.0;
                            }
                            float _4038;
                            if (_4036.y >= 0.0)
                            {
                                _4038 = 1.0;
                            }
                            else
                            {
                                _4038 = -1.0;
                            }
                            vec2 _4073 = (vec2(1.0) - abs(_4036.yx)) * vec2(_4037, _4038);
                            vec3 _9990 = _4036;
                            _9990.x = _4073.x;
                            _9990.y = _4073.y;
                            _4036 = _9990;
                        }
                        _4023 = normalize(_4036);
                    }
                    _3781 = (_4023 * 0.5) + vec3(0.5);
                }
                _3780 = _3781;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 3)
            {
                if (_3797)
                {
                    _3781 = vec3(0.0);
                }
                else
                {
                    float _3823 = _3789.z;
                    float _4128;
                    do
                    {
                        if (_3823 >= 1.5)
                        {
                            _4128 = _3823 - 2.0;
                            break;
                        }
                        float _4129;
                        if (_3823 < 0.0)
                        {
                            _4129 = (-1.0) - _3823;
                        }
                        else
                        {
                            _4129 = _3823;
                        }
                        _4128 = _4129;
                        break;
                    } while(false);
                    _3781 = vec3(_4128);
                }
                _3780 = _3781;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 4)
            {
                if (_3797)
                {
                    _3780 = vec3(0.25, 0.5, 1.0);
                    break;
                }
                if (!_3796)
                {
                    _3780 = vec3(0.5);
                    break;
                }
                if (_3794 == 3)
                {
                    _3780 = vec3(0.100000001490116119384765625, 0.60000002384185791015625, 0.550000011920928955078125);
                    break;
                }
                if ((_3793 & 1024) != 0)
                {
                    _3780 = vec3(0.20000000298023223876953125, 0.4000000059604644775390625, 1.0);
                    break;
                }
                if (_3786.w > 0.0)
                {
                    _3781 = vec3(1.0, 0.85000002384185791015625, 0.100000001490116119384765625);
                }
                else
                {
                    _3781 = vec3(0.20000000298023223876953125, 0.800000011920928955078125, 0.20000000298023223876953125);
                }
                _3780 = _3781;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 5)
            {
                _3780 = texture(tex2, uv).xyz;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 6)
            {
                _3780 = vec3(texture(tex2, uv).w);
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 7)
            {
                _3780 = vec3(sqrt(clamp((DeferredDebug_1.gDepth.y / (texture(tex3, uv).x - DeferredDebug_1.gDepth.x)) / DeferredDebug_1.gDepth.z, 0.0, 1.0)));
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 8)
            {
                if (!_3796)
                {
                    _3780 = vec3(0.0);
                    break;
                }
                int _3894 = (_3793 >> 2) & 255;
                if (_3894 == 0)
                {
                    _3781 = vec3(0.300000011920928955078125);
                }
                else
                {
                    float _4163;
                    if ((_3894 & 1) != 0)
                    {
                        _4163 = 1.0;
                    }
                    else
                    {
                        _4163 = 0.60000002384185791015625;
                    }
                    _3781 = clamp(abs((fract(vec3(fract(float(_3894) * 0.61803400516510009765625)) + vec3(0.0, 0.666666686534881591796875, 0.3333333432674407958984375)) * 6.0) - vec3(3.0)) - vec3(1.0), vec3(0.0), vec3(1.0)) * _4163;
                }
                _3780 = _3781;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 11)
            {
                vec3 _4193;
                do
                {
                    if (_3797)
                    {
                        _4193 = vec3(0.0);
                        break;
                    }
                    vec4 _4205 = texture(tex3, uv);
                    vec2 _4221 = ((uv * DeferredDebug_1.gClusters.zw) - DeferredDebug_1.gViewport.xy) * DeferredDebug_1.gViewport.zw;
                    uint _4231 = texelFetch(tex5, ivec2((clamp(int(_4221.y * 9.0), 0, 8) * 16) + clamp(int(_4221.x * 16.0), 0, 15), clamp(int(floor(log(max(DeferredDebug_1.gDepth.y / (_4205.x - DeferredDebug_1.gDepth.x), 9.9999999747524270787835121154785e-07) / DeferredDebug_1.gClusters.y) * DeferredDebug_1.gClusters.x)), 0, 23)), 0).x & 4095u;
                    if (_4231 == 0u)
                    {
                        _4193 = vec3(0.0);
                        break;
                    }
                    if (_4231 >= 256u)
                    {
                        _4193 = vec3(1.0, 0.0, 1.0);
                        break;
                    }
                    float _4241 = clamp(float(_4231) * 0.03125, 0.0, 1.0);
                    vec3 _4194;
                    if (_4241 < 0.5)
                    {
                        _4194 = mix(vec3(0.0, 0.20000000298023223876953125, 1.0), vec3(0.0, 1.0, 0.20000000298023223876953125), vec3(_4241 * 2.0));
                    }
                    else
                    {
                        _4194 = mix(vec3(0.0, 1.0, 0.20000000298023223876953125), vec3(1.0, 0.0, 0.0), vec3((_4241 * 2.0) - 1.0));
                    }
                    _4193 = _4194;
                    break;
                } while(false);
                _3780 = _4193;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 12)
            {
                _4285 = false;
                vec3 _4286;
                do
                {
                    if (DeferredDebug_1.gShadow.x <= 0.0)
                    {
                        _4285 = true;
                        _4286 = vec3(0.100000001490116119384765625);
                        break;
                    }
                    float _4309 = DeferredDebug_1.gClusters.z / max(DeferredDebug_1.gClusters.w, 1.0);
                    vec2 _4287 = uv;
                    if (_4309 > 1.0)
                    {
                        vec2 _10000 = _4287;
                        _10000.x = ((uv.x - 0.5) * _4309) + 0.5;
                        _4287 = _10000;
                    }
                    else
                    {
                        vec2 _9998 = _4287;
                        _9998.y = ((uv.y - 0.5) / _4309) + 0.5;
                        _4287 = _9998;
                    }
                    bool _4288;
                    if (_4287.x < 0.0)
                    {
                        _4288 = true;
                    }
                    else
                    {
                        _4288 = _4287.y < 0.0;
                    }
                    if (_4288)
                    {
                        _4288 = true;
                    }
                    else
                    {
                        _4288 = _4287.x > 1.0;
                    }
                    if (_4288)
                    {
                        _4288 = true;
                    }
                    else
                    {
                        _4288 = _4287.y > 1.0;
                    }
                    if (_4288)
                    {
                        _4285 = true;
                        _4286 = vec3(0.0);
                        break;
                    }
                    vec2 _4353 = fract(_4287 * 4.0);
                    float _4364 = 6.0 / max(DeferredDebug_1.gGrid.z * min(DeferredDebug_1.gClusters.z, DeferredDebug_1.gClusters.w), 1.0);
                    if (_4353.x < _4364)
                    {
                        _4288 = true;
                    }
                    else
                    {
                        _4288 = _4353.y < _4364;
                    }
                    if (_4288)
                    {
                        _4285 = true;
                        _4286 = vec3(0.5);
                        break;
                    }
                    vec4 _4377 = texture(tex6, _4287);
                    float _4378 = _4377.x;
                    int _4289 = 0;
                    bool _4382 = _4378 >= 1.0;
                    bool _4290;
                    bool _4291;
                    for (;;)
                    {
                        if (!(_4289 < 16))
                        {
                            break;
                        }
                        if (_4289 >= int(DeferredDebug_1.gShadow.y))
                        {
                            break;
                        }
                        if (_4287.x >= DeferredDebug_1.gShadowRect.data[_4289].x)
                        {
                            _4288 = _4287.y >= DeferredDebug_1.gShadowRect.data[_4289].y;
                        }
                        else
                        {
                            _4288 = false;
                        }
                        if (_4288)
                        {
                            _4290 = _4287.x <= DeferredDebug_1.gShadowRect.data[_4289].z;
                        }
                        else
                        {
                            _4290 = false;
                        }
                        if (_4290)
                        {
                            _4291 = _4287.y <= DeferredDebug_1.gShadowRect.data[_4289].w;
                        }
                        else
                        {
                            _4291 = false;
                        }
                        if (_4291)
                        {
                            if (_4382)
                            {
                                _4285 = true;
                                _4286 = vec3(0.3499999940395355224609375, 0.0, 0.0);
                                break;
                            }
                            float _4443 = DeferredDebug_1.gShadowRange.data[_4289].y - DeferredDebug_1.gShadowRange.data[_4289].x;
                            _4285 = true;
                            _4286 = vec3(sqrt(clamp((((DeferredDebug_1.gShadowRange.data[_4289].x * DeferredDebug_1.gShadowRange.data[_4289].y) / (DeferredDebug_1.gShadowRange.data[_4289].y - (_4378 * _4443))) - DeferredDebug_1.gShadowRange.data[_4289].x) / max(_4443, 9.9999997473787516355514526367188e-05), 0.0, 1.0)));
                            break;
                        }
                        _4289++;
                        continue;
                    }
                    if (_4285)
                    {
                        break;
                    }
                    float _4292;
                    if (_4378 < 1.0)
                    {
                        _4292 = 0.20000000298023223876953125;
                    }
                    else
                    {
                        _4292 = 0.0;
                    }
                    _4285 = true;
                    _4286 = vec3(0.0, 0.0, 0.25) + vec3(_4292);
                    break;
                } while(false);
                _3780 = _4286;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 13)
            {
                vec3 _4483;
                do
                {
                    int _4494 = int(DeferredDebug_1.gShadow.w + 0.5);
                    vec2 _4563;
                    do
                    {
                        float _4575 = DeferredDebug_1.gClusters.z / max(DeferredDebug_1.gClusters.w, 1.0);
                        vec2 _4564 = uv;
                        if (_4575 > 1.0)
                        {
                            vec2 _10004 = _4564;
                            _10004.x = ((uv.x - 0.5) * _4575) + 0.5;
                            _4564 = _10004;
                        }
                        else
                        {
                            vec2 _10002 = _4564;
                            _10002.y = ((uv.y - 0.5) / _4575) + 0.5;
                            _4564 = _10002;
                        }
                        bool _4565;
                        if (_4564.x < 0.0)
                        {
                            _4565 = true;
                        }
                        else
                        {
                            _4565 = _4564.y < 0.0;
                        }
                        if (_4565)
                        {
                            _4565 = true;
                        }
                        else
                        {
                            _4565 = _4564.x > 1.0;
                        }
                        if (_4565)
                        {
                            _4565 = true;
                        }
                        else
                        {
                            _4565 = _4564.y > 1.0;
                        }
                        if (_4565)
                        {
                            _4563 = vec2(-1.0);
                            break;
                        }
                        _4563 = _4564;
                        break;
                    } while(false);
                    bool _4496 = _4494 <= 0;
                    bool _4484;
                    if (_4496)
                    {
                        _4484 = true;
                    }
                    else
                    {
                        _4484 = _4563.x < 0.0;
                    }
                    if (_4484)
                    {
                        float _4486;
                        if (_4496)
                        {
                            _4486 = 0.100000001490116119384765625;
                        }
                        else
                        {
                            _4486 = 0.0;
                        }
                        _4483 = vec3(_4486);
                        break;
                    }
                    vec2 _4510 = _4563 * 2.0;
                    int _4518 = (int(floor(_4510.y)) * 2) + int(floor(_4510.x));
                    vec2 _4519 = fract(_4510);
                    float _4531 = 4.0 / max(DeferredDebug_1.gGrid.z * min(DeferredDebug_1.gClusters.z, DeferredDebug_1.gClusters.w), 1.0);
                    if (_4519.x < _4531)
                    {
                        _4484 = true;
                    }
                    else
                    {
                        _4484 = _4519.y < _4531;
                    }
                    if (_4484)
                    {
                        _4483 = vec3(0.5);
                        break;
                    }
                    if (_4518 >= _4494)
                    {
                        _4483 = vec3(0.1500000059604644775390625);
                        break;
                    }
                    vec4 _4549 = texture(tex7, vec3(_4519, float(_4518)));
                    float _4551 = _4549.x;
                    vec3 _4485;
                    if (_4551 >= 1.0)
                    {
                        _4485 = vec3(0.3499999940395355224609375, 0.0, 0.0);
                    }
                    else
                    {
                        _4485 = vec3(sqrt(clamp(_4551, 0.0, 1.0)));
                    }
                    _4483 = _4485;
                    break;
                } while(false);
                _3780 = _4483;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 14)
            {
                vec3 _4629;
                do
                {
                    vec2 _4738;
                    do
                    {
                        float _4750 = DeferredDebug_1.gClusters.z / max(DeferredDebug_1.gClusters.w, 1.0);
                        vec2 _4739 = uv;
                        if (_4750 > 1.0)
                        {
                            vec2 _10008 = _4739;
                            _10008.x = ((uv.x - 0.5) * _4750) + 0.5;
                            _4739 = _10008;
                        }
                        else
                        {
                            vec2 _10006 = _4739;
                            _10006.y = ((uv.y - 0.5) / _4750) + 0.5;
                            _4739 = _10006;
                        }
                        bool _4740;
                        if (_4739.x < 0.0)
                        {
                            _4740 = true;
                        }
                        else
                        {
                            _4740 = _4739.y < 0.0;
                        }
                        if (_4740)
                        {
                            _4740 = true;
                        }
                        else
                        {
                            _4740 = _4739.x > 1.0;
                        }
                        if (_4740)
                        {
                            _4740 = true;
                        }
                        else
                        {
                            _4740 = _4739.y > 1.0;
                        }
                        if (_4740)
                        {
                            _4738 = vec2(-1.0);
                            break;
                        }
                        _4738 = _4739;
                        break;
                    } while(false);
                    bool _4630;
                    if (DeferredDebug_1.gEnv.x > 0.0)
                    {
                        if (true)
                        {
                            _4630 = true;
                        }
                        else
                        {
                            _4630 = DeferredDebug_1.gEnv.w > 0.0;
                        }
                    }
                    else
                    {
                        _4630 = false;
                    }
                    bool _4631;
                    if (!_4630)
                    {
                        _4631 = true;
                    }
                    else
                    {
                        _4631 = _4738.x < 0.0;
                    }
                    if (_4631)
                    {
                        float _4633;
                        if (!_4630)
                        {
                            _4633 = 0.100000001490116119384765625;
                        }
                        else
                        {
                            _4633 = 0.0;
                        }
                        _4629 = vec3(_4633);
                        break;
                    }
                    float _4670 = _4738.x * 4.0;
                    float _4673 = (_4738.y * 4.0) - 0.5;
                    int _4676 = int(floor(_4670));
                    int _4678 = int(floor(_4673));
                    int _4632;
                    if (_4678 == 1)
                    {
                        if (_4676 == 0)
                        {
                            _4632 = 1;
                        }
                        else
                        {
                            if (_4676 == 1)
                            {
                                _4632 = 4;
                            }
                            else
                            {
                                if (_4676 == 2)
                                {
                                    _4632 = 0;
                                }
                                else
                                {
                                    _4632 = 5;
                                }
                            }
                        }
                    }
                    else
                    {
                        bool _4681 = _4676 == 1;
                        if (_4681)
                        {
                            _4630 = _4678 == 0;
                        }
                        else
                        {
                            _4630 = false;
                        }
                        if (_4630)
                        {
                            _4632 = 2;
                        }
                        else
                        {
                            if (_4681)
                            {
                                _4630 = _4678 == 2;
                            }
                            else
                            {
                                _4630 = false;
                            }
                            if (_4630)
                            {
                                _4632 = 3;
                            }
                            else
                            {
                                _4632 = -1;
                            }
                        }
                    }
                    if (_4632 < 0)
                    {
                        _4630 = true;
                    }
                    else
                    {
                        _4630 = _4673 < 0.0;
                    }
                    if (_4630)
                    {
                        _4629 = vec3(0.0500000007450580596923828125);
                        break;
                    }
                    vec2 _4722 = fract(vec2(_4670, _4673));
                    vec3 _4800;
                    vec3 _4801;
                    vec3 _4802;
                    if (_4632 == 0)
                    {
                        _4800 = vec3(1.0, 0.0, 0.0);
                        _4801 = vec3(0.0, 0.0, -1.0);
                        _4802 = vec3(0.0, 1.0, 0.0);
                    }
                    else
                    {
                        if (_4632 == 1)
                        {
                            _4800 = vec3(-1.0, 0.0, 0.0);
                            _4801 = vec3(0.0, 0.0, 1.0);
                            _4802 = vec3(0.0, 1.0, 0.0);
                        }
                        else
                        {
                            if (_4632 == 2)
                            {
                                _4800 = vec3(0.0, 1.0, 0.0);
                                _4801 = vec3(1.0, 0.0, 0.0);
                                _4802 = vec3(0.0, 0.0, -1.0);
                            }
                            else
                            {
                                if (_4632 == 3)
                                {
                                    _4800 = vec3(0.0, -1.0, 0.0);
                                    _4801 = vec3(1.0, 0.0, 0.0);
                                    _4802 = vec3(0.0, 0.0, 1.0);
                                }
                                else
                                {
                                    if (_4632 == 5)
                                    {
                                        _4800 = vec3(0.0, 0.0, -1.0);
                                        _4801 = vec3(-1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        _4800 = vec3(0.0, 0.0, 1.0);
                                        _4801 = vec3(1.0, 0.0, 0.0);
                                    }
                                    _4802 = vec3(0.0, 1.0, 0.0);
                                }
                            }
                        }
                    }
                    vec3 _4833 = (_4800 + (_4801 * ((_4722.x * 2.0) - 1.0))) + (_4802 * (1.0 - (_4722.y * 2.0)));
                    vec4 _4843;
                    do
                    {
                        if (false)
                        {
                            _4843 = textureLod(tex14, _4833, DeferredDebug_1.gEnv.y);
                            break;
                        }
                        _4843 = textureLod(tex10, _4833, DeferredDebug_1.gEnv.y);
                        break;
                    } while(false);
                    vec3 _4860 = max(_4843.xyz, vec3(0.0)) * DeferredDebug_1.gGrid.w;
                    vec3 _4864;
                    do
                    {
                        float _4872 = max(_4860.x, max(_4860.y, _4860.z));
                        if (_4872 <= 1.0)
                        {
                            _4864 = _4860;
                            break;
                        }
                        _4864 = mix(_4860 / vec3(_4872), vec3(1.0), vec3(1.0 - (1.0 / ((0.5 * (_4872 - 1.0)) + 1.0))));
                        break;
                    } while(false);
                    vec3 _4925 = clamp(_4864, vec3(0.0), vec3(1.0));
                    vec3 _4893 = _4925 * 12.9200000762939453125;
                    vec3 _4897 = (pow(_4925, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _4887;
                    if (_4925.x <= 0.003130800090730190277099609375)
                    {
                        _4887 = _4893.x;
                    }
                    else
                    {
                        _4887 = _4897.x;
                    }
                    float _4888;
                    if (_4925.y <= 0.003130800090730190277099609375)
                    {
                        _4888 = _4893.y;
                    }
                    else
                    {
                        _4888 = _4897.y;
                    }
                    float _4889;
                    if (_4925.z <= 0.003130800090730190277099609375)
                    {
                        _4889 = _4893.z;
                    }
                    else
                    {
                        _4889 = _4897.z;
                    }
                    _4629 = vec3(_4887, _4888, _4889);
                    break;
                } while(false);
                _3780 = _4629;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 15)
            {
                vec3 _4927;
                do
                {
                    vec2 _4998;
                    do
                    {
                        float _5010 = DeferredDebug_1.gClusters.z / max(DeferredDebug_1.gClusters.w, 1.0);
                        vec2 _4999 = uv;
                        if (_5010 > 1.0)
                        {
                            vec2 _10012 = _4999;
                            _10012.x = ((uv.x - 0.5) * _5010) + 0.5;
                            _4999 = _10012;
                        }
                        else
                        {
                            vec2 _10010 = _4999;
                            _10010.y = ((uv.y - 0.5) / _5010) + 0.5;
                            _4999 = _10010;
                        }
                        bool _5000;
                        if (_4999.x < 0.0)
                        {
                            _5000 = true;
                        }
                        else
                        {
                            _5000 = _4999.y < 0.0;
                        }
                        if (_5000)
                        {
                            _5000 = true;
                        }
                        else
                        {
                            _5000 = _4999.x > 1.0;
                        }
                        if (_5000)
                        {
                            _5000 = true;
                        }
                        else
                        {
                            _5000 = _4999.y > 1.0;
                        }
                        if (_5000)
                        {
                            _4998 = vec2(-1.0);
                            break;
                        }
                        _4998 = _4999;
                        break;
                    } while(false);
                    bool _4928;
                    if (DeferredDebug_1.gEnv.x <= 0.0)
                    {
                        _4928 = true;
                    }
                    else
                    {
                        _4928 = _4998.x < 0.0;
                    }
                    if (_4928)
                    {
                        float _4929;
                        if (DeferredDebug_1.gEnv.x <= 0.0)
                        {
                            _4929 = 0.100000001490116119384765625;
                        }
                        else
                        {
                            _4929 = 0.0;
                        }
                        _4927 = vec3(_4929);
                        break;
                    }
                    vec2 _4960 = vec2((_4998.x * 2.0) - 1.0, 1.0 - (_4998.y * 2.0));
                    float _4961 = dot(_4960, _4960);
                    if (_4961 > 1.0)
                    {
                        _4927 = vec3(0.1500000059604644775390625);
                        break;
                    }
                    vec3 _4970 = reflect(vec3(0.0, 0.0, 1.0), vec3(_4960, -sqrt(1.0 - _4961)));
                    vec3 _5065 = vec3(normalize(((DeferredDebug_1.gViewToWorld.data[0].xyz * _4970.x) + (DeferredDebug_1.gViewToWorld.data[1].xyz * _4970.y)) + (DeferredDebug_1.gViewToWorld.data[2].xyz * _4970.z)).xzy);
                    vec4 _5075;
                    do
                    {
                        if (false)
                        {
                            _5075 = textureLod(tex14, _5065, DeferredDebug_1.gEnv.y);
                            break;
                        }
                        _5075 = textureLod(tex10, _5065, DeferredDebug_1.gEnv.y);
                        break;
                    } while(false);
                    vec3 _5092 = max(_5075.xyz, vec3(0.0)) * DeferredDebug_1.gGrid.w;
                    vec3 _5096;
                    do
                    {
                        float _5104 = max(_5092.x, max(_5092.y, _5092.z));
                        if (_5104 <= 1.0)
                        {
                            _5096 = _5092;
                            break;
                        }
                        _5096 = mix(_5092 / vec3(_5104), vec3(1.0), vec3(1.0 - (1.0 / ((0.5 * (_5104 - 1.0)) + 1.0))));
                        break;
                    } while(false);
                    vec3 _5157 = clamp(_5096, vec3(0.0), vec3(1.0));
                    vec3 _5125 = _5157 * 12.9200000762939453125;
                    vec3 _5129 = (pow(_5157, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _5119;
                    if (_5157.x <= 0.003130800090730190277099609375)
                    {
                        _5119 = _5125.x;
                    }
                    else
                    {
                        _5119 = _5129.x;
                    }
                    float _5120;
                    if (_5157.y <= 0.003130800090730190277099609375)
                    {
                        _5120 = _5125.y;
                    }
                    else
                    {
                        _5120 = _5129.y;
                    }
                    float _5121;
                    if (_5157.z <= 0.003130800090730190277099609375)
                    {
                        _5121 = _5125.z;
                    }
                    else
                    {
                        _5121 = _5129.z;
                    }
                    _4927 = vec3(_5119, _5120, _5121);
                    break;
                } while(false);
                _3780 = _4927;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 16)
            {
                vec3 _5159;
                do
                {
                    float _9904;
                    float _9905;
                    float _9906;
                    do
                    {
                        float _9935 = 0.0;
                        float _9936 = 0.0;
                        float _9937 = 1.0;
                        if ((_3793 & 3) != 1)
                        {
                            _9904 = _9935;
                            _9905 = _9936;
                            _9906 = _9937;
                            break;
                        }
                        if ((_3793 & 1024) != 0)
                        {
                            if (DeferredDebug_1.gWet.z <= 0.0)
                            {
                                _9904 = _9935;
                                _9905 = _9936;
                                _9906 = _9937;
                                break;
                            }
                            bool _5242 = DeferredDebug_1.gPuddle.x > 0.5;
                            float _5203;
                            if (_5242)
                            {
                                float _5245 = _3789.z;
                                float _5276;
                                do
                                {
                                    if (_5245 >= 1.5)
                                    {
                                        _5276 = _5245 - 2.0;
                                        break;
                                    }
                                    float _5277;
                                    if (_5245 < 0.0)
                                    {
                                        _5277 = (-1.0) - _5245;
                                    }
                                    else
                                    {
                                        _5277 = _5245;
                                    }
                                    _5276 = _5277;
                                    break;
                                } while(false);
                                _5203 = clamp(_5276, 0.0, 1.0);
                            }
                            else
                            {
                                _5203 = 0.0;
                            }
                            _9935 = mix(clamp(_3786.w * DeferredDebug_1.gWet.x, 0.0, 1.0), DeferredDebug_1.gPuddle.w, _5203) * DeferredDebug_1.gWet.w;
                            _9936 = DeferredDebug_1.gWet.y;
                            if (_5242)
                            {
                                _5203 = mix(DeferredDebug_1.gPuddle.y, DeferredDebug_1.gPuddle.z, _5203);
                            }
                            else
                            {
                                _5203 = sqrt(2.0 / (max(DeferredDebug_1.gWet.z, 0.0) + 2.0));
                            }
                            _9937 = _5203;
                        }
                        else
                        {
                            bool _5202;
                            if (DeferredDebug_1.gPaint.x > 0.0)
                            {
                                _5202 = _3789.z >= 0.0;
                            }
                            else
                            {
                                _5202 = false;
                            }
                            if (_5202)
                            {
                                _9935 = _3786.w;
                                _9936 = DeferredDebug_1.gPaint.x;
                                _9937 = DeferredDebug_1.gPaint.z;
                            }
                        }
                        _9904 = _9935;
                        _9905 = _9936;
                        _9906 = _9937;
                        break;
                    } while(false);
                    if (_9904 <= 0.0)
                    {
                        _5159 = vec3(0.0);
                        break;
                    }
                    vec3 _5302;
                    if (_3789.z >= 1.5)
                    {
                        float _5365 = _3789.x;
                        float _5370 = (1.0 - abs(_5365)) - abs(_3789.y);
                        vec3 _5360 = vec3(_5365, _3789.y, _5370);
                        if (_5370 < 0.0)
                        {
                            float _5361;
                            if (_5360.x >= 0.0)
                            {
                                _5361 = 1.0;
                            }
                            else
                            {
                                _5361 = -1.0;
                            }
                            float _5362;
                            if (_5360.y >= 0.0)
                            {
                                _5362 = 1.0;
                            }
                            else
                            {
                                _5362 = -1.0;
                            }
                            vec2 _5394 = (vec2(1.0) - abs(_5360.yx)) * vec2(_5361, _5362);
                            vec3 _10018 = _5360;
                            _10018.x = _5394.x;
                            _10018.y = _5394.y;
                            _5360 = _10018;
                        }
                        _5302 = normalize(_5360.xzy);
                    }
                    else
                    {
                        vec2 _5322 = (_3789.xy * 2.0) - vec2(1.0);
                        float _5323 = _5322.x;
                        float _5328 = (1.0 - abs(_5323)) - abs(_5322.y);
                        vec3 _5315 = vec3(_5323, _5322.y, _5328);
                        if (_5328 < 0.0)
                        {
                            float _5316;
                            if (_5315.x >= 0.0)
                            {
                                _5316 = 1.0;
                            }
                            else
                            {
                                _5316 = -1.0;
                            }
                            float _5317;
                            if (_5315.y >= 0.0)
                            {
                                _5317 = 1.0;
                            }
                            else
                            {
                                _5317 = -1.0;
                            }
                            vec2 _5352 = (vec2(1.0) - abs(_5315.yx)) * vec2(_5316, _5317);
                            vec3 _10014 = _5315;
                            _10014.x = _5352.x;
                            _10014.y = _5352.y;
                            _5315 = _10014;
                        }
                        _5302 = normalize(_5315);
                    }
                    float _5414 = DeferredDebug_1.gDepth.y / (texture(tex3, uv).x - DeferredDebug_1.gDepth.x);
                    vec2 _5428 = ((((uv * DeferredDebug_1.gClusters.zw) - DeferredDebug_1.gViewport.xy) * DeferredDebug_1.gViewport.zw) * 2.0) - vec2(1.0);
                    vec4 _5453 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * sqrt(clamp(_9906, 0.0, 1.0))) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
                    float _5454 = _5453.x;
                    vec2 _5465 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_5454 * _5454, exp2((-9.27999973297119140625) * clamp(dot(_5302, normalize(-vec3(((_5428.x - DeferredDebug_1.gProjection.z) * _5414) / DeferredDebug_1.gProjection.x, (((-_5428.y) - DeferredDebug_1.gProjection.w) * _5414) / DeferredDebug_1.gProjection.y, _5414))), 0.0, 1.0))) * _5454) + _5453.y)) + _5453.zw;
                    float _5188 = sqrt(clamp(_9904 * ((_9905 * _5465.x) + _5465.y), 0.0, 1.0));
                    vec3 _5160;
                    if ((_3793 & 1024) != 0)
                    {
                        _5160 = vec3(0.20000000298023223876953125, 0.60000002384185791015625, 1.0) * _5188;
                    }
                    else
                    {
                        _5160 = vec3(1.0, 0.60000002384185791015625, 0.20000000298023223876953125) * _5188;
                    }
                    _5159 = _5160;
                    break;
                } while(false);
                _3780 = _5159;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 17)
            {
                vec3 _5471;
                do
                {
                    float _9836;
                    float _9838;
                    bool _9840;
                    do
                    {
                        float _9867 = 0.0;
                        float _9869 = 1.0;
                        bool _9871 = false;
                        if ((_3793 & 3) != 1)
                        {
                            _9836 = _9867;
                            _9838 = _9869;
                            _9840 = _9871;
                            break;
                        }
                        if ((_3793 & 1024) != 0)
                        {
                            if (DeferredDebug_1.gWet.z <= 0.0)
                            {
                                _9836 = _9867;
                                _9838 = _9869;
                                _9840 = _9871;
                                break;
                            }
                            bool _5571 = DeferredDebug_1.gPuddle.x > 0.5;
                            float _5532;
                            if (_5571)
                            {
                                float _5574 = _3789.z;
                                float _5605;
                                do
                                {
                                    if (_5574 >= 1.5)
                                    {
                                        _5605 = _5574 - 2.0;
                                        break;
                                    }
                                    float _5606;
                                    if (_5574 < 0.0)
                                    {
                                        _5606 = (-1.0) - _5574;
                                    }
                                    else
                                    {
                                        _5606 = _5574;
                                    }
                                    _5605 = _5606;
                                    break;
                                } while(false);
                                _5532 = clamp(_5605, 0.0, 1.0);
                            }
                            else
                            {
                                _5532 = 0.0;
                            }
                            _9867 = mix(clamp(_3786.w * DeferredDebug_1.gWet.x, 0.0, 1.0), DeferredDebug_1.gPuddle.w, _5532) * DeferredDebug_1.gWet.w;
                            if (_5571)
                            {
                                _5532 = mix(DeferredDebug_1.gPuddle.y, DeferredDebug_1.gPuddle.z, _5532);
                            }
                            else
                            {
                                _5532 = sqrt(2.0 / (max(DeferredDebug_1.gWet.z, 0.0) + 2.0));
                            }
                            _9869 = _5532;
                            _9871 = true;
                        }
                        else
                        {
                            bool _5531;
                            if (DeferredDebug_1.gPaint.x > 0.0)
                            {
                                _5531 = _3789.z >= 0.0;
                            }
                            else
                            {
                                _5531 = false;
                            }
                            if (_5531)
                            {
                                _9867 = _3786.w;
                                _9869 = DeferredDebug_1.gPaint.z;
                                _9871 = DeferredDebug_1.gPaint.y > 0.5;
                            }
                        }
                        _9836 = _9867;
                        _9838 = _9869;
                        _9840 = _9871;
                        break;
                    } while(false);
                    bool _5472;
                    if (_9836 <= 0.0)
                    {
                        _5472 = true;
                    }
                    else
                    {
                        _5472 = !_9840;
                    }
                    if (_5472)
                    {
                        _5471 = vec3(0.0);
                        break;
                    }
                    if (DeferredDebug_1.gSsr.target.w <= 0.0)
                    {
                        _5471 = vec3(0.300000011920928955078125);
                        break;
                    }
                    vec4 _5640 = texture(tex3, uv);
                    float _5645 = DeferredDebug_1.gDepth.y / (_5640.x - DeferredDebug_1.gDepth.x);
                    vec2 _5659 = ((((uv * DeferredDebug_1.gClusters.zw) - DeferredDebug_1.gViewport.xy) * DeferredDebug_1.gViewport.zw) * 2.0) - vec2(1.0);
                    vec3 _5678 = vec3(((_5659.x - DeferredDebug_1.gProjection.z) * _5645) / DeferredDebug_1.gProjection.x, (((-_5659.y) - DeferredDebug_1.gProjection.w) * _5645) / DeferredDebug_1.gProjection.y, _5645);
                    vec3 _5679;
                    if (_3789.z >= 1.5)
                    {
                        float _5742 = _3789.x;
                        float _5747 = (1.0 - abs(_5742)) - abs(_3789.y);
                        vec3 _5737 = vec3(_5742, _3789.y, _5747);
                        if (_5747 < 0.0)
                        {
                            float _5738;
                            if (_5737.x >= 0.0)
                            {
                                _5738 = 1.0;
                            }
                            else
                            {
                                _5738 = -1.0;
                            }
                            float _5739;
                            if (_5737.y >= 0.0)
                            {
                                _5739 = 1.0;
                            }
                            else
                            {
                                _5739 = -1.0;
                            }
                            vec2 _5771 = (vec2(1.0) - abs(_5737.yx)) * vec2(_5738, _5739);
                            vec3 _10026 = _5737;
                            _10026.x = _5771.x;
                            _10026.y = _5771.y;
                            _5737 = _10026;
                        }
                        _5679 = normalize(_5737.xzy);
                    }
                    else
                    {
                        vec2 _5699 = (_3789.xy * 2.0) - vec2(1.0);
                        float _5700 = _5699.x;
                        float _5705 = (1.0 - abs(_5700)) - abs(_5699.y);
                        vec3 _5692 = vec3(_5700, _5699.y, _5705);
                        if (_5705 < 0.0)
                        {
                            float _5693;
                            if (_5692.x >= 0.0)
                            {
                                _5693 = 1.0;
                            }
                            else
                            {
                                _5693 = -1.0;
                            }
                            float _5694;
                            if (_5692.y >= 0.0)
                            {
                                _5694 = 1.0;
                            }
                            else
                            {
                                _5694 = -1.0;
                            }
                            vec2 _5729 = (vec2(1.0) - abs(_5692.yx)) * vec2(_5693, _5694);
                            vec3 _10022 = _5692;
                            _10022.x = _5729.x;
                            _10022.y = _5729.y;
                            _5692 = _10022;
                        }
                        _5679 = normalize(_5692);
                    }
                    vec3 _5509 = reflect(-normalize(-_5678), _5679);
                    vec3 _5787 = _5678 + (_5679 * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_5678.z))));
                    float _5794 = fract(52.98291778564453125 * fract(dot(floor(uv * DeferredDebug_1.gClusters.zw), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    vec2 _9721;
                    float _9722;
                    float _9723;
                    float _9724;
                    do
                    {
                        vec2 _9757 = vec2(0.0);
                        float _9758 = 0.0;
                        float _9759 = 0.0;
                        float _9760 = 0.0;
                        bool _5824;
                        if (DeferredDebug_1.gSsr.target.w <= 0.0)
                        {
                            _5824 = true;
                        }
                        else
                        {
                            _5824 = _9838 >= DeferredDebug_1.gSsr.params.w;
                        }
                        if (_5824)
                        {
                            _5824 = true;
                        }
                        else
                        {
                            _5824 = _5787.z <= 0.0500000007450580596923828125;
                        }
                        if (_5824)
                        {
                            _9721 = _9757;
                            _9722 = _9758;
                            _9723 = _9759;
                            _9724 = _9760;
                            break;
                        }
                        float _5825;
                        if (_5509.z < 0.0)
                        {
                            _5825 = min(DeferredDebug_1.gSsr.params.z, (_5787.z - 0.0500000007450580596923828125) / (-_5509.z));
                        }
                        else
                        {
                            _5825 = DeferredDebug_1.gSsr.params.z;
                        }
                        if (_5825 <= 0.0)
                        {
                            _9721 = _9757;
                            _9722 = _9758;
                            _9723 = _9759;
                            _9724 = _9760;
                            break;
                        }
                        vec3 _5896 = _5787 + (_5509 * _5825);
                        float _6185 = _5787.z;
                        vec3 _6206 = vec3((((vec2(((_5787.x * DeferredDebug_1.gSsr.projection.x) / _6185) + DeferredDebug_1.gSsr.projection.z, -(((_5787.y * DeferredDebug_1.gSsr.projection.y) / _6185) + DeferredDebug_1.gSsr.projection.w)) * 0.5) + vec2(0.5)) / DeferredDebug_1.gSsr.viewport.zw) + DeferredDebug_1.gSsr.viewport.xy, 1.0 / _6185);
                        float _6213 = _5896.z;
                        vec3 _6234 = vec3((((vec2(((_5896.x * DeferredDebug_1.gSsr.projection.x) / _6213) + DeferredDebug_1.gSsr.projection.z, -(((_5896.y * DeferredDebug_1.gSsr.projection.y) / _6213) + DeferredDebug_1.gSsr.projection.w)) * 0.5) + vec2(0.5)) / DeferredDebug_1.gSsr.viewport.zw) + DeferredDebug_1.gSsr.viewport.xy, 1.0 / _6213);
                        vec2 _5906 = (DeferredDebug_1.gSsr.viewport.xy + (vec2(1.0) / DeferredDebug_1.gSsr.viewport.zw)) - vec2(1.0);
                        vec2 _5907 = _6234.xy;
                        vec2 _5908 = _6206.xy;
                        vec2 _5909 = _5907 - _5908;
                        float _5910 = length(_5909);
                        float _6238 = _5909.x;
                        float _6235;
                        if (_6238 > 0.0)
                        {
                            _6235 = min(1.0, (_5906.x - _6206.x) / _6238);
                        }
                        else
                        {
                            if (_6238 < 0.0)
                            {
                                _6235 = min(1.0, (DeferredDebug_1.gSsr.viewport.x - _6206.x) / _6238);
                            }
                            else
                            {
                                _6235 = 1.0;
                            }
                        }
                        float _6257 = _5909.y;
                        if (_6257 > 0.0)
                        {
                            _6235 = min(_6235, (_5906.y - _6206.y) / _6257);
                        }
                        else
                        {
                            if (_6257 < 0.0)
                            {
                                _6235 = min(_6235, (DeferredDebug_1.gSsr.viewport.y - _6206.y) / _6257);
                            }
                        }
                        float _6278 = max(_6235, 0.0);
                        if ((_5910 * _6278) < 1.5)
                        {
                            _9721 = _9757;
                            _9722 = _9758;
                            _9723 = _9759;
                            _9724 = _9760;
                            break;
                        }
                        int _5919 = clamp(int(DeferredDebug_1.gSsr.params.x), 1, 64);
                        float _5828 = -1.0;
                        _5824 = true;
                        bool _5826 = false;
                        float _5829 = _5787.z;
                        float _5830 = 0.0;
                        int _5832 = 0;
                        int _5833 = 0;
                        float _5921 = _6206.z;
                        float _5922 = _6234.z;
                        float _5926 = float(_5919);
                        float _5930 = _5922 - _5921;
                        float _5834;
                        float _5835;
                        bool _5836;
                        bool _5837;
                        bool _5838;
                        bool _5839;
                        bool _5840;
                        bool _5841;
                        bool _5842;
                        float _5847;
                        float _5848;
                        for (;;)
                        {
                            if (!(_5832 < 128))
                            {
                                _5834 = -1.0;
                                break;
                            }
                            if (_5833 >= _5919)
                            {
                                _5834 = -1.0;
                                break;
                            }
                            float _5949 = (((float(_5833) + 1.0) - _5794) / _5926) * _6278;
                            float _5951 = 1.0 / mix(_5921, _5922, _5949);
                            float _5954 = (_5828 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                            if (_5824)
                            {
                                _5836 = !_5826;
                            }
                            else
                            {
                                _5836 = false;
                            }
                            if (_5836)
                            {
                                _5837 = _5828 > 0.0;
                            }
                            else
                            {
                                _5837 = false;
                            }
                            if (_5837)
                            {
                                _5838 = _5829 < _5954;
                            }
                            else
                            {
                                _5838 = false;
                            }
                            if (_5838)
                            {
                                _5839 = _5954 < _5951;
                            }
                            else
                            {
                                _5839 = false;
                            }
                            if (_5839)
                            {
                                float _5984 = ((1.0 / _5954) - _5921) / _5930;
                                if (_5984 > _5830)
                                {
                                    _5840 = _5984 < _5949;
                                }
                                else
                                {
                                    _5840 = false;
                                }
                                if (_5840)
                                {
                                    _5834 = _5984;
                                    _5835 = _5954;
                                }
                                else
                                {
                                    _5834 = _5949;
                                    _5835 = _5951;
                                }
                            }
                            else
                            {
                                _5840 = _5839;
                                _5834 = _5949;
                                _5835 = _5951;
                            }
                            if (!_5840)
                            {
                                _5833++;
                            }
                            if ((_5834 * _5910) >= 1.5)
                            {
                                float _6006 = _5834;
                                vec2 _6008 = mix(_5908, _5907, vec2(_6006));
                                vec4 _6288 = texelFetch(tex11, ivec2(int(_6008.x), int(_6008.y)), 0);
                                float _6290 = _6288.w;
                                float _6011 = _5835 - _6290;
                                if (_6011 > 0.0)
                                {
                                    _5841 = _5824;
                                }
                                else
                                {
                                    _5841 = false;
                                }
                                if (_5841)
                                {
                                    _5842 = _6011 < (DeferredDebug_1.gSsr.params.y + abs(_5835 - _5829));
                                }
                                else
                                {
                                    _5842 = false;
                                }
                                if (_5842)
                                {
                                    float _5843 = _5830;
                                    float _5844 = _5834;
                                    int _5845 = 0;
                                    for (;;)
                                    {
                                        if (!(_5845 < 5))
                                        {
                                            break;
                                        }
                                        float _6042 = (_5843 + _5844) * 0.5;
                                        vec2 _6046 = mix(_5908, _5907, vec2(_6042));
                                        if ((1.0 / mix(_5921, _5922, _6042)) > texelFetch(tex11, ivec2(int(_6046.x), int(_6046.y)), 0).w)
                                        {
                                            _5847 = _5843;
                                            _5848 = _6042;
                                        }
                                        else
                                        {
                                            _5847 = _6042;
                                            _5848 = _5844;
                                        }
                                        _5843 = _5847;
                                        _5844 = _5848;
                                        _5845++;
                                        continue;
                                    }
                                    float _6064 = 1.0 / mix(_5921, _5922, _5843);
                                    float _6067 = 1.0 / mix(_5921, _5922, _5844);
                                    vec2 _6072 = mix(_5908, _5907, vec2(_5844));
                                    if ((_6067 - texelFetch(tex11, ivec2(int(_6072.x), int(_6072.y)), 0).w) <= (DeferredDebug_1.gSsr.params.y + abs(_6067 - _6064)))
                                    {
                                        vec2 _6318 = mix(_5908, _5907, vec2(_5843)) - vec2(0.5);
                                        vec2 _6319 = floor(_6318);
                                        vec2 _6320 = _6318 - _6319;
                                        vec2 _6322 = _6319 + vec2(0.5);
                                        vec2 _6324 = _6319 + vec2(1.5, 0.5);
                                        float _6326 = _6320.x;
                                        vec2 _6328 = _6319 + vec2(0.5, 1.5);
                                        vec2 _6330 = _6319 + vec2(1.5);
                                        float _6082 = _6064 - mix(mix(texelFetch(tex11, ivec2(int(_6322.x), int(_6322.y)), 0).w, texelFetch(tex11, ivec2(int(_6324.x), int(_6324.y)), 0).w, _6326), mix(texelFetch(tex11, ivec2(int(_6328.x), int(_6328.y)), 0).w, texelFetch(tex11, ivec2(int(_6330.x), int(_6330.y)), 0).w, _6326), _6320.y);
                                        vec2 _6386 = mix(_5908, _5907, vec2(_5844)) - vec2(0.5);
                                        vec2 _6387 = floor(_6386);
                                        vec2 _6388 = _6386 - _6387;
                                        vec2 _6390 = _6387 + vec2(0.5);
                                        vec2 _6392 = _6387 + vec2(1.5, 0.5);
                                        float _6394 = _6388.x;
                                        vec2 _6396 = _6387 + vec2(0.5, 1.5);
                                        vec2 _6398 = _6387 + vec2(1.5);
                                        float _6087 = _6067 - mix(mix(texelFetch(tex11, ivec2(int(_6390.x), int(_6390.y)), 0).w, texelFetch(tex11, ivec2(int(_6392.x), int(_6392.y)), 0).w, _6394), mix(texelFetch(tex11, ivec2(int(_6396.x), int(_6396.y)), 0).w, texelFetch(tex11, ivec2(int(_6398.x), int(_6398.y)), 0).w, _6394), _6388.y);
                                        if (_6087 > _6082)
                                        {
                                            _5828 = max(_5843 + ((_5844 - _5843) * clamp((-_6082) / (_6087 - _6082), -1.0, 2.0)), 0.0);
                                        }
                                        else
                                        {
                                            _5828 = _5844;
                                        }
                                        _5834 = _5828;
                                        break;
                                    }
                                }
                                _5828 = _6290;
                                _5824 = _6011 <= 0.0;
                            }
                            _5826 = _5840;
                            _5829 = _5835;
                            _5830 = _5834;
                            _5832++;
                            continue;
                        }
                        if (_5834 < 0.0)
                        {
                            _9721 = _9757;
                            _9722 = _9758;
                            _9723 = _9759;
                            _9724 = _9760;
                            break;
                        }
                        vec2 _9786 = mix(_5908, _5907, vec2(_5834));
                        float _9787 = 1.0 / mix(_5921, _5922, _5834);
                        float _6475 = _5787.z;
                        float _6476 = _5896.z - _6475;
                        float _6469;
                        if (abs(_6476) > 9.9999997473787516355514526367188e-05)
                        {
                            _6469 = clamp(((1.0 / mix(_5921, _5922, _5834)) - _6475) / _6476, 0.0, 1.0);
                        }
                        else
                        {
                            _6469 = _5834;
                        }
                        float _9788 = _6469 * _5825;
                        vec2 _6153 = min(_9786 - DeferredDebug_1.gSsr.viewport.xy, _5906 - _9786) * DeferredDebug_1.gSsr.viewport.zw;
                        if (DeferredDebug_1.gSsr.fade.x > 0.0)
                        {
                            _5835 = clamp(min(_6153.x, _6153.y) / DeferredDebug_1.gSsr.fade.x, 0.0, 1.0);
                        }
                        else
                        {
                            _5835 = 1.0;
                        }
                        _9721 = _9786;
                        _9722 = _9787;
                        _9723 = _9788;
                        _9724 = ((_5835 * clamp((_5509.z + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_9788 / DeferredDebug_1.gSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(DeferredDebug_1.gSsr.params.w * 0.60000002384185791015625, DeferredDebug_1.gSsr.params.w, _9838));
                        break;
                    } while(false);
                    vec4 _6488;
                    do
                    {
                        if (_9724 <= 0.0)
                        {
                            _6488 = vec4(0.0);
                            break;
                        }
                        float _6505 = ((_9838 * DeferredDebug_1.gSsr.fade.y) * _9723) * ((DeferredDebug_1.gSsr.projection.y * 0.5) / (DeferredDebug_1.gSsr.viewport.w * max(_9722, 0.0500000007450580596923828125)));
                        vec3 _6489;
                        if (false)
                        {
                            float _6521 = (DeferredDebug_1.gSsr.viewport.y + (1.0 / DeferredDebug_1.gSsr.viewport.w)) - 1.0;
                            float _6530 = clamp(log2(max(max(_6505, _6505 * 0.5), 1.0)), 0.0, DeferredDebug_1.gSsr.target.z);
                            int _6490 = 0;
                            _6489 = vec3(0.0);
                            vec3 _6787;
                            float _6942;
                            float _6959;
                            float _6976;
                            for (;;)
                            {
                                if (!(_6490 < 4))
                                {
                                    break;
                                }
                                vec2 _6551 = vec2(_9721.x, clamp(_9721.y + ((((float(_6490) + _5794) * 0.5) - 1.0) * _6505), DeferredDebug_1.gSsr.viewport.y, _6521));
                                _6786 = false;
                                do
                                {
                                    float _6800 = 1.0 / ((DeferredDebug_1.gSsr.projection.y * 0.5) / (DeferredDebug_1.gSsr.viewport.w * max(_9722, 0.0500000007450580596923828125)));
                                    vec2 _6803 = _6551 / DeferredDebug_1.gSsr.target.xy;
                                    int _6788 = 0;
                                    float _6789 = _6530;
                                    float _6790 = 1.0;
                                    vec3 _6791 = vec3(0.0);
                                    vec2 _6805 = _6551 - vec2(0.5);
                                    for (;;)
                                    {
                                        if (!(_6788 < 8))
                                        {
                                            break;
                                        }
                                        if (_6789 <= 0.0)
                                        {
                                            break;
                                        }
                                        vec4 _6820 = textureLod(tex11, _6803, _6789);
                                        float _6947 = (0.25 + (0.0500000007450580596923828125 * _9722)) + (exp2(_6789) * _6800);
                                        float _6949 = abs(_6820.w - _9722);
                                        if (_6949 < (2.0 * _6947))
                                        {
                                            _6942 = clamp(2.0 - (_6949 / _6947), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _6942 = 0.0;
                                        }
                                        float _6827 = _6790;
                                        float _6828 = _6942 * _6827;
                                        vec3 _6832 = _6791 + (_6820.xyz * _6828);
                                        float _6834 = _6827 - _6828;
                                        if (_6834 <= 0.001000000047497451305389404296875)
                                        {
                                            _6786 = true;
                                            _6787 = _6832;
                                            break;
                                        }
                                        _6788++;
                                        _6789 -= 1.0;
                                        _6790 = _6834;
                                        _6791 = _6832;
                                        continue;
                                    }
                                    if (_6786)
                                    {
                                        break;
                                    }
                                    vec4 _6849 = textureLod(tex11, _6803, 0.0);
                                    vec4 _6792 = _6849;
                                    float _6964 = (0.25 + (0.0500000007450580596923828125 * _9722)) + _6800;
                                    float _6966 = abs(_6849.w - _9722);
                                    if (_6966 < (2.0 * _6964))
                                    {
                                        _6959 = clamp(2.0 - (_6966 / _6964), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _6959 = 0.0;
                                    }
                                    if (_6959 < 1.0)
                                    {
                                        vec2 _6855 = floor(_6805);
                                        vec2 _6856 = _6805 - _6855;
                                        int _6793 = 0;
                                        vec3 _6795 = vec3(0.0);
                                        float _6794 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_6793 < 4))
                                            {
                                                break;
                                            }
                                            int _6865 = _6793;
                                            vec2 _6871 = vec2(float(_6865 & 1), float(_6865 >> 1));
                                            vec2 _6874 = (_6855 + _6871) + vec2(0.5);
                                            vec4 _6882 = texelFetch(tex11, ivec2(int(_6874.x), int(_6874.y)), 0);
                                            vec2 _6886 = mix(vec2(1.0) - _6856, _6856, _6871);
                                            float _6981 = (0.25 + (0.0500000007450580596923828125 * _9722)) + _6800;
                                            float _6983 = abs(_6882.w - _9722);
                                            if (_6983 < (2.0 * _6981))
                                            {
                                                _6976 = clamp(2.0 - (_6983 / _6981), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _6976 = 0.0;
                                            }
                                            float _6892 = (_6886.x * _6886.y) * _6976;
                                            _6793++;
                                            _6795 += (_6882.xyz * _6892);
                                            _6794 += _6892;
                                            continue;
                                        }
                                        if (_6794 > 0.001000000047497451305389404296875)
                                        {
                                            vec4 _6912 = _6792;
                                            vec3 _6915 = mix(_6795 / vec3(_6794), _6912.xyz, vec3(_6959));
                                            vec4 _10037 = _6912;
                                            _10037.x = _6915.x;
                                            _10037.y = _6915.y;
                                            _10037.z = _6915.z;
                                            _6792 = _10037;
                                        }
                                    }
                                    _6786 = true;
                                    _6787 = _6791 + (_6792.xyz * _6790);
                                    break;
                                } while(false);
                                _6490++;
                                _6489 += _6787;
                                continue;
                            }
                            _6489 *= vec3(0.25);
                        }
                        else
                        {
                            _6579 = false;
                            vec3 _6580;
                            do
                            {
                                float _6593 = 1.0 / ((DeferredDebug_1.gSsr.projection.y * 0.5) / (DeferredDebug_1.gSsr.viewport.w * max(_9722, 0.0500000007450580596923828125)));
                                vec2 _6596 = _9721 / DeferredDebug_1.gSsr.target.xy;
                                int _6581 = 0;
                                float _6582 = clamp(log2(max(_6505, 1.0)), 0.0, DeferredDebug_1.gSsr.target.z);
                                float _6583 = 1.0;
                                vec3 _6584 = vec3(0.0);
                                vec2 _6598 = _9721 - vec2(0.5);
                                float _6735;
                                for (;;)
                                {
                                    if (!(_6581 < 8))
                                    {
                                        break;
                                    }
                                    if (_6582 <= 0.0)
                                    {
                                        break;
                                    }
                                    float _6612 = _6582;
                                    vec4 _6613 = textureLod(tex11, _6596, _6612);
                                    float _6740 = (0.25 + (0.0500000007450580596923828125 * _9722)) + (exp2(_6612) * _6593);
                                    float _6742 = abs(_6613.w - _9722);
                                    if (_6742 < (2.0 * _6740))
                                    {
                                        _6735 = clamp(2.0 - (_6742 / _6740), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _6735 = 0.0;
                                    }
                                    float _6620 = _6583;
                                    float _6621 = _6735 * _6620;
                                    vec3 _6625 = _6584 + (_6613.xyz * _6621);
                                    float _6627 = _6620 - _6621;
                                    if (_6627 <= 0.001000000047497451305389404296875)
                                    {
                                        _6579 = true;
                                        _6580 = _6625;
                                        break;
                                    }
                                    _6581++;
                                    _6582 -= 1.0;
                                    _6583 = _6627;
                                    _6584 = _6625;
                                    continue;
                                }
                                if (_6579)
                                {
                                    break;
                                }
                                vec4 _6642 = textureLod(tex11, _6596, 0.0);
                                vec4 _6585 = _6642;
                                float _6757 = (0.25 + (0.0500000007450580596923828125 * _9722)) + _6593;
                                float _6759 = abs(_6642.w - _9722);
                                float _6752;
                                if (_6759 < (2.0 * _6757))
                                {
                                    _6752 = clamp(2.0 - (_6759 / _6757), 0.0, 1.0);
                                }
                                else
                                {
                                    _6752 = 0.0;
                                }
                                if (_6752 < 1.0)
                                {
                                    vec2 _6648 = floor(_6598);
                                    vec2 _6649 = _6598 - _6648;
                                    int _6586 = 0;
                                    vec3 _6588 = vec3(0.0);
                                    float _6587 = 0.0;
                                    float _6769;
                                    for (;;)
                                    {
                                        if (!(_6586 < 4))
                                        {
                                            break;
                                        }
                                        int _6658 = _6586;
                                        vec2 _6664 = vec2(float(_6658 & 1), float(_6658 >> 1));
                                        vec2 _6667 = (_6648 + _6664) + vec2(0.5);
                                        vec4 _6675 = texelFetch(tex11, ivec2(int(_6667.x), int(_6667.y)), 0);
                                        vec2 _6679 = mix(vec2(1.0) - _6649, _6649, _6664);
                                        float _6774 = (0.25 + (0.0500000007450580596923828125 * _9722)) + _6593;
                                        float _6776 = abs(_6675.w - _9722);
                                        if (_6776 < (2.0 * _6774))
                                        {
                                            _6769 = clamp(2.0 - (_6776 / _6774), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _6769 = 0.0;
                                        }
                                        float _6685 = (_6679.x * _6679.y) * _6769;
                                        _6586++;
                                        _6588 += (_6675.xyz * _6685);
                                        _6587 += _6685;
                                        continue;
                                    }
                                    if (_6587 > 0.001000000047497451305389404296875)
                                    {
                                        vec4 _6705 = _6585;
                                        vec3 _6708 = mix(_6588 / vec3(_6587), _6705.xyz, vec3(_6752));
                                        vec4 _10031 = _6705;
                                        _10031.x = _6708.x;
                                        _10031.y = _6708.y;
                                        _10031.z = _6708.z;
                                        _6585 = _10031;
                                    }
                                }
                                _6579 = true;
                                _6580 = _6584 + (_6585.xyz * _6583);
                                break;
                            } while(false);
                            _6489 = _6580;
                        }
                        _6488 = vec4(_6489, _9724);
                        break;
                    } while(false);
                    if (_6488.w <= 0.0)
                    {
                        _5471 = vec3(0.300000011920928955078125, 0.0, 0.0);
                        break;
                    }
                    _5471 = mix(vec3(1.0, 0.449999988079071044921875, 0.0), vec3(0.100000001490116119384765625, 1.0, 0.20000000298023223876953125), vec3(_6488.w));
                    break;
                } while(false);
                _3780 = _5471;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 18)
            {
                vec3 _6994;
                do
                {
                    bool _6995;
                    if ((_3793 & 3) != 1)
                    {
                        _6995 = true;
                    }
                    else
                    {
                        _6995 = (_3793 & 1024) == 0;
                    }
                    if (_6995)
                    {
                        _6994 = vec3(0.0);
                        break;
                    }
                    if (DeferredDebug_1.gPuddle.x <= 0.5)
                    {
                        _6994 = vec3(0.300000011920928955078125);
                        break;
                    }
                    float _7017 = _3789.z;
                    float _7031;
                    do
                    {
                        if (_7017 >= 1.5)
                        {
                            _7031 = _7017 - 2.0;
                            break;
                        }
                        float _7032;
                        if (_7017 < 0.0)
                        {
                            _7032 = (-1.0) - _7017;
                        }
                        else
                        {
                            _7032 = _7017;
                        }
                        _7031 = _7032;
                        break;
                    } while(false);
                    _6994 = mix(vec3(0.119999997317790985107421875, 0.100000001490116119384765625, 0.07999999821186065673828125), vec3(0.20000000298023223876953125, 0.75, 1.0), vec3(clamp(_7031, 0.0, 1.0)));
                    break;
                } while(false);
                _3780 = _6994;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 19)
            {
                vec3 _7049;
                do
                {
                    float _9649;
                    float _9651;
                    float _9652;
                    bool _9653;
                    do
                    {
                        float _9680 = 0.0;
                        float _9682 = 1.0;
                        float _9683 = 1.0;
                        bool _9684 = false;
                        if ((_3793 & 3) != 1)
                        {
                            _9649 = _9680;
                            _9651 = _9682;
                            _9652 = _9683;
                            _9653 = _9684;
                            break;
                        }
                        if ((_3793 & 1024) != 0)
                        {
                            if (DeferredDebug_1.gWet.z <= 0.0)
                            {
                                _9649 = _9680;
                                _9651 = _9682;
                                _9652 = _9683;
                                _9653 = _9684;
                                break;
                            }
                            bool _7185 = DeferredDebug_1.gPuddle.x > 0.5;
                            float _7146;
                            if (_7185)
                            {
                                float _7188 = _3789.z;
                                float _7219;
                                do
                                {
                                    if (_7188 >= 1.5)
                                    {
                                        _7219 = _7188 - 2.0;
                                        break;
                                    }
                                    float _7220;
                                    if (_7188 < 0.0)
                                    {
                                        _7220 = (-1.0) - _7188;
                                    }
                                    else
                                    {
                                        _7220 = _7188;
                                    }
                                    _7219 = _7220;
                                    break;
                                } while(false);
                                _7146 = clamp(_7219, 0.0, 1.0);
                            }
                            else
                            {
                                _7146 = 0.0;
                            }
                            _9680 = mix(clamp(_3786.w * DeferredDebug_1.gWet.x, 0.0, 1.0), DeferredDebug_1.gPuddle.w, _7146) * DeferredDebug_1.gWet.w;
                            if (_7185)
                            {
                                _7146 = mix(DeferredDebug_1.gPuddle.y, DeferredDebug_1.gPuddle.z, _7146);
                            }
                            else
                            {
                                _7146 = sqrt(2.0 / (max(DeferredDebug_1.gWet.z, 0.0) + 2.0));
                            }
                            _9682 = _7146;
                            _9683 = mix(DeferredDebug_1.gStretch.x, 1.0, _7146);
                            _9684 = true;
                        }
                        else
                        {
                            bool _7145;
                            if (DeferredDebug_1.gPaint.x > 0.0)
                            {
                                _7145 = _3789.z >= 0.0;
                            }
                            else
                            {
                                _7145 = false;
                            }
                            if (_7145)
                            {
                                _9680 = _3786.w;
                                _9682 = DeferredDebug_1.gPaint.z;
                                _9684 = DeferredDebug_1.gPaint.y > 0.5;
                            }
                        }
                        _9649 = _9680;
                        _9651 = _9682;
                        _9652 = _9683;
                        _9653 = _9684;
                        break;
                    } while(false);
                    bool _7050;
                    if (_9649 <= 0.0)
                    {
                        _7050 = true;
                    }
                    else
                    {
                        _7050 = !_9653;
                    }
                    if (_7050)
                    {
                        _7049 = vec3(0.0);
                        break;
                    }
                    if (DeferredDebug_1.gSsr.target.w <= 0.0)
                    {
                        _7049 = vec3(0.300000011920928955078125);
                        break;
                    }
                    vec2 _7086 = uv * DeferredDebug_1.gClusters.zw;
                    vec4 _7254 = texture(tex3, uv);
                    float _7259 = DeferredDebug_1.gDepth.y / (_7254.x - DeferredDebug_1.gDepth.x);
                    vec2 _7273 = ((((uv * DeferredDebug_1.gClusters.zw) - DeferredDebug_1.gViewport.xy) * DeferredDebug_1.gViewport.zw) * 2.0) - vec2(1.0);
                    vec3 _7292 = vec3(((_7273.x - DeferredDebug_1.gProjection.z) * _7259) / DeferredDebug_1.gProjection.x, (((-_7273.y) - DeferredDebug_1.gProjection.w) * _7259) / DeferredDebug_1.gProjection.y, _7259);
                    vec3 _7293;
                    if (_3789.z >= 1.5)
                    {
                        float _7356 = _3789.x;
                        float _7361 = (1.0 - abs(_7356)) - abs(_3789.y);
                        vec3 _7351 = vec3(_7356, _3789.y, _7361);
                        if (_7361 < 0.0)
                        {
                            float _7352;
                            if (_7351.x >= 0.0)
                            {
                                _7352 = 1.0;
                            }
                            else
                            {
                                _7352 = -1.0;
                            }
                            float _7353;
                            if (_7351.y >= 0.0)
                            {
                                _7353 = 1.0;
                            }
                            else
                            {
                                _7353 = -1.0;
                            }
                            vec2 _7385 = (vec2(1.0) - abs(_7351.yx)) * vec2(_7352, _7353);
                            vec3 _10046 = _7351;
                            _10046.x = _7385.x;
                            _10046.y = _7385.y;
                            _7351 = _10046;
                        }
                        _7293 = normalize(_7351.xzy);
                    }
                    else
                    {
                        vec2 _7313 = (_3789.xy * 2.0) - vec2(1.0);
                        float _7314 = _7313.x;
                        float _7319 = (1.0 - abs(_7314)) - abs(_7313.y);
                        vec3 _7306 = vec3(_7314, _7313.y, _7319);
                        if (_7319 < 0.0)
                        {
                            float _7307;
                            if (_7306.x >= 0.0)
                            {
                                _7307 = 1.0;
                            }
                            else
                            {
                                _7307 = -1.0;
                            }
                            float _7308;
                            if (_7306.y >= 0.0)
                            {
                                _7308 = 1.0;
                            }
                            else
                            {
                                _7308 = -1.0;
                            }
                            vec2 _7343 = (vec2(1.0) - abs(_7306.yx)) * vec2(_7307, _7308);
                            vec3 _10042 = _7306;
                            _10042.x = _7343.x;
                            _10042.y = _7343.y;
                            _7306 = _10042;
                        }
                        _7293 = normalize(_7306);
                    }
                    float _7400 = fract(52.98291778564453125 * fract(dot(floor(_7086), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _7401;
                    if (DeferredDebug_1.gSsrBlur.w > 0.0)
                    {
                        _7401 = smoothstep(0.0599999986588954925537109375, 0.100000001490116119384765625, _9651);
                    }
                    else
                    {
                        _7401 = 0.0;
                    }
                    vec4 _7051;
                    if (_7401 < 1.0)
                    {
                        vec3 _7418 = _7292 + (_7293 * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_7292.z))));
                        vec3 _7101 = reflect(-normalize(-_7292), _7293);
                        vec2 _9533;
                        float _9534;
                        float _9535;
                        float _9536;
                        do
                        {
                            vec2 _9569 = vec2(0.0);
                            float _9570 = 0.0;
                            float _9571 = 0.0;
                            float _9572 = 0.0;
                            bool _7444;
                            if (DeferredDebug_1.gSsr.target.w <= 0.0)
                            {
                                _7444 = true;
                            }
                            else
                            {
                                _7444 = _9651 >= DeferredDebug_1.gSsr.params.w;
                            }
                            if (_7444)
                            {
                                _7444 = true;
                            }
                            else
                            {
                                _7444 = _7418.z <= 0.0500000007450580596923828125;
                            }
                            if (_7444)
                            {
                                _9533 = _9569;
                                _9534 = _9570;
                                _9535 = _9571;
                                _9536 = _9572;
                                break;
                            }
                            float _7445;
                            if (_7101.z < 0.0)
                            {
                                _7445 = min(DeferredDebug_1.gSsr.params.z, (_7418.z - 0.0500000007450580596923828125) / (-_7101.z));
                            }
                            else
                            {
                                _7445 = DeferredDebug_1.gSsr.params.z;
                            }
                            if (_7445 <= 0.0)
                            {
                                _9533 = _9569;
                                _9534 = _9570;
                                _9535 = _9571;
                                _9536 = _9572;
                                break;
                            }
                            vec3 _7516 = _7418 + (_7101 * _7445);
                            float _7805 = _7418.z;
                            vec3 _7826 = vec3((((vec2(((_7418.x * DeferredDebug_1.gSsr.projection.x) / _7805) + DeferredDebug_1.gSsr.projection.z, -(((_7418.y * DeferredDebug_1.gSsr.projection.y) / _7805) + DeferredDebug_1.gSsr.projection.w)) * 0.5) + vec2(0.5)) / DeferredDebug_1.gSsr.viewport.zw) + DeferredDebug_1.gSsr.viewport.xy, 1.0 / _7805);
                            float _7833 = _7516.z;
                            vec3 _7854 = vec3((((vec2(((_7516.x * DeferredDebug_1.gSsr.projection.x) / _7833) + DeferredDebug_1.gSsr.projection.z, -(((_7516.y * DeferredDebug_1.gSsr.projection.y) / _7833) + DeferredDebug_1.gSsr.projection.w)) * 0.5) + vec2(0.5)) / DeferredDebug_1.gSsr.viewport.zw) + DeferredDebug_1.gSsr.viewport.xy, 1.0 / _7833);
                            vec2 _7526 = (DeferredDebug_1.gSsr.viewport.xy + (vec2(1.0) / DeferredDebug_1.gSsr.viewport.zw)) - vec2(1.0);
                            vec2 _7527 = _7854.xy;
                            vec2 _7528 = _7826.xy;
                            vec2 _7529 = _7527 - _7528;
                            float _7530 = length(_7529);
                            float _7858 = _7529.x;
                            float _7855;
                            if (_7858 > 0.0)
                            {
                                _7855 = min(1.0, (_7526.x - _7826.x) / _7858);
                            }
                            else
                            {
                                if (_7858 < 0.0)
                                {
                                    _7855 = min(1.0, (DeferredDebug_1.gSsr.viewport.x - _7826.x) / _7858);
                                }
                                else
                                {
                                    _7855 = 1.0;
                                }
                            }
                            float _7877 = _7529.y;
                            if (_7877 > 0.0)
                            {
                                _7855 = min(_7855, (_7526.y - _7826.y) / _7877);
                            }
                            else
                            {
                                if (_7877 < 0.0)
                                {
                                    _7855 = min(_7855, (DeferredDebug_1.gSsr.viewport.y - _7826.y) / _7877);
                                }
                            }
                            float _7898 = max(_7855, 0.0);
                            if ((_7530 * _7898) < 1.5)
                            {
                                _9533 = _9569;
                                _9534 = _9570;
                                _9535 = _9571;
                                _9536 = _9572;
                                break;
                            }
                            int _7539 = clamp(int(DeferredDebug_1.gSsr.params.x), 1, 64);
                            float _7448 = -1.0;
                            _7444 = true;
                            bool _7446 = false;
                            float _7449 = _7418.z;
                            float _7450 = 0.0;
                            int _7452 = 0;
                            int _7453 = 0;
                            float _7541 = _7826.z;
                            float _7542 = _7854.z;
                            float _7546 = float(_7539);
                            float _7550 = _7542 - _7541;
                            float _7454;
                            float _7455;
                            bool _7456;
                            bool _7457;
                            bool _7458;
                            bool _7459;
                            bool _7460;
                            bool _7461;
                            bool _7462;
                            float _7467;
                            float _7468;
                            for (;;)
                            {
                                if (!(_7452 < 128))
                                {
                                    _7454 = -1.0;
                                    break;
                                }
                                if (_7453 >= _7539)
                                {
                                    _7454 = -1.0;
                                    break;
                                }
                                float _7569 = (((float(_7453) + 1.0) - _7400) / _7546) * _7898;
                                float _7571 = 1.0 / mix(_7541, _7542, _7569);
                                float _7574 = (_7448 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                                if (_7444)
                                {
                                    _7456 = !_7446;
                                }
                                else
                                {
                                    _7456 = false;
                                }
                                if (_7456)
                                {
                                    _7457 = _7448 > 0.0;
                                }
                                else
                                {
                                    _7457 = false;
                                }
                                if (_7457)
                                {
                                    _7458 = _7449 < _7574;
                                }
                                else
                                {
                                    _7458 = false;
                                }
                                if (_7458)
                                {
                                    _7459 = _7574 < _7571;
                                }
                                else
                                {
                                    _7459 = false;
                                }
                                if (_7459)
                                {
                                    float _7604 = ((1.0 / _7574) - _7541) / _7550;
                                    if (_7604 > _7450)
                                    {
                                        _7460 = _7604 < _7569;
                                    }
                                    else
                                    {
                                        _7460 = false;
                                    }
                                    if (_7460)
                                    {
                                        _7454 = _7604;
                                        _7455 = _7574;
                                    }
                                    else
                                    {
                                        _7454 = _7569;
                                        _7455 = _7571;
                                    }
                                }
                                else
                                {
                                    _7460 = _7459;
                                    _7454 = _7569;
                                    _7455 = _7571;
                                }
                                if (!_7460)
                                {
                                    _7453++;
                                }
                                if ((_7454 * _7530) >= 1.5)
                                {
                                    float _7626 = _7454;
                                    vec2 _7628 = mix(_7528, _7527, vec2(_7626));
                                    vec4 _7908 = texelFetch(tex11, ivec2(int(_7628.x), int(_7628.y)), 0);
                                    float _7910 = _7908.w;
                                    float _7631 = _7455 - _7910;
                                    if (_7631 > 0.0)
                                    {
                                        _7461 = _7444;
                                    }
                                    else
                                    {
                                        _7461 = false;
                                    }
                                    if (_7461)
                                    {
                                        _7462 = _7631 < (DeferredDebug_1.gSsr.params.y + abs(_7455 - _7449));
                                    }
                                    else
                                    {
                                        _7462 = false;
                                    }
                                    if (_7462)
                                    {
                                        float _7463 = _7450;
                                        float _7464 = _7454;
                                        int _7465 = 0;
                                        for (;;)
                                        {
                                            if (!(_7465 < 5))
                                            {
                                                break;
                                            }
                                            float _7662 = (_7463 + _7464) * 0.5;
                                            vec2 _7666 = mix(_7528, _7527, vec2(_7662));
                                            if ((1.0 / mix(_7541, _7542, _7662)) > texelFetch(tex11, ivec2(int(_7666.x), int(_7666.y)), 0).w)
                                            {
                                                _7467 = _7463;
                                                _7468 = _7662;
                                            }
                                            else
                                            {
                                                _7467 = _7662;
                                                _7468 = _7464;
                                            }
                                            _7463 = _7467;
                                            _7464 = _7468;
                                            _7465++;
                                            continue;
                                        }
                                        float _7684 = 1.0 / mix(_7541, _7542, _7463);
                                        float _7687 = 1.0 / mix(_7541, _7542, _7464);
                                        vec2 _7692 = mix(_7528, _7527, vec2(_7464));
                                        if ((_7687 - texelFetch(tex11, ivec2(int(_7692.x), int(_7692.y)), 0).w) <= (DeferredDebug_1.gSsr.params.y + abs(_7687 - _7684)))
                                        {
                                            vec2 _7938 = mix(_7528, _7527, vec2(_7463)) - vec2(0.5);
                                            vec2 _7939 = floor(_7938);
                                            vec2 _7940 = _7938 - _7939;
                                            vec2 _7942 = _7939 + vec2(0.5);
                                            vec2 _7944 = _7939 + vec2(1.5, 0.5);
                                            float _7946 = _7940.x;
                                            vec2 _7948 = _7939 + vec2(0.5, 1.5);
                                            vec2 _7950 = _7939 + vec2(1.5);
                                            float _7702 = _7684 - mix(mix(texelFetch(tex11, ivec2(int(_7942.x), int(_7942.y)), 0).w, texelFetch(tex11, ivec2(int(_7944.x), int(_7944.y)), 0).w, _7946), mix(texelFetch(tex11, ivec2(int(_7948.x), int(_7948.y)), 0).w, texelFetch(tex11, ivec2(int(_7950.x), int(_7950.y)), 0).w, _7946), _7940.y);
                                            vec2 _8006 = mix(_7528, _7527, vec2(_7464)) - vec2(0.5);
                                            vec2 _8007 = floor(_8006);
                                            vec2 _8008 = _8006 - _8007;
                                            vec2 _8010 = _8007 + vec2(0.5);
                                            vec2 _8012 = _8007 + vec2(1.5, 0.5);
                                            float _8014 = _8008.x;
                                            vec2 _8016 = _8007 + vec2(0.5, 1.5);
                                            vec2 _8018 = _8007 + vec2(1.5);
                                            float _7707 = _7687 - mix(mix(texelFetch(tex11, ivec2(int(_8010.x), int(_8010.y)), 0).w, texelFetch(tex11, ivec2(int(_8012.x), int(_8012.y)), 0).w, _8014), mix(texelFetch(tex11, ivec2(int(_8016.x), int(_8016.y)), 0).w, texelFetch(tex11, ivec2(int(_8018.x), int(_8018.y)), 0).w, _8014), _8008.y);
                                            if (_7707 > _7702)
                                            {
                                                _7448 = max(_7463 + ((_7464 - _7463) * clamp((-_7702) / (_7707 - _7702), -1.0, 2.0)), 0.0);
                                            }
                                            else
                                            {
                                                _7448 = _7464;
                                            }
                                            _7454 = _7448;
                                            break;
                                        }
                                    }
                                    _7448 = _7910;
                                    _7444 = _7631 <= 0.0;
                                }
                                _7446 = _7460;
                                _7449 = _7455;
                                _7450 = _7454;
                                _7452++;
                                continue;
                            }
                            if (_7454 < 0.0)
                            {
                                _9533 = _9569;
                                _9534 = _9570;
                                _9535 = _9571;
                                _9536 = _9572;
                                break;
                            }
                            vec2 _9598 = mix(_7528, _7527, vec2(_7454));
                            float _9599 = 1.0 / mix(_7541, _7542, _7454);
                            float _8095 = _7418.z;
                            float _8096 = _7516.z - _8095;
                            float _8089;
                            if (abs(_8096) > 9.9999997473787516355514526367188e-05)
                            {
                                _8089 = clamp(((1.0 / mix(_7541, _7542, _7454)) - _8095) / _8096, 0.0, 1.0);
                            }
                            else
                            {
                                _8089 = _7454;
                            }
                            float _9600 = _8089 * _7445;
                            vec2 _7773 = min(_9598 - DeferredDebug_1.gSsr.viewport.xy, _7526 - _9598) * DeferredDebug_1.gSsr.viewport.zw;
                            if (DeferredDebug_1.gSsr.fade.x > 0.0)
                            {
                                _7455 = clamp(min(_7773.x, _7773.y) / DeferredDebug_1.gSsr.fade.x, 0.0, 1.0);
                            }
                            else
                            {
                                _7455 = 1.0;
                            }
                            _9533 = _9598;
                            _9534 = _9599;
                            _9535 = _9600;
                            _9536 = ((_7455 * clamp((_7101.z + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_9600 / DeferredDebug_1.gSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(DeferredDebug_1.gSsr.params.w * 0.60000002384185791015625, DeferredDebug_1.gSsr.params.w, _9651));
                            break;
                        } while(false);
                        vec4 _8108;
                        do
                        {
                            if (_9536 <= 0.0)
                            {
                                _8108 = vec4(0.0);
                                break;
                            }
                            float _8125 = ((_9651 * DeferredDebug_1.gSsr.fade.y) * _9535) * ((DeferredDebug_1.gSsr.projection.y * 0.5) / (DeferredDebug_1.gSsr.viewport.w * max(_9534, 0.0500000007450580596923828125)));
                            vec3 _8109;
                            if (_9652 > 1.0)
                            {
                                float _8141 = (DeferredDebug_1.gSsr.viewport.y + (1.0 / DeferredDebug_1.gSsr.viewport.w)) - 1.0;
                                float _8142 = _8125 * _9652;
                                float _8150 = clamp(log2(max(max(_8125, _8142 * 0.5), 1.0)), 0.0, DeferredDebug_1.gSsr.target.z);
                                int _8110 = 0;
                                _8109 = vec3(0.0);
                                vec3 _8407;
                                float _8562;
                                float _8579;
                                float _8596;
                                for (;;)
                                {
                                    if (!(_8110 < 4))
                                    {
                                        break;
                                    }
                                    vec2 _8171 = vec2(_9533.x, clamp(_9533.y + ((((float(_8110) + _7400) * 0.5) - 1.0) * _8142), DeferredDebug_1.gSsr.viewport.y, _8141));
                                    _8406 = false;
                                    do
                                    {
                                        float _8420 = 1.0 / ((DeferredDebug_1.gSsr.projection.y * 0.5) / (DeferredDebug_1.gSsr.viewport.w * max(_9534, 0.0500000007450580596923828125)));
                                        vec2 _8423 = _8171 / DeferredDebug_1.gSsr.target.xy;
                                        int _8408 = 0;
                                        float _8409 = _8150;
                                        float _8410 = 1.0;
                                        vec3 _8411 = vec3(0.0);
                                        vec2 _8425 = _8171 - vec2(0.5);
                                        for (;;)
                                        {
                                            if (!(_8408 < 8))
                                            {
                                                break;
                                            }
                                            if (_8409 <= 0.0)
                                            {
                                                break;
                                            }
                                            float _8439 = _8409;
                                            vec4 _8440 = textureLod(tex11, _8423, _8439);
                                            float _8567 = (0.25 + (0.0500000007450580596923828125 * _9534)) + (exp2(_8439) * _8420);
                                            float _8569 = abs(_8440.w - _9534);
                                            if (_8569 < (2.0 * _8567))
                                            {
                                                _8562 = clamp(2.0 - (_8569 / _8567), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _8562 = 0.0;
                                            }
                                            float _8447 = _8410;
                                            float _8448 = _8562 * _8447;
                                            vec3 _8452 = _8411 + (_8440.xyz * _8448);
                                            float _8454 = _8447 - _8448;
                                            if (_8454 <= 0.001000000047497451305389404296875)
                                            {
                                                _8406 = true;
                                                _8407 = _8452;
                                                break;
                                            }
                                            _8408++;
                                            _8409 -= 1.0;
                                            _8410 = _8454;
                                            _8411 = _8452;
                                            continue;
                                        }
                                        if (_8406)
                                        {
                                            break;
                                        }
                                        vec4 _8469 = textureLod(tex11, _8423, 0.0);
                                        vec4 _8412 = _8469;
                                        float _8584 = (0.25 + (0.0500000007450580596923828125 * _9534)) + _8420;
                                        float _8586 = abs(_8469.w - _9534);
                                        if (_8586 < (2.0 * _8584))
                                        {
                                            _8579 = clamp(2.0 - (_8586 / _8584), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _8579 = 0.0;
                                        }
                                        if (_8579 < 1.0)
                                        {
                                            vec2 _8475 = floor(_8425);
                                            vec2 _8476 = _8425 - _8475;
                                            int _8413 = 0;
                                            vec3 _8415 = vec3(0.0);
                                            float _8414 = 0.0;
                                            for (;;)
                                            {
                                                if (!(_8413 < 4))
                                                {
                                                    break;
                                                }
                                                int _8485 = _8413;
                                                vec2 _8491 = vec2(float(_8485 & 1), float(_8485 >> 1));
                                                vec2 _8494 = (_8475 + _8491) + vec2(0.5);
                                                vec4 _8502 = texelFetch(tex11, ivec2(int(_8494.x), int(_8494.y)), 0);
                                                vec2 _8506 = mix(vec2(1.0) - _8476, _8476, _8491);
                                                float _8601 = (0.25 + (0.0500000007450580596923828125 * _9534)) + _8420;
                                                float _8603 = abs(_8502.w - _9534);
                                                if (_8603 < (2.0 * _8601))
                                                {
                                                    _8596 = clamp(2.0 - (_8603 / _8601), 0.0, 1.0);
                                                }
                                                else
                                                {
                                                    _8596 = 0.0;
                                                }
                                                float _8512 = (_8506.x * _8506.y) * _8596;
                                                _8413++;
                                                _8415 += (_8502.xyz * _8512);
                                                _8414 += _8512;
                                                continue;
                                            }
                                            if (_8414 > 0.001000000047497451305389404296875)
                                            {
                                                vec4 _8532 = _8412;
                                                vec3 _8535 = mix(_8415 / vec3(_8414), _8532.xyz, vec3(_8579));
                                                vec4 _10057 = _8532;
                                                _10057.x = _8535.x;
                                                _10057.y = _8535.y;
                                                _10057.z = _8535.z;
                                                _8412 = _10057;
                                            }
                                        }
                                        _8406 = true;
                                        _8407 = _8411 + (_8412.xyz * _8410);
                                        break;
                                    } while(false);
                                    _8110++;
                                    _8109 += _8407;
                                    continue;
                                }
                                _8109 *= vec3(0.25);
                            }
                            else
                            {
                                _8199 = false;
                                vec3 _8200;
                                do
                                {
                                    float _8213 = 1.0 / ((DeferredDebug_1.gSsr.projection.y * 0.5) / (DeferredDebug_1.gSsr.viewport.w * max(_9534, 0.0500000007450580596923828125)));
                                    vec2 _8216 = _9533 / DeferredDebug_1.gSsr.target.xy;
                                    int _8201 = 0;
                                    float _8202 = clamp(log2(max(_8125, 1.0)), 0.0, DeferredDebug_1.gSsr.target.z);
                                    float _8203 = 1.0;
                                    vec3 _8204 = vec3(0.0);
                                    vec2 _8218 = _9533 - vec2(0.5);
                                    float _8355;
                                    for (;;)
                                    {
                                        if (!(_8201 < 8))
                                        {
                                            break;
                                        }
                                        if (_8202 <= 0.0)
                                        {
                                            break;
                                        }
                                        float _8232 = _8202;
                                        vec4 _8233 = textureLod(tex11, _8216, _8232);
                                        float _8360 = (0.25 + (0.0500000007450580596923828125 * _9534)) + (exp2(_8232) * _8213);
                                        float _8362 = abs(_8233.w - _9534);
                                        if (_8362 < (2.0 * _8360))
                                        {
                                            _8355 = clamp(2.0 - (_8362 / _8360), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _8355 = 0.0;
                                        }
                                        float _8240 = _8203;
                                        float _8241 = _8355 * _8240;
                                        vec3 _8245 = _8204 + (_8233.xyz * _8241);
                                        float _8247 = _8240 - _8241;
                                        if (_8247 <= 0.001000000047497451305389404296875)
                                        {
                                            _8199 = true;
                                            _8200 = _8245;
                                            break;
                                        }
                                        _8201++;
                                        _8202 -= 1.0;
                                        _8203 = _8247;
                                        _8204 = _8245;
                                        continue;
                                    }
                                    if (_8199)
                                    {
                                        break;
                                    }
                                    vec4 _8262 = textureLod(tex11, _8216, 0.0);
                                    vec4 _8205 = _8262;
                                    float _8377 = (0.25 + (0.0500000007450580596923828125 * _9534)) + _8213;
                                    float _8379 = abs(_8262.w - _9534);
                                    float _8372;
                                    if (_8379 < (2.0 * _8377))
                                    {
                                        _8372 = clamp(2.0 - (_8379 / _8377), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _8372 = 0.0;
                                    }
                                    if (_8372 < 1.0)
                                    {
                                        vec2 _8268 = floor(_8218);
                                        vec2 _8269 = _8218 - _8268;
                                        int _8206 = 0;
                                        vec3 _8208 = vec3(0.0);
                                        float _8207 = 0.0;
                                        float _8389;
                                        for (;;)
                                        {
                                            if (!(_8206 < 4))
                                            {
                                                break;
                                            }
                                            int _8278 = _8206;
                                            vec2 _8284 = vec2(float(_8278 & 1), float(_8278 >> 1));
                                            vec2 _8287 = (_8268 + _8284) + vec2(0.5);
                                            vec4 _8295 = texelFetch(tex11, ivec2(int(_8287.x), int(_8287.y)), 0);
                                            vec2 _8299 = mix(vec2(1.0) - _8269, _8269, _8284);
                                            float _8394 = (0.25 + (0.0500000007450580596923828125 * _9534)) + _8213;
                                            float _8396 = abs(_8295.w - _9534);
                                            if (_8396 < (2.0 * _8394))
                                            {
                                                _8389 = clamp(2.0 - (_8396 / _8394), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _8389 = 0.0;
                                            }
                                            float _8305 = (_8299.x * _8299.y) * _8389;
                                            _8206++;
                                            _8208 += (_8295.xyz * _8305);
                                            _8207 += _8305;
                                            continue;
                                        }
                                        if (_8207 > 0.001000000047497451305389404296875)
                                        {
                                            vec4 _8325 = _8205;
                                            vec3 _8328 = mix(_8208 / vec3(_8207), _8325.xyz, vec3(_8372));
                                            vec4 _10051 = _8325;
                                            _10051.x = _8328.x;
                                            _10051.y = _8328.y;
                                            _10051.z = _8328.z;
                                            _8205 = _10051;
                                        }
                                    }
                                    _8199 = true;
                                    _8200 = _8204 + (_8205.xyz * _8203);
                                    break;
                                } while(false);
                                _8109 = _8200;
                            }
                            _8108 = vec4(_8109, _9536);
                            break;
                        } while(false);
                        _7051 = vec4(_8108.xyz * _8108.w, _8108.w) * (1.0 - _7401);
                    }
                    else
                    {
                        _7051 = vec4(0.0);
                    }
                    if (_7401 > 0.0)
                    {
                        vec2 _7117 = floor(_7086) + vec2(0.5);
                        bool _7119 = (_3793 & 1024) != 0;
                        vec4 _8632;
                        do
                        {
                            vec2 _8650 = _7117 / DeferredDebug_1.gSsr.target.xy;
                            int _8633 = 0;
                            float _8634 = 1.0;
                            float _8635 = 0.0;
                            float _8636 = 0.0;
                            for (;;)
                            {
                                if (!(_8633 < 3))
                                {
                                    break;
                                }
                                int _8659 = _8633;
                                float _8664 = min(3.0 + (float(_8659) * 2.0), DeferredDebug_1.gSsrBlur.y);
                                float _8669 = _8634;
                                _8633++;
                                _8634 = _8669 * 0.0625;
                                _8635 += (textureLod(tex12, _8650, _8664).w * _8669);
                                _8636 += (textureLod(tex13, _8650, _8664).y * _8669);
                                continue;
                            }
                            if (_8635 <= 9.9999999747524270787835121154785e-07)
                            {
                                _8632 = vec4(0.0);
                                break;
                            }
                            float _8698 = (_8636 / _8635) * DeferredDebug_1.gSsr.params.z;
                            float _8700 = max(length(_7292), 0.0500000007450580596923828125);
                            float _8704 = _7292.z;
                            float _8881 = sqrt(max(_9652, 1.0));
                            vec2 _8711 = vec2(_9651 / _8881, _9651 * _8881) * ((_8698 * DeferredDebug_1.gSsr.fade.y) * ((DeferredDebug_1.gSsr.projection.y * 0.5) / (DeferredDebug_1.gSsr.viewport.w * max((_8704 * (_8700 + _8698)) / _8700, 0.0500000007450580596923828125))));
                            float _8714 = max(_8711.x, _8711.y);
                            float _8716 = DeferredDebug_1.gSsrBlur.x * 2.0;
                            float _8637;
                            if (_8714 > _8716)
                            {
                                _8637 = _8716 / _8714;
                            }
                            else
                            {
                                _8637 = 1.0;
                            }
                            vec2 _8724 = min(_8711, vec2(DeferredDebug_1.gSsrBlur.x)) * 2.0;
                            float _8735 = clamp(log2(max((0.4431134760379791259765625 * max(_8724.x, _8724.y)) / DeferredDebug_1.gSsrBlur.z, 1.0)), 0.0, DeferredDebug_1.gSsrBlur.y);
                            vec2 _8741 = DeferredDebug_1.gSsr.viewport.xy + (vec2(1.0) / DeferredDebug_1.gSsr.viewport.zw);
                            float _8743 = 0.100000001490116119384765625 + (0.0199999995529651641845703125 * _8704);
                            float _8745 = _7400 * 6.283185482025146484375;
                            int _8638 = 0;
                            vec4 _8640 = vec4(0.0);
                            float _8639 = 0.0;
                            bool _8641;
                            bool _8642;
                            bool _8643;
                            bool _8644;
                            vec3 _8927;
                            float _8941;
                            float _8942;
                            float _8986;
                            float _8987;
                            for (;;)
                            {
                                bool _8752_ladder_break = false;
                                do
                                {
                                    if (!(_8638 < 16))
                                    {
                                        _8752_ladder_break = true;
                                        break;
                                    }
                                    float _8760 = float(_8638) + 0.5;
                                    float _8765 = (float(_8638) * 2.3999631404876708984375) + _8745;
                                    vec2 _8772 = _7117 + (vec2(cos(_8765), sin(_8765)) * (_8724 * sqrt(_8760 * 0.0625)));
                                    float _8773 = _8772.x;
                                    if (_8773 < DeferredDebug_1.gSsr.viewport.x)
                                    {
                                        _8641 = true;
                                    }
                                    else
                                    {
                                        _8641 = _8772.y < DeferredDebug_1.gSsr.viewport.y;
                                    }
                                    if (_8641)
                                    {
                                        _8642 = true;
                                    }
                                    else
                                    {
                                        _8642 = _8773 >= _8741.x;
                                    }
                                    if (_8642)
                                    {
                                        _8643 = true;
                                    }
                                    else
                                    {
                                        _8643 = _8772.y >= _8741.y;
                                    }
                                    if (_8643)
                                    {
                                        break;
                                    }
                                    vec2 _8796 = floor(_8772) + vec2(0.5);
                                    vec4 _8804 = texelFetch(tex1, ivec2(int(_8796.x), int(_8796.y)), 0);
                                    int _8808 = int(_8804.w + 0.5);
                                    if ((_8808 & 3) != 1)
                                    {
                                        _8644 = true;
                                    }
                                    else
                                    {
                                        _8644 = ((_8808 & 1024) != 0) != _7119;
                                    }
                                    if (_8644)
                                    {
                                        break;
                                    }
                                    vec4 _8894 = texelFetch(tex11, ivec2(int(_8796.x), int(_8796.y)), 0);
                                    float _8896 = _8894.w;
                                    vec2 _8907 = (((_8796 - DeferredDebug_1.gSsr.viewport.xy) * DeferredDebug_1.gSsr.viewport.zw) * 2.0) - vec2(1.0);
                                    _8907.y = -_8907.y;
                                    if (_8804.z >= 1.5)
                                    {
                                        float _8990 = _8804.x;
                                        float _8995 = (1.0 - abs(_8990)) - abs(_8804.y);
                                        vec3 _8985 = vec3(_8990, _8804.y, _8995);
                                        if (_8995 < 0.0)
                                        {
                                            if (_8985.x >= 0.0)
                                            {
                                                _8986 = 1.0;
                                            }
                                            else
                                            {
                                                _8986 = -1.0;
                                            }
                                            if (_8985.y >= 0.0)
                                            {
                                                _8987 = 1.0;
                                            }
                                            else
                                            {
                                                _8987 = -1.0;
                                            }
                                            vec2 _9019 = (vec2(1.0) - abs(_8985.yx)) * vec2(_8986, _8987);
                                            vec3 _10068 = _8985;
                                            _10068.x = _9019.x;
                                            _10068.y = _9019.y;
                                            _8985 = _10068;
                                        }
                                        _8927 = normalize(_8985.xzy);
                                    }
                                    else
                                    {
                                        vec2 _8947 = (_8804.xy * 2.0) - vec2(1.0);
                                        float _8948 = _8947.x;
                                        float _8953 = (1.0 - abs(_8948)) - abs(_8947.y);
                                        vec3 _8940 = vec3(_8948, _8947.y, _8953);
                                        if (_8953 < 0.0)
                                        {
                                            if (_8940.x >= 0.0)
                                            {
                                                _8941 = 1.0;
                                            }
                                            else
                                            {
                                                _8941 = -1.0;
                                            }
                                            if (_8940.y >= 0.0)
                                            {
                                                _8942 = 1.0;
                                            }
                                            else
                                            {
                                                _8942 = -1.0;
                                            }
                                            vec2 _8977 = (vec2(1.0) - abs(_8940.yx)) * vec2(_8941, _8942);
                                            vec3 _10064 = _8940;
                                            _10064.x = _8977.x;
                                            _10064.y = _8977.y;
                                            _8940 = _10064;
                                        }
                                        _8927 = normalize(_8940);
                                    }
                                    float _8836 = (exp(_8760 * (-0.125)) * clamp(1.0 - (abs(dot(_7293, vec3(((_8907.x - DeferredDebug_1.gSsr.projection.z) * _8896) / DeferredDebug_1.gSsr.projection.x, ((_8907.y - DeferredDebug_1.gSsr.projection.w) * _8896) / DeferredDebug_1.gSsr.projection.y, _8896) - _7292)) / _8743), 0.0, 1.0)) * clamp((dot(_7293, _8927) - 0.800000011920928955078125) * 5.000000476837158203125, 0.0, 1.0);
                                    vec2 _8837 = _8772 / DeferredDebug_1.gSsr.target.xy;
                                    _8640 += (textureLod(tex12, _8837, _8735) * _8836);
                                    _8639 += (textureLod(tex13, _8837, _8735).x * _8836);
                                    break;
                                } while(false);
                                if (_8752_ladder_break)
                                {
                                    break;
                                }
                                _8638++;
                                continue;
                            }
                            if (_8639 <= 9.9999997473787516355514526367188e-05)
                            {
                                _8632 = vec4(0.0);
                                break;
                            }
                            _8632 = _8640 * (_8637 / _8639);
                            break;
                        } while(false);
                        _7051 += (_8632 * _7401);
                    }
                    vec3 _9031 = max(_7051.xyz, vec3(0.0)) * DeferredDebug_1.gGrid.w;
                    vec3 _9035;
                    do
                    {
                        float _9043 = max(_9031.x, max(_9031.y, _9031.z));
                        if (_9043 <= 1.0)
                        {
                            _9035 = _9031;
                            break;
                        }
                        _9035 = mix(_9031 / vec3(_9043), vec3(1.0), vec3(1.0 - (1.0 / ((0.5 * (_9043 - 1.0)) + 1.0))));
                        break;
                    } while(false);
                    vec3 _9096 = clamp(_9035, vec3(0.0), vec3(1.0));
                    vec3 _9064 = _9096 * 12.9200000762939453125;
                    vec3 _9068 = (pow(_9096, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _9058;
                    if (_9096.x <= 0.003130800090730190277099609375)
                    {
                        _9058 = _9064.x;
                    }
                    else
                    {
                        _9058 = _9068.x;
                    }
                    float _9059;
                    if (_9096.y <= 0.003130800090730190277099609375)
                    {
                        _9059 = _9064.y;
                    }
                    else
                    {
                        _9059 = _9068.y;
                    }
                    float _9060;
                    if (_9096.z <= 0.003130800090730190277099609375)
                    {
                        _9060 = _9064.z;
                    }
                    else
                    {
                        _9060 = _9068.z;
                    }
                    _7049 = (vec3(0.300000011920928955078125, 0.0, 0.0) * (1.0 - _7051.w)) + vec3(_9058, _9059, _9060);
                    break;
                } while(false);
                _3780 = _7049;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 20)
            {
                vec3 _9098;
                do
                {
                    vec2 _9207;
                    do
                    {
                        float _9219 = DeferredDebug_1.gClusters.z / max(DeferredDebug_1.gClusters.w, 1.0);
                        vec2 _9208 = uv;
                        if (_9219 > 1.0)
                        {
                            vec2 _10074 = _9208;
                            _10074.x = ((uv.x - 0.5) * _9219) + 0.5;
                            _9208 = _10074;
                        }
                        else
                        {
                            vec2 _10072 = _9208;
                            _10072.y = ((uv.y - 0.5) / _9219) + 0.5;
                            _9208 = _10072;
                        }
                        bool _9209;
                        if (_9208.x < 0.0)
                        {
                            _9209 = true;
                        }
                        else
                        {
                            _9209 = _9208.y < 0.0;
                        }
                        if (_9209)
                        {
                            _9209 = true;
                        }
                        else
                        {
                            _9209 = _9208.x > 1.0;
                        }
                        if (_9209)
                        {
                            _9209 = true;
                        }
                        else
                        {
                            _9209 = _9208.y > 1.0;
                        }
                        if (_9209)
                        {
                            _9207 = vec2(-1.0);
                            break;
                        }
                        _9207 = _9208;
                        break;
                    } while(false);
                    bool _9099;
                    if (DeferredDebug_1.gEnv.x > 0.0)
                    {
                        if (false)
                        {
                            _9099 = true;
                        }
                        else
                        {
                            _9099 = DeferredDebug_1.gEnv.w > 0.0;
                        }
                    }
                    else
                    {
                        _9099 = false;
                    }
                    bool _9100;
                    if (!_9099)
                    {
                        _9100 = true;
                    }
                    else
                    {
                        _9100 = _9207.x < 0.0;
                    }
                    if (_9100)
                    {
                        float _9102;
                        if (!_9099)
                        {
                            _9102 = 0.100000001490116119384765625;
                        }
                        else
                        {
                            _9102 = 0.0;
                        }
                        _9098 = vec3(_9102);
                        break;
                    }
                    float _9139 = _9207.x * 4.0;
                    float _9142 = (_9207.y * 4.0) - 0.5;
                    int _9145 = int(floor(_9139));
                    int _9147 = int(floor(_9142));
                    int _9101;
                    if (_9147 == 1)
                    {
                        if (_9145 == 0)
                        {
                            _9101 = 1;
                        }
                        else
                        {
                            if (_9145 == 1)
                            {
                                _9101 = 4;
                            }
                            else
                            {
                                if (_9145 == 2)
                                {
                                    _9101 = 0;
                                }
                                else
                                {
                                    _9101 = 5;
                                }
                            }
                        }
                    }
                    else
                    {
                        bool _9150 = _9145 == 1;
                        if (_9150)
                        {
                            _9099 = _9147 == 0;
                        }
                        else
                        {
                            _9099 = false;
                        }
                        if (_9099)
                        {
                            _9101 = 2;
                        }
                        else
                        {
                            if (_9150)
                            {
                                _9099 = _9147 == 2;
                            }
                            else
                            {
                                _9099 = false;
                            }
                            if (_9099)
                            {
                                _9101 = 3;
                            }
                            else
                            {
                                _9101 = -1;
                            }
                        }
                    }
                    if (_9101 < 0)
                    {
                        _9099 = true;
                    }
                    else
                    {
                        _9099 = _9142 < 0.0;
                    }
                    if (_9099)
                    {
                        _9098 = vec3(0.0500000007450580596923828125);
                        break;
                    }
                    vec2 _9191 = fract(vec2(_9139, _9142));
                    vec3 _9269;
                    vec3 _9270;
                    vec3 _9271;
                    if (_9101 == 0)
                    {
                        _9269 = vec3(1.0, 0.0, 0.0);
                        _9270 = vec3(0.0, 0.0, -1.0);
                        _9271 = vec3(0.0, 1.0, 0.0);
                    }
                    else
                    {
                        if (_9101 == 1)
                        {
                            _9269 = vec3(-1.0, 0.0, 0.0);
                            _9270 = vec3(0.0, 0.0, 1.0);
                            _9271 = vec3(0.0, 1.0, 0.0);
                        }
                        else
                        {
                            if (_9101 == 2)
                            {
                                _9269 = vec3(0.0, 1.0, 0.0);
                                _9270 = vec3(1.0, 0.0, 0.0);
                                _9271 = vec3(0.0, 0.0, -1.0);
                            }
                            else
                            {
                                if (_9101 == 3)
                                {
                                    _9269 = vec3(0.0, -1.0, 0.0);
                                    _9270 = vec3(1.0, 0.0, 0.0);
                                    _9271 = vec3(0.0, 0.0, 1.0);
                                }
                                else
                                {
                                    if (_9101 == 5)
                                    {
                                        _9269 = vec3(0.0, 0.0, -1.0);
                                        _9270 = vec3(-1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        _9269 = vec3(0.0, 0.0, 1.0);
                                        _9270 = vec3(1.0, 0.0, 0.0);
                                    }
                                    _9271 = vec3(0.0, 1.0, 0.0);
                                }
                            }
                        }
                    }
                    vec3 _9302 = (_9269 + (_9270 * ((_9191.x * 2.0) - 1.0))) + (_9271 * (1.0 - (_9191.y * 2.0)));
                    vec4 _9312;
                    do
                    {
                        if (true)
                        {
                            _9312 = textureLod(tex14, _9302, DeferredDebug_1.gEnv.y);
                            break;
                        }
                        _9312 = textureLod(tex10, _9302, DeferredDebug_1.gEnv.y);
                        break;
                    } while(false);
                    vec3 _9329 = max(_9312.xyz, vec3(0.0)) * DeferredDebug_1.gGrid.w;
                    vec3 _9333;
                    do
                    {
                        float _9341 = max(_9329.x, max(_9329.y, _9329.z));
                        if (_9341 <= 1.0)
                        {
                            _9333 = _9329;
                            break;
                        }
                        _9333 = mix(_9329 / vec3(_9341), vec3(1.0), vec3(1.0 - (1.0 / ((0.5 * (_9341 - 1.0)) + 1.0))));
                        break;
                    } while(false);
                    vec3 _9394 = clamp(_9333, vec3(0.0), vec3(1.0));
                    vec3 _9362 = _9394 * 12.9200000762939453125;
                    vec3 _9366 = (pow(_9394, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _9356;
                    if (_9394.x <= 0.003130800090730190277099609375)
                    {
                        _9356 = _9362.x;
                    }
                    else
                    {
                        _9356 = _9366.x;
                    }
                    float _9357;
                    if (_9394.y <= 0.003130800090730190277099609375)
                    {
                        _9357 = _9362.y;
                    }
                    else
                    {
                        _9357 = _9366.y;
                    }
                    float _9358;
                    if (_9394.z <= 0.003130800090730190277099609375)
                    {
                        _9358 = _9362.z;
                    }
                    else
                    {
                        _9358 = _9366.z;
                    }
                    _9098 = vec3(_9356, _9357, _9358);
                    break;
                } while(false);
                _3780 = _9098;
                break;
            }
            vec4 _3944 = texture(tex4, uv);
            vec3 _3951 = max(_3944.xyz, vec3(0.0)) * DeferredDebug_1.gGrid.w;
            if (DeferredDebug_1.gTiles.data[index].x == 9)
            {
                vec3 _9398 = max(_3951, vec3(0.0)) * 1.0;
                vec3 _9402;
                do
                {
                    float _9410 = max(_9398.x, max(_9398.y, _9398.z));
                    if (_9410 <= 1.0)
                    {
                        _9402 = _9398;
                        break;
                    }
                    _9402 = mix(_9398 / vec3(_9410), vec3(1.0), vec3(1.0 - (1.0 / ((0.5 * (_9410 - 1.0)) + 1.0))));
                    break;
                } while(false);
                vec3 _9463 = clamp(_9402, vec3(0.0), vec3(1.0));
                vec3 _9431 = _9463 * 12.9200000762939453125;
                vec3 _9435 = (pow(_9463, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                float _9425;
                if (_9463.x <= 0.003130800090730190277099609375)
                {
                    _9425 = _9431.x;
                }
                else
                {
                    _9425 = _9435.x;
                }
                float _9426;
                if (_9463.y <= 0.003130800090730190277099609375)
                {
                    _9426 = _9431.y;
                }
                else
                {
                    _9426 = _9435.y;
                }
                float _9427;
                if (_9463.z <= 0.003130800090730190277099609375)
                {
                    _9427 = _9431.z;
                }
                else
                {
                    _9427 = _9435.z;
                }
                _3780 = vec3(_9425, _9426, _9427);
                break;
            }
            float _3960 = max(_3951.x, max(_3951.y, _3951.z));
            if (_3960 <= 1.0)
            {
                vec3 _9502 = clamp(_3951, vec3(0.0), vec3(1.0));
                vec3 _9470 = _9502 * 12.9200000762939453125;
                vec3 _9474 = (pow(_9502, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                float _9464;
                if (_9502.x <= 0.003130800090730190277099609375)
                {
                    _9464 = _9470.x;
                }
                else
                {
                    _9464 = _9474.x;
                }
                float _9465;
                if (_9502.y <= 0.003130800090730190277099609375)
                {
                    _9465 = _9470.y;
                }
                else
                {
                    _9465 = _9474.y;
                }
                float _9466;
                if (_9502.z <= 0.003130800090730190277099609375)
                {
                    _9466 = _9470.z;
                }
                else
                {
                    _9466 = _9474.z;
                }
                _3780 = vec3(0.4000000059604644775390625 * dot(vec3(_9464, _9465, _9466), vec3(0.2125999927520751953125, 0.715200006961822509765625, 0.072200000286102294921875)));
                break;
            }
            if (_3960 <= 2.0)
            {
                _3780 = vec3(1.0, 1.0, 0.0);
                break;
            }
            if (_3960 <= 4.0)
            {
                _3780 = vec3(1.0, 0.5, 0.0);
                break;
            }
            if (_3960 <= 8.0)
            {
                _3781 = vec3(1.0, 0.0, 0.0);
            }
            else
            {
                _3781 = vec3(1.0, 0.0, 1.0);
            }
            _3780 = _3781;
            break;
        } while(false);
        rhi_FragColor = vec4(_3780, 1.0);
        break;
    } while(false);
}

