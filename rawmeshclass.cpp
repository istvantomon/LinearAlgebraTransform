#include "rawmeshclass.h"
#include <math.h>
#include <fstream>
#include <sstream>

void RawMeshClass::ConvertPNTtoPNTTB(PNTVertex* PNTVertexList)
{
	VertexList.clear();
	if (m_topology == D3D10_PRIMITIVE_TOPOLOGY_TRIANGLELIST)
	{
		for (int i = 0; i < IndexList.size(); i++)
		{
			PNTVertex A = PNTVertexList[IndexList[i]];
			int j, k;
			if (i % 3 == 0)
			{
				j = i + 1;
				k = i + 2;
			}
			else if (i % 3 == 1)
			{
				j = i + 1;
				k = i - 1;
			}
			else
			{
				j = i - 2;
				k = i - 1;
			}
			PNTVertex B = PNTVertexList[IndexList[j]];
			PNTVertex C = PNTVertexList[IndexList[k]];
			XMFLOAT3 D = XMFLOAT3(B.Pos.x - A.Pos.x, B.Pos.y - A.Pos.y, B.Pos.z - A.Pos.z);
			XMFLOAT3 E = XMFLOAT3(C.Pos.x - A.Pos.x, C.Pos.y - A.Pos.y, C.Pos.z - A.Pos.z);
			XMFLOAT2 F = XMFLOAT2(B.Tex.x - A.Tex.x, B.Tex.y - A.Tex.y);
			XMFLOAT2 G = XMFLOAT2(C.Tex.x - A.Tex.x, C.Tex.y - A.Tex.y);
			XMFLOAT3 T, U;
			float d = (F.x * G.y - F.y * G.x);
			T.x = (G.y * D.x - F.y * E.x) / d;
			T.y = (G.y * D.y - F.y * E.y) / d;
			T.z = (G.y * D.z - F.y * E.z) / d;
			U.x = (-G.x * D.x + F.x * E.x) / d;
			U.y = (-G.x * D.y + F.x * E.y) / d;
			U.z = (-G.x * D.z + F.x * E.z) / d;
			//XMFLOAT3 T1, U1;
			float n = sqrt(T.x * T.x + T.y * T.y + T.z * T.z);
			T.x = T.x / n; T.y = T.y / n; T.z = T.z / n;
			n = sqrt(U.x * U.x + U.y * U.y + U.z * U.z);
			U.x = U.x / n; U.y = U.y / n; U.z = U.z / n;
			PNTTBVertex v;
			v.Pos = A.Pos;
			v.Normal = A.Normal;
			v.Tex = A.Tex;
			v.Tangent = T;
			v.Binormal = U;
			VertexList.push_back(v);
		}
	}
	if (m_topology == D3D10_PRIMITIVE_TOPOLOGY_LINELIST)
	{
		for (int i = 0; i < IndexList.size(); i++)
		{
			PNTVertex A = PNTVertexList[IndexList[i]];
			PNTTBVertex v;
			v.Pos = A.Pos;
			v.Normal = A.Normal;
			v.Tex = A.Tex;
			v.Tangent = XMFLOAT3(0.0f,0.0f,0.0f);
			v.Binormal = XMFLOAT3(0.0f,0.0f,0.0f);
			VertexList.push_back(v);
		}
	}
}

void RawMeshClass::CalculateNormals()
{
	if (m_topology != D3D10_PRIMITIVE_TOPOLOGY_TRIANGLELIST)
		return;
	std::vector<XMFLOAT3> normals(VertexList.size(), XMFLOAT3(0.0f, 0.0f, 0.0f));
	for (int i = 0; i < IndexList.size() / 3; i++)
	{
		PNTTBVertex A = VertexList[IndexList[3 * i]];
		PNTTBVertex B = VertexList[IndexList[3 * i + 1]];
		PNTTBVertex C = VertexList[IndexList[3 * i + 2]];
		XMFLOAT3 D = XMFLOAT3(B.Pos.x - A.Pos.x, B.Pos.y - A.Pos.y, B.Pos.z - A.Pos.z);
		XMFLOAT3 E = XMFLOAT3(C.Pos.x - A.Pos.x, C.Pos.y - A.Pos.y, C.Pos.z - A.Pos.z);
		XMFLOAT3 N= XMFLOAT3(
			D.y * E.z - D.z * E.y,
			D.z * E.x - D.x * E.z,
			D.x * E.y - D.y * E.x
		);
		float n = sqrt(N.x * N.x + N.y * N.y + N.z * N.z);
		if (n > 0.0f)
		{
			N.x /= n; N.y /= n; N.z /= n;
			normals[IndexList[3 * i]].x += N.x;
			normals[IndexList[3 * i]].y += N.y;
			normals[IndexList[3 * i]].z += N.z;
			normals[IndexList[3 * i + 1]].x += N.x;
			normals[IndexList[3 * i + 1]].y += N.y;
			normals[IndexList[3 * i + 1]].z += N.z;
			normals[IndexList[3 * i + 2]].x += N.x;
			normals[IndexList[3 * i + 2]].y += N.y;
			normals[IndexList[3 * i + 2]].z += N.z;
		}
	}
	for (int i = 0; i < VertexList.size(); i++)
	{

		VertexList[i].Normal.x = normals[i].x ;
		VertexList[i].Normal.y = normals[i].y ;
		VertexList[i].Normal.z = normals[i].z ;
		float n = sqrt(VertexList[i].Normal.x * VertexList[i].Normal.x +
			VertexList[i].Normal.y * VertexList[i].Normal.y +
			VertexList[i].Normal.z * VertexList[i].Normal.z);
		if (n > 0.0f)
		{
			VertexList[i].Normal.x /= n;
			VertexList[i].Normal.y /= n;
			VertexList[i].Normal.z /= n;
		}
	}
}

void RawMeshClass::CalculateNormTangBinom()
{
	CalculateNormals();
	for (int i = 0; i < VertexList.size(); i++)
	{
		XMFLOAT3 norm = VertexList[i].Normal;
		XMFLOAT3 tang  = XMFLOAT3(norm.y,- norm.x,0.0);
		float n = sqrt(tang.x * tang.x + tang.y * tang.y + tang.z * tang.z);
		if (n > 0.0f)
		{
			tang.x /= n; tang.y /= n; tang.z /= n;
		}
		VertexList[i].Tangent = tang;
		VertexList[i].Binormal = XMFLOAT3(
			norm.y * tang.z - norm.z * tang.y,
			norm.z * tang.x - norm.x * tang.z,
			norm.x * tang.y - norm.y * tang.x
		);
	}
}

void RawMeshClass::UpdateBoundingBox()
{ 
	PNTTBVertex v = VertexList.back();
	if (VertexList.size() == 1)
	{
		mBoundingBox3D.Min = v.Pos;
		mBoundingBox3D.Max = v.Pos;
	}
	else
	{
		if (mBoundingBox3D.Min.x > v.Pos.x)
			mBoundingBox3D.Min.x = v.Pos.x;
		if (mBoundingBox3D.Min.y > v.Pos.y)
			mBoundingBox3D.Min.y = v.Pos.y;
		if (mBoundingBox3D.Min.z > v.Pos.z)
			mBoundingBox3D.Min.z = v.Pos.z;
		if (mBoundingBox3D.Max.x < v.Pos.x)
			mBoundingBox3D.Max.x = v.Pos.x;
		if (mBoundingBox3D.Max.y < v.Pos.y)
			mBoundingBox3D.Max.y = v.Pos.y;
		if (mBoundingBox3D.Max.z < v.Pos.z)
			mBoundingBox3D.Max.z = v.Pos.z;
	}
}

RawMeshClass::RawMeshClass()
{
	m_topology = D3D10_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
	mBoundingSphere.radius = -1;
}

RawMeshClass::~RawMeshClass()
{
	IndexList.clear();
	VertexList.clear();
}

bool RawMeshClass::LoadFromFile(std::string filename)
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
	std::vector<PNTVertex> PNTVertexList;
	IndexList.clear();
	VertexToPositionMap.clear();
	std::vector<XMFLOAT3> vertices;
	std::vector<XMFLOAT2> texcoords;
	std::vector<XMFLOAT3> normals;

	std::string line;
	int numfaces = 0;
	while (std::getline(file, line))
	{
		std::istringstream isline(line);
		std::string w;
		isline >> w;
		if (w == "v")
		{
			float x, y, z;
			isline >> x >> y >> z;
			if (vertices.size() == 0)
			{
				mBoundingBox3D.Min = XMFLOAT3(x,y,z);
				mBoundingBox3D.Max = XMFLOAT3(x,y,z);
			}
			else
			{
				if (x < mBoundingBox3D.Min.x)
					mBoundingBox3D.Min.x = x;
				if (y < mBoundingBox3D.Min.y)
					mBoundingBox3D.Min.y = y;
				if (z < mBoundingBox3D.Min.z)
					mBoundingBox3D.Min.z = z;
				if (x > mBoundingBox3D.Max.x)
					mBoundingBox3D.Max.x = x;
				if (y > mBoundingBox3D.Max.y)
					mBoundingBox3D.Max.y = y;
				if (z > mBoundingBox3D.Max.z)
					mBoundingBox3D.Max.z = z;
			}
			vertices.push_back(XMFLOAT3(x, y, z));
		}
		else if (w == "vt")
		{
			float x, y;
			isline >> x >> y;
			texcoords.push_back(XMFLOAT2(x, 1.0f - y));
		}
		else if (w == "vn")
		{
			float x, y, z;
			isline >> x >> y >> z;
			normals.push_back(XMFLOAT3(x, y, z));
		}
		else if (w == "f")
		{
			m_topology= D3D10_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
			std::string face;
			while (isline >> face)
			{
				for (int i = 0; i < face.length(); i++)
				{
					if (face[i] == '/')
					{
						face[i] = ' ';
					}
				}
				std::istringstream facestr(face);
				int a, b, c;
				facestr >> a >> b >> c;
				PNTVertex v;
				v.Pos = vertices[a - 1];
				v.Tex = texcoords[b - 1];
				v.Normal = normals[c - 1];
				PNTVertexList.push_back(v);
				VertexToPositionMap.push_back(a - 1);
			}
			IndexList.push_back(3 * numfaces);
			IndexList.push_back(3 * numfaces+1);
			IndexList.push_back(3 * numfaces+2);
			numfaces += 1;
		}
		else if (w == "l")
		{
			m_topology = D3D10_PRIMITIVE_TOPOLOGY_LINELIST;
			int a, b;
			isline >> a >> b;
			PNTVertex v;
			v.Pos = vertices[a - 1];
			v.Tex = XMFLOAT2(0.0f, 0.0f);
			v.Normal = XMFLOAT3(0.0f, 0.0f, 1.0f);
			PNTVertexList.push_back(v);
			VertexToPositionMap.push_back(a - 1);
			IndexList.push_back(2 * numfaces);
			v.Pos = vertices[b - 1];
			v.Tex = XMFLOAT2(1.0f, 1.0f);
			v.Normal = XMFLOAT3(0.0f, 0.0f, 1.0f);
			PNTVertexList.push_back(v);
			VertexToPositionMap.push_back(b - 1);
			IndexList.push_back(2 * numfaces + 1);
			numfaces += 1;
		}

	}

	file.close();

	ConvertPNTtoPNTTB(&PNTVertexList[0]);
	PNTVertexList.clear();

	return true;
}

bool RawMeshClass::SaveToFile(std::string filename)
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

	for (int i = 0; i < VertexList.size(); i++)
	{
		file << "v " << VertexList[i].Pos.x << " " << VertexList[i].Pos.y << " " << VertexList[i].Pos.z << std::endl;
	}
	
	if (m_topology == D3D10_PRIMITIVE_TOPOLOGY_TRIANGLELIST)
	{
		for (int i = 0; i < VertexList.size(); i++)
		{
			file << "vt " << VertexList[i].Tex.x << " " << VertexList[i].Tex.y << std::endl;
		}
		for (int i = 0; i < VertexList.size(); i++)
		{
			file << "vn " << VertexList[i].Normal.x << " " << VertexList[i].Normal.y << " " << VertexList[i].Normal.z << std::endl;
		}
	}
	

	switch (m_topology)
	{
	case D3D10_PRIMITIVE_TOPOLOGY_TRIANGLELIST:
	{
		for (int i = 0; i < IndexList.size()/3; i++)
		{
			file << "f " << IndexList[3 * i] + 1 << "/" << IndexList[3 * i] + 1 << "/" << IndexList[3 * i] + 1 << " ";
			file << IndexList[3 * i + 1] + 1 << "/" << IndexList[3 * i + 1] + 1 << "/" << IndexList[3 * i + 1] + 1 << " ";
			file <<  IndexList[3 * i + 2] + 1 << "/" << IndexList[3 * i + 2] + 1 << "/" << IndexList[3 * i + 2] + 1 << std::endl;
		}
		break;
	}
	case D3D10_PRIMITIVE_TOPOLOGY_LINELIST:
	{
		for (int i = 0; i < IndexList.size() / 2; i++)
		{
			file << "l " << IndexList[2 * i] + 1 << " " << IndexList[2 * i+1] + 1 << std::endl;
		}
		break;
	}
	}

	file.close();
	return true;
}

void RawMeshClass::AddVertex(PNTTBVertex v)
{
	VertexList.push_back(v);
	UpdateBoundingBox();
}

void RawMeshClass::AddVertex(float x, float y, float z, float tx, float ty)
{
	PNTTBVertex v;
	v.Pos = XMFLOAT3(x, y, z);
	v.Tex = XMFLOAT2(tx, ty);
	v.Normal = XMFLOAT3(0.0f, 0.0f, 0.0f);
	v.Binormal = XMFLOAT3(0.0f, 0.0f, 0.0f);
	v.Tangent = XMFLOAT3(0.0f, 0.0f, 0.0f);
	AddVertex(v);
}

void RawMeshClass::AddVertex(XMFLOAT3 pos, XMFLOAT3 norm, XMFLOAT2 tex, XMFLOAT3 tangent, XMFLOAT3 binormal)
{
	PNTTBVertex v;
	v.Pos = pos;
	v.Normal = norm;
	v.Tex = tex;
	v.Tangent = tangent;
	v.Binormal = binormal;
	AddVertex(v);
}

void RawMeshClass::AddTriangle(WORD i, WORD j, WORD k)
{
	IndexList.push_back(i);
	IndexList.push_back(j);
	IndexList.push_back(k);
}

void RawMeshClass::AddSegment(WORD i, WORD j)
{
	IndexList.push_back(i);
	IndexList.push_back(j);
}

void RawMeshClass::SmoothNormals()
{
	std::vector<XMVECTOR> normals;
	std::vector<XMVECTOR> tangents;
	std::vector<XMVECTOR> binormals;
	normals.resize(VertexList.size());
	tangents.resize(VertexList.size());
	binormals.resize(VertexList.size());
	for (int i = 0; i < normals.size(); i++)
	{
		normals[i] = XMVectorZero();
		tangents[i] = XMVectorZero();
		binormals[i] = XMVectorZero();
	}
	//Add the normals for every vertex.
	for (int i = 0; i < VertexList.size(); i++)
	{
		int ind = VertexToPositionMap[i];
		normals[ind] += XMLoadFloat3(&VertexList[i].Normal);
		tangents[ind] += XMLoadFloat3(&VertexList[i].Tangent);
		binormals[ind] += XMLoadFloat3(&VertexList[i].Binormal);
	}
	//Normalize the normals.
	for (int i = 0; i < normals.size(); i++)
	{
		normals[i] = XMVector3Normalize(normals[i]);
		tangents[i] = XMVector3Normalize(tangents[i]);
		binormals[i] = XMVector3Normalize(binormals[i]);
	}
		//Put the averaged normals back.
	for (int i = 0; i < VertexList.size(); i++)
	{
		int ind = VertexToPositionMap[i];
		XMStoreFloat3(&VertexList[i].Normal, normals[ind]);
		XMStoreFloat3(&VertexList[i].Tangent, tangents[ind]);
		XMStoreFloat3(&VertexList[i].Binormal, binormals[ind]);

	}
}

void RawMeshClass::clear()
{
	IndexList.clear();
	VertexList.clear();
}

const D3D11_PRIMITIVE_TOPOLOGY RawMeshClass::GetTopology()
{
	return m_topology;
}

void RawMeshClass::SetTopology(D3D11_PRIMITIVE_TOPOLOGY topology)
{
	m_topology = topology;
}

const BoundingBox RawMeshClass::GetBoundingBox()
{
	return mBoundingBox3D;
}

const BoundingSphere RawMeshClass::GetBoundingSphere()
{
	if (mBoundingSphere.radius >-0.5)
		return mBoundingSphere;

	//Ritter's algorithm

	//Take an arbitrary point x
	XMVECTOR x = XMLoadFloat3(&VertexList[0].Pos);

	//Calculate the point y that is furthest from x
	XMVECTOR y = x;
	float maxdist = 0;
	for (int i = 1; i < VertexList.size(); i++)
	{
		XMVECTOR u = XMLoadFloat3(&VertexList[i].Pos);
		float dist = XMVectorGetX(XMVector3Length(x-u));
		if (dist > maxdist)
		{
			maxdist = dist;
			y = u;
		}
	}

	//Calculate the point z that is furthest from y
	maxdist = 0;
	XMVECTOR z = y;
	for (int i = 0; i < VertexList.size(); i++)
	{
		XMVECTOR u = XMLoadFloat3(&VertexList[i].Pos);
		float dist = XMVectorGetX(XMVector3Length(y - u));
		if (dist > maxdist)
		{
			maxdist = dist;
			z = u;
		}
	}

	//Iterate to find the center of the sphere
	XMVECTOR center = (y + z) / 2.0f;
	float radius = XMVectorGetX(XMVector3Length(center - y));

	for (int i= 0; i < VertexList.size(); i++)
	{
		XMVECTOR u = XMLoadFloat3(&VertexList[i].Pos);
		float dist = XMVectorGetX(XMVector3Length(center - u));
		if (dist > radius)
		{
			center = center + (dist-radius)*0.5*(u-center);
			radius = 0.5*(dist+radius);
		}
	}
	XMFLOAT3 centerf;
	XMStoreFloat3(&centerf,center);
	return BoundingSphere{ centerf, radius };
}

void RawMeshClass::GenerateVertexToPositionMap(float fError)
{
	VertexToPositionMap.clear();
	VertexToPositionMap.resize(VertexList.size());
	std::vector<XMFLOAT3> Pos;
	for (int i = 0; i < VertexList.size(); i++)
	{
		bool found = false;
		for (int j = 0; j < Pos.size(); j++)
		{
			if (abs(VertexList[i].Pos.x - Pos[j].x) < fError)
			{
				if (abs(VertexList[i].Pos.y - Pos[j].y) < fError)
				{
					if (abs(VertexList[i].Pos.z - Pos[j].z) < fError)
					{
						VertexToPositionMap[i] = j;
						found = true;
					}
				}
			}
		}
		if (!found)
		{
			Pos.push_back(VertexList[i].Pos);
			VertexToPositionMap[i] = Pos.size() - 1;
		}
	}
}
