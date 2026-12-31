#include "pch.h"
// Client.cpp : 애플리케이션에 대한 진입점을 정의합니다.
//

#include "framework.h"
#include "Client.h"
#include "Engine.h"
#include "Device.h"
#include "Entity.h"
#include "ImGuiMgr.h"

// 1. 미사일 스크립트 생성
// - 오브젝트를 y 축 + 방향으로 일정 속도로 이동시키는 스크립트

// 2. playerscript 에 기능 추가 
// - space 키가 눌리면 Player 본인 위치 살짝 위쪽에다가 오브젝트를 생성
// - 이때 생성되는 오브젝트가 미사일 스크립트를 가지게 해서 위로 발사되도록 할것




// 전역 변수:
HINSTANCE hInst;                                // 현재 인스턴스입니다.

// 이 코드 모듈에 포함된 함수의 선언을 전달합니다:
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

// ImGui Win32 백엔드의 메세지 처리 함수 (헤더에는 선언이 막혀있어서 직접 선언한다)
extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);



// 메인 함수
int APIENTRY wWinMain(_In_ HINSTANCE    hInstance,      // 프로세스 핸들
                     _In_opt_ HINSTANCE hPrevInstance,  // 이전 프로세스 핸들
                     _In_ LPWSTR        lpCmdLine,      // cmd 창으로 명령어랑 같이 실행할 경우 입력되는 문자열
                     _In_ int           nCmdShow)       // 1(true) 입력으로 들어옴
{
    Ptr<Entity> pEntity = new Entity;
    Ptr<Entity> pEntity1 = pEntity;

    hInst = hInstance; // 인스턴스 핸들을 전역 변수에 저장합니다.

    // 생성시킬 윈도우의 설정값 세팅 (윈도우 생성할때 구성정보 등록)
    WNDCLASSEXW wcex = {};
    wcex.cbSize = sizeof(WNDCLASSEX);
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_CLIENT));
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = nullptr; // MAKEINTRESOURCEW(IDC_CLIENT);
    wcex.lpszClassName = L"Test";
    wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    // 설정 등록
    RegisterClassExW(&wcex);

   
    // 윈도우 생성
    // 문자열로 윈도우 구성정보 탐색 및 사용, 윈도우 생성
    //                      (윈도우 정보 키값, 창 이름
    // Borderless : 타이틀바(WS_CAPTION) 없이, 크기 조절과 최소화/최대화 기능만 남긴다
    HWND hWnd = CreateWindowW(L"Test", L"Game",
        WS_POPUP | WS_THICKFRAME | WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX,
        0, 0, 0, 0, nullptr, nullptr, hInstance, nullptr);

    // 윈도우가 안 만들어졌으면, 바로 프로세스 종료
    if (!hWnd)
    {
        return false; // 메인 함수 false
    }

    // hWnd에 해당하는(윈도우 아이디) 창을 켜달라, (nCmdShow == 1 그냥 켠다는 의미, 만약 값이 0(flase)면 창이 안 보임)
    ShowWindow(hWnd, true); // ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    // Engine 객체 초기화
    if (FAILED(Engine::GetInst()->Init(hWnd, 1600, 900)))
    {
        return 0;
    }

    // 메세지 루프
    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_CLIENT));

    MSG msg;

    // 기본 메시지 루프입니다:
    // GetMessage
    // 메세지 큐에, 사건(이벤트) 에 해당하는 메세지 정보가 쌓이고
    // GetMessage 함수는 메세지 큐에 쌓인 메세지를 선입선출로 꺼내옴
    // 만약에 메세지 큐에 메세지가 없으면, 대기 
    // true 꺼내온 메세지가  WM_Quit이 아니다.
    // false 꺼내온 메세지가 WM_Quit 이다. 

    // PeekMessage
    // 메세지 큐에, 사건(이벤트) 에 해당하는 메세지 정보가 쌓이고
    // PeekMessage 함수는 메세지 큐에 쌓인 메세지를 확인한다.
    // 만약에 메세지 큐에 메세지가 없어도 함수가 종료된다. 
    // true 메세지가 있었다. / false 메세지가 없었다.

    while (1)
    {
        // 꺼내온 메세지가 있다. 
        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            // 메세지가 WM_Quit 이면 반복문 종료 ==> 프로그램 종료
            if (msg.message == WM_QUIT)
                break;

            // 메세지를 처리한다.
            if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
            {
                TranslateMessage(&msg); // 메세지 분석
                DispatchMessage(&msg);  // 메세지 처리
            }
        }
        // 메세지 큐에 메세지가 비어있다. 
        else
        {
            // 게임 실행
            Engine::GetInst()->Progress();
        }        
    }

    return (int) msg.wParam;
}

//
//  함수: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  용도: 주 창의 메시지를 처리합니다.
//
//  WM_COMMAND  - 애플리케이션 메뉴를 처리합니다.
//  WM_PAINT    - 주 창을 그립니다.
//  WM_DESTROY  - 종료 메시지를 게시하고 반환합니다.
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    // ImGui 가 메세지를 먼저 확인하고, 직접 처리한 메세지라면 여기서 종료한다
    if (ImGui_ImplWin32_WndProcHandler(hWnd, message, wParam, lParam))
        return true;

    switch (message)
    {
    case WM_NCCALCSIZE:
        // 윈도우 전체를 클라이언트 영역으로 사용해서 기본 테두리를 없앤다
        return 0;
    case WM_GETMINMAXINFO:
    {
        // 최대화했을 때 작업표시줄을 가리지 않게, 모니터의 작업 영역만큼만 커지게 한다
        MONITORINFO info = {};
        info.cbSize = sizeof(MONITORINFO);
        if (!GetMonitorInfo(MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST), &info))
            return DefWindowProc(hWnd, message, wParam, lParam);

        MINMAXINFO* pInfo = (MINMAXINFO*)lParam;
        pInfo->ptMaxPosition.x = info.rcWork.left - info.rcMonitor.left;
        pInfo->ptMaxPosition.y = info.rcWork.top - info.rcMonitor.top;
        pInfo->ptMaxSize.x = info.rcWork.right - info.rcWork.left;
        pInfo->ptMaxSize.y = info.rcWork.bottom - info.rcWork.top;
    }
        break;
    case WM_NCHITTEST:
    {
        // 기본 테두리와 타이틀바가 없으므로, 마우스 위치가 어떤 역할인지 직접 알려준다
        POINT pt = { (short)LOWORD(lParam), (short)HIWORD(lParam) };
        ScreenToClient(hWnd, &pt);

        RECT rt = {};
        GetClientRect(hWnd, &rt);

        // 가장자리 : 크기 조절
        if (!IsZoomed(hWnd))
        {
            const int Border = 5;
            const bool bLeft = pt.x < Border;
            const bool bRight = pt.x >= rt.right - Border;

            if (pt.y < Border)
                return bLeft ? HTTOPLEFT : (bRight ? HTTOPRIGHT : HTTOP);
            if (pt.y >= rt.bottom - Border)
                return bLeft ? HTBOTTOMLEFT : (bRight ? HTBOTTOMRIGHT : HTBOTTOM);
            if (bLeft)
                return HTLEFT;
            if (bRight)
                return HTRIGHT;
        }

        // ImGui 타이틀바 : 윈도우 이동, 더블클릭 최대화 (오른쪽 끝의 닫기 버튼은 ImGui 가 처리한다)
        const int Height = ImGuiMgr::GetInst()->GetTitleBarHeight();
        if (pt.y < Height && pt.x < rt.right - Height && ImGuiMgr::GetInst()->IsTitleBarHovered())
            return HTCAPTION;

        return HTCLIENT;
    }
    case WM_LBUTTONDOWN:
    {
        int a = 1;
    }
        break;
    case WM_MOUSEMOVE:
    {
        int a = 0;
    }
    break;
    case WM_KEYDOWN:
    {
        switch (wParam)
        {
        case 'A':
        {
            int i = 1;
        }
        break;
        case 'W':
        {
            int a = 0;
        }
        break;
        }
    }
        break;
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // 메뉴 선택을 구문 분석합니다:
            switch (wmId)
            {
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;
    case WM_SIZE:
        // SwapChain 렌더타겟을 창 크기에 맞추도록 요청한다 (다음 프레임에 적용)
        if (SIZE_MINIMIZED != wParam)
            Device::GetInst()->RequestResize(LOWORD(lParam), HIWORD(lParam));
        break;
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            // TODO: 여기에 그리기 코드를 추가합니다...
            EndPaint(hWnd, &ps);
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// 정보 대화 상자의 메시지 처리기입니다.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}
