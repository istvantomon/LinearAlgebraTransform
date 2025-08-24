//-------------------------------------------------------------------------
//ModelClass handles a collection of meshes that belong together
//-------------------------------------------------------------------------

#pragma once

#include "Mesh.h"
#include "loadmesh.h"

class ModelClass
{
public:
	ModelClass();
	void AddMesh(Mesh* mesh);
	bool AddMesh(D3DClass* device, std::string filename);
	void SetWorldMatrix(XMMATRIX m);
	void MatrixTransform(XMMATRIX m);
	BoundingBox GetBoundingBox();
	void SetToCenter();
	void AdjustToPosition(XMFLOAT3 pos);
	void AdjustToPositionAndSize(XMFLOAT3 pos, float fsize);
	int numElements();
	bool LoadFromFile(D3DClass* device, std::string filename);
	std::vector<Mesh*> MeshElements;
	void Hide();
	void Show();
	XMMATRIX GetWorldMatrix();
private:
	bool bHidden;
	bool bCentered;
	XMMATRIX mCenter;
	XMMATRIX mWorld;
	BoundingBox mBoundingBox ;
};