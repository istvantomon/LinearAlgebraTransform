#include "scrolldownclass.h"


ScrolldownClass::ScrolldownClass()
{
	m_Selected = 0;
	m_Background = 0;
	bStateChanged = false;
	bActivated = false;
	nSelected = -1;
	bHidden = false;
}

bool ScrolldownClass::Initialize(D3DClass* direct3D, float posX, float posY, float width, float height)
{
	m_Background = new UIIconClass;
	fposx = posX;
	fposy = posY;
	fwidth = width;
	fheight = height;
	if (!m_Background->SetIcon(direct3D, posX, posY, width, height, "UI/Scrolldown.png", "UI/iconshader.fx", "VS", "PS"))
		return false;
	m_Background->bHidden = true;

	m_Box = new UIIconClass;
	if (!m_Box->SetIcon(direct3D, posX, posY, width, height, "UI/Scrolldownbar.png", "UI/iconshader.fx", "VS", "PS"))
		return false;

	m_Selected = new TextClass;
	if (!m_Selected->SetText(direct3D, posX + 0.5f * height, posY, height, 20, ""))
		return false;
	m_Selected->SetColor(0.0f, 0.0f, 0.0f, 1.0f);

	return true;
}

bool ScrolldownClass::AddItem(D3DClass* direct3D, std::string item)
{
	TextClass* text = new TextClass;
	int n = ItemList.size();
	if (!text->SetText(direct3D, fposx + 0.5 * fheight, fposy + (n + 1) * fheight, fheight, item.length(), item))
		return false;
	text->SetColor(0.0f, 0.0f, 0.0f, 1.0f);

	ItemList.push_back(text);
	m_Background->UpdatePosition(direct3D, fposx, fposy + fheight, fwidth, (n + 1) * fheight);
	text->bHidden = true;

	return true;
}

void ScrolldownClass::HideSelection()
{
	for (int i = 0; i < ItemList.size(); i++)
	{
		ItemList[i]->bHidden = true;
		m_Background->bHidden = true;
	}
}

void ScrolldownClass::ShowSelection()
{
	for (int i = 0; i < ItemList.size(); i++)
	{
		ItemList[i]->bHidden = false;
		m_Background->bHidden = false;
	}
}

void ScrolldownClass::Hide()
{
	bHidden = true;
	HideSelection();
	m_Box->bHidden = true;
	m_Selected->bHidden = true;
}

void ScrolldownClass::Show()
{
	bHidden = false;
	m_Box->bHidden = false;
	m_Selected->bHidden = false;
}

void ScrolldownClass::SetCurrentIndex(D3DClass* direct3D, int index)
{
	nSelected = index;
	m_Selected->UpdateText(direct3D, ItemList[index]->GetText());
}

void ScrolldownClass::HandleInput(D3DClass* direct3D, InputClass* input)
{
	if (!bHidden)
	{
		bStateChanged = false;
		if (!bActivated)
		{
			if (m_Box->bOnMouseClick(input))
			{
				bActivated = true;
				ShowSelection();
			}
		}
		else
		{
			bool found = false;
			for (int i = 0; i < ItemList.size(); i++)
			{
				if (ItemList[i]->bOnMouseClick(input))
				{
					found = true;
					bStateChanged = true;
					bActivated = false;
					SetCurrentIndex(direct3D, i);
					HideSelection();
				}
			}
			if (!found && input->IsLeftMouseClick() && !m_Background->bOnMouseClick(input))
			{
				bActivated = false;
				HideSelection();
			}
		}
	}
}

bool ScrolldownClass::IsStateChanged()
{
	return bStateChanged;
}

int ScrolldownClass::SelectedIndex()
{
	return nSelected;
}