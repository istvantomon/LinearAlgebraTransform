#pragma once

#include "Mesh.h"
#include "inputclass.h"
#include "UIclass.h"

//MenuGadgetClass is an abstract class for menu icons

class MenuGadgetClass
{
public:
	MenuGadgetClass() { bHidden = false; };
	virtual ~MenuGadgetClass() {};
	virtual void Hide() = 0;
	virtual void Show() = 0;
	virtual void HandleInput(D3DClass* direct3D, InputClass* input) = 0;
protected:
	bool bHidden;
};

//MenuGadget, Icon and Text collection

class MenuClass
{
private:
	bool bHidden;
public:
	MenuClass() { bHidden = false; };
	~MenuClass();
	void Show();
	void Hide();
	std::vector<MenuGadgetClass*> Gadgets;
	std::vector<UIClass*> UIIcons;
	void AddElement(MenuGadgetClass* m_gadget);
	void AddElement(UIClass* m_icon);
	void HandleInput(D3DClass* direct3D, InputClass* input);
	bool IsHidden();
};