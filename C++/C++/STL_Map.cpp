#include <set>
#include <map>
#include <iostream>
using namespace std;

template<typename T1, typename T2>
struct MyMapNode
{
	T1 first;
	T2 second;
	MyMapNode* parent;
	MyMapNode* LChild;
	MyMapNode* RChild;
};

struct TreeNode
{
	int Data;
	TreeNode* parent;
	TreeNode* LChild;
	TreeNode* RChild;
};

void Order(TreeNode* _Node)
{
	
	if (nullptr != _Node->LChild)
	{
		Order(_Node->LChild);
	}

	_Node->Data; // 이 코드가 두 if 문 위에 있으면 전위, 사이에 있으면 중위, 맨 아래 위칳하면 후위
	
	if (nullptr != _Node->RChild)
	{
		Order(_Node->RChild);
	}
}

int main()
{
	set<int> intSet;

	intSet.insert(10);
	intSet.insert(20);
	intSet.insert(5);
	intSet.insert(1);
	intSet.insert(6);
	intSet.insert(15);
	intSet.insert(30);

	// set의 iterator는 중위 순회(정렬이 되기 때문)기준으로 잡힘. 즉, begine은 맨 왼쪽 값이 됨.
	// begine 시작부터 끝 end 까지, 중위순회 기준으로 iterator 가 데이터에 접근한다. 
	set<int>::iterator iter = intSet.begin();
	for (; iter != intSet.end(); ++iter)
	{
		std::cout << *iter << endl;
	}



	// map
	map<int, float> mymap;
	
	mymap.insert(make_pair(10, 1.1f));
	mymap.insert(make_pair(20, 2.2f));
	mymap.insert(make_pair(5, 3.3f));
	mymap.insert(make_pair(1, 4.4f));
	mymap.insert(make_pair(6, 5.5f));
	mymap.insert(make_pair(15, 6.6f));
	mymap.insert(make_pair(30, 7.7f));

	// 탐색을 시도하면, 해당 노드를 사리키는 iterator를 반환
	map<int, float>::iterator mapiter = mymap.find(6);

	if (mapiter != mymap.end())
	{
		cout << "Key 값 : " << (*mapiter).first;
		cout << " Data 값 : " << mapiter->second << endl;
	}	
	else
	{
		cout << "데이터를 못찾음" << endl;
	}

	return 0;
}