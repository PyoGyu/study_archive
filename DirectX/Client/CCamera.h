#pragma once
#include "Component.h"

// Projection(투영)
enum class PROJ_TYPE
{
    ORTHOGRAPHIC,   // 직교투영
    PERSPECTIVE,    // 원근투영
};


class CCamera :
    public Component
{
private:
    int             m_Priority; // -1 : 미등록, 0 : 메인 카메라, 1 이상 : 서브 카메라
    UINT            m_LayerMask;
    PROJ_TYPE       m_ProjType; // 투영방식

    float           m_Width; //  직교투영 범위
    float           m_Height;//  직교투영 범위

    float           m_FOV; // 시야각 ( 원근투영)
    float           m_Far; // 최대 시야 거리
    float           m_AspectRatio; // 화면 해상도 종횔비율

    Matrix          m_matView; // 월드 공간의 정점들을 View 공간으로 넘어올 수 있게하는 상태행렬
    Matrix          m_matProj; // 뷰 공간의 정점들을 3차원에서 2차원으로 투영시킴
             
    vector<Object*> m_vecOpaque;
    vector<Object*> m_vecMask;
    vector<Object*> m_vecTransparent;


public:
    GET_SET(int, Priority)
    GET_SET(float, Width);
    GET_SET(float, Height);
    GET_SET(float, FOV);
    GET_SET(float, Far);
    GET_SET(PROJ_TYPE, ProjType); 

public:
    virtual void Begin() override;
    virtual void FinalTick() override;
    void Render();

public:
    void VisibleLayer(UINT _LayerIdx, bool _Visible);
    void VisivleLayerAll();
    void VisibleLayerClear();
    void SortObject();

public:
    CCamera();
    virtual ~CCamera();

    friend class LevelFile;
};

