//-------------------------------------------------------------------------------------------------
//Collection of simple shapes
//-------------------------------------------------------------------------------------------------

#pragma once
#include "Mesh.h"
#include "rawmeshclass.h"

RawMeshClass* Cylinder(int n, float fheight, float fradius);
RawMeshClass* BoxWireframe(XMFLOAT3 size);
RawMeshClass* SphereWireframe(int num_horizontal, int num_vertical, float radius);
//RawMeshClass* BoxSolid(XMFLOAT3 size);
RawMeshClass* SphereParticles(int n, float radius, float size, float speed,XMFLOAT3 color);
RawMeshClass* Plane(int n, float size);
RawMeshClass* PlaneGrid(int n, XMFLOAT4 fArea);
RawMeshClass* HexagonalGrid(int n, float size);
RawMeshClass* Polygon2DFromVertexList(std::vector<XMFLOAT2>& vertexList);

void AdjustToFloor(Mesh* mesh, float height);
bool isCounterClockwise(const XMFLOAT2& a, const XMFLOAT2& b, const XMFLOAT2& c);