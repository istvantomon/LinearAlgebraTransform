#include "Mesh.h"
#include <stdlib.h>
#include <math.h>
#include <fstream>
#include <sstream>
//#include <vld.h>
#include "globalvariables.h"


#define PI 3.14159265359

int ObjectIDCounter=0;

//String conversion
std::wstring s2ws(const std::string& s)
{
	int len;
	int slength = (int)s.length() + 1;
	len = MultiByteToWideChar(CP_ACP, 0, s.c_str(), slength, 0, 0);
	wchar_t* buf = new wchar_t[len];
	MultiByteToWideChar(CP_ACP, 0, s.c_str(), slength, buf, len);
	std::wstring r(buf);
	delete[] buf;
	return r;
}

//Mesh

Mesh::Mesh()
{
	Attributes.mWorld = XMMatrixIdentity();	 
	Attributes.fShadow = 0.3f;
	Attributes.distortionBias = 0.5f;
	Attributes.distortionScale = 0.8;
	Attributes.ambientColor = XMFLOAT4(0.3, 0.3, 0.3, 0.3);
	Attributes.vLightColor = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
	Attributes.vPadding = XMFLOAT3(0.0f, 0.0f, 0.0f);
	Attributes.fDisplacement = 1.0f;
	Attributes.fTessellationAmount = 12.0f;
	VertexShader = 0;
	PixelShader = 0;
	GeometryShader = 0;
	HullShader = 0;
	DomainShader = 0;
	m_TessellationConstantBuffer = 0;
	m_ConstantBuffer=0;
	cBufferType = ConstantBufferType::Complex;
	SetRenderInstructions(-1, -1, false, 0);
	m_RenderInstructions.bGlass = -1;
	shadowTextureIndex = -1;
	bTessellated = false;
	nObjectID = ObjectIDCounter;
	ObjectIDCounter += 1;
	bInstanced = false;
	mGeometry = 0;
	mGeometry = new MeshGeometryClass;
	bHidden = false;
}


int Mesh::numTextures()
{
	return textures.size();
}


bool Mesh::AddTexture(D3DClass* device, std::string filename)
{
	textures.push_back(GlobalTextureList->CreateTexture(device, filename));
	if (textures.back()==nullptr)
	{
		return false;
	}
	else
	{
		return true;
	}
}

bool Mesh::InitializeConstantBuffer(ID3D11Device* device)
{

	//Set up constant buffer
	HRESULT hr;
	D3D11_BUFFER_DESC bd;
	ZeroMemory(&bd, sizeof(bd));
	bd.Usage = D3D11_USAGE_DEFAULT;
	switch (cBufferType)
	{
	case ConstantBufferType::Postprocess:
		bd.ByteWidth = sizeof(ConstantBufferPostprocess);
		break;
	case ConstantBufferType::Complex:
		bd.ByteWidth = sizeof(ConstantBufferComplex);
		break;
	case ConstantBufferType::Fire:
		bd.ByteWidth = sizeof(ConstantBufferFire);
		break;
	case ConstantBufferType::Icon:
		bd.ByteWidth = sizeof(ConstantBufferIcon);
		break;
	case ConstantBufferType::Diffuse:
		bd.ByteWidth = sizeof(ConstantBufferDiffuse);
		break;
	}

	bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	bd.CPUAccessFlags = 0;
	hr = device->CreateBuffer(&bd, NULL, &m_ConstantBuffer);
	if (FAILED(hr))
		return false;

	//Set up tesselation constant buffer
	if (!bTessellated)
		return true;

	D3D11_BUFFER_DESC tessellationBufferDesc;
	// Setup the description of the dynamic tessellation constant buffer that is in the hull shader.
	tessellationBufferDesc.Usage = D3D11_USAGE_DEFAULT;
	tessellationBufferDesc.ByteWidth = sizeof(TessellationBufferType);
	tessellationBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	tessellationBufferDesc.CPUAccessFlags = 0;
	tessellationBufferDesc.MiscFlags = 0;
	tessellationBufferDesc.StructureByteStride = 0;

	// Create the constant buffer pointer so we can access the hull shader constant buffer from within this class.
	HRESULT result = device->CreateBuffer(&tessellationBufferDesc, NULL, &m_TessellationConstantBuffer);
	if (FAILED(result))
	{
		return false;
	}
	return true;
}



bool Mesh::LoadFromFile(D3DClass* device, std::string filename)
{
	MeshInfoArrayClass* m_infoarray = new MeshInfoArrayClass;
	if (!m_infoarray->parcefile(filename))
		return false;

	if (!CreateFromMeshInfo(device, m_infoarray->meshinfo[0],0))
		return false;

	delete m_infoarray;

	return true;
}

bool Mesh::LoadFromFile(D3DClass* device, RawMeshClass* rawmesh, std::string filename)
{
	SetRawData(rawmesh);
	return LoadFromFile(device, filename);
}

bool Mesh::LoadFromFile(D3DClass* device, std::string filename, int numInstances)
{
	MeshInfoArrayClass* m_infoarray = new MeshInfoArrayClass;
	if (!m_infoarray->parcefile(filename))
		return false;

	if (!CreateFromMeshInfo(device, m_infoarray->meshinfo[0],numInstances))
		return false;

	delete m_infoarray;

	return true;
}

bool Mesh::LoadFromFile(D3DClass* device, RawMeshClass* rawmesh, std::string filename, int numInstances)
{
	SetRawData(rawmesh);
	return LoadFromFile(device, filename, numInstances);
}

bool Mesh::CreateFromMeshInfo(D3DClass* device, MeshInfo* meshinfo, int numInstances)
{
	for (int i = 0; i < meshinfo->texturefilename.size(); i++)
	{
		if (!AddTexture(device, meshinfo->texturefilename[i]))
			return false;
	}

	Attributes.specularIntensity = meshinfo->specularIntensity;
	Attributes.ambientColor = meshinfo->ambientColor;
	bTessellated = meshinfo->bTessellated;
	Attributes.fTessellationAmount = meshinfo->fTessellationAmount;
	Attributes.fDisplacement = meshinfo->fDisplacement;
	bInstanced = meshinfo->bInstanced;
	cBufferType = meshinfo->cBufferType;
	Attributes.param1 = meshinfo->param1;
	Attributes.param2 = meshinfo->param2;
	Attributes.param3 = meshinfo->param3;

	m_RenderInstructions = meshinfo->m_RenderInstructions;
	if (m_RenderInstructions.bRecieveShadow)
	{
		//set the shadow texture to be the last texture
		shadowTextureIndex = textures.size();
	}

	if (meshinfo->bInstanced)
	{
	//	mGeometry->Shutdown();
	
		InstancedMeshGeometryClass* mInstancedGeometry = new InstancedMeshGeometryClass;
		mInstancedGeometry->mRawData = mGeometry->mRawData;
		delete mGeometry;

		//mInstancedGeometry->AddInstanceData(XMMatrixIdentity(), XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f));
		if (!numInstances)
			mInstancedGeometry->SetNumInstances(meshinfo->maxInstances);
		else
			mInstancedGeometry->SetNumInstances(numInstances);
		if (meshinfo->instancedatafilename != "")
		{
			if (!mInstancedGeometry->LoadInstanceDataFromFile(meshinfo->instancedatafilename))
				false;
		}
		mGeometry = mInstancedGeometry;
	}

	if (meshinfo->meshfilename != "")
	{
		//Smooth normals are important for displacement tesselation
		mGeometry->bSmoothNormals = meshinfo->bSmoothNormals;
		if (!mGeometry->LoadFromFile(device->GetDevice(), meshinfo->meshfilename, meshinfo->vertextype))
			return false;
		if (meshinfo->bSetTopology)
			mGeometry->SetPrimitiveTopology(meshinfo->m_topology);
	}
	else
	{
		if (!mGeometry->Initialize(device->GetDevice(), mGeometry->mRawData, meshinfo->vertextype))
			return false;
		if (meshinfo->bSetTopology)
			mGeometry->SetPrimitiveTopology(meshinfo->m_topology);
	}

	//Load shaders

	for (int i = 0; i < meshinfo->shaderfilename.size(); i++)
	{
		AddVertexShader(device->GetDevice(), meshinfo->shaderfilename[i], meshinfo->VSName[i]);
		AddPixelShader(device->GetDevice(), meshinfo->shaderfilename[i], meshinfo->PSName[i]);
	}

	for (int i = 0; i < meshinfo->geometryshaderfilename.size(); i++)
	{
		AddGeometryShader(device->GetDevice(), meshinfo->geometryshaderfilename[i], meshinfo->GSName[i]);
	}
	for (int i = 0; i < meshinfo->hullshaderfilename.size(); i++)
	{
		AddHullShader(device->GetDevice(), meshinfo->hullshaderfilename[i], meshinfo->HSName[i]);
	}
	for (int i = 0; i < meshinfo->domainshaderfilename.size(); i++)
	{
		AddDomainShader(device->GetDevice(), meshinfo->domainshaderfilename[i], meshinfo->DSName[i]);
	}

	//Create the constant buffer
	if (!InitializeConstantBuffer(device->GetDevice()))
	{
		MessageBox(NULL, L"Constant buffer cannot be initialized.", L"Error", MB_OK);
		return false;
	}
	return true;
}


void Mesh::Render(D3DClass* direct3D)
{
	ID3D11DeviceContext* deviceContext = direct3D->GetDeviceContext();
	if (!bHidden)
	{
		UpdateConstantBuffer(deviceContext);
		if (bTessellated)
			UpdateTessellationBuffer(deviceContext);
		PrepareShadersForDraw(deviceContext);
		mGeometry->Draw(direct3D);
	}
}

void Mesh::UpdateConstantBuffer(ID3D11DeviceContext* deviceContext)
{
	switch (cBufferType)
	{
		case ConstantBufferType::Complex:
		{
			ConstantBufferComplex cb1;
			XMStoreFloat4x4(&cb1.mWorld,XMMatrixTranspose(Attributes.mWorld));
			XMStoreFloat4x4(&cb1.mView,XMMatrixTranspose(Attributes.mView));
			XMStoreFloat4x4(&cb1.mProjection, XMMatrixTranspose(Attributes.mProjection));
			cb1.vLightDir = Attributes.vLightDir;
			cb1.vLightColor = Attributes.vLightColor;
			cb1.vOutputColor = XMFLOAT4(0, 0, 0, 0);
			cb1.time = Attributes.time;
			cb1.cameraPosition = Attributes.cameraPosition;
			cb1.specularIntensity = Attributes.specularIntensity;
			cb1.ambientColor = Attributes.ambientColor;
			cb1.param1 = Attributes.param1;
			cb1.param2 = Attributes.param2;
			cb1.param3 = Attributes.param3;
			deviceContext->UpdateSubresource(m_ConstantBuffer, 0, NULL, & cb1, 0, 0);
			break;
		}
		case ConstantBufferType::Diffuse:
		{
			ConstantBufferDiffuse cb1;
			cb1.mWorld = XMMatrixTranspose(Attributes.mWorld);
			cb1.mWorldViewProj = XMMatrixTranspose(Attributes.mWorld*Attributes.mView*Attributes.mProjection);
			cb1.vLightDir = Attributes.vLightDir;
			cb1.vLightColor = Attributes.vLightColor;
			cb1.time = Attributes.time;
			cb1.ambientColor = Attributes.ambientColor;
			deviceContext->UpdateSubresource(m_ConstantBuffer, 0, NULL, &cb1, 0, 0);
			break;
		}
		case ConstantBufferType::Postprocess:
		{
			ConstantBufferPostprocess cb1;
			cb1.mWorld = XMMatrixTranspose(Attributes.mWorld);
			cb1.texel = Attributes.texel;
			cb1.vLightColor = Attributes.vLightColor;
			deviceContext->UpdateSubresource(m_ConstantBuffer, 0, NULL, &cb1, 0, 0);
			break;
		}
		case ConstantBufferType::Fire:
		{
			ConstantBufferFire cb1;
			cb1.mWorld = XMMatrixTranspose(Attributes.mWorld);
			cb1.mView = XMMatrixTranspose(Attributes.mView);
			cb1.mProjection = XMMatrixTranspose(Attributes.mProjection);
			cb1.time = GetTickCount()/1000.0f;
			cb1.distortionScale = Attributes.distortionScale;
			cb1.distortionBias = Attributes.distortionBias;
			deviceContext->UpdateSubresource(m_ConstantBuffer, 0, NULL, &cb1, 0, 0);
			break;
		}
		case ConstantBufferType::Icon:
		{
			ConstantBufferIcon cb1;
			cb1.mWorld = XMMatrixTranspose(Attributes.mWorld);
			cb1.color = Attributes.textcolor;
			cb1.btransparent = Attributes.bIconTransparent;
			cb1.fsharpness = Attributes.fsharpness;
			cb1.ftransparency = Attributes.ficontransparency;
			deviceContext->UpdateSubresource(m_ConstantBuffer, 0, NULL, &cb1, 0, 0);
			break;
		}
	}
}


void Mesh::UpdateTessellationBuffer(ID3D11DeviceContext* deviceContext)
{
	TessellationBufferType cb;
	cb.padding = Attributes.vPadding;
	cb.tessellationAmount = Attributes.fTessellationAmount;
	deviceContext->UpdateSubresource(m_TessellationConstantBuffer, 0, NULL, &cb, 0, 0);
}

void Mesh::PrepareShadersForDraw(ID3D11DeviceContext* deviceContext)
{
	deviceContext->VSSetShader(VertexShader->GetShader(), NULL, 0);
	deviceContext->VSSetConstantBuffers(0, 1, &m_ConstantBuffer);
	if (bTessellated)
	{
		deviceContext->HSSetShader(HullShader->GetShader(), NULL, 0);
		deviceContext->HSSetConstantBuffers(0, 1, &m_TessellationConstantBuffer);
		deviceContext->DSSetShader(DomainShader->GetShader(), NULL, 0);
		deviceContext->DSSetConstantBuffers(0, 1, &m_ConstantBuffer);
		deviceContext->DSSetShaderResources(0, textures.size(), &textures[0]);
	}
	else
	{
		deviceContext->HSSetShader(NULL, NULL, 0);
		deviceContext->DSSetShader(NULL, NULL, 0);
	}
	if (GeometryShader)
	{
		deviceContext->GSSetShader(GeometryShader->GetShader(), NULL, 0);
		deviceContext->GSSetConstantBuffers(0, 1, &m_ConstantBuffer);
	}
	else
	{
		deviceContext->GSSetShader(NULL, NULL, 0);
	}
	deviceContext->PSSetShader(PixelShader->GetShader(), NULL, 0);
	deviceContext->PSSetConstantBuffers(0, 1, &m_ConstantBuffer);
	if (textures.size() > 0)
	{
		deviceContext->PSSetShaderResources(0, textures.size(), &textures[0]);
	}
	deviceContext->IASetInputLayout(VertexShader->GetVertexLayout());
}

void Mesh::Shutdown()
{

	//Release tesselation constant buffer
	if (m_TessellationConstantBuffer)
	{
		m_TessellationConstantBuffer->Release();
		m_TessellationConstantBuffer = 0;
	}

	//Release constant buffer
	if (m_ConstantBuffer)
	{
		m_ConstantBuffer->Release();
		m_ConstantBuffer = 0;
	}


	if (mGeometry)
	{
		mGeometry->Shutdown();
		delete mGeometry;
		mGeometry = 0;
	}

	//Release textures
	for (int i = 0; i < textures.size(); i++)
	{
		GlobalTextureList->Remove(textures[i]);
	}
}

void Mesh::SetRenderInstructions(int glow, int castshadow, bool recieveshadow, int scene)
{
	m_RenderInstructions.bGlow = glow;
	m_RenderInstructions.bCastShadow = castshadow;
	m_RenderInstructions.bRecieveShadow = recieveshadow;
	if (recieveshadow)
	{
		//set the shadow texture to be the last texture
		shadowTextureIndex = textures.size();
	}
	m_RenderInstructions.bScene = scene;
}


bool Mesh::AddVertexShader(ID3D11Device* device, std::string shaderfile, std::string name)
{
	VertexShaderList.push_back(FindVertexShaderInList(device, bInstanced, mGeometry->GetVertexType(), shaderfile, name));

	if (VertexShaderList.size() == 1)
	{
		VertexShader = VertexShaderList[0];
	}
	return true;
}

bool Mesh::AddPixelShader(ID3D11Device* device, std::string shaderfile, std::string name)
{
	
	PixelShaderList.push_back(FindPixelShaderInList(device, shaderfile, name));

	if (PixelShaderList.size() == 1)
	{
		VertexShader = VertexShaderList[0];
	}
	return true;
}

bool Mesh::AddGeometryShader(ID3D11Device* device, std::string shaderfile, std::string name)
{
	GeometryShaderList.push_back(FindGeometryShaderInList(device, shaderfile, name));

	if (GeometryShaderList.size() == 1)
	{
		GeometryShader = GeometryShaderList[0];
	}
	return true;
}

bool Mesh::AddHullShader(ID3D11Device* device, std::string shaderfile, std::string name)
{
	HullShaderList.push_back(FindHullShaderInList(device, shaderfile, name));

	if (HullShaderList.size() == 1)
	{
		HullShader = HullShaderList[0];
	}
	return true;
}

bool Mesh::AddDomainShader(ID3D11Device* device, std::string shaderfile, std::string name)
{
	DomainShaderList.push_back(FindDomainShaderInList(device, shaderfile, name));

	if (DomainShaderList.size() == 1)
	{
		DomainShader = DomainShaderList[0];
	}
	return true;
}

void Mesh::SetRawData(RawMeshClass* rawData)
{
	if (!mGeometry)
	{
		mGeometry = new MeshGeometryClass;
	}
	mGeometry->mRawData = rawData;
}

RawMeshClass* Mesh::GetRawData()
{
	return mGeometry->mRawData;
}

void Mesh::SetCurrentShaders(int vsindex, int psindex)
{
	if (vsindex < VertexShaderList.size())
		VertexShader = VertexShaderList[vsindex];
	else
		VertexShader = VertexShaderList[0];
	if (psindex < PixelShaderList.size())
		PixelShader = PixelShaderList[psindex];
	else
		PixelShader = PixelShaderList[0];
}


//-------------------------------------------------------------------------------------------------------------------
//Returns the matrix that transform the [-0.5,0.5]^3 box to the Bounding Box of the mesh. Used to visualize Bounding Boxes.
//------------------------------------------------------------------------------------------------------------------



XMMATRIX Mesh::GetBoundingBoxWorldMatrix(int ind)
{
	XMMATRIX m = XMMatrixIdentity();
	if (bInstanced)
	{
		InstancedMeshGeometryClass* inst = static_cast<InstancedMeshGeometryClass*>(mGeometry);
		if (ind>=0 && ind < inst->numInstances())
			m = inst->GetInstanceData(ind).instanceWorld * Attributes.mWorld;		
	}
	else
		m = Attributes.mWorld;
	BoundingBox mBox = GetRawData()->GetBoundingBox();
	XMMATRIX mScale = XMMatrixScaling(mBox.Max.x - mBox.Min.x, mBox.Max.y - mBox.Min.y, mBox.Max.z - mBox.Min.z);
	XMMATRIX mTranslate = XMMatrixTranslation(0.5f * (mBox.Max.x + mBox.Min.x), 0.5f * (mBox.Max.y + mBox.Min.y), 0.5f * (mBox.Max.z + mBox.Min.z));
	m = mScale * mTranslate * m;
	return m;
}

XMMATRIX Mesh::GetBoundingSphereWorldMatrix(int instance_index)
{
	XMMATRIX m = XMMatrixIdentity();
	if (bInstanced)
	{
		InstancedMeshGeometryClass* inst = static_cast<InstancedMeshGeometryClass*>(mGeometry);
		if (0<=instance_index && instance_index < inst->numInstances())
			m = inst->GetInstanceData(instance_index).instanceWorld * Attributes.mWorld;
	}
	else
		m = Attributes.mWorld;
	BoundingSphere mSphere = GetRawData()->GetBoundingSphere();
	XMMATRIX mScale = XMMatrixScaling(mSphere.radius, mSphere.radius,mSphere.radius);
	XMMATRIX mTranslate = XMMatrixTranslation(mSphere.Center.x,mSphere.Center.y,mSphere.Center.z);
	m = mScale * mTranslate * m;
	return m;
}

XMMATRIX Mesh::GetWorldMatrix(int instance_index)
{
	if (bInstanced)
	{
		InstancedMeshGeometryClass* inst = static_cast<InstancedMeshGeometryClass*>(mGeometry);
		if (0<=instance_index && instance_index< inst->numInstances())
			return inst->GetInstanceData(instance_index).instanceWorld * Attributes.mWorld;
		
		return Attributes.mWorld;
	}
	return Attributes.mWorld;
}

void Mesh::SetWorldMatrix(XMMATRIX mx,int instance_index)
{
	if (bInstanced)
	{
		InstancedMeshGeometryClass* inst = static_cast<InstancedMeshGeometryClass*>(mGeometry);
		if (0 <= instance_index && instance_index < inst->numInstances())
			inst->UpdateInstanceData(instance_index,mx);
	}
	else
		Attributes.mWorld = mx;
}

InstancedMeshGeometryClass* Mesh::GetInstancedGeometry()
{
	if (bInstanced)
		return static_cast<InstancedMeshGeometryClass*>(mGeometry);

	return 0;
}

const bool Mesh::IsInstanced()
{
	return bInstanced;
}

void Mesh::SetInstanceVisibility(int instance_index, bool visible)
{
	if (bInstanced)
	{
		InstancedMeshGeometryClass* inst = static_cast<InstancedMeshGeometryClass*>(mGeometry);
		inst->SetInstanceVisibility(instance_index, visible);
	}
}

void Mesh::SetTexture(int index, ID3D11ShaderResourceView* texture)
{
	if (index >= textures.size())
	{
		textures.push_back(texture);
	}
	else
	{
		if (textures[index])
			GlobalTextureList->Remove(textures[index]);
		textures[index] = texture;
	}
}

ID3D11ShaderResourceView* Mesh::GetTexture(int index)
{
	if (index < textures.size())
		return textures[index];
	else
		return nullptr;
}

