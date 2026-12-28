#include "pch.h"
#include "ComponentUI.h"

#include "components.h"
#include "AssetMgr.h"

ComponentUI::ComponentUI(const string& _Title, COMPONENT_TYPE _Type)
	: EditorUI(_Title)
	, m_Type(_Type)
{
}

ComponentUI::~ComponentUI()
{
}

void ComponentUI::SetTarget(Ptr<Component> _Target)
{
	// 담당하는 종류가 아니면 받지 않는다
	if (nullptr != _Target.Get() && _Target->GetType() != m_Type)
		_Target = nullptr;

	m_Target = _Target;
	m_Object = nullptr != m_Target.Get() ? m_Target->GetOwner() : nullptr;
}

void ComponentUI::Tick()
{
	if (nullptr == m_Target.Get())
		return;

	// 부모 창에서 형제 UI 사이에 구분선을 그린다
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

	// 헤더 왼쪽의 강조 막대
	ImVec2 vMin = ImGui::GetItemRectMin();
	ImVec2 vMax = ImGui::GetItemRectMax();
	ImGui::GetWindowDrawList()->AddRectFilled(vMin, ImVec2(vMin.x + 3.f, vMax.y),
		IM_COL32(82, 185, 255, 255));

	if (bOpen)
		DrawContent();
}

// ImGui 는 UTF-8 문자열을 사용하므로 에셋 키를 변환한다
static string AssetKeyToUTF8(Asset* _Asset)
{
	if (nullptr == _Asset)
		return "None";

	const wstring strKey = _Asset->GetKey();
	int iSize = WideCharToMultiByte(CP_UTF8, 0, strKey.c_str(), -1, nullptr, 0, nullptr, nullptr);
	if (iSize <= 0)
		return "";

	string strResult(iSize, '\0');
	WideCharToMultiByte(CP_UTF8, 0, strKey.c_str(), -1, &strResult[0], iSize, nullptr, nullptr);
	strResult.pop_back();
	return strResult;
}

// 에셋매니저에 등록된 에셋 목록에서 하나를 고른다
// 다른 에셋을 고르면 _Asset 을 바꾸고 true 를 반환한다
template<typename T>
static bool AssetCombo(const char* _Label, ASSET_TYPE _Type, Ptr<T>& _Asset)
{
	bool bChanged = false;

	if (ImGui::BeginCombo(_Label, AssetKeyToUTF8(_Asset.Get()).c_str()))
	{
		const map<wstring, Ptr<Asset>>& mapAsset = AssetMgr::GetInst()->m_Asset[(UINT)_Type];
		for (const auto& pair : mapAsset)
		{
			T* pAsset = static_cast<T*>(pair.second.Get());
			const bool bSelected = pAsset == _Asset.Get();

			if (ImGui::Selectable(AssetKeyToUTF8(pAsset).c_str(), bSelected) && !bSelected)
			{
				_Asset = pAsset;
				bChanged = true;
			}

			// 목록을 열었을 때 현재 에셋이 보이게 한다
			if (bSelected)
				ImGui::SetItemDefaultFocus();
		}
		ImGui::EndCombo();
	}

	return bChanged;
}

TransformUI::TransformUI()
	: ComponentUI("Transform", COMPONENT_TYPE::TRNASFORM)
{
}

void TransformUI::DrawContent()
{
	CTransform* pTransform = static_cast<CTransform*>(GetTarget().Get());

	Vec3 vPos = pTransform->GetLocalPos();
	if (ImGui::DragFloat3("Position", &vPos.x, 1.f, 0.f, 0.f, "%.2f"))
		pTransform->SetLocalPos(vPos);

	// 화면에는 도 단위로 보여주고, 저장은 라디안으로 한다
	Vec3 vRot = pTransform->GetLocalRot() * (180.f / XM_PI);
	if (ImGui::DragFloat3("Rotation", &vRot.x, 0.5f, 0.f, 0.f, "%.2f"))
		pTransform->SetLocalRot(vRot * (XM_PI / 180.f));

	Vec3 vScale = pTransform->GetLocalScale();
	if (ImGui::DragFloat3("Scale", &vScale.x, 1.f, 0.f, 0.f, "%.2f"))
		pTransform->SetLocalScale(vScale);

	bool bIgnore = pTransform->GetIgnoreParentScale();
	if (ImGui::Checkbox("Ignore Parent Scale", &bIgnore))
		pTransform->SetIgnoreParentScale(bIgnore);
}

CameraUI::CameraUI()
	: ComponentUI("Camera", COMPONENT_TYPE::CAMERA)
{
}

void CameraUI::DrawContent()
{
	CCamera* pCamera = static_cast<CCamera*>(GetTarget().Get());

	// Begin 에서 한 번만 등록되므로 값을 바꿔도 적용되지 않는다
	ImGui::Text("Priority: %d", pCamera->GetPriority());

	// PROJ_TYPE 순서와 같아야 한다
	const char* arrProj[] = { "Orthographic", "Perspective" };
	int iProj = (int)pCamera->GetProjType();
	if (ImGui::Combo("Projection", &iProj, arrProj, IM_ARRAYSIZE(arrProj)))
		pCamera->SetProjType((PROJ_TYPE)iProj);

	// 범위를 벗어나면 투영행렬을 만들 수 없으므로, 직접 입력한 값도 제한한다
	if (PROJ_TYPE::PERSPECTIVE == pCamera->GetProjType())
	{
		float fFOV = pCamera->GetFOV() * (180.f / XM_PI);
		if (ImGui::DragFloat("FOV", &fFOV, 0.5f, 1.f, 179.f, "%.1f", ImGuiSliderFlags_AlwaysClamp))
			pCamera->SetFOV(fFOV * (XM_PI / 180.f));
	}
	else
	{
		float fWidth = pCamera->GetWidth();
		if (ImGui::DragFloat("Width", &fWidth, 1.f, 1.f, 100000.f, "%.1f", ImGuiSliderFlags_AlwaysClamp))
			pCamera->SetWidth(fWidth);

		float fHeight = pCamera->GetHeight();
		if (ImGui::DragFloat("Height", &fHeight, 1.f, 1.f, 100000.f, "%.1f", ImGuiSliderFlags_AlwaysClamp))
			pCamera->SetHeight(fHeight);
	}

	// 최소 시야 거리가 1 이므로 그보다 커야 한다
	float fFar = pCamera->GetFar();
	if (ImGui::DragFloat("Far", &fFar, 10.f, 2.f, 1000000.f, "%.1f", ImGuiSliderFlags_AlwaysClamp))
		pCamera->SetFar(fFar);
}

MeshRenderUI::MeshRenderUI()
	: ComponentUI("Mesh Render", COMPONENT_TYPE::MESH_RENDER)
{
}

void MeshRenderUI::DrawContent()
{
	CMeshRender* pRender = static_cast<CMeshRender*>(GetTarget().Get());

	Ptr<AMesh> pMesh = pRender->GetMesh();
	if (AssetCombo("Mesh", ASSET_TYPE::MESH, pMesh))
		pRender->SetMesh(pMesh);

	Ptr<AMaterial> pMtrl = pRender->GetMtrl();
	if (AssetCombo("Material", ASSET_TYPE::MATERIAL, pMtrl))
		pRender->SetMtrl(pMtrl);
}

SpriteRenderUI::SpriteRenderUI()
	: ComponentUI("Sprite Render", COMPONENT_TYPE::SPRITE_RENDER)
{
}

void SpriteRenderUI::DrawContent()
{
	CSpriteRender* pRender = static_cast<CSpriteRender*>(GetTarget().Get());

	Ptr<ASprite> pSprite = pRender->GetSprite();
	if (AssetCombo("Sprite", ASSET_TYPE::SPRITE, pSprite))
		pRender->SetSprite(pSprite);
}

FlipbookRenderUI::FlipbookRenderUI()
	: ComponentUI("Flipbook Render", COMPONENT_TYPE::FILPBOOK_RENDER)
{
}

void FlipbookRenderUI::DrawContent()
{
	CFlipbookRender* pRender = static_cast<CFlipbookRender*>(GetTarget().Get());

	// 상태 머신이 Play 를 매 프레임 호출하는 오브젝트는
	// 플립북, FPS, Repeat, Stop 조작이 바로 덮어써진다
	Ptr<AFlipbook> pCurrent = pRender->GetFlipbook();

	if (ImGui::BeginCombo("Flipbook", AssetKeyToUTF8(pCurrent.Get()).c_str()))
	{
		// 컴포넌트가 보유한 플립북만 재생할 수 있다
		for (UINT i = 0; i < pRender->GetFlipbookCount(); ++i)
		{
			Ptr<AFlipbook> pFlipbook = pRender->GetFlipbook(i);
			const bool bSelected = pFlipbook.Get() == pCurrent.Get();

			ImGui::PushID((int)i);
			if (ImGui::Selectable(AssetKeyToUTF8(pFlipbook.Get()).c_str(), bSelected) && !bSelected)
				pRender->Play(i, pRender->GetFPS(), pRender->GetRepeat());
			ImGui::PopID();

			if (bSelected)
				ImGui::SetItemDefaultFocus();
		}
		ImGui::EndCombo();
	}

	float fFPS = pRender->GetFPS();
	if (ImGui::DragFloat("FPS", &fFPS, 0.1f, 0.f, 240.f, "%.1f", ImGuiSliderFlags_AlwaysClamp))
		pRender->SetFPS(fFPS);

	float fSpeed = pRender->GetPlaySpeed();
	if (ImGui::DragFloat("Speed", &fSpeed, 0.01f, 0.f, 10.f, "%.2f", ImGuiSliderFlags_AlwaysClamp))
		pRender->SetPlaySpeed(fSpeed);

	bool bRepeat = pRender->GetRepeat();
	if (ImGui::Checkbox("Repeat", &bRepeat))
		pRender->SetRepeat(bRepeat);

	ImGui::SameLine();

	bool bPaused = pRender->GetPaused();
	if (ImGui::Checkbox("Paused", &bPaused))
		pRender->SetPaused(bPaused);

	if (pRender->GetPlaying())
	{
		if (ImGui::Button("Stop"))
			pRender->Stop();
	}
	else if (ImGui::Button("Play"))
	{
		// 현재 플립북을 처음부터 재생한다. 없으면 0번을 재생한다
		pCurrent = pRender->GetFlipbook();
		UINT iCurrent = 0;
		for (UINT i = 0; i < pRender->GetFlipbookCount(); ++i)
		{
			if (pRender->GetFlipbook(i).Get() == pCurrent.Get())
			{
				iCurrent = i;
				break;
			}
		}
		pRender->Play(iCurrent, pRender->GetFPS(), pRender->GetRepeat());
	}
}
