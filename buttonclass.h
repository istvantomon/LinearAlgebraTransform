#pragma once

#include "UIiconclass.h"
#include "menuclass.h"

//Buttons

class ButtonClass : public MenuGadgetClass
{
public:
	ButtonClass();
	bool Initialize(D3DClass* direct3D, float posX, float posY, float width, float height, std::string stext);
	bool bOnClick(InputClass* input);
	void HandleInput(D3DClass* direct3D, InputClass* input);
	void Hide();
	void Show();
	void Shutdown();
	UIIconClass* m_Button;
	TextClass* m_Text;
};
