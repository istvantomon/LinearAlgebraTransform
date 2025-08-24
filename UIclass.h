//--------------------------------------------------------------------------------
//UIClass is the root of all User Interface elements, including texts and icon
//--------------------------------------------------------------------------------

#pragma once

#include "Mesh.h"
#include "inputclass.h"

using namespace DirectX;

XMFLOAT2 PixelToScreen(int x, int y);


class UIClass
{
public:
	UIClass();
	virtual ~UIClass();
	virtual bool bOnMouseMove(InputClass* m_input);
	virtual void HandleInput(InputClass* input) {};
	bool bOnMouseClick(InputClass* m_input);	
	XMFLOAT2 MouseRelativePosition(InputClass* m_input);
	const XMFLOAT4 GetBoundingBox();
	XMFLOAT2 GetCenter();
	bool bHidden;
	void Shutdown();
	const int numVertices();
	const int numIndices();
	bool AddTexture(D3DClass* device, std::string filename);
	void SetTexture(int ind, ID3D11ShaderResourceView* tx);
	void SetColor(float r, float g, float b, float a);
	void SetColor(XMFLOAT4 color);
	void SetTime(float f);
	XMFLOAT4 GetColor();
	void SetTransparency(float f);
	void SetSharpness(float f);
	void SetWorldMatrix(XMMATRIX mWorld);
	void IsTransparent(bool bTransparent);
	void Draw(ID3D11DeviceContext* deviceContext);
protected:
	int nVertices;
	int nIndices;
	VertexShaderClass* VertexShader;
	PixelShaderClass* PixelShader;
	ID3D11Buffer* m_vertexBuffer;
	ID3D11Buffer* m_indexBuffer;
	XMFLOAT4 BoundingBox;
	ID3D11Buffer* m_ConstantBuffer;
	std::vector<ID3D11ShaderResourceView*> textures;
	bool IsInBoundingBox(float x, float y);
	bool InitializeConstantBuffer(ID3D11Device* device);
	D3D11_PRIMITIVE_TOPOLOGY m_topology;
private:
	ConstantBufferIcon Attributes;
	bool bAttributesChanged;
};
