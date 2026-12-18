#include "pch.h"
#include "PathMgr.h"


PathMgr::PathMgr()
	: m_SolutionPath{}
	, m_BinPath{}
	, m_ContentPath{}
{
}

PathMgr::~PathMgr()
{
}

void PathMgr::Init()	
{
	// Bin  폴더 경로
	GetCurrentDirectory(255, m_BinPath);

	// Solution 폴더 경로
	wcscpy_s(m_SolutionPath, 255, m_BinPath);

	int Len = wcslen(m_SolutionPath);
	int count = 0;

	for (int i = Len; i > 0; --i)
	{
		if (m_SolutionPath[i] == '\\')
		{
			++count;

			if (count == 2)
			{
				m_SolutionPath[i] = 0;
				break;
			}
		}
	}

	// Content 폴더 경로
	wcscpy_s(m_ContentPath, 255, m_BinPath);

	Len = wcslen(m_ContentPath);
	count = 0;

	for (int i = Len; i > 0; --i)
	{
		if (m_ContentPath[i] == '\\')
		{
			++count;

			if (count == 1)
			{
				m_ContentPath[i] = 0;
				break;
			}
		}
	}
	wcscat_s(m_ContentPath, L"\\Content");
}