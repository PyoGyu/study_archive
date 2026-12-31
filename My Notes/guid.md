기존에는 프로그램을 실행하면 AssetManager의 Init()에서 메시, 텍스쳐, Marterial, filpbook 등을 코드로 만들고 시작했었는데 (그래픽 셰이더는 런타임중 재질이나 다른 에셋으로 만들기 때문에 예외)
```
void AssetMgr::Init()
{
	CreateEnginMesh();
	CreateEnginGraphicShader();
	CreateEnginTexture();
	CreateEnginMaterial();
}
```

이러한 하드코딩 방식에는 몇가지 문제가 있습니다. 
1. 데이터를 바꾸려면 코드를 수정해야한다. 오프셋을 1픽셀만 옮겨도 다시 빌드를 해야합니다.
2. 에디터에서 수정한 값을 남길 수 없습니다. 프로그램을 종료 후 실행하면 코드에 적힌 값으로 돌아갑니다. 
3. 에셋의 양이 늘어나면 코드고 그 만큼 방대해진다. 

그래서 코드는 저장, 불러오기 만 알고, 실제 값은 파일이 갖도록 수정해준다. 

근데 당장 스프라이트 에셋 구조만 봐도 
```
Ptr<ATexture>   m_Atlas;
Vec2            m_LeftTop;
Vec2            m_Slice;
Vec2            m_Offset;
Vec2            m_BackgroundSize;
```
vector 같은 경우는 숫자라서 그대로 파일에 작성하면 되지만, 아틀라스를 포인터로 들고 있고 포인터에 들어있는 것은 메모리 주소라 실행 때 마다 다른 주소에 생성되기 때문에 주소를 저장해도 의미가 없다. 그래서 포인터 대신 어떤 에셋인지를 알려주는 값이 필요하다. 

어떤 에셋인지 알려주는 방법으로는 기존의 entity에 멤버함수로 있는 m_ID를 활용하여 에셋을 구분하거나, 파일경로를 key 사용하는 방법들이 있는데, 각 방법은 id는 실행 순서로 붙기 때문에 순서가 바뀌면 다른 에셋을 가리키게되고, 파일 경로는 파일을 옮기거나 이름을 수정하면 참조가 끊어지는 문제가 있다. 그래서 생성 순서, 파일 이름, 경로와 관계없이 유지되는 고유 ID인 GUID를 사용할것이다. 

GUID란 무엇이냐? Globally Unique Identifier로 쉽게 말해 글로벌 ID로 16Byte 크기의 고유 식별자 이다. GUID는 주민등록번호 같은거라 경로가 바뀌어도 변하지 않는다. 
windows에서는 CoCreateGuid()로 만들 수 있다. 
unity 엔진에서도 .meta 파일을 만들어 GUID를 저장하는 구조를 가지는데 이 구조를 모방할거다. 

구조 
저장 : 각 에셋 객체에서 Save() -> AssetFile -> 확장자 붙은(.sprite) .meta 파일 생성
불러오기 : 폴더 검색 -> 종류별로 정렬 -> 파일 읽기 -> guid 참조 연결 -> assetmgr에 등록

에셋, 오브젝트, 컴포넌트 등 모든 객체는 Entity를 상속하므로 생성되는 순간에 GUID를 받게된다. 
```
Entity::Entity()
	: m_GUID{}
	, m_ID(g_NextID++) // 이번 실행에서 사용 
	, m_RefCount(0)
{
	if (FAILED(CoCreateGuid(&m_GUID)))  // 지속적으로 사용
		throw std::runtime_error("Failed to create Entity GUID");
}
```

참고로 복사 생성자는 이름만 복사하고 GUID는 새로 받는다. 복사본은 원본과 다른 개체이기 때문






기본 도형도 파일로 두면 좋은 점은 있습니다. GUID가 고정되어서 레벨 같은 다른 파일이 그 메시를 안정적으로 참조할 수 있습니다. 그래서 이 프로젝트에는 **`.mesh` 파일은 지금처럼 쓰고, 생성 코드는 필요할 때만 실행하는 함수로 남겨두는 방식**이 가장 잘 맞습니다. 모양을 바꿀 때 그 함수로 다시 만들어 저장하면 되는데, 이때 GUID를 기존 `.meta`와 같게 맞춰야 저장되고 참조도 유지됩니다.