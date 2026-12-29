#include "pch.h"
#include "Inspector.h"
#include "ComponentUI.h"

Inspector::Inspector()
	: EditorUI("Inspector")
{}

Inspector::~Inspector()
{}

void Inspector::SetObject(Ptr<Object> _Object)
{
	ClearChild();
	m_Target = _Object;

	if (nullptr == m_Target.Get())
		return;

	const wstring strName = m_Target->GetName();
	int iSize = WideCharToMultiByte(CP_UTF8, 0, strName.c_str(), -1, nullptr, 0, nullptr, nullptr);
	m_NameBuffer.resize(iSize + 64);
	WideCharToMultiByte(CP_UTF8, 0, strName.c_str(), -1, m_NameBuffer.data(), iSize, nullptr, nullptr);

	const vector<Ptr<Component>>& vecCom = m_Target->GetComponents();
	for (size_t i = 0; i < vecCom.size(); ++i)
	{
		Ptr<ComponentUI> pUI = nullptr;
		switch (vecCom[i]->GetType())
		{
			case COMPONENT_TYPE::TRANSFORM:
			pUI = new TransformUI;
			break;
		case COMPONENT_TYPE::CAMERA:
			pUI = new CameraUI;
			break;
		case COMPONENT_TYPE::MESH_RENDER:
			pUI = new MeshRenderUI;
			break;
		case COMPONENT_TYPE::SPRITE_RENDER:
			pUI = new SpriteRenderUI;
			break;
		case COMPONENT_TYPE::FLIPBOOK_RENDER:
			pUI = new FlipbookRenderUI;
			break;
		default:
			continue;
		}

		pUI->SetTarget(vecCom[i]);
		AddChild(pUI.Get());
	}
}

static int ResizeNameBuffer(ImGuiInputTextCallbackData* _Data)
{
	if (_Data->EventFlag == ImGuiInputTextFlags_CallbackResize)
	{
		vector<char>& vecBuffer = *static_cast<vector<char>*>(_Data->UserData);
		vecBuffer.resize(_Data->BufSize);
		_Data->Buf = vecBuffer.data();
	}
	return 0;
}

void Inspector::Tick()
{
	if (nullptr != m_Target.Get() && !IsValid(m_Target))
		SetObject(nullptr);

	EditorUI::Tick();
}

void Inspector::Tick_UI()
{
	if (nullptr == m_Target.Get())
		return;

	ImGui::PushID(m_Target.Get());
	ImGui::AlignTextToFramePadding();
	ImGui::TextUnformatted("Name");
	ImGui::SameLine();
	ImGui::SetNextItemWidth(-FLT_MIN);
	ImGui::InputText("##ObjectName", m_NameBuffer.data(), m_NameBuffer.size(),
		ImGuiInputTextFlags_CallbackResize | ImGuiInputTextFlags_AutoSelectAll,
		ResizeNameBuffer, &m_NameBuffer);

	if (ImGui::IsItemDeactivatedAfterEdit())
	{
		int iSize = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, m_NameBuffer.data(), -1, nullptr, 0);
		if (iSize > 0)
		{
			wstring strName(iSize, L'\0');
			MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, m_NameBuffer.data(), -1, &strName[0], iSize);
			strName.pop_back();
			m_Target->SetName(strName);
		}
	}
	ImGui::PopID();
}
