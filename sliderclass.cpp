#include "sliderclass.h"

//-----------------------------------------------------------------------------------------------
//Definition of Sliders. A slider is composed of a sliderbar and a slidericon.
//--------------------------------------------------------------------------------------------------

SliderClass::SliderClass()
{
	bActivated = false;
	m_Slider = 0;
	m_Sliderbar = 0;
	m_Label = 0;
	bHidden = false;
	bStateChanged = false;
}

bool SliderClass::Initialize(D3DClass* direct3D, float posX, float posY, float size, float length, float rMin, float rMax)
{
	rangeMin = rMin;
	rangeMax = rMax;
	fvalue = rangeMin;
	flength = length;
	fsize = size;
	fsliderwidth = size*direct3D->GetAspectRatio();
	fposX = posX;
	fposY = posY;
	m_Sliderbar = new UIIconClass;
	if (!m_Sliderbar->SetIcon(direct3D, posX, posY, length, size, "UI/Sliderbar.png", "UI/iconshader.fx", "VS", "PS"))
		return false;

	m_Slider = new UIIconClass;
	if (!m_Slider->SetIcon(direct3D, posX, posY, fsliderwidth, size, "UI/Slider.png", "UI/iconshader.fx", "VS", "PS"))
		return false;

	return true;
}

void SliderClass::HandleInput(D3DClass* direct3D, InputClass* input)
{
	bStateChanged = false;
	if (m_Slider->bOnMouseClick(input))
	{
		bActivated = true;
	}
	if (!input->IsLeftMouseDown())
	{
		if (bActivated)
			bStateChanged = true;
		bActivated = false;
	}
	if (bActivated)
	{
		input->bFocusCaptured = true;

		int px, py;
		input->GetMouseLocation(px, py);
		float x = (float)px / (float)input->m_screenWidth;
		XMFLOAT4 v = m_Sliderbar->GetBoundingBox();
		if (x < v.x + fsliderwidth / 2.0f)
		{
			x = v.x + fsliderwidth / 2.0f;
		}
		if (x > v.z - fsliderwidth / 2.0f)
		{
			x = v.z - fsliderwidth / 2.0f;
		}
		m_Slider->UpdatePosition(direct3D, x - fsliderwidth / 2.0f, v.y, fsliderwidth, fsize);

		fvalue = rangeMin + (x - (v.x + fsliderwidth / 2.0f)) / (flength - fsliderwidth) * (rangeMax - rangeMin);
	}
}

void SliderClass::AddLabel(D3DClass* direct3D, std::string text)
{
	m_Label = new TextClass;
	m_Label->SetText(direct3D, 0, 0, fsize, text.length(), text);
	XMFLOAT4 bbox;
	bbox = m_Label->GetBoundingBox();
	m_Label->UpdateTextBox(direct3D, fposX - bbox.z, fposY, fsize, text);
}

void SliderClass::Shutdown()
{
	if (m_Slider)
	{
		m_Slider->Shutdown();
		delete m_Slider;
		m_Slider = 0;
	}
	if (m_Sliderbar)
	{
		m_Sliderbar->Shutdown();
		delete m_Sliderbar;
		m_Sliderbar = 0;
	}
}

float SliderClass::GetValue()
{
	return fvalue;
}

void SliderClass::Hide()
{
	bHidden = true;
	m_Slider->bHidden = true;
	m_Sliderbar->bHidden = true;
	if (m_Label != 0)
	{
		m_Label->bHidden = true;
	}
}

void SliderClass::Show()
{
	bHidden = false;
	m_Slider->bHidden = false;
	m_Sliderbar->bHidden = false;
	if (m_Label != 0)
	{
		m_Label->bHidden = false;
	}
}

bool SliderClass::StateChanged()
{
	return bStateChanged;
}

void SliderClass::SetValue(D3DClass* direct3D, float x)
{
	fvalue = x;
	if (x < rangeMin)
	{
		fvalue = rangeMin;
	}
	if (x > rangeMax)
	{
		fvalue = rangeMax;
	}

	float r = (fvalue - rangeMin) / (rangeMax - rangeMin) * (flength - fsliderwidth);
	XMFLOAT4 bbox = m_Sliderbar->GetBoundingBox();
	m_Slider->UpdatePosition(direct3D, bbox.x + r, bbox.y, fsliderwidth, fsize);
}

bool SliderClass::IsActivated()
{
	return bActivated;
}

void SliderClass::SetRange(float minVal, float maxVal)
{
	rangeMin = minVal;
	rangeMax = maxVal;
	fvalue = rangeMin;
}

