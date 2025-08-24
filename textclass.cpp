#include "textclass.h"
#include <fstream>
#include <map>

bool bFontInfoLoaded = false;
float lsize;
XMFLOAT4 FontInfo[1000]; //for a character C, FontInfo[C]=(a,b,c,d) if (a,b) and (c,d) spans 
						//the rectangle containing the character C in the font texture
std::map<std::string, int> CommandToIndex;


TextClass::TextClass()
{
	SetColor(0.0f, 0.0f, 0.0f, 1.0f);	
	bTextInitialized = false;
	numLines = 0;
}

bool TextClass::SetText(D3DClass* direct3D, float posX, float posY, float lettersize, int mlength, std::string stext)
{
	return SetText(direct3D,posX,posY,lettersize,mlength,stext,0);
}

bool TextClass::SetText(D3DClass* direct3D, float posX, float posY, float lettersize, int mlength, std::string stext, char flags)
{
	TextSetup setup;
	setup.letterSize = lettersize;
	setup.posX = posX;
	setup.posY = posY;
	setup.letterSize = lettersize;
	setup.text = stext;
	if (mlength == 0)
		setup.maxNumLetters = stext.length();
	else
		setup.maxNumLetters = mlength;
	setup.fGapSize = 0.0f;
	setup.flags = flags;
	return SetText(direct3D, &setup);
}

bool TextClass::SetText(D3DClass* direct3D, TextSetup* setup)
{	
	if (bTextInitialized)
		return false;

	maxlength = setup->maxNumLetters;
	LoadFontInfo("UI/FontInfo.txt");
	VertexShader = FindVertexShaderInList(direct3D->GetDevice(), false, VertexType::PT, "UI/textshader.fx", "VS");
	PixelShader = FindPixelShaderInList(direct3D->GetDevice(), "UI/textshader.fx", "PS");

	AddTexture(direct3D, "UI/FontTexture.png");

	VertexIndexList* mRawData = CreateVertexIndexList(direct3D->GetAspectRatio(),setup);
	nIndices = mRawData->IndexList.size();
	nVertices = mRawData->VertexList.size();

	if (!InitializeConstantBuffer(direct3D->GetDevice()))
		return false;


	//Let us initialize vertex and index buffers. We want to set these dynamic.
	D3D11_BUFFER_DESC bd;
	D3D11_SUBRESOURCE_DATA InitData;
	HRESULT hr;

	ZeroMemory(&InitData, sizeof(InitData));
	ZeroMemory(&bd, sizeof(bd));
	bd.Usage = D3D11_USAGE_DYNAMIC;
	bd.ByteWidth = sizeof(PTVertex) * numVertices();
	InitData.pSysMem = &mRawData->VertexList[0];
	InitData.SysMemPitch = 0;
	InitData.SysMemSlicePitch = 0;
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	hr = direct3D->GetDevice()->CreateBuffer(&bd, &InitData, &m_vertexBuffer);
	if (FAILED(hr))
	{
		MessageBox(NULL, L"Vertex buffer cannot be initialized.", L"Error", MB_OK);
		return false;
	}

	//Create index buffer
	ZeroMemory(&InitData, sizeof(InitData));
	ZeroMemory(&bd, sizeof(bd));

	bd.Usage = D3D11_USAGE_DEFAULT;
	bd.ByteWidth = sizeof(WORD) * numIndices();
	bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
	bd.CPUAccessFlags = 0;
	InitData.pSysMem = &mRawData->IndexList[0];
	InitData.SysMemPitch = 0;
	InitData.SysMemSlicePitch = 0;
	hr = direct3D->GetDevice()->CreateBuffer(&bd, &InitData, &m_indexBuffer);
	if (FAILED(hr))
	{
		MessageBox(NULL, L"Index buffer cannot be initialized.", L"Error", MB_OK);
		return false;
	}

	delete mRawData;

	SetColor(setup->color);
	SetSharpness(setup->fSharpness);

	bTextInitialized = true;
	return true;
}

bool TextClass::UpdateText(D3DClass* direct3D, std::string stext)
{
	tx_setup.text = stext;
	return UpdateTextBox(direct3D,&tx_setup);
}

bool TextClass::UpdateTextBox(D3DClass* direct3D, float posX, float posY, float lettersize, std::string stext,char flags)
{
	TextSetup setup;
	setup.letterSize = lettersize;
	setup.posX = posX;
	setup.posY = posY;
	setup.letterSize = lettersize;
	setup.text = stext;
	//setup.maxNumLetters = tx_setup.maxNumLetters;
	setup.maxNumLetters = maxlength;
	setup.fGapSize = 0.0f;
	setup.flags = flags;
	return UpdateTextBox(direct3D, &setup);
}

bool TextClass::UpdateTextBox(D3DClass* direct3D, TextSetup* setup)
{
	D3D11_MAPPED_SUBRESOURCE m_mappedsubresource;
	ZeroMemory(&m_mappedsubresource, sizeof(D3D11_MAPPED_SUBRESOURCE));
	VertexIndexList* mRawData = CreateVertexIndexList(direct3D->GetAspectRatio(), setup);

	direct3D->GetDeviceContext()->Map(m_vertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &m_mappedsubresource);
	memcpy(m_mappedsubresource.pData, &mRawData->VertexList[0], mRawData->VertexList.size() * sizeof(PTVertex));
	direct3D->GetDeviceContext()->Unmap(m_vertexBuffer, 0);

	delete mRawData;

	return true;
}

bool TextClass::UpdateTextBox(D3DClass* direct3D, float posX, float posY, float lettersize, std::string stext)
{
	return UpdateTextBox(direct3D,posX,posY,lettersize,stext,tx_setup.flags);
}


std::string TextClass::GetText()
{
	return text;
}

int TextClass::NumberOfLines()
{
	return numLines;
}

enum WordFlag
{
	Word_Flag_Upper = 0x0001,
	Word_Flag_Lower = 0x0002,
	Word_Flag_Math = 0x0004,
};

const float fIndexFactor = 0.7f;

struct LetterInfo
{
	int lttr;
	char flag;
	XMFLOAT2 fBorders;
/*	float xLength(float fAR, float fSize)
	{
		XMFLOAT4 v = FontInfo[lttr];
		float lttrx = fAR * 2 * fSize * (v.z - v.x + setup->fLetterGap) / (v.w - v.y);
		if ((flag & Word_Flag_Lower) || (flag & Word_Flag_Upper))
		{
			lttrx *= 0.5f;
		}
		return lttrx;
	}*/
	void CreateLetterMesh(VertexIndexList* rawdata, TextSetup* setup, float fLine, float fAR, float* pX,LetterInfo* prevLetter)
	{
		fBorders.y = -10.0f;
		if (prevLetter != 0)
		{
			//Put Lower and Upper letters below
			if (((flag & Word_Flag_Lower) && (prevLetter->flag & Word_Flag_Upper)) ||
				((flag & Word_Flag_Upper) && (prevLetter->flag & Word_Flag_Lower)))
			{
				prevLetter->fBorders.y = *pX;
				*pX = prevLetter->fBorders.x;
				fBorders.x = *pX; 
				fBorders.y = prevLetter->fBorders.y;
			}
			
			if (prevLetter->flag!=flag)
			{
				fBorders.x = *pX;
			}
			else
			{
				fBorders.x = prevLetter->fBorders.x;
			}
		}
		
		XMFLOAT4 v = FontInfo[lttr];
		float a = *pX;
		float b = 1.0f - 2.0f * (setup->posY + fLine * (setup->fGapSize + setup->letterSize)) - 2.0f * setup->letterSize;
		float c = a + fAR * 2.0f * setup->letterSize * (v.z - v.x) / (v.w - v.y);
		float d = 1.0f - 2.0f * (setup->posY + fLine * (setup->fGapSize + setup->letterSize));

		float z = 1.0f;
		if (flag & Word_Flag_Lower)
		{
			z = fIndexFactor;
			a = *pX;
			b= 1.0f - 2.0f * (setup->posY + fLine * (setup->fGapSize + setup->letterSize)) - 2.3f * setup->letterSize ;
			c = a + fIndexFactor * fAR * 2.0f * setup->letterSize * (v.z - v.x) / (v.w - v.y);
			d = 1.0f - 2.0f * (setup->posY + fLine * (setup->fGapSize + setup->letterSize))- (2.3f-2.0f*fIndexFactor) * setup->letterSize  ;
		}
		if (flag & Word_Flag_Upper)
		{
			z = fIndexFactor;
			a = *pX;
			b = 1.0f - 2.0f * (setup->posY + fLine * (setup->fGapSize + setup->letterSize)) + (0.3f-2.0f*fIndexFactor) * setup->letterSize;
			c = a + fIndexFactor * fAR * 2.0f * setup->letterSize * (v.z - v.x) / (v.w - v.y);
			d = 1.0f - 2.0f * (setup->posY + fLine * (setup->fGapSize + setup->letterSize)) + 0.3f * setup->letterSize;
		}

		float aa = a;
		float cc = c;
		float aaa = a;
		float ccc = c;

		if ((flag & Word_Flag_Math) && !bSpecialCharacter(lttr))
		{
			aa = a + 0.075f * z* setup->letterSize;
			cc = c + 0.075f * z* setup->letterSize;
			aaa = a - 0.075f * z * setup->letterSize;
			ccc = c - 0.075f * z * setup->letterSize;
		}

		rawdata->AddVertex(aaa, b, 0.0f, v.x, v.w);
		rawdata->AddVertex(ccc, b, 0.0f,
			v.z, v.w);
		rawdata->AddVertex(cc, d, 0.0f,
			v.z, v.y);
		rawdata->AddVertex(aa, d, 0.0f,
			v.x, v.y);
		*pX = c + z * fAR * 2.0f * setup->letterSize * setup->fLetterGap / (v.w - v.y);

		if (fBorders.y<*pX)
			fBorders.y = *pX;
	}
};

struct FormattedString
{
	std::vector<LetterInfo> s;
	void Add(int c, char flag) { LetterInfo li; li.lttr = c; li.flag = flag; s.push_back(li); };
	void Add(FormattedString* fs) { for (int i = 0; i < fs->s.size(); i++) { Add(fs->s[i].lttr, fs->s[i].flag); }; };
};

//Main function creating the mesh of the text from the setup
VertexIndexList* TextClass::CreateVertexIndexList(float fAspectRatio, TextSetup* setup)
{
	
	VertexIndexList* mRawData = new VertexIndexList;
	text = setup->text;
	mRawData->VertexList.clear();
	mRawData->IndexList.clear();
	int n = text.length();

	float fMaxWidth = 1000.0f;
	if (setup->flags & Text_Flag_WordWrap)
	{
		fMaxWidth = setup->maxWidth;
	}

	//Break the text into words.
	std::vector<FormattedString> sParceText;
	if (setup->flags & Text_Flag_MathMode)
	{
		bool bNoSpace = false;
		sParceText.resize(1);
		char currentflag=0;
		int i = 0;
		while ( i < n)
		{
			switch (text[i])
			{
			case ' ':
			{
				if (bNoSpace)
				{
					sParceText.back().Add(' ', currentflag);
				}
				else
				{
					sParceText.resize(sParceText.size() + 1);
				}
				break;
			}
			case '{':
			{
				bNoSpace = true;
				break;
			}
			case '^':
			{
				currentflag |= Word_Flag_Upper;
				break;
			}
			case '_':
			{
				currentflag |= Word_Flag_Lower;
				break;
			}
			case '}':
			{
				currentflag &= ~Word_Flag_Lower;
				currentflag &= ~Word_Flag_Upper;
				bNoSpace = false;
				break;
			}
			case '$'://mathmode
			{
				currentflag ^= Word_Flag_Math;
				//bNoSpace = !bNoSpace;
				break;
			}
			case '@'://commands
			{
				std::string scmd = "";
				++i;
				if (text[i] == '{' || text[i] == '}')
				{
					sParceText.back().Add(text[i], currentflag);
					break;
				}
				while (!(bSpecialCharacter(text[i])))
				{
					scmd += text[i];
					++i;
				}
				if (text[i] != ' ')
					--i;
				int chindex = ConvertCommandToInt(scmd);
				if (chindex == -1)//Unrecognized command
				{
					std::wstring wscmd(scmd.begin(), scmd.end());
					wscmd = L"Unrecognized command: " + wscmd;
					MessageBox(NULL, wscmd.c_str(), L"Error", MB_OK);
					break;
				}
				sParceText.back().Add(ConvertCommandToInt(scmd), currentflag);
				break;
			}
			default:
			{
				sParceText.back().Add(text[i], currentflag);
				break;
			}
			}
			++i;
		}
	}
	else
	{
		sParceText.resize(1);
		for (int i = 0; i < n; i++)
		{
			if (text[i] != ' ')
			{
				sParceText.back().Add(text[i], 0);
			}
			else
			{
				sParceText.resize(sParceText.size() + 1);
			}
		}
	}
	

	//Calculate word lengths to plan for wordwrapping
	std::vector<float> fWordLengths;
	fWordLengths.resize(sParceText.size());
	for (int i = 0; i < sParceText.size(); i++)
	{
		for (int j = 0; j < sParceText[i].s.size(); j++)
		{
			XMFLOAT4 v = FontInfo[sParceText[i].s[j].lttr];
			float lttrx= fAspectRatio * 2 * setup->letterSize * (v.z - v.x + setup->fLetterGap) / (v.w - v.y);
			if ((sParceText[i].s[j].flag & Word_Flag_Lower) || (sParceText[i].s[j].flag & Word_Flag_Upper))
			{
				lttrx *= fIndexFactor;
			}
			fWordLengths[i] += lttrx;
		}
	}
	XMFLOAT4 vSpaceInfo = FontInfo[' '];
	float fSpaceWidth= fAspectRatio * 2 * setup->letterSize * (vSpaceInfo.z - vSpaceInfo.x+setup->fLetterGap) / (vSpaceInfo.w - vSpaceInfo.y);

	std::vector<FormattedString> sLine;
	sLine.resize(1);
	std::vector<float> fLineLength;
	fLineLength.push_back(0.0f);

	int index = 0;
	int nCurrentIndex=0;
	while (index < sParceText.size())
	{
		if (fLineLength[nCurrentIndex] + fSpaceWidth + fWordLengths[index] < 2.0f*fMaxWidth)
		{
			sLine[nCurrentIndex].Add(' ', 0); 
			sLine[nCurrentIndex].Add(&sParceText[index]);
			fLineLength[nCurrentIndex] += fSpaceWidth + fWordLengths[index];
			index += 1;
		}
		else
		{
			sLine.resize(sLine.size() + 1);
			fLineLength.push_back(0.0f);
			nCurrentIndex += 1;
		}
	}
	std::vector<float> fx;
	for (int i = 0; i < sLine.size(); i++)
	{
		fx.push_back(2.0f * setup->posX - 1.0f);
	}

	if (setup->flags & Text_Flag_Center)
	{
		for (int i = 0; i < sLine.size(); i++)
		{
			fx[i] = 2.0f * setup->posX - 1.0f - fLineLength[i] * 0.5f;
		}
	}
	else if (setup->flags & Text_Flag_AlignRight)
	{
		for (int i = 0; i < sLine.size(); i++)
		{
			fx[i] = 2.0f * setup->posX - 1.0f - fLineLength[i];
		}
	}


	for (int l = 0; l < sLine.size(); l++)
	{
		sLine[l].s[0].fBorders.x = fx[l];
		for (int i=0;i<sLine[l].s.size();i++)
		{
			if (i > 0)
				sLine[l].s[i].CreateLetterMesh(mRawData, setup, l, fAspectRatio, &fx[l], &sLine[l].s[i - 1]);
			else
				sLine[l].s[i].CreateLetterMesh(mRawData, setup, l, fAspectRatio, &fx[l],0);
		}
	}

	BoundingBox.x = 100.0f;
	BoundingBox.y = -100.0f;
	BoundingBox.z = -100.0f;
	BoundingBox.w = 100.0f;

	for (int i = 0; i < mRawData->VertexList.size(); i++)
	{
		XMFLOAT3 v = mRawData->VertexList[i].Pos;
		if (v.x < BoundingBox.x)
		{
			BoundingBox.x = v.x;
		}
		if (v.y > BoundingBox.y)
		{
			BoundingBox.y = v.y;
		}
		if (v.x > BoundingBox.z)
		{
			BoundingBox.z = v.x;
		}
		if (v.y < BoundingBox.w)
		{
			BoundingBox.w = v.y;
		}
	}
	BoundingBox.x = (1.0f + BoundingBox.x) * 0.5f;
	BoundingBox.z = (1.0f + BoundingBox.z) * 0.5f;
	BoundingBox.y = (1.0f - BoundingBox.y) * 0.5f;
	BoundingBox.w = (1.0f - BoundingBox.w) * 0.5f;

//	BoundingBox.z = (fx+1.0f)*0.5f;

   //Add dummy vertices to have the desired length mlength
	for (int i = mRawData->VertexList.size() / 4; i <=setup->maxNumLetters; i++)
	{
		mRawData->AddVertex(-2.0f, -2.0f, -2.0f,
			0.0f, 0.0f);
		mRawData->AddVertex(-2.0f, -2.0f, -2.0f,
			0.0f, 0.0f);
		mRawData->AddVertex(-2.0f, -2.0f, -2.0f,
			0.0f, 0.0f);
		mRawData->AddVertex(-2.0f, -2.0f, -2.0f,
			0.0f, 0.0f);
	}
	for (int i = 0; i <=setup->maxNumLetters; i++)
	{
		mRawData->AddTriangle(4 * i + 2, 4 * i + 1, 4 * i);
		mRawData->AddTriangle(4 * i, 4 * i + 3, 4 * i + 2);
	}

	numLines = sLine.size();

	tx_setup = *setup;

	return mRawData;
}

int ConvertCommandToInt(std::string s)
{
	if (s.size() == 1) //characters have length 1
	{
		return s[0];
	}

	std::map<std::string, int>::iterator it;
	it=CommandToIndex.find(s);
	if (it != CommandToIndex.end())
		return it->second;
	else
		return -1;
}

bool bSpecialCharacter(int chr)
{
	if (('A' <= chr) && (chr <= 'Z'))
		return false;
	if (('a' <= chr) && (chr <= 'z'))
		return false;
	return true;
}

//Load the tex coordinates of characters in our font
bool LoadFontInfo(std::string filename)
{
	if (bFontInfoLoaded)
		return true;

	CommandToIndex.clear();

	std::ifstream file;
	file.open(filename);
	if (!file)
	{
		std::wstring wfilename(filename.begin(), filename.end());
		std::wstring warning = wfilename + L" cannot be opened.";
		MessageBox(NULL,warning.c_str(), L"Error.", MB_OK);
		return false;
	}

	int width, height, sizept;
	file >> width >> height >> sizept;
	lsize = (float)sizept / (float)height;

	int x, y, z, w; //first read coordiantes for space
	file >> x >> y >> z >> w;
	FontInfo[' '] = XMFLOAT4((float)x / (float)width,
		(float)y / (float)height,
		(float)z / (float)width,
		(float)w / (float)height);

	std::string c;
	int cmdCounter = 300;
	while (file >> c)
	{		
		file >> x >> y >> z >> w;
		int index = 0;
		if (c.size() == 1)
			index = c[0];
		else
		{
			++cmdCounter;
			index = cmdCounter;
			CommandToIndex.insert(std::pair<std::string, int>(c, cmdCounter));
		}
		FontInfo[index] = XMFLOAT4((float)x / (float)width,
								(float)y / (float)height,
								(float)z / (float)width,								
								(float)w / (float)height);
	}

	bFontInfoLoaded = true;

	return true;
}

TextSetup::TextSetup()
{
	posX = 0.0f;
	posY = 0.0f;
	fGapSize = 0.0f;
	text = "";
	fLetterGap = 0.0f;
	letterSize = 0.03f;
	maxNumLetters = 100.0f;
	maxWidth = 1.0f;
	flags = 0;
	fSharpness = 1.0f;
	color = XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f);
}
