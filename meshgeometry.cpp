#include "meshgeometry.h"
#include <fstream>
#include <algorithm>

MeshGeometryClass::MeshGeometryClass()
{
	mRawData = 0;
	m_vertexBuffer = 0;
	m_indexBuffer = 0;
	m_topology= D3D10_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
	m_VertexType = VertexType::PNTTB;
	bWireframe = false;
	bSmoothNormals = false;
}

MeshGeometryClass::~MeshGeometryClass()
{
}

bool MeshGeometryClass::Initialize(ID3D11Device* device, RawMeshClass* rawmesh, VertexType vType)
{
    mRawData = rawmesh;
	m_VertexType = vType;
	m_topology = rawmesh->GetTopology();

	D3D11_BUFFER_DESC bd;
	D3D11_SUBRESOURCE_DATA InitData;
	HRESULT hr;
	std::vector<PNTVertex> PNTVertexList;
	std::vector<PTVertex> PTVertexList;
	nIndices = mRawData->IndexList.size();

	//Create the vertex buffer
	ZeroMemory(&InitData, sizeof(InitData));
	ZeroMemory(&bd, sizeof(bd));
	bd.Usage = D3D11_USAGE_DEFAULT;
	nVertices = mRawData->VertexList.size();
	switch (vType)
	{
	case VertexType::PNTTB:
	{
		bd.ByteWidth = sizeof(PNTTBVertex) * nVertices;
		InitData.pSysMem = &mRawData->VertexList[0];
		break;
	}
	case VertexType::PNT:
	{
		for (int i = 0; i < nVertices; i++)
		{
			PNTVertex v;
			v.Pos = mRawData->VertexList[i].Pos;
			v.Normal = mRawData->VertexList[i].Normal;
			v.Tex = mRawData->VertexList[i].Tex;
			PNTVertexList.push_back(v);
		}
		bd.ByteWidth = sizeof(PNTVertex) * nVertices;
		InitData.pSysMem = &PNTVertexList[0];
		break;
	}
	case VertexType::PT:
	{
		for (int i = 0; i < nVertices; i++)
		{
			PTVertex v;
			v.Pos = mRawData->VertexList[i].Pos;
			v.Tex = mRawData->VertexList[i].Tex;
			PTVertexList.push_back(v);
		}
		bd.ByteWidth = sizeof(PTVertex) * nVertices;
		InitData.pSysMem = &PTVertexList[0];
		break;
	}
	}

	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd.CPUAccessFlags = 0;

	hr = device->CreateBuffer(&bd, &InitData, &m_vertexBuffer);
	if (FAILED(hr))
	{

		MessageBox(NULL, L"Vertex buffer cannot be initialized.", L"Error", MB_OK);
		return false;
	}


	//Create the index buffer.

	bd.Usage = D3D11_USAGE_DEFAULT;
	bd.ByteWidth = sizeof(WORD) * nIndices;
	bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
	bd.CPUAccessFlags = 0;
	InitData.pSysMem = static_cast<void*>(mRawData->IndexList.data());
	hr = device->CreateBuffer(&bd, &InitData, &m_indexBuffer);
	if (FAILED(hr))
	{
		MessageBox(NULL, L"Index buffer cannot be initialized.", L"Error", MB_OK);
		return false;
	}

	return true;
}

bool MeshGeometryClass::LoadFromFile(ID3D11Device* device, std::string filename, VertexType vType)
{
	mRawData = new RawMeshClass;
	if (!mRawData->LoadFromFile(filename))
		return false;
	if (bSmoothNormals)
		mRawData->SmoothNormals();
	if (!Initialize(device, mRawData, vType))
		return false;
	return true;
}

void MeshGeometryClass::Draw(D3DClass* direct3D)
{
	direct3D->GetDeviceContext()->IASetPrimitiveTopology(m_topology);
	if (bWireframe)
		direct3D->SetRasterStateWireFrame();
	
	// Set vertex buffer
	UINT stride = 0;
	switch (m_VertexType)
	{
	case VertexType::PNTTB:
		stride = sizeof(PNTTBVertex);
		break;
	case VertexType::PNT:
		stride = sizeof(PNTVertex);
		break;
	case VertexType::PT:
		stride = sizeof(PTVertex);
		break;
	}

	UINT offset = 0;
	direct3D->GetDeviceContext()->IASetVertexBuffers(0, 1, &m_vertexBuffer, &stride, &offset);

	// Set index buffer
	direct3D->GetDeviceContext()->IASetIndexBuffer(m_indexBuffer, DXGI_FORMAT_R16_UINT, 0);

	direct3D->GetDeviceContext()->DrawIndexed(numIndices(), 0, 0);

	if (bWireframe)
		direct3D->SetRasterStateSolid();
}

const int MeshGeometryClass::numIndices()
{
	return nIndices;
}

const int MeshGeometryClass::numVertices()
{
	return nVertices;
}

void MeshGeometryClass::Shutdown()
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
	if (mRawData)
	{
		delete mRawData;
		mRawData = 0;
	}
}

void MeshGeometryClass::SetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY pt)
{
	m_topology = pt;
}

const VertexType MeshGeometryClass::GetVertexType()
{
	return m_VertexType;
}

//-------------------------------------------------------------------------------------------
//Instanced geometry
//-------------------------------------------------------------------------------------------

InstancedMeshGeometryClass::InstancedMeshGeometryClass()
{
	m_InstanceBuffer = 0;
	bInstanceDataChanged = true;
	maxInstances = 0;
	bDynamic = true; // Default to dynamic buffer for instance data
}

bool InstancedMeshGeometryClass::Initialize(ID3D11Device* device, RawMeshClass* rawmesh, VertexType vType)
{
	if (!MeshGeometryClass::Initialize(device, rawmesh, vType))
		return false;

	D3D11_BUFFER_DESC instBuffDesc;
	ZeroMemory(&instBuffDesc, sizeof(instBuffDesc));

	if (!bDynamic)
	{
		instBuffDesc.Usage = D3D11_USAGE_DEFAULT;
		instBuffDesc.ByteWidth = sizeof(InstanceData) * maxInstances;
		instBuffDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		instBuffDesc.CPUAccessFlags = 0;
		instBuffDesc.MiscFlags = 0;
	}
	else
	{
		instBuffDesc.Usage = D3D11_USAGE_DYNAMIC;                    // Dynamic usage for CPU write access
		instBuffDesc.ByteWidth = sizeof(InstanceData) * maxInstances;
		instBuffDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		instBuffDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;        // CPU write flag
		instBuffDesc.MiscFlags = 0;
	}

	D3D11_SUBRESOURCE_DATA instData;
	ZeroMemory(&instData, sizeof(instData));
 
	if (InstanceDataList.size() > maxInstances)
		InstanceDataList.resize(maxInstances);

	if (InstanceDataList.size() < maxInstances)
	{
		int k = maxInstances - InstanceDataList.size();
		for (int i = 0; i < k; i++)
			AddInstanceData(XMMatrixScaling(0.0f, 0.0f, 0.0f), XMFLOAT4(0.0f, 0.0f, 0.0f, 0.0f));
	}
	VisibleInstances.resize(maxInstances, true);
	instData.pSysMem = &InstanceDataList[0];
	if (FAILED(device->CreateBuffer(&instBuffDesc, &instData, &m_InstanceBuffer)))
	{
		MessageBox(NULL, L"Instance buffer cannot be initialized.", L"Error", MB_OK);
		return false;
	}

	return true;
}

bool InstancedMeshGeometryClass::LoadFromFile(ID3D11Device* device, std::string filename, VertexType vType)
{
	mRawData = new RawMeshClass;
	if (!mRawData->LoadFromFile(filename))
		return false;
	if (bSmoothNormals)
		mRawData->SmoothNormals();
	if (!Initialize(device, mRawData, vType))
		return false;
	return true;
}

void InstancedMeshGeometryClass::Shutdown()
{
	MeshGeometryClass::Shutdown();
	if (m_InstanceBuffer)
	{
		m_InstanceBuffer->Release();
		m_InstanceBuffer = 0;
	}
	InstanceDataList.clear();
	VisibleInstances.clear();
}

void InstancedMeshGeometryClass::Draw(D3DClass* direct3D)
{
	ID3D11DeviceContext* devicecontext = direct3D->GetDeviceContext();
	devicecontext->IASetPrimitiveTopology(m_topology);
	if (bWireframe)
		direct3D->SetRasterStateWireFrame();
	UpdateInstanceBuffer(devicecontext);

	UINT strides[2] = { 0, sizeof(InstanceData) };
	UINT offsets[2] = { 0,0 };
	switch (m_VertexType)
	{
	case VertexType::PNTTB:
		strides[0] = sizeof(PNTTBVertex);
		break;
	case VertexType::PNT:
		strides[0] = sizeof(PNTVertex);
		break;
	case VertexType::PT:
		strides[0] = sizeof(PTVertex);
		break;
	}
	ID3D11Buffer* vertInstBuffers[2] = { m_vertexBuffer,m_InstanceBuffer };
	devicecontext->IASetVertexBuffers(0, 2, vertInstBuffers, strides, offsets);

	// Set index buffer
	devicecontext->IASetIndexBuffer(m_indexBuffer, DXGI_FORMAT_R16_UINT, 0);

	devicecontext->DrawIndexedInstanced(numIndices(), numVisibleInstances, 0, 0, 0);
	if (bWireframe)
		direct3D->SetRasterStateWireFrame();
}

int InstancedMeshGeometryClass::numInstances()
{
	return InstanceDataList.size();
}

void InstancedMeshGeometryClass::AddInstanceData(XMMATRIX iWorld, XMFLOAT4 color)
{
	if (InstanceDataList.size() >= maxInstances)
		return;
	InstanceData inst;
	inst.instanceWorld = iWorld;
	inst.instanceColor = color;
	InstanceDataList.push_back(inst);
	VisibleInstances[InstanceDataList.size() - 1] = true;
	bInstanceDataChanged = true;
}

bool InstancedMeshGeometryClass::LoadInstanceDataFromFile(std::string filename)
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

	ClearInstanceData();

	while (!file.eof())
	{
		XMFLOAT4X4 m;
		file >> m._11 >> m._12 >> m._13 >> m._14
			>> m._21 >> m._22 >> m._23 >> m._24
			>> m._31 >> m._32 >> m._33 >> m._34
			>> m._41 >> m._42 >> m._43 >> m._44;

		XMMATRIX xm = XMLoadFloat4x4(&m);
		XMFLOAT4 v;
		file >> v.x >> v.y >> v.z >> v.w;
		VisibleInstances.push_back(true);
		AddInstanceData(xm, v);
	}
	file.close();
	SetNumInstances(InstanceDataList.size());

	return true;
}

bool InstancedMeshGeometryClass::StoreInstanceDataInFile(std::string filename)
{
	std::ofstream file;
	file.open(filename);
	std::wstring wfilename(filename.begin(), filename.end());
	if (!file)
	{
		std::wstring warning = wfilename + L" cannot be opened.";
		MessageBox(NULL, warning.c_str(), L"Error", MB_OK);
		return false;
	}

	for (int i = 0; i < InstanceDataList.size(); i++)
	{
		XMFLOAT4X4 m;
		XMStoreFloat4x4(&m, InstanceDataList[i].instanceWorld);
		file << m._11 << " " << m._12 << " " << m._13 << " " << m._14 << " "
			<< m._21 << " " << m._22 << " " << m._23 << " " << m._24 << " "
			<< m._31 << " " << m._32 << " " << m._33 << " " << m._34 << " "
			<< m._41 << " " << m._42 << " " << m._43 << " " << m._44 << std::endl;
		XMFLOAT4& v = InstanceDataList[i].instanceColor;
		file << v.x << " " << v.y << " " << v.z << " " << v.w << std::endl;
	}

	file.close();
	return true;
}

void InstancedMeshGeometryClass::ClearInstanceData()
{
	InstanceDataList.clear();
	for (int i=0;i<VisibleInstances.size();i++)
		VisibleInstances[i] = false;
	bInstanceDataChanged = true;
}

const InstancedMeshGeometryClass::InstanceData InstancedMeshGeometryClass::GetInstanceData(int i)
{
	return InstanceDataList[i] ;
}

void InstancedMeshGeometryClass::UpdateInstanceData(int index, XMMATRIX iWorld, XMFLOAT4 color)
{
	if (index < InstanceDataList.size())
	{
		InstanceDataList[index].instanceWorld = iWorld;
		InstanceDataList[index].instanceColor = color;
		bInstanceDataChanged = true;
	}
}

void InstancedMeshGeometryClass::UpdateInstanceData(int index, XMFLOAT4 color)
{
	if (index < InstanceDataList.size())
	{
		InstanceDataList[index].instanceColor = color;
		bInstanceDataChanged = true;
	}
}

void InstancedMeshGeometryClass::UpdateInstanceData(int index, XMMATRIX iWorld)
{
	if (index < InstanceDataList.size())
	{
		InstanceDataList[index].instanceWorld = iWorld;
		bInstanceDataChanged = true;
	}
}

void InstancedMeshGeometryClass::SetNumInstances(int num)
{
	if (maxInstances == 0)
	{
		maxInstances = num;
		VisibleInstances.resize(num, true);
	}
}

void InstancedMeshGeometryClass::SetInstanceVisibility(int index, bool visible)
{
	if (index < 0 || index >= VisibleInstances.size())
		return;
	VisibleInstances[index] = visible;
	bInstanceDataChanged = true;
}

void InstancedMeshGeometryClass::UpdateInstanceBuffer(ID3D11DeviceContext* deviceContext)
{
	if (!bInstanceDataChanged)
		return;
	if (!bDynamic)
	{
		if (InstanceDataList.size() > maxInstances)
				InstanceDataList.resize(maxInstances);
		numVisibleInstances = maxInstances;
		if (InstanceDataList.size() < maxInstances)
		{
			int k = maxInstances - InstanceDataList.size();
			for (int i = 0; i < k; i++)
					AddInstanceData(XMMatrixScaling(0.0f, 0.0f, 0.0f), XMFLOAT4(0.0f, 0.0f, 0.0f, 0.0f));
		}
		deviceContext->UpdateSubresource(m_InstanceBuffer, 0, NULL, &InstanceDataList[0], 0, 0);
	}
	else
	{
		D3D11_MAPPED_SUBRESOURCE mappedResource;
		HRESULT hr = deviceContext->Map(m_InstanceBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
		if (FAILED(hr))
		{
			std::wstring warning = L"Failed to update instance data.";
			MessageBox(NULL, warning.c_str(), L"Error", MB_OK);
			return;
		}
			// Copy only current valid instances
		std::vector<InstanceData> validInstances;
		for (int i=0;i<VisibleInstances.size();i++)
		{
			if (VisibleInstances[i])
				validInstances.push_back(InstanceDataList[i]);
		}
		numVisibleInstances = validInstances.size();
		memcpy(mappedResource.pData, validInstances.data(), sizeof(InstanceData) * numVisibleInstances);
		deviceContext->Unmap(m_InstanceBuffer, 0);

		bInstanceDataChanged = false;
	}
}
