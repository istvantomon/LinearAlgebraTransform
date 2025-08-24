#include "mouseclass.h"
#include "globalvariables.h"

MouseClass::MouseClass(D3DClass* direct3D, float size)
{
	fSize = size;
	SetIcon(direct3D, 0.0f, 0.0f, 0.0f, 0.0f, "UI/mouseIcon.png", "UI/iconshader.fx", "VS", "PS");
	mouse_icon = GlobalTextureList->CreateTexture(direct3D, "UI/mouseIcon.png");
	mouse_drag = nullptr;
	fAspectRatio = direct3D->GetAspectRatio();
	fWidth = size * fAspectRatio;
	
}

void MouseClass::EnableDragIcon(D3DClass* direct3D)
{
	mouse_drag = GlobalTextureList->CreateTexture(direct3D, "UI/mouseDrag.png");
}

void MouseClass::SetDragIcon(D3DClass* direct3D, std::string filename)
{
	mouse_drag = GlobalTextureList->CreateTexture(direct3D, filename);
}

void MouseClass::Update(D3DClass* direct3D, InputClass* input)
{
	int x, y;
	input->GetMouseLocation(x, y);
	UpdatePosition(direct3D, (float)x / input->m_screenWidth,
		(float)y / input->m_screenHeight,
		fWidth, fSize);

	if (mouse_icon != nullptr)
	{
		SetTexture(0, mouse_icon);
	}
	if (input->IsLeftMouseDragging() && mouse_drag!=nullptr)
	{
		SetTexture(0, mouse_drag);
	}
}

void MouseClass::SetSize(float x)
{
	fSize = x;
	fWidth = x * fAspectRatio;
}
