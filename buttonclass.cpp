#include "buttonclass.h"

//------------------------------------------------------------------------------
//Definition of Buttons. A button is an image and a text.
//------------------------------------------------------------------------------

ButtonClass::ButtonClass()
{
	bHidden = false;
}

bool ButtonClass::Initialize(D3DClass* direct3D, float posX, float posY, float width, float height, std::string stext)
{
	m_Button = new UIIconClass;
	if (!m_Button->SetIcon(direct3D, posX, posY, width, height, "UI/Button.png", "UI/iconshader.fx", "VS", "PS"))
		return false;

	m_Text = new TextClass;
	if (!m_Text->SetText(direct3D, posX + height / 2.0f, posY + 0.08 * height, 0.9 * height, stext.length(), stext))
		return false;
	m_Text->SetColor(0.1f, 0.1f, 0.1f, 1.0f);
	return true;
}

bool ButtonClass::bOnClick(InputClass* input)
{
	return m_Button->bOnMouseClick(input);
}

void ButtonClass::HandleInput(D3DClass* direct3D, InputClass* input)
{
	if (m_Button->bOnMouseMove(input))
		m_Button->SetColor(1.3f, 1.3f, 1.3f, 1.0f);
	else
		m_Button->SetColor(1.0f, 1.0f, 1.0f, 1.0f);
}

void ButtonClass::Hide()
{
	bHidden = true;
	m_Button->bHidden = true;
	m_Text->bHidden = true;
}

void ButtonClass::Show()
{
	bHidden = false;
	m_Button->bHidden = false;
	m_Text->bHidden = false;
}

void ButtonClass::Shutdown()
{
	if (m_Button)
	{
		m_Button->Shutdown();
		delete m_Button;
		m_Button = 0;
	}
	if (m_Text)
	{
		m_Text->Shutdown();
		delete m_Text;
		m_Text = 0;
	}
}