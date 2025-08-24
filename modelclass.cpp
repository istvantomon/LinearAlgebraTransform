#include "modelclass.h"

ModelClass::ModelClass()
{
	bCentered = false;
	MeshElements.clear();
	bHidden = false;
}

void ModelClass::AddMesh(Mesh* mesh)
{
	BoundingBox box=mesh->mGeometry->mRawData->GetBoundingBox();
	MeshElements.push_back(mesh);
	if (MeshElements.size() == 1)
	{
		mBoundingBox = box;
	}
	else
	{
		if (mBoundingBox.Min.x > box.Min.x)
			mBoundingBox.Min.x = box.Min.x;
		if (mBoundingBox.Min.y > box.Min.y)
			mBoundingBox.Min.y = box.Min.y;
		if (mBoundingBox.Min.z > box.Min.z)
			mBoundingBox.Min.z = box.Min.z;

		if (mBoundingBox.Max.x < box.Max.x)
			mBoundingBox.Max.x = box.Max.x;
		if (mBoundingBox.Max.y < box.Max.y)
			mBoundingBox.Max.y = box.Max.y;
		if (mBoundingBox.Max.z < box.Max.z)
			mBoundingBox.Max.z = box.Max.z;
		
	}
}

bool ModelClass::AddMesh(D3DClass* device, std::string filename)
{
	Mesh* mesh;
	mesh = new Mesh;
	if (!mesh->LoadFromFile(device, filename))
		return false;

	AddMesh(mesh);
	return true;
}

void ModelClass::SetWorldMatrix(XMMATRIX m)
{
	if (!bCentered)
	{
		mWorld = m;
	}
	else
	{
		mWorld = mCenter * m;
	}
	for (int i = 0; i < MeshElements.size(); i++)
		MeshElements[i]->Attributes.mWorld = mWorld;
}

void ModelClass::MatrixTransform(XMMATRIX m)
{
	SetWorldMatrix(mWorld*m);
}

BoundingBox ModelClass::GetBoundingBox()
{
	return mBoundingBox;
}

void ModelClass::SetToCenter()
{
	float x = (mBoundingBox.Min.x + mBoundingBox.Max.x) / 2.0f;
	float y = (mBoundingBox.Min.y + mBoundingBox.Max.y) / 2.0f;
	float z = (mBoundingBox.Min.z + mBoundingBox.Max.z) / 2.0f;
	mCenter = DirectX::XMMatrixTranslation(-x, -y, -z);
	bCentered = false;
	SetWorldMatrix(mCenter);
	bCentered = true;
}

void ModelClass::AdjustToPosition(XMFLOAT3 pos)
{
	float s = max(mBoundingBox.Max.x - mBoundingBox.Min.x, mBoundingBox.Max.y - mBoundingBox.Min.y);
	s = max(s, mBoundingBox.Max.z - mBoundingBox.Min.z);
	float x = (mBoundingBox.Min.x + mBoundingBox.Max.x) / 2.0f;
	float y = (mBoundingBox.Min.y + mBoundingBox.Max.y) / 2.0f;
	float z = (mBoundingBox.Min.z + mBoundingBox.Max.z) / 2.0f;
	XMMATRIX mtrans1 = XMMatrixTranslation(pos.x-x, pos.y-y, pos.z-z);
	SetWorldMatrix(mtrans1);
}

void ModelClass::AdjustToPositionAndSize(XMFLOAT3 pos, float fsize)
{
	float s = max(mBoundingBox.Max.x - mBoundingBox.Min.x, mBoundingBox.Max.y - mBoundingBox.Min.y);
	s = max(s, mBoundingBox.Max.z - mBoundingBox.Min.z);
	float x = (mBoundingBox.Min.x + mBoundingBox.Max.x) / 2.0f;
	float y = (mBoundingBox.Min.y + mBoundingBox.Max.y) / 2.0f;
	float z = (mBoundingBox.Min.z + mBoundingBox.Max.z) / 2.0f;
	XMMATRIX mtrans1=XMMatrixTranslation(-x, -y, -z);
	XMMATRIX mtrans2 = XMMatrixTranslation(pos.x, pos.y, pos.z);
	XMMATRIX mscale = XMMatrixScaling(fsize / s, fsize / s, fsize / s);
	SetWorldMatrix( mtrans1*mscale*mtrans2);
}

int ModelClass::numElements()
{
	return MeshElements.size();
}

bool ModelClass::LoadFromFile(D3DClass* device, std::string filename)
{
	MeshInfoArrayClass* m_infoarray=new MeshInfoArrayClass;
	if (!m_infoarray->parcefile(filename))
		return false;

	for (int i = 0; i < m_infoarray->meshinfo.size(); i++)
	{
		Mesh* m_mesh = new Mesh;
		m_mesh->CreateFromMeshInfo(device, m_infoarray->meshinfo[i],0);
		AddMesh(m_mesh);

	}

	delete m_infoarray;
	return true;
}

void ModelClass::Hide()
{
	bHidden = true;
	for (int i = 0; i < MeshElements.size(); i++)
	{
		MeshElements[i]->bHidden = true;
	}
}

void ModelClass::Show()
{
	bHidden = false;
	for (int i = 0; i < MeshElements.size(); i++)
	{
		MeshElements[i]->bHidden = false;
	}
}

XMMATRIX ModelClass::GetWorldMatrix()
{
	return mWorld;
}
