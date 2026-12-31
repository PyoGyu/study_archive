레벨 저장 쪽 코드는 아직 안 봤으니, 정확히 쓰기 위해 그 부분만 확인하고 정리하겠습니다.

## 하드코딩 에셋을 파일로 저장하고 GUID로 참조하기

### 1. 기존 방식과 문제점

기존에는 엔진이 켜질 때마다 메시, 재질, 스프라이트, 플립북을 C++ 코드로 만들었습니다.

void AssetMgr::Init()
{
	CreateEnginMesh();
	CreateEnginGraphicShader();
	CreateEnginTexture();
	CreateEnginMaterial();
}

예를 들어 스프라이트 하나는 이렇게 만들었습니다.

Ptr<ASprite> pSprite = new ASprite;
pSprite->SetAtlas(pAtlasTex);
pSprite->SetLeftTop(Vec2(k * vSliceSize.x, iRow * vSliceSize.y));
pSprite->SetSlice(vSliceSize);
pSprite->SetOffset(Vec2(15.f, 20.f));
pSprite->SetBackgroundSize(Vec2(300.f, 300.f));

AddAsset(strKey + to_wstring(k) + L".sprite", pSprite.Get());

키가 `.sprite`로 끝나지만 실제 파일은 없습니다. 메모리에만 있다가 프로그램이 꺼지면 사라집니다.

이 방식에는 세 가지 문제가 있습니다.

1. **데이터를 바꾸려면 코드를 고쳐야 합니다.** 오프셋을 1픽셀만 옮겨도 다시 빌드해야 합니다.
2. **에디터에서 수정한 값을 남길 수 없습니다.** 껐다 켜면 코드에 적힌 값으로 돌아갑니다.
3. **에셋이 늘수록 코드도 늘어납니다.** 엔진 코드와 게임 데이터가 한곳에 섞입니다.

그래서 **코드는 저장하고 불러오는 방법만 알고, 실제 값은 파일이 갖도록** 바꿨습니다.

### 2. 저장할 때 생기는 문제: 포인터는 저장할 수 없다

스프라이트의 멤버는 다음과 같습니다.

Ptr<ATexture>   m_Atlas;
Vec2            m_LeftTop;
Vec2            m_Slice;
Vec2            m_Offset;
Vec2            m_BackgroundSize;

`Vec2`는 숫자라서 그대로 파일에 쓰면 됩니다. 문제는 `m_Atlas`입니다. 포인터에 들어 있는 것은 메모리 주소이고, 다음 실행 때 텍스처는 다른 주소에 생성됩니다. 주소를 저장해 봐야 의미가 없습니다.

따라서 포인터 대신 **"어떤 에셋인지" 알려 주는 값**을 저장해야 합니다. 후보는 다음과 같습니다.

|후보|문제점|
|---|---|
|메모리 주소|실행할 때마다 달라짐|
|기존 `m_ID`|생성 순서대로 붙는 번호라, 순서가 바뀌면 다른 에셋을 가리킴|
|파일 경로|파일을 옮기거나 이름을 바꾸면 참조가 끊어짐|
|**GUID**|이름, 위치, 생성 순서와 관계없이 유지됨|

### 3. GUID란?

GUID는 **Globally Unique Identifier**의 약자로, 128비트(16바이트) 크기의 고유 식별자입니다. UUID라고도 부릅니다.

{C5B3418D-B5E7-438F-9F5E-9FE65FED34ED}

위 값은 이 프로젝트의 `link.png`에 실제로 붙은 GUID입니다.

Windows에서는 `CoCreateGuid()`로 만듭니다. 중앙에서 번호를 나눠 주지 않아도, 값의 범위가 매우 커서 서로 겹칠 가능성은 사실상 무시할 수 있습니다.

사람으로 비유하면 파일 경로는 **집 주소**, GUID는 **주민등록번호**입니다. 이사를 가면 주소는 바뀌지만 번호는 그대로입니다.

Unity도 에셋마다 `.meta` 파일을 두고 그 안에 GUID를 저장합니다. 이번 구조도 같은 아이디어입니다.

### 4. 전체 구조

[저장]
에셋 객체 → Save() → AssetFile → .sprite / .mtrl / .mesh ... + .meta

[불러오기]
Content 폴더 검색 → 종류별로 정렬 → 파일 읽기 → GUID로 참조 연결 → AssetMgr에 등록

|클래스|역할|
|---|---|
|`Entity`|모든 객체가 GUID를 갖게 함|
|`Asset`|`.meta` 파일을 읽고 씀|
|`AssetFile`|실제 파일 입출력과 참조 변환|
|`AssetMgr`|경로와 GUID로 에셋을 보관하고 검색|
|`Content`|폴더를 검색해 에셋을 불러옴|

### 5. 저장 과정

#### 5-1. 객체를 만들 때 GUID 발급

Entity::Entity()
	: m_GUID{}
	, m_ID(g_NextID++)
	, m_RefCount(0)
{
	if (FAILED(CoCreateGuid(&m_GUID)))
		throw std::runtime_error("Failed to create Entity GUID");
}

에셋, 오브젝트, 컴포넌트는 모두 `Entity`를 상속하므로 생성되는 순간 GUID를 받습니다.

- `m_ID`: 이번 실행 동안만 쓰는 번호
- `m_GUID`: 파일에 저장해서 다음 실행에도 쓰는 번호

복사 생성자는 이름만 복사하고 GUID는 새로 받습니다. 복사본은 원본과 다른 객체이기 때문입니다.

Entity::Entity(const Entity& _Other)
	: Entity()
{
	m_Name = _Other.m_Name;
}

#### 5-2. Save와 Load를 순수 가상 함수로 변경

virtual int Load(const wstring& _RelativePath) = 0;
virtual int Save(const wstring& _RelativePath) = 0;

전에는 기본 구현이 `return S_OK;`였습니다. 저장 기능을 만들지 않아도 성공한 것처럼 보였습니다. 순수 가상 함수로 바꾸면 자식 클래스가 구현하지 않았을 때 객체를 생성하는 코드에서 컴파일 오류가 나므로, 빠뜨린 것을 바로 알 수 있습니다.

#### 5-3. 스프라이트 저장

int ASprite::Save(const wstring& _RelativePath)
{
	AssetFile file(_RelativePath, true);
	wstring name = GetName();
	if (!file.Header(*this, name) || !file.Reference(m_Atlas)
		|| !file.Value(m_LeftTop) || !file.Value(m_Slice)
		|| !file.Value(m_Offset) || !file.Value(m_BackgroundSize)
		|| !file.FinishAsset(*this, _RelativePath))
		return E_FAIL;

	SetPath(_RelativePath);
	return S_OK;
}

`AssetFile`의 두 번째 인자가 `true`면 쓰기, `false`면 읽기입니다. 처리 순서는 다음과 같습니다.

1. `Header`: 파일 형식, 에셋 종류, 이름, 자신의 GUID를 기록
2. `Reference`: 텍스처의 GUID를 기록
3. `Value`: 좌표와 크기 같은 값을 기록
4. `FinishAsset`: 파일을 확정하고 `.meta` 생성

`||`로 이어져 있어서 하나라도 실패하면 뒤는 실행하지 않고 `E_FAIL`을 반환합니다.

#### 5-4. 헤더 기록

bool Header(const Asset& _Asset, wstring& _Name)
{
	UINT type = (UINT)_Asset.GetType();
	if (!Value(m_Format) || (m_Format != 0x3153414B && m_Format != 0x3253414B && m_Format != 0x3353414B)
		|| !Value(type) || type != (UINT)_Asset.GetType() || !String(_Name))
		return false;

	m_AssetGUID = _Asset.GetGUID();
	return m_Format == 0x3153414B || (Value(m_AssetGUID) && !IsEqualGUID(m_AssetGUID, GUID_NULL));
}

`0x3353414B`는 메모리에 `4B 41 53 33`으로 놓이고, 글자로 읽으면 `KAS3`입니다. 이런 값을 **매직 넘버**라고 합니다. 파일을 읽을 때 우리 엔진의 에셋이 맞는지, 어떤 버전인지 구분하는 데 씁니다.

에셋 종류도 검사하므로 메시 파일을 스프라이트로 읽는 실수를 막습니다.

#### 5-5. 읽기와 쓰기를 함께 처리하는 Value

template<typename T>
bool Value(T& _Value)
{
	static_assert(std::is_trivially_copyable<T>::value && !std::is_pointer<T>::value,
		"Only fixed-layout data can be copied directly");
	return Bytes(&_Value, sizeof(T));
}

`Bytes`는 쓰기 모드면 `fwrite`, 읽기 모드면 `fread`를 호출합니다. 같은 함수를 양쪽에서 쓰기 때문에 `Save`와 `Load`의 모양이 거의 같아집니다. **저장한 순서와 읽는 순서가 같아야 하므로** 두 코드를 비교하기도 쉽습니다.

`static_assert`는 `wstring`, `vector`처럼 내부에 포인터가 있는 타입이나 포인터 자체를 그대로 저장하려고 하면 컴파일 단계에서 막습니다.

문자열은 길이가 제각각이라 `String()`이 글자 수를 먼저 쓰고 내용을 씁니다.

#### 5-6. 핵심: 포인터를 GUID로 바꾸는 Reference

저장할 때 실행되는 부분만 추리면 다음과 같습니다.

GUID id = GUID_NULL;
if (m_Writing && _Asset.Get())
{
	id = _Asset->GetGUID();
	// (아직 파일 경로가 없는 에셋이면 여기서 .meta를 먼저 저장한다)
}
if (!Value(id))
	return false;
if (m_Writing)
	return true;

포인터가 가리키는 에셋의 GUID를 꺼내 16바이트를 기록합니다. 연결된 에셋이 없으면 모두 0인 `GUID_NULL`을 씁니다.

플립북처럼 여러 에셋을 참조할 때는 `References()`가 개수를 먼저 쓰고 GUID를 차례대로 씁니다.

#### 5-7. 실제로 저장된 파일

`Link_Idle_S_0.sprite`는 76바이트이고 내용은 다음과 같습니다.

4B 41 53 33                                        KAS3
04 00 00 00                                        에셋 종류 (SPRITE = 4)
00 00 00 00                                        이름 길이 (0)
92 3C 87 8A 02 D2 97 46 85 16 90 1B 8A B1 46 37    자신의 GUID
8D 41 B3 C5 E7 B5 8F 43 9F 5E 9F E6 5F ED 34 ED    link.png의 GUID
00 00 00 00 00 00 00 00                            LeftTop (0, 0)
00 00 F0 42 00 00 02 43                            Slice (120, 130)
00 00 70 41 00 00 A0 41                            Offset (15, 20)
00 00 96 43 00 00 96 43                            BackgroundSize (300, 300)

`link.png.meta`를 열면 위의 다섯 번째 줄과 같은 16바이트가 들어 있습니다. 이 값으로 스프라이트와 텍스처가 연결됩니다.

바이트로는 `8D 41 B3 C5`인데 문자열로는 `C5B3418D`인 이유는, GUID 앞쪽의 4바이트, 2바이트, 2바이트 값이 리틀 엔디언으로 저장되기 때문입니다.

#### 5-8. 임시 파일로 안전하게 저장

`AssetFile`은 원본에 바로 쓰지 않고 임시 파일에 먼저 씁니다. 모두 성공했을 때만 원본과 교체합니다.

if (!MoveFileExW(m_Temp.c_str(), m_Path.c_str(), MOVEFILE_REPLACE_EXISTING))
	return false;

원본에 바로 쓰다가 중간에 실패하면 기존 데이터까지 망가집니다. 이 방식에서는 쓰는 도중 실패해도 원본이 남고, 임시 파일은 소멸자에서 지웁니다.

#### 5-9. .meta 파일 저장

int Asset::SaveMeta(const wstring& _RelativePath) const
{
	GUID id = {};
	int result = ReadMeta(_RelativePath, id);
	if (FAILED(result))
		return E_FAIL;
	if (result == S_OK)
		return IsEqualGUID(id, GetGUID()) ? S_OK : E_FAIL;

	id = GetGUID();
	AssetFile file(_RelativePath + L".meta", true);
	return file.Value(id) && file.Finish() ? S_OK : E_FAIL;
}

- `.meta`가 없으면 새로 만듭니다.
- 있고 GUID가 같으면 그대로 둡니다.
- 있는데 GUID가 다르면 실패로 처리합니다.

마지막 조건이 중요합니다. GUID를 덮어쓰면 그 에셋을 참조하던 다른 파일의 연결이 모두 끊어지기 때문입니다.

**`.sprite` 안에도 GUID가 있는데 왜 `.meta`가 필요할까요?** `png`나 `fx`는 외부 프로그램에서 쓰는 형식이라 안에 우리 엔진의 GUID를 넣기 어렵습니다. 그래서 옆에 별도 파일을 둡니다. 직접 만든 형식에도 `.meta`를 두면 모든 에셋의 GUID를 같은 방법으로 읽을 수 있고, 파일 안의 GUID와 비교해 잘못된 짝도 찾아낼 수 있습니다.

### 6. 불러오는 과정

#### 6-1. 초기화 순서

PathMgr::GetInst()->Init();
AssetMgr::GetInst()->Init();              // 셰이더 생성
ImGuiMgr::GetInst()->CreateContent();     // 에셋 파일 불러오기
LevelMgr::GetInst()->Init();              // 에셋을 사용해 오브젝트 생성
RenderMgr::GetInst()->Init();

`LevelMgr`가 `FIND`로 에셋을 찾으므로, 그 전에 에셋을 모두 불러와야 합니다.

셰이더는 여전히 코드로 만듭니다. 대신 `AddShader()`가 `.meta`에 저장된 GUID를 다시 넣어 주기 때문에, 재질이 GUID로 셰이더를 찾을 수 있습니다.

#### 6-2. 폴더를 검색해 종류 구분

`Content::ScanFolder()`가 하위 폴더까지 재귀적으로 돌면서 확장자로 종류를 판단합니다.

if (!_wcsicmp(ext, L".mesh")) return ASSET_TYPE::MESH;
if (!_wcsicmp(ext, L".sprite")) return ASSET_TYPE::SPRITE;
if (!_wcsicmp(ext, L".flipbook")) return ASSET_TYPE::FLIPBOOK;

예전 키인 `RectMesh`를 `\Mesh\RectMesh.mesh`로 바꾼 이유가 이것입니다. 키가 그대로 저장 경로가 되는데, 확장자가 없으면 어떤 에셋인지 알 수 없습니다.

#### 6-3. 참조되는 에셋부터 불러오기

const ASSET_TYPE order[] = {
	ASSET_TYPE::GRAPHICSHADER, ASSET_TYPE::TEXTURE, ASSET_TYPE::MESH,
	ASSET_TYPE::SPRITE, ASSET_TYPE::MATERIAL, ASSET_TYPE::FLIPBOOK,
	ASSET_TYPE::TILEMAP, ASSET_TYPE::LEVEL
};

스프라이트는 텍스처가, 플립북은 스프라이트가, 재질은 셰이더와 텍스처가 있어야 연결할 수 있습니다. 그래서 **참조되는 쪽을 먼저** 불러옵니다.

텍스처 → 스프라이트 → 플립북
셰이더, 텍스처 → 재질

#### 6-4. LoadContentAsset에서 GUID 확인

파일 하나는 다음 순서로 처리됩니다.

1. `.meta`에서 GUID를 읽습니다. 없으면 나중에 새로 만듭니다.
2. 직접 만든 형식이면 파일 헤더의 GUID도 읽어 `.meta`와 비교합니다.
3. 같은 GUID를 쓰는 다른 에셋이 이미 있으면 실패로 처리합니다.
4. 에셋의 `Load()`를 호출합니다.
5. 읽어 온 GUID를 객체에 넣고 `AssetMgr`에 등록합니다.

GUID stored = header.AssetGUID();
if (meta == S_OK && !IsEqualGUID(stored, id))
	return false;
id = stored;

객체는 생성될 때 새 GUID를 받지만, 불러올 때는 **파일에 저장된 원래 GUID로 되돌려야** 합니다. 그래야 다른 에셋이 저장해 둔 GUID와 일치합니다.

#### 6-5. 스프라이트 불러오기

int ASprite::Load(const wstring& _RelativePath)
{
	AssetFile file(_RelativePath, false);
	wstring name;
	Ptr<ATexture> Atlas;
	Vec2 LeftTop, Slice, Offset, BackgroundSize;
	if (!file.Header(*this, name) || !file.Reference(Atlas)
		|| !file.Value(LeftTop) || !file.Value(Slice)
		|| !file.Value(Offset) || !file.Value(BackgroundSize) || !file.Finish())
		return E_FAIL;

	m_Atlas = Atlas;
	m_LeftTop = LeftTop;
	m_Slice = Slice;
	m_Offset = Offset;
	m_BackgroundSize = BackgroundSize;
	file.RestoreGUID(*this);
	SetName(name);
	SetPath(_RelativePath);
	return S_OK;
}

멤버에 바로 읽지 않고 **지역 변수에 먼저 읽습니다.** 중간에 실패했을 때 객체가 반만 바뀐 상태로 남지 않게 하기 위해서입니다.

`Finish()`는 읽기 모드에서 남은 바이트가 0인지 확인합니다. 데이터가 남았다면 저장 형식과 읽는 코드가 다르다는 뜻입니다.

#### 6-6. GUID를 다시 포인터로 바꾸기

Ptr<Asset> asset = AssetMgr::GetInst()->FindByGUID(id);
T* typed = dynamic_cast<T*>(asset.Get());
if (!typed)
	return false;
_Asset = typed;
return true;

저장된 GUID로 이미 불러온 에셋을 찾아 포인터에 연결합니다. `dynamic_cast`로 타입까지 확인하므로 텍스처 자리에 메시가 들어가는 일도 막습니다.

저장할 때는 **포인터 → GUID**, 불러올 때는 **GUID → 포인터**로 바꾸는 것이 이번 작업의 핵심입니다.

#### 6-7. 두 가지 방법으로 검색

map<GUID, Asset*, GUIDLess> m_mapGUID;
map<wstring, Ptr<Asset>, PathLess> m_Asset[(UINT)ASSET_TYPE::END];

- **경로 검색:** 사람이 코드에서 `FIND(ASprite, L"\\Sprite\\Missile.sprite")`처럼 쓸 때
- **GUID 검색:** 파일에 저장된 참조를 연결할 때

`m_Asset`이 `Ptr`로 에셋을 소유하고, `m_mapGUID`는 검색용이라 일반 포인터만 갖습니다. `GUID`는 크기 비교 연산자가 없어서 `map`의 키로 쓰려고 `memcmp`로 비교하는 `GUIDLess`를 만들었습니다.

`FindAsset()`은 예전 이름도 처리합니다. 그래서 `FIND(AMesh, L"RectMesh")` 같은 기존 코드는 고치지 않아도 됩니다.

### 7. 기존 에셋을 파일로 옮긴 순서

1. 기존 생성 코드의 키를 경로 형식으로 바꿉니다.
2. 에셋을 만든 뒤 `SaveEngineAssets()`를 한 번 실행합니다.
3. 파일과 `.meta`가 생겼는지 확인합니다.
4. 생성 코드를 지웁니다.
5. 파일만으로 렌더링되는지 확인합니다.

#### 겪은 문제 1: 아무것도 렌더링되지 않음

저장하기 전에 생성 코드부터 지웠습니다. 불러올 파일이 없어 `FIND`가 모두 `nullptr`를 반환했고, `Object::IsRender()`가 메시와 재질이 없는 오브젝트를 건너뛰어 오류 없이 화면만 비었습니다.

#### 겪은 문제 2: 오브젝트 하나가 마젠타로 나옴

`Std2DMtrl`의 텍스처는 재질 생성 코드가 아니라 `LevelMgr`에서 나중에 넣고 있었습니다. 그래서 텍스처 없는 상태로 저장됐고, 셰이더가 텍스처가 없을 때의 색인 마젠타를 출력했습니다.

Player가 정상으로 나온 이유는 스프라이트가 텍스처를 갖고 있고, 그릴 때마다 재질에 넣어 주기 때문입니다.

텍스처를 넣은 뒤 다시 저장해서 해결했습니다.

Ptr<AMaterial> pMtrl = FIND(AMaterial, L"Std2DMtrl");
pMtrl->SetTexture(TEX_PARAM::TEX_0, LOAD(ATexture, L"\\Texture\\link.png"));
pMtrl->Save(L"\\Material\\Std2DMtrl.mtrl");

저장은 **그 순간의 상태**를 기록합니다. 저장한 뒤에 바꾼 값은 다시 저장해야 파일에 들어갑니다.

### 8. 좋아진 점

1. **코드와 데이터가 분리됩니다.** 에셋을 추가하거나 값을 바꿀 때 엔진 코드를 고칠 필요가 줄어듭니다.
2. **수정한 값을 보존할 수 있습니다.** 에디터에서 바꾼 값을 `Save()`로 남길 수 있는 기반이 생겼습니다.
3. **파일을 옮겨도 에셋끼리의 참조가 유지됩니다.** `.meta`와 함께 옮기면 GUID가 그대로이기 때문입니다.
4. **같은 에셋을 공유합니다.** 스프라이트 여러 개가 같은 텍스처 GUID를 저장하고, 불러올 때 하나의 텍스처 객체에 연결됩니다.
5. **잘못된 파일을 걸러 냅니다.** 형식, 종류, GUID, 파일 크기를 확인하고 실패한 에셋은 Content 창에 `[Failed]`로 표시합니다.
6. **레벨 저장으로 확장할 수 있습니다.** `ALevel`에도 오브젝트와 컴포넌트를 저장하는 코드가 있습니다. 다만 현재 `LevelMgr`는 아직 코드로 레벨을 만들고 있습니다.

### 9. 주의할 점

- **`.meta`도 함께 옮기고 커밋해야 합니다.** 특히 `png` 같은 파일은 `.meta`에만 GUID가 있습니다. 잃어버리면 새 GUID가 생겨 기존 참조가 끊어집니다.
- **파일을 복사할 때 `.meta`까지 복사하면 GUID가 겹칩니다.** 이 경우 나중에 불러오는 쪽이 실패합니다. 직접 만든 형식은 파일 안에도 GUID가 있어서 `.meta`를 빼고 복사해도 겹칩니다.
- **코드에서 경로로 찾는 부분은 GUID가 지켜 주지 않습니다.** 파일을 옮기면 `FIND(..., L"경로")`는 직접 고쳐야 합니다.
- **저장하는 멤버의 순서나 구조체를 바꾸면 기존 파일을 읽지 못할 수 있습니다.** 값을 바이너리 그대로 저장하기 때문입니다. 이때는 형식 버전을 올리고 이전 버전을 읽는 코드를 남겨야 합니다.

### 10. 정리

> 포인터는 이번 실행에서만 유효하므로 파일에는 GUID를 저장하고, 불러올 때 GUID로 에셋을 찾아 다시 포인터로 연결한다.

이번 변경으로 에셋은 **실행할 때마다 코드가 만드는 임시 객체**에서 **파일로 보관되고 고유한 신분을 가진 데이터**로 바뀌었습니다.