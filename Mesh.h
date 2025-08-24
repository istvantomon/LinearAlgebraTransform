//-----------------------------------------------------------------------------------------------------
//Mesh is the class containing every information about a model
//-----------------------------------------------------------------------------------------------------

#pragma once
#include <d3d11.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <vector>
#include <utility>
#define NOMINMAX
#include <Windows.h>
#include <string>
#include "shaderclass.h"
#include "rawmeshclass.h"
#include "meshgeometry.h"
#include "loadmesh.h"

using namespace DirectX;


class Mesh
{
public:
	struct ConstantBufferParameters //collection of all possible constant buffer parameters
	{
		XMMATRIX mWorld;
		XMMATRIX mView;
		XMMATRIX mProjection;
		XMFLOAT4 vLightDir;
		XMFLOAT4 vLightColor;
		XMFLOAT4 vOutputColor;
		FLOAT time;
		XMFLOAT3 cameraPosition;
		FLOAT specularIntensity;
		XMFLOAT4 ambientColor;
		FLOAT distortionScale;      //fire effects
		FLOAT distortionBias;		//fire effects
		FLOAT fShadow;				//shadow strength
		XMFLOAT2 texel;				//for postprocess
		XMMATRIX mLightViewProj;	//for shadow height map
		XMFLOAT4 textcolor;			//for text
		BOOL bIconTransparent;		//make icon black regions transparent
		FLOAT fsharpness;			//icon sharpness
		FLOAT ficontransparency;	//for icons
		FLOAT fTessellationAmount;   //for tessellation
		XMFLOAT3 vPadding;			//for tessellation
		FLOAT fDisplacement;		//for displacement tessellation
		XMFLOAT4 param1;			//additional parameters
		XMFLOAT4 param2;			//additional parameters
		XMFLOAT4 param3;			//additional parameters
	};
public:
	Mesh() ;
	Mesh(const Mesh&) = delete;
	virtual ~Mesh() {};
	int numTextures();	
	bool LoadFromFile(D3DClass* direct3D, std::string filename);
	bool LoadFromFile(D3DClass* direct3D, RawMeshClass* rawmesh, std::string filename);
	bool LoadFromFile(D3DClass* direct3D, std::string filename, int numInstances);//For instanced objects
	bool LoadFromFile(D3DClass* direct3D, RawMeshClass* rawmesh,std::string filename, int numInstances);//For instanced objects
	bool CreateFromMeshInfo(D3DClass* direct3D, MeshInfo* meshinfo, int numInstances);
	void Render(D3DClass* direct3D);
	void Shutdown();
	void SetTexture(int index, ID3D11ShaderResourceView* texture);
	ID3D11ShaderResourceView* GetTexture(int index);
	void SetRenderInstructions(int glow, int castshadow, bool recieveshadow, int scene);
	ConstantBufferParameters Attributes;
	ConstantBufferType cBufferType;
	RenderInstructions m_RenderInstructions;
	int shadowTextureIndex;
	bool bTessellated;
	bool AddVertexShader(ID3D11Device* device, std::string shaderfile, std::string name);
	bool AddPixelShader(ID3D11Device* device, std::string shaderfile, std::string name);
	bool AddGeometryShader(ID3D11Device* device, std::string shaderfile, std::string name);
	bool AddHullShader(ID3D11Device* device, std::string shaderfile, std::string name);
	bool AddDomainShader(ID3D11Device* device, std::string shaderfile, std::string name);
	void SetRawData(RawMeshClass* rawData);
	RawMeshClass* GetRawData();
	void SetCurrentShaders(int vsindex, int psindex);
	int nObjectID;
	MeshGeometryClass* mGeometry;
	bool bHidden;
	void SetInstanceVisibility(int instance_index, bool visible);
	XMMATRIX GetBoundingBoxWorldMatrix(int instance_index);
	XMMATRIX GetBoundingSphereWorldMatrix(int instance_index);
	XMMATRIX GetWorldMatrix(int instance_index);
	void SetWorldMatrix(XMMATRIX mx, int instance_index);
	InstancedMeshGeometryClass* GetInstancedGeometry();
	const bool IsInstanced();
protected:
	bool bInstanced;
	ID3D11Buffer* m_ConstantBuffer;
	ID3D11Buffer* m_TessellationConstantBuffer;
	VertexShaderClass* VertexShader ;
	PixelShaderClass* PixelShader ;
	GeometryShaderClass* GeometryShader;
	HullShaderClass* HullShader;
	DomainShaderClass* DomainShader;
	std::vector<VertexShaderClass*> VertexShaderList;
	std::vector<PixelShaderClass*> PixelShaderList;
	std::vector<GeometryShaderClass*> GeometryShaderList;
	std::vector<HullShaderClass*> HullShaderList;
	std::vector<DomainShaderClass*> DomainShaderList;
	std::vector<ID3D11ShaderResourceView*> textures;
	bool InitializeConstantBuffer(ID3D11Device* device);
	bool AddTexture(D3DClass* direct3D, std::string filename);
	void UpdateConstantBuffer(ID3D11DeviceContext* deviceContext);
	void UpdateTessellationBuffer(ID3D11DeviceContext* deviceContext);
	void PrepareShadersForDraw(ID3D11DeviceContext* deviceContext);

	//friend class AttachedGeometryClass;
	friend class RenderEngineClass;
};