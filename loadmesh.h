//---------------------------------------------------------------------------------------------------------------------------
//Class for loading mesh information from files
//Mesh files have the following structure: (the order of lines is arbitrary and none of the lines is compulsory)
//  mesh				*filename.obj*	{PT, PNT, PNTTB}								- if not given, already existing geometry is assumed
//  vertexType			{PT,PNT,PNTTB}													- it is only necessary if mesh is not given
//  shader				*filename.fx*	*Vertex_Shader_Name*	*Pixel_Shader_Name*     - there can be several shaders listed, at least one is necessary
//	gshader				*filename.fx*   *Geometry_Shader_Name*
//  dshader				*filename.fx*	*Domain_Shader_Name*							- shader for tessellation
//  hshader				*filename.fx*   *Hull_Shader_Name*								- shader for tessellation
//	texture				*filename.png*													- there can be several textures listed
//  constantbuffertype	{complex,fire,postprocess}										- default value is complex
//  specularIntensity   *value*
//  ambientcolor		*value*
//  instanced           *value*															- the mesh is instanced with maximum instance number *value*, if value=0, max instance number is specified later, which is recommended if instancedata is loaded from file
//  instancedata		*filename.txt*
//  tessellated			*value*															- the mesh is instanced and the *value* is the tessellation amount
//  displacement		*value*															- displacement for tessellation
//	topology			{pointlist,trianglelist,linelist,patch}							- defualt value is trianglelist, patch is required for tessellation
//  smoothnormals																		- takes the average of normals, tangents and binormals at every vertex
//  glowshader			*index*															- index of shader used at glow stage, set to -1 if none used
//  shadowshader		*index*															- index of shader used at shadow stage, typically some height map, set to -1 if none used
//	glassshader			*index*															- index of shader used at water/glass effect stage, typically some normal map
//  sceneshader			*index*															- index of shader used at main stage
//  recieveshadow		*value*															- *value=0* if mesh does not recieve shadow, *value* anything else otherwise
//  END																					- if there are more than 1 models, their data is separated by END
//----------------------------------------------------------------------------------------------------------------------------------


#pragma once
#include <d3d11.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <vector>
#include <utility>
#define NOMINMAX
#include <Windows.h>
#include <string>
#include "shaderclass.h"
#include "rawmeshclass.h"

using namespace DirectX;

struct RenderInstructions   //Describes which shader to use in which stage of the rendering process.
{
	int bGlow;
	int bCastShadow;
	bool bRecieveShadow;
	int bScene;
	int bGlass;
};

class MeshInfo
{
public:
	MeshInfo();
	std::string meshfilename;
	std::vector<std::string> shaderfilename;
	std::vector<std::string> geometryshaderfilename;
	std::vector<std::string> hullshaderfilename;
	std::vector<std::string> domainshaderfilename;
	std::vector<std::string> VSName;
	std::vector<std::string> PSName;
	std::vector<std::string> GSName;
	std::vector<std::string> HSName;
	std::vector<std::string> DSName;
	std::vector<std::string> texturefilename;
	bool bSmoothNormals;
	bool bInstanced;
	std::string instancedatafilename;
	int maxInstances;
	bool bSetTopology;
	D3D11_PRIMITIVE_TOPOLOGY m_topology;
	ConstantBufferType cBufferType;
	XMFLOAT4 ambientColor;
	float specularIntensity;
	RenderInstructions m_RenderInstructions;
	VertexType vertextype;
	bool bTessellated;
	float fTessellationAmount;
	float fDisplacement;
	XMFLOAT4 param1;
	XMFLOAT4 param2;
	XMFLOAT4 param3;
};

class MeshInfoArrayClass
{
public:
	std::vector<MeshInfo*> meshinfo;
	~MeshInfoArrayClass();
	bool parcefile(std::string filename);
};