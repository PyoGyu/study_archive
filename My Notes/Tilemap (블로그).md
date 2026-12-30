# [DirectX 11] 구조화 버퍼로 2D 타일맵 구현하기

타일마다 오브젝트를 만들지 않고, **사각형 하나와 드로우콜 한 번**으로 타일맵 전체를 그려본다.

## 1. 캐릭터 스프라이트와 무엇이 다른가

캐릭터 스프라이트를 그릴 때는 다음 두 가지를 GPU에 넘겼다.

- 아틀라스 텍스처: SRV를 통해 `t0` 레지스터에 바인딩
- 아틀라스에서 잘라 쓸 영역(`LeftTop`, `Slice`, `Offset`): 상수 버퍼를 통해 `b1` 레지스터에 바인딩

타일맵도 아틀라스의 일부를 잘라 그린다는 점은 같다. 차이는 **데이터의 개수**다. 캐릭터는 `LeftTop`/`Slice`가 한 쌍이면 되지만, 타일맵은 타일 수만큼 필요하고 그 수가 맵마다 다르다.

상수 버퍼는 이런 데이터에 잘 맞지 않는다.

- **크기 제한**: 셰이더에서 상수 버퍼 하나로 접근할 수 있는 크기는 최대 64KB(16바이트 상수 4096개)다.
- **고정 길이**: HLSL의 `cbuffer` 안에 선언하는 배열은 길이가 컴파일 시점에 정해져야 한다.

## 2. 구조화 버퍼(Structured Buffer)

### 이전에는 텍스처에 데이터를 담았다

구조화 버퍼가 없던 시절에는 텍스처를 데이터 저장소처럼 쓰기도 했다. 색상 대신 원하는 값을 픽셀에 기록하고, 셰이더에서 읽어 해석하는 방식이다.

이 방식은 데이터를 픽셀 포맷에 맞춰야 해서 번거롭다. 텍셀 하나는 최대 16바이트(`R32G32B32A32_FLOAT`)이므로, 예를 들어 20바이트 구조체는 텍셀 두 개(32바이트)에 나눠 담아야 하고 12바이트가 낭비된다. 어느 채널이 어떤 값인지도 직접 관리해야 한다.

### 구조화 버퍼는 구조체 배열이다

구조화 버퍼는 DirectX 11(Shader Model 5.0)에서 도입된 **GPU 버퍼 리소스의 한 종류**다. 픽셀 포맷 대신 내가 정의한 구조체를 원소로 가지는 배열이라고 생각하면 된다.

| | 상수 버퍼 | 구조화 버퍼 |
|---|---|---|
| 레지스터 | `b#` | `t#` (SRV로 읽을 때) |
| 크기 | 최대 64KB | 훨씬 큰 데이터 가능 |
| 배열 길이 | 셰이더에 고정 | 버퍼를 만들 때 결정 |
| 배열 원소 | 16바이트 경계에 맞춰 정렬 | 구조체 크기대로 배치 (4의 배수, 최대 2048바이트) |
| 어울리는 데이터 | 드로우콜 동안 모두가 공유하는 작은 값 | 인덱스로 골라 읽는 많은 값 |

이 프로젝트에서는 `t0`~`t7`을 재질의 텍스처가 쓰고 있으므로, 구조화 버퍼는 `t8`에 바인딩한다.

## 3. 전체 흐름

**CPU**

1. 아틀라스에서 타일별 영역을 스프라이트로 등록한다.
2. 타일맵의 각 칸에 스프라이트를 지정한다.
3. 매 프레임 각 칸의 영역을 UV로 바꿔 구조화 버퍼에 올린다.
4. 필요한 리소스를 바인딩하고 사각형 하나를 그린다.

**GPU**

1. UV로 현재 픽셀이 몇 번째 타일인지 계산한다.
2. 구조화 버퍼에서 그 타일의 정보를 읽는다.
3. 읽은 정보로 아틀라스를 샘플링한다.

## 4. 에셋 준비

> 예제 코드는 직접 만든 엔진 구조를 사용한다.
> - `Ptr<T>`: 참조 카운트 방식의 스마트 포인터
> - `AddAsset(이름, 에셋)`: 에셋 매니저에 이름을 붙여 등록
> - `FIND(타입, 이름)`: 등록한 에셋을 이름으로 검색
> - `AGraphicShader`: 정점/픽셀 셰이더와 렌더링 상태를 묶은 클래스
> - `AMaterial`(재질): 셰이더와, 그 셰이더에 넘길 텍스처·상수를 묶은 클래스

### 셰이더와 재질

```cpp
// tilemap.fx의 두 함수를 정점/픽셀 셰이더로 컴파일해 등록
pShader = new AGraphicShader;
pShader->CreateVertexShader(L"\\Shader\\tilemap.fx", "VS_TileMap");
pShader->CreatePixelShader(L"\\Shader\\tilemap.fx", "PS_TileMap");
pShader->SetRSType(RS_TYPE::CULL_NONE);
AddAsset(L"TileMapShader", pShader.Get());

// 위 셰이더를 사용하는 타일맵 전용 재질 등록
pMtrl = new AMaterial;
pMtrl->SetShader(FIND(AGraphicShader, L"TileMapShader"));
pMtrl->SetDomain(RENDER_DOMAIN::DOMAIN_MASK);
AddAsset(L"TileMapMtrl", pMtrl.Get());
```

### 아틀라스를 스프라이트로 나누기

이미지를 실제로 잘라 저장하지는 않는다. 스프라이트는 아틀라스의 **어디서부터(`LeftTop`) 얼마만큼(`Slice`)** 쓸지를 픽셀 단위로 기록할 뿐이고, 렌더링할 때 셰이더가 그 영역을 샘플링한다.

```cpp
// i번째 타일이 아틀라스의 몇 행 몇 열에 있는지 구해 영역을 기록
UINT iCol = i % iTileCols;
UINT iRow = i / iTileCols;

pSprite->SetAtlas(pTileTex);
pSprite->SetLeftTop(Vec2(iCol * vTileSlice.x, iRow * vTileSlice.y));
pSprite->SetSlice(vTileSlice);    // (64, 64)
```

## 5. 타일맵 오브젝트 만들기

```cpp
Ptr<Object> pTileMap = new Object;
pTileMap->SetName(L"TileMap");
pTileMap->AddComponent(new CTransform);
pTileMap->AddComponent(new CTileRender);

Ptr<CTileRender> pTileRender = pTileMap->GetComponent<CTileRender>();
pTileRender->SetTileCount(4, 4);               // 4열 4행
pTileRender->SetTileSize(Vec2(64.f, 64.f));    // 타일 한 칸의 크기
```

### 구조화 버퍼 생성

타일 하나의 데이터는 `Vec2` 두 개, 즉 16바이트다.

```cpp
struct tTileData
{
    Vec2 vLeftTopUV;    // 8바이트
    Vec2 vSliceUV;      // 8바이트
};
```

`CTileRender`는 생성자에서 1×1 크기로 버퍼를 만들어 두고, `SetTileCount()`로 **전체 타일 개수**가 바뀌면 새 버퍼를 만들어 교체한다. 기존 버퍼는 `ComPtr`이 해제한다.

```cpp
// 16바이트 × 16개 = 256바이트
m_TileBuffer->Create(sizeof(tTileData), iTileCount);
```

`Create()`는 버퍼와, 그 버퍼를 `t` 레지스터에 바인딩하기 위한 SRV(Shader Resource View)를 함께 만든다. 핵심 설정은 다음과 같다.

```cpp
// 버퍼
Desc.ByteWidth           = _ElementSize * _ElementCount;
Desc.BindFlags           = D3D11_BIND_SHADER_RESOURCE;             // SRV로 사용
Desc.MiscFlags           = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;  // 구조화 버퍼
Desc.StructureByteStride = _ElementSize;                           // 원소 하나의 크기

// SRV
SRVDesc.Format             = DXGI_FORMAT_UNKNOWN;    // 픽셀 포맷을 쓰지 않음
SRVDesc.ViewDimension      = D3D11_SRV_DIMENSION_BUFFER;
SRVDesc.Buffer.NumElements = _ElementCount;
```

### 크기 조절과 스프라이트 지정

타일 수만큼 사각형을 만드는 것이 아니라, 사각형 하나를 타일맵 전체 크기로 늘린다.

```cpp
vScale.x = m_ColCount * m_TileSize.x;    // 4 × 64 = 256
vScale.y = m_RowCount * m_TileSize.y;    // 4 × 64 = 256
```

그다음 칸마다 스프라이트를 지정한다. 2차원 좌표는 `행 × 열 개수 + 열`로 1차원 배열의 인덱스가 된다. 지금은 모든 칸을 첫 번째 타일(`TileSprite_0`)로 채웠다.

```cpp
pTileRender->SetTileSprite(j, i, pTileSprite);    // (열, 행, 스프라이트)
// 내부: m_vecTileSprite[_Row * m_ColCount + _Col] = _Sprite;
```

## 6. CPU: 데이터 전달과 그리기

`CTileRender::Render()`에서 매 프레임 하는 일이다.

**① 픽셀 좌표를 UV로 정규화한다.** 픽셀 좌표를 아틀라스의 너비와 높이로 나눠 0~1 범위로 바꾼다.

```cpp
vTexel = Vec2(1.f / pAtlas->GetWidth(), 1.f / pAtlas->GetHeight());

data.vLeftTopUV = pSprite->GetLeftTop() * vTexel;
data.vSliceUV   = pSprite->GetSlice() * vTexel;
```

**② 열과 행의 개수를 재질에 저장한다.** 이 값은 나중에 재질을 바인딩할 때 상수 버퍼(`b1`)로 전송된다.

```cpp
GetMtrl()->SetScalarParam(SCALAR_PARAM::INT_0, &iColCount);
GetMtrl()->SetScalarParam(SCALAR_PARAM::INT_1, &iRowCount);
```

**③ 타일 데이터를 올리고, 바인딩하고, 그린다.**

```cpp
m_TileBuffer->SetData(m_vecTileData.data(), (UINT)m_vecTileData.size());
m_TileBuffer->Binding(8);
RenderSprite(pAtlasSprite);
m_TileBuffer->Clear(8);
```

- `SetData()`: `UpdateSubresource`로 타일 데이터를 구조화 버퍼에 복사한다.
- `Binding(8)`: 버퍼의 SRV를 `t8`에 연결한다. 데이터를 복사하는 것이 아니라, 셰이더가 어떤 버퍼를 읽을지 알려주는 것이다.
- `RenderSprite()`: 나머지 리소스를 바인딩하고 `DrawIndexed`를 호출한다.
- `Clear(8)`: 그리기 명령을 내린 뒤 `t8`의 연결을 해제한다. 버퍼의 데이터가 지워지는 것은 아니다.

`RenderSprite()`가 바인딩하는 것은 다음과 같다.

| 대상 | 위치 |
|---|---|
| 월드·뷰·투영 행렬 | `b0` |
| 재질 상수 (열·행 개수 포함) | `b1` |
| 아틀라스 텍스처 | `t0` |
| 정점/픽셀 셰이더 | 각 셰이더 단계 |
| 정점·인덱스 버퍼 | 입력 조립기(IA) |

## 7. GPU: 픽셀마다 타일 찾기

### 정점 셰이더: UV 범위 늘리기

```hlsl
output.vUV = _in.vUV * float2(MAX_COL, MAX_ROW);    // 0~1 → 0~4
```

정점 네 개의 UV만 늘려 두면, 래스터라이저가 그 사이 픽셀의 UV를 **보간**해 픽셀 셰이더에 넘겨준다. 원래 UV가 (0.6, 0.3)인 픽셀은 (2.4, 1.2)를 받는다.

### 픽셀 셰이더: 타일 번호와 타일 안의 위치

```hlsl
int COL = floor(_in.vUV.x);       // 2
int ROW = floor(_in.vUV.y);       // 1
float2 vRatio = frac(_in.vUV);    // (0.4, 0.2)
int idx = MAX_COL * ROW + COL;    // 4 × 1 + 2 = 6
```

- **정수부**(`floor`)는 몇 열 몇 행의 타일인지를 나타낸다. 행에 열 개수를 곱하고 열을 더하면 버퍼의 인덱스가 된다.
- **소수부**(`frac`)는 그 타일 안에서의 상대 위치를 나타낸다. (0.4, 0.2)는 타일의 왼쪽에서 40%, 위에서 20% 지점이다.

### 아틀라스 샘플링

```hlsl
StructuredBuffer<SpriteInfo> m_SpriteInfoBuffer : register(t8);

float2 vUV = m_SpriteInfoBuffer[idx].vLeftTopUV
           + m_SpriteInfoBuffer[idx].vSliceUV * vRatio;

vColor = g_tex_0.SampleLevel(g_Sam_1, vUV, 0.f);
```

타일의 시작점에 `타일 크기 × 타일 안의 상대 위치`를 더하면 최종 UV가 나온다.

`Sample` 대신 `SampleLevel`로 밉 레벨을 0에 고정한 이유도 있다. `frac` 때문에 타일 경계에서 UV가 갑자기 튀는데, `Sample`은 이웃 픽셀과의 UV 차이로 밉 레벨을 고르기 때문에 밉맵이 있는 텍스처라면 경계에 선이 보일 수 있다.

## 8. 정리

- 상수 버퍼는 작고 고정된 데이터에, 구조화 버퍼는 많고 개수가 변하는 데이터에 어울린다.
- 타일이 몇 개든 사각형 하나, 드로우콜 한 번으로 그린다.
- 늘린 UV의 **정수부는 타일 번호**, **소수부는 타일 안의 위치**다.

현재 구현의 한계도 있다.

- 아틀라스를 `t0` 하나만 바인딩하므로, 한 타일맵의 타일은 모두 같은 아틀라스를 써야 한다.
- 타일이 바뀌지 않아도 매 프레임 버퍼를 갱신한다. 변경됐을 때만 갱신하도록 개선할 수 있다.
