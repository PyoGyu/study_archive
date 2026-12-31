#pragma once
#include "EditorUI.h"
#include "ATexture.h"

// 아틀라스에서 영역을 잘라 스프라이트로 저장하는 UI
class SpriteEditorUI :
	public EditorUI
{
private:
	Ptr<ATexture>	m_Atlas;		// 편집 중인 아틀라스
	string			m_AtlasName;	// 화면에 표시되는 아틀라스 경로 (UTF-8)

	// 선택 영역 (원본 텍스처의 픽셀 단위)
	int				m_LeftTop[2];
	int				m_Slice[2];
	ImVec2			m_DragStart;	// 드래그를 시작한 위치

	// 같은 아틀라스를 쓰는 기존 스프라이트의 값, 없으면 0
	Vec2			m_Offset;
	Vec2			m_BackgroundSize;

	char			m_SpriteName[128];	// 저장할 이름 (UTF-8)
	string			m_Message;			// 저장 결과

private:
	void ClampSelection();
	void Tick_Atlas();		// 아틀라스 출력, 드래그로 영역 선택
	void SaveSprite();

public:
	void SetAtlas(Ptr<ATexture> _Atlas);
	virtual void Tick_UI() override;

public:
	SpriteEditorUI();
	virtual ~SpriteEditorUI();
};
