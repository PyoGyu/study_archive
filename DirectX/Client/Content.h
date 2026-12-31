#pragma once
#include "EditorUI.h"

class Content :
    public EditorUI
{
private:
	struct tEntry
	{
		wstring		Path;
		string		Label;
		ASSET_TYPE	Type;
		bool		Loaded;
	};

	vector<tEntry> m_vecEntry;

	void ScanFolder(const wstring& _Folder);
	void LoadAssets();

public:
	virtual void Tick_UI() override;

public:
	Content();
	virtual ~Content();
};

