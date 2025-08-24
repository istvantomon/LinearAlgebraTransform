#include "UIclass.h"
#include "globalvariables.h"

UIClass::UIClass()
{
	Attributes.btransparent = true;
	Attributes.fsharpness = 1.0f;
	Attributes.ftransparency= 1.0f;
	Attributes.mWorld = XMMatrixIdentity();
	Attributes.color = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
	Attributes.ftime = 0;
	bHidden = false;
	m_indexBuffer = 0;
	m_vertexBuffer = 0;
	VertexShader = 0;
	PixelShader = 0;
	bAttributesChanged=true;
	m_topology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
}

UIClass::~UIClass()
{
}

bool UIClass::bOnMouseMove(InputClass* m_input)
{
	int x, y;
	m_input->GetMouseLocation(x, y);
	return IsInBoundingBox((float)x / (float)m_input->m_screenWidth, (float)y / (float)m_input->m_screenHeight);
}

bool UIClass::bOnMouseClick(InputClass* m_input)
{
	if (bOnMouseMove(m_input) & m_input->IsLeftMouseClick() & !bHidden)
		return true;

	return false;
}

XMFLOAT2 UIClass::MouseRelativePosition(InputClass* m_input)
{
	int mx, my;
	m_input->GetMouseLocation(mx, my);
	float x = (float)mx / (float)m_input->m_screenWidth;
	float y = (float)my / (float)m_input->m_screenHeight;
	return XMFLOAT2((x - BoundingBox.x) / (BoundingBox.z - BoundingBox.x), (y-BoundingBox.y)/(BoundingBox.w-BoundingBox.y));
}

const XMFLOAT4 UIClass::GetBoundingBox()
{
	return BoundingBox;
}

XMFLOAT2 UIClass::GetCenter()
{
	return XMFLOAT2((BoundingBox.x+BoundingBox.z)*0.5f, (BoundingBox.y + BoundingBox.w) * 0.5f);
}

void UIClass::Shutdown()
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

const int UIClass::numVertices()
{
	return nVertices;
}

const int UIClass::numIndices()
{
	return nIndices;
}

bool UIClass::AddTexture(D3DClass* device, std::string filename)
{
	textures.push_back(GlobalTextureList->CreateTexture(device, filename));
	if (textures.back() == nullptr)
		return false;

	return true;
}

void UIClass::SetTexture(int ind, ID3D11ShaderResourceView* tx)
{
	if (ind < textures.size())
	{
		textures[ind] = tx;
	}
	else
	{
		textures.push_back(tx);
	}
}

void UIClass::SetColor(float r, float g, float b, float a)
{
	Attributes.color = XMFLOAT4(r, g, b, a);
	bAttributesChanged = true;
}

void UIClass::SetColor(XMFLOAT4 color)
{
	SetColor(color.x, color.y, color.z, color.w);
}

void UIClass::SetTime(float f)
{
	Attributes.ftime = f;
	bAttributesChanged = true;
}

XMFLOAT4 UIClass::GetColor()
{
	return Attributes.color;
}

void UIClass::SetTransparency(float f)
{
	Attributes.ftransparency = f;
	bAttributesChanged = true;
}

void UIClass::SetSharpness(float f)
{
	Attributes.fsharpness = f;
	bAttributesChanged = true;
}

void UIClass::SetWorldMatrix(XMMATRIX mWorld)
{
	Attributes.mWorld = XMMatrixTranspose(mWorld);
	bAttributesChanged = true;
}

void UIClass::IsTransparent(bool bTransparent)
{
	Attributes.btransparent = bTransparent;
	bAttributesChanged = true;
}

void UIClass::Draw(ID3D11DeviceContext* deviceContext)
{
	//Update Constant buffer
	if (bAttributesChanged)
	{
		deviceContext->UpdateSubresource(m_ConstantBuffer, 0, NULL, &Attributes, 0, 0);
		bAttributesChanged = false;
	}

	deviceContext->IASetPrimitiveTopology(m_topology);
	//Prepare shaders for drawing
	deviceContext->VSSetShader(VertexShader->GetShader(), NULL, 0);
	deviceContext->VSSetConstantBuffers(0, 1, &m_ConstantBuffer);
	deviceContext->PSSetShader(PixelShader->GetShader(), NULL, 0);
	deviceContext->PSSetConstantBuffers(0, 1, &m_ConstantBuffer);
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
	deviceContext->DrawIndexed(numIndices(), 0, 0);
}

bool UIClass::IsInBoundingBox(float x, float y)
{
	if (BoundingBox.x <= x && BoundingBox.y <= y && BoundingBox.z >= x && BoundingBox.w >= y)
		return true;
	else
		return false;
}

bool UIClass::InitializeConstantBuffer(ID3D11Device* device)
{
	HRESULT hr;
	D3D11_BUFFER_DESC bd;
	ZeroMemory(&bd, sizeof(bd));
	bd.Usage = D3D11_USAGE_DEFAULT;
	bd.ByteWidth = sizeof(ConstantBufferIcon);
	bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	bd.CPUAccessFlags = 0;
	hr = device->CreateBuffer(&bd, NULL, &m_ConstantBuffer);
	if (FAILED(hr))
	{
		return false;
	}
	
	return true;
}

XMFLOAT2 PixelToScreen(int x, int y)
{
	return XMFLOAT2((float)x/m_Window->GetWidth(),(float)y/m_Window->GetHeight());
}
