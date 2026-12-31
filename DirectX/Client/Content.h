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
		string		Ext;	// 점을 뺀 소문자 확장자
	};

	vector<tEntry> m_vecEntry;
	int m_Selected; // 선택한 항목의 인덱스, -1 이면 선택 없음

	vector<string> m_vecFilter;	// 필터 버튼들, 목록에 있는 확장자로 만들어진다
	string m_Filter;			// 선택한 필터, 비어 있으면 전체

	void AddFilter(const tEntry& _Entry);
	bool IsVisible(const tEntry& _Entry) const;
	void Tick_Filter();

	void SelectEntry(int _Idx);
	void ScanFolder(const wstring& _Folder);
	void LoadAssets();

public:
	void AddEntry(const wstring& _Path, ASSET_TYPE _Type); // 새로 저장한 에셋을 목록에 추가
	virtual void Tick_UI() override;

public:
	Content();
	virtual ~Content();
};

