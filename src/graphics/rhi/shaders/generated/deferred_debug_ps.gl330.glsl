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
    vec4 gTonemap;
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
    bool _8448 = false;
    bool _8241 = false;
    bool _6829 = false;
    bool _6622 = false;
    bool _4308 = false;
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
        vec3 _3797;
        do
        {
            vec4 _3803 = texture(tex0, uv);
            vec4 _3806 = texture(tex1, uv);
            int _3810 = int(_3806.w + 0.5);
            int _3811 = _3810 & 3;
            bool _3813 = (_3811 & 1) != 0;
            bool _3814 = _3811 == 2;
            if (DeferredDebug_1.gTiles.data[index].x == 0)
            {
                vec3 _4042 = clamp(_3803.xyz, vec3(0.0), vec3(1.0));
                vec3 _4010 = _4042 * 12.9200000762939453125;
                vec3 _4014 = (pow(_4042, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                float _4004;
                if (_4042.x <= 0.003130800090730190277099609375)
                {
                    _4004 = _4010.x;
                }
                else
                {
                    _4004 = _4014.x;
                }
                float _4005;
                if (_4042.y <= 0.003130800090730190277099609375)
                {
                    _4005 = _4010.y;
                }
                else
                {
                    _4005 = _4014.y;
                }
                float _4006;
                if (_4042.z <= 0.003130800090730190277099609375)
                {
                    _4006 = _4010.z;
                }
                else
                {
                    _4006 = _4014.z;
                }
                _3797 = vec3(_4004, _4005, _4006);
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 1)
            {
                _3797 = vec3(_3803.w);
                break;
            }
            vec3 _3798;
            if (DeferredDebug_1.gTiles.data[index].x == 2)
            {
                if (_3814)
                {
                    _3798 = vec3(0.0);
                }
                else
                {
                    vec3 _4046;
                    if (_3806.z >= 1.5)
                    {
                        float _4109 = _3806.x;
                        float _4114 = (1.0 - abs(_4109)) - abs(_3806.y);
                        vec3 _4104 = vec3(_4109, _3806.y, _4114);
                        if (_4114 < 0.0)
                        {
                            float _4105;
                            if (_4104.x >= 0.0)
                            {
                                _4105 = 1.0;
                            }
                            else
                            {
                                _4105 = -1.0;
                            }
                            float _4106;
                            if (_4104.y >= 0.0)
                            {
                                _4106 = 1.0;
                            }
                            else
                            {
                                _4106 = -1.0;
                            }
                            vec2 _4138 = (vec2(1.0) - abs(_4104.yx)) * vec2(_4105, _4106);
                            vec3 _10068 = _4104;
                            _10068.x = _4138.x;
                            _10068.y = _4138.y;
                            _4104 = _10068;
                        }
                        _4046 = normalize(_4104.xzy);
                    }
                    else
                    {
                        vec2 _4066 = (_3806.xy * 2.0) - vec2(1.0);
                        float _4067 = _4066.x;
                        float _4072 = (1.0 - abs(_4067)) - abs(_4066.y);
                        vec3 _4059 = vec3(_4067, _4066.y, _4072);
                        if (_4072 < 0.0)
                        {
                            float _4060;
                            if (_4059.x >= 0.0)
                            {
                                _4060 = 1.0;
                            }
                            else
                            {
                                _4060 = -1.0;
                            }
                            float _4061;
                            if (_4059.y >= 0.0)
                            {
                                _4061 = 1.0;
                            }
                            else
                            {
                                _4061 = -1.0;
                            }
                            vec2 _4096 = (vec2(1.0) - abs(_4059.yx)) * vec2(_4060, _4061);
                            vec3 _10064 = _4059;
                            _10064.x = _4096.x;
                            _10064.y = _4096.y;
                            _4059 = _10064;
                        }
                        _4046 = normalize(_4059);
                    }
                    _3798 = (_4046 * 0.5) + vec3(0.5);
                }
                _3797 = _3798;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 3)
            {
                if (_3814)
                {
                    _3798 = vec3(0.0);
                }
                else
                {
                    float _3840 = _3806.z;
                    float _4151;
                    do
                    {
                        if (_3840 >= 1.5)
                        {
                            _4151 = _3840 - 2.0;
                            break;
                        }
                        float _4152;
                        if (_3840 < 0.0)
                        {
                            _4152 = (-1.0) - _3840;
                        }
                        else
                        {
                            _4152 = _3840;
                        }
                        _4151 = _4152;
                        break;
                    } while(false);
                    _3798 = vec3(_4151);
                }
                _3797 = _3798;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 4)
            {
                if (_3814)
                {
                    _3797 = vec3(0.25, 0.5, 1.0);
                    break;
                }
                if (!_3813)
                {
                    _3797 = vec3(0.5);
                    break;
                }
                if (_3811 == 3)
                {
                    _3797 = vec3(0.100000001490116119384765625, 0.60000002384185791015625, 0.550000011920928955078125);
                    break;
                }
                if ((_3810 & 1024) != 0)
                {
                    _3797 = vec3(0.20000000298023223876953125, 0.4000000059604644775390625, 1.0);
                    break;
                }
                if (_3803.w > 0.0)
                {
                    _3798 = vec3(1.0, 0.85000002384185791015625, 0.100000001490116119384765625);
                }
                else
                {
                    _3798 = vec3(0.20000000298023223876953125, 0.800000011920928955078125, 0.20000000298023223876953125);
                }
                _3797 = _3798;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 5)
            {
                _3797 = texture(tex2, uv).xyz;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 6)
            {
                _3797 = vec3(texture(tex2, uv).w);
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 7)
            {
                _3797 = vec3(sqrt(clamp((DeferredDebug_1.gDepth.y / (texture(tex3, uv).x - DeferredDebug_1.gDepth.x)) / DeferredDebug_1.gDepth.z, 0.0, 1.0)));
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 8)
            {
                if (!_3813)
                {
                    _3797 = vec3(0.0);
                    break;
                }
                int _3911 = (_3810 >> 2) & 255;
                if (_3911 == 0)
                {
                    _3798 = vec3(0.300000011920928955078125);
                }
                else
                {
                    float _4186;
                    if ((_3911 & 1) != 0)
                    {
                        _4186 = 1.0;
                    }
                    else
                    {
                        _4186 = 0.60000002384185791015625;
                    }
                    _3798 = clamp(abs((fract(vec3(fract(float(_3911) * 0.61803400516510009765625)) + vec3(0.0, 0.666666686534881591796875, 0.3333333432674407958984375)) * 6.0) - vec3(3.0)) - vec3(1.0), vec3(0.0), vec3(1.0)) * _4186;
                }
                _3797 = _3798;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 11)
            {
                vec3 _4216;
                do
                {
                    if (_3814)
                    {
                        _4216 = vec3(0.0);
                        break;
                    }
                    vec4 _4228 = texture(tex3, uv);
                    vec2 _4244 = ((uv * DeferredDebug_1.gClusters.zw) - DeferredDebug_1.gViewport.xy) * DeferredDebug_1.gViewport.zw;
                    uint _4254 = texelFetch(tex5, ivec2((clamp(int(_4244.y * 9.0), 0, 8) * 16) + clamp(int(_4244.x * 16.0), 0, 15), clamp(int(floor(log(max(DeferredDebug_1.gDepth.y / (_4228.x - DeferredDebug_1.gDepth.x), 9.9999999747524270787835121154785e-07) / DeferredDebug_1.gClusters.y) * DeferredDebug_1.gClusters.x)), 0, 23)), 0).x & 4095u;
                    if (_4254 == 0u)
                    {
                        _4216 = vec3(0.0);
                        break;
                    }
                    if (_4254 >= 256u)
                    {
                        _4216 = vec3(1.0, 0.0, 1.0);
                        break;
                    }
                    float _4264 = clamp(float(_4254) * 0.03125, 0.0, 1.0);
                    vec3 _4217;
                    if (_4264 < 0.5)
                    {
                        _4217 = mix(vec3(0.0, 0.20000000298023223876953125, 1.0), vec3(0.0, 1.0, 0.20000000298023223876953125), vec3(_4264 * 2.0));
                    }
                    else
                    {
                        _4217 = mix(vec3(0.0, 1.0, 0.20000000298023223876953125), vec3(1.0, 0.0, 0.0), vec3((_4264 * 2.0) - 1.0));
                    }
                    _4216 = _4217;
                    break;
                } while(false);
                _3797 = _4216;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 12)
            {
                _4308 = false;
                vec3 _4309;
                do
                {
                    if (DeferredDebug_1.gShadow.x <= 0.0)
                    {
                        _4308 = true;
                        _4309 = vec3(0.100000001490116119384765625);
                        break;
                    }
                    float _4332 = DeferredDebug_1.gClusters.z / max(DeferredDebug_1.gClusters.w, 1.0);
                    vec2 _4310 = uv;
                    if (_4332 > 1.0)
                    {
                        vec2 _10074 = _4310;
                        _10074.x = ((uv.x - 0.5) * _4332) + 0.5;
                        _4310 = _10074;
                    }
                    else
                    {
                        vec2 _10072 = _4310;
                        _10072.y = ((uv.y - 0.5) / _4332) + 0.5;
                        _4310 = _10072;
                    }
                    bool _4311;
                    if (_4310.x < 0.0)
                    {
                        _4311 = true;
                    }
                    else
                    {
                        _4311 = _4310.y < 0.0;
                    }
                    if (_4311)
                    {
                        _4311 = true;
                    }
                    else
                    {
                        _4311 = _4310.x > 1.0;
                    }
                    if (_4311)
                    {
                        _4311 = true;
                    }
                    else
                    {
                        _4311 = _4310.y > 1.0;
                    }
                    if (_4311)
                    {
                        _4308 = true;
                        _4309 = vec3(0.0);
                        break;
                    }
                    vec2 _4376 = fract(_4310 * 4.0);
                    float _4387 = 6.0 / max(DeferredDebug_1.gGrid.z * min(DeferredDebug_1.gClusters.z, DeferredDebug_1.gClusters.w), 1.0);
                    if (_4376.x < _4387)
                    {
                        _4311 = true;
                    }
                    else
                    {
                        _4311 = _4376.y < _4387;
                    }
                    if (_4311)
                    {
                        _4308 = true;
                        _4309 = vec3(0.5);
                        break;
                    }
                    vec4 _4400 = texture(tex6, _4310);
                    float _4401 = _4400.x;
                    int _4312 = 0;
                    bool _4405 = _4401 >= 1.0;
                    bool _4313;
                    bool _4314;
                    for (;;)
                    {
                        if (!(_4312 < 16))
                        {
                            break;
                        }
                        if (_4312 >= int(DeferredDebug_1.gShadow.y))
                        {
                            break;
                        }
                        if (_4310.x >= DeferredDebug_1.gShadowRect.data[_4312].x)
                        {
                            _4311 = _4310.y >= DeferredDebug_1.gShadowRect.data[_4312].y;
                        }
                        else
                        {
                            _4311 = false;
                        }
                        if (_4311)
                        {
                            _4313 = _4310.x <= DeferredDebug_1.gShadowRect.data[_4312].z;
                        }
                        else
                        {
                            _4313 = false;
                        }
                        if (_4313)
                        {
                            _4314 = _4310.y <= DeferredDebug_1.gShadowRect.data[_4312].w;
                        }
                        else
                        {
                            _4314 = false;
                        }
                        if (_4314)
                        {
                            if (_4405)
                            {
                                _4308 = true;
                                _4309 = vec3(0.3499999940395355224609375, 0.0, 0.0);
                                break;
                            }
                            float _4466 = DeferredDebug_1.gShadowRange.data[_4312].y - DeferredDebug_1.gShadowRange.data[_4312].x;
                            _4308 = true;
                            _4309 = vec3(sqrt(clamp((((DeferredDebug_1.gShadowRange.data[_4312].x * DeferredDebug_1.gShadowRange.data[_4312].y) / (DeferredDebug_1.gShadowRange.data[_4312].y - (_4401 * _4466))) - DeferredDebug_1.gShadowRange.data[_4312].x) / max(_4466, 9.9999997473787516355514526367188e-05), 0.0, 1.0)));
                            break;
                        }
                        _4312++;
                        continue;
                    }
                    if (_4308)
                    {
                        break;
                    }
                    float _4315;
                    if (_4401 < 1.0)
                    {
                        _4315 = 0.20000000298023223876953125;
                    }
                    else
                    {
                        _4315 = 0.0;
                    }
                    _4308 = true;
                    _4309 = vec3(0.0, 0.0, 0.25) + vec3(_4315);
                    break;
                } while(false);
                _3797 = _4309;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 13)
            {
                vec3 _4506;
                do
                {
                    int _4517 = int(DeferredDebug_1.gShadow.w + 0.5);
                    vec2 _4586;
                    do
                    {
                        float _4598 = DeferredDebug_1.gClusters.z / max(DeferredDebug_1.gClusters.w, 1.0);
                        vec2 _4587 = uv;
                        if (_4598 > 1.0)
                        {
                            vec2 _10078 = _4587;
                            _10078.x = ((uv.x - 0.5) * _4598) + 0.5;
                            _4587 = _10078;
                        }
                        else
                        {
                            vec2 _10076 = _4587;
                            _10076.y = ((uv.y - 0.5) / _4598) + 0.5;
                            _4587 = _10076;
                        }
                        bool _4588;
                        if (_4587.x < 0.0)
                        {
                            _4588 = true;
                        }
                        else
                        {
                            _4588 = _4587.y < 0.0;
                        }
                        if (_4588)
                        {
                            _4588 = true;
                        }
                        else
                        {
                            _4588 = _4587.x > 1.0;
                        }
                        if (_4588)
                        {
                            _4588 = true;
                        }
                        else
                        {
                            _4588 = _4587.y > 1.0;
                        }
                        if (_4588)
                        {
                            _4586 = vec2(-1.0);
                            break;
                        }
                        _4586 = _4587;
                        break;
                    } while(false);
                    bool _4519 = _4517 <= 0;
                    bool _4507;
                    if (_4519)
                    {
                        _4507 = true;
                    }
                    else
                    {
                        _4507 = _4586.x < 0.0;
                    }
                    if (_4507)
                    {
                        float _4509;
                        if (_4519)
                        {
                            _4509 = 0.100000001490116119384765625;
                        }
                        else
                        {
                            _4509 = 0.0;
                        }
                        _4506 = vec3(_4509);
                        break;
                    }
                    vec2 _4533 = _4586 * 2.0;
                    int _4541 = (int(floor(_4533.y)) * 2) + int(floor(_4533.x));
                    vec2 _4542 = fract(_4533);
                    float _4554 = 4.0 / max(DeferredDebug_1.gGrid.z * min(DeferredDebug_1.gClusters.z, DeferredDebug_1.gClusters.w), 1.0);
                    if (_4542.x < _4554)
                    {
                        _4507 = true;
                    }
                    else
                    {
                        _4507 = _4542.y < _4554;
                    }
                    if (_4507)
                    {
                        _4506 = vec3(0.5);
                        break;
                    }
                    if (_4541 >= _4517)
                    {
                        _4506 = vec3(0.1500000059604644775390625);
                        break;
                    }
                    vec4 _4572 = texture(tex7, vec3(_4542, float(_4541)));
                    float _4574 = _4572.x;
                    vec3 _4508;
                    if (_4574 >= 1.0)
                    {
                        _4508 = vec3(0.3499999940395355224609375, 0.0, 0.0);
                    }
                    else
                    {
                        _4508 = vec3(sqrt(clamp(_4574, 0.0, 1.0)));
                    }
                    _4506 = _4508;
                    break;
                } while(false);
                _3797 = _4506;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 14)
            {
                vec3 _4652;
                do
                {
                    vec2 _4761;
                    do
                    {
                        float _4773 = DeferredDebug_1.gClusters.z / max(DeferredDebug_1.gClusters.w, 1.0);
                        vec2 _4762 = uv;
                        if (_4773 > 1.0)
                        {
                            vec2 _10082 = _4762;
                            _10082.x = ((uv.x - 0.5) * _4773) + 0.5;
                            _4762 = _10082;
                        }
                        else
                        {
                            vec2 _10080 = _4762;
                            _10080.y = ((uv.y - 0.5) / _4773) + 0.5;
                            _4762 = _10080;
                        }
                        bool _4763;
                        if (_4762.x < 0.0)
                        {
                            _4763 = true;
                        }
                        else
                        {
                            _4763 = _4762.y < 0.0;
                        }
                        if (_4763)
                        {
                            _4763 = true;
                        }
                        else
                        {
                            _4763 = _4762.x > 1.0;
                        }
                        if (_4763)
                        {
                            _4763 = true;
                        }
                        else
                        {
                            _4763 = _4762.y > 1.0;
                        }
                        if (_4763)
                        {
                            _4761 = vec2(-1.0);
                            break;
                        }
                        _4761 = _4762;
                        break;
                    } while(false);
                    bool _4653;
                    if (DeferredDebug_1.gEnv.x > 0.0)
                    {
                        if (true)
                        {
                            _4653 = true;
                        }
                        else
                        {
                            _4653 = DeferredDebug_1.gEnv.w > 0.0;
                        }
                    }
                    else
                    {
                        _4653 = false;
                    }
                    bool _4654;
                    if (!_4653)
                    {
                        _4654 = true;
                    }
                    else
                    {
                        _4654 = _4761.x < 0.0;
                    }
                    if (_4654)
                    {
                        float _4656;
                        if (!_4653)
                        {
                            _4656 = 0.100000001490116119384765625;
                        }
                        else
                        {
                            _4656 = 0.0;
                        }
                        _4652 = vec3(_4656);
                        break;
                    }
                    float _4693 = _4761.x * 4.0;
                    float _4696 = (_4761.y * 4.0) - 0.5;
                    int _4699 = int(floor(_4693));
                    int _4701 = int(floor(_4696));
                    int _4655;
                    if (_4701 == 1)
                    {
                        if (_4699 == 0)
                        {
                            _4655 = 1;
                        }
                        else
                        {
                            if (_4699 == 1)
                            {
                                _4655 = 4;
                            }
                            else
                            {
                                if (_4699 == 2)
                                {
                                    _4655 = 0;
                                }
                                else
                                {
                                    _4655 = 5;
                                }
                            }
                        }
                    }
                    else
                    {
                        bool _4704 = _4699 == 1;
                        if (_4704)
                        {
                            _4653 = _4701 == 0;
                        }
                        else
                        {
                            _4653 = false;
                        }
                        if (_4653)
                        {
                            _4655 = 2;
                        }
                        else
                        {
                            if (_4704)
                            {
                                _4653 = _4701 == 2;
                            }
                            else
                            {
                                _4653 = false;
                            }
                            if (_4653)
                            {
                                _4655 = 3;
                            }
                            else
                            {
                                _4655 = -1;
                            }
                        }
                    }
                    if (_4655 < 0)
                    {
                        _4653 = true;
                    }
                    else
                    {
                        _4653 = _4696 < 0.0;
                    }
                    if (_4653)
                    {
                        _4652 = vec3(0.0500000007450580596923828125);
                        break;
                    }
                    vec2 _4745 = fract(vec2(_4693, _4696));
                    vec3 _4823;
                    vec3 _4824;
                    vec3 _4825;
                    if (_4655 == 0)
                    {
                        _4823 = vec3(1.0, 0.0, 0.0);
                        _4824 = vec3(0.0, 0.0, -1.0);
                        _4825 = vec3(0.0, 1.0, 0.0);
                    }
                    else
                    {
                        if (_4655 == 1)
                        {
                            _4823 = vec3(-1.0, 0.0, 0.0);
                            _4824 = vec3(0.0, 0.0, 1.0);
                            _4825 = vec3(0.0, 1.0, 0.0);
                        }
                        else
                        {
                            if (_4655 == 2)
                            {
                                _4823 = vec3(0.0, 1.0, 0.0);
                                _4824 = vec3(1.0, 0.0, 0.0);
                                _4825 = vec3(0.0, 0.0, -1.0);
                            }
                            else
                            {
                                if (_4655 == 3)
                                {
                                    _4823 = vec3(0.0, -1.0, 0.0);
                                    _4824 = vec3(1.0, 0.0, 0.0);
                                    _4825 = vec3(0.0, 0.0, 1.0);
                                }
                                else
                                {
                                    if (_4655 == 5)
                                    {
                                        _4823 = vec3(0.0, 0.0, -1.0);
                                        _4824 = vec3(-1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        _4823 = vec3(0.0, 0.0, 1.0);
                                        _4824 = vec3(1.0, 0.0, 0.0);
                                    }
                                    _4825 = vec3(0.0, 1.0, 0.0);
                                }
                            }
                        }
                    }
                    vec3 _4856 = (_4823 + (_4824 * ((_4745.x * 2.0) - 1.0))) + (_4825 * (1.0 - (_4745.y * 2.0)));
                    vec4 _4865;
                    do
                    {
                        if (false)
                        {
                            _4865 = textureLod(tex14, _4856, DeferredDebug_1.gEnv.y);
                            break;
                        }
                        _4865 = textureLod(tex10, _4856, DeferredDebug_1.gEnv.y);
                        break;
                    } while(false);
                    vec3 _4883 = max(_4865.xyz, vec3(0.0)) * DeferredDebug_1.gTonemap.x;
                    vec3 _4889;
                    do
                    {
                        float _4897 = max(_4883.x, max(_4883.y, _4883.z));
                        if (_4897 <= DeferredDebug_1.gTonemap.y)
                        {
                            _4889 = _4883;
                            break;
                        }
                        float _4901 = 1.0 - DeferredDebug_1.gTonemap.y;
                        float _4907 = 1.0 - ((_4901 * _4901) / max((_4897 - DeferredDebug_1.gTonemap.y) + _4901, 9.9999999747524270787835121154785e-07));
                        _4889 = mix(_4883 * (_4907 / _4897), vec3(_4907), vec3(1.0 - (1.0 / ((DeferredDebug_1.gTonemap.z * (_4897 - _4907)) + 1.0))));
                        break;
                    } while(false);
                    vec3 _4958 = clamp(_4889, vec3(0.0), vec3(1.0));
                    vec3 _4926 = _4958 * 12.9200000762939453125;
                    vec3 _4930 = (pow(_4958, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _4920;
                    if (_4958.x <= 0.003130800090730190277099609375)
                    {
                        _4920 = _4926.x;
                    }
                    else
                    {
                        _4920 = _4930.x;
                    }
                    float _4921;
                    if (_4958.y <= 0.003130800090730190277099609375)
                    {
                        _4921 = _4926.y;
                    }
                    else
                    {
                        _4921 = _4930.y;
                    }
                    float _4922;
                    if (_4958.z <= 0.003130800090730190277099609375)
                    {
                        _4922 = _4926.z;
                    }
                    else
                    {
                        _4922 = _4930.z;
                    }
                    _4652 = vec3(_4920, _4921, _4922);
                    break;
                } while(false);
                _3797 = _4652;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 15)
            {
                vec3 _4960;
                do
                {
                    vec2 _5031;
                    do
                    {
                        float _5043 = DeferredDebug_1.gClusters.z / max(DeferredDebug_1.gClusters.w, 1.0);
                        vec2 _5032 = uv;
                        if (_5043 > 1.0)
                        {
                            vec2 _10086 = _5032;
                            _10086.x = ((uv.x - 0.5) * _5043) + 0.5;
                            _5032 = _10086;
                        }
                        else
                        {
                            vec2 _10084 = _5032;
                            _10084.y = ((uv.y - 0.5) / _5043) + 0.5;
                            _5032 = _10084;
                        }
                        bool _5033;
                        if (_5032.x < 0.0)
                        {
                            _5033 = true;
                        }
                        else
                        {
                            _5033 = _5032.y < 0.0;
                        }
                        if (_5033)
                        {
                            _5033 = true;
                        }
                        else
                        {
                            _5033 = _5032.x > 1.0;
                        }
                        if (_5033)
                        {
                            _5033 = true;
                        }
                        else
                        {
                            _5033 = _5032.y > 1.0;
                        }
                        if (_5033)
                        {
                            _5031 = vec2(-1.0);
                            break;
                        }
                        _5031 = _5032;
                        break;
                    } while(false);
                    bool _4961;
                    if (DeferredDebug_1.gEnv.x <= 0.0)
                    {
                        _4961 = true;
                    }
                    else
                    {
                        _4961 = _5031.x < 0.0;
                    }
                    if (_4961)
                    {
                        float _4962;
                        if (DeferredDebug_1.gEnv.x <= 0.0)
                        {
                            _4962 = 0.100000001490116119384765625;
                        }
                        else
                        {
                            _4962 = 0.0;
                        }
                        _4960 = vec3(_4962);
                        break;
                    }
                    vec2 _4993 = vec2((_5031.x * 2.0) - 1.0, 1.0 - (_5031.y * 2.0));
                    float _4994 = dot(_4993, _4993);
                    if (_4994 > 1.0)
                    {
                        _4960 = vec3(0.1500000059604644775390625);
                        break;
                    }
                    vec3 _5003 = reflect(vec3(0.0, 0.0, 1.0), vec3(_4993, -sqrt(1.0 - _4994)));
                    vec3 _5098 = vec3(normalize(((DeferredDebug_1.gViewToWorld.data[0].xyz * _5003.x) + (DeferredDebug_1.gViewToWorld.data[1].xyz * _5003.y)) + (DeferredDebug_1.gViewToWorld.data[2].xyz * _5003.z)).xzy);
                    vec4 _5107;
                    do
                    {
                        if (false)
                        {
                            _5107 = textureLod(tex14, _5098, DeferredDebug_1.gEnv.y);
                            break;
                        }
                        _5107 = textureLod(tex10, _5098, DeferredDebug_1.gEnv.y);
                        break;
                    } while(false);
                    vec3 _5125 = max(_5107.xyz, vec3(0.0)) * DeferredDebug_1.gTonemap.x;
                    vec3 _5131;
                    do
                    {
                        float _5139 = max(_5125.x, max(_5125.y, _5125.z));
                        if (_5139 <= DeferredDebug_1.gTonemap.y)
                        {
                            _5131 = _5125;
                            break;
                        }
                        float _5143 = 1.0 - DeferredDebug_1.gTonemap.y;
                        float _5149 = 1.0 - ((_5143 * _5143) / max((_5139 - DeferredDebug_1.gTonemap.y) + _5143, 9.9999999747524270787835121154785e-07));
                        _5131 = mix(_5125 * (_5149 / _5139), vec3(_5149), vec3(1.0 - (1.0 / ((DeferredDebug_1.gTonemap.z * (_5139 - _5149)) + 1.0))));
                        break;
                    } while(false);
                    vec3 _5200 = clamp(_5131, vec3(0.0), vec3(1.0));
                    vec3 _5168 = _5200 * 12.9200000762939453125;
                    vec3 _5172 = (pow(_5200, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _5162;
                    if (_5200.x <= 0.003130800090730190277099609375)
                    {
                        _5162 = _5168.x;
                    }
                    else
                    {
                        _5162 = _5172.x;
                    }
                    float _5163;
                    if (_5200.y <= 0.003130800090730190277099609375)
                    {
                        _5163 = _5168.y;
                    }
                    else
                    {
                        _5163 = _5172.y;
                    }
                    float _5164;
                    if (_5200.z <= 0.003130800090730190277099609375)
                    {
                        _5164 = _5168.z;
                    }
                    else
                    {
                        _5164 = _5172.z;
                    }
                    _4960 = vec3(_5162, _5163, _5164);
                    break;
                } while(false);
                _3797 = _4960;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 16)
            {
                vec3 _5202;
                do
                {
                    float _9978;
                    float _9979;
                    float _9980;
                    do
                    {
                        float _10009 = 0.0;
                        float _10010 = 0.0;
                        float _10011 = 1.0;
                        if ((_3810 & 3) != 1)
                        {
                            _9978 = _10009;
                            _9979 = _10010;
                            _9980 = _10011;
                            break;
                        }
                        if ((_3810 & 1024) != 0)
                        {
                            if (DeferredDebug_1.gWet.z <= 0.0)
                            {
                                _9978 = _10009;
                                _9979 = _10010;
                                _9980 = _10011;
                                break;
                            }
                            bool _5285 = DeferredDebug_1.gPuddle.x > 0.5;
                            float _5246;
                            if (_5285)
                            {
                                float _5288 = _3806.z;
                                float _5319;
                                do
                                {
                                    if (_5288 >= 1.5)
                                    {
                                        _5319 = _5288 - 2.0;
                                        break;
                                    }
                                    float _5320;
                                    if (_5288 < 0.0)
                                    {
                                        _5320 = (-1.0) - _5288;
                                    }
                                    else
                                    {
                                        _5320 = _5288;
                                    }
                                    _5319 = _5320;
                                    break;
                                } while(false);
                                _5246 = clamp(_5319, 0.0, 1.0);
                            }
                            else
                            {
                                _5246 = 0.0;
                            }
                            _10009 = mix(clamp(_3803.w * DeferredDebug_1.gWet.x, 0.0, 1.0), DeferredDebug_1.gPuddle.w, _5246) * DeferredDebug_1.gWet.w;
                            _10010 = DeferredDebug_1.gWet.y;
                            if (_5285)
                            {
                                _5246 = mix(DeferredDebug_1.gPuddle.y, DeferredDebug_1.gPuddle.z, _5246);
                            }
                            else
                            {
                                _5246 = sqrt(2.0 / (max(DeferredDebug_1.gWet.z, 0.0) + 2.0));
                            }
                            _10011 = _5246;
                        }
                        else
                        {
                            bool _5245;
                            if (DeferredDebug_1.gPaint.x > 0.0)
                            {
                                _5245 = _3806.z >= 0.0;
                            }
                            else
                            {
                                _5245 = false;
                            }
                            if (_5245)
                            {
                                _10009 = _3803.w;
                                _10010 = DeferredDebug_1.gPaint.x;
                                _10011 = DeferredDebug_1.gPaint.z;
                            }
                        }
                        _9978 = _10009;
                        _9979 = _10010;
                        _9980 = _10011;
                        break;
                    } while(false);
                    if (_9978 <= 0.0)
                    {
                        _5202 = vec3(0.0);
                        break;
                    }
                    vec3 _5345;
                    if (_3806.z >= 1.5)
                    {
                        float _5408 = _3806.x;
                        float _5413 = (1.0 - abs(_5408)) - abs(_3806.y);
                        vec3 _5403 = vec3(_5408, _3806.y, _5413);
                        if (_5413 < 0.0)
                        {
                            float _5404;
                            if (_5403.x >= 0.0)
                            {
                                _5404 = 1.0;
                            }
                            else
                            {
                                _5404 = -1.0;
                            }
                            float _5405;
                            if (_5403.y >= 0.0)
                            {
                                _5405 = 1.0;
                            }
                            else
                            {
                                _5405 = -1.0;
                            }
                            vec2 _5437 = (vec2(1.0) - abs(_5403.yx)) * vec2(_5404, _5405);
                            vec3 _10092 = _5403;
                            _10092.x = _5437.x;
                            _10092.y = _5437.y;
                            _5403 = _10092;
                        }
                        _5345 = normalize(_5403.xzy);
                    }
                    else
                    {
                        vec2 _5365 = (_3806.xy * 2.0) - vec2(1.0);
                        float _5366 = _5365.x;
                        float _5371 = (1.0 - abs(_5366)) - abs(_5365.y);
                        vec3 _5358 = vec3(_5366, _5365.y, _5371);
                        if (_5371 < 0.0)
                        {
                            float _5359;
                            if (_5358.x >= 0.0)
                            {
                                _5359 = 1.0;
                            }
                            else
                            {
                                _5359 = -1.0;
                            }
                            float _5360;
                            if (_5358.y >= 0.0)
                            {
                                _5360 = 1.0;
                            }
                            else
                            {
                                _5360 = -1.0;
                            }
                            vec2 _5395 = (vec2(1.0) - abs(_5358.yx)) * vec2(_5359, _5360);
                            vec3 _10088 = _5358;
                            _10088.x = _5395.x;
                            _10088.y = _5395.y;
                            _5358 = _10088;
                        }
                        _5345 = normalize(_5358);
                    }
                    float _5457 = DeferredDebug_1.gDepth.y / (texture(tex3, uv).x - DeferredDebug_1.gDepth.x);
                    vec2 _5471 = ((((uv * DeferredDebug_1.gClusters.zw) - DeferredDebug_1.gViewport.xy) * DeferredDebug_1.gViewport.zw) * 2.0) - vec2(1.0);
                    vec4 _5496 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * sqrt(clamp(_9980, 0.0, 1.0))) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
                    float _5497 = _5496.x;
                    vec2 _5508 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_5497 * _5497, exp2((-9.27999973297119140625) * clamp(dot(_5345, normalize(-vec3(((_5471.x - DeferredDebug_1.gProjection.z) * _5457) / DeferredDebug_1.gProjection.x, (((-_5471.y) - DeferredDebug_1.gProjection.w) * _5457) / DeferredDebug_1.gProjection.y, _5457))), 0.0, 1.0))) * _5497) + _5496.y)) + _5496.zw;
                    float _5231 = sqrt(clamp(_9978 * ((_9979 * _5508.x) + _5508.y), 0.0, 1.0));
                    vec3 _5203;
                    if ((_3810 & 1024) != 0)
                    {
                        _5203 = vec3(0.20000000298023223876953125, 0.60000002384185791015625, 1.0) * _5231;
                    }
                    else
                    {
                        _5203 = vec3(1.0, 0.60000002384185791015625, 0.20000000298023223876953125) * _5231;
                    }
                    _5202 = _5203;
                    break;
                } while(false);
                _3797 = _5202;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 17)
            {
                vec3 _5514;
                do
                {
                    float _9910;
                    float _9912;
                    bool _9914;
                    do
                    {
                        float _9941 = 0.0;
                        float _9943 = 1.0;
                        bool _9945 = false;
                        if ((_3810 & 3) != 1)
                        {
                            _9910 = _9941;
                            _9912 = _9943;
                            _9914 = _9945;
                            break;
                        }
                        if ((_3810 & 1024) != 0)
                        {
                            if (DeferredDebug_1.gWet.z <= 0.0)
                            {
                                _9910 = _9941;
                                _9912 = _9943;
                                _9914 = _9945;
                                break;
                            }
                            bool _5614 = DeferredDebug_1.gPuddle.x > 0.5;
                            float _5575;
                            if (_5614)
                            {
                                float _5617 = _3806.z;
                                float _5648;
                                do
                                {
                                    if (_5617 >= 1.5)
                                    {
                                        _5648 = _5617 - 2.0;
                                        break;
                                    }
                                    float _5649;
                                    if (_5617 < 0.0)
                                    {
                                        _5649 = (-1.0) - _5617;
                                    }
                                    else
                                    {
                                        _5649 = _5617;
                                    }
                                    _5648 = _5649;
                                    break;
                                } while(false);
                                _5575 = clamp(_5648, 0.0, 1.0);
                            }
                            else
                            {
                                _5575 = 0.0;
                            }
                            _9941 = mix(clamp(_3803.w * DeferredDebug_1.gWet.x, 0.0, 1.0), DeferredDebug_1.gPuddle.w, _5575) * DeferredDebug_1.gWet.w;
                            if (_5614)
                            {
                                _5575 = mix(DeferredDebug_1.gPuddle.y, DeferredDebug_1.gPuddle.z, _5575);
                            }
                            else
                            {
                                _5575 = sqrt(2.0 / (max(DeferredDebug_1.gWet.z, 0.0) + 2.0));
                            }
                            _9943 = _5575;
                            _9945 = true;
                        }
                        else
                        {
                            bool _5574;
                            if (DeferredDebug_1.gPaint.x > 0.0)
                            {
                                _5574 = _3806.z >= 0.0;
                            }
                            else
                            {
                                _5574 = false;
                            }
                            if (_5574)
                            {
                                _9941 = _3803.w;
                                _9943 = DeferredDebug_1.gPaint.z;
                                _9945 = DeferredDebug_1.gPaint.y > 0.5;
                            }
                        }
                        _9910 = _9941;
                        _9912 = _9943;
                        _9914 = _9945;
                        break;
                    } while(false);
                    bool _5515;
                    if (_9910 <= 0.0)
                    {
                        _5515 = true;
                    }
                    else
                    {
                        _5515 = !_9914;
                    }
                    if (_5515)
                    {
                        _5514 = vec3(0.0);
                        break;
                    }
                    if (DeferredDebug_1.gSsr.target.w <= 0.0)
                    {
                        _5514 = vec3(0.300000011920928955078125);
                        break;
                    }
                    vec4 _5683 = texture(tex3, uv);
                    float _5688 = DeferredDebug_1.gDepth.y / (_5683.x - DeferredDebug_1.gDepth.x);
                    vec2 _5702 = ((((uv * DeferredDebug_1.gClusters.zw) - DeferredDebug_1.gViewport.xy) * DeferredDebug_1.gViewport.zw) * 2.0) - vec2(1.0);
                    vec3 _5721 = vec3(((_5702.x - DeferredDebug_1.gProjection.z) * _5688) / DeferredDebug_1.gProjection.x, (((-_5702.y) - DeferredDebug_1.gProjection.w) * _5688) / DeferredDebug_1.gProjection.y, _5688);
                    vec3 _5722;
                    if (_3806.z >= 1.5)
                    {
                        float _5785 = _3806.x;
                        float _5790 = (1.0 - abs(_5785)) - abs(_3806.y);
                        vec3 _5780 = vec3(_5785, _3806.y, _5790);
                        if (_5790 < 0.0)
                        {
                            float _5781;
                            if (_5780.x >= 0.0)
                            {
                                _5781 = 1.0;
                            }
                            else
                            {
                                _5781 = -1.0;
                            }
                            float _5782;
                            if (_5780.y >= 0.0)
                            {
                                _5782 = 1.0;
                            }
                            else
                            {
                                _5782 = -1.0;
                            }
                            vec2 _5814 = (vec2(1.0) - abs(_5780.yx)) * vec2(_5781, _5782);
                            vec3 _10100 = _5780;
                            _10100.x = _5814.x;
                            _10100.y = _5814.y;
                            _5780 = _10100;
                        }
                        _5722 = normalize(_5780.xzy);
                    }
                    else
                    {
                        vec2 _5742 = (_3806.xy * 2.0) - vec2(1.0);
                        float _5743 = _5742.x;
                        float _5748 = (1.0 - abs(_5743)) - abs(_5742.y);
                        vec3 _5735 = vec3(_5743, _5742.y, _5748);
                        if (_5748 < 0.0)
                        {
                            float _5736;
                            if (_5735.x >= 0.0)
                            {
                                _5736 = 1.0;
                            }
                            else
                            {
                                _5736 = -1.0;
                            }
                            float _5737;
                            if (_5735.y >= 0.0)
                            {
                                _5737 = 1.0;
                            }
                            else
                            {
                                _5737 = -1.0;
                            }
                            vec2 _5772 = (vec2(1.0) - abs(_5735.yx)) * vec2(_5736, _5737);
                            vec3 _10096 = _5735;
                            _10096.x = _5772.x;
                            _10096.y = _5772.y;
                            _5735 = _10096;
                        }
                        _5722 = normalize(_5735);
                    }
                    vec3 _5552 = reflect(-normalize(-_5721), _5722);
                    vec3 _5830 = _5721 + (_5722 * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_5721.z))));
                    float _5837 = fract(52.98291778564453125 * fract(dot(floor(uv * DeferredDebug_1.gClusters.zw), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    vec2 _9795;
                    float _9796;
                    float _9797;
                    float _9798;
                    do
                    {
                        vec2 _9831 = vec2(0.0);
                        float _9832 = 0.0;
                        float _9833 = 0.0;
                        float _9834 = 0.0;
                        bool _5867;
                        if (DeferredDebug_1.gSsr.target.w <= 0.0)
                        {
                            _5867 = true;
                        }
                        else
                        {
                            _5867 = _9912 >= DeferredDebug_1.gSsr.params.w;
                        }
                        if (_5867)
                        {
                            _5867 = true;
                        }
                        else
                        {
                            _5867 = _5830.z <= 0.0500000007450580596923828125;
                        }
                        if (_5867)
                        {
                            _9795 = _9831;
                            _9796 = _9832;
                            _9797 = _9833;
                            _9798 = _9834;
                            break;
                        }
                        float _5868;
                        if (_5552.z < 0.0)
                        {
                            _5868 = min(DeferredDebug_1.gSsr.params.z, (_5830.z - 0.0500000007450580596923828125) / (-_5552.z));
                        }
                        else
                        {
                            _5868 = DeferredDebug_1.gSsr.params.z;
                        }
                        if (_5868 <= 0.0)
                        {
                            _9795 = _9831;
                            _9796 = _9832;
                            _9797 = _9833;
                            _9798 = _9834;
                            break;
                        }
                        vec3 _5939 = _5830 + (_5552 * _5868);
                        float _6228 = _5830.z;
                        vec3 _6249 = vec3((((vec2(((_5830.x * DeferredDebug_1.gSsr.projection.x) / _6228) + DeferredDebug_1.gSsr.projection.z, -(((_5830.y * DeferredDebug_1.gSsr.projection.y) / _6228) + DeferredDebug_1.gSsr.projection.w)) * 0.5) + vec2(0.5)) / DeferredDebug_1.gSsr.viewport.zw) + DeferredDebug_1.gSsr.viewport.xy, 1.0 / _6228);
                        float _6256 = _5939.z;
                        vec3 _6277 = vec3((((vec2(((_5939.x * DeferredDebug_1.gSsr.projection.x) / _6256) + DeferredDebug_1.gSsr.projection.z, -(((_5939.y * DeferredDebug_1.gSsr.projection.y) / _6256) + DeferredDebug_1.gSsr.projection.w)) * 0.5) + vec2(0.5)) / DeferredDebug_1.gSsr.viewport.zw) + DeferredDebug_1.gSsr.viewport.xy, 1.0 / _6256);
                        vec2 _5949 = (DeferredDebug_1.gSsr.viewport.xy + (vec2(1.0) / DeferredDebug_1.gSsr.viewport.zw)) - vec2(1.0);
                        vec2 _5950 = _6277.xy;
                        vec2 _5951 = _6249.xy;
                        vec2 _5952 = _5950 - _5951;
                        float _5953 = length(_5952);
                        float _6281 = _5952.x;
                        float _6278;
                        if (_6281 > 0.0)
                        {
                            _6278 = min(1.0, (_5949.x - _6249.x) / _6281);
                        }
                        else
                        {
                            if (_6281 < 0.0)
                            {
                                _6278 = min(1.0, (DeferredDebug_1.gSsr.viewport.x - _6249.x) / _6281);
                            }
                            else
                            {
                                _6278 = 1.0;
                            }
                        }
                        float _6300 = _5952.y;
                        if (_6300 > 0.0)
                        {
                            _6278 = min(_6278, (_5949.y - _6249.y) / _6300);
                        }
                        else
                        {
                            if (_6300 < 0.0)
                            {
                                _6278 = min(_6278, (DeferredDebug_1.gSsr.viewport.y - _6249.y) / _6300);
                            }
                        }
                        float _6321 = max(_6278, 0.0);
                        if ((_5953 * _6321) < 1.5)
                        {
                            _9795 = _9831;
                            _9796 = _9832;
                            _9797 = _9833;
                            _9798 = _9834;
                            break;
                        }
                        int _5962 = clamp(int(DeferredDebug_1.gSsr.params.x), 1, 64);
                        float _5871 = -1.0;
                        _5867 = true;
                        bool _5869 = false;
                        float _5872 = _5830.z;
                        float _5873 = 0.0;
                        int _5875 = 0;
                        int _5876 = 0;
                        float _5964 = _6249.z;
                        float _5965 = _6277.z;
                        float _5969 = float(_5962);
                        float _5973 = _5965 - _5964;
                        float _5877;
                        float _5878;
                        bool _5879;
                        bool _5880;
                        bool _5881;
                        bool _5882;
                        bool _5883;
                        bool _5884;
                        bool _5885;
                        float _5890;
                        float _5891;
                        for (;;)
                        {
                            if (!(_5875 < 128))
                            {
                                _5877 = -1.0;
                                break;
                            }
                            if (_5876 >= _5962)
                            {
                                _5877 = -1.0;
                                break;
                            }
                            float _5992 = (((float(_5876) + 1.0) - _5837) / _5969) * _6321;
                            float _5994 = 1.0 / mix(_5964, _5965, _5992);
                            float _5997 = (_5871 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                            if (_5867)
                            {
                                _5879 = !_5869;
                            }
                            else
                            {
                                _5879 = false;
                            }
                            if (_5879)
                            {
                                _5880 = _5871 > 0.0;
                            }
                            else
                            {
                                _5880 = false;
                            }
                            if (_5880)
                            {
                                _5881 = _5872 < _5997;
                            }
                            else
                            {
                                _5881 = false;
                            }
                            if (_5881)
                            {
                                _5882 = _5997 < _5994;
                            }
                            else
                            {
                                _5882 = false;
                            }
                            if (_5882)
                            {
                                float _6027 = ((1.0 / _5997) - _5964) / _5973;
                                if (_6027 > _5873)
                                {
                                    _5883 = _6027 < _5992;
                                }
                                else
                                {
                                    _5883 = false;
                                }
                                if (_5883)
                                {
                                    _5877 = _6027;
                                    _5878 = _5997;
                                }
                                else
                                {
                                    _5877 = _5992;
                                    _5878 = _5994;
                                }
                            }
                            else
                            {
                                _5883 = _5882;
                                _5877 = _5992;
                                _5878 = _5994;
                            }
                            if (!_5883)
                            {
                                _5876++;
                            }
                            if ((_5877 * _5953) >= 1.5)
                            {
                                float _6049 = _5877;
                                vec2 _6051 = mix(_5951, _5950, vec2(_6049));
                                vec4 _6331 = texelFetch(tex11, ivec2(int(_6051.x), int(_6051.y)), 0);
                                float _6333 = _6331.w;
                                float _6054 = _5878 - _6333;
                                if (_6054 > 0.0)
                                {
                                    _5884 = _5867;
                                }
                                else
                                {
                                    _5884 = false;
                                }
                                if (_5884)
                                {
                                    _5885 = _6054 < (DeferredDebug_1.gSsr.params.y + abs(_5878 - _5872));
                                }
                                else
                                {
                                    _5885 = false;
                                }
                                if (_5885)
                                {
                                    float _5886 = _5873;
                                    float _5887 = _5877;
                                    int _5888 = 0;
                                    for (;;)
                                    {
                                        if (!(_5888 < 5))
                                        {
                                            break;
                                        }
                                        float _6085 = (_5886 + _5887) * 0.5;
                                        vec2 _6089 = mix(_5951, _5950, vec2(_6085));
                                        if ((1.0 / mix(_5964, _5965, _6085)) > texelFetch(tex11, ivec2(int(_6089.x), int(_6089.y)), 0).w)
                                        {
                                            _5890 = _5886;
                                            _5891 = _6085;
                                        }
                                        else
                                        {
                                            _5890 = _6085;
                                            _5891 = _5887;
                                        }
                                        _5886 = _5890;
                                        _5887 = _5891;
                                        _5888++;
                                        continue;
                                    }
                                    float _6107 = 1.0 / mix(_5964, _5965, _5886);
                                    float _6110 = 1.0 / mix(_5964, _5965, _5887);
                                    vec2 _6115 = mix(_5951, _5950, vec2(_5887));
                                    if ((_6110 - texelFetch(tex11, ivec2(int(_6115.x), int(_6115.y)), 0).w) <= (DeferredDebug_1.gSsr.params.y + abs(_6110 - _6107)))
                                    {
                                        vec2 _6361 = mix(_5951, _5950, vec2(_5886)) - vec2(0.5);
                                        vec2 _6362 = floor(_6361);
                                        vec2 _6363 = _6361 - _6362;
                                        vec2 _6365 = _6362 + vec2(0.5);
                                        vec2 _6367 = _6362 + vec2(1.5, 0.5);
                                        float _6369 = _6363.x;
                                        vec2 _6371 = _6362 + vec2(0.5, 1.5);
                                        vec2 _6373 = _6362 + vec2(1.5);
                                        float _6125 = _6107 - mix(mix(texelFetch(tex11, ivec2(int(_6365.x), int(_6365.y)), 0).w, texelFetch(tex11, ivec2(int(_6367.x), int(_6367.y)), 0).w, _6369), mix(texelFetch(tex11, ivec2(int(_6371.x), int(_6371.y)), 0).w, texelFetch(tex11, ivec2(int(_6373.x), int(_6373.y)), 0).w, _6369), _6363.y);
                                        vec2 _6429 = mix(_5951, _5950, vec2(_5887)) - vec2(0.5);
                                        vec2 _6430 = floor(_6429);
                                        vec2 _6431 = _6429 - _6430;
                                        vec2 _6433 = _6430 + vec2(0.5);
                                        vec2 _6435 = _6430 + vec2(1.5, 0.5);
                                        float _6437 = _6431.x;
                                        vec2 _6439 = _6430 + vec2(0.5, 1.5);
                                        vec2 _6441 = _6430 + vec2(1.5);
                                        float _6130 = _6110 - mix(mix(texelFetch(tex11, ivec2(int(_6433.x), int(_6433.y)), 0).w, texelFetch(tex11, ivec2(int(_6435.x), int(_6435.y)), 0).w, _6437), mix(texelFetch(tex11, ivec2(int(_6439.x), int(_6439.y)), 0).w, texelFetch(tex11, ivec2(int(_6441.x), int(_6441.y)), 0).w, _6437), _6431.y);
                                        if (_6130 > _6125)
                                        {
                                            _5871 = max(_5886 + ((_5887 - _5886) * clamp((-_6125) / (_6130 - _6125), -1.0, 2.0)), 0.0);
                                        }
                                        else
                                        {
                                            _5871 = _5887;
                                        }
                                        _5877 = _5871;
                                        break;
                                    }
                                }
                                _5871 = _6333;
                                _5867 = _6054 <= 0.0;
                            }
                            _5869 = _5883;
                            _5872 = _5878;
                            _5873 = _5877;
                            _5875++;
                            continue;
                        }
                        if (_5877 < 0.0)
                        {
                            _9795 = _9831;
                            _9796 = _9832;
                            _9797 = _9833;
                            _9798 = _9834;
                            break;
                        }
                        vec2 _9860 = mix(_5951, _5950, vec2(_5877));
                        float _9861 = 1.0 / mix(_5964, _5965, _5877);
                        float _6518 = _5830.z;
                        float _6519 = _5939.z - _6518;
                        float _6512;
                        if (abs(_6519) > 9.9999997473787516355514526367188e-05)
                        {
                            _6512 = clamp(((1.0 / mix(_5964, _5965, _5877)) - _6518) / _6519, 0.0, 1.0);
                        }
                        else
                        {
                            _6512 = _5877;
                        }
                        float _9862 = _6512 * _5868;
                        vec2 _6196 = min(_9860 - DeferredDebug_1.gSsr.viewport.xy, _5949 - _9860) * DeferredDebug_1.gSsr.viewport.zw;
                        if (DeferredDebug_1.gSsr.fade.x > 0.0)
                        {
                            _5878 = clamp(min(_6196.x, _6196.y) / DeferredDebug_1.gSsr.fade.x, 0.0, 1.0);
                        }
                        else
                        {
                            _5878 = 1.0;
                        }
                        _9795 = _9860;
                        _9796 = _9861;
                        _9797 = _9862;
                        _9798 = ((_5878 * clamp((_5552.z + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_9862 / DeferredDebug_1.gSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(DeferredDebug_1.gSsr.params.w * 0.60000002384185791015625, DeferredDebug_1.gSsr.params.w, _9912));
                        break;
                    } while(false);
                    vec4 _6531;
                    do
                    {
                        if (_9798 <= 0.0)
                        {
                            _6531 = vec4(0.0);
                            break;
                        }
                        float _6548 = ((_9912 * DeferredDebug_1.gSsr.fade.y) * _9797) * ((DeferredDebug_1.gSsr.projection.y * 0.5) / (DeferredDebug_1.gSsr.viewport.w * max(_9796, 0.0500000007450580596923828125)));
                        vec3 _6532;
                        if (false)
                        {
                            float _6564 = (DeferredDebug_1.gSsr.viewport.y + (1.0 / DeferredDebug_1.gSsr.viewport.w)) - 1.0;
                            float _6573 = clamp(log2(max(max(_6548, _6548 * 0.5), 1.0)), 0.0, DeferredDebug_1.gSsr.target.z);
                            int _6533 = 0;
                            _6532 = vec3(0.0);
                            vec3 _6830;
                            float _6985;
                            float _7002;
                            float _7019;
                            for (;;)
                            {
                                if (!(_6533 < 4))
                                {
                                    break;
                                }
                                vec2 _6594 = vec2(_9795.x, clamp(_9795.y + ((((float(_6533) + _5837) * 0.5) - 1.0) * _6548), DeferredDebug_1.gSsr.viewport.y, _6564));
                                _6829 = false;
                                do
                                {
                                    float _6843 = 1.0 / ((DeferredDebug_1.gSsr.projection.y * 0.5) / (DeferredDebug_1.gSsr.viewport.w * max(_9796, 0.0500000007450580596923828125)));
                                    vec2 _6846 = _6594 / DeferredDebug_1.gSsr.target.xy;
                                    int _6831 = 0;
                                    float _6832 = _6573;
                                    float _6833 = 1.0;
                                    vec3 _6834 = vec3(0.0);
                                    vec2 _6848 = _6594 - vec2(0.5);
                                    for (;;)
                                    {
                                        if (!(_6831 < 8))
                                        {
                                            break;
                                        }
                                        if (_6832 <= 0.0)
                                        {
                                            break;
                                        }
                                        vec4 _6863 = textureLod(tex11, _6846, _6832);
                                        float _6990 = (0.25 + (0.0500000007450580596923828125 * _9796)) + (exp2(_6832) * _6843);
                                        float _6992 = abs(_6863.w - _9796);
                                        if (_6992 < (2.0 * _6990))
                                        {
                                            _6985 = clamp(2.0 - (_6992 / _6990), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _6985 = 0.0;
                                        }
                                        float _6870 = _6833;
                                        float _6871 = _6985 * _6870;
                                        vec3 _6875 = _6834 + (_6863.xyz * _6871);
                                        float _6877 = _6870 - _6871;
                                        if (_6877 <= 0.001000000047497451305389404296875)
                                        {
                                            _6829 = true;
                                            _6830 = _6875;
                                            break;
                                        }
                                        _6831++;
                                        _6832 -= 1.0;
                                        _6833 = _6877;
                                        _6834 = _6875;
                                        continue;
                                    }
                                    if (_6829)
                                    {
                                        break;
                                    }
                                    vec4 _6892 = textureLod(tex11, _6846, 0.0);
                                    vec4 _6835 = _6892;
                                    float _7007 = (0.25 + (0.0500000007450580596923828125 * _9796)) + _6843;
                                    float _7009 = abs(_6892.w - _9796);
                                    if (_7009 < (2.0 * _7007))
                                    {
                                        _7002 = clamp(2.0 - (_7009 / _7007), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _7002 = 0.0;
                                    }
                                    if (_7002 < 1.0)
                                    {
                                        vec2 _6898 = floor(_6848);
                                        vec2 _6899 = _6848 - _6898;
                                        int _6836 = 0;
                                        vec3 _6838 = vec3(0.0);
                                        float _6837 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_6836 < 4))
                                            {
                                                break;
                                            }
                                            int _6908 = _6836;
                                            vec2 _6914 = vec2(float(_6908 & 1), float(_6908 >> 1));
                                            vec2 _6917 = (_6898 + _6914) + vec2(0.5);
                                            vec4 _6925 = texelFetch(tex11, ivec2(int(_6917.x), int(_6917.y)), 0);
                                            vec2 _6929 = mix(vec2(1.0) - _6899, _6899, _6914);
                                            float _7024 = (0.25 + (0.0500000007450580596923828125 * _9796)) + _6843;
                                            float _7026 = abs(_6925.w - _9796);
                                            if (_7026 < (2.0 * _7024))
                                            {
                                                _7019 = clamp(2.0 - (_7026 / _7024), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _7019 = 0.0;
                                            }
                                            float _6935 = (_6929.x * _6929.y) * _7019;
                                            _6836++;
                                            _6838 += (_6925.xyz * _6935);
                                            _6837 += _6935;
                                            continue;
                                        }
                                        if (_6837 > 0.001000000047497451305389404296875)
                                        {
                                            vec4 _6955 = _6835;
                                            vec3 _6958 = mix(_6838 / vec3(_6837), _6955.xyz, vec3(_7002));
                                            vec4 _10111 = _6955;
                                            _10111.x = _6958.x;
                                            _10111.y = _6958.y;
                                            _10111.z = _6958.z;
                                            _6835 = _10111;
                                        }
                                    }
                                    _6829 = true;
                                    _6830 = _6834 + (_6835.xyz * _6833);
                                    break;
                                } while(false);
                                _6533++;
                                _6532 += _6830;
                                continue;
                            }
                            _6532 *= vec3(0.25);
                        }
                        else
                        {
                            _6622 = false;
                            vec3 _6623;
                            do
                            {
                                float _6636 = 1.0 / ((DeferredDebug_1.gSsr.projection.y * 0.5) / (DeferredDebug_1.gSsr.viewport.w * max(_9796, 0.0500000007450580596923828125)));
                                vec2 _6639 = _9795 / DeferredDebug_1.gSsr.target.xy;
                                int _6624 = 0;
                                float _6625 = clamp(log2(max(_6548, 1.0)), 0.0, DeferredDebug_1.gSsr.target.z);
                                float _6626 = 1.0;
                                vec3 _6627 = vec3(0.0);
                                vec2 _6641 = _9795 - vec2(0.5);
                                float _6778;
                                for (;;)
                                {
                                    if (!(_6624 < 8))
                                    {
                                        break;
                                    }
                                    if (_6625 <= 0.0)
                                    {
                                        break;
                                    }
                                    float _6655 = _6625;
                                    vec4 _6656 = textureLod(tex11, _6639, _6655);
                                    float _6783 = (0.25 + (0.0500000007450580596923828125 * _9796)) + (exp2(_6655) * _6636);
                                    float _6785 = abs(_6656.w - _9796);
                                    if (_6785 < (2.0 * _6783))
                                    {
                                        _6778 = clamp(2.0 - (_6785 / _6783), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _6778 = 0.0;
                                    }
                                    float _6663 = _6626;
                                    float _6664 = _6778 * _6663;
                                    vec3 _6668 = _6627 + (_6656.xyz * _6664);
                                    float _6670 = _6663 - _6664;
                                    if (_6670 <= 0.001000000047497451305389404296875)
                                    {
                                        _6622 = true;
                                        _6623 = _6668;
                                        break;
                                    }
                                    _6624++;
                                    _6625 -= 1.0;
                                    _6626 = _6670;
                                    _6627 = _6668;
                                    continue;
                                }
                                if (_6622)
                                {
                                    break;
                                }
                                vec4 _6685 = textureLod(tex11, _6639, 0.0);
                                vec4 _6628 = _6685;
                                float _6800 = (0.25 + (0.0500000007450580596923828125 * _9796)) + _6636;
                                float _6802 = abs(_6685.w - _9796);
                                float _6795;
                                if (_6802 < (2.0 * _6800))
                                {
                                    _6795 = clamp(2.0 - (_6802 / _6800), 0.0, 1.0);
                                }
                                else
                                {
                                    _6795 = 0.0;
                                }
                                if (_6795 < 1.0)
                                {
                                    vec2 _6691 = floor(_6641);
                                    vec2 _6692 = _6641 - _6691;
                                    int _6629 = 0;
                                    vec3 _6631 = vec3(0.0);
                                    float _6630 = 0.0;
                                    float _6812;
                                    for (;;)
                                    {
                                        if (!(_6629 < 4))
                                        {
                                            break;
                                        }
                                        int _6701 = _6629;
                                        vec2 _6707 = vec2(float(_6701 & 1), float(_6701 >> 1));
                                        vec2 _6710 = (_6691 + _6707) + vec2(0.5);
                                        vec4 _6718 = texelFetch(tex11, ivec2(int(_6710.x), int(_6710.y)), 0);
                                        vec2 _6722 = mix(vec2(1.0) - _6692, _6692, _6707);
                                        float _6817 = (0.25 + (0.0500000007450580596923828125 * _9796)) + _6636;
                                        float _6819 = abs(_6718.w - _9796);
                                        if (_6819 < (2.0 * _6817))
                                        {
                                            _6812 = clamp(2.0 - (_6819 / _6817), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _6812 = 0.0;
                                        }
                                        float _6728 = (_6722.x * _6722.y) * _6812;
                                        _6629++;
                                        _6631 += (_6718.xyz * _6728);
                                        _6630 += _6728;
                                        continue;
                                    }
                                    if (_6630 > 0.001000000047497451305389404296875)
                                    {
                                        vec4 _6748 = _6628;
                                        vec3 _6751 = mix(_6631 / vec3(_6630), _6748.xyz, vec3(_6795));
                                        vec4 _10105 = _6748;
                                        _10105.x = _6751.x;
                                        _10105.y = _6751.y;
                                        _10105.z = _6751.z;
                                        _6628 = _10105;
                                    }
                                }
                                _6622 = true;
                                _6623 = _6627 + (_6628.xyz * _6626);
                                break;
                            } while(false);
                            _6532 = _6623;
                        }
                        _6531 = vec4(_6532, _9798);
                        break;
                    } while(false);
                    if (_6531.w <= 0.0)
                    {
                        _5514 = vec3(0.300000011920928955078125, 0.0, 0.0);
                        break;
                    }
                    _5514 = mix(vec3(1.0, 0.449999988079071044921875, 0.0), vec3(0.100000001490116119384765625, 1.0, 0.20000000298023223876953125), vec3(_6531.w));
                    break;
                } while(false);
                _3797 = _5514;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 18)
            {
                vec3 _7037;
                do
                {
                    bool _7038;
                    if ((_3810 & 3) != 1)
                    {
                        _7038 = true;
                    }
                    else
                    {
                        _7038 = (_3810 & 1024) == 0;
                    }
                    if (_7038)
                    {
                        _7037 = vec3(0.0);
                        break;
                    }
                    if (DeferredDebug_1.gPuddle.x <= 0.5)
                    {
                        _7037 = vec3(0.300000011920928955078125);
                        break;
                    }
                    float _7060 = _3806.z;
                    float _7074;
                    do
                    {
                        if (_7060 >= 1.5)
                        {
                            _7074 = _7060 - 2.0;
                            break;
                        }
                        float _7075;
                        if (_7060 < 0.0)
                        {
                            _7075 = (-1.0) - _7060;
                        }
                        else
                        {
                            _7075 = _7060;
                        }
                        _7074 = _7075;
                        break;
                    } while(false);
                    _7037 = mix(vec3(0.119999997317790985107421875, 0.100000001490116119384765625, 0.07999999821186065673828125), vec3(0.20000000298023223876953125, 0.75, 1.0), vec3(clamp(_7074, 0.0, 1.0)));
                    break;
                } while(false);
                _3797 = _7037;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 19)
            {
                vec3 _7092;
                do
                {
                    float _9723;
                    float _9725;
                    float _9726;
                    bool _9727;
                    do
                    {
                        float _9754 = 0.0;
                        float _9756 = 1.0;
                        float _9757 = 1.0;
                        bool _9758 = false;
                        if ((_3810 & 3) != 1)
                        {
                            _9723 = _9754;
                            _9725 = _9756;
                            _9726 = _9757;
                            _9727 = _9758;
                            break;
                        }
                        if ((_3810 & 1024) != 0)
                        {
                            if (DeferredDebug_1.gWet.z <= 0.0)
                            {
                                _9723 = _9754;
                                _9725 = _9756;
                                _9726 = _9757;
                                _9727 = _9758;
                                break;
                            }
                            bool _7227 = DeferredDebug_1.gPuddle.x > 0.5;
                            float _7188;
                            if (_7227)
                            {
                                float _7230 = _3806.z;
                                float _7261;
                                do
                                {
                                    if (_7230 >= 1.5)
                                    {
                                        _7261 = _7230 - 2.0;
                                        break;
                                    }
                                    float _7262;
                                    if (_7230 < 0.0)
                                    {
                                        _7262 = (-1.0) - _7230;
                                    }
                                    else
                                    {
                                        _7262 = _7230;
                                    }
                                    _7261 = _7262;
                                    break;
                                } while(false);
                                _7188 = clamp(_7261, 0.0, 1.0);
                            }
                            else
                            {
                                _7188 = 0.0;
                            }
                            _9754 = mix(clamp(_3803.w * DeferredDebug_1.gWet.x, 0.0, 1.0), DeferredDebug_1.gPuddle.w, _7188) * DeferredDebug_1.gWet.w;
                            if (_7227)
                            {
                                _7188 = mix(DeferredDebug_1.gPuddle.y, DeferredDebug_1.gPuddle.z, _7188);
                            }
                            else
                            {
                                _7188 = sqrt(2.0 / (max(DeferredDebug_1.gWet.z, 0.0) + 2.0));
                            }
                            _9756 = _7188;
                            _9757 = mix(DeferredDebug_1.gStretch.x, 1.0, _7188);
                            _9758 = true;
                        }
                        else
                        {
                            bool _7187;
                            if (DeferredDebug_1.gPaint.x > 0.0)
                            {
                                _7187 = _3806.z >= 0.0;
                            }
                            else
                            {
                                _7187 = false;
                            }
                            if (_7187)
                            {
                                _9754 = _3803.w;
                                _9756 = DeferredDebug_1.gPaint.z;
                                _9758 = DeferredDebug_1.gPaint.y > 0.5;
                            }
                        }
                        _9723 = _9754;
                        _9725 = _9756;
                        _9726 = _9757;
                        _9727 = _9758;
                        break;
                    } while(false);
                    bool _7093;
                    if (_9723 <= 0.0)
                    {
                        _7093 = true;
                    }
                    else
                    {
                        _7093 = !_9727;
                    }
                    if (_7093)
                    {
                        _7092 = vec3(0.0);
                        break;
                    }
                    if (DeferredDebug_1.gSsr.target.w <= 0.0)
                    {
                        _7092 = vec3(0.300000011920928955078125);
                        break;
                    }
                    vec2 _7129 = uv * DeferredDebug_1.gClusters.zw;
                    vec4 _7296 = texture(tex3, uv);
                    float _7301 = DeferredDebug_1.gDepth.y / (_7296.x - DeferredDebug_1.gDepth.x);
                    vec2 _7315 = ((((uv * DeferredDebug_1.gClusters.zw) - DeferredDebug_1.gViewport.xy) * DeferredDebug_1.gViewport.zw) * 2.0) - vec2(1.0);
                    vec3 _7334 = vec3(((_7315.x - DeferredDebug_1.gProjection.z) * _7301) / DeferredDebug_1.gProjection.x, (((-_7315.y) - DeferredDebug_1.gProjection.w) * _7301) / DeferredDebug_1.gProjection.y, _7301);
                    vec3 _7335;
                    if (_3806.z >= 1.5)
                    {
                        float _7398 = _3806.x;
                        float _7403 = (1.0 - abs(_7398)) - abs(_3806.y);
                        vec3 _7393 = vec3(_7398, _3806.y, _7403);
                        if (_7403 < 0.0)
                        {
                            float _7394;
                            if (_7393.x >= 0.0)
                            {
                                _7394 = 1.0;
                            }
                            else
                            {
                                _7394 = -1.0;
                            }
                            float _7395;
                            if (_7393.y >= 0.0)
                            {
                                _7395 = 1.0;
                            }
                            else
                            {
                                _7395 = -1.0;
                            }
                            vec2 _7427 = (vec2(1.0) - abs(_7393.yx)) * vec2(_7394, _7395);
                            vec3 _10120 = _7393;
                            _10120.x = _7427.x;
                            _10120.y = _7427.y;
                            _7393 = _10120;
                        }
                        _7335 = normalize(_7393.xzy);
                    }
                    else
                    {
                        vec2 _7355 = (_3806.xy * 2.0) - vec2(1.0);
                        float _7356 = _7355.x;
                        float _7361 = (1.0 - abs(_7356)) - abs(_7355.y);
                        vec3 _7348 = vec3(_7356, _7355.y, _7361);
                        if (_7361 < 0.0)
                        {
                            float _7349;
                            if (_7348.x >= 0.0)
                            {
                                _7349 = 1.0;
                            }
                            else
                            {
                                _7349 = -1.0;
                            }
                            float _7350;
                            if (_7348.y >= 0.0)
                            {
                                _7350 = 1.0;
                            }
                            else
                            {
                                _7350 = -1.0;
                            }
                            vec2 _7385 = (vec2(1.0) - abs(_7348.yx)) * vec2(_7349, _7350);
                            vec3 _10116 = _7348;
                            _10116.x = _7385.x;
                            _10116.y = _7385.y;
                            _7348 = _10116;
                        }
                        _7335 = normalize(_7348);
                    }
                    float _7442 = fract(52.98291778564453125 * fract(dot(floor(_7129), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _7443;
                    if (DeferredDebug_1.gSsrBlur.w > 0.0)
                    {
                        _7443 = smoothstep(0.0599999986588954925537109375, 0.100000001490116119384765625, _9725);
                    }
                    else
                    {
                        _7443 = 0.0;
                    }
                    vec4 _7094;
                    if (_7443 < 1.0)
                    {
                        vec3 _7460 = _7334 + (_7335 * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_7334.z))));
                        vec3 _7144 = reflect(-normalize(-_7334), _7335);
                        vec2 _9607;
                        float _9608;
                        float _9609;
                        float _9610;
                        do
                        {
                            vec2 _9643 = vec2(0.0);
                            float _9644 = 0.0;
                            float _9645 = 0.0;
                            float _9646 = 0.0;
                            bool _7486;
                            if (DeferredDebug_1.gSsr.target.w <= 0.0)
                            {
                                _7486 = true;
                            }
                            else
                            {
                                _7486 = _9725 >= DeferredDebug_1.gSsr.params.w;
                            }
                            if (_7486)
                            {
                                _7486 = true;
                            }
                            else
                            {
                                _7486 = _7460.z <= 0.0500000007450580596923828125;
                            }
                            if (_7486)
                            {
                                _9607 = _9643;
                                _9608 = _9644;
                                _9609 = _9645;
                                _9610 = _9646;
                                break;
                            }
                            float _7487;
                            if (_7144.z < 0.0)
                            {
                                _7487 = min(DeferredDebug_1.gSsr.params.z, (_7460.z - 0.0500000007450580596923828125) / (-_7144.z));
                            }
                            else
                            {
                                _7487 = DeferredDebug_1.gSsr.params.z;
                            }
                            if (_7487 <= 0.0)
                            {
                                _9607 = _9643;
                                _9608 = _9644;
                                _9609 = _9645;
                                _9610 = _9646;
                                break;
                            }
                            vec3 _7558 = _7460 + (_7144 * _7487);
                            float _7847 = _7460.z;
                            vec3 _7868 = vec3((((vec2(((_7460.x * DeferredDebug_1.gSsr.projection.x) / _7847) + DeferredDebug_1.gSsr.projection.z, -(((_7460.y * DeferredDebug_1.gSsr.projection.y) / _7847) + DeferredDebug_1.gSsr.projection.w)) * 0.5) + vec2(0.5)) / DeferredDebug_1.gSsr.viewport.zw) + DeferredDebug_1.gSsr.viewport.xy, 1.0 / _7847);
                            float _7875 = _7558.z;
                            vec3 _7896 = vec3((((vec2(((_7558.x * DeferredDebug_1.gSsr.projection.x) / _7875) + DeferredDebug_1.gSsr.projection.z, -(((_7558.y * DeferredDebug_1.gSsr.projection.y) / _7875) + DeferredDebug_1.gSsr.projection.w)) * 0.5) + vec2(0.5)) / DeferredDebug_1.gSsr.viewport.zw) + DeferredDebug_1.gSsr.viewport.xy, 1.0 / _7875);
                            vec2 _7568 = (DeferredDebug_1.gSsr.viewport.xy + (vec2(1.0) / DeferredDebug_1.gSsr.viewport.zw)) - vec2(1.0);
                            vec2 _7569 = _7896.xy;
                            vec2 _7570 = _7868.xy;
                            vec2 _7571 = _7569 - _7570;
                            float _7572 = length(_7571);
                            float _7900 = _7571.x;
                            float _7897;
                            if (_7900 > 0.0)
                            {
                                _7897 = min(1.0, (_7568.x - _7868.x) / _7900);
                            }
                            else
                            {
                                if (_7900 < 0.0)
                                {
                                    _7897 = min(1.0, (DeferredDebug_1.gSsr.viewport.x - _7868.x) / _7900);
                                }
                                else
                                {
                                    _7897 = 1.0;
                                }
                            }
                            float _7919 = _7571.y;
                            if (_7919 > 0.0)
                            {
                                _7897 = min(_7897, (_7568.y - _7868.y) / _7919);
                            }
                            else
                            {
                                if (_7919 < 0.0)
                                {
                                    _7897 = min(_7897, (DeferredDebug_1.gSsr.viewport.y - _7868.y) / _7919);
                                }
                            }
                            float _7940 = max(_7897, 0.0);
                            if ((_7572 * _7940) < 1.5)
                            {
                                _9607 = _9643;
                                _9608 = _9644;
                                _9609 = _9645;
                                _9610 = _9646;
                                break;
                            }
                            int _7581 = clamp(int(DeferredDebug_1.gSsr.params.x), 1, 64);
                            float _7490 = -1.0;
                            _7486 = true;
                            bool _7488 = false;
                            float _7491 = _7460.z;
                            float _7492 = 0.0;
                            int _7494 = 0;
                            int _7495 = 0;
                            float _7583 = _7868.z;
                            float _7584 = _7896.z;
                            float _7588 = float(_7581);
                            float _7592 = _7584 - _7583;
                            float _7496;
                            float _7497;
                            bool _7498;
                            bool _7499;
                            bool _7500;
                            bool _7501;
                            bool _7502;
                            bool _7503;
                            bool _7504;
                            float _7509;
                            float _7510;
                            for (;;)
                            {
                                if (!(_7494 < 128))
                                {
                                    _7496 = -1.0;
                                    break;
                                }
                                if (_7495 >= _7581)
                                {
                                    _7496 = -1.0;
                                    break;
                                }
                                float _7611 = (((float(_7495) + 1.0) - _7442) / _7588) * _7940;
                                float _7613 = 1.0 / mix(_7583, _7584, _7611);
                                float _7616 = (_7490 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                                if (_7486)
                                {
                                    _7498 = !_7488;
                                }
                                else
                                {
                                    _7498 = false;
                                }
                                if (_7498)
                                {
                                    _7499 = _7490 > 0.0;
                                }
                                else
                                {
                                    _7499 = false;
                                }
                                if (_7499)
                                {
                                    _7500 = _7491 < _7616;
                                }
                                else
                                {
                                    _7500 = false;
                                }
                                if (_7500)
                                {
                                    _7501 = _7616 < _7613;
                                }
                                else
                                {
                                    _7501 = false;
                                }
                                if (_7501)
                                {
                                    float _7646 = ((1.0 / _7616) - _7583) / _7592;
                                    if (_7646 > _7492)
                                    {
                                        _7502 = _7646 < _7611;
                                    }
                                    else
                                    {
                                        _7502 = false;
                                    }
                                    if (_7502)
                                    {
                                        _7496 = _7646;
                                        _7497 = _7616;
                                    }
                                    else
                                    {
                                        _7496 = _7611;
                                        _7497 = _7613;
                                    }
                                }
                                else
                                {
                                    _7502 = _7501;
                                    _7496 = _7611;
                                    _7497 = _7613;
                                }
                                if (!_7502)
                                {
                                    _7495++;
                                }
                                if ((_7496 * _7572) >= 1.5)
                                {
                                    float _7668 = _7496;
                                    vec2 _7670 = mix(_7570, _7569, vec2(_7668));
                                    vec4 _7950 = texelFetch(tex11, ivec2(int(_7670.x), int(_7670.y)), 0);
                                    float _7952 = _7950.w;
                                    float _7673 = _7497 - _7952;
                                    if (_7673 > 0.0)
                                    {
                                        _7503 = _7486;
                                    }
                                    else
                                    {
                                        _7503 = false;
                                    }
                                    if (_7503)
                                    {
                                        _7504 = _7673 < (DeferredDebug_1.gSsr.params.y + abs(_7497 - _7491));
                                    }
                                    else
                                    {
                                        _7504 = false;
                                    }
                                    if (_7504)
                                    {
                                        float _7505 = _7492;
                                        float _7506 = _7496;
                                        int _7507 = 0;
                                        for (;;)
                                        {
                                            if (!(_7507 < 5))
                                            {
                                                break;
                                            }
                                            float _7704 = (_7505 + _7506) * 0.5;
                                            vec2 _7708 = mix(_7570, _7569, vec2(_7704));
                                            if ((1.0 / mix(_7583, _7584, _7704)) > texelFetch(tex11, ivec2(int(_7708.x), int(_7708.y)), 0).w)
                                            {
                                                _7509 = _7505;
                                                _7510 = _7704;
                                            }
                                            else
                                            {
                                                _7509 = _7704;
                                                _7510 = _7506;
                                            }
                                            _7505 = _7509;
                                            _7506 = _7510;
                                            _7507++;
                                            continue;
                                        }
                                        float _7726 = 1.0 / mix(_7583, _7584, _7505);
                                        float _7729 = 1.0 / mix(_7583, _7584, _7506);
                                        vec2 _7734 = mix(_7570, _7569, vec2(_7506));
                                        if ((_7729 - texelFetch(tex11, ivec2(int(_7734.x), int(_7734.y)), 0).w) <= (DeferredDebug_1.gSsr.params.y + abs(_7729 - _7726)))
                                        {
                                            vec2 _7980 = mix(_7570, _7569, vec2(_7505)) - vec2(0.5);
                                            vec2 _7981 = floor(_7980);
                                            vec2 _7982 = _7980 - _7981;
                                            vec2 _7984 = _7981 + vec2(0.5);
                                            vec2 _7986 = _7981 + vec2(1.5, 0.5);
                                            float _7988 = _7982.x;
                                            vec2 _7990 = _7981 + vec2(0.5, 1.5);
                                            vec2 _7992 = _7981 + vec2(1.5);
                                            float _7744 = _7726 - mix(mix(texelFetch(tex11, ivec2(int(_7984.x), int(_7984.y)), 0).w, texelFetch(tex11, ivec2(int(_7986.x), int(_7986.y)), 0).w, _7988), mix(texelFetch(tex11, ivec2(int(_7990.x), int(_7990.y)), 0).w, texelFetch(tex11, ivec2(int(_7992.x), int(_7992.y)), 0).w, _7988), _7982.y);
                                            vec2 _8048 = mix(_7570, _7569, vec2(_7506)) - vec2(0.5);
                                            vec2 _8049 = floor(_8048);
                                            vec2 _8050 = _8048 - _8049;
                                            vec2 _8052 = _8049 + vec2(0.5);
                                            vec2 _8054 = _8049 + vec2(1.5, 0.5);
                                            float _8056 = _8050.x;
                                            vec2 _8058 = _8049 + vec2(0.5, 1.5);
                                            vec2 _8060 = _8049 + vec2(1.5);
                                            float _7749 = _7729 - mix(mix(texelFetch(tex11, ivec2(int(_8052.x), int(_8052.y)), 0).w, texelFetch(tex11, ivec2(int(_8054.x), int(_8054.y)), 0).w, _8056), mix(texelFetch(tex11, ivec2(int(_8058.x), int(_8058.y)), 0).w, texelFetch(tex11, ivec2(int(_8060.x), int(_8060.y)), 0).w, _8056), _8050.y);
                                            if (_7749 > _7744)
                                            {
                                                _7490 = max(_7505 + ((_7506 - _7505) * clamp((-_7744) / (_7749 - _7744), -1.0, 2.0)), 0.0);
                                            }
                                            else
                                            {
                                                _7490 = _7506;
                                            }
                                            _7496 = _7490;
                                            break;
                                        }
                                    }
                                    _7490 = _7952;
                                    _7486 = _7673 <= 0.0;
                                }
                                _7488 = _7502;
                                _7491 = _7497;
                                _7492 = _7496;
                                _7494++;
                                continue;
                            }
                            if (_7496 < 0.0)
                            {
                                _9607 = _9643;
                                _9608 = _9644;
                                _9609 = _9645;
                                _9610 = _9646;
                                break;
                            }
                            vec2 _9672 = mix(_7570, _7569, vec2(_7496));
                            float _9673 = 1.0 / mix(_7583, _7584, _7496);
                            float _8137 = _7460.z;
                            float _8138 = _7558.z - _8137;
                            float _8131;
                            if (abs(_8138) > 9.9999997473787516355514526367188e-05)
                            {
                                _8131 = clamp(((1.0 / mix(_7583, _7584, _7496)) - _8137) / _8138, 0.0, 1.0);
                            }
                            else
                            {
                                _8131 = _7496;
                            }
                            float _9674 = _8131 * _7487;
                            vec2 _7815 = min(_9672 - DeferredDebug_1.gSsr.viewport.xy, _7568 - _9672) * DeferredDebug_1.gSsr.viewport.zw;
                            if (DeferredDebug_1.gSsr.fade.x > 0.0)
                            {
                                _7497 = clamp(min(_7815.x, _7815.y) / DeferredDebug_1.gSsr.fade.x, 0.0, 1.0);
                            }
                            else
                            {
                                _7497 = 1.0;
                            }
                            _9607 = _9672;
                            _9608 = _9673;
                            _9609 = _9674;
                            _9610 = ((_7497 * clamp((_7144.z + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_9674 / DeferredDebug_1.gSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(DeferredDebug_1.gSsr.params.w * 0.60000002384185791015625, DeferredDebug_1.gSsr.params.w, _9725));
                            break;
                        } while(false);
                        vec4 _8150;
                        do
                        {
                            if (_9610 <= 0.0)
                            {
                                _8150 = vec4(0.0);
                                break;
                            }
                            float _8167 = ((_9725 * DeferredDebug_1.gSsr.fade.y) * _9609) * ((DeferredDebug_1.gSsr.projection.y * 0.5) / (DeferredDebug_1.gSsr.viewport.w * max(_9608, 0.0500000007450580596923828125)));
                            vec3 _8151;
                            if (_9726 > 1.0)
                            {
                                float _8183 = (DeferredDebug_1.gSsr.viewport.y + (1.0 / DeferredDebug_1.gSsr.viewport.w)) - 1.0;
                                float _8184 = _8167 * _9726;
                                float _8192 = clamp(log2(max(max(_8167, _8184 * 0.5), 1.0)), 0.0, DeferredDebug_1.gSsr.target.z);
                                int _8152 = 0;
                                _8151 = vec3(0.0);
                                vec3 _8449;
                                float _8604;
                                float _8621;
                                float _8638;
                                for (;;)
                                {
                                    if (!(_8152 < 4))
                                    {
                                        break;
                                    }
                                    vec2 _8213 = vec2(_9607.x, clamp(_9607.y + ((((float(_8152) + _7442) * 0.5) - 1.0) * _8184), DeferredDebug_1.gSsr.viewport.y, _8183));
                                    _8448 = false;
                                    do
                                    {
                                        float _8462 = 1.0 / ((DeferredDebug_1.gSsr.projection.y * 0.5) / (DeferredDebug_1.gSsr.viewport.w * max(_9608, 0.0500000007450580596923828125)));
                                        vec2 _8465 = _8213 / DeferredDebug_1.gSsr.target.xy;
                                        int _8450 = 0;
                                        float _8451 = _8192;
                                        float _8452 = 1.0;
                                        vec3 _8453 = vec3(0.0);
                                        vec2 _8467 = _8213 - vec2(0.5);
                                        for (;;)
                                        {
                                            if (!(_8450 < 8))
                                            {
                                                break;
                                            }
                                            if (_8451 <= 0.0)
                                            {
                                                break;
                                            }
                                            float _8481 = _8451;
                                            vec4 _8482 = textureLod(tex11, _8465, _8481);
                                            float _8609 = (0.25 + (0.0500000007450580596923828125 * _9608)) + (exp2(_8481) * _8462);
                                            float _8611 = abs(_8482.w - _9608);
                                            if (_8611 < (2.0 * _8609))
                                            {
                                                _8604 = clamp(2.0 - (_8611 / _8609), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _8604 = 0.0;
                                            }
                                            float _8489 = _8452;
                                            float _8490 = _8604 * _8489;
                                            vec3 _8494 = _8453 + (_8482.xyz * _8490);
                                            float _8496 = _8489 - _8490;
                                            if (_8496 <= 0.001000000047497451305389404296875)
                                            {
                                                _8448 = true;
                                                _8449 = _8494;
                                                break;
                                            }
                                            _8450++;
                                            _8451 -= 1.0;
                                            _8452 = _8496;
                                            _8453 = _8494;
                                            continue;
                                        }
                                        if (_8448)
                                        {
                                            break;
                                        }
                                        vec4 _8511 = textureLod(tex11, _8465, 0.0);
                                        vec4 _8454 = _8511;
                                        float _8626 = (0.25 + (0.0500000007450580596923828125 * _9608)) + _8462;
                                        float _8628 = abs(_8511.w - _9608);
                                        if (_8628 < (2.0 * _8626))
                                        {
                                            _8621 = clamp(2.0 - (_8628 / _8626), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _8621 = 0.0;
                                        }
                                        if (_8621 < 1.0)
                                        {
                                            vec2 _8517 = floor(_8467);
                                            vec2 _8518 = _8467 - _8517;
                                            int _8455 = 0;
                                            vec3 _8457 = vec3(0.0);
                                            float _8456 = 0.0;
                                            for (;;)
                                            {
                                                if (!(_8455 < 4))
                                                {
                                                    break;
                                                }
                                                int _8527 = _8455;
                                                vec2 _8533 = vec2(float(_8527 & 1), float(_8527 >> 1));
                                                vec2 _8536 = (_8517 + _8533) + vec2(0.5);
                                                vec4 _8544 = texelFetch(tex11, ivec2(int(_8536.x), int(_8536.y)), 0);
                                                vec2 _8548 = mix(vec2(1.0) - _8518, _8518, _8533);
                                                float _8643 = (0.25 + (0.0500000007450580596923828125 * _9608)) + _8462;
                                                float _8645 = abs(_8544.w - _9608);
                                                if (_8645 < (2.0 * _8643))
                                                {
                                                    _8638 = clamp(2.0 - (_8645 / _8643), 0.0, 1.0);
                                                }
                                                else
                                                {
                                                    _8638 = 0.0;
                                                }
                                                float _8554 = (_8548.x * _8548.y) * _8638;
                                                _8455++;
                                                _8457 += (_8544.xyz * _8554);
                                                _8456 += _8554;
                                                continue;
                                            }
                                            if (_8456 > 0.001000000047497451305389404296875)
                                            {
                                                vec4 _8574 = _8454;
                                                vec3 _8577 = mix(_8457 / vec3(_8456), _8574.xyz, vec3(_8621));
                                                vec4 _10131 = _8574;
                                                _10131.x = _8577.x;
                                                _10131.y = _8577.y;
                                                _10131.z = _8577.z;
                                                _8454 = _10131;
                                            }
                                        }
                                        _8448 = true;
                                        _8449 = _8453 + (_8454.xyz * _8452);
                                        break;
                                    } while(false);
                                    _8152++;
                                    _8151 += _8449;
                                    continue;
                                }
                                _8151 *= vec3(0.25);
                            }
                            else
                            {
                                _8241 = false;
                                vec3 _8242;
                                do
                                {
                                    float _8255 = 1.0 / ((DeferredDebug_1.gSsr.projection.y * 0.5) / (DeferredDebug_1.gSsr.viewport.w * max(_9608, 0.0500000007450580596923828125)));
                                    vec2 _8258 = _9607 / DeferredDebug_1.gSsr.target.xy;
                                    int _8243 = 0;
                                    float _8244 = clamp(log2(max(_8167, 1.0)), 0.0, DeferredDebug_1.gSsr.target.z);
                                    float _8245 = 1.0;
                                    vec3 _8246 = vec3(0.0);
                                    vec2 _8260 = _9607 - vec2(0.5);
                                    float _8397;
                                    for (;;)
                                    {
                                        if (!(_8243 < 8))
                                        {
                                            break;
                                        }
                                        if (_8244 <= 0.0)
                                        {
                                            break;
                                        }
                                        float _8274 = _8244;
                                        vec4 _8275 = textureLod(tex11, _8258, _8274);
                                        float _8402 = (0.25 + (0.0500000007450580596923828125 * _9608)) + (exp2(_8274) * _8255);
                                        float _8404 = abs(_8275.w - _9608);
                                        if (_8404 < (2.0 * _8402))
                                        {
                                            _8397 = clamp(2.0 - (_8404 / _8402), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _8397 = 0.0;
                                        }
                                        float _8282 = _8245;
                                        float _8283 = _8397 * _8282;
                                        vec3 _8287 = _8246 + (_8275.xyz * _8283);
                                        float _8289 = _8282 - _8283;
                                        if (_8289 <= 0.001000000047497451305389404296875)
                                        {
                                            _8241 = true;
                                            _8242 = _8287;
                                            break;
                                        }
                                        _8243++;
                                        _8244 -= 1.0;
                                        _8245 = _8289;
                                        _8246 = _8287;
                                        continue;
                                    }
                                    if (_8241)
                                    {
                                        break;
                                    }
                                    vec4 _8304 = textureLod(tex11, _8258, 0.0);
                                    vec4 _8247 = _8304;
                                    float _8419 = (0.25 + (0.0500000007450580596923828125 * _9608)) + _8255;
                                    float _8421 = abs(_8304.w - _9608);
                                    float _8414;
                                    if (_8421 < (2.0 * _8419))
                                    {
                                        _8414 = clamp(2.0 - (_8421 / _8419), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _8414 = 0.0;
                                    }
                                    if (_8414 < 1.0)
                                    {
                                        vec2 _8310 = floor(_8260);
                                        vec2 _8311 = _8260 - _8310;
                                        int _8248 = 0;
                                        vec3 _8250 = vec3(0.0);
                                        float _8249 = 0.0;
                                        float _8431;
                                        for (;;)
                                        {
                                            if (!(_8248 < 4))
                                            {
                                                break;
                                            }
                                            int _8320 = _8248;
                                            vec2 _8326 = vec2(float(_8320 & 1), float(_8320 >> 1));
                                            vec2 _8329 = (_8310 + _8326) + vec2(0.5);
                                            vec4 _8337 = texelFetch(tex11, ivec2(int(_8329.x), int(_8329.y)), 0);
                                            vec2 _8341 = mix(vec2(1.0) - _8311, _8311, _8326);
                                            float _8436 = (0.25 + (0.0500000007450580596923828125 * _9608)) + _8255;
                                            float _8438 = abs(_8337.w - _9608);
                                            if (_8438 < (2.0 * _8436))
                                            {
                                                _8431 = clamp(2.0 - (_8438 / _8436), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _8431 = 0.0;
                                            }
                                            float _8347 = (_8341.x * _8341.y) * _8431;
                                            _8248++;
                                            _8250 += (_8337.xyz * _8347);
                                            _8249 += _8347;
                                            continue;
                                        }
                                        if (_8249 > 0.001000000047497451305389404296875)
                                        {
                                            vec4 _8367 = _8247;
                                            vec3 _8370 = mix(_8250 / vec3(_8249), _8367.xyz, vec3(_8414));
                                            vec4 _10125 = _8367;
                                            _10125.x = _8370.x;
                                            _10125.y = _8370.y;
                                            _10125.z = _8370.z;
                                            _8247 = _10125;
                                        }
                                    }
                                    _8241 = true;
                                    _8242 = _8246 + (_8247.xyz * _8245);
                                    break;
                                } while(false);
                                _8151 = _8242;
                            }
                            _8150 = vec4(_8151, _9610);
                            break;
                        } while(false);
                        _7094 = vec4(_8150.xyz * _8150.w, _8150.w) * (1.0 - _7443);
                    }
                    else
                    {
                        _7094 = vec4(0.0);
                    }
                    if (_7443 > 0.0)
                    {
                        vec2 _7160 = floor(_7129) + vec2(0.5);
                        bool _7162 = (_3810 & 1024) != 0;
                        vec4 _8674;
                        do
                        {
                            vec2 _8692 = _7160 / DeferredDebug_1.gSsr.target.xy;
                            int _8675 = 0;
                            float _8676 = 1.0;
                            float _8677 = 0.0;
                            float _8678 = 0.0;
                            for (;;)
                            {
                                if (!(_8675 < 3))
                                {
                                    break;
                                }
                                int _8701 = _8675;
                                float _8706 = min(3.0 + (float(_8701) * 2.0), DeferredDebug_1.gSsrBlur.y);
                                float _8711 = _8676;
                                _8675++;
                                _8676 = _8711 * 0.0625;
                                _8677 += (textureLod(tex12, _8692, _8706).w * _8711);
                                _8678 += (textureLod(tex13, _8692, _8706).y * _8711);
                                continue;
                            }
                            if (_8677 <= 9.9999999747524270787835121154785e-07)
                            {
                                _8674 = vec4(0.0);
                                break;
                            }
                            float _8740 = (_8678 / _8677) * DeferredDebug_1.gSsr.params.z;
                            float _8742 = max(length(_7334), 0.0500000007450580596923828125);
                            float _8746 = _7334.z;
                            float _8923 = sqrt(max(_9726, 1.0));
                            vec2 _8753 = vec2(_9725 / _8923, _9725 * _8923) * ((_8740 * DeferredDebug_1.gSsr.fade.y) * ((DeferredDebug_1.gSsr.projection.y * 0.5) / (DeferredDebug_1.gSsr.viewport.w * max((_8746 * (_8742 + _8740)) / _8742, 0.0500000007450580596923828125))));
                            float _8756 = max(_8753.x, _8753.y);
                            float _8758 = DeferredDebug_1.gSsrBlur.x * 2.0;
                            float _8679;
                            if (_8756 > _8758)
                            {
                                _8679 = _8758 / _8756;
                            }
                            else
                            {
                                _8679 = 1.0;
                            }
                            vec2 _8766 = min(_8753, vec2(DeferredDebug_1.gSsrBlur.x)) * 2.0;
                            float _8777 = clamp(log2(max((0.4431134760379791259765625 * max(_8766.x, _8766.y)) / DeferredDebug_1.gSsrBlur.z, 1.0)), 0.0, DeferredDebug_1.gSsrBlur.y);
                            vec2 _8783 = DeferredDebug_1.gSsr.viewport.xy + (vec2(1.0) / DeferredDebug_1.gSsr.viewport.zw);
                            float _8785 = 0.100000001490116119384765625 + (0.0199999995529651641845703125 * _8746);
                            float _8787 = _7442 * 6.283185482025146484375;
                            int _8680 = 0;
                            vec4 _8682 = vec4(0.0);
                            float _8681 = 0.0;
                            bool _8683;
                            bool _8684;
                            bool _8685;
                            bool _8686;
                            vec3 _8969;
                            float _8983;
                            float _8984;
                            float _9028;
                            float _9029;
                            for (;;)
                            {
                                bool _8794_ladder_break = false;
                                do
                                {
                                    if (!(_8680 < 16))
                                    {
                                        _8794_ladder_break = true;
                                        break;
                                    }
                                    float _8802 = float(_8680) + 0.5;
                                    float _8807 = (float(_8680) * 2.3999631404876708984375) + _8787;
                                    vec2 _8814 = _7160 + (vec2(cos(_8807), sin(_8807)) * (_8766 * sqrt(_8802 * 0.0625)));
                                    float _8815 = _8814.x;
                                    if (_8815 < DeferredDebug_1.gSsr.viewport.x)
                                    {
                                        _8683 = true;
                                    }
                                    else
                                    {
                                        _8683 = _8814.y < DeferredDebug_1.gSsr.viewport.y;
                                    }
                                    if (_8683)
                                    {
                                        _8684 = true;
                                    }
                                    else
                                    {
                                        _8684 = _8815 >= _8783.x;
                                    }
                                    if (_8684)
                                    {
                                        _8685 = true;
                                    }
                                    else
                                    {
                                        _8685 = _8814.y >= _8783.y;
                                    }
                                    if (_8685)
                                    {
                                        break;
                                    }
                                    vec2 _8838 = floor(_8814) + vec2(0.5);
                                    vec4 _8846 = texelFetch(tex1, ivec2(int(_8838.x), int(_8838.y)), 0);
                                    int _8850 = int(_8846.w + 0.5);
                                    if ((_8850 & 3) != 1)
                                    {
                                        _8686 = true;
                                    }
                                    else
                                    {
                                        _8686 = ((_8850 & 1024) != 0) != _7162;
                                    }
                                    if (_8686)
                                    {
                                        break;
                                    }
                                    vec4 _8936 = texelFetch(tex11, ivec2(int(_8838.x), int(_8838.y)), 0);
                                    float _8938 = _8936.w;
                                    vec2 _8949 = (((_8838 - DeferredDebug_1.gSsr.viewport.xy) * DeferredDebug_1.gSsr.viewport.zw) * 2.0) - vec2(1.0);
                                    _8949.y = -_8949.y;
                                    if (_8846.z >= 1.5)
                                    {
                                        float _9032 = _8846.x;
                                        float _9037 = (1.0 - abs(_9032)) - abs(_8846.y);
                                        vec3 _9027 = vec3(_9032, _8846.y, _9037);
                                        if (_9037 < 0.0)
                                        {
                                            if (_9027.x >= 0.0)
                                            {
                                                _9028 = 1.0;
                                            }
                                            else
                                            {
                                                _9028 = -1.0;
                                            }
                                            if (_9027.y >= 0.0)
                                            {
                                                _9029 = 1.0;
                                            }
                                            else
                                            {
                                                _9029 = -1.0;
                                            }
                                            vec2 _9061 = (vec2(1.0) - abs(_9027.yx)) * vec2(_9028, _9029);
                                            vec3 _10142 = _9027;
                                            _10142.x = _9061.x;
                                            _10142.y = _9061.y;
                                            _9027 = _10142;
                                        }
                                        _8969 = normalize(_9027.xzy);
                                    }
                                    else
                                    {
                                        vec2 _8989 = (_8846.xy * 2.0) - vec2(1.0);
                                        float _8990 = _8989.x;
                                        float _8995 = (1.0 - abs(_8990)) - abs(_8989.y);
                                        vec3 _8982 = vec3(_8990, _8989.y, _8995);
                                        if (_8995 < 0.0)
                                        {
                                            if (_8982.x >= 0.0)
                                            {
                                                _8983 = 1.0;
                                            }
                                            else
                                            {
                                                _8983 = -1.0;
                                            }
                                            if (_8982.y >= 0.0)
                                            {
                                                _8984 = 1.0;
                                            }
                                            else
                                            {
                                                _8984 = -1.0;
                                            }
                                            vec2 _9019 = (vec2(1.0) - abs(_8982.yx)) * vec2(_8983, _8984);
                                            vec3 _10138 = _8982;
                                            _10138.x = _9019.x;
                                            _10138.y = _9019.y;
                                            _8982 = _10138;
                                        }
                                        _8969 = normalize(_8982);
                                    }
                                    float _8878 = (exp(_8802 * (-0.125)) * clamp(1.0 - (abs(dot(_7335, vec3(((_8949.x - DeferredDebug_1.gSsr.projection.z) * _8938) / DeferredDebug_1.gSsr.projection.x, ((_8949.y - DeferredDebug_1.gSsr.projection.w) * _8938) / DeferredDebug_1.gSsr.projection.y, _8938) - _7334)) / _8785), 0.0, 1.0)) * clamp((dot(_7335, _8969) - 0.800000011920928955078125) * 5.000000476837158203125, 0.0, 1.0);
                                    vec2 _8879 = _8814 / DeferredDebug_1.gSsr.target.xy;
                                    _8682 += (textureLod(tex12, _8879, _8777) * _8878);
                                    _8681 += (textureLod(tex13, _8879, _8777).x * _8878);
                                    break;
                                } while(false);
                                if (_8794_ladder_break)
                                {
                                    break;
                                }
                                _8680++;
                                continue;
                            }
                            if (_8681 <= 9.9999997473787516355514526367188e-05)
                            {
                                _8674 = vec4(0.0);
                                break;
                            }
                            _8674 = _8682 * (_8679 / _8681);
                            break;
                        } while(false);
                        _7094 += (_8674 * _7443);
                    }
                    vec3 _9074 = max(_7094.xyz, vec3(0.0)) * DeferredDebug_1.gTonemap.x;
                    vec3 _9080;
                    do
                    {
                        float _9088 = max(_9074.x, max(_9074.y, _9074.z));
                        if (_9088 <= DeferredDebug_1.gTonemap.y)
                        {
                            _9080 = _9074;
                            break;
                        }
                        float _9092 = 1.0 - DeferredDebug_1.gTonemap.y;
                        float _9098 = 1.0 - ((_9092 * _9092) / max((_9088 - DeferredDebug_1.gTonemap.y) + _9092, 9.9999999747524270787835121154785e-07));
                        _9080 = mix(_9074 * (_9098 / _9088), vec3(_9098), vec3(1.0 - (1.0 / ((DeferredDebug_1.gTonemap.z * (_9088 - _9098)) + 1.0))));
                        break;
                    } while(false);
                    vec3 _9149 = clamp(_9080, vec3(0.0), vec3(1.0));
                    vec3 _9117 = _9149 * 12.9200000762939453125;
                    vec3 _9121 = (pow(_9149, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _9111;
                    if (_9149.x <= 0.003130800090730190277099609375)
                    {
                        _9111 = _9117.x;
                    }
                    else
                    {
                        _9111 = _9121.x;
                    }
                    float _9112;
                    if (_9149.y <= 0.003130800090730190277099609375)
                    {
                        _9112 = _9117.y;
                    }
                    else
                    {
                        _9112 = _9121.y;
                    }
                    float _9113;
                    if (_9149.z <= 0.003130800090730190277099609375)
                    {
                        _9113 = _9117.z;
                    }
                    else
                    {
                        _9113 = _9121.z;
                    }
                    _7092 = (vec3(0.300000011920928955078125, 0.0, 0.0) * (1.0 - _7094.w)) + vec3(_9111, _9112, _9113);
                    break;
                } while(false);
                _3797 = _7092;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 20)
            {
                vec3 _9151;
                do
                {
                    vec2 _9260;
                    do
                    {
                        float _9272 = DeferredDebug_1.gClusters.z / max(DeferredDebug_1.gClusters.w, 1.0);
                        vec2 _9261 = uv;
                        if (_9272 > 1.0)
                        {
                            vec2 _10148 = _9261;
                            _10148.x = ((uv.x - 0.5) * _9272) + 0.5;
                            _9261 = _10148;
                        }
                        else
                        {
                            vec2 _10146 = _9261;
                            _10146.y = ((uv.y - 0.5) / _9272) + 0.5;
                            _9261 = _10146;
                        }
                        bool _9262;
                        if (_9261.x < 0.0)
                        {
                            _9262 = true;
                        }
                        else
                        {
                            _9262 = _9261.y < 0.0;
                        }
                        if (_9262)
                        {
                            _9262 = true;
                        }
                        else
                        {
                            _9262 = _9261.x > 1.0;
                        }
                        if (_9262)
                        {
                            _9262 = true;
                        }
                        else
                        {
                            _9262 = _9261.y > 1.0;
                        }
                        if (_9262)
                        {
                            _9260 = vec2(-1.0);
                            break;
                        }
                        _9260 = _9261;
                        break;
                    } while(false);
                    bool _9152;
                    if (DeferredDebug_1.gEnv.x > 0.0)
                    {
                        if (false)
                        {
                            _9152 = true;
                        }
                        else
                        {
                            _9152 = DeferredDebug_1.gEnv.w > 0.0;
                        }
                    }
                    else
                    {
                        _9152 = false;
                    }
                    bool _9153;
                    if (!_9152)
                    {
                        _9153 = true;
                    }
                    else
                    {
                        _9153 = _9260.x < 0.0;
                    }
                    if (_9153)
                    {
                        float _9155;
                        if (!_9152)
                        {
                            _9155 = 0.100000001490116119384765625;
                        }
                        else
                        {
                            _9155 = 0.0;
                        }
                        _9151 = vec3(_9155);
                        break;
                    }
                    float _9192 = _9260.x * 4.0;
                    float _9195 = (_9260.y * 4.0) - 0.5;
                    int _9198 = int(floor(_9192));
                    int _9200 = int(floor(_9195));
                    int _9154;
                    if (_9200 == 1)
                    {
                        if (_9198 == 0)
                        {
                            _9154 = 1;
                        }
                        else
                        {
                            if (_9198 == 1)
                            {
                                _9154 = 4;
                            }
                            else
                            {
                                if (_9198 == 2)
                                {
                                    _9154 = 0;
                                }
                                else
                                {
                                    _9154 = 5;
                                }
                            }
                        }
                    }
                    else
                    {
                        bool _9203 = _9198 == 1;
                        if (_9203)
                        {
                            _9152 = _9200 == 0;
                        }
                        else
                        {
                            _9152 = false;
                        }
                        if (_9152)
                        {
                            _9154 = 2;
                        }
                        else
                        {
                            if (_9203)
                            {
                                _9152 = _9200 == 2;
                            }
                            else
                            {
                                _9152 = false;
                            }
                            if (_9152)
                            {
                                _9154 = 3;
                            }
                            else
                            {
                                _9154 = -1;
                            }
                        }
                    }
                    if (_9154 < 0)
                    {
                        _9152 = true;
                    }
                    else
                    {
                        _9152 = _9195 < 0.0;
                    }
                    if (_9152)
                    {
                        _9151 = vec3(0.0500000007450580596923828125);
                        break;
                    }
                    vec2 _9244 = fract(vec2(_9192, _9195));
                    vec3 _9322;
                    vec3 _9323;
                    vec3 _9324;
                    if (_9154 == 0)
                    {
                        _9322 = vec3(1.0, 0.0, 0.0);
                        _9323 = vec3(0.0, 0.0, -1.0);
                        _9324 = vec3(0.0, 1.0, 0.0);
                    }
                    else
                    {
                        if (_9154 == 1)
                        {
                            _9322 = vec3(-1.0, 0.0, 0.0);
                            _9323 = vec3(0.0, 0.0, 1.0);
                            _9324 = vec3(0.0, 1.0, 0.0);
                        }
                        else
                        {
                            if (_9154 == 2)
                            {
                                _9322 = vec3(0.0, 1.0, 0.0);
                                _9323 = vec3(1.0, 0.0, 0.0);
                                _9324 = vec3(0.0, 0.0, -1.0);
                            }
                            else
                            {
                                if (_9154 == 3)
                                {
                                    _9322 = vec3(0.0, -1.0, 0.0);
                                    _9323 = vec3(1.0, 0.0, 0.0);
                                    _9324 = vec3(0.0, 0.0, 1.0);
                                }
                                else
                                {
                                    if (_9154 == 5)
                                    {
                                        _9322 = vec3(0.0, 0.0, -1.0);
                                        _9323 = vec3(-1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        _9322 = vec3(0.0, 0.0, 1.0);
                                        _9323 = vec3(1.0, 0.0, 0.0);
                                    }
                                    _9324 = vec3(0.0, 1.0, 0.0);
                                }
                            }
                        }
                    }
                    vec3 _9355 = (_9322 + (_9323 * ((_9244.x * 2.0) - 1.0))) + (_9324 * (1.0 - (_9244.y * 2.0)));
                    vec4 _9364;
                    do
                    {
                        if (true)
                        {
                            _9364 = textureLod(tex14, _9355, DeferredDebug_1.gEnv.y);
                            break;
                        }
                        _9364 = textureLod(tex10, _9355, DeferredDebug_1.gEnv.y);
                        break;
                    } while(false);
                    vec3 _9382 = max(_9364.xyz, vec3(0.0)) * DeferredDebug_1.gTonemap.x;
                    vec3 _9388;
                    do
                    {
                        float _9396 = max(_9382.x, max(_9382.y, _9382.z));
                        if (_9396 <= DeferredDebug_1.gTonemap.y)
                        {
                            _9388 = _9382;
                            break;
                        }
                        float _9400 = 1.0 - DeferredDebug_1.gTonemap.y;
                        float _9406 = 1.0 - ((_9400 * _9400) / max((_9396 - DeferredDebug_1.gTonemap.y) + _9400, 9.9999999747524270787835121154785e-07));
                        _9388 = mix(_9382 * (_9406 / _9396), vec3(_9406), vec3(1.0 - (1.0 / ((DeferredDebug_1.gTonemap.z * (_9396 - _9406)) + 1.0))));
                        break;
                    } while(false);
                    vec3 _9457 = clamp(_9388, vec3(0.0), vec3(1.0));
                    vec3 _9425 = _9457 * 12.9200000762939453125;
                    vec3 _9429 = (pow(_9457, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _9419;
                    if (_9457.x <= 0.003130800090730190277099609375)
                    {
                        _9419 = _9425.x;
                    }
                    else
                    {
                        _9419 = _9429.x;
                    }
                    float _9420;
                    if (_9457.y <= 0.003130800090730190277099609375)
                    {
                        _9420 = _9425.y;
                    }
                    else
                    {
                        _9420 = _9429.y;
                    }
                    float _9421;
                    if (_9457.z <= 0.003130800090730190277099609375)
                    {
                        _9421 = _9425.z;
                    }
                    else
                    {
                        _9421 = _9429.z;
                    }
                    _9151 = vec3(_9419, _9420, _9421);
                    break;
                } while(false);
                _3797 = _9151;
                break;
            }
            if (DeferredDebug_1.gTiles.data[index].x == 9)
            {
                vec4 _3963 = texture(tex4, uv);
                vec3 _9462 = max(_3963.xyz, vec3(0.0)) * DeferredDebug_1.gTonemap.x;
                vec3 _9468;
                do
                {
                    float _9476 = max(_9462.x, max(_9462.y, _9462.z));
                    if (_9476 <= DeferredDebug_1.gTonemap.y)
                    {
                        _9468 = _9462;
                        break;
                    }
                    float _9480 = 1.0 - DeferredDebug_1.gTonemap.y;
                    float _9486 = 1.0 - ((_9480 * _9480) / max((_9476 - DeferredDebug_1.gTonemap.y) + _9480, 9.9999999747524270787835121154785e-07));
                    _9468 = mix(_9462 * (_9486 / _9476), vec3(_9486), vec3(1.0 - (1.0 / ((DeferredDebug_1.gTonemap.z * (_9476 - _9486)) + 1.0))));
                    break;
                } while(false);
                vec3 _9537 = clamp(_9468, vec3(0.0), vec3(1.0));
                vec3 _9505 = _9537 * 12.9200000762939453125;
                vec3 _9509 = (pow(_9537, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                float _9499;
                if (_9537.x <= 0.003130800090730190277099609375)
                {
                    _9499 = _9505.x;
                }
                else
                {
                    _9499 = _9509.x;
                }
                float _9500;
                if (_9537.y <= 0.003130800090730190277099609375)
                {
                    _9500 = _9505.y;
                }
                else
                {
                    _9500 = _9509.y;
                }
                float _9501;
                if (_9537.z <= 0.003130800090730190277099609375)
                {
                    _9501 = _9505.z;
                }
                else
                {
                    _9501 = _9509.z;
                }
                _3797 = vec3(_9499, _9500, _9501);
                break;
            }
            vec4 _3971 = texture(tex4, uv);
            vec3 _3978 = max(_3971.xyz, vec3(0.0)) * DeferredDebug_1.gTonemap.x;
            float _3983 = max(_3978.x, max(_3978.y, _3978.z));
            if (_3983 <= 1.0)
            {
                vec3 _9576 = clamp(_3978, vec3(0.0), vec3(1.0));
                vec3 _9544 = _9576 * 12.9200000762939453125;
                vec3 _9548 = (pow(_9576, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                float _9538;
                if (_9576.x <= 0.003130800090730190277099609375)
                {
                    _9538 = _9544.x;
                }
                else
                {
                    _9538 = _9548.x;
                }
                float _9539;
                if (_9576.y <= 0.003130800090730190277099609375)
                {
                    _9539 = _9544.y;
                }
                else
                {
                    _9539 = _9548.y;
                }
                float _9540;
                if (_9576.z <= 0.003130800090730190277099609375)
                {
                    _9540 = _9544.z;
                }
                else
                {
                    _9540 = _9548.z;
                }
                _3797 = vec3(0.4000000059604644775390625 * dot(vec3(_9538, _9539, _9540), vec3(0.2125999927520751953125, 0.715200006961822509765625, 0.072200000286102294921875)));
                break;
            }
            if (_3983 <= 2.0)
            {
                _3797 = vec3(1.0, 1.0, 0.0);
                break;
            }
            if (_3983 <= 4.0)
            {
                _3797 = vec3(1.0, 0.5, 0.0);
                break;
            }
            if (_3983 <= 8.0)
            {
                _3798 = vec3(1.0, 0.0, 0.0);
            }
            else
            {
                _3798 = vec3(1.0, 0.0, 1.0);
            }
            _3797 = _3798;
            break;
        } while(false);
        rhi_FragColor = vec4(_3797, 1.0);
        break;
    } while(false);
}

