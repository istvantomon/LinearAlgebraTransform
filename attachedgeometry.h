//--------------------------------------------------------------------------------------------------------------------------
//Creating geometry on the surface of models, for various effects like fire, spikes, hair, spikes, smoke, particle emission
//--------------------------------------------------------------------------------------------------------------------------

#pragma once

#include "Mesh.h"
#include "rawmeshclass.h"

#define PI 3.141592f

struct AttachedGeometrySetup
{
	AttachedGeometrySetup();
	float density;
	XMFLOAT2 size;
	XMFLOAT3 direction;
	float angle;
	float variation;
	XMFLOAT4 color;
	float speed;
	float lifetime;
	float hardness;
};

float rand01(); //Generates random number between 0 and 1
float rand_range(float a, float b);

RawMeshClass* CreateRawGeometryFromMesh(RawMeshClass* mesh, float density, XMFLOAT2 size, XMFLOAT3 direction, float angle);
RawMeshClass* CreateRawGeometryFromMesh(RawMeshClass* mesh, AttachedGeometrySetup* setup);

RawMeshClass* CreateSpikesFromMesh(RawMeshClass* mesh, float density, XMFLOAT2 size, XMFLOAT3 direction, float angle, float variation);
RawMeshClass* CreateSpikesFromMesh(RawMeshClass* mesh, AttachedGeometrySetup* setup);

RawMeshClass* CreateParticleEmissionFromMesh(RawMeshClass* mesh, float density, float size, XMFLOAT3 direction, float angle, float speed, float lifetime, float variation, XMFLOAT4 color);
RawMeshClass* CreateParticleEmissionFromMesh(RawMeshClass* mesh, AttachedGeometrySetup* setup);

RawMeshClass* CreateSmokeSpritesInBox(XMFLOAT3 vMin, XMFLOAT3 vMax, float density, float size);
RawMeshClass* CreateSmokeSpritesInBoundingBox(RawMeshClass* mesh, float density, float size);
RawMeshClass* CreateFurOnSurface(RawMeshClass* mesh, float density, float size, float hardness, XMFLOAT3 color);
RawMeshClass* CreateFurOnLineList(RawMeshClass* mesh, float density, float size, float hardness, XMFLOAT3 color);
RawMeshClass* CreateRawGeometryFromLinelist(RawMeshClass* mesh, float size, int numperedge);


