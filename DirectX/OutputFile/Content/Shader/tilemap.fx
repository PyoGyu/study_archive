#ifndef _TILEMAP
#define _TILEMAP

#include "value.fx"

#define MAX_COL g_int_0
#define MAX_ROW g_int_1

struct SpriteInfo
{
    float2 vLeftTopUV;
    float2 vSliceUV;
};

StructuredBuffer<SpriteInfo> m_SpriteInfoBuffer : register(t8);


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
VS_OUT VS_TileMap(VS_IN _in)
{
    VS_OUT output = (VS_OUT) 0.f;
                
    float3 vWorldPos = mul(float4(_in.vPos, 1.f), matWorld).xyz;
    float3 vViewPos = mul(float4(vWorldPos, 1.f), matView).xyz;
    float4 vProjPos = mul(float4(vViewPos, 1.f), matProj);
        
    output.vPosition = vProjPos;
    output.vColor = _in.vColor;
    output.vUV = _in.vUV * float2(MAX_COL, MAX_ROW);
    
    return output;
}

float4 PS_TileMap(VS_OUT _in) : SV_Target
{
    float4 vColor = (float4) 0.f;
        
    int COL = floor(_in.vUV.x);
    int ROW = floor(_in.vUV.y);
    
    float2 vRatio = frac(_in.vUV);
    
    int idx = MAX_COL * ROW + COL;
    
    float2 vUV = m_SpriteInfoBuffer[idx].vLeftTopUV + m_SpriteInfoBuffer[idx].vSliceUV * vRatio;
    
    if (g_btex_0)
    {
        vColor = g_tex_0.SampleLevel(g_Sam_1, vUV, 0.f);
    }
    else
        vColor = float4(1.f, 0.f, 1.f, 1.f);
  
    if (vColor.a <= 0.1f)
        discard;
    
    return vColor;
}






#endif