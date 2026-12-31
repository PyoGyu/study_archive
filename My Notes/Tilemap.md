2D Sprite로 화면을 채우는 Tilemap 구현하는 방법

기본적으로 화면을 Sprite로 채우기 때문에 이전에 캐릭터 sprite를 만들었을때 처럼 Texture를 constBuffer를 통해 GPU 레지스터(VROM)에 넘겨 보간한뒤 (float2)LeftTop, (float2)Slice과 offset으로 texture에서 원하는 부붐나 sprite로 렌더링하는 방식과 비슷한데, 이제 문제가 상수버퍼(크기가 제한적임 4000byte 쯤 이였던거 같은데)를 이용해 gpu로 데이터를 보낼 때 크기가 너무 크거나 가변적으면 레지스터로는 gpu에 넘길 수 없다 . 
그래서 예전(directx9 이전)에는 gpu로 데이터(타입맵 제작에 사용할 각 타일의 lt나 slice나 등 정보)를 보낼 때 texture 정보처럼 컬러나 픽셀 데이터 저장할 메모리에 원하는 정보를 작성하여 gpu에서 읽어와 사용하는 방식을 사용했다고 한다. 상수버퍼로 받는것보다는 조금 느림(텍스처도 상수버퍼로 받지 않나?) 심지어 texture 정보는 16바이트 고정이라 패딩까지 일어나 내가 원하는 정보보다 메모리가 추가로 사용됨. 데이터가 클수록 추가 메모리도 커짐
그래서 속도나 패딩의 문제를 개선한 구조화버퍼라는 문법? 기술? 아키텍처? 가 등장했다고 한다. 이게 뭐냐면 내가 원하는 데이터를 픽셀 포맷에 구애받지 않고 텍스처 레지스터로 바인딩 할 수 있다. (상수버퍼에서 t_0 ~t_7레지스터를 사용해 t_8에 가져올거)

그래서 이 구조화 버퍼를 구현해볼거다. 
이 구조화버퍼를 프로젝트에 추가하는 이유는 내가 원하는 스프라이트들을 사용해가면서 타일맵을 저장하기 위해선 타일마다 다른 스프라이트 정보를 구조화 버퍼로 gpu에 넘기고, 픽셀 셰이더가 자기 위치의 타일 정보를 꺼내 그리기 위함이다. 

흐름
원하는 타일들이 그려진 아틀라스를 타일 크기 (예시)64x64로 잘라 타일들을 각 sprite로 준비 -> 셰이더와 material에 등록 
levelMgr에 원하는 크기의 타일맵을 생성 -> 칸마다 원하는 스프라이트 지정

셰이더에서 uv로 몇번째 타일인지 계산 -> 버퍼에서 해당 타일이 사용할 정보 읽기 -> 그 정보로 아틀라스 샘플링
ㄴ> 조금 더 흐름은 간단하게 수정

먼저 타일맵에 사용할 셰이더를 생성해주고
```cpp
pShader = new AGraphicShader;
pShader->CreateVertexShader(L"\\Shader\\tilemap.fx", "VS_TileMap");
pShader->CreatePixelShader(L"\\Shader\\tilemap.fx", "PS_TileMap");
pShader->SetRSType(RS_TYPE::CULL_NONE);
AddAsset(L"TileMapShader", pShader.Get());
```

타일이 저장된 아틀라스를 스프라이트로 자를건데, 실제로 잘라서 저장하는게 아니고 gpu에서 texture의 픽셀을 복사해와서 렌더링해주는 방식으로 타일을 만들거기 때문에 아틀라스의 어디서부터(topleft) 얼마만큼(slice) 쓸지만 픽셀 단위로 기록해준다. 

material에 방금 만들었던 셰이더를 등록해준다. 
```cpp
pMtrl->SetShader(FIND(AGraphicShader, L"TileMapShader"));
AddAsset(L"TileMapMtrl", pMtrl.Get());
```
근데 이코드는 체계화 된 상태의 코드라 다른 사람이 봤을때 못알아보지않나?

이후 Level에 타일맵 오브젝트를 생성한 뒤 타일맵에 사용할 컴포넌트들을 생성해준다. 
```cpp
Ptr<Object> pTileMap = new Object;
pTileMap->SetName(L"TileMap");
pTileMap->AddComponent(new CTransform);
pTileMap->AddComponent(new CTileRender);
```
우선 1x1로 구조화 버퍼를 만든다. 

그러면 구조화버퍼 클래스에서 사용할 새 버퍼와 버퍼를 t레지스터에 바인딩 할 view까지 같이  생성해준다. 디테일 하게는 멤버함수로 버퍼를 설정(픽셀 포맷 사용 x, t 레지스터용 등 Desc에서 설정)한 뒤 생성해주지만 생략

이제 내가 사용할 타일 크기에 맞게 (타일을 가로로 4칸 세로로 4칸 사용할거면 총 16개의 타일) 행열에 맞게 create()함수로 기존버퍼를 해제하고(스마트 포인터가 해줌) 새 버퍼를 만들어 교체한다. 근데 데이터 의 크기가 레프트 탑, 슬라이스 가 vec2를 두개 저장하는 구조체이기 때문에 16바이트이고 때문에 16바이트 크기 데이터 16개 크기의 버퍼가 생성되는거다.
```cpp
m_TileBuffer->Create(sizeof(tTileData), iTileCount);
// 타일 버퍼의 버퍼 재생성 함수 호출 
```

컴포넌트에서 컴포넌트를 가지고 있는 오브젝트 Getowner로 해당 타일의 실제 크기를 행과 열에 맞게 키워준다. 사각형이 여러개 만들어지는게 아니고 사각형(타일맵) 전체 크기로 늘어난다. 
```cpp
vScale.x = m_ColCount * m_TileSize.x;   // 4 × 64 = 256
vScale.y = m_RowCount * m_TileSize.y;   // 4 × 64 = 256
```

현재는 초기화를 
```cpp
pTileRender->SetTileSprite(j, i, pTileSprite);
// 내부: m_vecTileSprite[_Row * m_ColCount + _Col] = _Sprite;
```
해당 코드로 진행하는데 16칸(전체칸) 모두 TileSprite_0 첫번째 타일 스프라이트로 초기화되어 있음. 

이제 타일렌더 컴포넌트에서 매프레임 스프라이트 정보를 uv로 변환할건데, 아틀라스를 자르면서 나왔던 스프라이트의 픽셀 좌표를 0~1로 바꿔준다. (보간하는거 그냥 아틀라스의 넓이 높이를 각 나눠서 아틀라스 기준 비율을 구한는거다.)

보간까지 완료 했으면 GPU로 데이터를 전달할건데, fx(셰이더)에서 원하는 타일을 원하는 위치에 렌더링 하기 위해 필요한 데이터 중 행과 열은 Marterial이 가지고 있는 상수버퍼를 사용해서 INT_0, INT_1번에 저장하여 나중에 바인딩 될 떄 상수버퍼로 전송된다. 

다음에 `Binding(UINT _RegisterNum)` 함수에 8을 인자로 넣어 t8번 레지스터에 SRV(버퍼를 가리키는 리소스 뷰)를 연결(바인딩)해 셰이더가 그 버퍼의 데이터를 읽을 수 있게한다. 실제 데이터는 GPU 버퍼에 그대로 있고, 셰이더가 실행될 때 뷰를 통해 읽어간다. 

이제 렌더컴포넌트에서 바인딩 함수를 호출하면 Transform()의 월드, 뷰, 투영 행렬, 재질의 아틀라스, 아틀라스의 t0 행열정보, b1 셰이더, mesh의 정점.인덱스 버퍼를 연결한다. 바인딩을 했으면 타일버퍼에서 clear함수로 t8 레지스터를 비운다. 

여기까지가 CPU에서 일어난 작업이고 이제 GPU에서 상수버퍼로 받은 행과 열 크기를 uv에 곱해주어 uv범위를 맞는 사이즈로 키운다. 해당 코드에서는 0~1에서 0~4로 커진거 따라서 기존 uv좌표가 0.6, 0.3이던 픽셀은 2.4, 1.2다 들어온다. 

그러게 새로 구한 uv좌표의 소수점을 때면 2, 1 로 열과 행을 알 수 있다. 그렇게 구한 행과 열에 상수버퍼로 받은 열을 곱하고 더하면 해당 좌표가 몇 번째 타일인지 알 수 있다(인덱스). 
```cpp
int COL = floor(_in.vUV.x);       // 2
int ROW = floor(_in.vUV.y);       // 1
float2 vRatio = frac(_in.vUV);    // (0.4, 0.2)
int idx = MAX_COL * ROW + COL;    // 4 × 1 + 2 = 6
```
이제 인덱스를 알았으니 구조화버퍼에서 해당 인덱스의 정보를 읽어오면 lefttop과 slice를 알 수 있고 letftop은 그대로 사용하고 slice는 전에 uv 좌표에서 소수점을 버린 값을 곱해 아틀라스의 최종 uv를 구할 수 있다. 
```cpp
float2 vUV = m_SpriteInfoBuffer[idx].vLeftTopUV
           + m_SpriteInfoBuffer[idx].vSliceUV * vRatio;
```

]
이제 아틀라스 샘플링만 해주면, 사각형 하나로 원하는 스프라이트가 16칸 그려진다. 






- 4096은 바이트가 아니라 16바이트짜리 상수의 개수입니다. 그래서 셰이더가 상수 버퍼 하나에서 접근할 수 있는 크기는 4096 × 16 = 64KB입니다. -> 16바이트 계수가 무슨 말이야? 그리고 상수버퍼는 64kb를 넘을 수 없는거지

- 아니요. 텍스처는 SRV를 통해 t 레지스터에, 상수 버퍼는 b 레지스터에 바인딩됩니다. AMaterial::Binding()이 둘을 한 번에 처리해서 헷갈리기 쉽습니다. t0~t7도 상수 버퍼가 아니라 재질의 텍스처가 쓰는 자리입니다. -> 내 기억에 텍스쳐로 받는게 상수버퍼보다 느리다고 기억하는데 상수버퍼가 아니고 재질로 넘겨받는것보다 느린건가? 재질이랑 상수버퍼랑 차이 알려줘 
