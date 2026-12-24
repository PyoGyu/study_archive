#ifndef _SPRITE2D
#define _SPRITE2D

#include "value.fx"


struct VS_IN
{
    float3 vPos : POSITION;
    float4 vColor : COLOR;
    float2 vUV : TEXCOORD;
};

struct VS_OUT
{
    float4 vPosition : SV_Position;
    float4 vColor : COLOR;
    float2 vUV : TEXCOORD;
};

// 선택한 모델(로컬 스페이스) 좌표를 카메라가 바라보는 화면에 들어오도록 2차원으로 투영하는 과정
VS_OUT VS_Sprite2D(VS_IN _in)
{
    VS_OUT output = (VS_OUT) 0.f;
    
    float3 vWorldPos = mul(float4(_in.vPos, 1.f), matWorld).xyz;
    float3 vViewPos = mul(float4(vWorldPos, 1.f), matView).xyz;
    float4 vProjos = mul(float4(vViewPos, 1.f), matProj);
    
    output.vPosition = vProjos;
    output.vColor = _in.vColor;
    output.vUV = _in.vUV;
    
    return output;
}

float4 PS_Sprite2D(VS_OUT _in) : SV_Target
{
    float4 vColor = (float4) 0.f;
    
    float2 spriteUV = (_in.vUV - 0.5f) * g_vec2_3 + 0.5f;
    spriteUV += float2(-g_vec2_2.x, g_vec2_2.y);

    if (any(spriteUV < 0.f) || any(spriteUV >= 1.f))
        discard;
    
    if (g_btex_0)
    {
        uint width, height;
        g_tex_0.GetDimensions(width, height);
        float2 halfTexel = 0.5f / float2(width, height);
        float2 UV = g_vec2_0 + spriteUV * g_vec2_1;
        UV = clamp(UV, g_vec2_0 + halfTexel, g_vec2_0 + g_vec2_1 - halfTexel);
        vColor = g_tex_0.SampleLevel(g_Sam_1, UV, 0.f);
    }
    else
        vColor = float4(1.f, 0.f, 1.f, 1.f);
    
    if (vColor.a <= 0.1f)
        discard; // 파이프라인 중단
    
    return vColor;
} 



#endif