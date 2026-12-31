#include "pch.h"
#include "AssetFile.h"
#include "ALevel.h"
#include "scripts.h"
#include "PlayerState.h"

ALevel::ALevel()
	: Asset(ASSET_TYPE::LEVEL)
{
	for (int i = 0; i < MAX_LAYER; ++i)
	{
		m_Layer[i] = new Layer;
		m_Layer[i]->m_LayerIdx = i;
	}
}

ALevel::~ALevel()
{}

void ALevel::Begin()
{
	for (int i = 0; i < MAX_LAYER; ++i)
	{
		m_Layer[i]->Begin();
	}
}

void ALevel::Tick()
{
	for (int i = 0; i < MAX_LAYER; ++i)
	{
		m_Layer[i]->Tick();
	}
}

void ALevel::FinalTick()
{
	for (int i = 0; i < MAX_LAYER; ++i)
	{
		m_Layer[i]->FinalTick();
	}
}

void ALevel::Render()
{
	for (int i = 0; i < MAX_LAYER; ++i)
	{
		m_Layer[i]->Render();
	}
}


void ALevel::AddObject(UINT _LayerIdx, Ptr<Object> _Object)
{
	m_Layer[_LayerIdx]->AddObject(_Object);
}

void ALevel::Deregister()
{
	for (UINT i = 0; i < MAX_LAYER; ++i)
	{
		m_Layer[i]->m_Objects.clear();
	}
}

// Persistent component tags are independent of compiler RTTI and runtime IDs.
class LevelFile
{
private:
	AssetFile& m_File;

	enum class Tag : UINT
	{
		Transform = 1, Camera, Collider, Mesh, Sprite, Flipbook, Tile,
		Player, Monster, Missile, Effect, CamMove, StateMachine
	};

	template<typename T>
	bool ComponentData(Object* _Owner, Component* _Source)
	{
		Ptr<T> pCom = nullptr;
		if (m_File.Writing())
			pCom = static_cast<T*>(_Source);
		else
		{
			pCom = new T;
			if ((_Owner->Transform().Get() && pCom->GetType() == COMPONENT_TYPE::TRANSFORM)
				|| (_Owner->GetRender().Get() && dynamic_cast<CRender*>(pCom.Get())))
				return false;
			_Owner->AddComponent(pCom.Get());
		}

		wstring name = pCom->GetName();
		if (!m_File.String(name) || !m_File.EntityGUID(*pCom.Get()))
			return false;
		if (!m_File.Writing())
			pCom->SetName(name);

		CRender* pRender = dynamic_cast<CRender*>(pCom.Get());
		if (pRender)
		{
			Ptr<AMesh> mesh = pRender->GetMesh();
			Ptr<AMaterial> material = pRender->GetMtrl();
			if (!m_File.Reference(mesh) || !m_File.Reference(material))
				return false;
			if (!m_File.Writing())
			{
				pRender->SetMesh(mesh);
				pRender->SetMtrl(material);
			}
		}
		return Fields(*pCom.Get());
	}

	bool TransferComponent(Object* _Owner, Component* _Source)
	{
		Tag tag = {};
		if (m_File.Writing())
		{
			if (dynamic_cast<CTransform*>(_Source)) tag = Tag::Transform;
			else if (dynamic_cast<CCamera*>(_Source)) tag = Tag::Camera;
			else if (dynamic_cast<CCollider2D*>(_Source)) tag = Tag::Collider;
			else if (dynamic_cast<CMeshRender*>(_Source)) tag = Tag::Mesh;
			else if (dynamic_cast<CSpriteRender*>(_Source)) tag = Tag::Sprite;
			else if (dynamic_cast<CFlipbookRender*>(_Source)) tag = Tag::Flipbook;
			else if (dynamic_cast<CTileRender*>(_Source)) tag = Tag::Tile;
			else if (dynamic_cast<CPlayerScript*>(_Source)) tag = Tag::Player;
			else if (dynamic_cast<CMonsterScript*>(_Source)) tag = Tag::Monster;
			else if (dynamic_cast<CMissileScript*>(_Source)) tag = Tag::Missile;
			else if (dynamic_cast<CEffectScript*>(_Source)) tag = Tag::Effect;
			else if (dynamic_cast<CCamMoveScript*>(_Source)) tag = Tag::CamMove;
			else if (dynamic_cast<CStateMachine*>(_Source)) tag = Tag::StateMachine;
			else return false;
		}
		if (!m_File.Value(tag))
			return false;

		switch (tag)
		{
		case Tag::Transform: return ComponentData<CTransform>(_Owner, _Source);
		case Tag::Camera: return ComponentData<CCamera>(_Owner, _Source);
		case Tag::Collider: return ComponentData<CCollider2D>(_Owner, _Source);
		case Tag::Mesh: return ComponentData<CMeshRender>(_Owner, _Source);
		case Tag::Sprite: return ComponentData<CSpriteRender>(_Owner, _Source);
		case Tag::Flipbook: return ComponentData<CFlipbookRender>(_Owner, _Source);
		case Tag::Tile: return ComponentData<CTileRender>(_Owner, _Source);
		case Tag::Player: return ComponentData<CPlayerScript>(_Owner, _Source);
		case Tag::Monster: return ComponentData<CMonsterScript>(_Owner, _Source);
		case Tag::Missile: return ComponentData<CMissileScript>(_Owner, _Source);
		case Tag::Effect: return ComponentData<CEffectScript>(_Owner, _Source);
		case Tag::CamMove: return ComponentData<CCamMoveScript>(_Owner, _Source);
		case Tag::StateMachine: return ComponentData<CStateMachine>(_Owner, _Source);
		default: return false;
		}
	}

	bool Fields(CTransform& _Transform)
	{
		Vec3 pos = _Transform.GetLocalPos();
		Vec3 scale = _Transform.GetLocalScale();
		Vec3 rot = _Transform.GetLocalRot();
		UINT ignore = _Transform.GetIgnoreParentScale();
		if (!m_File.Value(pos) || !m_File.Value(scale) || !m_File.Value(rot) || !m_File.Value(ignore))
			return false;
		if (!m_File.Writing())
		{
			_Transform.SetLocalPos(pos);
			_Transform.SetLocalScale(scale);
			_Transform.SetLocalRot(rot);
			_Transform.SetIgnoreParentScale(ignore != 0);
		}
		return true;
	}

	bool Fields(CCamera& _Cam)
	{
		return m_File.Value(_Cam.m_Priority) && m_File.Value(_Cam.m_LayerMask)
			&& m_File.Value(_Cam.m_ProjType) && m_File.Value(_Cam.m_Width)
			&& m_File.Value(_Cam.m_Height) && m_File.Value(_Cam.m_FOV)
			&& m_File.Value(_Cam.m_Far) && m_File.Value(_Cam.m_AspectRatio);
	}

	bool Fields(CCollider2D& _Collider)
	{
		Vec2 scale = _Collider.GetScale();
		if (!m_File.Value(scale))
			return false;
		if (!m_File.Writing())
			_Collider.SetScale(scale);
		return true;
	}

	bool Fields(CMeshRender&) { return true; }
	bool Fields(CEffectScript&) { return true; }

	bool Fields(CSpriteRender& _Render)
	{
		auto sprite = _Render.GetSprite();
		if (!m_File.Reference(sprite))
			return false;
		if (!m_File.Writing())
			_Render.SetSprite(sprite);
		return true;
	}

	bool Fields(CTileRender& _Render)
	{
		auto tileMap = _Render.GetTileMap();
		if (!m_File.Reference(tileMap))
			return false;
		if (!m_File.Writing())
			_Render.SetTileMap(tileMap);
		return true;
	}

	bool Fields(CFlipbookRender& _Render)
	{
		UINT repeat = _Render.m_Repeat;
		UINT playing = _Render.m_Playing;
		if (!m_File.References(_Render.m_vecFlipbook) || !m_File.Reference(_Render.m_Flipbook)
			|| !m_File.Value(_Render.m_FPS) || !m_File.Value(_Render.m_Frame)
			|| !m_File.Value(repeat) || !m_File.Value(playing))
			return false;
		if (!m_File.Writing())
		{
			if (playing && !_Render.m_Flipbook.Get())
				return false;
			_Render.m_Repeat = repeat != 0;
			_Render.m_Playing = playing != 0;
		}
		return true;
	}

	bool Fields(CPlayerScript& _Script)
	{
		float speed = _Script.GetMoveSpeed();
		PLAYER_DIR dir = _Script.GetMoveDir();
		if (!m_File.Value(speed) || !m_File.Value(dir) || (UINT)dir >= (UINT)PLAYER_DIR::END)
			return false;
		if (!m_File.Writing())
		{
			_Script.SetMoveSpeed(speed);
			_Script.SetMoveDir(dir);
		}
		return true;
	}

	bool Fields(CMonsterScript& _Script)
	{
		float speed = _Script.GetMoveSpeed();
		if (!m_File.Value(speed))
			return false;
		if (!m_File.Writing())
			_Script.SetMoveSpeed(speed);
		return true;
	}

	bool Fields(CCamMoveScript& _Script)
	{
		float speed = _Script.GetCamMoveSpeed();
		if (!m_File.Value(speed))
			return false;
		if (!m_File.Writing())
			_Script.SetCamMoveSpeed(speed);
		return true;
	}

	bool Fields(CMissileScript& _Script)
	{
		float turn = _Script.GetTurnSpeed(), life = _Script.GetLife();
		float range = _Script.GetDetectRange(), interval = _Script.GetSearchInterval();
		if (!m_File.Value(turn) || !m_File.Value(life) || !m_File.Value(range) || !m_File.Value(interval))
			return false;
		if (!m_File.Writing())
		{
			_Script.SetTurnSpeed(turn);
			_Script.SetLife(life);
			_Script.SetDetectRange(range);
			_Script.SetSearchInterval(interval);
		}
		return true;
	}

	bool Fields(CStateMachine& _Machine)
	{
		UINT count = (UINT)_Machine.m_vecState.size();
		UINT current = UINT_MAX;
		if (!m_File.Value(count) || count > (UINT)STATE_TYPE::END)
			return false;
		for (UINT i = 0; i < count; ++i)
		{
			UINT type = 0;
			if (m_File.Writing())
			{
				State* state = _Machine.m_vecState[i].Get();
				if (dynamic_cast<Idle*>(state)) type = 1;
				else if (dynamic_cast<Move*>(state)) type = 2;
				else if (state) return false;
				if (state && state == _Machine.m_CurState.Get())
					current = i;
			}
			if (!m_File.Value(type) || type > 2)
				return false;
			if (!m_File.Writing() && type)
			{
				if (type == 1) _Machine.AddState((STATE_TYPE)i, new Idle);
				else _Machine.AddState((STATE_TYPE)i, new Move);
			}
			if (type && !m_File.EntityGUID(*_Machine.m_vecState[i].Get()))
				return false;
		}
		if (!m_File.Value(current))
			return false;
		if (!m_File.Writing() && current != UINT_MAX)
		{
			if (current >= _Machine.m_vecState.size() || !_Machine.m_vecState[current].Get())
				return false;
			_Machine.m_CurState = _Machine.m_vecState[current];
		}
		return true;
	}

	bool Objects(const vector<Ptr<Object>>& _Objects, Layer* _Layer, Object* _Parent, UINT _Depth)
	{
		UINT count = 0;
		if (m_File.Writing())
			for (const auto& obj : _Objects)
				if (!obj->IsDead())
					++count;

		if (!m_File.Value(count) || (count && _Depth >= 256))
			return false;

		size_t index = 0;
		for (UINT i = 0; i < count; ++i)
		{
			Ptr<Object> obj = nullptr;
			if (m_File.Writing())
			{
				while (_Objects[index]->IsDead())
					++index;
				obj = _Objects[index++];
			}
			else
				obj = new Object;

			wstring name = obj->GetName();
			UINT components = (UINT)(obj->m_vecCom.size() + obj->m_vecScripts.size());
			if (!m_File.String(name) || !m_File.EntityGUID(*obj.Get()) || !m_File.Value(components))
				return false;

			if (m_File.Writing())
			{
				for (auto& com : obj->m_vecCom)
					if (!TransferComponent(obj.Get(), com.Get()))
						return false;
				for (auto& script : obj->m_vecScripts)
					if (!TransferComponent(obj.Get(), script.Get()))
						return false;
			}
			else
			{
				obj->SetName(name);
				for (UINT j = 0; j < components; ++j)
					if (!TransferComponent(obj.Get(), nullptr))
						return false;
			}

			if (!Objects(obj->GetChild(), _Layer, obj.Get(), _Depth + 1))
				return false;
			if (!m_File.Writing())
			{
				if (_Parent)
					_Parent->AddChild(obj);
				else
					_Layer->AddObject(obj);
			}
		}
		return true;
	}

public:
	explicit LevelFile(AssetFile& _File) : m_File(_File) {}

	bool Transfer(ALevel& _Level)
	{
		for (UINT i = 0; i < MAX_LAYER; ++i)
		{
			Ptr<Layer> layer = _Level.GetLayer(i);
			wstring name = layer->GetName();
			if (!m_File.String(name) || !m_File.EntityGUID(*layer.Get())
				|| !Objects(layer->GetParentObjects(), layer.Get(), nullptr, 0))
				return false;
			if (!m_File.Writing())
				layer->SetName(name);
		}
		return true;
	}
};

int ALevel::Save(const wstring& _RelativePath)
{
	AssetFile file(_RelativePath, true);
	LevelFile levelFile(file);
	wstring name = GetName();
	if (!file.Header(*this, name) || !levelFile.Transfer(*this) || !file.FinishAsset(*this, _RelativePath))
		return E_FAIL;
	SetPath(_RelativePath);
	return S_OK;
}

int ALevel::Load(const wstring& _RelativePath)
{
	AssetFile file(_RelativePath, false);
	LevelFile levelFile(file);
	wstring name;
	ALevel level;
	if (!file.Header(*this, name) || !levelFile.Transfer(level) || !file.Finish())
		return E_FAIL;
	for (UINT i = 0; i < MAX_LAYER; ++i)
		m_Layer[i] = level.m_Layer[i];
	file.RestoreGUID(*this);
	SetName(name);
	SetPath(_RelativePath);
	return S_OK;
}

