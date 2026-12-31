#pragma once
#include "CRender.h"
#include "AFlipbook.h"

class CFlipbookRender :
    public CRender
{
private:
    vector<Ptr<AFlipbook>> m_vecFlipbook; // 보유한 플립북들
    Ptr<AFlipbook>         m_Flipbook;    // 현재 플립북
    float                  m_FPS;         // 초당 프레임 수
    float                  m_Frame;       // 재생 위치, 정수 부분이 프레임 번호
    bool                   m_Repeat;
    bool                   m_Playing;
    int                    m_CurIdx;      // 현재 플립북의 번호, 재생한 적이 없으면 -1

public:
    GET(Ptr<AFlipbook>, Flipbook);
    GET(bool, Playing);
    void AddFlipbook(Ptr<AFlipbook> _Flipbook);
    Ptr<AFlipbook> GetFlipbook(UINT _Idx) const;
    UINT GetFlipbookCount() const { return (UINT)m_vecFlipbook.size(); }
    void SetFlipbook(UINT _Idx, Ptr<AFlipbook> _Flipbook); // 해당 번호의 플립북을 교체
    bool IsCurrent(UINT _Idx) const; // 해당 번호가 현재 플립북인지

    void Play(UINT _Idx, float _FPS = 10.f, bool _Repeat = true);
    void Stop();

public:
    virtual void FinalTick() override;
    virtual void Render() override;

public:
    CFlipbookRender();
    virtual ~CFlipbookRender();

    friend class LevelFile;
};
