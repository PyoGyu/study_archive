#pragma once

class PathMgr
{
	SINGLE(PathMgr);
private:
	wchar_t m_SolutionPath[255];
	wchar_t m_BinPath[255];
	wchar_t m_ContentPath[255];

public:
	void Init();

	const wchar_t* GetSoultionPath() { return m_SolutionPath; }
	const wchar_t* GetBinPath() { return m_BinPath; }
	const wchar_t* GetContentPath() { return m_ContentPath; }
};

#define CONTENT_PATH	PathMgr::GetInst()->GetContentPath()
#define BIN_PATH		PathMgr::GetInst()->GetBinPath()
#define SOLUTION_PATH	PathMgr::GetInst()->GetSoultionPath()
