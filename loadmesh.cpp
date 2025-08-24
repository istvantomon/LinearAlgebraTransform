#include "loadmesh.h"
#include <fstream>
#include <sstream>

MeshInfo::MeshInfo()
{
	meshfilename="";
	bSmoothNormals=false;
	bInstanced=false;
	instancedatafilename = "";
	maxInstances=0;
	m_topology=D3D10_PRIMITIVE_TOPOLOGY_TRIANGLELIST;;
	cBufferType=ConstantBufferType::Complex;
	ambientColor=XMFLOAT4(0.3f,0.3f,0.3f,1.0f);
	specularIntensity=0.0f;
	m_RenderInstructions.bCastShadow=-1;
	m_RenderInstructions.bGlass = -1;
	m_RenderInstructions.bGlow = -1;
	m_RenderInstructions.bRecieveShadow = false;
	m_RenderInstructions.bScene = 0;
	vertextype=VertexType::PNTTB;
	bTessellated=false;
	fTessellationAmount = 1.0f;
	fDisplacement = 0.0f;
	param1= XMFLOAT4(0.0f, 0.0f, 0.0f, 0.0f);
	param2 = XMFLOAT4(0.0f, 0.0f, 0.0f, 0.0f);
	param3 = XMFLOAT4(0.0f, 0.0f, 0.0f, 0.0f);
}

bool MeshInfoArrayClass::parcefile(std::string filename)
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

	std::string folder = filename;
	while (folder.length() > 0 && folder.back() != '/')
	{
		folder.pop_back();
	}

	
	while (!file.eof())
	{
		int n = meshinfo.size();
		meshinfo.push_back(0);
		meshinfo[n] = new MeshInfo;
		std::string s;
		while (file >> s)
		{
			if (s == "shader")
			{
				std::string shname, VS, PS;
				file >> shname >> VS >> PS;
				shname = "Shaders/" + shname;
				meshinfo[n]->shaderfilename.push_back(shname);
				meshinfo[n]->VSName.push_back(VS);
				meshinfo[n]->PSName.push_back(PS);
			}
			else if (s == "gshader")
			{
				std::string gsname, GS;
				file >> gsname >> GS;
				gsname = "Shaders/" + gsname;
				meshinfo[n]->geometryshaderfilename.push_back(gsname);
				meshinfo[n]->GSName.push_back(GS);
			}
			else if (s == "hshader")
			{
				std::string hsname, HS;
				file >> hsname >> HS;
				hsname = "Shaders/" + hsname;
				meshinfo[n]->hullshaderfilename.push_back(hsname);
				meshinfo[n]->HSName.push_back(HS);
			}
			else if (s == "dshader")
			{
				std::string dsname, DS;
				file >> dsname >> DS;
				dsname = "Shaders/" + dsname;
				meshinfo[n]->domainshaderfilename.push_back(dsname);
				meshinfo[n]->DSName.push_back(DS);
			}
			else if (s == "texture")
			{
				std::string txfile;
				file >> txfile;
				txfile = folder + txfile;
				meshinfo[n]->texturefilename.push_back(txfile);
			}
			else if (s == "mesh")
			{
				std::string vertexdata;
				std::string m_meshfilename;
				file >> m_meshfilename >> vertexdata;
				m_meshfilename = folder + m_meshfilename;
				meshinfo[n]->meshfilename = m_meshfilename;
				if (vertexdata == "PT")
				{
					meshinfo[n]->vertextype = VertexType::PT;
				}
				else if (vertexdata == "PNT")
				{
					meshinfo[n]->vertextype = VertexType::PNT;
				}
				else if (vertexdata == "PNTTB")
				{
					meshinfo[n]->vertextype = VertexType::PNTTB;
				}

			}
			else if (s == "specularIntensity")
			{
				file >> meshinfo[n]->specularIntensity;
			}
			else if (s == "constantbuffertype")
			{
				std::string cbtype;
				file >> cbtype;
				if (cbtype == "postprocess")
					meshinfo[n]->cBufferType = ConstantBufferType::Postprocess;
				else if (cbtype == "complex")
					meshinfo[n]->cBufferType = ConstantBufferType::Complex;
				else if (cbtype == "fire")
					meshinfo[n]->cBufferType = ConstantBufferType::Fire;
				else if (cbtype == "diffuse")
					meshinfo[n]->cBufferType = ConstantBufferType::Diffuse;
			}
			else if (s == "ambientcolor")
			{
				XMFLOAT4 ambColor;
				file >> ambColor.x >> ambColor.y >> ambColor.z >> ambColor.w;
				meshinfo[n]->ambientColor = ambColor;
			}
			else if (s == "param1")
			{
				XMFLOAT4 param;
				file >> param.x >> param.y >> param.z >> param.w;
				meshinfo[n]->param1 = param;
			}
			else if (s == "param2")
			{
				XMFLOAT4 p;
				file >> p.x >> p.y >> p.z >> p.w;
				meshinfo[n]->param2 = p;
			}
			else if (s == "param3")
			{
				XMFLOAT4 p;
				file >> p.x >> p.y >> p.z >> p.w;
				meshinfo[n]->param3 = p;
			}
			else if (s == "renderinstructions")
			{
				int a, b, c;
				bool bb;
				file >> a >> b >> bb >> c;
				meshinfo[n]->m_RenderInstructions.bRecieveShadow = bb;
				meshinfo[n]->m_RenderInstructions.bCastShadow = b;
				meshinfo[n]->m_RenderInstructions.bScene = c;
				meshinfo[n]->m_RenderInstructions.bGlow = a;
			}
			else if (s == "instanced")
			{
				meshinfo[n]->bInstanced = true;
				//   AddInstanceData(XMMatrixIdentity(), XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f));
				file >> meshinfo[n]->maxInstances;
			}
			else if (s == "instancedata")
			{
				file >> meshinfo[n]->instancedatafilename;
				meshinfo[n]->instancedatafilename = folder + meshinfo[n]->instancedatafilename;
			}
			else if (s == "vertextype")
			{
				std::string vertexdata;
				file >> vertexdata;
				if (vertexdata == "PT")
				{
					meshinfo[n]->vertextype = VertexType::PT;
				}
				else if (vertexdata == "PNT")
				{
					meshinfo[n]->vertextype = VertexType::PNT;
				}
				else if (vertexdata == "PNTTB")
				{
					meshinfo[n]->vertextype = VertexType::PNTTB;
				}
			}
			else if (s == "glowshader")
			{
				file >> meshinfo[n]->m_RenderInstructions.bGlow;
			}
			else if (s == "shadowshader")
			{
				file >> meshinfo[n]->m_RenderInstructions.bCastShadow;
			}
			else if (s == "glassshader")
			{
				file >> meshinfo[n]->m_RenderInstructions.bGlass;
			}
			else if (s == "sceneshader")
			{
				file >> meshinfo[n]->m_RenderInstructions.bScene;
			}
			else if (s == "receiveshadow")
			{
				file >> meshinfo[n]->m_RenderInstructions.bRecieveShadow;
			}
			else if (s == "tessellated")
			{
				meshinfo[n]->bTessellated = true;
				file >> meshinfo[n]->fTessellationAmount;
			}
			else if (s == "displacement")
			{
				file >> meshinfo[n]->fDisplacement;
			}
			else if (s == "topology")
			{
				meshinfo[n]->bSetTopology = true;
				std::string topology;
				file >> topology;
				if (topology == "pointlist")
				{
					meshinfo[n]->m_topology = D3D10_PRIMITIVE_TOPOLOGY_POINTLIST;
				}
				else if (topology == "triangleslist")
				{
					meshinfo[n]->m_topology = D3D10_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
				}
				else if (topology == "linelist")
				{
					meshinfo[n]->m_topology = D3D10_PRIMITIVE_TOPOLOGY_LINELIST;
				}
				else if (topology == "patch")
				{
					meshinfo[n]->m_topology = D3D11_PRIMITIVE_TOPOLOGY_3_CONTROL_POINT_PATCHLIST;
				}
			}
			else if (s == "smoothnormals")
			{
				meshinfo[n]->bSmoothNormals = true;
			}
			else if (s == "END")
			{
				break;
			}
			else
			{
				//if the parameter is unknown, throw a message, but no need to terminate.
				std::wstring ws(s.begin(), s.end());
				std::wstring warning = ws + L" is not a valid parameter in " + wfilename;
				MessageBox(NULL, warning.c_str(), L"Error", MB_OK);
			}
		}
	//	std::wstring ws(meshinfo[n]->meshfilename.begin(), meshinfo[n]->meshfilename.end());
	//	std::wstring warning = ws + L" is loaded.";
	//	MessageBox(NULL, warning.c_str(), L"Error", MB_OK);
	}

	file.close();

	return true;
}

MeshInfoArrayClass::~MeshInfoArrayClass()
{
	for (int i = 0; i < meshinfo.size(); i++)
	{
		if (meshinfo[i])
		{
			delete meshinfo[i];
			meshinfo[i] = 0;
		}
	}
}
