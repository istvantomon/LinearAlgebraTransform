//----------------------------------------------------------------------------------------------------
//MeshGeometryClass contains the geometric information of models, uploading them to the video card memory
//----------------------------------------------------------------------------------------------------

#pragma once

#include<vector>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <string>
#include <DirectXMath.h>
#include "rawmeshclass.h"
#include "d3dclass.h"

class MeshGeometryClass
{
public:
	MeshGeometryClass();
	virtual ~MeshGeometryClass();
	virtual bool Initialize(ID3D11Device* device, RawMeshClass* rawmesh, VertexType vType);
	virtual bool LoadFromFile(ID3D11Device* device, std::string filename, VertexType vType);
	virtual void Draw(D3DClass* direct3D);
	const int numIndices();
	const int numVertices();
	virtual void Shutdown();
	void SetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY pt);
	const VertexType GetVertexType();
	RawMeshClass* mRawData;
	bool bWireframe;
	bool bSmoothNormals;
protected:
	int nIndices;
	int nVertices;
	D3D11_PRIMITIVE_TOPOLOGY m_topology;
	VertexType m_VertexType;
	ID3D11Buffer* m_vertexBuffer;
	ID3D11Buffer* m_indexBuffer;

	friend class UIClass;
	friend class UIIconClass;
	friend class TextClass;
};

class InstancedMeshGeometryClass : public MeshGeometryClass
{
public:
	struct InstanceData
	{
		XMMATRIX instanceWorld;
		XMFLOAT4 instanceColor;
	};
	InstancedMeshGeometryClass();
	bool Initialize(ID3D11Device* device, RawMeshClass* rawmesh, VertexType vType);
	bool LoadFromFile(ID3D11Device* device, std::string filename, VertexType vType);
	void Shutdown();
	void Draw(D3DClass* direct3D);
	int numInstances();
	void AddInstanceData(XMMATRIX iWorld, XMFLOAT4 color);
	bool LoadInstanceDataFromFile(std::string filename);
	bool StoreInstanceDataInFile(std::string filename);
	void ClearInstanceData();
	const InstanceData GetInstanceData(int i);
	void UpdateInstanceData(int index, XMMATRIX iWorld, XMFLOAT4 color);
	void UpdateInstanceData(int index, XMFLOAT4 color);
	void UpdateInstanceData(int index, XMMATRIX iWorld);
	void SetNumInstances(int num);
	void SetInstanceVisibility(int index, bool visible);
protected:
	std::vector<bool> VisibleInstances;
	std::vector<InstanceData> InstanceDataList;
	bool bInstanceDataChanged;
	void UpdateInstanceBuffer(ID3D11DeviceContext* deviceContext);
	int maxInstances;
	int numVisibleInstances;
	//int nInstances;
	ID3D11Buffer* m_InstanceBuffer;
	bool bDynamic;
};