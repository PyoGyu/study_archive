#include "pch.h"
#include "ComponentUI.h"

#include "components.h"

ComponentUI::ComponentUI(const string& _Title, COMPONENT_TYPE _Type)
	: EditorUI(_Title)
	, m_Type(_Type)
{}

ComponentUI::~ComponentUI()
{}

void ComponentUI::SetTarget(Ptr<Component> _Target)
{
	if (nullptr != _Target.Get() && _Target->GetType() != m_Type)
		_Target = nullptr;

	m_Target = _Target;
	m_Object = nullptr != m_Target.Get() ? m_Target->GetOwner() : nullptr;
}

void ComponentUI::Tick()
{
	if (nullptr == m_Target.Get())
		return;

	// Draw between siblings, in the parent window.
	if (nullptr != GetParent() && GetParent()->GetChild().front().Get() != this)
	{
		ImGui::Spacing();
		ImGui::PushStyleColor(ImGuiCol_Separator, IM_COL32(112, 143, 173, 255));
		ImGui::Separator();
		ImGui::PopStyleColor();
		ImGui::Spacing();
	}

	EditorUI::Tick();
}

void ComponentUI::Tick_UI()
{
	ImGui::PushStyleColor(ImGuiCol_Header, IM_COL32(35, 55, 77, 255));
	ImGui::PushStyleColor(ImGuiCol_HeaderHovered, IM_COL32(47, 77, 106, 255));
	ImGui::PushStyleColor(ImGuiCol_HeaderActive, IM_COL32(54, 91, 126, 255));
	ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(224, 242, 255, 255));
	ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(6.f, 6.f));
	ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 3.f);

	const bool bOpen = ImGui::CollapsingHeader(GetTitle().c_str());

	ImGui::PopStyleVar(2);
	ImGui::PopStyleColor(4);

	ImVec2 vMin = ImGui::GetItemRectMin();
	ImVec2 vMax = ImGui::GetItemRectMax();
	ImGui::GetWindowDrawList()->AddRectFilled(vMin, ImVec2(vMin.x + 3.f, vMax.y),
		IM_COL32(82, 185, 255, 255));

	if (bOpen)
		DrawContent();
}

TransformUI::TransformUI()
	: ComponentUI("Transform", COMPONENT_TYPE::TRANSFORM)
{}

static bool DrawTransformRow(const char* _Label, Vec3& _Value, float _Speed, bool _Rotation = false)
{
	ImGui::TableNextRow();
	ImGui::TableSetColumnIndex(0);
	ImGui::AlignTextToFramePadding();
	ImGui::TextUnformatted(_Label);

	bool bChanged = false;
	float* arrAxis[] = { &_Value.x, &_Value.y, &_Value.z };
	const char* arrID[] = { "##X", "##Y", "##Z" };

	ImGui::PushID(_Label);
	for (int i = 0; i < 3; ++i)
	{
		ImGui::TableSetColumnIndex(i + 1);
		ImGui::SetNextItemWidth(-FLT_MIN);

		float fValue = _Rotation ? XMConvertToDegrees(*arrAxis[i]) : *arrAxis[i];
		if (ImGui::DragFloat(arrID[i], &fValue, _Speed, 0.f, 0.f, "%.2f"))
		{
			*arrAxis[i] = _Rotation ? XMConvertToRadians(fValue) : fValue;
			bChanged = true;
		}
		if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal))
			ImGui::SetTooltip("Drag to adjust, Ctrl + click to type");
	}
	ImGui::PopID();

	return bChanged;
}

void TransformUI::DrawContent()
{
	CTransform* pTransform = static_cast<CTransform*>(GetTarget().Get());
	Vec3 vPos = pTransform->GetLocalPos();
	Vec3 vRot = pTransform->GetLocalRot();
	Vec3 vScale = pTransform->GetLocalScale();

	if (ImGui::BeginTable("##LocalTransform", 4, ImGuiTableFlags_SizingStretchSame))
	{
		ImGui::TableSetupColumn("Local", ImGuiTableColumnFlags_WidthFixed,
			ImGui::CalcTextSize("Rotation (deg)").x);
		ImGui::TableSetupColumn("X");
		ImGui::TableSetupColumn("Y");
		ImGui::TableSetupColumn("Z");
		ImGui::TableHeadersRow();

		if (DrawTransformRow("Position", vPos, 1.f))
			pTransform->SetLocalPos(vPos);

		if (DrawTransformRow("Rotation (deg)", vRot, 0.5f, true))
			pTransform->SetLocalRot(vRot);

		if (DrawTransformRow("Scale", vScale, 0.1f))
			pTransform->SetLocalScale(vScale);

		ImGui::EndTable();
	}

	bool bIgnoreParentScale = pTransform->GetIgnoreParentScale();
	if (ImGui::Checkbox("Ignore Parent Scale", &bIgnoreParentScale))
	{
		pTransform->SetIgnoreParentScale(bIgnoreParentScale);
	}
}

CameraUI::CameraUI()
	: ComponentUI("Camera", COMPONENT_TYPE::CAMERA)
{}

void CameraUI::DrawContent()
{
	CCamera* pCamera = static_cast<CCamera*>(GetTarget().Get());
	ImGui::Text("Priority: %d", pCamera->GetPriority());
	ImGui::Text("Projection: %s", pCamera->GetProjType() == PROJ_TYPE::PERSPECTIVE ? "Perspective" : "Orthographic");
	ImGui::Text("Far: %.2f", pCamera->GetFar());
}

static void ShowAssetKey(const char* _Label, Asset* _Asset)
{
	ImGui::Text("%s: %ls", _Label, _Asset ? _Asset->GetKey().c_str() : L"None");
}

MeshRenderUI::MeshRenderUI()
	: ComponentUI("Mesh Render", COMPONENT_TYPE::MESH_RENDER)
{}

void MeshRenderUI::DrawContent()
{
	CMeshRender* pRender = static_cast<CMeshRender*>(GetTarget().Get());
	ShowAssetKey("Mesh", pRender->GetMesh().Get());
	ShowAssetKey("Material", pRender->GetMtrl().Get());
}

SpriteRenderUI::SpriteRenderUI()
	: ComponentUI("Sprite Render", COMPONENT_TYPE::SPRITE_RENDER)
{}

void SpriteRenderUI::DrawContent()
{
	CSpriteRender* pRender = static_cast<CSpriteRender*>(GetTarget().Get());
	ShowAssetKey("Sprite", pRender->GetSprite().Get());
}

FlipbookRenderUI::FlipbookRenderUI()
	: ComponentUI("Flipbook Render", COMPONENT_TYPE::FLIPBOOK_RENDER)
{}

void FlipbookRenderUI::DrawContent()
{
	CFlipbookRender* pRender = static_cast<CFlipbookRender*>(GetTarget().Get());
	ShowAssetKey("Flipbook", pRender->GetFlipbook().Get());
	ImGui::Text("Count: %u", pRender->GetFlipbookCount());
	ImGui::Text("Playing: %s", pRender->GetPlaying() ? "Yes" : "No");
}
