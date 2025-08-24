//-------------------------------------------------------------------------------------------------------
//QuadClass class creates screen quads for postprocessing
//-------------------------------------------------------------------------------------------------------

#pragma once

#include "UIClass.h"
#include "d3dclass.h"

//Screen quad for postprocessing
class QuadClass
{
private:
	XMFLOAT4 rect;
public:
	QuadClass();
	QuadClass(const QuadClass&) = delete;
	void Draw(ID3D11DeviceContext* deviceContext);
	bool Initialize(D3DClass* device, XMFLOAT4 pos, std::string filename, std::string vsname, std::string psname);
	void Shutdown();
	void SetTexture(int id, ID3D11ShaderResourceView* tx);
	ConstantBufferPostprocess Attributes;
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
	bool LoadShadersFromFile(ID3D11Device* device, std::string filename, std::string vsname, std::string psname);
};