// Pseudocode plan:
// 1. Replace D3DX11CreateShaderResourceViewFromFile (deprecated, not in Windows 10 SDK) with DirectXTK's CreateWICTextureFromFile.
// 2. Include the DirectXTK header.
// 3. Update the AddTexture method to use CreateWICTextureFromFile for loading textures.

#include "texturearray.h"
#include <wrl/client.h>
#include <WICTextureLoader.h>
#include <WICTextureLoader.cpp>
#include <DDSTextureLoader.h>

int TextureArrayClass::numTextures()
{
    return textures.size();
}

void TextureArrayClass::Shutdown()
{
    for (int i = 0; i < textures.size(); i++)
    {
        textures[i].m_texture->Release();
    }
    textures.clear();
}

ID3D11ShaderResourceView* TextureArrayClass::CreateTexture(D3DClass* direct3D, std::string filename)
{
    for (int i = 0; i < textures.size(); i++)
    {
        if (textures[i].filename == filename)
        {
            textures[i].nCount += 1;
            return textures[i].m_texture;
        }
    }

    HRESULT hr;
    TextureID txID;
    txID.nCount = 1;
    txID.filename = filename;
	std::string file_extension = filename.substr(filename.find_last_of(".") + 1);
    std::wstring wfilename(filename.begin(), filename.end());
 /*   hr = CreateWICTextureFromFile(device, wfilename.c_str(), nullptr, &txID.m_texture);
    if (FAILED(hr))
    {
        std::wstring warning = wfilename + L" cannot be opened.";
        MessageBox(NULL, warning.c_str(), L"Error", MB_OK);
        return nullptr;
    }*/

    if (file_extension == "dds")
        hr = CreateDDSTextureFromFile(direct3D->GetDevice(), wfilename.c_str(), nullptr, &txID.m_texture, 0, nullptr);
    else
        hr = CreateWICTextureFromFileEx(
            direct3D->GetDevice(),
            direct3D->GetDeviceContext(),
            wfilename.c_str(),
            0,                                 // maxsize (0 = default)
            D3D11_USAGE_DEFAULT,                // Usage
            D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET,
            0,                                 // CPU access
            D3D11_RESOURCE_MISC_GENERATE_MIPS,  // Allow mipmap generation
            WIC_LOADER_DEFAULT,                 // Loader flags
            nullptr,
            &txID.m_texture                     // SRV
        );
    if (FAILED(hr))
    {
        wchar_t warning[256];
        swprintf(warning, 256, L"Failed to load texture '%s'. HRESULT = 0x%08X", wfilename.c_str(), hr);
        MessageBox(NULL, warning, L"Error", MB_OK);
        return nullptr;
    }

    direct3D->GetDeviceContext()->GenerateMips(txID.m_texture);
    textures.push_back(txID);
    return txID.m_texture;
}

void TextureArrayClass::AddTexture(ID3D11ShaderResourceView* texture)
{
    for (int i = 0; i < textures.size(); i++)
    {
        if (textures[i].m_texture == texture)
        {
            textures[i].nCount++;
            return;
        }
    }
    TextureID tID;
    tID.m_texture = texture;
    tID.nCount = 1;
    textures.push_back(tID);
}

void TextureArrayClass::Remove(ID3D11ShaderResourceView* tx)
{
    int ind = -1;
    for (int i = 0; i < textures.size(); i++)
    {
        if (textures[i].m_texture == tx)
        {
            textures[i].nCount -= 1;
            if (textures[i].nCount == 0)
            {
                ind = i;
                textures[i].m_texture->Release();
            }
        }
    }
    if (ind != -1)
        textures.erase(textures.begin() + ind);
}
