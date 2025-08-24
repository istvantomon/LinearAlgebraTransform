//-------------------------------------------------------------------------
//TextClass handles all texts 
//--------------------------------------------------------------------------


#pragma once

#include "UIclass.h"

bool LoadFontInfo(std::string filename); //Loading the font coordinates for the font texture
int ConvertCommandToInt(std::string s); //Converting math commands to integers
bool bSpecialCharacter(int chr); //Special characters are non-abc letters

struct VertexIndexList
{
	std::vector<PTVertex> VertexList;
	std::vector<WORD> IndexList;
	void AddVertex(float px, float py, float pz, float tx, float ty)
	{
		PTVertex v; v.Pos = XMFLOAT3(px, py, pz); v.Tex = XMFLOAT2(tx, ty); VertexList.push_back(v);
	}
	void AddTriangle(WORD i, WORD j, WORD k)
	{
		IndexList.push_back(i); IndexList.push_back(j); IndexList.push_back(k);
	}
	~VertexIndexList()
	{
		VertexList.clear();
		IndexList.clear();
	}
};

enum TextFlags
{
	Text_Flag_Center = 0x0001,
	Text_Flag_AlignRight = 0x0002,
	Text_Flag_WordWrap = 0x0004,
	Text_Flag_MathMode = 0x0008,
};

struct TextSetup
{
	TextSetup();
	float posX;
	float posY;
	float letterSize;
	std::string text;
	float maxWidth;
	float fGapSize;
	float fLetterGap;
	int maxNumLetters;
	char flags;
	float fSharpness;
	XMFLOAT4 color;
};

class TextClass : public UIClass
{	
public:
	bool SetText(D3DClass* direct3D, float posX, float posY, float lettersize, int mlength, std::string stext);
	TextClass();
	bool SetText(D3DClass* direct3D, float posX, float posY, float lettersize, int mlength, std::string stext, char flags);
	bool SetText(D3DClass* direct3D, TextSetup* setup);
	bool UpdateText(D3DClass* direct3D, std::string stext);
	bool UpdateTextBox(D3DClass* direct3D, float posX, float posY, float lettersize, std::string stext, char flags);
	bool UpdateTextBox(D3DClass* direct3D,TextSetup* setup);
	bool UpdateTextBox(D3DClass* direct3D, float posX, float posY, float lettersize, std::string stext);
	std::string GetText();
	int NumberOfLines(); //Number of lines in case wordwrap is turned on
private:
	int maxlength;
	int numLines;
	VertexIndexList* CreateVertexIndexList(float fAspectRatio, TextSetup* setup);
	bool bTextInitialized;
	std::string text;
	TextSetup tx_setup;
};