#pragma once

#include "UIiconclass.h"
#include "menuclass.h"


//--------------------------------------------------------------------------------------
//ScrolldownClass
//------------------------------------------------------------------------------

class ScrolldownClass : public MenuGadgetClass
{
private:
	float fposx;
	float fposy;
	float fwidth;
	float fheight;
	bool bActivated;
	bool bStateChanged;
	bool bHidden;
	int nSelected;
public:
	ScrolldownClass();
	bool Initialize(D3DClass* direct3D, float posX, float posY, float width, float height);
	bool AddItem(D3DClass* direct3D, std::string item);
	void HideSelection();
	void ShowSelection();
	void Hide();
	void Show();
	void SetCurrentIndex(D3DClass* direct3D, int index);
	void HandleInput(D3DClass* direct3D, InputClass* input);
	bool IsStateChanged();
	int SelectedIndex();
	UIIconClass* m_Box;
	UIIconClass* m_Background;
	TextClass* m_Selected;
	std::vector<TextClass*> ItemList;
};
