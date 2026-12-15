cbuffer TRANSFORM : register(b0)
{   
    row_major float4x4 matWorld;
}

struct VS_IN
{
    float3 vPos : POSITION;
};


struct VS_OUT
{
    float4 vPosition : SV_Position;
};

VS_OUT VS_Test(VS_IN _in)
{
    VS_OUT output = (VS_OUT) 0.f;
    
    float3 vPos = mul(float4(_in.vPos, 1.f), matWorld).xyz;
    
    output.vPosition = float4(vPos, 1.f);
    
    return output;
}

float4 PS_Test(VS_OUT _in) : SV_Target
{
    return float4(1.f, 0.752941f, 0.796078f, 1.f);
} 

float4 PS_Test2(VS_OUT _in) : SV_Target
{
    return float4(1.f, 0.f, 1.f, 1.f);
}