#include "UIiconclass.h"

UIIconClass::UIIconClass()
{
	
}

bool UIIconClass::SetIcon(D3DClass* device, float posX, float posY, float width, float height, std::string texturefile, std::string shaderfile, std::string VSName, std::string PSName)
{
	VertexShader = FindVertexShaderInList(device->GetDevice(), false, VertexType::PT, shaderfile, VSName);
	PixelShader = FindPixelShaderInList(device->GetDevice(), shaderfile, PSName);

	if (texturefile!="")
		AddTexture(device, texturefile);

	float a = 2 * posX - 1.0f;
	float b = 1.0f - 2 * posY - 2 * height;
	float c = 2 * posX - 1.0f + 2 * width;
	float d = 1.0f - 2 * posY;
	PTVertex PTVertexList[4];
	PTVertexList[0].Pos = XMFLOAT3(a, b, 0.0f);
	PTVertexList[0].Tex= XMFLOAT2(0.0f, 1.0f);
	PTVertexList[1].Pos = XMFLOAT3(c, b, 0.0f);
	PTVertexList[1].Tex = XMFLOAT2(1.0f, 1.0f);
	PTVertexList[2].Pos = XMFLOAT3(c, d, 0.0f);
	PTVertexList[2].Tex = XMFLOAT2(1.0f, 0.0f);
	PTVertexList[3].Pos = XMFLOAT3(a, d, 0.0f);
	PTVertexList[3].Tex = XMFLOAT2(0.0f, 0.0f);

	WORD IndexList[6] = { 2,1,0,0,3,2 };
	BoundingBox = XMFLOAT4(posX, posY, posX+width, posY+height);


	nIndices = 6;
	nVertices = 4;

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

bool UIIconClass::SetIcon(D3DClass* device, UIImageDescription* idesc)
{
	if (!SetIcon(device,idesc->posX,idesc->posY,idesc->width,idesc->height,"",
		idesc->shaderfile,idesc->VSName,idesc->PSName))
		return false;

	for (int i = 0; i < idesc->texturelist.size(); i++)
	{
		if (!AddTexture(device, idesc->texturelist[i]))
			return false;
	}

	SetColor(idesc->params.color);
	SetTime(idesc->params.ftime);
	SetSharpness(idesc->params.fsharpness);
	SetTransparency(idesc->params.ftransparency);
	SetWorldMatrix(idesc->params.mWorld);
	IsTransparent(idesc->params.btransparent);

	return true;
}

bool UIIconClass::UpdatePosition(D3DClass* direct3D, float posX, float posY, float width, float height)
{
	D3D11_MAPPED_SUBRESOURCE m_mappedsubresource;
	ZeroMemory(&m_mappedsubresource, sizeof(D3D11_MAPPED_SUBRESOURCE));
	
	float a = 2*posX-1.0f;
	float b = 1.0f - 2 * posY - 2 * height;
	float c = 2*posX-1.0f + 2 * width;
	float d = 1.0f - 2 * posY;
	PTVertex PTVertexList[4];
	PTVertexList[0].Pos = XMFLOAT3(a, b, 0.0f);
	PTVertexList[0].Tex = XMFLOAT2(0.0f, 1.0f);
	PTVertexList[1].Pos = XMFLOAT3(c, b, 0.0f);
	PTVertexList[1].Tex = XMFLOAT2(1.0f, 1.0f);
	PTVertexList[2].Pos = XMFLOAT3(c, d, 0.0f);
	PTVertexList[2].Tex = XMFLOAT2(1.0f, 0.0f);
	PTVertexList[3].Pos = XMFLOAT3(a, d, 0.0f);
	PTVertexList[3].Tex = XMFLOAT2(0.0f, 0.0f);

	WORD IndexList[6] = { 2,1,0,0,3,2 };
	BoundingBox = XMFLOAT4(posX, posY, posX + width, posY + height);

	direct3D->GetDeviceContext()->Map(m_vertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &m_mappedsubresource);
	memcpy(m_mappedsubresource.pData, &PTVertexList[0], 4 * sizeof(PTVertex));
	direct3D->GetDeviceContext()->Unmap(m_vertexBuffer, 0);

	return true;
}

bool UIIconClass::UpdatePosition(D3DClass* direct3D, XMFLOAT2 corners[4])
{
	D3D11_MAPPED_SUBRESOURCE m_mappedsubresource;
	ZeroMemory(&m_mappedsubresource, sizeof(D3D11_MAPPED_SUBRESOURCE));

	PTVertex PTVertexList[4];
	for (int i = 0; i < 4; i++)
	{
		PTVertexList[i].Pos = XMFLOAT3(2.0f*corners[i].x-1.0f, 1.0f-2.0f*corners[i].y, 0.0f);
	}
	PTVertexList[0].Tex = XMFLOAT2(0.0f, 1.0f);
	PTVertexList[1].Tex = XMFLOAT2(1.0f, 1.0f);
	PTVertexList[2].Tex = XMFLOAT2(1.0f, 0.0f);
	PTVertexList[3].Tex = XMFLOAT2(0.0f, 0.0f);

	WORD IndexList[6] = { 2,1,0,0,3,2 };
	BoundingBox = XMFLOAT4(corners[0].x, corners[0].y,corners[0].x, corners[0].y);
	for (int i = 1; i < 4; i++)
	{
		if (corners[i].x < BoundingBox.x)
			BoundingBox.x = corners[i].x;
		if (corners[i].y < BoundingBox.y)
			BoundingBox.y = corners[i].y;
		if (corners[i].x > BoundingBox.z)
			BoundingBox.z = corners[i].x;
		if (corners[i].y > BoundingBox.w)
			BoundingBox.w = corners[i].y;
	}

	direct3D->GetDeviceContext()->Map(m_vertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &m_mappedsubresource);
	memcpy(m_mappedsubresource.pData, &PTVertexList[0], 4 * sizeof(PTVertex));
	direct3D->GetDeviceContext()->Unmap(m_vertexBuffer, 0);

	return true;
}

