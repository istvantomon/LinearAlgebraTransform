#pragma once

#include "UIiconclass.h"

class MouseClass : public UIIconClass
{
private:
	float fSize;
	float fWidth;
	float fAspectRatio;
	ID3D11ShaderResourceView* mouse_icon;
	ID3D11ShaderResourceView* mouse_drag;
public:
	MouseClass(D3DClass* direct3D, float size);
	void EnableDragIcon(D3DClass* direct3D);
	void SetDragIcon(D3DClass* direct3D, std::string filename);
	void Update(D3DClass* direct3D, InputClass* input);
	void SetSize(float x);
};