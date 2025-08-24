#include "quadclass.h"
#include "globalvariables.h"

//QuadClass

QuadClass::QuadClass()
{
	Attributes.mWorld = XMMatrixIdentity();
	Attributes.vLightColor = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
	Attributes.texel = XMFLOAT2(0.0f,0.0f);
}


bool QuadClass::LoadShadersFromFile(ID3D11Device* device, std::string filename, std::string vsname, std::string psname)
{

	VertexShader = FindVertexShaderInList(device, false,VertexType::PT, filename, vsname);
	PixelShader = FindPixelShaderInList(device, filename, psname);

	return true;
}

bool QuadClass::Initialize(D3DClass* device, XMFLOAT4 pos, std::string filename, std::string vsname, std::string psname)
{
	rect = pos;
	PTVertex mRawData[4];
	nVertices = 4;
	mRawData[0].Pos = XMFLOAT3(pos.x, pos.y, 0.0f);
	mRawData[0].Tex = XMFLOAT2(0.0f, 1.0f);
	mRawData[1].Pos = XMFLOAT3(pos.z, pos.y, 0.0f);
	mRawData[1].Tex = XMFLOAT2(1.0f, 1.0f);
	mRawData[2].Pos = XMFLOAT3(pos.z, pos.w, 0.0f);
	mRawData[2].Tex = XMFLOAT2(1.0f, 0.0f);
	mRawData[3].Pos = XMFLOAT3(pos.x, pos.w, 0.0f);
	mRawData[3].Tex = XMFLOAT2(0.0f, 0.0f);

	nIndices = 6;
	WORD IndexList[6] = { 2,1,0,0,3,2 };

	//create vertex buffer
	D3D11_BUFFER_DESC bd;
	D3D11_SUBRESOURCE_DATA InitData;
	HRESULT hr;

	ZeroMemory(&InitData, sizeof(InitData));
	ZeroMemory(&bd, sizeof(bd));
	bd.Usage = D3D11_USAGE_DEFAULT;
	bd.ByteWidth = sizeof(PTVertex) * nVertices;
	InitData.pSysMem = &mRawData[0];
	InitData.SysMemPitch = 0;
	InitData.SysMemSlicePitch = 0;
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd.CPUAccessFlags = 0;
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
	bd.ByteWidth = sizeof(WORD) * nIndices;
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

	//load shaders

	VertexShader = FindVertexShaderInList(device->GetDevice(), false, VertexType::PT, filename, vsname);
	PixelShader = FindPixelShaderInList(device->GetDevice(), filename, psname);

	//initialize constant buffer
	ZeroMemory(&bd, sizeof(bd));
	bd.Usage = D3D11_USAGE_DEFAULT;
	bd.ByteWidth = sizeof(ConstantBufferPostprocess);
	bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	bd.CPUAccessFlags = 0;
	hr = device->GetDevice()->CreateBuffer(&bd, NULL, &m_ConstantBuffer);
	if (FAILED(hr))
	{
		return false;
	}

	device->GetDeviceContext()->UpdateSubresource(m_ConstantBuffer, 0, NULL, &Attributes, 0, 0);

	return true;
}

void QuadClass::Shutdown()
{
	if (m_vertexBuffer)
	{
		m_vertexBuffer->Release();
		m_vertexBuffer = 0;
	}
	if (m_indexBuffer)
	{
		m_indexBuffer->Release();
		m_indexBuffer = 0;
	}
	if (m_ConstantBuffer)
	{
		m_ConstantBuffer->Release();
		m_ConstantBuffer = 0;
	}
	for (int i = 0; i < textures.size(); i++)
	{
		GlobalTextureList->Remove(textures[i]);
	}
}

void QuadClass::SetTexture(int id, ID3D11ShaderResourceView* tx)
{
	if (id < textures.size())
	{
		textures[id] = tx;
	}
	else
	{
		textures.push_back(tx);
	}
}

void QuadClass::Draw(ID3D11DeviceContext* deviceContext)
{
	deviceContext->IASetPrimitiveTopology(D3D10_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	deviceContext->VSSetShader(VertexShader->GetShader(), NULL, 0);
	deviceContext->VSSetConstantBuffers(0, 1, &m_ConstantBuffer);
	deviceContext->PSSetShader(PixelShader->GetShader(), NULL, 0);
	deviceContext->PSSetConstantBuffers(0, 1, &m_ConstantBuffer);
	deviceContext->GSSetShader(NULL, NULL, 0);
	deviceContext->HSSetShader(NULL, NULL, 0);
	deviceContext->DSSetShader(NULL, NULL, 0);
	if (textures.size() > 0)
	{
		deviceContext->PSSetShaderResources(0, textures.size(), &textures[0]);
	}
	deviceContext->IASetInputLayout(VertexShader->GetVertexLayout());

	//Set vertex buffer

	UINT offset = 0;
	UINT stride = sizeof(PTVertex);
	deviceContext->IASetVertexBuffers(0, 1, &m_vertexBuffer, &stride, &offset);

	// Set index buffer
	deviceContext->IASetIndexBuffer(m_indexBuffer, DXGI_FORMAT_R16_UINT, 0);

	//Draw
	deviceContext->DrawIndexed(nIndices, 0, 0);
}