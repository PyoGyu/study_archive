#pragma once

typedef struct Vertex
{
	Vec3	vPos;
	Vec4	vColor;
	Vec2	vUV;
}Vtx;

// 상수버퍼에 위치정보를 전달하는 단위
struct tTransform
{	
	Matrix matWorld; // 월드 행렬
	Matrix matView; // 뷰 행렬
	Matrix matProj; // 투영 변화 행렬
};

extern tTransform g_Trans;

// 상수버퍼에 재질이 전달시키는 데이터 단위
struct tMtrlConst
{
	Vec4 vDiffuse;	// 색상 계수
	Vec4 vSpec;		// 반사광 계수
	Vec4 vAbient;	// 환경광
	Vec4 vEmissive;	// 발광값

	int		iArr[4];
	float	fArr[4];
	Vec2	v2Arr[4];
	Vec4	v4Arr[4];
	Matrix	matArr[2];

	int		bTex[(UINT)TEX_PARAM::TEX_END];
};
