
#include "inputclass.h"
#include <map>

std::map<char, char> KeyMap = {
	{'a', DIK_A},
	{'b', DIK_B},
	{'c', DIK_C},
	{'d', DIK_D},
	{'e', DIK_E},
	{'f', DIK_F},
	{'g', DIK_G},
	{'h', DIK_H},
	{'i', DIK_I},
	{'j', DIK_J},
	{'k', DIK_K},
	{'l', DIK_L},
	{'m', DIK_M},
	{'n', DIK_N},
	{'o', DIK_O},
	{'p', DIK_P},
	{'q', DIK_Q},
	{'r', DIK_R},
	{'s', DIK_S},
	{'t', DIK_T},
	{'u', DIK_U},
	{'w', DIK_W},
	{'x', DIK_X},
	{'y', DIK_Y},
	{'z', DIK_Z},
	{'0', DIK_0},
	{'1', DIK_1},
	{'2', DIK_2},
	{'3', DIK_3},
	{'4', DIK_4},
	{'5', DIK_5},
	{'6', DIK_6},
	{'7', DIK_7},
	{'8', DIK_8},
	{'9', DIK_9}
 };

InputClass::InputClass()
{
	m_directInput = 0;
	m_keyboard = 0;
	m_mouse = 0;
	bFocusCaptured = false;
	bLMDragging = false;
	bRMDragging = false;
}


InputClass::InputClass(const InputClass& other)
{
}


InputClass::~InputClass()
{
}


bool InputClass::Initialize(HINSTANCE hinstance, HWND hwnd, int screenWidth, int screenHeight)
{
	HRESULT result;


	// Store the screen size which will be used for positioning the mouse cursor.
	m_screenWidth = screenWidth;
	m_screenHeight = screenHeight;

	// Initialize the location of the mouse on the screen.
	m_mouseX = 0;
	m_mouseY = 0;
	
	// Initialize the main direct input interface.
	result = DirectInput8Create(hinstance, DIRECTINPUT_VERSION, IID_IDirectInput8, (void**)&m_directInput, NULL);
	if (FAILED(result))
	{
		return false;
	}
	

	// Initialize the direct input interface for the keyboard.
	result = m_directInput->CreateDevice(GUID_SysKeyboard, &m_keyboard, NULL);
	if (FAILED(result))
	{
		return false;
	}

	// Set the data format.  In this case since it is a keyboard we can use the predefined data format.
	result = m_keyboard->SetDataFormat(&c_dfDIKeyboard);
	if (FAILED(result))
	{
		return false;
	}
	
	// Set the cooperative level of the keyboard to not share with other programs.
	result = m_keyboard->SetCooperativeLevel(hwnd, DISCL_FOREGROUND | DISCL_EXCLUSIVE);
	if (FAILED(result))
	{
		return false;
	}
	
	// Now acquire the keyboard.
	result = m_keyboard->Acquire();
	if (FAILED(result))
	{
		return false;
	}
	
		
	result = m_directInput->CreateDevice(GUID_SysMouse, &m_mouse, NULL);
	if (FAILED(result))
	{
		return false;
	}

	// Set the data format for the mouse using the pre-defined mouse data format.
	result = m_mouse->SetDataFormat(&c_dfDIMouse);
	if (FAILED(result))
	{
		return false;
	}
	
	// Set the cooperative level of the mouse to share with other programs.
	result = m_mouse->SetCooperativeLevel(hwnd, DISCL_FOREGROUND | DISCL_EXCLUSIVE);
	if (FAILED(result))
	{
		return false;
	}

		// Acquire the mouse.
	result = m_mouse->Acquire();
	if (FAILED(result))
	{
		return false;
	}

	return true;
}

void InputClass::Shutdown()
{
	// Release the mouse.
	if (m_mouse)
	{
		m_mouse->Unacquire();
		m_mouse->Release();
		m_mouse = 0;
	}

	// Release the keyboard.
	if (m_keyboard)
	{
		m_keyboard->Unacquire();
		m_keyboard->Release();
		m_keyboard = 0;
	}

	// Release the main interface to direct input.
	if (m_directInput)
	{
		m_directInput->Release();
		m_directInput = 0;
	}

	return;
}

bool InputClass::Frame()
{
	bool result;
	static bool firstframe = true;
	bFocusCaptured = false;
	//Save the previous mousestate to check dragging
	if (!firstframe)
	{
		m_prevmouseState = m_mouseState;
		memcpy(&m_prevkeyboardState, &m_keyboardState, sizeof(m_keyboardState));
	}
	firstframe = false;

	// Read the current state of the keyboard.
	result = ReadKeyboard();
	if (!result)
	{
		return false;
	}

	// Read the current state of the mouse.
	result = ReadMouse();
	if (!result)
	{
		return false;
	}

	// Process the changes in the mouse and keyboard.
	ProcessInput();

	return true;
}

bool InputClass::ReadKeyboard()
{
	HRESULT result;


	// Read the keyboard device.
	result = m_keyboard->GetDeviceState(sizeof(m_keyboardState), (LPVOID)&m_keyboardState);
	if (FAILED(result))
	{
		// If the keyboard lost focus or was not acquired then try to get control back.
		if ((result == DIERR_INPUTLOST) || (result == DIERR_NOTACQUIRED))
		{
			m_keyboard->Acquire();
		}
		else
		{
			return false;
		}
	}

	return true;
}

bool InputClass::ReadMouse()
{
	HRESULT result;


	// Read the mouse device.
	result = m_mouse->GetDeviceState(sizeof(DIMOUSESTATE), (LPVOID)&m_mouseState);
	if (FAILED(result))
	{
		// If the mouse lost focus or was not acquired then try to get control back.
		if ((result == DIERR_INPUTLOST) || (result == DIERR_NOTACQUIRED))
		{
			m_mouse->Acquire();
		}
		else
		{
			return false;
		}
	}

	return true;
}

void InputClass::ProcessInput()
{
	// Update the location of the mouse cursor based on the change of the mouse location during the frame.
	m_mouseX += m_mouseState.lX;
	m_mouseY += m_mouseState.lY;

	// Ensure the mouse location doesn't exceed the screen width or height.
	if (m_mouseX < 0) { m_mouseX = 0; }
	if (m_mouseY < 0) { m_mouseY = 0; }

	if (m_mouseX > m_screenWidth) { m_mouseX = m_screenWidth; }
	if (m_mouseY > m_screenHeight) { m_mouseY = m_screenHeight; }

	//Check mouse dragging
	if (IsLeftMouseDown())
	{
		if (IsMouseMoving())
			bLMDragging = true;
	}
	else
	{
		bLMDragging = false;
	}

	if (IsRightMouseDown())
	{
		if (IsMouseMoving())
			bRMDragging = true;
	}
	else
	{
		bRMDragging = false;
	}

	return;
}

bool InputClass::IsEscapePressed()
{
	// Do a bitwise and on the keyboard state to check if the escape key is currently being pressed.
	if (m_keyboardState[DIK_ESCAPE] & 0x80)
	{
		return true;
	}

	return false;
}

bool InputClass::IsKeyDown(char key)
{
	if (m_keyboardState[KeyMap[key]] & 0x80)
	{
		return true;
	}
	else
	{
		return false;
	}
	return false;
}

bool InputClass::IsKeyPressed(char key)
{
	if (m_prevkeyboardState[KeyMap[key]] & 0x80) 
		return false;
	if (m_keyboardState[KeyMap[key]] & 0x80)
		return true;

	return false;
}

bool InputClass::IsMouseMoving()
{
	if (m_mouseState.lX != 0 || m_mouseState.lY != 0)
		return true;
	else
		return false;
}

bool InputClass::IsLeftMouseDown()
{
	if (m_mouseState.rgbButtons[0] & 0x80)
		return true;
	else
		return false;
}

bool InputClass::IsLeftMouseClick()
{
	if (m_prevmouseState.rgbButtons[0] & 0x80)
		return false;
	if (m_mouseState.rgbButtons[0] & 0x80)
		return true;

	return false;
}

bool InputClass::IsRightMouseDown()
{
	if (m_mouseState.rgbButtons[1] & 0x80)
		return true;
	else
		return false;
}

bool InputClass::IsRightMouseClick()
{
	if (m_prevmouseState.rgbButtons[1] & 0x80)
		return false;
	if (m_mouseState.rgbButtons[1] & 0x80)
		return true;

	return false;
}

bool InputClass::IsLeftMouseDragging()
{
	/*
	if ((m_mouseState.rgbButtons[0] & 0x80) && (m_prevmouseState.rgbButtons[0] & 0x80))
		return true;
	else
		return false;*/

	return bLMDragging;
}

bool InputClass::IsRightMouseDragging()
{
/*	if ((m_mouseState.rgbButtons[1] & 0x80) && (m_prevmouseState.rgbButtons[1] & 0x80))
		return true;
	else
		return false;
	return false;*/

	return bRMDragging;
}

void InputClass::GetMouseLocation(int& mouseX, int& mouseY)
{
	mouseX = m_mouseX;
	mouseY = m_mouseY;
	return;
}

XMFLOAT2 InputClass::MouseLocation()
{
	return XMFLOAT2((float)m_mouseX/m_screenWidth,(float)m_mouseY/m_screenHeight);
}

void InputClass::GetMouseLocationChange(int& dmouseX, int& dmouseY)
{
	dmouseX = m_mouseState.lX;
	dmouseY = m_mouseState.lY;
}
