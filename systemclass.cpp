#include "systemclass.h"

LRESULT CALLBACK mWndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

SystemClass::SystemClass()
{
	g_hInst = NULL;
	g_hWnd = NULL;
}

bool SystemClass::InitWindow(HINSTANCE hInstance, int nCmdShow, RECT rc)
{
    m_rc = rc;
    nWidth = GetSystemMetrics(SM_CXSCREEN);
    nHeight = GetSystemMetrics(SM_CYSCREEN);
    // Register class
    WNDCLASSEX wcex;
    wcex.cbSize = sizeof(WNDCLASSEX);
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = mWndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(hInstance, (LPCTSTR)IDI_TUTORIAL1);
    wcex.hCursor = LoadCursor(NULL, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = NULL;
    wcex.lpszClassName = L"TutorialWindowClass";
    wcex.hIconSm = LoadIcon(wcex.hInstance, (LPCTSTR)IDI_TUTORIAL1);
    if (!RegisterClassEx(&wcex))
        return false;

    // Create window
    g_hInst = hInstance;
    AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW, FALSE);
    g_hWnd = CreateWindow(L"TutorialWindowClass", L"MasterB Engine", WS_POPUP,
        CW_USEDEFAULT, CW_USEDEFAULT, nWidth, nHeight, NULL, NULL, hInstance,
        NULL);
    if (!g_hWnd)
        return false;
    ShowWindow(g_hWnd, nCmdShow);

    SetWindowPos(g_hWnd, HWND_TOP, 0, 0, nWidth, nHeight, 0);

	return true;
}

UINT SystemClass::GetWidth()
{
    return nWidth;
}

UINT SystemClass::GetHeight()
{
    return nHeight;
}

RECT SystemClass::GetRectangle()
{
    return m_rc;
}

HWND SystemClass::GetHwnd()
{
    return g_hWnd;
}

HINSTANCE SystemClass::GethInstance()
{
    return g_hInst;
}

LRESULT CALLBACK mWndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    PAINTSTRUCT ps;
    HDC hdc;

    switch (message)
    {
    case WM_PAINT:
        hdc = BeginPaint(hWnd, &ps);
        EndPaint(hWnd, &ps);
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }

    return 0;
}
