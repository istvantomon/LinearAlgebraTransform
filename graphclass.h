//--------------------------------------------------------------------------------------------------------------------------
//GraphClass for drawing 2D graphs
//-------------------------------------------------------------------------------------------------------------------------

#pragma once

#include "UIclass.h"
#include <string>

class GraphClass : public UIClass
{
private:
	void FitToBox(XMFLOAT4 box);
	bool LoadDataFromFile(std::string filename);
public:
	std::vector<XMFLOAT2> VertexList;
	std::vector<WORD> IndexList;
	GraphClass();
	bool Initialize(ID3D11Device* device);
	bool Initialize(ID3D11Device* device, XMFLOAT4 box);
	bool LoadFromFile(ID3D11Device* device, std::string filename);
	bool LoadFromFile(ID3D11Device* device, std::string filename, XMFLOAT4 box);
};