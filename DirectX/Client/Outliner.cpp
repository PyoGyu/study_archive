#include "pch.h"
#include "Outliner.h"

#include "LevelMgr.h"
#include "ImGuiMgr.h"
#include "Inspector.h"

static string ObjectLabel(const wstring& _Name)
{
	if (_Name.empty())
		return "(No Name)";

	const int iSize = WideCharToMultiByte(CP_UTF8, 0, _Name.data(), (int)_Name.size(), nullptr, 0, nullptr, nullptr);
	string label(iSize, '\0');
	WideCharToMultiByte(CP_UTF8, 0, _Name.data(), (int)_Name.size(), &label[0], iSize, nullptr, nullptr);
	return label;
}

Outliner::Outliner()
	: EditorUI("Outliner")
{
}

Outliner::~Outliner()
{
}

void Outliner::Tick_UI()
{
	Ptr<ALevel> pLevel = LevelMgr::GetInst()->GetCurrentLevel();
	if (nullptr == pLevel.Get())
		return;

	Inspector* pInspector = dynamic_cast<Inspector*>(ImGuiMgr::GetInst()->FindUI("Inspector"));

	for (int i = 0; i < MAX_LAYER; ++i)
	{
		const vector<Ptr<Object>>& vecParent = pLevel->GetLayer(i)->GetParentObjects();
		for (size_t j = 0; j < vecParent.size(); ++j)
			DrawObject(vecParent[j].Get(), pInspector);
	}
}

void Outliner::DrawObject(Object* _Object, Inspector* _Inspector)
{
	// 삭제가 예정된 오브젝트는 표시하지 않는다
	if (_Object->IsDead())
		return;

	const vector<Ptr<Object>>& vecChild = _Object->GetChild();

	// 화살표를 눌렀을 때만 접고 펼치고, 이름을 누르면 선택만 한다
	ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_SpanAvailWidth;
	if (vecChild.empty())
		flags |= ImGuiTreeNodeFlags_Leaf;
	if (nullptr != _Inspector && _Inspector->GetTarget().Get() == _Object)
		flags |= ImGuiTreeNodeFlags_Selected;

	// 이름이 같은 오브젝트도 구분되도록 주소를 ID 로 사용한다
	const bool bOpen = ImGui::TreeNodeEx((void*)_Object, flags, "%s", ObjectLabel(_Object->GetName()).c_str());

	if (nullptr != _Inspector && ImGui::IsItemClicked() && !ImGui::IsItemToggledOpen())
	{
		_Inspector->SetObject(_Object);
		_Inspector->Focus();
	}

	if (bOpen)
	{
		for (size_t i = 0; i < vecChild.size(); ++i)
			DrawObject(vecChild[i].Get(), _Inspector);

		ImGui::TreePop();
	}
}
