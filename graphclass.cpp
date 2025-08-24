#include "graphclass.h"
#include <fstream>
#include <sstream>

void GraphClass::FitToBox(XMFLOAT4 box)
{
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

	float sx = (box.z - box.x) / (BoundingBox.z - BoundingBox.x);
	float sy = (box.w - box.y) / (BoundingBox.w - BoundingBox.y);
	float tx = box.x - sx * BoundingBox.x;
	float ty = box.y - sy * BoundingBox.y;

	for (int i = 0; i < VertexList.size(); i++)
	{
		VertexList[i].x = sx * VertexList[i].x + tx;
		VertexList[i].y = sy * VertexList[i].y + ty;
	}
}

bool GraphClass::LoadDataFromFile(std::string filename)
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
	IndexList.clear();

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
		else if (w == "e")
		{
			int a, b;
			isline >> a >> b;
			IndexList.push_back(a);
			IndexList.push_back(b);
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
			IndexList.push_back(k);
			IndexList.push_back(k + 1);
			IndexList.push_back(k + 1);
			IndexList.push_back(k + 2);
			IndexList.push_back(k + 2);
			IndexList.push_back(k + 3);
			IndexList.push_back(k + 3);
			IndexList.push_back(k);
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
				IndexList.push_back(k + i);
				IndexList.push_back((i + 1) % n + k);
			}
		}
		else if (w == "edge")
		{
			float x, y, z, w;
			isline >> x >> y >> z >> w;
			int k = VertexList.size();
			IndexList.push_back(k);
			IndexList.push_back(k + 1);
			VertexList.push_back(XMFLOAT2(x, y));
			VertexList.push_back(XMFLOAT2(z, w));
		}
	}

	file.close();

	return true;
}

GraphClass::GraphClass()
{
	m_topology = D3D10_PRIMITIVE_TOPOLOGY_LINELIST;
}

bool GraphClass::Initialize(ID3D11Device* device)
{
	VertexShader = FindVertexShaderInList(device, false, VertexType::PT, "UI/iconshader.fx", "VS");
	PixelShader = FindPixelShaderInList(device, "UI/iconshader.fx", "PSUniColor");

	std::vector<PTVertex> PTVertexList;
	for (int i = 0; i < VertexList.size(); i++)
	{
		PTVertex v;
		v.Pos = XMFLOAT3(2.0f*VertexList[i].x-1.0f, 1.0f-2.0f*VertexList[i].y, 0.0f);
		v.Tex = XMFLOAT2(0.0f, 0.0f);
		PTVertexList.push_back(v);
	}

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

	nIndices = IndexList.size();
	nVertices = VertexList.size();

	if (!InitializeConstantBuffer(device))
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
	hr = device->CreateBuffer(&bd, &InitData, &m_vertexBuffer);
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
	hr = device->CreateBuffer(&bd, &InitData, &m_indexBuffer);
	if (FAILED(hr))
	{
		MessageBox(NULL, L"Index buffer cannot be initialized.", L"Error", MB_OK);
		return false;
	}

	return true;
}

bool GraphClass::Initialize(ID3D11Device* device, XMFLOAT4 box)
{
	FitToBox(box);
	return Initialize(device);
}

bool GraphClass::LoadFromFile(ID3D11Device* device, std::string filename)
{
	bool hresult;
	hresult=LoadDataFromFile(filename);
	if (!hresult)
		return false;
	
	return Initialize(device);
}

bool GraphClass::LoadFromFile(ID3D11Device* device, std::string filename, XMFLOAT4 box)
{
	bool hresult;
	hresult = LoadDataFromFile(filename);
	if (!hresult)
		return false;

	FitToBox(box);
	return Initialize(device);
}


