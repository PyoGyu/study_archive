#pragma once
#include "EditorUI.h"
#include "Object.h"

// 에셋 키에서 맨 앞 폴더와 확장자를 뺀 이름 (UTF-8)
string AssetLabel(Asset* _Asset);
// 검색칸이 있는 에셋 드롭다운, 새로 고르면 _Selected 에 넣고 true 를 반환한다
bool AssetCombo(const char* _ID, ASSET_TYPE _Type, Asset* _Current, bool _AllowNone, Ptr<Asset>& _Selected);

// 컴포넌트 하나의 정보를 보여주는 UI 들의 부모
class ComponentUI :
	public EditorUI
{
private:
	const COMPONENT_TYPE	m_Type;		// 담당하는 컴포넌트 종류
	Ptr<Object>				m_Object;	// 대상 컴포넌트를 보유한 오브젝트
	Ptr<Component>			m_Target;	// 정보를 보여줄 컴포넌트, nullptr 이면 표시하지 않는다

public:
	GET(COMPONENT_TYPE, Type);
	GET(Ptr<Component>, Target);
	GET(Ptr<Object>, Object);
	void SetTarget(Ptr<Component> _Target);

	virtual void Tick() override;
	virtual void Tick_UI() override final;

public:
	ComponentUI(const string& _Title, COMPONENT_TYPE _Type);
	virtual ~ComponentUI();

protected:
	// 컴포넌트마다 다른 내용을 파생 클래스에서 작성한다
	virtual void DrawContent() = 0;
};

class TransformUI :
	public ComponentUI
{
public:
	virtual void DrawContent() override;

public:
	TransformUI();
};

class CameraUI :
	public ComponentUI
{
public:
	virtual void DrawContent() override;

public:
	CameraUI();
};

class MeshRenderUI :
	public ComponentUI
{
public:
	virtual void DrawContent() override;

public:
	MeshRenderUI();
};

class SpriteRenderUI :
	public ComponentUI
{
public:
	virtual void DrawContent() override;

public:
	SpriteRenderUI();
};

class FlipbookRenderUI :
	public ComponentUI
{
public:
	virtual void DrawContent() override;

public:
	FlipbookRenderUI();
};
