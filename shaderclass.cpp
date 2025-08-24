#include "shaderclass.h"
#include <vector>

std::vector<VertexShaderClass*> VertexShaderList;
std::vector<PixelShaderClass*> PixelShaderList;
std::vector<GeometryShaderClass*> GeometryShaderList;
std::vector<HullShaderClass*> HullShaderList;
std::vector<DomainShaderClass*> DomainShaderList;

void ReleaseShaders()
{
	for (int i = 0; i < VertexShaderList.size(); i++)
	{
		VertexShaderList[i]->Shutdown();
		delete VertexShaderList[i] ;
	}
	for (int i = 0; i < PixelShaderList.size(); i++)
	{
		PixelShaderList[i]->Shutdown();
		delete PixelShaderList[i] ;
	}
	for (int i = 0; i < GeometryShaderList.size(); i++)
	{
		GeometryShaderList[i]->Shutdown();
		delete GeometryShaderList[i];
	}
	for (int i = 0; i < HullShaderList.size(); i++)
	{
		HullShaderList[i]->Shutdown();
		delete HullShaderList[i];
	}
	for (int i = 0; i < DomainShaderList.size(); i++)
	{
		DomainShaderList[i]->Shutdown();
		delete DomainShaderList[i];
	}
}

VertexShaderClass* FindVertexShaderInList(ID3D11Device* device, bool bInstances, VertexType vt, std::string filename, std::string shadername)
{	
	for (VertexShaderClass* vs : VertexShaderList)
	{
		if (vs->filename == filename && vs->shadername == shadername)
		{
			return  vs; 
		}
	}

	VertexShaderClass* vs = new VertexShaderClass;
	vs->filename = filename;
	vs->shadername = shadername;
 
	vs->Initialize(device, bInstances, vt, filename, shadername);
	VertexShaderList.push_back(vs);
	
	return vs;
}

PixelShaderClass* FindPixelShaderInList(ID3D11Device* device, std::string filename, std::string shadername)
{
	for (PixelShaderClass* ps : PixelShaderList)
	{
		if (ps->filename == filename && ps->shadername == shadername)
		{
			return  ps;
		}
	}

	PixelShaderClass* ps= new PixelShaderClass;;
	ps->filename = filename;
	ps->shadername = shadername;
	ps->Initialize(device, filename, shadername);
	PixelShaderList.push_back(ps);

	return ps;
}

GeometryShaderClass* FindGeometryShaderInList(ID3D11Device* device, std::string filename, std::string shadername)
{
	for (GeometryShaderClass* gs : GeometryShaderList)
	{
		if (gs->filename == filename && gs->shadername == shadername)
		{
			return  gs;
		}
	}

	GeometryShaderClass* gs = new GeometryShaderClass;
	gs->filename = filename;
	gs->shadername = shadername;
	gs->Initialize(device, filename, shadername);
	GeometryShaderList.push_back(gs);

	return gs;
}

HullShaderClass* FindHullShaderInList(ID3D11Device* device, std::string filename, std::string shadername)
{
	for (HullShaderClass* hs : HullShaderList)
	{
		if (hs->filename == filename && hs->shadername == shadername)
		{
			return  hs;
		}
	}

	HullShaderClass* hs = new HullShaderClass;
	hs->filename = filename;
	hs->shadername = shadername;
	hs->Initialize(device, filename, shadername);
	HullShaderList.push_back(hs);

	return hs;
}

DomainShaderClass* FindDomainShaderInList(ID3D11Device* device, std::string filename, std::string shadername)
{
	for (DomainShaderClass* ds : DomainShaderList)
	{
		if (ds->filename == filename && ds->shadername == shadername)
		{
			return  ds;
		}
	}

	DomainShaderClass* ds = new DomainShaderClass;
	ds->filename = filename;
	ds->shadername = shadername;
	ds->Initialize(device, filename, shadername);
	DomainShaderList.push_back(ds);

	return ds;
}

int numVertexShader()
{
	return VertexShaderList.size();
}

//Vertexshader



    bool CompileShaderFromFile(WCHAR* szFileName, LPCSTR szEntryPoint, LPCSTR szShaderModel, ID3DBlob** ppBlobOut)
    {
        HRESULT hr;

        DWORD dwShaderFlags = D3DCOMPILE_ENABLE_STRICTNESS;
    #if defined( DEBUG ) || defined( _DEBUG )
        dwShaderFlags |= D3DCOMPILE_DEBUG;
    #endif

        ID3DBlob* pErrorBlob = nullptr;
        hr = D3DCompileFromFile(
            szFileName,
            nullptr,
            D3D_COMPILE_STANDARD_FILE_INCLUDE,
            szEntryPoint,
            szShaderModel,
            dwShaderFlags,
            0,
            ppBlobOut,
            &pErrorBlob
        );
        if (FAILED(hr))
        {
            if (pErrorBlob != nullptr)
                OutputDebugStringA((char*)pErrorBlob->GetBufferPointer());
            if (pErrorBlob) pErrorBlob->Release();
            return false;
        }
        if (pErrorBlob) pErrorBlob->Release();

        return true;
    }

VertexShaderClass::VertexShaderClass()
{
	m_vShader = 0;
	m_VertexLayout = 0;
}

bool VertexShaderClass::Initialize(ID3D11Device* device, bool bInstanced, VertexType vt, std::string filename, std::string shadername)
{
	
	HRESULT hr;
	ID3DBlob* pVSBlob = NULL;
	std::wstring wfilename(filename.begin(), filename.end());
	hr = CompileShaderFromFile(&wfilename[0], shadername.c_str(), "vs_5_0", &pVSBlob);
	if (FAILED(hr) || pVSBlob==nullptr)
	{
		std::wstring wshadername(shadername.begin(), shadername.end());
		std::wstring warning = wshadername+L" in "+wfilename + L" cannot be compiled.";
		MessageBox(NULL, warning.c_str(), L"Error", MB_OK);
		return false;
	}

	// Create the vertex shader
	hr = device->CreateVertexShader(pVSBlob->GetBufferPointer(), pVSBlob->GetBufferSize(), NULL, &m_vShader);
	if (FAILED(hr))
	{
		MessageBox(NULL, L"The vertex shader cannot be created.", L"Error", MB_OK);
		pVSBlob->Release();
		return false;
	}

	// Define the input layout
	if (bInstanced)
	{
		switch (vt)
		{
		case VertexType::PNTTB:
		{
			D3D11_INPUT_ELEMENT_DESC layout[] =
			{
				{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
				{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
				{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0 },
				{ "TANGENT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 32, D3D11_INPUT_PER_VERTEX_DATA, 0 },
				{ "BINORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 44, D3D11_INPUT_PER_VERTEX_DATA, 0 },
				//for instancing
					{ "INSTANCEWORLD", 0U, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 0, D3D11_INPUT_PER_INSTANCE_DATA, 1},
					{ "INSTANCEWORLD", 1U, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 16, D3D11_INPUT_PER_INSTANCE_DATA, 1},
					{ "INSTANCEWORLD", 2U, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 32, D3D11_INPUT_PER_INSTANCE_DATA, 1},
					{ "INSTANCEWORLD", 3U, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 48, D3D11_INPUT_PER_INSTANCE_DATA, 1},
					{ "INSTANCECOLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 64, D3D11_INPUT_PER_INSTANCE_DATA, 1},
			};
			UINT numElements = ARRAYSIZE(layout);

			// Create the input layout
			hr = device->CreateInputLayout(layout, numElements, pVSBlob->GetBufferPointer(),
				pVSBlob->GetBufferSize(), &m_VertexLayout);
			pVSBlob->Release();
			if (FAILED(hr))
			{
				std::wstring warning = L"The input layout cannot be created. (PNTTB instanced) " + wfilename;
				MessageBox(NULL, warning.c_str(), L"Error", MB_OK);
				return false;
			}
			break;
		}
		case VertexType::PT:
		{
			D3D11_INPUT_ELEMENT_DESC layout[] =
			{
				{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
				{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
				{ "INSTANCEWORLD", 0U, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 0, D3D11_INPUT_PER_INSTANCE_DATA, 1},
				{ "INSTANCEWORLD", 1U, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 16, D3D11_INPUT_PER_INSTANCE_DATA, 1},
				{ "INSTANCEWORLD", 2U, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 32, D3D11_INPUT_PER_INSTANCE_DATA, 1},
				{ "INSTANCEWORLD", 3U, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 48, D3D11_INPUT_PER_INSTANCE_DATA, 1},
				{ "INSTANCECOLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 64, D3D11_INPUT_PER_INSTANCE_DATA, 1},
			};
			UINT numElements = ARRAYSIZE(layout);

			// Create the input layout
			hr = device->CreateInputLayout(layout, numElements, pVSBlob->GetBufferPointer(),
				pVSBlob->GetBufferSize(), &m_VertexLayout);
			pVSBlob->Release();
			if (FAILED(hr))
			{
				std::wstring warning = L"The input layout cannot be created. (PT instanced) " + wfilename;
				MessageBox(NULL, warning.c_str(), L"Error", MB_OK);
				return false;
			}
			break;
		}
		case VertexType::PNT:
		{
			D3D11_INPUT_ELEMENT_DESC layout[] =
			{
				{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
				{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
				{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0 },
				{ "INSTANCEWORLD", 0U, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 0, D3D11_INPUT_PER_INSTANCE_DATA, 1},
				{ "INSTANCEWORLD", 1U, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 16, D3D11_INPUT_PER_INSTANCE_DATA, 1},
				{ "INSTANCEWORLD", 2U, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 32, D3D11_INPUT_PER_INSTANCE_DATA, 1},
				{ "INSTANCEWORLD", 3U, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 48, D3D11_INPUT_PER_INSTANCE_DATA, 1},
				{ "INSTANCECOLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 64, D3D11_INPUT_PER_INSTANCE_DATA, 1},
			};
			UINT numElements = ARRAYSIZE(layout);

			// Create the input layout
			hr = device->CreateInputLayout(layout, numElements, pVSBlob->GetBufferPointer(),
				pVSBlob->GetBufferSize(), &m_VertexLayout);
			pVSBlob->Release();
			if (FAILED(hr))
			{
				std::wstring warning = L"The input layout cannot be created. (PNT instanced) " + wfilename;
				MessageBox(NULL, warning.c_str(), L"Error", MB_OK);
				return false;
			}
			break;
		}
		}
		
	}

	if (!bInstanced)
	{
		switch (vt)
		{
			case VertexType::PNTTB:
			{
				D3D11_INPUT_ELEMENT_DESC layout[] =
				{
					{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
					{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
					{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0 },
					{ "TANGENT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 32, D3D11_INPUT_PER_VERTEX_DATA, 0 },
					{ "BINORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 44, D3D11_INPUT_PER_VERTEX_DATA, 0 },
				};
				UINT numElements = ARRAYSIZE(layout);

				// Create the input layout
				hr = device->CreateInputLayout(layout, numElements, pVSBlob->GetBufferPointer(),
					pVSBlob->GetBufferSize(), &m_VertexLayout);
				pVSBlob->Release();
				if (FAILED(hr))
				{
					std::wstring warning = L"The input layout cannot be created. (PNTTB) " + wfilename;
					MessageBox(NULL,warning.c_str(), L"Error", MB_OK);
					return false;
				}
				break;
			}
			case VertexType::PNT:
			{
				D3D11_INPUT_ELEMENT_DESC layout[] =
				{
					{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
					{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
					{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0 },
				};
				UINT numElements = ARRAYSIZE(layout);

				// Create the input layout
				hr = device->CreateInputLayout(layout, numElements, pVSBlob->GetBufferPointer(),
					pVSBlob->GetBufferSize(), &m_VertexLayout);
				pVSBlob->Release();
				if (FAILED(hr))
				{
					std::wstring warning = L"The input layout cannot be created. (PNT) " + wfilename;
					MessageBox(NULL, warning.c_str(), L"Error", MB_OK);
					return false;
				}
				break;
			}
			case VertexType::PT:
			{
				D3D11_INPUT_ELEMENT_DESC layout[] =
				{
					{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
					{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 }
				};
				UINT numElements = ARRAYSIZE(layout);

				// Create the input layout
				hr = device->CreateInputLayout(layout, numElements, pVSBlob->GetBufferPointer(),
					pVSBlob->GetBufferSize(), &m_VertexLayout);
				pVSBlob->Release();
				if (FAILED(hr))
				{
					std::wstring warning = L"The input layout cannot be created. (PT) " + wfilename;
					MessageBox(NULL,warning.c_str(), L"Error", MB_OK);
					return false;
				}
				break;
			}
		};
	}
	return true;
}

ID3D11VertexShader* VertexShaderClass::GetShader()
{
	return m_vShader;
}


ID3D11InputLayout* VertexShaderClass::GetVertexLayout()
{
	return m_VertexLayout;
}

void VertexShaderClass::Shutdown()
{
	if (m_vShader)
	{
		m_vShader->Release();
		m_vShader = 0;
	}
	if (m_VertexLayout)
	{
		m_VertexLayout->Release();
		m_VertexLayout = 0;
	}
}

//------------------------------------------------------------------------------------------
//Pixelshader
//-------------------------------------------------------------------------------------------

PixelShaderClass::PixelShaderClass()
{
	m_pShader = 0;
}

bool PixelShaderClass::Initialize(ID3D11Device* device, std::string filename, std::string shadername)
{
	HRESULT hr;
	ID3DBlob* pPSBlob = NULL;
	std::wstring wfilename(filename.begin(), filename.end());
	hr = CompileShaderFromFile(&wfilename[0], shadername.c_str(), "ps_5_0", &pPSBlob);
	if (FAILED(hr) || pPSBlob==nullptr)
	{
		std::wstring wshadername(shadername.begin(), shadername.end());
		std::wstring warning = wshadername+L" in "+wfilename + L" cannot be compiled.";
		MessageBox(NULL, warning.c_str(), L"Error", MB_OK);
		return false;
	}

	// Create the pixel shader
	hr = device->CreatePixelShader(pPSBlob->GetBufferPointer(), pPSBlob->GetBufferSize(), NULL, &m_pShader);
	pPSBlob->Release();
	if (FAILED(hr))
	{
		MessageBox(NULL,
			L"The pixel shader cannot be created.", L"Error", MB_OK);
		return false;
	}

	return true;
}

ID3D11PixelShader* PixelShaderClass::GetShader()
{
	return m_pShader;
}

void PixelShaderClass::Shutdown()
{
	if (m_pShader)
	{
		m_pShader->Release();
		m_pShader = 0;
	}
}

//--------------------------------------------------------------------------------
//Geometry shader
//-------------------------------------------------------------------------------

GeometryShaderClass::GeometryShaderClass()
{
	m_gShader = 0;
}

bool GeometryShaderClass::Initialize(ID3D11Device* device, std::string filename, std::string shadername)
{
	HRESULT hr;
	ID3DBlob* pGSBlob = NULL;
	std::wstring wfilename(filename.begin(), filename.end());
	hr = CompileShaderFromFile(&wfilename[0], shadername.c_str(), "gs_5_0", &pGSBlob);
	if (FAILED(hr))
	{
		std::wstring wshadername(shadername.begin(), shadername.end());
		std::wstring warning = wshadername + L" in " + wfilename + L" cannot be compiled.";
		MessageBox(NULL, warning.c_str(), L"Error", MB_OK);
		return false;
	}

	// Create the pixel shader
	hr = device->CreateGeometryShader(pGSBlob->GetBufferPointer(), pGSBlob->GetBufferSize(), NULL, &m_gShader);
	pGSBlob->Release();
	if (FAILED(hr))
	{
		MessageBox(NULL,
			L"The geometry shader cannot be created.", L"Error", MB_OK);
		return false;
	}

	return true;
}

ID3D11GeometryShader* GeometryShaderClass::GetShader()
{
	return m_gShader;
}

void GeometryShaderClass::Shutdown()
{
	if (m_gShader)
	{
		m_gShader->Release();
		m_gShader = 0;
	}
}

//--------------------------------------------------------------------------
//Hull shader
//--------------------------------------------------------------------------

HullShaderClass::HullShaderClass()
{
	m_hShader = 0;
}

bool HullShaderClass::Initialize(ID3D11Device* device, std::string filename, std::string shadername)
{
	HRESULT hr;
	ID3DBlob* pHSBlob = NULL;
	std::wstring wfilename(filename.begin(), filename.end());
	hr = CompileShaderFromFile(&wfilename[0], shadername.c_str(), "hs_5_0", &pHSBlob);
	if (FAILED(hr)|| pHSBlob==nullptr)
	{
		std::wstring wshadername(shadername.begin(), shadername.end());
		std::wstring warning = wshadername + L" in " + wfilename + L" cannot be compiled.";
		MessageBox(NULL, warning.c_str(), L"Error", MB_OK);
		return false;
	}

	// Create the hull shader
	hr = device->CreateHullShader(pHSBlob->GetBufferPointer(), pHSBlob->GetBufferSize(), NULL, &m_hShader);
	pHSBlob->Release();
	if (FAILED(hr))
	{
		MessageBox(NULL,
			L"The hull shader cannot be created.", L"Error", MB_OK);
		return false;
	}

	return true;
}

ID3D11HullShader* HullShaderClass::GetShader()
{
	return m_hShader;
}

void HullShaderClass::Shutdown()
{
	if (m_hShader)
	{
		m_hShader->Release();
		m_hShader = 0;
	}
}

//------------------------------------------------------------------------------------
//Domain shader
//-------------------------------------------------------------------------------------


DomainShaderClass::DomainShaderClass()
{
	m_dShader = 0;
}

bool DomainShaderClass::Initialize(ID3D11Device* device, std::string filename, std::string shadername)
{
	HRESULT hr;
	ID3DBlob* pDSBlob = NULL;
	std::wstring wfilename(filename.begin(), filename.end());
	hr = CompileShaderFromFile(&wfilename[0], shadername.c_str(), "ds_5_0", &pDSBlob);
	if (FAILED(hr)|| pDSBlob == nullptr)
	{
		std::wstring wshadername(shadername.begin(), shadername.end());
		std::wstring warning = wshadername + L" in " + wfilename + L" cannot be compiled.";
		MessageBox(NULL, warning.c_str(), L"Error", MB_OK);
		return false;
	}

	// Create the domain shader
	hr = device->CreateDomainShader(pDSBlob->GetBufferPointer(), pDSBlob->GetBufferSize(), NULL, &m_dShader);
	pDSBlob->Release();
	if (FAILED(hr))
	{
		MessageBox(NULL,
			L"The domain shader cannot be created.", L"Error", MB_OK);
		return false;
	}

	return true;
}

ID3D11DomainShader* DomainShaderClass::GetShader()
{
	return m_dShader;
}

void DomainShaderClass::Shutdown()
{
	if (m_dShader)
	{
		m_dShader->Release();
		m_dShader = 0;
	}
}
