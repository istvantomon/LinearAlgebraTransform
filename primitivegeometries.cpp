#include "primitivegeometries.h"
#include "attachedgeometry.h"
#include <map>
#include <array>


RawMeshClass* Cylinder(int n, float fheight, float fradius)
{
	RawMeshClass* mRawData = new RawMeshClass;

	PNTTBVertex* vert = new PNTTBVertex[2 * n + 2];
	for (int i = 0; i <= n; i++)
	{
		float alpha = 2.0f * PI * (float)i / (float)n;
		float beta = 2.0f * PI * ((float)(i)+0.5f) / (float)n;
		vert[2 * i].Pos = XMFLOAT3(fradius * cos(alpha), fheight / 2.0f, fradius * sin(alpha));
		vert[2 * i + 1].Pos = XMFLOAT3(fradius * cos(beta), -fheight / 2.0f, fradius * sin(beta));
	//	vert[2 * i].Pos = XMFLOAT3((fradius-fheight/2.0f) * cos(alpha), (fradius - fheight / 2.0f) * sin(alpha),0.0f);
	//	vert[2 * i + 1].Pos = XMFLOAT3((fradius + fheight / 2.0f) * cos(beta), (fradius + fheight / 2.0f) * sin(beta),0.0f);
		vert[2 * i].Tex = XMFLOAT2((float)i / (float)n, 1.0f);
		vert[2 * i + 1].Tex = XMFLOAT2(((float)i+0.5f) / (float)n, 0.0f);
		vert[2 * i].Normal = XMFLOAT3(cos(alpha), 0.0f, sin(alpha));
		vert[2 * i + 1].Normal = XMFLOAT3(cos(beta), 0.0f, sin(beta));
		vert[2 * i].Tangent = XMFLOAT3(0.0f, 1.0f, 0.0f);
		vert[2 * i + 1].Tangent = XMFLOAT3(0.0f, 1.0f, 0.0f);
		vert[2 * i].Binormal = XMFLOAT3(-sin(alpha), 0.0f, cos(alpha));
		vert[2 * i + 1].Binormal = XMFLOAT3(-sin(beta), 0.0f, cos(beta));

	}

	for (int i = 0; i < 2 * n + 2; i++)
	{
		mRawData->AddVertex(vert[i]);
	}
	for (int i = 0; i < 2 * n + 2; i++)
	{
		vert[i].Normal.x *= -1.0f;
		vert[i].Normal.y *= -1.0f;
		vert[i].Normal.z *= -1.0f;
		mRawData->AddVertex(vert[i]);
	}

	for (int i = 0; i < n; i++)
	{
		mRawData->AddTriangle(2 * i + 1, 2 * i, (2 * i + 2));
		mRawData->AddTriangle(2 * i + 1, (2 * i + 2), (2 * i + 3));
		mRawData->AddTriangle(2 * i + 2 * n + 2, 2 * i + 1 + 2 * n + 2, 2 * n + 2 + (2 * i + 2));
		mRawData->AddTriangle(2 * n + 2 + (2 * i + 2), 2 * n + 2 + 2 * i + 1, 2 * n + 2 + (2 * i + 3));
	}

	mRawData->GenerateVertexToPositionMap(0.001f);
	delete[] vert;
	return mRawData;
}

RawMeshClass* BoxWireframe(XMFLOAT3 size)
{
	RawMeshClass* mRawData = new RawMeshClass;
	mRawData->SetTopology(D3D10_PRIMITIVE_TOPOLOGY_LINELIST);

	mRawData->AddVertex(-0.5f * size.x, -0.5f * size.y, -0.5f * size.z,0.0f,0.0f);
	mRawData->AddVertex(-0.5f * size.x, -0.5f * size.y,  0.5f * size.z, 0.0f, 0.0f);
	mRawData->AddVertex(-0.5f * size.x,  0.5f * size.y, -0.5f * size.z, 0.0f, 0.0f);
	mRawData->AddVertex(-0.5f * size.x,  0.5f * size.y,  0.5f * size.z, 0.0f, 0.0f);
	mRawData->AddVertex( 0.5f * size.x, -0.5f * size.y, -0.5f * size.z, 0.0f, 0.0f);
	mRawData->AddVertex( 0.5f * size.x, -0.5f * size.y, 0.5f * size.z, 0.0f, 0.0f);
	mRawData->AddVertex( 0.5f * size.x, 0.5f * size.y, -0.5f * size.z, 0.0f, 0.0f);
	mRawData->AddVertex( 0.5f * size.x, 0.5f * size.y, 0.5f * size.z, 0.0f, 0.0f);
	
	mRawData->AddSegment(0, 1);
	mRawData->AddSegment(0, 2);
	mRawData->AddSegment(0, 4);
	mRawData->AddSegment(1, 3);
	mRawData->AddSegment(1, 5);
	mRawData->AddSegment(2, 3);
	mRawData->AddSegment(2, 6);
	mRawData->AddSegment(3, 7);
	mRawData->AddSegment(4, 5);
	mRawData->AddSegment(4, 6);
	mRawData->AddSegment(5, 7);
	mRawData->AddSegment(6, 7);
	
	return mRawData;
}

RawMeshClass* SphereWireframe(int num_horizontal, int num_vertical, float radius)
{
	RawMeshClass* mRawData = new RawMeshClass;
	mRawData->SetTopology(D3D10_PRIMITIVE_TOPOLOGY_LINELIST);

	int index=0;
	std::map<std::pair<int,int>,int> index_map;
	for (int i=0;i<num_horizontal;i++)
	{
		for (int j=-num_vertical+1;j<=num_vertical-1;j++)
		{	
			index_map[std::make_pair(i, j)] = index;
			index++;
			float alpha=2.0*(float)i*PI/(float)num_horizontal;
			float beta=PI*(float)j/(2.0*(float)num_vertical);

			mRawData->AddVertex(radius * cos(alpha)*cos(beta), radius * sin(alpha)*cos(beta), radius*sin(beta), 0.0f, 0.0f);
		}
	}

	for (int i = 0; i < num_horizontal; i++)
	{
		for (int j = -num_vertical + 1; j <= num_vertical - 1; j++)
		{
			int next_i = (i + 1) % num_horizontal;
			mRawData->AddSegment(index_map[std::make_pair(i, j)], index_map[std::make_pair(next_i, j)]);
			if (j+1<num_vertical)
				mRawData->AddSegment(index_map[std::make_pair(i, j)], index_map[std::make_pair(i, j+1)]);
		}
	}
	mRawData->AddVertex(0.0, 0.0, radius, 0.0f, 0.0f);
	int top_index = index;
	index++;
	mRawData->AddVertex(0.0, 0.0, -radius, 0.0f, 0.0f);
	int bottom_index = index;
	for (int i = 0; i < num_horizontal; i++)
	{
		mRawData->AddSegment(index_map[std::make_pair(i, num_vertical - 1)], top_index);
		mRawData->AddSegment(index_map[std::make_pair(i, -num_vertical + 1)], bottom_index);
	}
	

	return mRawData;
}

/*
RawMeshClass* BoxSolid(XMFLOAT3 size)
{
	RawMeshClass* mRawData = new RawMeshClass;

	mRawData->AddVertex(-0.5f * size.x, -0.5f * size.y, -0.5f * size.z, 0.0f, 0.0f);
	mRawData->AddVertex(-0.5f * size.x, -0.5f * size.y, 0.5f * size.z, 0.0f, 0.0f);
	mRawData->AddVertex(-0.5f * size.x, 0.5f * size.y, -0.5f * size.z, 0.0f, 0.0f);
	mRawData->AddVertex(-0.5f * size.x, 0.5f * size.y, 0.5f * size.z, 0.0f, 0.0f);
	mRawData->AddVertex(0.5f * size.x, -0.5f * size.y, -0.5f * size.z, 0.0f, 0.0f);
	mRawData->AddVertex(0.5f * size.x, -0.5f * size.y, 0.5f * size.z, 0.0f, 0.0f);
	mRawData->AddVertex(0.5f * size.x, 0.5f * size.y, -0.5f * size.z, 0.0f, 0.0f);
	mRawData->AddVertex(0.5f * size.x, 0.5f * size.y, 0.5f * size.z, 0.0f, 0.0f);

	return mRawData;
}
*/

RawMeshClass* SphereParticles(int n, float radius, float size, float speed, XMFLOAT3 color)
{
	RawMeshClass* mRawData= new RawMeshClass;
	for (int i = 0; i < n; i++)
	{
		float alpha = 2.0f * PI * rand01();
		float h = 2.0f * rand01()-1.0f;
		XMFLOAT3 dir = XMFLOAT3(cos(alpha)*sqrt(1-h*h), sin(alpha)*sqrt(1-h*h), h);
		XMFLOAT3 pos = XMFLOAT3(-radius * sin(alpha), cos(alpha),0.0f);

		XMFLOAT3 pdata = XMFLOAT3(speed, 2.0f*PI*rand01(),0.0f);
		mRawData->AddVertex(pos, dir, XMFLOAT2(size, 0.0f), pdata, color);
		mRawData->IndexList.push_back(i);
	}

	return mRawData;
}

RawMeshClass* Plane(int n, float size)
{
	RawMeshClass* mRawData = new RawMeshClass;


	for (int i = 0; i <= n; i++)
	{
		for (int j = 0; j <= n; j++)
		{
			PNTTBVertex vert;
			vert.Pos = XMFLOAT3(i * size / (float)n - 0.5 * size, 0.0f, j * size / (float)n - 0.5 * size);
			vert.Tex = XMFLOAT2(float(i%2), float(j%2));
			vert.Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
			vert.Tangent = XMFLOAT3(1.0f, 0.0f, 0.0f);
			vert.Binormal = XMFLOAT3(0.0f, 0.0f, 1.0f);
			mRawData->AddVertex(vert);
		}
	}

	for (int i = 0; i <n; i++)
	{
		for (int j = 0; j < n; j++)
		{
			mRawData->AddTriangle(i * (n + 1) + j, i * (n + 1) + j + 1, (i + 1) * (n + 1) + j);
			mRawData->AddTriangle( i * (n + 1) + j + 1, (i + 1) * (n + 1) + j + 1, (i + 1) * (n + 1) + j);
		}
	}

	mRawData->GenerateVertexToPositionMap(0.001f);

	return mRawData;
}

RawMeshClass* PlaneGrid(int n, XMFLOAT4 fArea)
{
	RawMeshClass* mRawData = new RawMeshClass;
	mRawData->SetTopology(D3D11_PRIMITIVE_TOPOLOGY_LINELIST);
	float fx = (fArea.z - fArea.x) / (float)n;
	float fy = (fArea.w - fArea.y) / (float)n;

	for (int i = 0; i <= n; i++)
	{		
		mRawData->AddVertex(fArea.x + (float)i * fx,0.0,fArea.y,0.0f,0.0f);
		mRawData->AddVertex(fArea.x + (float)i * fx,0.0, fArea.w,  0.0, 0.0f);
		mRawData->AddVertex(fArea.x , 0.0,fArea.y+ (float)i * fy,  0.0, 0.0f);
		mRawData->AddVertex(fArea.z , 0.0,fArea.y + (float)i * fy,  0.0, 0.0f);
		mRawData->AddSegment(4 * i, 4 * i + 1);
		mRawData->AddSegment(4 * i+2, 4 * i + 3);
	}

	return mRawData;
}

RawMeshClass* HexagonalGrid(int n, float size)
{
	RawMeshClass* mRawData = new RawMeshClass;
	mRawData->SetTopology(D3D11_PRIMITIVE_TOPOLOGY_LINELIST);
	int counter = 0;
	for (int i = -n; i <= n; i++)
	{
		for (int j= -n; j <= n; j++)
		{
			float x = 1.5 * size * i;
			float y =size * sqrt(3) * (0.5 * i + j);
			for (int k = 0; k < 6; k++)
			{
				mRawData->AddVertex(x + size*cos(2.0*PI*k/6.0), 0.0, y+size*sin(2.0*PI*k/6.0), 0.0f, 0.0f);
				mRawData->AddSegment(counter+k, counter + ((k+1)%6));
			}
			counter+=6;
		}	
	}
	return mRawData;
}

//---------------------------------------------------------------------------
//Create a polygon from a list of vertices
//----------------------------------------------------------------------------

bool isCounterClockwise(const XMFLOAT2& a, const XMFLOAT2& b, const XMFLOAT2& c) {
	float cross = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
	return  (cross > 0) ;
}

bool pointInTriangle(const XMFLOAT2& p, const XMFLOAT2& a, const XMFLOAT2& b, const XMFLOAT2& c) {
	float areaOrig = fabs((b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x));
	float area1 = fabs((a.x - p.x) * (b.y - p.y) - (a.y - p.y) * (b.x - p.x));
	float area2 = fabs((b.x - p.x) * (c.y - p.y) - (b.y - p.y) * (c.x - p.x));
	float area3 = fabs((c.x - p.x) * (a.y - p.y) - (c.y - p.y) * (a.x - p.x));
	return fabs(areaOrig - (area1 + area2 + area3)) < 1e-5;
}

std::vector<std::array<int, 3>> triangulate(std::vector<XMFLOAT2> poly) {
	std::vector<std::array<int, 3>> tris;
	int n = poly.size();
	std::vector<int> V(n);
	for (int i = 0; i < n; i++) V[i] = i;

	// Determine winding
	float area = 0;
	for (int i = 0; i < n; i++) {
		int j = (i + 1) % n;
		area += poly[i].x * poly[j].y - poly[j].x * poly[i].y;
	}
	bool ccw = area > 0;

	while (V.size() > 3) {
		bool earFound = false;
		for (size_t i = 0; i < V.size(); i++) {
			int prev = V[(i + V.size() - 1) % V.size()];
			int curr = V[i];
			int next = V[(i + 1) % V.size()];

			if (ccw!=isCounterClockwise(poly[prev], poly[curr], poly[next]))
				continue;

			bool containsPoint = false;
			for (size_t j = 0; j < V.size(); j++) {
				if (j == i || j == (i + 1) % V.size() || j == (i + V.size() - 1) % V.size()) continue;
				if (pointInTriangle(poly[V[j]], poly[prev], poly[curr], poly[next])) {
					containsPoint = true;
					break;
				}
			}
			if (containsPoint) continue;

			if (ccw)
				tris.push_back(std::array<int, 3>{ prev, curr, next });
			else
				tris.push_back(std::array<int, 3>{ next, curr, prev });
			V.erase(V.begin() + i);
			earFound = true;
			break;
		}
		if (!earFound) break; // Degenerate or bad polygon
	}
	if (ccw)
		tris.push_back(std::array<int, 3>{ V[0], V[1], V[2] });
	else
		tris.push_back(std::array<int, 3>{ V[2], V[1], V[0] });
	return tris;
}

RawMeshClass* Polygon2DFromVertexList(std::vector<XMFLOAT2>& vertexList)
{
	RawMeshClass* rawdata = new RawMeshClass;
	for (int i = 0; i < vertexList.size(); i++)
	{
		PNTTBVertex vert;
		vert.Pos = XMFLOAT3(vertexList[i].x, 0.0, vertexList[i].y);
		vert.Tex = XMFLOAT2(vertexList[i].x, vertexList[i].y);
		vert.Normal = XMFLOAT3(0.0, 1.0, 0.0);
		vert.Tangent = XMFLOAT3(0.0, 0.0, 1.0);
		vert.Binormal = XMFLOAT3(1.0, 0.0, 0.0);
		rawdata->AddVertex(vert);
	}
	std::vector<std::array<int, 3>> triangulation = triangulate(vertexList);
	for (auto triangle : triangulation)
		rawdata->AddTriangle(triangle[1], triangle[0], triangle[2]);

	return rawdata;
}

void AdjustToFloor(Mesh* mesh, float height)
{
	float h=mesh->GetRawData()->GetBoundingBox().Min.y;
	mesh->Attributes.mWorld = XMMatrixTranslation(0.0, height - h, 0.0);
}
