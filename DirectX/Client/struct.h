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