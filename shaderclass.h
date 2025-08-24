//-----------------------------------------------------------------------------------------
//This header handles all shaders, including vertex, pixel, geometry, hull and domain shaders.
//-------------------------------------------------------------------------------------------

#pragma once
#include <d3d11.h>
#include <d3dcompiler.h>
#include <string>
#include <DirectXMath.h>
#include "rawmeshclass.h"

using namespace DirectX;

enum class ConstantBufferType
{
	Postprocess,		//only world matrix
	Complex,			//for bump and normal mapping 
	Diffuse,			//for simple and fast diffuse rendering
	Fire,				//fire effects
	Shadow,				//for heightmapping
	Icon				//for UI elements
};

class VertexShaderClass
{
public:
	VertexShaderClass();
	VertexShaderClass(const VertexShaderClass&);
	bool Initialize(ID3D11Device* device, bool bInstances, VertexType vt, std::string filename, std::string shadername);
	ID3D11VertexShader* GetShader();
	ID3D11InputLayout* GetVertexLayout();
	void Shutdown();
	std::string filename;
	std::string shadername;
private:
	ID3D11VertexShader* m_vShader;
	ID3D11InputLayout* m_VertexLayout = NULL;
};

class PixelShaderClass
{
public:
	PixelShaderClass();
	PixelShaderClass(const PixelShaderClass&);
	bool Initialize(ID3D11Device* device, std::string filename, std::string shadername);
	ID3D11PixelShader* GetShader();
	void Shutdown();
	std::string filename;
	std::string shadername;
private:
	ID3D11PixelShader* m_pShader;
};

class GeometryShaderClass
{
public:
	GeometryShaderClass();
	GeometryShaderClass(const GeometryShaderClass&);
	bool Initialize(ID3D11Device* device, std::string filename, std::string shadername);
	ID3D11GeometryShader* GetShader();
	void Shutdown();
	std::string filename;
	std::string shadername;
private:
	ID3D11GeometryShader* m_gShader;
};

class HullShaderClass
{
public:
	HullShaderClass();
	bool Initialize(ID3D11Device* device, std::string filename, std::string shadername);
	ID3D11HullShader* GetShader();
	void Shutdown();
	std::string filename;
	std::string shadername;
private:
	ID3D11HullShader* m_hShader;
};

class DomainShaderClass
{
public:
	DomainShaderClass();
	bool Initialize(ID3D11Device* device, std::string filename, std::string shadername);
	ID3D11DomainShader* GetShader();
	void Shutdown();
	std::string filename;
	std::string shadername;
private:
	ID3D11DomainShader* m_dShader;
};

//---------------------------------------------------------------------------------
//Helper functions for global shader handling
//----------------------------------------------------------------------------------

bool CompileShaderFromFile(WCHAR* szFileName, LPCSTR szEntryPoint, LPCSTR szShaderModel, ID3DBlob** ppBlobOut);
int numVertexShader();
void ReleaseShaders();
VertexShaderClass* FindVertexShaderInList(ID3D11Device* device, bool bInstances, VertexType vt, std::string filename, std::string shadername);
PixelShaderClass* FindPixelShaderInList(ID3D11Device* device, std::string filename, std::string shadername);
GeometryShaderClass* FindGeometryShaderInList(ID3D11Device* device, std::string filename, std::string shadername);
HullShaderClass* FindHullShaderInList(ID3D11Device* device, std::string filename, std::string shadername);
DomainShaderClass* FindDomainShaderInList(ID3D11Device* device, std::string filename, std::string shadername);

//ConstantBuffer types
struct ConstantBufferPostprocess
{
	XMMATRIX mWorld;
	XMFLOAT2 texel;
	XMFLOAT4 vLightColor;
};

struct ConstantBufferDiffuse
{
	XMMATRIX mWorld;
	XMMATRIX mWorldViewProj;
	XMFLOAT4 vLightDir;
	XMFLOAT4 vLightColor;
	XMFLOAT4 ambientColor;
	FLOAT time;
};

//---------------------------------------------------------
//HLSL adds padding before matrix if 16bytes are not filled!!!!
//---------------------------------------------------------

struct ConstantBufferComplex
{
	XMFLOAT4X4 mWorld;
	XMFLOAT4X4 mView;
	XMFLOAT4X4 mProjection;
	XMFLOAT4 vLightDir;
	XMFLOAT4 vLightColor;
	XMFLOAT4 vOutputColor;
	XMFLOAT4 ambientColor;
	XMFLOAT4 param1;
	XMFLOAT4 param2;
	XMFLOAT4 param3;
	XMFLOAT3 cameraPosition;
	FLOAT time;
	FLOAT specularIntensity;
	FLOAT padding2[3];
};

struct ConstantBufferFire
{
	XMMATRIX mWorld;
	XMMATRIX mView;
	XMMATRIX mProjection;
	FLOAT time;
	FLOAT distortionScale;
	FLOAT distortionBias;
	FLOAT padding;
};

struct ConstantBufferShadow
{
	XMMATRIX mWorld;
	XMMATRIX mView;
	XMMATRIX mProjection;
};

struct ConstantBufferIcon
{
	XMMATRIX mWorld;
	XMFLOAT4 color;
	FLOAT	 btransparent;
	FLOAT    fsharpness;
	FLOAT    ftransparency;
	FLOAT    ftime;
};


//Constant buffer for tesselation
struct TessellationBufferType
{
	float tessellationAmount;
	XMFLOAT3 padding;
};