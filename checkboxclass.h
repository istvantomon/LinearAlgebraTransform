#pragma once

#include "UIiconclass.h"
#include "menuclass.h"
//Checkboxes to check boxes

class CheckboxClass : public MenuGadgetClass
{
public:
	CheckboxClass();
	bool Initialize(D3DClass* direct3D, float posX, float posY, float size, std::string stext);
	void SwitchState();
	void SetState(bool isOn);
	void Draw(ID3D11DeviceContext* devicecontext);
	void HandleInput(D3DClass* direct3D, InputClass* input);
	void Hide();
	void Show();
	bool IsStateChanged();
	bool IsChecked();
	void Shutdown();
	TextClass* m_Text;
	UIIconClass* m_Icon;
private:
	std::string text;
	bool bOn;
	bool bStateChange;
	ID3D11ShaderResourceView* m_OnTexture;
	ID3D11ShaderResourceView* m_OffTexture;
};
