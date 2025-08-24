//--------------------------------------------------------------------------------
//SystemClass is responsible for creating the window
//---------------------------------------------------------------------------------

#pragma once

#define NOMINMAX
#include <windows.h>
#include "Resource.h"

class SystemClass
{
public:
	SystemClass();
	bool InitWindow(HINSTANCE hInstance, int nCmdShow, RECT rc);
	UINT GetWidth();
	UINT GetHeight();
	RECT GetRectangle();
	HWND GetHwnd();
	HINSTANCE GethInstance();
private:
	UINT		nWidth;
	UINT		nHeight;
	RECT		m_rc;
	HINSTANCE	g_hInst;
	HWND		g_hWnd;
};