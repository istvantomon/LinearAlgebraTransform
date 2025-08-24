//-----------------------------------------------------------------------------------------------------
//Collection of all user interface elements other than texts, like icons, buttuns, sliders, checkboxes
//-------------------------------------------------------------------------------------------------------

#pragma once

#include "UIclass.h"
#include "textclass.h"
#include "d3dclass.h"

struct UIImageDescription
{
	float posX;
	float posY;
	float width;
	float height;
	std::vector<std::string> texturelist;
	std::string shaderfile;
	std::string VSName;
	std::string PSName;
	ConstantBufferIcon params;
};

class UIIconClass : public UIClass
{
public:
	UIIconClass();
	bool SetIcon(D3DClass* device, float posX, float posY,float width, float height, std::string texturefile,
		std::string shaderfile, std::string VSName, std::string PSName);
	bool SetIcon(D3DClass* device, UIImageDescription* idesc);
	bool UpdatePosition(D3DClass* direct3D, float posX, float posY, float width, float height);
	bool UpdatePosition(D3DClass* direct3D, XMFLOAT2 corners[4]);
	friend class CheckboxClass;
	friend class SLiderClass;
};

