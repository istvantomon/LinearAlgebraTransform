#include "checkboxclass.h"

//------------------------------------------------------------------------
//Definition of checkboxes. A checkbox is composed of a text and a checkbox icon.
//--------------------------------------------------------------------------

CheckboxClass::CheckboxClass()
{
	bOn = false;
	bHidden = false;
	m_Text = 0;
	m_Icon = 0;
}

bool CheckboxClass::Initialize(D3DClass* direct3D, float posX, float posY, float size, std::string stext)
{
	m_Text = new TextClass;
	if (!m_Text->SetText(direct3D, posX, posY, size, stext.length(), stext))
		return false;

	XMFLOAT4 v = m_Text->GetBoundingBox();

	m_Icon = new UIIconClass;
	if (!m_Icon->SetIcon(direct3D, v.z + size / 3.0f, posY, size*direct3D->GetAspectRatio(), size, "UI/CheckboxOff.png", "UI/iconshader.fx", "VS", "PS"))
		return false;

	m_Icon->AddTexture(direct3D, "UI/CheckboxOn.png");

	m_OffTexture = m_Icon->textures[0];
	m_OnTexture = m_Icon->textures[1];
	m_Icon->textures.pop_back();

	return true;
}

void CheckboxClass::SwitchState()
{
	if (bOn)
	{
		bOn = false;
		m_Icon->SetTexture(0, m_OffTexture);
	}
	else
	{
		bOn = true;
		m_Icon->SetTexture(0, m_OnTexture);
	}
	bStateChange = true;
}

void CheckboxClass::SetState(bool isOn)
{
	bOn = isOn;
	if (bOn)
	{
		m_Icon->SetTexture(0, m_OnTexture);
	}
	else
	{
		m_Icon->SetTexture(0, m_OffTexture);
	}
}

void CheckboxClass::Draw(ID3D11DeviceContext* devicecontext)
{
	m_Text->Draw(devicecontext);
	m_Icon->Draw(devicecontext);
}

void CheckboxClass::HandleInput(D3DClass* direct3D, InputClass* input)
{
	if (m_Icon->bOnMouseClick(input))
	{
		bStateChange = true;
		SwitchState();
	}
	else
	{
		bStateChange = false;
	}
}

void CheckboxClass::Hide()
{
	bHidden = true;
	m_Text->bHidden = true;
	m_Icon->bHidden = true;
}

void CheckboxClass::Show()
{
	bHidden = false;
	m_Text->bHidden = false;
	m_Icon->bHidden = false;
}

bool CheckboxClass::IsStateChanged()
{
	return bStateChange;
}


bool CheckboxClass::IsChecked()
{
	return bOn;
}

void CheckboxClass::Shutdown()
{
	if (m_Text)
	{
		m_Text->Shutdown();
		delete m_Text;
		m_Text = 0;
	}
	if (m_Icon)
	{
		m_Icon->Shutdown();
		delete m_Icon;
		m_Icon = 0;
	}
}
