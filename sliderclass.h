#pragma once

#include "UIiconclass.h"
#include "menuclass.h"
//Slider

class SliderClass : public MenuGadgetClass
{
public:
	SliderClass();
	bool Initialize(D3DClass* direct3D, float posX, float posY, float size, float length, float rMin, float rMax);
	void HandleInput(D3DClass* direct3D, InputClass* input);
	void AddLabel(D3DClass* direct3D, std::string text);
	void Shutdown();
	float GetValue();
	void Hide();
	void Show();
	bool StateChanged();
	void SetValue(D3DClass* direct3D, float x);
	bool IsActivated();
	void SetRange(float minVal, float maxVal);
	UIIconClass* m_Sliderbar;
	UIIconClass* m_Slider;
	TextClass* m_Label;
private:
	bool bStateChanged;
	float fsliderwidth;
	float fsize;
	float fposX;
	float fposY;
	float fvalue;
	float flength;
	boolean bActivated;
	float rangeMin;
	float rangeMax;
};
