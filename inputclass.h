//-------------------------------------------------------------------------------------------------------
//InputClass handles all mouse and keyboard inputs
//------------------------------------------------------------------------------------------------------

#pragma once


// PRE-PROCESSING DIRECTIVES 
#define DIRECTINPUT_VERSION 0x0800

#pragma comment(lib, "dinput8.lib")
#pragma comment(lib, "dxguid.lib")

#include <dinput.h>
#include <DirectXMath.h>

using namespace DirectX;


////////////////////////////////////////////////////////////////////////////////
// Class name: InputClass
////////////////////////////////////////////////////////////////////////////////
class InputClass
{
public:
	InputClass();
	InputClass(const InputClass&);
	~InputClass();

	bool Initialize(HINSTANCE, HWND, int, int);
	void Shutdown();
	bool Frame();

	bool IsEscapePressed();
	bool IsKeyDown(char key);
	bool IsKeyPressed(char key);
	bool IsMouseMoving();
	bool IsLeftMouseDown();
	bool IsLeftMouseClick();
	bool IsRightMouseDown();
	bool IsRightMouseClick();
	bool IsLeftMouseDragging();
	bool IsRightMouseDragging();
	void GetMouseLocation(int&, int&);
	XMFLOAT2 MouseLocation();
	void GetMouseLocationChange(int&, int&);
	int m_screenWidth, m_screenHeight;
	bool bFocusCaptured;
private:
	bool bLMDragging;
	bool bRMDragging;
	bool ReadKeyboard();
	bool ReadMouse();
	void ProcessInput();
	IDirectInput8* m_directInput;
	IDirectInputDevice8* m_keyboard;
	IDirectInputDevice8* m_mouse;
	unsigned char m_keyboardState[256];
	unsigned char m_prevkeyboardState[256];
	DIMOUSESTATE m_mouseState;
	DIMOUSESTATE m_prevmouseState;
	int m_mouseX, m_mouseY;
};
