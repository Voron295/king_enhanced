#version 330
// Сгенерировано tools/shaders/build_shaders.py из DeferredReflect.slang (PSReflect), не править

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

struct _Array_std140_vector_float_4_32
{
    vec4 data[32];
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

layout(std140) uniform EnvReflectLights
{
    ivec4 gEnvLightCount;
    _Array_std140_vector_float_4_32 gEnvLights;
    _Array_std140_vector_float_4_32 gEnvLightColors;
} EnvReflectLights_1;

uniform sampler2D tex1;
uniform sampler2D tex0;
uniform sampler2D tex3;
uniform sampler2D tex12;
uniform sampler2D tex13;
uniform sampler2D tex11;
uniform samplerCube tex10;
uniform samplerCube tex14;
uniform sampler2D tex2;

in vec2 vUv;
layout(location = 0) out vec4 rhi_FragColor;

void main()
{
    bool _5458 = false;
    bool _4650 = false;
    bool _4443 = false;
    do
    {
        vec4 sampled = texture(tex1, vUv);
        int encoded = int(sampled.w + 0.5);
        if ((encoded & 3) != 1)
        {
            rhi_FragColor = vec4(0.0);
            break;
        }
        vec4 sampled_1 = texture(tex0, vUv);
        float _6468;
        float _6469;
        float _6470;
        float _6471;
        bool _6472;
        bool _6473;
        do
        {
            float _6499 = 0.0;
            float _6500 = 0.0;
            float _6501 = 1.0;
            float _6502 = 1.0;
            bool _6503 = false;
            bool _6504 = false;
            if ((encoded & 3) != 1)
            {
                _6468 = _6499;
                _6469 = _6500;
                _6470 = _6501;
                _6471 = _6502;
                _6472 = _6503;
                _6473 = _6504;
                break;
            }
            if ((encoded & 1024) != 0)
            {
                if (DeferredReflect_1.gWet.z <= 0.0)
                {
                    _6468 = _6499;
                    _6469 = _6500;
                    _6470 = _6501;
                    _6471 = _6502;
                    _6472 = _6503;
                    _6473 = _6504;
                    break;
                }
                bool _3255 = DeferredReflect_1.gPuddle.x > 0.5;
                float _3216;
                if (_3255)
                {
                    float _3258 = sampled.z;
                    float _3289;
                    do
                    {
                        if (_3258 >= 1.5)
                        {
                            _3289 = _3258 - 2.0;
                            break;
                        }
                        float _3290;
                        if (_3258 < 0.0)
                        {
                            _3290 = (-1.0) - _3258;
                        }
                        else
                        {
                            _3290 = _3258;
                        }
                        _3289 = _3290;
                        break;
                    } while(false);
                    _3216 = clamp(_3289, 0.0, 1.0);
                }
                else
                {
                    _3216 = 0.0;
                }
                _6499 = mix(clamp(sampled_1.w * DeferredReflect_1.gWet.x, 0.0, 1.0), DeferredReflect_1.gPuddle.w, _3216) * DeferredReflect_1.gWet.w;
                _6500 = DeferredReflect_1.gWet.y;
                if (_3255)
                {
                    _3216 = mix(DeferredReflect_1.gPuddle.y, DeferredReflect_1.gPuddle.z, _3216);
                }
                else
                {
                    _3216 = sqrt(2.0 / (max(DeferredReflect_1.gWet.z, 0.0) + 2.0));
                }
                _6501 = _3216;
                _6502 = mix(DeferredReflect_1.gStretch.x, 1.0, _3216);
                _6503 = true;
            }
            else
            {
                bool _3215;
                if (DeferredReflect_1.gPaint.x > 0.0)
                {
                    _3215 = sampled.z >= 0.0;
                }
                else
                {
                    _3215 = false;
                }
                if (_3215)
                {
                    _6499 = sampled_1.w;
                    _6500 = DeferredReflect_1.gPaint.x;
                    _6501 = DeferredReflect_1.gPaint.z;
                    _6503 = DeferredReflect_1.gPaint.y > 0.5;
                    _6504 = true;
                }
            }
            _6468 = _6499;
            _6469 = _6500;
            _6470 = _6501;
            _6471 = _6502;
            _6472 = _6503;
            _6473 = _6504;
            break;
        } while(false);
        if (_6468 <= 0.0)
        {
            rhi_FragColor = vec4(0.0);
            break;
        }
        vec4 sampled_2 = texture(tex3, vUv);
        float _3321 = DeferredReflect_1.gDepthParams.y / (sampled_2.x - DeferredReflect_1.gDepthParams.x);
        vec2 _3335 = ((((vUv * DeferredReflect_1.gTargetSize.xy) - DeferredReflect_1.gViewport.xy) * DeferredReflect_1.gViewport.zw) * 2.0) - vec2(1.0);
        _3335.y = -_3335.y;
        vec3 _3358 = vec3(((_3335.x - DeferredReflect_1.gProjection.z) * _3321) / DeferredReflect_1.gProjection.x, ((_3335.y - DeferredReflect_1.gProjection.w) * _3321) / DeferredReflect_1.gProjection.y, _3321);
        vec3 _3359;
        if (sampled.z >= 1.5)
        {
            float _3422 = sampled.x;
            float _3427 = (1.0 - abs(_3422)) - abs(sampled.y);
            vec3 _3417 = vec3(_3422, sampled.y, _3427);
            if (_3427 < 0.0)
            {
                float _3418;
                if (_3417.x >= 0.0)
                {
                    _3418 = 1.0;
                }
                else
                {
                    _3418 = -1.0;
                }
                float _3419;
                if (_3417.y >= 0.0)
                {
                    _3419 = 1.0;
                }
                else
                {
                    _3419 = -1.0;
                }
                vec2 _3451 = (vec2(1.0) - abs(_3417.yx)) * vec2(_3418, _3419);
                vec3 _6572 = _3417;
                _6572.x = _3451.x;
                _6572.y = _3451.y;
                _3417 = _6572;
            }
            _3359 = normalize(_3417.xzy);
        }
        else
        {
            vec2 _3379 = (sampled.xy * 2.0) - vec2(1.0);
            float _3380 = _3379.x;
            float _3385 = (1.0 - abs(_3380)) - abs(_3379.y);
            vec3 _3372 = vec3(_3380, _3379.y, _3385);
            if (_3385 < 0.0)
            {
                float _3373;
                if (_3372.x >= 0.0)
                {
                    _3373 = 1.0;
                }
                else
                {
                    _3373 = -1.0;
                }
                float _3374;
                if (_3372.y >= 0.0)
                {
                    _3374 = 1.0;
                }
                else
                {
                    _3374 = -1.0;
                }
                vec2 _3409 = (vec2(1.0) - abs(_3372.yx)) * vec2(_3373, _3374);
                vec3 _6568 = _3372;
                _6568.x = _3409.x;
                _6568.y = _3409.y;
                _3372 = _6568;
            }
            _3359 = normalize(_3372);
        }
        vec3 _480 = normalize(-_3358);
        vec4 _3465 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * sqrt(clamp(_6470, 0.0, 1.0))) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
        float _3466 = _3465.x;
        vec2 _3477 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_3466 * _3466, exp2((-9.27999973297119140625) * clamp(dot(_3359, _480), 0.0, 1.0))) * _3466) + _3465.y)) + _3465.zw;
        vec3 _525 = reflect(-_480, _3359);
        vec3 _553 = normalize(((DeferredReflect_1.gViewToWorld.data[0].xyz * _525.x) + (DeferredReflect_1.gViewToWorld.data[1].xyz * _525.y)) + (DeferredReflect_1.gViewToWorld.data[2].xyz * _525.z));
        vec3 world = (((DeferredReflect_1.gViewToWorld.data[0].xyz * _3358.x) + (DeferredReflect_1.gViewToWorld.data[1].xyz * _3358.y)) + (DeferredReflect_1.gViewToWorld.data[2].xyz * _3358.z)) + DeferredReflect_1.gViewToWorld.data[3].xyz;
        float hitTravel;
        float free;
        vec4 ssr;
        if (_6472)
        {
            float _3530 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
            float _3531;
            if (DeferredReflect_1.gSsrBlur.w > 0.0)
            {
                _3531 = smoothstep(0.0599999986588954925537109375, 0.100000001490116119384765625, _6470);
            }
            else
            {
                _3531 = 0.0;
            }
            if (_3531 < 1.0)
            {
                vec3 _3548 = _3358 + (_3359 * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_3358.z))));
                vec2 _6350;
                float _6351;
                float _6352;
                float _6353;
                float _6354;
                do
                {
                    vec2 _6386 = vec2(0.0);
                    float _6387 = 0.0;
                    float _6388 = 0.0;
                    float _6389 = 0.0;
                    float _6390 = 0.0;
                    bool _3571;
                    if (DeferredReflect_1.gSsr.target.w <= 0.0)
                    {
                        _3571 = true;
                    }
                    else
                    {
                        _3571 = _6470 >= DeferredReflect_1.gSsr.params.w;
                    }
                    if (_3571)
                    {
                        _3571 = true;
                    }
                    else
                    {
                        _3571 = _3548.z <= 0.0500000007450580596923828125;
                    }
                    if (_3571)
                    {
                        _6350 = _6386;
                        _6351 = _6387;
                        _6352 = _6388;
                        _6353 = _6389;
                        _6354 = _6390;
                        break;
                    }
                    float _3626 = _525.z;
                    float _3572;
                    if (_3626 < 0.0)
                    {
                        _3572 = min(DeferredReflect_1.gSsr.params.z, (_3548.z - 0.0500000007450580596923828125) / (-_3626));
                    }
                    else
                    {
                        _3572 = DeferredReflect_1.gSsr.params.z;
                    }
                    if (_3572 <= 0.0)
                    {
                        _6350 = _6386;
                        _6351 = _6387;
                        _6352 = _6388;
                        _6353 = _6389;
                        _6354 = _6390;
                        break;
                    }
                    vec3 _3643 = _3548 + (_525 * _3572);
                    float _3932 = _3548.z;
                    vec3 _3953 = vec3((((vec2(((_3548.x * DeferredReflect_1.gSsr.projection.x) / _3932) + DeferredReflect_1.gSsr.projection.z, -(((_3548.y * DeferredReflect_1.gSsr.projection.y) / _3932) + DeferredReflect_1.gSsr.projection.w)) * 0.5) + vec2(0.5)) / DeferredReflect_1.gSsr.viewport.zw) + DeferredReflect_1.gSsr.viewport.xy, 1.0 / _3932);
                    float _3960 = _3643.z;
                    vec3 _3981 = vec3((((vec2(((_3643.x * DeferredReflect_1.gSsr.projection.x) / _3960) + DeferredReflect_1.gSsr.projection.z, -(((_3643.y * DeferredReflect_1.gSsr.projection.y) / _3960) + DeferredReflect_1.gSsr.projection.w)) * 0.5) + vec2(0.5)) / DeferredReflect_1.gSsr.viewport.zw) + DeferredReflect_1.gSsr.viewport.xy, 1.0 / _3960);
                    vec2 _3653 = (DeferredReflect_1.gSsr.viewport.xy + (vec2(1.0) / DeferredReflect_1.gSsr.viewport.zw)) - vec2(1.0);
                    vec2 _3654 = _3981.xy;
                    vec2 _3655 = _3953.xy;
                    vec2 _3656 = _3654 - _3655;
                    float _3657 = length(_3656);
                    float _3982;
                    if (_3656.x > 0.0)
                    {
                        _3982 = min(1.0, (_3653.x - _3953.x) / _3656.x);
                    }
                    else
                    {
                        if (_3656.x < 0.0)
                        {
                            _3982 = min(1.0, (DeferredReflect_1.gSsr.viewport.x - _3953.x) / _3656.x);
                        }
                        else
                        {
                            _3982 = 1.0;
                        }
                    }
                    if (_3656.y > 0.0)
                    {
                        _3982 = min(_3982, (_3653.y - _3953.y) / _3656.y);
                    }
                    else
                    {
                        if (_3656.y < 0.0)
                        {
                            _3982 = min(_3982, (DeferredReflect_1.gSsr.viewport.y - _3953.y) / _3656.y);
                        }
                    }
                    float _4025 = max(_3982, 0.0);
                    if ((_3657 * _4025) < 1.5)
                    {
                        _6350 = _6386;
                        _6351 = _6387;
                        _6352 = _6388;
                        _6353 = _6389;
                        _6354 = _6390;
                        break;
                    }
                    int _3666 = clamp(int(DeferredReflect_1.gSsr.params.x), 1, 64);
                    float _3575 = -1.0;
                    _3571 = true;
                    bool _3573 = false;
                    float _3576 = _3548.z;
                    float _3577 = 0.0;
                    bool _3574 = true;
                    float _3578 = 0.0;
                    int _3579 = 0;
                    int _3580 = 0;
                    float _3668 = _3953.z;
                    float _3669 = _3981.z;
                    float _3673 = float(_3666);
                    float _3677 = _3669 - _3668;
                    float _3581;
                    float _3582;
                    bool _3583;
                    bool _3584;
                    bool _3585;
                    bool _3586;
                    bool _3587;
                    bool _3588;
                    bool _3589;
                    bool _3593;
                    float _3594;
                    float _3595;
                    for (;;)
                    {
                        if (!(_3579 < 128))
                        {
                            _3581 = -1.0;
                            break;
                        }
                        if (_3580 >= _3666)
                        {
                            _3581 = -1.0;
                            break;
                        }
                        float _3696 = (((float(_3580) + 1.0) - _3530) / _3673) * _4025;
                        float _3698 = 1.0 / mix(_3668, _3669, _3696);
                        float _3701 = (_3575 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                        if (_3571)
                        {
                            _3583 = !_3573;
                        }
                        else
                        {
                            _3583 = false;
                        }
                        if (_3583)
                        {
                            _3584 = _3575 > 0.0;
                        }
                        else
                        {
                            _3584 = false;
                        }
                        if (_3584)
                        {
                            _3585 = _3576 < _3701;
                        }
                        else
                        {
                            _3585 = false;
                        }
                        if (_3585)
                        {
                            _3586 = _3701 < _3698;
                        }
                        else
                        {
                            _3586 = false;
                        }
                        if (_3586)
                        {
                            float _3731 = ((1.0 / _3701) - _3668) / _3677;
                            if (_3731 > _3577)
                            {
                                _3587 = _3731 < _3696;
                            }
                            else
                            {
                                _3587 = false;
                            }
                            if (_3587)
                            {
                                _3581 = _3731;
                                _3582 = _3701;
                            }
                            else
                            {
                                _3581 = _3696;
                                _3582 = _3698;
                            }
                        }
                        else
                        {
                            _3587 = _3586;
                            _3581 = _3696;
                            _3582 = _3698;
                        }
                        if (!_3587)
                        {
                            _3580++;
                        }
                        if ((_3581 * _3657) >= 1.5)
                        {
                            vec2 _3755 = mix(_3655, _3654, vec2(_3581));
                            float _4046 = DeferredReflect_1.gDepthParams.y / (texelFetch(tex3, ivec2(int(_3755.x), int(_3755.y)), 0).x - DeferredReflect_1.gDepthParams.x);
                            float _3758 = _3582 - _4046;
                            if (_3758 > 0.0)
                            {
                                _3588 = _3571;
                            }
                            else
                            {
                                _3588 = false;
                            }
                            if (_3588)
                            {
                                _3589 = _3758 < (DeferredReflect_1.gSsr.params.y + abs(_3582 - _3576));
                            }
                            else
                            {
                                _3589 = false;
                            }
                            if (_3589)
                            {
                                float _3590 = _3577;
                                float _3591 = _3581;
                                int _3592 = 0;
                                for (;;)
                                {
                                    if (!(_3592 < 5))
                                    {
                                        break;
                                    }
                                    float _3789 = (_3590 + _3591) * 0.5;
                                    vec2 _3793 = mix(_3655, _3654, vec2(_3789));
                                    if ((1.0 / mix(_3668, _3669, _3789)) > (DeferredReflect_1.gDepthParams.y / (texelFetch(tex3, ivec2(int(_3793.x), int(_3793.y)), 0).x - DeferredReflect_1.gDepthParams.x)))
                                    {
                                        _3594 = _3590;
                                        _3595 = _3789;
                                    }
                                    else
                                    {
                                        _3594 = _3789;
                                        _3595 = _3591;
                                    }
                                    _3590 = _3594;
                                    _3591 = _3595;
                                    _3592++;
                                    continue;
                                }
                                float _3811 = 1.0 / mix(_3668, _3669, _3590);
                                float _3814 = 1.0 / mix(_3668, _3669, _3591);
                                vec2 _3819 = mix(_3655, _3654, vec2(_3591));
                                if ((_3814 - (DeferredReflect_1.gDepthParams.y / (texelFetch(tex3, ivec2(int(_3819.x), int(_3819.y)), 0).x - DeferredReflect_1.gDepthParams.x))) <= (DeferredReflect_1.gSsr.params.y + abs(_3814 - _3811)))
                                {
                                    vec2 _4092 = mix(_3655, _3654, vec2(_3590)) - vec2(0.5);
                                    vec2 _4093 = floor(_4092);
                                    vec2 _4094 = _4092 - _4093;
                                    vec2 _4096 = _4093 + vec2(0.5);
                                    vec2 _4098 = _4093 + vec2(1.5, 0.5);
                                    float _4100 = _4094.x;
                                    vec2 _4102 = _4093 + vec2(0.5, 1.5);
                                    vec2 _4104 = _4093 + vec2(1.5);
                                    float _3829 = _3811 - mix(mix(DeferredReflect_1.gDepthParams.y / (texelFetch(tex3, ivec2(int(_4096.x), int(_4096.y)), 0).x - DeferredReflect_1.gDepthParams.x), DeferredReflect_1.gDepthParams.y / (texelFetch(tex3, ivec2(int(_4098.x), int(_4098.y)), 0).x - DeferredReflect_1.gDepthParams.x), _4100), mix(DeferredReflect_1.gDepthParams.y / (texelFetch(tex3, ivec2(int(_4102.x), int(_4102.y)), 0).x - DeferredReflect_1.gDepthParams.x), DeferredReflect_1.gDepthParams.y / (texelFetch(tex3, ivec2(int(_4104.x), int(_4104.y)), 0).x - DeferredReflect_1.gDepthParams.x), _4100), _4094.y);
                                    vec2 _4196 = mix(_3655, _3654, vec2(_3591)) - vec2(0.5);
                                    vec2 _4197 = floor(_4196);
                                    vec2 _4198 = _4196 - _4197;
                                    vec2 _4200 = _4197 + vec2(0.5);
                                    vec2 _4202 = _4197 + vec2(1.5, 0.5);
                                    float _4204 = _4198.x;
                                    vec2 _4206 = _4197 + vec2(0.5, 1.5);
                                    vec2 _4208 = _4197 + vec2(1.5);
                                    float _3834 = _3814 - mix(mix(DeferredReflect_1.gDepthParams.y / (texelFetch(tex3, ivec2(int(_4200.x), int(_4200.y)), 0).x - DeferredReflect_1.gDepthParams.x), DeferredReflect_1.gDepthParams.y / (texelFetch(tex3, ivec2(int(_4202.x), int(_4202.y)), 0).x - DeferredReflect_1.gDepthParams.x), _4204), mix(DeferredReflect_1.gDepthParams.y / (texelFetch(tex3, ivec2(int(_4206.x), int(_4206.y)), 0).x - DeferredReflect_1.gDepthParams.x), DeferredReflect_1.gDepthParams.y / (texelFetch(tex3, ivec2(int(_4208.x), int(_4208.y)), 0).x - DeferredReflect_1.gDepthParams.x), _4204), _4198.y);
                                    if (_3834 > _3829)
                                    {
                                        _3575 = max(_3590 + ((_3591 - _3590) * clamp((-_3829) / (_3834 - _3829), -1.0, 2.0)), 0.0);
                                    }
                                    else
                                    {
                                        _3575 = _3591;
                                    }
                                    _3581 = _3575;
                                    break;
                                }
                            }
                            bool _3854 = _3758 <= 0.0;
                            if (_3574)
                            {
                                _3593 = _3854;
                            }
                            else
                            {
                                _3593 = false;
                            }
                            _3574 = _3593;
                            _3575 = _4046;
                            _3571 = _3854;
                        }
                        if (_3574)
                        {
                            _3578 = _3581;
                        }
                        _3573 = _3587;
                        _3576 = _3582;
                        _3577 = _3581;
                        _3579++;
                        continue;
                    }
                    if (_3581 < 0.0)
                    {
                        float _4303 = _3548.z;
                        float _4304 = _3643.z - _4303;
                        float _4297;
                        if (abs(_4304) > 9.9999997473787516355514526367188e-05)
                        {
                            _4297 = clamp(((1.0 / mix(_3668, _3669, _3578)) - _4303) / _4304, 0.0, 1.0);
                        }
                        else
                        {
                            _4297 = _3578;
                        }
                        float _4314 = _4297 * _3572;
                        _6390 = _4314;
                        _6350 = _6386;
                        _6351 = _6387;
                        _6352 = _6388;
                        _6353 = _6389;
                        _6354 = _4314;
                        break;
                    }
                    vec2 _6415 = mix(_3655, _3654, vec2(_3581));
                    float _6416 = 1.0 / mix(_3668, _3669, _3581);
                    float _4321 = _3548.z;
                    float _4322 = _3643.z - _4321;
                    float _4315;
                    if (abs(_4322) > 9.9999997473787516355514526367188e-05)
                    {
                        _4315 = clamp(((1.0 / mix(_3668, _3669, _3581)) - _4321) / _4322, 0.0, 1.0);
                    }
                    else
                    {
                        _4315 = _3581;
                    }
                    float _4332 = _4315 * _3572;
                    float _6417 = _4332;
                    float _6419 = _4332;
                    vec2 _3900 = min(_6415 - DeferredReflect_1.gSsr.viewport.xy, _3653 - _6415) * DeferredReflect_1.gSsr.viewport.zw;
                    if (DeferredReflect_1.gSsr.fade.x > 0.0)
                    {
                        _3582 = clamp(min(_3900.x, _3900.y) / DeferredReflect_1.gSsr.fade.x, 0.0, 1.0);
                    }
                    else
                    {
                        _3582 = 1.0;
                    }
                    _6350 = _6415;
                    _6351 = _6416;
                    _6352 = _6417;
                    _6353 = ((_3582 * clamp((_3626 + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_6417 / DeferredReflect_1.gSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(DeferredReflect_1.gSsr.params.w * 0.60000002384185791015625, DeferredReflect_1.gSsr.params.w, _6470));
                    _6354 = _6419;
                    break;
                } while(false);
                vec4 _4352;
                do
                {
                    if (_6353 <= 0.0)
                    {
                        _4352 = vec4(0.0);
                        break;
                    }
                    float _4369 = ((_6470 * DeferredReflect_1.gSsr.fade.y) * _6352) * ((DeferredReflect_1.gSsr.projection.y * 0.5) / (DeferredReflect_1.gSsr.viewport.w * max(_6351, 0.0500000007450580596923828125)));
                    vec3 _4353;
                    if (_6471 > 1.0)
                    {
                        float _4385 = (DeferredReflect_1.gSsr.viewport.y + (1.0 / DeferredReflect_1.gSsr.viewport.w)) - 1.0;
                        float _4386 = _4369 * _6471;
                        float _4394 = clamp(log2(max(max(_4369, _4386 * 0.5), 1.0)), 0.0, DeferredReflect_1.gSsr.target.z);
                        int _4354 = 0;
                        _4353 = vec3(0.0);
                        vec3 _4651;
                        float _4806;
                        float _4823;
                        float _4840;
                        for (;;)
                        {
                            if (!(_4354 < 4))
                            {
                                break;
                            }
                            vec2 _4415 = vec2(_6350.x, clamp(_6350.y + ((((float(_4354) + _3530) * 0.5) - 1.0) * _4386), DeferredReflect_1.gSsr.viewport.y, _4385));
                            _4650 = false;
                            do
                            {
                                float _4664 = 1.0 / ((DeferredReflect_1.gSsr.projection.y * 0.5) / (DeferredReflect_1.gSsr.viewport.w * max(_6351, 0.0500000007450580596923828125)));
                                vec2 _4667 = _4415 / DeferredReflect_1.gSsr.target.xy;
                                int _4652 = 0;
                                float _4653 = _4394;
                                float _4654 = 1.0;
                                vec3 _4655 = vec3(0.0);
                                vec2 _4669 = _4415 - vec2(0.5);
                                for (;;)
                                {
                                    if (!(_4652 < 8))
                                    {
                                        break;
                                    }
                                    if (_4653 <= 0.0)
                                    {
                                        break;
                                    }
                                    float _4683 = _4653;
                                    vec4 _4684 = textureLod(tex11, _4667, _4683);
                                    float _4811 = (0.25 + (0.0500000007450580596923828125 * _6351)) + (exp2(_4683) * _4664);
                                    float _4813 = abs(_4684.w - _6351);
                                    if (_4813 < (2.0 * _4811))
                                    {
                                        _4806 = clamp(2.0 - (_4813 / _4811), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _4806 = 0.0;
                                    }
                                    float _4691 = _4654;
                                    float _4692 = _4806 * _4691;
                                    vec3 _4696 = _4655 + (_4684.xyz * _4692);
                                    float _4698 = _4691 - _4692;
                                    if (_4698 <= 0.001000000047497451305389404296875)
                                    {
                                        _4650 = true;
                                        _4651 = _4696;
                                        break;
                                    }
                                    _4652++;
                                    _4653 -= 1.0;
                                    _4654 = _4698;
                                    _4655 = _4696;
                                    continue;
                                }
                                if (_4650)
                                {
                                    break;
                                }
                                vec4 _4713 = textureLod(tex11, _4667, 0.0);
                                vec4 _4656 = _4713;
                                float _4828 = (0.25 + (0.0500000007450580596923828125 * _6351)) + _4664;
                                float _4830 = abs(_4713.w - _6351);
                                if (_4830 < (2.0 * _4828))
                                {
                                    _4823 = clamp(2.0 - (_4830 / _4828), 0.0, 1.0);
                                }
                                else
                                {
                                    _4823 = 0.0;
                                }
                                if (_4823 < 1.0)
                                {
                                    vec2 _4719 = floor(_4669);
                                    vec2 _4720 = _4669 - _4719;
                                    int _4657 = 0;
                                    vec3 _4659 = vec3(0.0);
                                    float _4658 = 0.0;
                                    for (;;)
                                    {
                                        if (!(_4657 < 4))
                                        {
                                            break;
                                        }
                                        int _4729 = _4657;
                                        vec2 _4735 = vec2(float(_4729 & 1), float(_4729 >> 1));
                                        vec2 _4738 = (_4719 + _4735) + vec2(0.5);
                                        vec4 _4746 = texelFetch(tex11, ivec2(int(_4738.x), int(_4738.y)), 0);
                                        vec2 _4750 = mix(vec2(1.0) - _4720, _4720, _4735);
                                        float _4845 = (0.25 + (0.0500000007450580596923828125 * _6351)) + _4664;
                                        float _4847 = abs(_4746.w - _6351);
                                        if (_4847 < (2.0 * _4845))
                                        {
                                            _4840 = clamp(2.0 - (_4847 / _4845), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _4840 = 0.0;
                                        }
                                        float _4756 = (_4750.x * _4750.y) * _4840;
                                        _4657++;
                                        _4659 += (_4746.xyz * _4756);
                                        _4658 += _4756;
                                        continue;
                                    }
                                    if (_4658 > 0.001000000047497451305389404296875)
                                    {
                                        vec4 _4776 = _4656;
                                        vec3 _4779 = mix(_4659 / vec3(_4658), _4776.xyz, vec3(_4823));
                                        vec4 _6583 = _4776;
                                        _6583.x = _4779.x;
                                        _6583.y = _4779.y;
                                        _6583.z = _4779.z;
                                        _4656 = _6583;
                                    }
                                }
                                _4650 = true;
                                _4651 = _4655 + (_4656.xyz * _4654);
                                break;
                            } while(false);
                            _4354++;
                            _4353 += _4651;
                            continue;
                        }
                        _4353 *= vec3(0.25);
                    }
                    else
                    {
                        _4443 = false;
                        vec3 _4444;
                        do
                        {
                            float _4457 = 1.0 / ((DeferredReflect_1.gSsr.projection.y * 0.5) / (DeferredReflect_1.gSsr.viewport.w * max(_6351, 0.0500000007450580596923828125)));
                            vec2 _4460 = _6350 / DeferredReflect_1.gSsr.target.xy;
                            int _4445 = 0;
                            float _4446 = clamp(log2(max(_4369, 1.0)), 0.0, DeferredReflect_1.gSsr.target.z);
                            float _4447 = 1.0;
                            vec3 _4448 = vec3(0.0);
                            vec2 _4462 = _6350 - vec2(0.5);
                            float _4599;
                            for (;;)
                            {
                                if (!(_4445 < 8))
                                {
                                    break;
                                }
                                if (_4446 <= 0.0)
                                {
                                    break;
                                }
                                float _4476 = _4446;
                                vec4 _4477 = textureLod(tex11, _4460, _4476);
                                float _4604 = (0.25 + (0.0500000007450580596923828125 * _6351)) + (exp2(_4476) * _4457);
                                float _4606 = abs(_4477.w - _6351);
                                if (_4606 < (2.0 * _4604))
                                {
                                    _4599 = clamp(2.0 - (_4606 / _4604), 0.0, 1.0);
                                }
                                else
                                {
                                    _4599 = 0.0;
                                }
                                float _4484 = _4447;
                                float _4485 = _4599 * _4484;
                                vec3 _4489 = _4448 + (_4477.xyz * _4485);
                                float _4491 = _4484 - _4485;
                                if (_4491 <= 0.001000000047497451305389404296875)
                                {
                                    _4443 = true;
                                    _4444 = _4489;
                                    break;
                                }
                                _4445++;
                                _4446 -= 1.0;
                                _4447 = _4491;
                                _4448 = _4489;
                                continue;
                            }
                            if (_4443)
                            {
                                break;
                            }
                            vec4 _4506 = textureLod(tex11, _4460, 0.0);
                            vec4 _4449 = _4506;
                            float _4621 = (0.25 + (0.0500000007450580596923828125 * _6351)) + _4457;
                            float _4623 = abs(_4506.w - _6351);
                            float _4616;
                            if (_4623 < (2.0 * _4621))
                            {
                                _4616 = clamp(2.0 - (_4623 / _4621), 0.0, 1.0);
                            }
                            else
                            {
                                _4616 = 0.0;
                            }
                            if (_4616 < 1.0)
                            {
                                vec2 _4512 = floor(_4462);
                                vec2 _4513 = _4462 - _4512;
                                int _4450 = 0;
                                vec3 _4452 = vec3(0.0);
                                float _4451 = 0.0;
                                float _4633;
                                for (;;)
                                {
                                    if (!(_4450 < 4))
                                    {
                                        break;
                                    }
                                    int _4522 = _4450;
                                    vec2 _4528 = vec2(float(_4522 & 1), float(_4522 >> 1));
                                    vec2 _4531 = (_4512 + _4528) + vec2(0.5);
                                    vec4 _4539 = texelFetch(tex11, ivec2(int(_4531.x), int(_4531.y)), 0);
                                    vec2 _4543 = mix(vec2(1.0) - _4513, _4513, _4528);
                                    float _4638 = (0.25 + (0.0500000007450580596923828125 * _6351)) + _4457;
                                    float _4640 = abs(_4539.w - _6351);
                                    if (_4640 < (2.0 * _4638))
                                    {
                                        _4633 = clamp(2.0 - (_4640 / _4638), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _4633 = 0.0;
                                    }
                                    float _4549 = (_4543.x * _4543.y) * _4633;
                                    _4450++;
                                    _4452 += (_4539.xyz * _4549);
                                    _4451 += _4549;
                                    continue;
                                }
                                if (_4451 > 0.001000000047497451305389404296875)
                                {
                                    vec4 _4569 = _4449;
                                    vec3 _4572 = mix(_4452 / vec3(_4451), _4569.xyz, vec3(_4616));
                                    vec4 _6577 = _4569;
                                    _6577.x = _4572.x;
                                    _6577.y = _4572.y;
                                    _6577.z = _4572.z;
                                    _4449 = _6577;
                                }
                            }
                            _4443 = true;
                            _4444 = _4448 + (_4449.xyz * _4447);
                            break;
                        } while(false);
                        _4353 = _4444;
                    }
                    _4352 = vec4(_4353, _6353);
                    break;
                } while(false);
                hitTravel = _6352;
                free = _6354;
                ssr = vec4(_4352.xyz * _4352.w, _4352.w) * (1.0 - _3531);
            }
            else
            {
                vec2 texel = floor(gl_FragCoord.xy / vec2(DeferredReflect_1.gSsrBlur.z)) + vec2(0.5);
                ivec2 _626 = ivec2(int(texel.x), int(texel.y));
                vec4 sampled_3 = texelFetch(tex12, _626, 0);
                float found = sampled_3.w;
                vec4 sampled_4 = texelFetch(tex13, _626, 0);
                if (found > 0.0500000007450580596923828125)
                {
                    hitTravel = (sampled_4.y / found) * DeferredReflect_1.gSsr.params.z;
                }
                else
                {
                    hitTravel = 0.0;
                }
                float _655 = sampled_4.z;
                free = (_655 * _655) * DeferredReflect_1.gSsr.params.z;
                ssr = vec4(0.0);
            }
            if (_3531 > 0.0)
            {
                bool _1761 = (encoded & 1024) != 0;
                vec4 _4876;
                do
                {
                    vec2 _4894 = gl_FragCoord.xy / DeferredReflect_1.gSsr.target.xy;
                    int _4877 = 0;
                    float _4878 = 1.0;
                    float _4879 = 0.0;
                    float _4880 = 0.0;
                    for (;;)
                    {
                        if (!(_4877 < 3))
                        {
                            break;
                        }
                        int _4903 = _4877;
                        float _4908 = min(3.0 + (float(_4903) * 2.0), DeferredReflect_1.gSsrBlur.y);
                        float _4913 = _4878;
                        _4877++;
                        _4878 = _4913 * 0.0625;
                        _4879 += (textureLod(tex12, _4894, _4908).w * _4913);
                        _4880 += (textureLod(tex13, _4894, _4908).y * _4913);
                        continue;
                    }
                    if (_4879 <= 9.9999999747524270787835121154785e-07)
                    {
                        _4876 = vec4(0.0);
                        break;
                    }
                    float _4942 = (_4880 / _4879) * DeferredReflect_1.gSsr.params.z;
                    float _4944 = max(length(_3358), 0.0500000007450580596923828125);
                    float _4948 = _3358.z;
                    float _5125 = sqrt(max(_6471, 1.0));
                    vec2 _4955 = vec2(_6470 / _5125, _6470 * _5125) * ((_4942 * DeferredReflect_1.gSsr.fade.y) * ((DeferredReflect_1.gSsr.projection.y * 0.5) / (DeferredReflect_1.gSsr.viewport.w * max((_4948 * (_4944 + _4942)) / _4944, 0.0500000007450580596923828125))));
                    float _4958 = max(_4955.x, _4955.y);
                    float _4960 = DeferredReflect_1.gSsrBlur.x * 2.0;
                    float _4881;
                    if (_4958 > _4960)
                    {
                        _4881 = _4960 / _4958;
                    }
                    else
                    {
                        _4881 = 1.0;
                    }
                    vec2 _4968 = min(_4955, vec2(DeferredReflect_1.gSsrBlur.x)) * 2.0;
                    float _4979 = clamp(log2(max((0.4431134760379791259765625 * max(_4968.x, _4968.y)) / DeferredReflect_1.gSsrBlur.z, 1.0)), 0.0, DeferredReflect_1.gSsrBlur.y);
                    vec2 _4985 = DeferredReflect_1.gSsr.viewport.xy + (vec2(1.0) / DeferredReflect_1.gSsr.viewport.zw);
                    float _4987 = 0.100000001490116119384765625 + (0.0199999995529651641845703125 * _4948);
                    float _4989 = _3530 * 6.283185482025146484375;
                    int _4882 = 0;
                    vec4 _4884 = vec4(0.0);
                    float _4883 = 0.0;
                    bool _4885;
                    bool _4886;
                    bool _4887;
                    bool _4888;
                    vec3 _5180;
                    float _5194;
                    float _5195;
                    float _5239;
                    float _5240;
                    for (;;)
                    {
                        bool _4996_ladder_break = false;
                        do
                        {
                            if (!(_4882 < 16))
                            {
                                _4996_ladder_break = true;
                                break;
                            }
                            float _5004 = float(_4882) + 0.5;
                            float _5009 = (float(_4882) * 2.3999631404876708984375) + _4989;
                            vec2 _5016 = gl_FragCoord.xy + (vec2(cos(_5009), sin(_5009)) * (_4968 * sqrt(_5004 * 0.0625)));
                            float _5017 = _5016.x;
                            if (_5017 < DeferredReflect_1.gSsr.viewport.x)
                            {
                                _4885 = true;
                            }
                            else
                            {
                                _4885 = _5016.y < DeferredReflect_1.gSsr.viewport.y;
                            }
                            if (_4885)
                            {
                                _4886 = true;
                            }
                            else
                            {
                                _4886 = _5017 >= _4985.x;
                            }
                            if (_4886)
                            {
                                _4887 = true;
                            }
                            else
                            {
                                _4887 = _5016.y >= _4985.y;
                            }
                            if (_4887)
                            {
                                break;
                            }
                            vec2 _5040 = floor(_5016) + vec2(0.5);
                            vec4 _5048 = texelFetch(tex1, ivec2(int(_5040.x), int(_5040.y)), 0);
                            int _5052 = int(_5048.w + 0.5);
                            if ((_5052 & 3) != 1)
                            {
                                _4888 = true;
                            }
                            else
                            {
                                _4888 = ((_5052 & 1024) != 0) != _1761;
                            }
                            if (_4888)
                            {
                                break;
                            }
                            float _5149 = DeferredReflect_1.gDepthParams.y / (texelFetch(tex3, ivec2(int(_5040.x), int(_5040.y)), 0).x - DeferredReflect_1.gDepthParams.x);
                            vec2 _5160 = (((_5040 - DeferredReflect_1.gSsr.viewport.xy) * DeferredReflect_1.gSsr.viewport.zw) * 2.0) - vec2(1.0);
                            _5160.y = -_5160.y;
                            if (_5048.z >= 1.5)
                            {
                                float _5243 = _5048.x;
                                float _5248 = (1.0 - abs(_5243)) - abs(_5048.y);
                                vec3 _5238 = vec3(_5243, _5048.y, _5248);
                                if (_5248 < 0.0)
                                {
                                    if (_5238.x >= 0.0)
                                    {
                                        _5239 = 1.0;
                                    }
                                    else
                                    {
                                        _5239 = -1.0;
                                    }
                                    if (_5238.y >= 0.0)
                                    {
                                        _5240 = 1.0;
                                    }
                                    else
                                    {
                                        _5240 = -1.0;
                                    }
                                    vec2 _5272 = (vec2(1.0) - abs(_5238.yx)) * vec2(_5239, _5240);
                                    vec3 _6594 = _5238;
                                    _6594.x = _5272.x;
                                    _6594.y = _5272.y;
                                    _5238 = _6594;
                                }
                                _5180 = normalize(_5238.xzy);
                            }
                            else
                            {
                                vec2 _5200 = (_5048.xy * 2.0) - vec2(1.0);
                                float _5201 = _5200.x;
                                float _5206 = (1.0 - abs(_5201)) - abs(_5200.y);
                                vec3 _5193 = vec3(_5201, _5200.y, _5206);
                                if (_5206 < 0.0)
                                {
                                    if (_5193.x >= 0.0)
                                    {
                                        _5194 = 1.0;
                                    }
                                    else
                                    {
                                        _5194 = -1.0;
                                    }
                                    if (_5193.y >= 0.0)
                                    {
                                        _5195 = 1.0;
                                    }
                                    else
                                    {
                                        _5195 = -1.0;
                                    }
                                    vec2 _5230 = (vec2(1.0) - abs(_5193.yx)) * vec2(_5194, _5195);
                                    vec3 _6590 = _5193;
                                    _6590.x = _5230.x;
                                    _6590.y = _5230.y;
                                    _5193 = _6590;
                                }
                                _5180 = normalize(_5193);
                            }
                            float _5080 = (exp(_5004 * (-0.125)) * clamp(1.0 - (abs(dot(_3359, vec3(((_5160.x - DeferredReflect_1.gSsr.projection.z) * _5149) / DeferredReflect_1.gSsr.projection.x, ((_5160.y - DeferredReflect_1.gSsr.projection.w) * _5149) / DeferredReflect_1.gSsr.projection.y, _5149) - _3358)) / _4987), 0.0, 1.0)) * clamp((dot(_3359, _5180) - 0.800000011920928955078125) * 5.000000476837158203125, 0.0, 1.0);
                            vec2 _5081 = _5016 / DeferredReflect_1.gSsr.target.xy;
                            _4884 += (textureLod(tex12, _5081, _4979) * _5080);
                            _4883 += (textureLod(tex13, _5081, _4979).x * _5080);
                            break;
                        } while(false);
                        if (_4996_ladder_break)
                        {
                            break;
                        }
                        _4882++;
                        continue;
                    }
                    if (_4883 <= 9.9999997473787516355514526367188e-05)
                    {
                        _4876 = vec4(0.0);
                        break;
                    }
                    _4876 = _4884 * (_4881 / _4883);
                    break;
                } while(false);
                ssr += (_4876 * _3531);
            }
        }
        else
        {
            hitTravel = 0.0;
            free = 0.0;
            ssr = vec4(0.0);
        }
        vec3 _6545;
        bool _6546;
        if (_6473)
        {
            _6545 = _553;
            _6546 = false;
        }
        else
        {
            vec3 _6267;
            bool _6268;
            do
            {
                vec3 _6280 = _553;
                bool _6281 = false;
                if (hitTravel > 0.0)
                {
                    vec3 _5294 = (world + (_553 * hitTravel)) - DeferredReflect_1.gProbe.xyz;
                    float _5295 = length(_5294);
                    if (_5295 > 0.5)
                    {
                        vec3 _5299 = _5294 / vec3(_5295);
                        _6280 = _5299;
                        _6267 = _5299;
                        _6268 = _6281;
                        break;
                    }
                }
                if (int(DeferredReflect_1.gBoxMin.w + 0.5) != 3)
                {
                    vec3 _5327;
                    do
                    {
                        vec3 _5328 = world;
                        int _5337 = int(DeferredReflect_1.gBoxMin.w + 0.5);
                        if (_5337 == 1)
                        {
                            vec3 _5347 = _5328;
                            vec2 _5353 = abs(_5347.xy - ((DeferredReflect_1.gBoxMin.xyz + DeferredReflect_1.gBoxMax.xyz) * 0.5).xy) / max((DeferredReflect_1.gBoxMax.xyz - DeferredReflect_1.gBoxMin.xyz) * 0.5, vec3(9.9999997473787516355514526367188e-06)).xy;
                            float _5358 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, max(_5353.x, _5353.y));
                            if (_5358 <= 0.0)
                            {
                                _5327 = _553;
                                break;
                            }
                            vec3 _5363 = _5328;
                            _5363.z = clamp(_5363.z, DeferredReflect_1.gBoxMin.z + 0.00999999977648258209228515625, DeferredReflect_1.gBoxMax.z - 0.00999999977648258209228515625);
                            _5328 = _5363;
                            float _5370 = _553.x;
                            float _5329;
                            if (abs(_5370) > 9.9999997473787516355514526367188e-06)
                            {
                                _5329 = _5370;
                            }
                            else
                            {
                                _5329 = 9.9999997473787516355514526367188e-06;
                            }
                            float _5376 = _553.y;
                            float _5330;
                            if (abs(_5376) > 9.9999997473787516355514526367188e-06)
                            {
                                _5330 = _5376;
                            }
                            else
                            {
                                _5330 = 9.9999997473787516355514526367188e-06;
                            }
                            float _5382 = _553.z;
                            float _5331;
                            if (abs(_5382) > 9.9999997473787516355514526367188e-06)
                            {
                                _5331 = _5382;
                            }
                            else
                            {
                                _5331 = 9.9999997473787516355514526367188e-06;
                            }
                            vec3 _5391 = vec3(_5329, _5330, _5331);
                            vec3 _5398 = max((DeferredReflect_1.gBoxMax.xyz - _5328) / _5391, (DeferredReflect_1.gBoxMin.xyz - _5328) / _5391);
                            float _5403 = min(_5398.x, min(_5398.y, _5398.z));
                            if (_5403 <= 0.0)
                            {
                                _5327 = _553;
                                break;
                            }
                            vec3 _5411 = normalize((_5328 + (_553 * _5403)) - DeferredReflect_1.gProbe.xyz);
                            if (_5382 > 0.0)
                            {
                                _5329 = _5358 * clamp((_5411.z + 0.100000001490116119384765625) * 10.0, 0.0, 1.0);
                            }
                            else
                            {
                                _5329 = _5358;
                            }
                            _5327 = normalize(mix(_553, _5411, vec3(_5329)));
                            break;
                        }
                        if (_5337 == 2)
                        {
                            vec3 _5435;
                            do
                            {
                                vec3 _5439 = _5328 - DeferredReflect_1.gProbe.xyz;
                                float _5440 = dot(_5439, _553);
                                float _5443 = dot(_5439, _5439) - (DeferredReflect_1.gBoxMax.w * DeferredReflect_1.gBoxMax.w);
                                if (_5443 >= 0.0)
                                {
                                    _5435 = _553;
                                    break;
                                }
                                _5435 = normalize(_5439 + (_553 * ((-_5440) + sqrt(max((_5440 * _5440) - _5443, 0.0)))));
                                break;
                            } while(false);
                            _5327 = _5435;
                            break;
                        }
                        _5327 = _553;
                        break;
                    } while(false);
                    _6280 = _5327;
                    _6267 = _5327;
                    _6268 = _6281;
                    break;
                }
                _5458 = false;
                vec3 _5284;
                bool _5459;
                do
                {
                    _5284 = _553;
                    float _5609 = float(uvec2(textureSize(tex10, 0)).x);
                    vec3 _5473 = world - DeferredReflect_1.gProbe.xyz;
                    float _5475 = max(length(_5473), 0.5);
                    float _5460;
                    if (length(_5473) > 0.5)
                    {
                        _5460 = length(_5473) - textureLod(tex10, vec3(_5473.xzy), 0.0).w;
                    }
                    else
                    {
                        _5460 = -1.0;
                    }
                    float _5461;
                    if (free > 0.0)
                    {
                        vec3 _5487 = _5473 + (_553 * free);
                        vec3 _5640 = vec3(_5487.xzy);
                        vec3 _5642;
                        do
                        {
                            vec3 _5646 = abs(_5640);
                            float _5647 = _5646.x;
                            float _5648 = _5646.y;
                            float _5651 = max(_5647, max(_5648, _5646.z));
                            vec3 _5653 = _5640 / vec3(_5651);
                            vec3 _5668 = (((min(floor(((_5653 * 0.5) + vec3(0.5)) * _5609), vec3(_5609 - 1.0)) + vec3(0.5)) / vec3(_5609)) * 2.0) - vec3(1.0);
                            if (_5647 >= _5651)
                            {
                                _5642 = vec3(_5653.x, _5668.yz);
                                break;
                            }
                            if (_5648 >= _5651)
                            {
                                _5642 = vec3(_5668.x, _5653.y, _5668.z);
                                break;
                            }
                            _5642 = vec3(_5668.xy, _5653.z);
                            break;
                        } while(false);
                        _5460 = free;
                        _5461 = length(_5487) - textureLod(tex10, _5642, 0.0).w;
                    }
                    else
                    {
                        float _5484 = _5460;
                        _5460 = 0.0;
                        _5461 = _5484;
                    }
                    int _5462 = 1;
                    bool _5463;
                    float _5468;
                    vec3 _5706;
                    vec3 _5770;
                    for (;;)
                    {
                        bool _5492_ladder_break = false;
                        do
                        {
                            if (!(_5462 <= 12))
                            {
                                _5492_ladder_break = true;
                                break;
                            }
                            float _5501 = float(_5462) * 0.07916666567325592041015625;
                            float _5504 = (_5475 * _5501) / (1.0 - _5501);
                            if (_5504 <= _5460)
                            {
                                break;
                            }
                            vec3 _5510 = _5473 + (_553 * _5504);
                            vec3 _5704 = vec3(_5510.xzy);
                            do
                            {
                                vec3 _5710 = abs(_5704);
                                float _5715 = max(_5710.x, max(_5710.y, _5710.z));
                                vec3 _5717 = _5704 / vec3(_5715);
                                vec3 _5732 = (((min(floor(((_5717 * 0.5) + vec3(0.5)) * _5609), vec3(_5609 - 1.0)) + vec3(0.5)) / vec3(_5609)) * 2.0) - vec3(1.0);
                                if (_5710.x >= _5715)
                                {
                                    _5706 = vec3(_5717.x, _5732.yz);
                                    break;
                                }
                                if (_5710.y >= _5715)
                                {
                                    _5706 = vec3(_5732.x, _5717.y, _5732.z);
                                    break;
                                }
                                _5706 = vec3(_5732.xy, _5717.z);
                                break;
                            } while(false);
                            float _5698 = length(_5510) - textureLod(tex10, _5706, 0.0).w;
                            if (_5698 >= 0.0)
                            {
                                _5463 = _5461 < 0.0;
                            }
                            else
                            {
                                _5463 = false;
                            }
                            if (_5463)
                            {
                                float _5464 = _5460;
                                float _5465 = _5504;
                                float _5466 = _5698;
                                int _5467 = 0;
                                for (;;)
                                {
                                    if (!(_5467 < 5))
                                    {
                                        break;
                                    }
                                    float _5530 = _5465;
                                    float _5532 = (_5464 + _5530) * 0.5;
                                    vec3 _5534 = _5473 + (_553 * _5532);
                                    vec3 _5768 = vec3(_5534.xzy);
                                    do
                                    {
                                        vec3 _5774 = abs(_5768);
                                        float _5775 = _5774.x;
                                        float _5776 = _5774.y;
                                        float _5779 = max(_5775, max(_5776, _5774.z));
                                        vec3 _5781 = _5768 / vec3(_5779);
                                        vec3 _5796 = (((min(floor(((_5781 * 0.5) + vec3(0.5)) * _5609), vec3(_5609 - 1.0)) + vec3(0.5)) / vec3(_5609)) * 2.0) - vec3(1.0);
                                        if (_5775 >= _5779)
                                        {
                                            _5770 = vec3(_5781.x, _5796.yz);
                                            break;
                                        }
                                        if (_5776 >= _5779)
                                        {
                                            _5770 = vec3(_5796.x, _5781.y, _5796.z);
                                            break;
                                        }
                                        _5770 = vec3(_5796.xy, _5781.z);
                                        break;
                                    } while(false);
                                    float _5762 = length(_5534) - textureLod(tex10, _5770, 0.0).w;
                                    if (_5762 >= 0.0)
                                    {
                                        _5465 = _5532;
                                        _5466 = _5762;
                                    }
                                    else
                                    {
                                        _5464 = _5532;
                                    }
                                    _5467++;
                                    continue;
                                }
                                vec3 _5548 = _5473 + (_553 * _5465);
                                if (_5466 <= ((0.5 + ((length(_5548) * 12.0) / _5609)) + (_5465 - _5464)))
                                {
                                    vec3 _5563 = _5473 + (_553 * _5464);
                                    float _5825 = length(_5563) - textureLod(tex10, vec3(_5563.xzy), 0.0).w;
                                    float _5840 = length(_5548) - textureLod(tex10, vec3(_5548.xzy), 0.0).w;
                                    if (_5840 > _5825)
                                    {
                                        _5468 = max(_5464 + ((_5465 - _5464) * clamp((-_5825) / (_5840 - _5825), -1.0, 2.0)), 0.5 * _5465);
                                    }
                                    else
                                    {
                                        _5468 = _5465;
                                    }
                                    _5284 = _5473 + (_553 * _5468);
                                    _5458 = true;
                                    _5459 = true;
                                    _5492_ladder_break = true;
                                    break;
                                }
                            }
                            _5460 = _5504;
                            _5461 = _5698;
                            break;
                        } while(false);
                        if (_5492_ladder_break)
                        {
                            break;
                        }
                        _5462++;
                        continue;
                    }
                    if (_5458)
                    {
                        break;
                    }
                    _5458 = true;
                    _5459 = false;
                    break;
                } while(false);
                if (_5459)
                {
                    vec3 _5314 = normalize(_5284);
                    _6280 = _5314;
                    _6267 = _5314;
                    _6268 = _6281;
                    break;
                }
                if (DeferredReflect_1.gFarProbe.w > 0.0)
                {
                    _6281 = true;
                    vec3 _5848;
                    do
                    {
                        vec3 _5852 = world - DeferredReflect_1.gFarProbe.xyz;
                        float _5853 = dot(_5852, _553);
                        float _5856 = dot(_5852, _5852) - (DeferredReflect_1.gFarProbe.w * DeferredReflect_1.gFarProbe.w);
                        if (_5856 >= 0.0)
                        {
                            _5848 = _553;
                            break;
                        }
                        _5848 = normalize(_5852 + (_553 * ((-_5853) + sqrt(max((_5853 * _5853) - _5856, 0.0)))));
                        break;
                    } while(false);
                    _6280 = _5848;
                }
                _6267 = _6280;
                _6268 = _6281;
                break;
            } while(false);
            _6545 = _6267;
            _6546 = _6268;
        }
        vec3 _5891 = ((DeferredReflect_1.gViewToWorld.data[0].xyz * _3359.x) + (DeferredReflect_1.gViewToWorld.data[1].xyz * _3359.y)) + (DeferredReflect_1.gViewToWorld.data[2].xyz * _3359.z);
        vec3 _5897 = vec3(_6545.xzy);
        vec3 _5903 = vec3(_5891.xzy);
        vec3 _5905;
        do
        {
            float _5988 = sqrt(max(_6471, 1.0));
            vec2 _5991 = vec2(_6470 / _5988, _6470 * _5988);
            float _5914 = _5991.x;
            float _5996 = sqrt(clamp(_5914, 0.0, 1.0)) * DeferredReflect_1.gProbe.w;
            vec3 _5918 = _5903 - (_5897 * dot(_5903, _5897));
            float _5919 = length(_5918);
            bool _5906;
            if (_6471 <= 1.0)
            {
                _5906 = true;
            }
            else
            {
                _5906 = _5919 < 9.9999997473787516355514526367188e-06;
            }
            if (_5906)
            {
                vec4 _5998;
                do
                {
                    if (_6546)
                    {
                        _5998 = textureLod(tex14, _5897, _5996);
                        break;
                    }
                    _5998 = textureLod(tex10, _5897, _5996);
                    break;
                } while(false);
                _5905 = _5998.xyz;
                break;
            }
            vec3 _5931 = _5918 / vec3(_5919);
            float _5932 = _5991.y;
            float _5938 = sqrt(max((_5932 * _5932) - (_5914 * _5914), 0.0)) * 1.78999996185302734375;
            int _5907 = 0;
            vec3 _5908 = vec3(0.0);
            float _5909 = 0.0;
            vec4 _6013;
            for (;;)
            {
                if (!(_5907 < 4))
                {
                    break;
                }
                int _5947 = _5907;
                vec3 _5956 = normalize(_5897 + (_5931 * ((((float(_5947) + 0.5) * 0.5) - 1.0) * _5938)));
                float _5959 = clamp(dot(_5956, _5903) * 20.0, 0.0, 1.0);
                do
                {
                    if (_6546)
                    {
                        _6013 = textureLod(tex14, _5956, _5996);
                        break;
                    }
                    _6013 = textureLod(tex10, _5956, _5996);
                    break;
                } while(false);
                _5907++;
                _5908 += (_6013.xyz * _5959);
                _5909 += _5959;
                continue;
            }
            if (_5909 <= 0.0)
            {
                vec4 _6028;
                do
                {
                    if (_6546)
                    {
                        _6028 = textureLod(tex14, _5897, _5996);
                        break;
                    }
                    _6028 = textureLod(tex10, _5897, _5996);
                    break;
                } while(false);
                _5905 = _6028.xyz;
                break;
            }
            _5905 = _5908 / vec3(_5909);
            break;
        } while(false);
        vec3 env;
        if (EnvReflectLights_1.gEnvLightCount.x > 0)
        {
            float _6046 = max(_6470, 0.00200000009499490261077880859375);
            float _6082 = sqrt(max(_6471, 1.0));
            vec2 _6048 = vec2(_6046 / _6082, _6046 * _6082) * 2.0;
            vec3 _6240 = _553;
            vec3 _6241 = _5891;
            vec2 _6244 = _6048 * _6048;
            vec3 _6055 = _5891 - (_553 * dot(_5891, _553));
            float _6056 = length(_6055);
            vec3 _6043;
            if (_6056 < 9.9999997473787516355514526367188e-06)
            {
                if (abs(_553.z) < 0.89999997615814208984375)
                {
                    _6043 = vec3(0.0, 0.0, 1.0);
                }
                else
                {
                    _6043 = vec3(1.0, 0.0, 0.0);
                }
                _6043 = normalize(cross(cross(_553, _6043), _553));
            }
            else
            {
                _6043 = _6055 / vec3(_6056);
            }
            vec3 _6077 = cross(_553, _6043);
            int k = 0;
            env = _5905;
            vec3 _6087;
            bool _6088;
            vec3 _6089;
            for (;;)
            {
                if (!(k < 32))
                {
                    break;
                }
                if (k >= EnvReflectLights_1.gEnvLightCount.x)
                {
                    break;
                }
                do
                {
                    vec3 _6094 = EnvReflectLights_1.gEnvLights.data[k].xyz - world;
                    float _6095 = length(_6094);
                    if (_6095 < 0.00999999977648258209228515625)
                    {
                        _6087 = vec3(0.0);
                        break;
                    }
                    vec3 _6100 = _6094 / vec3(_6095);
                    float _6102 = dot(_6100, _6240);
                    float _6106 = clamp(dot(_6100, _6241) * 20.0, 0.0, 1.0);
                    if (_6102 < 0.001000000047497451305389404296875)
                    {
                        _6088 = true;
                    }
                    else
                    {
                        _6088 = _6106 <= 0.0;
                    }
                    if (_6088)
                    {
                        _6087 = vec3(0.0);
                        break;
                    }
                    float _6118 = atan(EnvReflectLights_1.gEnvLights.data[k].w / max(_6095, 5.0));
                    float _6119 = _6118 * _6118;
                    vec2 _6122 = _6244 + vec2(_6119);
                    vec2 _6129 = vec2(dot(_6100, _6077), dot(_6100, _6043)) / vec2(_6102);
                    float _6130 = _6129.x;
                    float _6132 = _6122.x;
                    float _6135 = _6129.y;
                    float _6137 = _6122.y;
                    float _6139 = (1.0 + ((_6130 * _6130) / _6132)) + ((_6135 * _6135) / _6137);
                    vec3 _6150 = EnvReflectLights_1.gEnvLightColors.data[k].xyz * ((_6119 * _6106) / (((((sqrt(_6132 * _6137) * _6139) * _6139) * _6102) * _6102) * _6102));
                    if (max(_6150.x, max(_6150.y, _6150.z)) < 9.9999997473787516355514526367188e-05)
                    {
                        _6087 = vec3(0.0);
                        break;
                    }
                    vec3 _6159 = EnvReflectLights_1.gEnvLights.data[k].xyz - DeferredReflect_1.gProbe.xyz;
                    float _6160 = length(_6159);
                    if (_6160 > 0.00999999977648258209228515625)
                    {
                        _6089 = _6150 * clamp(((textureLod(tex10, vec3((_6159 / vec3(_6160)).xzy), 0.0).w - _6160) / max(EnvReflectLights_1.gEnvLightColors.data[k].w, 0.00999999977648258209228515625)) + 1.0, 0.0, 1.0);
                    }
                    else
                    {
                        _6089 = _6150;
                    }
                    _6087 = _6089;
                    break;
                } while(false);
                k++;
                env += _6087;
                continue;
            }
        }
        else
        {
            env = _5905;
        }
        vec4 sampled_5 = texture(tex2, vUv);
        vec3 _6207;
        do
        {
            if (DeferredReflect_1.gSsr.fade.z > 0.5)
            {
                _6207 = ssr.xyz;
                break;
            }
            _6207 = (env * (1.0 - ssr.w)) + ssr.xyz;
            break;
        } while(false);
        float _3110 = (_6468 * ((_6469 * _3477.x) + _3477.y)) * sampled_5.w;
        if (_6473)
        {
            hitTravel = _3110;
        }
        else
        {
            hitTravel = 0.0;
        }
        rhi_FragColor = vec4(_6207 * _3110, hitTravel);
        break;
    } while(false);
}

