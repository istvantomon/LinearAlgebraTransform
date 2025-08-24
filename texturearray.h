//----------------------------------------------------------------------------------------------------------------
//Class for handling all textures. Makes sure that every texture is uploaded in the video card memory at most once
//----------------------------------------------------------------------------------------------------------------

#pragma once

#include <d3d11.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <vector>
#include <utility>
#define NOMINMAX
#include <Windows.h>
#include <string>
#include "d3dclass.h"

class TextureArrayClass
{
	struct TextureID
	{
		std::string filename;
		ID3D11ShaderResourceView* m_texture;
		int nCount;
	};
public:
	int numTextures();
	void Shutdown();
	ID3D11ShaderResourceView* CreateTexture(D3DClass* direct3D, std::string filename);
	void AddTexture(ID3D11ShaderResourceView* texture);
	void Remove(ID3D11ShaderResourceView* tx);
private:
	std::vector<TextureID> textures;
};