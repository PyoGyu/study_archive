# CLAUDE.md

DirectX 11 + Win32(C++20)로 만드는 학습용 게임 엔진.


- 사용자가 요청한 사항만 적용한다.
- 시뮬레이션을 진행하지 않는다. 디버깅과 테스트는 사용자가 직접 수행한다.

## 탐색 규칙

- 다른 기본 라이브러리 같은 파일은 굳이 들어가서 토큰 낭비하지 말고 `Client/` 안에 직접 만든 파일들만 탐색할 것.
- `Client/` 안에서도 `SimpleMath.h`·`.inl`은 외부 라이브러리이므로 읽지 않는다.

## 빌드

- `MSBuild.exe DirectX.slnx /p:Configuration=Debug /p:Platform=x64` (x64만 사용)
- Claude Code 셸에서 `ShaderCopy.bat`을 찾을 수 없다는 오류가 나면, 같은 명령에서 먼저 `Remove-Item Env:NoDefaultCurrentDirectoryInExePath`를 실행한다.
- 셰이더는 `Client/*.fx`만 수정한다. `OutputFile/Content/Shader/`는 빌드할 때 덮어써지는 복사본이다.
- `struct.h`의 상수버퍼 구조체와 `value.fx`의 cbuffer는 필드 순서와 크기가 같아야 한다. 한쪽을 바꾸면 다른 쪽도 바꾼다.

## 코딩 컨벤션

- 접두사: 에셋 `A`, 컴포넌트·스크립트 `C`, 구조체 `t`. 멤버 `m_`, 매개변수 `_Name`, 전역 `g_`, 벡터 `v`, 포인터 `p`.
- `Entity` 파생 객체는 `Ptr<T>`, D3D COM 객체는 `ComPtr<T>`로 관리한다.
- `.cpp` 첫 줄은 `#include "pch.h"`. 새 파일은 `Client.vcxproj`와 `.filters`에도 등록한다.
- 주석은 한국어, 중괄호는 다음 줄, 들여쓰기는 탭.
- `TRNASFORM`, `GetDelataTime`처럼 오타가 있는 기존 이름은 요청 없이 고치지 않는다.

