#include "polygonclass.h"
#include <fstream>
#include <sstream>
#include "globalvariables.h"

//-------------------------------
//Some math
//-------------------------------

XMFLOAT2 NormalizeVector(XMFLOAT2 v)
{
	float d = sqrt(v.x * v.x + v.y * v.y);
	return XMFLOAT2(v.x / d, v.y / d);
}

bool bSegmentIntersect(XMFLOAT2 A, XMFLOAT2 B, XMFLOAT2 X, XMFLOAT2 Y)
{
	//Check if they are close to parallel
	float r = (B.x - A.x) * (Y.y - X.y) - (B.y - A.y) * (Y.x - X.x);
	if (r < 0.0001f)
		return false;

	float t, u;

	u = ((X.x - A.x) * (B.y - A.y) - (X.y - A.y) * (B.x - A.x)) / ((X.x - Y.x) * (B.y - A.y) - (X.y - Y.y) * (B.x - A.x));
	t = ((X.x - A.x) * (X.y - Y.y) - (X.y - A.y) * (X.x - Y.x)) / ((B.x - A.x) * (X.y - Y.y) - (B.y - A.y) * (X.x - Y.x));

	if (u < 0 || u>1 || t < 0 || t>1)
		return false;

	return true;
}

//---------------------
//PolygonDataClass
//----------------------

PolygonDataClass::PolygonDataClass()
{
	OptionFlags = 0;
	InputFlags = 0;
	shaderfile = "UI/iconshader.fx";
	VSName = "VS";
	PSName = "PSPolygon";
	texturelist.push_back("Slides/Paper.png");
	fThickness = fPolyDefaultThickness;
	fBottom = 0.0f;
	color = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
}

bool PolygonDataClass::LoadFromFile(std::string filename)
{
	std::ifstream file;
	file.open(filename);
	std::wstring wfilename(filename.begin(), filename.end());
	if (!file)
	{
		std::wstring warning = wfilename + L" cannot be opened.";
		MessageBox(NULL, warning.c_str(), L"Error", MB_OK);
		return false;
	}

	VertexList.clear();

	std::string line;
	while (std::getline(file, line))
	{
		std::istringstream isline(line);
		std::string w;
		isline >> w;
		if (w == "v")
		{
			float x, y;
			isline >> x >> y;
			VertexList.push_back(XMFLOAT2(x, y));
		}
		else if (w == "rect")
		{
			float x, y, z, w;
			isline >> x >> y >> z >> w;
			int k = VertexList.size();
			VertexList.push_back(XMFLOAT2(x, y));
			VertexList.push_back(XMFLOAT2(x, w));
			VertexList.push_back(XMFLOAT2(z, w));
			VertexList.push_back(XMFLOAT2(z, y));
		}
		else if (w == "poly")
		{
			int n;
			isline >> n;
			int k = VertexList.size();
			for (int i = 0; i < n; i++)
			{
				float x, y;
				isline >> x >> y;
				VertexList.push_back(XMFLOAT2(x, y));
			}
		}
		else if (w == "thickness")
		{
			isline >> fThickness;
		}
		else if (w == "solid")
		{
			OptionFlags = OptionFlags | Polygon_Flag_Solid;
		}
	}

	file.close();
	return true;
}


//--------------------------------
//PolygonClass
//-------------------------------

bool PolygonClass::bInside(float a, float b)
{
	int counter = 0;
	float x = rand01();
	float y = rand01();

	for (int i = 0; i < VertexList.size(); i++)
	{
		XMFLOAT2 P = VertexList[i];
		P.x -= a;
		P.y -= b;
		XMFLOAT2 Q = VertexList[(i + 1) % VertexList.size()];
		Q.x -= a;
		Q.y -= b;
		float a = (x * Q.y - y * Q.x) / (P.x * Q.y - P.y * Q.x);
		float b = (x * P.y - y * P.x) / (Q.x * P.y - Q.y * P.x);
		float t = 1.0f / (a + b);
		float u = t * a;
		counter += (t > 0.0f) * (u > 0.0f) * (u < 1.0f);
		//t*x=u*px+(1-u)*qx
		//t*y=u*py+(1-u)*qy
		//t(x*qy-y*qx)/(px*qy-py*qx)=u
		//t(x*py-y*px)/(qx*py-qy*px)=1-u

	}
	return (counter % 2);
}

PolygonClass::PolygonClass()
{
	fThickness = 0.01f;
	OptionFlags = 0;
	InputFlags = 0;
	bOnDrag = false;
	vTrans = XMFLOAT2(0.0f, 0.0f);
}


bool PolygonClass::Initialize(D3DClass* device, PolygonDataClass* data)
{
	VertexShader = FindVertexShaderInList(device->GetDevice(), false, VertexType::PT, data->shaderfile, data->VSName);
	PixelShader = FindPixelShaderInList(device->GetDevice(), data->shaderfile, data->PSName);
	for (int i = 0; i < data->texturelist.size(); i++)
		AddTexture(device, data->texturelist[i]);

	OptionFlags = data->OptionFlags;
	InputFlags = data->InputFlags;
	SetColor(data->color);
	int n = data->VertexList.size();

	if (OptionFlags & Polygon_Flag_FitToBox)
	{
		float r = data->box.z - data->box.x;
		float q = data->box.w - data->box.y;
		for (int i = 0; i < n; i++)
		{
			XMFLOAT2 v = XMFLOAT2(data->VertexList[i].x * r + data->box.x, data->VertexList[i].y * q + data->box.y);
			VertexList.push_back(v);
		}
		fBottom = data->fBottom * q + data->box.y;
	}
	else if (OptionFlags & Polygon_Flag_FitToVertical)
	{
		float q = data->box.w - data->box.y;
		float r = q * device->GetAspectRatio();
		for (int i = 0; i < n; i++)
		{
			XMFLOAT2 v = XMFLOAT2(data->VertexList[i].x * r + data->box.x, data->VertexList[i].y * q + data->box.y);
			VertexList.push_back(v);
		}
		fBottom = data->fBottom * q + data->box.y;
	}
	else
	{
		for (int i = 0; i < n; i++)
		{
			VertexList.push_back(data->VertexList[i]);
		}
		fBottom = data->fBottom;
	}
	fThickness = data->fThickness;

	std::vector<PTVertex> PTVertexList;
	std::vector<WORD> IndexList;

	if (OptionFlags & Polygon_Flag_EdgeList)
	{
		for (int i = 0; i < VertexList.size() / 2; i++)
		{
			PTVertex v1, v2, w1, w2;
			XMFLOAT2 a = VertexList[2 * i];
			XMFLOAT2 b = VertexList[2 * i + 1];
			XMFLOAT2 d = XMFLOAT2(a.y - b.y, b.x - a.x);
			XMFLOAT2 nd = NormalizeVector(d);
			float r = 0.5f * fThickness;
			v1.Pos = XMFLOAT3(2.0f * (a.x + device->GetAspectRatio() * r * nd.x) - 1.0f, 1.0f - 2.0f * (a.y + r * nd.y), 0.0f);
			v1.Tex = XMFLOAT2(0.0f, 0.0f);
			v2.Pos = XMFLOAT3(2.0f * (a.x - device->GetAspectRatio() * r * nd.x) - 1.0f, 1.0f - 2.0f * (a.y - r * nd.y), 0.0f);
			v2.Tex = XMFLOAT2(0.0f, 0.0f);

			w1.Pos = XMFLOAT3(2.0f * (b.x + device->GetAspectRatio() * r * nd.x) - 1.0f, 1.0f - 2.0f * (b.y + r * nd.y), 0.0f);
			w1.Tex = XMFLOAT2(0.0f, 0.0f);
			w2.Pos = XMFLOAT3(2.0f * (b.x - device->GetAspectRatio() * r * nd.x) - 1.0f, 1.0f - 2.0f * (b.y - r * nd.y), 0.0f);
			w2.Tex = XMFLOAT2(0.0f, 0.0f);
			PTVertexList.push_back(v1);
			PTVertexList.push_back(v2);
			PTVertexList.push_back(w1);
			PTVertexList.push_back(w2);

			IndexList.push_back(4 * i); IndexList.push_back(4 * i + 1); IndexList.push_back(4 * i + 2);
			IndexList.push_back(4 * i + 1); IndexList.push_back(4 * i + 3); IndexList.push_back(4 * i + 2);
			IndexList.push_back(4 * i + 1); IndexList.push_back(4 * i); IndexList.push_back(4 * i + 2);
			IndexList.push_back(4 * i + 3); IndexList.push_back(4 * i + 1); IndexList.push_back(4 * i + 2);
		}
	}
	else
	{
		for (int i = 0; i < VertexList.size(); i++)
		{
			PTVertex v, w;
			if ((OptionFlags & Polygon_Flag_Closed) || (i > 0 && i < VertexList.size() - 1))
			{
				XMFLOAT2 a = VertexList[(n + i - 1) % n];
				XMFLOAT2 b = VertexList[i % n];
				XMFLOAT2 c = VertexList[(i + 1) % n];
				XMFLOAT2 d = XMFLOAT2(a.x - b.x, a.y - b.y);
				XMFLOAT2 nd = NormalizeVector(d);
				XMFLOAT2 e = XMFLOAT2(c.x - b.x, c.y - b.y);
				XMFLOAT2 ne = NormalizeVector(e);
				XMFLOAT2 f = XMFLOAT2(nd.x + ne.x, nd.y + ne.y);
				XMFLOAT2 nf = NormalizeVector(f);
				float r = 0.5f * fThickness / sqrt(1.0f - (nf.x * ne.x + nf.y * ne.y) * (nf.x * ne.x + nf.y * ne.y));
				v.Pos = XMFLOAT3(2.0f * (b.x + device->GetAspectRatio() * r * nf.x) - 1.0f, 1.0f - 2.0f * (b.y + r * nf.y), 0.0f);
				v.Tex = XMFLOAT2(0.0f, 0.0f);
				w.Pos = XMFLOAT3(2.0f * (b.x - device->GetAspectRatio() * r * nf.x) - 1.0f, 1.0f - 2.0f * (b.y - r * nf.y), 0.0f);
				w.Tex = XMFLOAT2(0.0f, 0.0f);
			}
			else
			{
				XMFLOAT2 b, c;
				if (i == 0)
				{
					b = VertexList[0];
					c = VertexList[1];
				}
				else
				{
					b = VertexList[VertexList.size() - 1];
					c = VertexList[VertexList.size() - 2];
				}
				XMFLOAT2 e = XMFLOAT2(c.y - b.y, -(c.x - b.x));
				XMFLOAT2 ne = NormalizeVector(e);
				float r = 0.5f * fThickness;
				v.Pos = XMFLOAT3(2.0f * (b.x + device->GetAspectRatio() * r * ne.x) - 1.0f, 1.0f - 2.0f * (b.y + r * ne.y), 0.0f);
				v.Tex = XMFLOAT2(0.0f, 0.0f);
				w.Pos = XMFLOAT3(2.0f * (b.x - device->GetAspectRatio() * r * ne.x) - 1.0f, 1.0f - 2.0f * (b.y - r * ne.y), 0.0f);
				w.Tex = XMFLOAT2(0.0f, 0.0f);
			}
			PTVertexList.push_back(v);
			PTVertexList.push_back(w);
			if ((OptionFlags & Polygon_Flag_Closed) || i < VertexList.size() - 1)
			{
				WORD j = (i + 1) % n;
				IndexList.push_back(2 * i); IndexList.push_back(2 * i + 1); IndexList.push_back(2 * j);
				IndexList.push_back(2 * i); IndexList.push_back(2 * i + 1); IndexList.push_back(2 * j + 1);

				IndexList.push_back(2 * j); IndexList.push_back(2 * i + 1); IndexList.push_back(2 * j + 1);
				IndexList.push_back(2 * j); IndexList.push_back(2 * i); IndexList.push_back(2 * j + 1);

				IndexList.push_back(2 * i); IndexList.push_back(2 * j); IndexList.push_back(2 * i + 1);
				IndexList.push_back(2 * i); IndexList.push_back(2 * j + 1); IndexList.push_back(2 * i + 1);

				IndexList.push_back(2 * j); IndexList.push_back(2 * j + 1); IndexList.push_back(2 * i + 1);
				IndexList.push_back(2 * j); IndexList.push_back(2 * j + 1); IndexList.push_back(2 * i);
			}
		}

		if (OptionFlags & Polygon_Flag_Solid)
		{
			for (int i = 0; i < VertexList.size(); i++)
			{
				PTVertex v;
				v.Pos= XMFLOAT3(2.0f * VertexList[i].x - 1.0f, 1.0f - 2.0f * VertexList[i].y, 0.0f);
				v.Tex =XMFLOAT2( 1.0f,0.0f);
				PTVertexList.push_back(v);
			}
			if (OptionFlags & Polygon_Flag_Solid)
			{
				//triangulation
				std::vector<std::pair<int, XMFLOAT2>> VX;
				for (int i = 0; i < VertexList.size(); i++)
				{
					std::pair<int, XMFLOAT2> z; z.first = 2 * n + i; z.second = VertexList[i];
					VX.push_back(z);
				}
				while (VX.size() > 3)
				{
					for (int i = 0; i < VX.size(); i++)
					{
						XMFLOAT2 v = VX[(i - 1 + VX.size()) % VX.size()].second;
						XMFLOAT2 w = VX[(i + 1) % VX.size()].second;
						if (!bInside((v.x + w.x) * 0.5f, (v.y + w.y) * 0.5f))
							continue;
						if (VX.size() == 4)
						{
							IndexList.push_back(VX[i].first);
							IndexList.push_back(VX[(i - 1 + VX.size()) % VX.size()].first);
							IndexList.push_back(VX[(i + 1) % VX.size()].first);

							IndexList.push_back(VX[(i - 1 + VX.size()) % VX.size()].first);
							IndexList.push_back(VX[i].first);
							IndexList.push_back(VX[(i + 1) % VX.size()].first);

							VX.erase(VX.begin() + i);
							break;
						}
						bool bfound = false;
						for (int j = i + 2; j < VX.size() + i - 2; j++)
						{
							XMFLOAT2 A = VX[j % VX.size()].second;
							XMFLOAT2 B = VX[(j + 1) % VX.size()].second;
							if (bSegmentIntersect(v, w, A, B))
							{
								bfound=true;
								//break;
							}
						}
						if (!bfound)
						{
							IndexList.push_back(VX[i].first); 
							IndexList.push_back(VX[(i - 1 + VX.size()) % VX.size()].first);
							IndexList.push_back(VX[(i + 1) % VX.size()].first);

							IndexList.push_back(VX[(i - 1 + VX.size()) % VX.size()].first);
							IndexList.push_back(VX[i].first);
							IndexList.push_back(VX[(i + 1) % VX.size()].first);

							VX.erase(VX.begin() + i);
							break;
						}
					}
				}
				IndexList.push_back(VX[0].first);
				IndexList.push_back(VX[1].first);
				IndexList.push_back(VX[2].first);
				IndexList.push_back(VX[0].first);
				IndexList.push_back(VX[2].first);
				IndexList.push_back(VX[1].first);

			}
		}
		else if (OptionFlags & Polygon_Flag_BelowArea)
		{
			for (int i = 0; i < VertexList.size(); i++)
			{
				PTVertex v;
				if (PTVertexList[2 * i].Pos.y < PTVertexList[2 * i + 1].Pos.y)
					v = PTVertexList[2 * i];
				else
					v = PTVertexList[2 * i + 1];
				v.Tex.x = 1.0f;
				PTVertexList.push_back(v);
				PTVertex w = v;
				w.Pos.y = 1.0f - 2.0f * fBottom;
				PTVertexList.push_back(w);
			}
			for (int i = 0; i < VertexList.size() - 1; i++)
			{
				IndexList.push_back(2 * n + 2 * i); IndexList.push_back(2 * n + 2 * i + 1); IndexList.push_back(2 * n + 2 * i + 2);
				IndexList.push_back(2 * n + 2 * i);  IndexList.push_back(2 * n + 2 * i + 2); IndexList.push_back(2 * n + 2 * i + 1);
				IndexList.push_back(2 * n + 2 * i + 2); IndexList.push_back(2 * n + 2 * i + 3); IndexList.push_back(2 * n + 2 * i + 1);
				IndexList.push_back(2 * n + 2 * i + 2); IndexList.push_back(2 * n + 2 * i + 1); IndexList.push_back(2 * n + 2 * i + 3);
			}
		}
	}

	BoundingBox = CalculateBoundingBox();
	nIndices = IndexList.size();
	nVertices = PTVertexList.size();

	if (!InitializeConstantBuffer(device->GetDevice()))
		return false;

	//Let us initialize vertex and index buffers. We want to set these dynamic.
	D3D11_BUFFER_DESC bd;
	D3D11_SUBRESOURCE_DATA InitData;
	HRESULT hr;

	ZeroMemory(&InitData, sizeof(InitData));
	ZeroMemory(&bd, sizeof(bd));
	bd.Usage = D3D11_USAGE_DYNAMIC;
	bd.ByteWidth = sizeof(PTVertex) * numVertices();
	InitData.pSysMem = &PTVertexList[0];
	InitData.SysMemPitch = 0;
	InitData.SysMemSlicePitch = 0;
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	hr = device->GetDevice()->CreateBuffer(&bd, &InitData, &m_vertexBuffer);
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
	InitData.pSysMem = &IndexList[0];
	InitData.SysMemPitch = 0;
	InitData.SysMemSlicePitch = 0;
	hr = device->GetDevice()->CreateBuffer(&bd, &InitData, &m_indexBuffer);
	if (FAILED(hr))
	{
		MessageBox(NULL, L"Index buffer cannot be initialized.", L"Error", MB_OK);
		return false;
	}

	return true;
}


void PolygonClass::SetLineThickness(float f)
{
	fThickness = f;
}

void PolygonClass::SetBottom(float f)
{
	fBottom = f;
}

XMFLOAT4 PolygonClass::CalculateBoundingBox()
{
	XMFLOAT4 BoundingBox;
	BoundingBox.x = VertexList[0].x;
	BoundingBox.y = VertexList[0].y;
	BoundingBox.z = VertexList[0].x;
	BoundingBox.w = VertexList[0].y;

	for (int i = 1; i < VertexList.size(); i++)
	{
		if (VertexList[i].x < BoundingBox.x)
			BoundingBox.x = VertexList[i].x;
		if (VertexList[i].y < BoundingBox.y)
			BoundingBox.y = VertexList[i].y;
		if (VertexList[i].x > BoundingBox.z)
			BoundingBox.z = VertexList[i].x;
		if (VertexList[i].y > BoundingBox.w)
			BoundingBox.w = VertexList[i].y;
	}
	if (OptionFlags & Polygon_Flag_BelowArea)
		BoundingBox.w = fBottom;

	return BoundingBox;
}

bool PolygonClass::bOnMouseMove(InputClass* m_input)
{
	int x, y;
	m_input->GetMouseLocation(x, y);
	float px = (float)x / (float)m_input->m_screenWidth-vTrans.x;
	float py = (float)y / (float)m_input->m_screenHeight-vTrans.y;
	
	//return IsInBoundingBox(px, py);

	if (!IsInBoundingBox(px,py))
		return false;

	if (OptionFlags & Polygon_Flag_BelowArea)
	{
		for (int i = 0; i < VertexList.size() - 1; i++)
		{
			if ((VertexList[i].x<px && px<VertexList[i + 1].x)|| (VertexList[i].x > px && px > VertexList[i + 1].x))
			{
				float s = (px - VertexList[i].x) / (VertexList[i + 1].x - VertexList[i].x);
				float sy = VertexList[i].y + s * (VertexList[i + 1].y - VertexList[i].y);
				if (sy < py)
					return true;
				else
					return false;
			}
		}
	}
	else if (OptionFlags & Polygon_Flag_Closed)
	{
		return bInside(px, py);
	}
	else
	{
		for (int i = 0; i < VertexList.size() - 1; i++)
		{
			XMFLOAT2 P = VertexList[i];
			XMFLOAT2 Q = VertexList[i + 1];

			float d = abs((px - P.x) * (py - Q.y) - (px - Q.x) * (py - P.y));
			d = d / sqrt((P.x - Q.x) * (P.x - Q.x) + (P.y - Q.y) * (P.y - Q.y));
			if (d < fThickness)
				return true;
		}
	}
	return false;
}

void PolygonClass::HandleInput(InputClass* input)
{
	if (bHidden)
		return;
	if ((InputFlags & (Polygon_Flag_LightUp | Polygon_Flag_Dragable))  == 0)
		return;

	bool bOMM = bOnMouseMove(input);
	if (InputFlags & Polygon_Flag_LightUp)
	{
		SetColor(GetColor().x,GetColor().y,GetColor().z,max(0.0f, min(0.5f, GetColor().w + (2.0f*(float)bOMM - 1.0f) * deltaTime)));
	}

	if (bOMM && input->IsLeftMouseClick())
	{
		bOnDrag = true;
	}
	if (!input->IsLeftMouseDown())
	{
		bOnDrag = false;
	}

	if (bOnDrag && (InputFlags & Polygon_Flag_Dragable))
	{
		int a, b;
		input->GetMouseLocationChange(a, b);
		vTrans.x += (float)a / input->m_screenWidth;
		vTrans.y += (float)b / input->m_screenHeight;
		SetWorldMatrix(XMMatrixTranslation(2.0f*vTrans.x,-2.0f*vTrans.y,0));
	}
}

//--------------------------------------------------------------------------
//some extra functions

PolygonClass* Delaunay(D3DClass* device, PolygonDataClass* data)
{
	PolygonClass* pc = new PolygonClass;
	PolygonDataClass pdata;
	pdata.box = data->box;
	pdata.color = data->color;
	pdata.fThickness = data->fThickness;
	pdata.PSName = data->PSName;
	pdata.VSName = data->VSName;
	pdata.shaderfile = data->shaderfile;
	pdata.InputFlags = 0;
	pdata.OptionFlags = (data->OptionFlags & Polygon_Flag_FitToBox) | (data->OptionFlags & Polygon_Flag_FitToVertical) | Polygon_Flag_EdgeList;
	for (int i = 0; i < data->texturelist.size(); i++)
	{
		pdata.texturelist.push_back(data->texturelist[i]);
	}
	
	int n = data->VertexList.size();
	for (int i = 0; i < n - 1; i++)
	{
		for (int j = i + 1; j < n; j++)
		{
			XMFLOAT2 c = XMFLOAT2(0.5f * (data->VertexList[i].x + data->VertexList[j].x), 0.5f * (data->VertexList[i].y + data->VertexList[j].y));
			float r = (data->VertexList[i].x - c.x) * (data->VertexList[i].x - c.x) + (data->VertexList[i].y - c.y) * (data->VertexList[i].y - c.y);
			bool found = false;
			for (int k = 0; k < n; k++)
			{
				if (k != i && k != j)
				{
					float q= (data->VertexList[k].x - c.x) * (data->VertexList[k].x - c.x) + (data->VertexList[k].y - c.y) * (data->VertexList[k].y - c.y);
					if (q < r)
					{
						found = true;
						break;
					}
				}
			}
			if (!found)
			{
				pdata.VertexList.push_back(data->VertexList[i]);
				pdata.VertexList.push_back(data->VertexList[j]);
			}
		}
	}
	

	pc->Initialize(device, &pdata);
	return pc;
}
