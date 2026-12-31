#pragma once
#include "EditorUI.h"

class Object;
class Inspector;

// 레벨에 있는 오브젝트들의 목록을 보여주는 UI
class Outliner :
	public EditorUI
{
private:
	virtual void Tick_UI() override;

	// 오브젝트와 그 자식들을 표시하고, 이름을 클릭하면 Inspector 에 보여준다
	void DrawObject(Object* _Object, Inspector* _Inspector);

public:
	Outliner();
	virtual ~Outliner();
};
