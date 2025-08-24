//-----------------------------------------------------------------------------------------------------------
//RawMeshClass handles all the vertex data and topology of a model, before uploaded to the video card memory.
//Its purpose is to handle preprocessing on the model, and loading the vertex data from a file.
//-----------------------------------------------------------------------------------------------------------

#pragma once
#include<vector>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <string>
#include <DirectXMath.h>

using namespace DirectX;

enum class VertexType
{
	PT,				//Position and Texcoord
	PNTTB,			//Position, Normal, Texcoord, Tangent, Binormal
	PNT				//Position, Normal, Texcoord
};

struct PNTTBVertex
{
	XMFLOAT3 Pos;
	XMFLOAT3 Normal;
	XMFLOAT2 Tex;
	XMFLOAT3 Tangent;
	XMFLOAT3 Binormal;
};

struct PTVertex
{
	XMFLOAT3 Pos;
	XMFLOAT2 Tex;
};

struct PNTVertex
{
	XMFLOAT3 Pos;
	XMFLOAT3 Normal;
	XMFLOAT2 Tex;
};

struct BoundingBox
{
	XMFLOAT3 Min;
	XMFLOAT3 Max;
};

struct BoundingSphere
{
	XMFLOAT3 Center;
	float radius;
};

class RawMeshClass
{
private:
	BoundingBox mBoundingBox3D;
	BoundingSphere mBoundingSphere;
	void UpdateBoundingBox();
	D3D11_PRIMITIVE_TOPOLOGY m_topology;
public:
	RawMeshClass();
	~RawMeshClass();
	std::vector<PNTTBVertex> VertexList;
	std::vector<WORD> IndexList;
	bool LoadFromFile(std::string filename);
	bool SaveToFile(std::string filename);
	void AddVertex(PNTTBVertex v);
	void AddVertex(float x, float y, float z,
		float tx, float ty);
	void AddVertex(XMFLOAT3 pos, XMFLOAT3 norm, XMFLOAT2 tex, XMFLOAT3 tangent, XMFLOAT3 binormal);
	void AddTriangle(WORD i, WORD j, WORD k);
	void AddSegment(WORD i, WORD j);
	void SmoothNormals();
	void clear();
	const D3D11_PRIMITIVE_TOPOLOGY GetTopology();
	void SetTopology(D3D11_PRIMITIVE_TOPOLOGY topology);
	const BoundingBox GetBoundingBox();
	const BoundingSphere GetBoundingSphere();
	void GenerateVertexToPositionMap(float fError);
	void ConvertPNTtoPNTTB(PNTVertex* PNTVertexList);
	void CalculateNormals();
	void CalculateNormTangBinom();
	std::vector<int> VertexToPositionMap;
};