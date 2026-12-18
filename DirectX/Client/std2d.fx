cbuffer TRANSFORM : register(b0)
{   
    row_major float4x4 matWorld;
    row_major float4x4 matView;
    row_major float4x4 matProj;
}

Texture2D g_tex_0 : register(t0);

SamplerState g_Sam_0 : register(s0);

struct VS_IN
{
    float3 vPos : POSITION;
};


struct VS_OUT
{
    float4 vPosition : SV_Position;
};

// 선택한 모델(로컬 스페이스) 좌표를 카메라가 바라보는 화면에 들어오도록 2차원으로 투영하는 과정
VS_OUT VS_Test(VS_IN _in)
{
    VS_OUT output = (VS_OUT) 0.f;
    
    float3 vWorldPos = mul(float4(_in.vPos, 1.f), matWorld).xyz;
    float3 vViewPos = mul(float4(vWorldPos, 1.f), matView).xyz;    
    float4 vProjos = mul(float4(vViewPos, 1.f), matProj);
    
    output.vPosition = vProjos;
    
    return output;
}

float4 PS_Test(VS_OUT _in) : SV_Target
{
    return g_tex_0.Sample(g_Sam_0, float2(0.f, 0.f));
} 

float4 PS_Test2(VS_OUT _in) : SV_Target
{
    return float4(1.f, 0.752941f, 0.796078f, 1.f);
}

//float4(1.f, 0.752941f, 0.796078f, 1.f)