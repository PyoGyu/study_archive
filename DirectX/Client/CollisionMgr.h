#pragma once
#include "Object.h"

class CollisionMgr
{
	SINGLE(CollisionMgr);

private:
	union tCollisionID
	{
		UINT ID[2];
		UINT64 Key;
	};

	map<UINT64, bool> m_mapOverlap;

	UINT					m_Matrix[MAX_LAYER];
	vector<CCollider2D*>	m_vecCollider[MAX_LAYER];

	void CheckLayer(UINT _Left, UINT _Right);
	void UpdateOverlap(CCollider2D* _Left, CCollider2D* _Right);
	bool IsCollision(const CCollider2D* _Left, const CCollider2D* _Right) const;

public:
	void SetLayerCollision(UINT _Left, UINT _Right, bool _Enable = true);
	void RegisterCollider(UINT _LayerIdx, CCollider2D* _Collider);
	void Progress();
};
