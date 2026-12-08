struct VS_IN
{
    float3 vPos : POSITION;
    float4 vColor : COLOR;

};


struct VS_OUT
{
    float4 vPosition : SV_Position;
    float4 vColor : COLOR;
};

VS_OUT VS_Test(VS_IN _in)
{
    VS_OUT output = (VS_OUT) 0.f;
    
    output.vPosition = float4(_in.vPos, 1.f);
    output.vColor = _in.vColor;
    
    return output;
}

float4 PS_Test(VS_OUT _in) : SV_Target
{
    return float4(0.3f, 0.3f, 0.0f, 1.f);
}