#ifndef _VALUE
#define _VALUE

cbuffer TRANSFORM : register(b0)
{
    row_major float4x4 matWorld;
    row_major float4x4 matView;
    row_major float4x4 matProj;
}

cbuffer MATERIAL : register(b1)
{
    float4 vDiffuse; // 색상 계수
    float4 vSpec; // 반사광 계수
    float4 vAbient; // 환경광
    float4 vEmissive; // 발광값

    // 상수 버퍼일때만 배열을 사용할수 없음 배열로 받으면 원소 한개의 크기를 16바이트로 받음
    int g_int_0;
    int g_int_1;
    int g_int_2;
    int g_int_3;
    
    float g_float_0;
    float g_float_1;
    float g_float_2;
    float g_float_3;
    
    float2 g_vec2_0;
    float2 g_vec2_1;
    float2 g_vec2_2;
    float2 g_vec2_3;
    
    float4 g_vec4_0;
    float4 g_vec4_1;
    float4 g_vec4_2;
    float4 g_vec4_3;
    
    Matrix g_mat_0;
    Matrix g_mat_1;
    
    int g_btex_0;
    int g_btex_1;
    int g_btex_2;
    int g_btex_3;
    int g_btex_4;
    int g_btex_5;
    int g_btex_6;
    int g_btex_7;
}

Texture2D g_tex_0 : register(t0);
Texture2D g_tex_1 : register(t1);
Texture2D g_tex_2 : register(t2);
Texture2D g_tex_3 : register(t3);
Texture2D g_tex_4 : register(t4);
Texture2D g_tex_5 : register(t5);
Texture2D g_tex_6 : register(t6);
Texture2D g_tex_7 : register(t7);


SamplerState g_Sam_0 : register(s0); // 이방성 필터링
SamplerState g_Sam_1 : register(s1); // 2D 필터링

#endif