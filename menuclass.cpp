#include "menuclass.h"

//---------------------------------------------------------------------------------------------------------------------
//MenuClass
//-------------------------------------------------------------------------------------------------------------------

MenuClass::~MenuClass()
{
	for (int i = 0; i < Gadgets.size(); i++)
	{
		delete Gadgets[i];
	}
}

void MenuClass::Show()
{
	bHidden = false;
	for (int i = 0; i < Gadgets.size(); i++)
	{
		Gadgets[i]->Show();
	}
	for (int i = 0; i < UIIcons.size(); i++)
	{
		UIIcons[i]->bHidden = false;
	}
}

void MenuClass::Hide()
{
	bHidden = true;
	for (int i = 0; i < Gadgets.size(); i++)
	{
		Gadgets[i]->Hide();
	}
	for (int i = 0; i < UIIcons.size(); i++)
	{
		UIIcons[i]->bHidden = true;
	}
}

void MenuClass::AddElement(MenuGadgetClass* m_gadget)
{
	Gadgets.push_back(m_gadget);
}

void MenuClass::AddElement(UIClass* m_icon)
{
	UIIcons.push_back(m_icon);
}

void MenuClass::HandleInput(D3DClass* direct3D, InputClass* input)
{
	for (int i = 0; i < Gadgets.size(); i++)
	{
		Gadgets[i]->HandleInput(direct3D, input);
	}
}

bool MenuClass::IsHidden()
{
	return bHidden;
}
