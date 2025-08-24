#pragma once

#include "UIclass.h"
#include <string>

const float fPolyDefaultThickness = 0.002f;

enum PolygonFlags
{
	Polygon_Flag_Closed = 0x0001,
	Polygon_Flag_Solid = 0x0002,
	Polygon_Flag_Shadow = 0x0004,
	Polygon_Flag_BelowArea = 0x0008,
	Polygon_Flag_FitToBox =	0x0010,
	Polygon_Flag_FitToVertical = 0x0020,
	Polygon_Flag_EdgeList = 0x0040,
};

enum PolygonInputFlags
{
	Polygon_Flag_Dragable = 0x0001,
	Polygon_Flag_LightUp = 0x0002
};

struct PolygonDataClass
{
	PolygonDataClass();
	bool LoadFromFile(std::string filename);
	std::vector<XMFLOAT2> VertexList;
	XMFLOAT4 box;
	XMFLOAT4 color;
	std::string shaderfile;
	std::string VSName;
	std::string PSName;
	std::vector<std::string> texturelist;
	unsigned int OptionFlags;
	unsigned int InputFlags;
	float fBottom;
	float fThickness;
};



class PolygonClass : public UIClass
{
private:
	float fThickness;
	float fBottom;
	bool bOnDrag;
	XMFLOAT2 vTrans;
	bool bInside(float a, float b);
public:
	PolygonClass();
	bool Initialize(D3DClass* device, PolygonDataClass* data);
	void SetLineThickness(float f);
	void SetBottom(float f);
	XMFLOAT4 CalculateBoundingBox();
	bool bOnMouseMove(InputClass* m_input);
	void HandleInput(InputClass* input);
	friend class PolygonCollectionClass;
	std::vector<XMFLOAT2> VertexList;
	unsigned int OptionFlags;
	unsigned int InputFlags;
};

PolygonClass* Delaunay(D3DClass* device, PolygonDataClass* data);